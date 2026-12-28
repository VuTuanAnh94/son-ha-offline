#include "OfflineServer.h"

#include "../offline_db/OfflineDBManager.h"
#include "../gamescene/LoginDef.h"
#include "../gamecore/KProtocol.h"
#include "../gamecore/KProtocolDef.h"

#include <cstring>
#include <ctime>
#include <algorithm>
#include <cstdint>
#include <random>
#ifndef _WIN32
#include <fcntl.h>
#include <unistd.h>
#endif
#include <vector>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#endif

namespace {

const char* const OFFLINE_HOST = "127.0.0.1";
const unsigned short OFFLINE_PORT = 56722;
const unsigned int OFFLINE_CLIENT_KEY = 54354353;
const std::size_t OFFLINE_MAX_PLAYER_PER_ACCOUNT = 3;

#pragma pack(push, 1)
struct OfflineCipherHandshake {
    unsigned short wLen;
    unsigned char ProtocolType;
    unsigned char nMode;
    unsigned char Reserve1[6];
    unsigned int ServerKey;
    unsigned int ClientKey;
    unsigned char Reserve2[16];
};
#pragma pack(pop)

struct ClientState {
    OfflineSocket socket;
    std::int64_t accountId;
    std::int64_t selectedRoleId;
    unsigned int sendKey;
    unsigned int receiveKey;
};

std::mutex g_dbMutex;
OfflineDBManager g_dbManager;

unsigned int makeKey() {
    std::random_device random;
    unsigned int value = random();
    if (value == 0) {
        value = 0x13579BDF;
    }
    return value;
}

void encodePayload(std::vector<unsigned char>& payload,
                   unsigned int& key) {
    unsigned int* words =
        reinterpret_cast<unsigned int*>(payload.data());
    std::size_t wordCount = payload.size() / 4;
    for (std::size_t i = 0; i < wordCount; ++i) {
        words[i] ^= key;
    }

    unsigned char* bytes =
        reinterpret_cast<unsigned char*>(payload.data());
    std::size_t remainder = payload.size() % 4;
    std::size_t offset = payload.size() - remainder;
    unsigned int remainderKey = key;
    for (std::size_t i = 0; i < remainder; ++i) {
        bytes[offset + i] ^= static_cast<unsigned char>(remainderKey & 0xff);
        remainderKey >>= 8;
    }
    key = key * 31 + 134775813L;
}

bool recvExact(OfflineSocket socket,
               unsigned char* buffer,
               std::size_t length) {
    std::size_t received = 0;
    while (received < length) {
#ifdef _WIN32
        int result = recv(static_cast<SOCKET>(socket),
                          reinterpret_cast<char*>(buffer + received),
                          static_cast<int>(length - received),
                          0);
#else
        ssize_t result = recv(socket,
                              buffer + received,
                              length - received,
                              0);
#endif
        if (result <= 0) {
            return false;
        }
        received += static_cast<std::size_t>(result);
    }
    return true;
}

bool sendAll(OfflineSocket socket,
             const unsigned char* data,
             std::size_t length) {
    std::size_t sent = 0;
    while (sent < length) {
#ifdef _WIN32
        int result = send(static_cast<SOCKET>(socket),
                          reinterpret_cast<const char*>(data + sent),
                          static_cast<int>(length - sent),
                          0);
#else
        ssize_t result = send(socket,
                              data + sent,
                              length - sent,
                              MSG_NOSIGNAL);
#endif
        if (result <= 0) {
            return false;
        }
        sent += static_cast<std::size_t>(result);
    }
    return true;
}

bool sendEncryptedPacket(OfflineSocket socket,
                        unsigned int& key,
                        const void* payload,
                        std::size_t payloadLength) {
    if (payloadLength == 0 ||
        payloadLength > 65533 ||
        payloadLength > static_cast<std::size_t>(UINT16_MAX)) {
        return false;
    }

    std::vector<unsigned char> packet(payloadLength);
    std::memcpy(packet.data(), payload, payloadLength);
    encodePayload(packet, key);

    unsigned short frameLength =
        static_cast<unsigned short>(payloadLength + sizeof(unsigned short));
    unsigned char header[sizeof(unsigned short)];
    std::memcpy(header, &frameLength, sizeof(header));

    return sendAll(socket, header, sizeof(header)) &&
           sendAll(socket, packet.data(), packet.size());
}

bool sendHandshake(OfflineSocket socket,
                   unsigned int& serverSendKey,
                   unsigned int& serverReceiveKey) {
    OfflineCipherHandshake handshake;
    std::memset(&handshake, 0, sizeof(handshake));
    handshake.wLen = sizeof(handshake);
    handshake.ProtocolType = 0x20;
    handshake.nMode = 0;

    const unsigned int rawServerKey = makeKey();
    const unsigned int rawClientKey = makeKey();
    handshake.ServerKey = rawServerKey;
    handshake.ClientKey = rawClientKey;
    serverSendKey = ~rawServerKey;
    serverReceiveKey = ~rawClientKey;

    return sendAll(socket,
                   reinterpret_cast<const unsigned char*>(&handshake),
                   sizeof(handshake));
}

template <typename T>
std::vector<unsigned char> makePayload(BYTE protocol, const T& data) {
    std::vector<unsigned char> payload(1 + sizeof(T));
    payload[0] = protocol;
    std::memcpy(payload.data() + 1, &data, sizeof(T));
    return payload;
}

void closeSocket(OfflineSocket socket) {
#ifdef _WIN32
    closesocket(static_cast<SOCKET>(socket));
#else
    close(socket);
#endif
}

void addRoleToPayload(ROLE_LIST_SYNC& roleList,
                      std::size_t index,
                      const OfflineRole& role) {
    RoleBaseInfo& base = roleList.m_RoleList[index];
    std::memset(&base, 0, sizeof(base));
    std::strncpy(base.szName,
                 role.name.c_str(),
                 sizeof(base.szName) - 1);
    base.Sex = static_cast<BYTE>(role.gender);
    base.Series = static_cast<BYTE>(role.series);
    base.Level = static_cast<BYTE>(role.level);
}

} // namespace

