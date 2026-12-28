#ifndef OFFLINE_EMBEDDED_SERVER_H
#define OFFLINE_EMBEDDED_SERVER_H

#include <atomic>
#include <mutex>
#include <thread>
#include <vector>

#include "../engine/KbugInfo.h"

#ifdef _WIN32
using OfflineSocket = unsigned long long;
#else
using OfflineSocket = int;
#endif

class EmbeddedOfflineServer {
public:
    EmbeddedOfflineServer();
    ~EmbeddedOfflineServer();

    bool start();
    void stop();
    bool isRunning() const;

private:
    void acceptLoop();
    void clientLoop(OfflineSocket socket);

    std::atomic<bool> m_running;
    OfflineSocket m_listenSocket;
    std::thread m_acceptThread;
    std::mutex m_clientSocketsMutex;
    std::vector<OfflineSocket> m_clientSockets;
};

#endif