EmbeddedOfflineServer::EmbeddedOfflineServer()
: m_running(false),
  m_listenSocket(
#ifdef _WIN32
      static_cast<OfflineSocket>(INVALID_SOCKET)
#else
      -1
#endif
  ) {}

EmbeddedOfflineServer::~EmbeddedOfflineServer() {
    stop();
}

bool EmbeddedOfflineServer::start() {
    if (m_running.load()) {
        return true;
    }

#ifdef _WIN32
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) {
        return false;
    }
#endif

    {
        std::lock_guard<std::mutex> lock(g_dbMutex);
        if (!g_dbManager.openDB()) {
            return false;
        }
    }

#ifdef _WIN32
    m_listenSocket = static_cast<OfflineSocket>(
        socket(AF_INET, SOCK_STREAM, IPPROTO_TCP));
    if (m_listenSocket == static_cast<OfflineSocket>(INVALID_SOCKET)) {
        return false;
    }
#else
    m_listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_listenSocket < 0) {
        return false;
    }
#endif

    int reuse = 1;
#ifdef _WIN32
    setsockopt(static_cast<SOCKET>(m_listenSocket),
               SOL_SOCKET,
               SO_REUSEADDR,
               reinterpret_cast<const char*>(&reuse),
               sizeof(reuse));
#else
    setsockopt(m_listenSocket,
               SOL_SOCKET,
               SO_REUSEADDR,
               &reuse,
               sizeof(reuse));
#endif

    sockaddr_in address;
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_port = htons(OFFLINE_PORT);
    inet_pton(AF_INET, OFFLINE_HOST, &address.sin_addr);

    int bindListenResult =
#ifdef _WIN32
        ::bind(static_cast<SOCKET>(m_listenSocket),
               reinterpret_cast<sockaddr*>(&address),
               sizeof(address));
#else
        ::bind(m_listenSocket,
               reinterpret_cast<sockaddr*>(&address),
               sizeof(address));
#endif
    if (bindListenResult != 0) {
        closeSocket(m_listenSocket);
#ifdef _WIN32
        m_listenSocket = static_cast<OfflineSocket>(INVALID_SOCKET);
        WSACleanup();
#else
        m_listenSocket = -1;
#endif
        return false;
    }
#ifdef _WIN32
    if (listen(static_cast<SOCKET>(m_listenSocket), 8) != 0) {
#else
    if (listen(m_listenSocket, 8) != 0) {
#endif
        closeSocket(m_listenSocket);
#ifdef _WIN32
        m_listenSocket = static_cast<OfflineSocket>(INVALID_SOCKET);
        WSACleanup();
#else
        m_listenSocket = -1;
#endif
        return false;
    }

    m_running.store(true);
    m_acceptThread = std::thread(&EmbeddedOfflineServer::acceptLoop, this);
    return true;
}

void EmbeddedOfflineServer::stop() {
    if (!m_running.exchange(false)) {
        return;
    }

    if (
#ifdef _WIN32
        m_listenSocket != static_cast<OfflineSocket>(INVALID_SOCKET)
#else
        m_listenSocket >= 0
#endif
    ) {
        closeSocket(m_listenSocket);
    }

    if (m_acceptThread.joinable()) {
        m_acceptThread.join();
    }

    std::lock_guard<std::mutex> lock(m_clientSocketsMutex);
    for (std::vector<OfflineSocket>::iterator socket = m_clientSockets.begin();
         socket != m_clientSockets.end();
         ++socket) {
        closeSocket(*socket);
    }
    m_clientSockets.clear();

    {
        std::lock_guard<std::mutex> dbLock(g_dbMutex);
        g_dbManager.closeDB();
    }

#ifdef _WIN32
    WSACleanup();
#endif
}

bool EmbeddedOfflineServer::isRunning() const {
    return m_running.load();
}

void EmbeddedOfflineServer::acceptLoop() {
    while (m_running.load()) {
#ifdef _WIN32
        SOCKET rawSocket =
            accept(static_cast<SOCKET>(m_listenSocket), nullptr, nullptr);
        OfflineSocket socket = static_cast<OfflineSocket>(rawSocket);
        if (rawSocket == INVALID_SOCKET) {
            continue;
        }
#else
        OfflineSocket socket =
            accept(m_listenSocket, nullptr, nullptr);
        if (socket < 0) {
            continue;
        }
#endif

        {
            std::lock_guard<std::mutex> lock(m_clientSocketsMutex);
            m_clientSockets.push_back(socket);
        }
        std::thread(&EmbeddedOfflineServer::clientLoop, this, socket).detach();
    }
}

void EmbeddedOfflineServer::clientLoop(OfflineSocket socket) {
    unsigned int sendKey = 0;
    unsigned int receiveKey = 0;
    if (!sendHandshake(socket, sendKey, receiveKey)) {
        closeSocket(socket);
        return;
    }

    ClientState state;
    state.socket = socket;
    state.accountId = 0;
    state.selectedRoleId = 0;
    state.sendKey = sendKey;
    state.receiveKey = receiveKey;

    for (;;) {
        unsigned char header[2];
        if (!recvExact(socket, header, sizeof(header))) {
            break;
        }
        unsigned short frameLength = 0;
        std::memcpy(&frameLength, header, sizeof(frameLength));
        if (frameLength < 3 ||
            frameLength > 65535) {
            break;
        }

        std::vector<unsigned char> payload(frameLength - 2);
        if (!recvExact(socket, payload.data(), payload.size())) {
            break;
        }
        encodePayload(payload, state.receiveKey);
        if (payload.empty()) {
            break;
        }

        const BYTE protocol = payload[0];

        if (protocol == c2s_login ||
            protocol == c2s_accountlogin) {
            if (payload.size() < 1 + sizeof(KLoginAccountInfo)) {
                continue;
            }
            KLoginAccountInfo info;
            std::memset(&info, 0, sizeof(info));
            std::memcpy(&info,
                        payload.data() + 1,
                        sizeof(info));

            OfflineAccount account;
            bool loginResult = false;
            {
                std::lock_guard<std::mutex> lock(g_dbMutex);
                loginResult =
                    g_dbManager.loginOrRegisterAccount(
                        info.Account,
                        info.Password.szPassword,
                        account);
            }

            KLoginAccountInfo response;
            std::memset(&response, 0, sizeof(response));
            response.Size = sizeof(response);
            response.Param = LOGIN_A_LOGIN |
                             (loginResult ? LOGIN_R_SUCCESS
                                          : LOGIN_R_ACCOUNT_OR_PASSWORD_ERROR);
            std::strncpy(response.Account,
                         info.Account,
                         sizeof(response.Account) - 1);
            std::strncpy(response.Password.szPassword,
                         info.Password.szPassword,
                         sizeof(response.Password.szPassword) - 1);
            response.nLeftTime = account.xu;
            response.nVipType = account.vipLevel;
            response.nExtPiont = 0;
            response.nSelSererIdx = info.nSelSererIdx;
            response.nEnterMapIdx = info.nEnterMapIdx;
            response.ProtocolVersion = KPROTOCOL_VERSION;

            if (loginResult) {
                state.accountId = account.id;
            }

            std::vector<unsigned char> loginPayload =
                makePayload(static_cast<BYTE>(s2c_login), response);
            sendEncryptedPacket(socket,
                                state.sendKey,
                                loginPayload.data(),
                                loginPayload.size());

            if (!loginResult) {
                continue;
            }

            std::vector<OfflineRole> roles;
            {
                std::lock_guard<std::mutex> lock(g_dbMutex);
                roles = g_dbManager.getRoleListByAccount(account.id);
            }

            ROLE_LIST_SYNC roleList;
            std::memset(&roleList, 0, sizeof(roleList));
            roleList.ProtocolType =
                static_cast<BYTE>(s2c_syncrolelist);
            for (std::size_t i = 0;
                 i < roles.size() &&
                 i < OFFLINE_MAX_PLAYER_PER_ACCOUNT;
                 ++i) {
                addRoleToPayload(roleList, i, roles[i]);
            }
            sendEncryptedPacket(socket,
                                state.sendKey,
                                &roleList,
                                sizeof(roleList));

            std::size_t roleCount =
                roles.size() < OFFLINE_MAX_PLAYER_PER_ACCOUNT
                    ? roles.size()
                    : OFFLINE_MAX_PLAYER_PER_ACCOUNT;
            std::vector<unsigned char> rolePayload(
                offsetof(TProcessData, pDataBuffer) + 1 +
                roleCount * sizeof(RoleBaseInfo));
            TProcessData* processData =
                reinterpret_cast<TProcessData*>(rolePayload.data());
            std::memset(rolePayload.data(), 0, rolePayload.size());
            processData->nProtoId =
                static_cast<unsigned char>(s2c_roleserver_getrolelist_result);
            processData->nDataLen =
                static_cast<unsigned int>(1 +
                                          roleCount * sizeof(RoleBaseInfo));
            processData->ulIdentity = 0;
            processData->bLeave = false;
            processData->uSelServer = info.nSelSererIdx;
            rolePayload[offsetof(TProcessData, pDataBuffer)] =
                static_cast<unsigned char>(roleCount);
            for (std::size_t i = 0; i < roleCount; ++i) {
                RoleBaseInfo base;
                std::memset(&base, 0, sizeof(base));
                std::strncpy(base.szName,
                             roles[i].name.c_str(),
                             sizeof(base.szName) - 1);
                base.Sex = static_cast<BYTE>(roles[i].gender);
                base.Series = static_cast<BYTE>(roles[i].series);
                base.Level = static_cast<BYTE>(roles[i].level);
                std::memcpy(rolePayload.data() +
                                offsetof(TProcessData, pDataBuffer) + 1 +
                                i * sizeof(RoleBaseInfo),
                            &base,
                            sizeof(base));
            }
            sendEncryptedPacket(socket,
                                state.sendKey,
                                rolePayload.data(),
                                rolePayload.size());
        } else if (protocol == c2s_newplayer ||
                   protocol == c2s_roleserver_createroleinfo) {
            std::size_t headerSize =
                offsetof(TProcessData, pDataBuffer);
            bool created = false;
            std::string roleName;

            if (protocol == c2s_newplayer &&
                payload.size() >= headerSize + sizeof(NEW_PLAYER_COMMAND)) {
                NEW_PLAYER_COMMAND newRole;
                std::memcpy(&newRole,
                            payload.data() + headerSize,
                            sizeof(newRole));
                newRole.m_szName[sizeof(newRole.m_szName) - 1] = '\0';
                roleName = newRole.m_szName;
                std::int64_t newRoleId = 0;
                {
                    std::lock_guard<std::mutex> lock(g_dbMutex);
                    newRoleId = g_dbManager.createNewRole(
                        state.accountId,
                        roleName,
                        newRole.m_btRoleNo,
                        newRole.m_btSeries,
                        0,
                        1,
                        newRole.m_NativePlaceId,
                        0,
                        0);
                }
                created = newRoleId > 0;
            } else if (state.accountId > 0 &&
                       payload.size() >= 2 + 32) {
                const char* name =
                    reinterpret_cast<const char*>(payload.data() + 1);
                roleName = name;
                std::int64_t newRoleId = 0;
                {
                    std::lock_guard<std::mutex> lock(g_dbMutex);
                    newRoleId = g_dbManager.createNewRole(
                        state.accountId,
                        roleName,
                        0,
                        0);
                }
                created = newRoleId > 0;
            }

            tagNewDelRoleResponse response;
            std::memset(&response, 0, sizeof(response));
            response.cProtocol =
                static_cast<BYTE>(s2c_rolenewdelresponse);
            std::strncpy(response.szRoleName,
                         roleName.c_str(),
                         sizeof(response.szRoleName) - 1);
            response.bSucceeded = created;
            sendEncryptedPacket(socket,
                                state.sendKey,
                                &response,
                                sizeof(response));

            if (created) {
                std::vector<OfflineRole> roles;
                {
                    std::lock_guard<std::mutex> lock(g_dbMutex);
                    roles = g_dbManager.getRoleListByAccount(state.accountId);
                }
                ROLE_LIST_SYNC roleList;
                std::memset(&roleList, 0, sizeof(roleList));
                roleList.ProtocolType =
                    static_cast<BYTE>(s2c_syncrolelist);
                for (std::size_t i = 0;
                     i < roles.size() &&
                     i < OFFLINE_MAX_PLAYER_PER_ACCOUNT;
                     ++i) {
                    addRoleToPayload(roleList, i, roles[i]);
                }
                sendEncryptedPacket(socket,
                                    state.sendKey,
                                    &roleList,
                                    sizeof(roleList));
            }
        } else if (protocol == c2s_dbplayerselect) {
            tagDBSelPlayer selection;
            if (payload.size() < sizeof(selection)) {
                continue;
            }
            std::memset(&selection, 0, sizeof(selection));
            std::memcpy(&selection,
                        payload.data(),
                        sizeof(selection));
            selection.szRoleName[sizeof(selection.szRoleName) - 1] = '\0';

            OfflineRole role;
            bool loaded = false;
            {
                std::lock_guard<std::mutex> lock(g_dbMutex);
                std::vector<OfflineRole> roles =
                    g_dbManager.getRoleListByAccount(state.accountId);
                for (std::vector<OfflineRole>::iterator item = roles.begin();
                     item != roles.end();
                     ++item) {
                    if (item->name == selection.szRoleName) {
                        loaded = g_dbManager.loadRoleDetail(item->id, role);
                        state.selectedRoleId = item->id;
                        break;
                    }
                }
            }
            if (!loaded) {
                continue;
            }

            WORLD_SYNC world;
            std::memset(&world, 0, sizeof(world));
            world.ProtocolType = static_cast<BYTE>(s2c_syncworld);
            world.SubWorld = role.mapId > 0 ? role.mapId : 53;
            world.Region = 0;
            world.Weather = 0;
            world.Frame = 0;
            world.SRegion = world.SubWorld;
            world.WarIsWho = 0;
            world.IsWarCity = 0;
            world.WPKFlag = 0;
            world.m_IsShowLoop = FALSE;
            world.m_GameStat = 0;
            sendEncryptedPacket(socket,
                                state.sendKey,
                                &world,
                                sizeof(world));

            CURPLAYER_NORMAL_SYNC normal;
            std::memset(&normal, 0, sizeof(normal));
            normal.ProtocolType =
                static_cast<BYTE>(s2c_synccurplayernormal);
            normal.m_shLife = 100;
            normal.m_shStamina = 100;
            normal.m_shMana = 100;
            normal.m_btTeamData = 0;
            normal.m_shLifeMax = 100;
            normal.m_shStaminaMax = 100;
            normal.m_shManaMax = 100;
            normal.m_shAngryMax = 100;
            normal.m_nForbiddenFlag = 0;
            sendEncryptedPacket(socket,
                                state.sendKey,
                                &normal,
                                sizeof(normal));

            SKILL_SEND_ALL_SYNC skills;
            std::memset(&skills, 0, sizeof(skills));
            skills.ProtocolType =
                static_cast<BYTE>(s2c_synccurplayerskill);
            skills.m_wProtocolLong = 2;
            sendEncryptedPacket(socket,
                                state.sendKey,
                                &skills,
                                sizeof(skills));

            CLIENT_SYNC_END clientEnd;
            std::memset(&clientEnd, 0, sizeof(clientEnd));
            clientEnd.ProtocolType =
                static_cast<BYTE>(s2c_syncclientend);
            clientEnd.m_IsLogin = TRUE;
            clientEnd.m_clientKey = OFFLINE_CLIENT_KEY;
            sendEncryptedPacket(socket,
                                state.sendKey,
                                &clientEnd,
                                sizeof(clientEnd));
        } else if (protocol == c2s_ping) {
            PING_COMMAND ping;
            std::memset(&ping, 0, sizeof(ping));
            ping.ProtocolType =
                static_cast<BYTE>(s2c_replyclientping);
            if (payload.size() >= sizeof(PING_CLIENTREPLY_COMMAND)) {
                PING_CLIENTREPLY_COMMAND reply;
                std::memcpy(&reply,
                            payload.data(),
                            sizeof(reply));
                ping.m_dwTime = reply.m_dwReplyServerTime;
            } else if (payload.size() >= sizeof(PING_COMMAND)) {
                PING_COMMAND received;
                std::memcpy(&received,
                            payload.data(),
                            sizeof(received));
                ping.m_dwTime = received.m_dwTime;
            } else {
                ping.m_dwTime =
                    static_cast<uint32_t>(std::time(nullptr));
            }
            sendEncryptedPacket(socket,
                                state.sendKey,
                                &ping,
                                sizeof(ping));
        }
    }

    closeSocket(socket);
    std::lock_guard<std::mutex> lock(m_clientSocketsMutex);
    m_clientSockets.erase(
        std::remove(m_clientSockets.begin(), m_clientSockets.end(), socket),
        m_clientSockets.end());
}
