#include "OfflineDBManager.h"

#include "cocos2d.h"
#include <zlib.h>

#include <cstdio>
#include <cstring>
#include <ctime>
#include <fstream>
#include <vector>
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include <sys/stat.h>
#include <errno.h>
#endif

USING_NS_CC;

namespace {

#pragma pack(push, 1)
struct SaveHeader {
    char signature[12];
    std::uint32_t payloadSize;
    std::uint32_t checksum;
    std::uint32_t compressedSize;
};
#pragma pack(pop)

const char SAVE_SIGNATURE[] = "SONHA_SAV_V1";

std::string replaceExtensionForTemp(const std::string& path,
                                    const std::string& suffix) {
    std::string result = path;
    const std::string::size_type pos = result.find_last_of("/\\");
    if (pos == std::string::npos) {
        return result + suffix;
    }
    return result.substr(0, pos + 1) + "." +
           result.substr(pos + 1) + suffix;
}

bool readFile(const std::string& path, std::vector<unsigned char>& out) {
    std::ifstream file(path.c_str(), std::ios::binary);
    if (!file) {
        return false;
    }
    file.seekg(0, std::ios::end);
    const std::streamoff size = file.tellg();
    if (size <= 0) {
        return false;
    }
    file.seekg(0, std::ios::beg);
    out.resize(static_cast<std::size_t>(size));
    file.read(reinterpret_cast<char*>(out.data()),
              static_cast<std::streamsize>(out.size()));
    return file.good();
}

bool writeFile(const std::string& path,
               const unsigned char* data,
               std::size_t size) {
    std::ofstream file(path.c_str(), std::ios::binary | std::ios::trunc);
    if (!file) {
        return false;
    }
    file.write(reinterpret_cast<const char*>(data),
               static_cast<std::streamsize>(size));
    return file.good();
}

std::string currentTimestamp() {
    char buffer[32];
    std::time_t now = std::time(nullptr);
    std::tm localTime;
#if CC_TARGET_PLATFORM == CC_PLATFORM_WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &localTime);
    return buffer;
}

void bindBlob(sqlite3_stmt* statement,
              int index,
              const std::vector<unsigned char>& blob) {
    sqlite3_bind_blob(statement,
                      index,
                      blob.empty() ? nullptr : blob.data(),
                      static_cast<int>(blob.size()),
                      SQLITE_TRANSIENT);
}

std::vector<unsigned char> columnBlob(sqlite3_stmt* statement, int index) {
    const void* data = sqlite3_column_blob(statement, index);
    const int length = sqlite3_column_bytes(statement, index);
    std::vector<unsigned char> result;
    if (data && length > 0) {
        const unsigned char* begin = static_cast<const unsigned char*>(data);
        result.assign(begin, begin + length);
    }
    return result;
}

} // namespace

OfflineDBManager::OfflineDBManager()
: m_db(nullptr),
  m_dbPath("") {}

OfflineDBManager::~OfflineDBManager() {
    closeDB();
}

bool OfflineDBManager::openDB() {
    if (m_db) {
        return true;
    }
    if (m_dbPath.empty()) {
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
        const std::string sonHaDir = "/storage/emulated/0/Download/SonHaOffline/";
        if (mkdir("/storage/emulated/0/Download", 0755) == -1 &&
            errno != EEXIST) {
            m_dbPath = FileUtils::getInstance()->getWritablePath() +
                       "offline_save.db";
        } else {
            if (mkdir(sonHaDir.c_str(), 0755) == -1 &&
                errno != EEXIST) {
                m_dbPath = FileUtils::getInstance()->getWritablePath() +
                           "offline_save.db";
            } else {
                m_dbPath = sonHaDir + "offline_save.db";
            }
        }
#else
        m_dbPath = FileUtils::getInstance()->getWritablePath() + "offline_save.db";
#endif
    }

    int sqliteResult = sqlite3_open_v2(m_dbPath.c_str(),
                                       &m_db,
                                       SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
                                       nullptr);
#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
    if (sqliteResult != SQLITE_OK) {
        const std::string fallbackPath =
            FileUtils::getInstance()->getWritablePath() + "offline_save.db";
        if (m_db) {
            sqlite3_close(m_db);
            m_db = nullptr;
        }
        m_dbPath = fallbackPath;
        sqliteResult = sqlite3_open_v2(m_dbPath.c_str(),
                                       &m_db,
                                       SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
                                       nullptr);
    }
#endif
    if (sqliteResult != SQLITE_OK) {
        if (m_db) {
            sqlite3_close(m_db);
            m_db = nullptr;
        }
        return false;
    }

    sqlite3_busy_timeout(m_db, 5000);
    sqlite3_exec(m_db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
    sqlite3_exec(m_db, "PRAGMA journal_mode = WAL;", nullptr, nullptr, nullptr);
    return initializeSchema();
}

void OfflineDBManager::closeDB() {
    if (m_db) {
        sqlite3_close_v2(m_db);
        m_db = nullptr;
    }
}

bool OfflineDBManager::isOpen() const {
    return m_db != nullptr;
}

std::string OfflineDBManager::getDBPath() const {
    return m_dbPath;
}

bool OfflineDBManager::executeSql(const char* sql) {
    if (!m_db) {
        return false;
    }
    char* error = nullptr;
    const int result = sqlite3_exec(m_db, sql, nullptr, nullptr, &error);
    if (result != SQLITE_OK) {
        sqlite3_free(error);
        return false;
    }
    return true;
}

bool OfflineDBManager::initializeSchema() {
    static const char* schema =
        "CREATE TABLE IF NOT EXISTS accounts("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "account TEXT NOT NULL UNIQUE,"
        "password_md5 TEXT NOT NULL,"
        "vip_level INTEGER NOT NULL DEFAULT 0,"
        "xu INTEGER NOT NULL DEFAULT 0,"
        "created_at TEXT NOT NULL);"

        "CREATE TABLE IF NOT EXISTS characters("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "account_id INTEGER NOT NULL,"
        "name TEXT NOT NULL UNIQUE,"
        "gender INTEGER NOT NULL DEFAULT 0,"
        "series INTEGER NOT NULL DEFAULT 0,"
        "faction_id INTEGER NOT NULL DEFAULT 0,"
        "level INTEGER NOT NULL DEFAULT 1,"
        "exp INTEGER NOT NULL DEFAULT 0,"
        "map_id INTEGER NOT NULL DEFAULT 0,"
        "pos_x INTEGER NOT NULL DEFAULT 0,"
        "pos_y INTEGER NOT NULL DEFAULT 0,"
        "money_bag INTEGER NOT NULL DEFAULT 0,"
        "money_box INTEGER NOT NULL DEFAULT 0,"
        "str INTEGER NOT NULL DEFAULT 0,"
        "dex INTEGER NOT NULL DEFAULT 0,"
        "vit INTEGER NOT NULL DEFAULT 0,"
        "eng INTEGER NOT NULL DEFAULT 0,"
        "remain_point INTEGER NOT NULL DEFAULT 0,"
        "skill_point INTEGER NOT NULL DEFAULT 0,"
        "repute INTEGER NOT NULL DEFAULT 0,"
        "fuyuan INTEGER NOT NULL DEFAULT 0,"
        "reborn INTEGER NOT NULL DEFAULT 0,"
        "updated_at TEXT NOT NULL,"
        "FOREIGN KEY(account_id) REFERENCES accounts(id) ON DELETE CASCADE);"

        "CREATE TABLE IF NOT EXISTS character_items("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "char_id INTEGER NOT NULL,"
        "equip_place INTEGER NOT NULL DEFAULT 0,"
        "grid_x INTEGER NOT NULL DEFAULT 0,"
        "grid_y INTEGER NOT NULL DEFAULT 0,"
        "genre INTEGER NOT NULL DEFAULT 0,"
        "detail INTEGER NOT NULL DEFAULT 0,"
        "particular INTEGER NOT NULL DEFAULT 0,"
        "level INTEGER NOT NULL DEFAULT 0,"
        "series INTEGER NOT NULL DEFAULT 0,"
        "rand_seed INTEGER NOT NULL DEFAULT 0,"
        "magic_attrib_blob BLOB,"
        "FOREIGN KEY(char_id) REFERENCES characters(id) ON DELETE CASCADE);"

        "CREATE TABLE IF NOT EXISTS character_skills("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "char_id INTEGER NOT NULL,"
        "skill_id INTEGER NOT NULL,"
        "skill_level INTEGER NOT NULL DEFAULT 0,"
        "skill_exp INTEGER NOT NULL DEFAULT 0,"
        "UNIQUE(char_id, skill_id),"
        "FOREIGN KEY(char_id) REFERENCES characters(id) ON DELETE CASCADE);"

        "CREATE TABLE IF NOT EXISTS character_tasks("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "char_id INTEGER NOT NULL,"
        "task_id INTEGER NOT NULL,"
        "task_value INTEGER NOT NULL DEFAULT 0,"
        "UNIQUE(char_id, task_id),"
        "FOREIGN KEY(char_id) REFERENCES characters(id) ON DELETE CASCADE);"

        "CREATE TABLE IF NOT EXISTS companion_bots("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "char_id INTEGER NOT NULL,"
        "bot_name TEXT NOT NULL,"
        "gender INTEGER NOT NULL DEFAULT 0,"
        "series INTEGER NOT NULL DEFAULT 0,"
        "faction_id INTEGER NOT NULL DEFAULT 0,"
        "level INTEGER NOT NULL DEFAULT 1,"
        "equip_blob BLOB,"
        "skill_blob BLOB,"
        "is_active INTEGER NOT NULL DEFAULT 1,"
        "FOREIGN KEY(char_id) REFERENCES characters(id) ON DELETE CASCADE);";

    return executeSql(schema);
}

bool OfflineDBManager::loginOrRegisterAccount(
    const std::string& account,
    const std::string& passwordMd5,
    OfflineAccount& outAccount) {
    if (!m_db || account.empty() || passwordMd5.empty()) {
        return false;
    }

    sqlite3_stmt* statement = nullptr;
    const char* selectSql =
        "SELECT id, account, password_md5, vip_level, xu, created_at "
        "FROM accounts WHERE account = ?1;";
    if (sqlite3_prepare_v2(m_db, selectSql, -1, &statement, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(statement, 1, account.c_str(), -1, SQLITE_TRANSIENT);
    const int selectResult = sqlite3_step(statement);
    if (selectResult == SQLITE_ROW) {
        const char* storedPassword =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 2));
        const bool validPassword =
            storedPassword && passwordMd5 == storedPassword;
        if (validPassword) {
            outAccount.id = sqlite3_column_int64(statement, 0);
            outAccount.account = account;
            outAccount.passwordMd5 = storedPassword;
            outAccount.vipLevel = sqlite3_column_int(statement, 3);
            outAccount.xu = sqlite3_column_int64(statement, 4);
            const char* created =
                reinterpret_cast<const char*>(sqlite3_column_text(statement, 5));
            outAccount.createdAt = created ? created : "";
        }
        sqlite3_finalize(statement);
        return validPassword;
    }
    sqlite3_finalize(statement);

    statement = nullptr;
    const char* insertSql =
        "INSERT INTO accounts(account, password_md5, vip_level, xu, created_at) "
        "VALUES(?1, ?2, 0, 0, ?3);";
    if (sqlite3_prepare_v2(m_db, insertSql, -1, &statement, nullptr) != SQLITE_OK) {
        return false;
    }
    const std::string timestamp = currentTimestamp();
    sqlite3_bind_text(statement, 1, account.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 2, passwordMd5.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_text(statement, 3, timestamp.c_str(), -1, SQLITE_TRANSIENT);
    const bool inserted = sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    if (!inserted) {
        return false;
    }

    outAccount.id = sqlite3_last_insert_rowid(m_db);
    outAccount.account = account;
    outAccount.passwordMd5 = passwordMd5;
    outAccount.vipLevel = 0;
    outAccount.xu = 0;
    outAccount.createdAt = timestamp;
    return true;
}

std::vector<OfflineRole> OfflineDBManager::getRoleListByAccount(
    std::int64_t accountId) {
    std::vector<OfflineRole> roles;
    if (!m_db) {
        return roles;
    }

    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "SELECT id, account_id, name, gender, series, faction_id, level, exp,"
        "map_id, pos_x, pos_y, money_bag, money_box, str, dex, vit, eng,"
        "remain_point, skill_point, repute, fuyuan, reborn, updated_at "
        "FROM characters WHERE account_id = ?1 ORDER BY id;";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return roles;
    }
    sqlite3_bind_int64(statement, 1, accountId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        OfflineRole role;
        role.id = sqlite3_column_int64(statement, 0);
        role.accountId = sqlite3_column_int64(statement, 1);
        const char* name =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 2));
        role.name = name ? name : "";
        role.gender = sqlite3_column_int(statement, 3);
        role.series = sqlite3_column_int(statement, 4);
        role.factionId = sqlite3_column_int(statement, 5);
        role.level = sqlite3_column_int(statement, 6);
        role.exp = sqlite3_column_int64(statement, 7);
        role.mapId = sqlite3_column_int(statement, 8);
        role.posX = sqlite3_column_int(statement, 9);
        role.posY = sqlite3_column_int(statement, 10);
        role.moneyBag = sqlite3_column_int64(statement, 11);
        role.moneyBox = sqlite3_column_int64(statement, 12);
        role.str = sqlite3_column_int(statement, 13);
        role.dex = sqlite3_column_int(statement, 14);
        role.vit = sqlite3_column_int(statement, 15);
        role.eng = sqlite3_column_int(statement, 16);
        role.remainPoint = sqlite3_column_int(statement, 17);
        role.skillPoint = sqlite3_column_int(statement, 18);
        role.repute = sqlite3_column_int(statement, 19);
        role.fuyuan = sqlite3_column_int(statement, 20);
        role.reborn = sqlite3_column_int(statement, 21);
        const char* updated =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 22));
        role.updatedAt = updated ? updated : "";
        roles.push_back(role);
    }
    sqlite3_finalize(statement);
    return roles;
}

std::int64_t OfflineDBManager::createNewRole(
    std::int64_t accountId,
    const std::string& name,
    int gender,
    int series,
    int factionId,
    int level,
    int mapId,
    int posX,
    int posY) {
    if (!m_db || name.empty()) {
        return 0;
    }

    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "INSERT INTO characters(account_id, name, gender, series, faction_id,"
        "level, exp, map_id, pos_x, pos_y, money_bag, money_box,"
        "str, dex, vit, eng, remain_point, skill_point, repute, fuyuan,"
        "reborn, updated_at)"
        "VALUES(?1, ?2, ?3, ?4, ?5, ?6, 0, ?7, ?8, ?9, 0, 0,"
        "0, 0, 0, 0, 0, 0, 0, 0, 0, ?10);";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return 0;
    }
    sqlite3_bind_int64(statement, 1, accountId);
    sqlite3_bind_text(statement, 2, name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(statement, 3, gender);
    sqlite3_bind_int(statement, 4, series);
    sqlite3_bind_int(statement, 5, factionId);
    sqlite3_bind_int(statement, 6, level);
    sqlite3_bind_int(statement, 7, mapId);
    sqlite3_bind_int(statement, 8, posX);
    sqlite3_bind_int(statement, 9, posY);
    const std::string timestamp = currentTimestamp();
    sqlite3_bind_text(statement, 10, timestamp.c_str(), -1, SQLITE_TRANSIENT);
    const bool inserted = sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    return inserted ? sqlite3_last_insert_rowid(m_db) : 0;
}

bool OfflineDBManager::loadRoleDetail(std::int64_t charId, OfflineRole& outRole) {
    std::vector<OfflineRole> roles;
    if (!m_db) {
        return false;
    }
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "SELECT id, account_id, name, gender, series, faction_id, level, exp,"
        "map_id, pos_x, pos_y, money_bag, money_box, str, dex, vit, eng,"
        "remain_point, skill_point, repute, fuyuan, reborn, updated_at "
        "FROM characters WHERE id = ?1;";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_int64(statement, 1, charId);
    if (sqlite3_step(statement) != SQLITE_ROW) {
        sqlite3_finalize(statement);
        return false;
    }
    outRole.id = sqlite3_column_int64(statement, 0);
    outRole.accountId = sqlite3_column_int64(statement, 1);
    const char* name =
        reinterpret_cast<const char*>(sqlite3_column_text(statement, 2));
    outRole.name = name ? name : "";
    outRole.gender = sqlite3_column_int(statement, 3);
    outRole.series = sqlite3_column_int(statement, 4);
    outRole.factionId = sqlite3_column_int(statement, 5);
    outRole.level = sqlite3_column_int(statement, 6);
    outRole.exp = sqlite3_column_int64(statement, 7);
    outRole.mapId = sqlite3_column_int(statement, 8);
    outRole.posX = sqlite3_column_int(statement, 9);
    outRole.posY = sqlite3_column_int(statement, 10);
    outRole.moneyBag = sqlite3_column_int64(statement, 11);
    outRole.moneyBox = sqlite3_column_int64(statement, 12);
    outRole.str = sqlite3_column_int(statement, 13);
    outRole.dex = sqlite3_column_int(statement, 14);
    outRole.vit = sqlite3_column_int(statement, 15);
    outRole.eng = sqlite3_column_int(statement, 16);
    outRole.remainPoint = sqlite3_column_int(statement, 17);
    outRole.skillPoint = sqlite3_column_int(statement, 18);
    outRole.repute = sqlite3_column_int(statement, 19);
    outRole.fuyuan = sqlite3_column_int(statement, 20);
    outRole.reborn = sqlite3_column_int(statement, 21);
    const char* updated =
        reinterpret_cast<const char*>(sqlite3_column_text(statement, 22));
    outRole.updatedAt = updated ? updated : "";
    sqlite3_finalize(statement);
    return true;
}

bool OfflineDBManager::saveRoleDetail(const OfflineRole& role) {
    if (!m_db || role.id <= 0) {
        return false;
    }
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "UPDATE characters SET name=?1, gender=?2, series=?3, faction_id=?4,"
        "level=?5, exp=?6, map_id=?7, pos_x=?8, pos_y=?9,"
        "money_bag=?10, money_box=?11, str=?12, dex=?13, vit=?14, eng=?15,"
        "remain_point=?16, skill_point=?17, repute=?18, fuyuan=?19,"
        "reborn=?20, updated_at=?21 WHERE id=?22;";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return false;
    }
    sqlite3_bind_text(statement, 1, role.name.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int(statement, 2, role.gender);
    sqlite3_bind_int(statement, 3, role.series);
    sqlite3_bind_int(statement, 4, role.factionId);
    sqlite3_bind_int(statement, 5, role.level);
    sqlite3_bind_int64(statement, 6, role.exp);
    sqlite3_bind_int(statement, 7, role.mapId);
    sqlite3_bind_int(statement, 8, role.posX);
    sqlite3_bind_int(statement, 9, role.posY);
    sqlite3_bind_int64(statement, 10, role.moneyBag);
    sqlite3_bind_int64(statement, 11, role.moneyBox);
    sqlite3_bind_int(statement, 12, role.str);
    sqlite3_bind_int(statement, 13, role.dex);
    sqlite3_bind_int(statement, 14, role.vit);
    sqlite3_bind_int(statement, 15, role.eng);
    sqlite3_bind_int(statement, 16, role.remainPoint);
    sqlite3_bind_int(statement, 17, role.skillPoint);
    sqlite3_bind_int(statement, 18, role.repute);
    sqlite3_bind_int(statement, 19, role.fuyuan);
    sqlite3_bind_int(statement, 20, role.reborn);
    const std::string timestamp = currentTimestamp();
    sqlite3_bind_text(statement, 21, timestamp.c_str(), -1, SQLITE_TRANSIENT);
    sqlite3_bind_int64(statement, 22, role.id);
    const bool saved = sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    return saved;
}

bool OfflineDBManager::saveRoleItems(
    std::int64_t charId,
    const std::vector<OfflineItem>& items) {
    if (!m_db) {
        return false;
    }
    sqlite3_exec(m_db, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr);
    sqlite3_exec(m_db,
                 ("DELETE FROM character_items WHERE char_id = "
                  + std::to_string(charId)
                  + ";").c_str(),
                 nullptr,
                 nullptr,
                 nullptr);

    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "INSERT INTO character_items(char_id,equip_place,grid_x,grid_y,"
        "genre,detail,particular,level,series,rand_seed,magic_attrib_blob)"
        "VALUES(?1,?2,?3,?4,?5,?6,?7,?8,?9,?10,?11);";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        sqlite3_exec(m_db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }

    bool success = true;
    for (std::vector<OfflineItem>::const_iterator item = items.begin();
         item != items.end();
         ++item) {
        sqlite3_reset(statement);
        sqlite3_clear_bindings(statement);
        sqlite3_bind_int64(statement, 1, charId);
        sqlite3_bind_int(statement, 2, item->equipPlace);
        sqlite3_bind_int(statement, 3, item->gridX);
        sqlite3_bind_int(statement, 4, item->gridY);
        sqlite3_bind_int(statement, 5, item->genre);
        sqlite3_bind_int(statement, 6, item->detail);
        sqlite3_bind_int(statement, 7, item->particular);
        sqlite3_bind_int(statement, 8, item->level);
        sqlite3_bind_int(statement, 9, item->series);
        sqlite3_bind_int64(statement, 10, item->randSeed);
        bindBlob(statement, 11, item->magicAttribBlob);
        if (sqlite3_step(statement) != SQLITE_DONE) {
            success = false;
            break;
        }
    }
    sqlite3_finalize(statement);
    sqlite3_exec(m_db,
                 success ? "COMMIT;" : "ROLLBACK;",
                 nullptr,
                 nullptr,
                 nullptr);
    return success;
}

std::vector<OfflineItem> OfflineDBManager::loadRoleItems(std::int64_t charId) {
    std::vector<OfflineItem> items;
    if (!m_db) {
        return items;
    }
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "SELECT id,char_id,equip_place,grid_x,grid_y,genre,detail,"
        "particular,level,series,rand_seed,magic_attrib_blob "
        "FROM character_items WHERE char_id=?1 "
        "ORDER BY equip_place,grid_y,grid_x;";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return items;
    }
    sqlite3_bind_int64(statement, 1, charId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        OfflineItem item;
        item.id = sqlite3_column_int64(statement, 0);
        item.charId = sqlite3_column_int64(statement, 1);
        item.equipPlace = sqlite3_column_int(statement, 2);
        item.gridX = sqlite3_column_int(statement, 3);
        item.gridY = sqlite3_column_int(statement, 4);
        item.genre = sqlite3_column_int(statement, 5);
        item.detail = sqlite3_column_int(statement, 6);
        item.particular = sqlite3_column_int(statement, 7);
        item.level = sqlite3_column_int(statement, 8);
        item.series = sqlite3_column_int(statement, 9);
        item.randSeed = sqlite3_column_int64(statement, 10);
        item.magicAttribBlob = columnBlob(statement, 11);
        items.push_back(item);
    }
    sqlite3_finalize(statement);
    return items;
}

bool OfflineDBManager::saveCharacterSkills(
    std::int64_t charId,
    const std::vector<OfflineSkill>& skills) {
    if (!m_db) {
        return false;
    }
    sqlite3_exec(m_db, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr);
    sqlite3_exec(m_db,
                 ("DELETE FROM character_skills WHERE char_id = " +
                  std::to_string(charId) + ";").c_str(),
                 nullptr,
                 nullptr,
                 nullptr);
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "INSERT INTO character_skills(char_id,skill_id,skill_level,skill_exp)"
        "VALUES(?1,?2,?3,?4);";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        sqlite3_exec(m_db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    bool success = true;
    for (std::vector<OfflineSkill>::const_iterator skill = skills.begin();
         skill != skills.end();
         ++skill) {
        sqlite3_reset(statement);
        sqlite3_clear_bindings(statement);
        sqlite3_bind_int64(statement, 1, charId);
        sqlite3_bind_int(statement, 2, skill->skillId);
        sqlite3_bind_int(statement, 3, skill->skillLevel);
        sqlite3_bind_int64(statement, 4, skill->skillExp);
        if (sqlite3_step(statement) != SQLITE_DONE) {
            success = false;
            break;
        }
    }
    sqlite3_finalize(statement);
    sqlite3_exec(m_db,
                 success ? "COMMIT;" : "ROLLBACK;",
                 nullptr,
                 nullptr,
                 nullptr);
    return success;
}

std::vector<OfflineSkill> OfflineDBManager::loadCharacterSkills(
    std::int64_t charId) {
    std::vector<OfflineSkill> skills;
    if (!m_db) {
        return skills;
    }
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "SELECT id,char_id,skill_id,skill_level,skill_exp "
        "FROM character_skills WHERE char_id=?1 "
        "ORDER BY skill_id;";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return skills;
    }
    sqlite3_bind_int64(statement, 1, charId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        OfflineSkill skill;
        skill.id = sqlite3_column_int64(statement, 0);
        skill.charId = sqlite3_column_int64(statement, 1);
        skill.skillId = sqlite3_column_int(statement, 2);
        skill.skillLevel = sqlite3_column_int(statement, 3);
        skill.skillExp = sqlite3_column_int64(statement, 4);
        skills.push_back(skill);
    }
    sqlite3_finalize(statement);
    return skills;
}

bool OfflineDBManager::saveCharacterTasks(
    std::int64_t charId,
    const std::vector<OfflineTask>& tasks) {
    if (!m_db) {
        return false;
    }
    sqlite3_exec(m_db, "BEGIN IMMEDIATE;", nullptr, nullptr, nullptr);
    sqlite3_exec(m_db,
                 ("DELETE FROM character_tasks WHERE char_id = " +
                  std::to_string(charId) + ";").c_str(),
                 nullptr,
                 nullptr,
                 nullptr);
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "INSERT INTO character_tasks(char_id,task_id,task_value)"
        "VALUES(?1,?2,?3);";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        sqlite3_exec(m_db, "ROLLBACK;", nullptr, nullptr, nullptr);
        return false;
    }
    bool success = true;
    for (std::vector<OfflineTask>::const_iterator task = tasks.begin();
         task != tasks.end();
         ++task) {
        sqlite3_reset(statement);
        sqlite3_clear_bindings(statement);
        sqlite3_bind_int64(statement, 1, charId);
        sqlite3_bind_int(statement, 2, task->taskId);
        sqlite3_bind_int64(statement, 3, task->taskValue);
        if (sqlite3_step(statement) != SQLITE_DONE) {
            success = false;
            break;
        }
    }
    sqlite3_finalize(statement);
    sqlite3_exec(m_db,
                 success ? "COMMIT;" : "ROLLBACK;",
                 nullptr,
                 nullptr,
                 nullptr);
    return success;
}

std::vector<OfflineTask> OfflineDBManager::loadCharacterTasks(
    std::int64_t charId) {
    std::vector<OfflineTask> tasks;
    if (!m_db) {
        return tasks;
    }
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "SELECT id,char_id,task_id,task_value "
        "FROM character_tasks WHERE char_id=?1 "
        "ORDER BY task_id;";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return tasks;
    }
    sqlite3_bind_int64(statement, 1, charId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        OfflineTask task;
        task.id = sqlite3_column_int64(statement, 0);
        task.charId = sqlite3_column_int64(statement, 1);
        task.taskId = sqlite3_column_int(statement, 2);
        task.taskValue = sqlite3_column_int64(statement, 3);
        tasks.push_back(task);
    }
    sqlite3_finalize(statement);
    return tasks;
}

bool OfflineDBManager::saveCompanionBot(const CompanionBot& bot) {
    if (!m_db) {
        return false;
    }
    sqlite3_stmt* statement = nullptr;
    if (bot.id > 0) {
        const char* sql =
            "UPDATE companion_bots SET bot_name=?1,gender=?2,series=?3,"
            "faction_id=?4,level=?5,equip_blob=?6,skill_blob=?7,is_active=?8 "
            "WHERE id=?9;";
        if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
            return false;
        }
        sqlite3_bind_text(statement, 1, bot.botName.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(statement, 2, bot.gender);
        sqlite3_bind_int(statement, 3, bot.series);
        sqlite3_bind_int(statement, 4, bot.factionId);
        sqlite3_bind_int(statement, 5, bot.level);
        bindBlob(statement, 6, bot.equipBlob);
        bindBlob(statement, 7, bot.skillBlob);
        sqlite3_bind_int(statement, 8, bot.isActive);
        sqlite3_bind_int64(statement, 9, bot.id);
    } else {
        const char* sql =
            "INSERT INTO companion_bots(char_id,bot_name,gender,series,"
            "faction_id,level,equip_blob,skill_blob,is_active)"
            "VALUES(?1,?2,?3,?4,?5,?6,?7,?8,?9);";
        if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
            return false;
        }
        sqlite3_bind_int64(statement, 1, bot.charId);
        sqlite3_bind_text(statement, 2, bot.botName.c_str(), -1, SQLITE_TRANSIENT);
        sqlite3_bind_int(statement, 3, bot.gender);
        sqlite3_bind_int(statement, 4, bot.series);
        sqlite3_bind_int(statement, 5, bot.factionId);
        sqlite3_bind_int(statement, 6, bot.level);
        bindBlob(statement, 7, bot.equipBlob);
        bindBlob(statement, 8, bot.skillBlob);
        sqlite3_bind_int(statement, 9, bot.isActive);
    }
    const bool saved = sqlite3_step(statement) == SQLITE_DONE;
    sqlite3_finalize(statement);
    return saved;
}

std::vector<CompanionBot> OfflineDBManager::loadCompanionBots(
    std::int64_t charId) {
    std::vector<CompanionBot> bots;
    if (!m_db) {
        return bots;
    }
    sqlite3_stmt* statement = nullptr;
    const char* sql =
        "SELECT id,char_id,bot_name,gender,series,faction_id,level,"
        "equip_blob,skill_blob,is_active "
        "FROM companion_bots WHERE char_id=?1 ORDER BY id;";
    if (sqlite3_prepare_v2(m_db, sql, -1, &statement, nullptr) != SQLITE_OK) {
        return bots;
    }
    sqlite3_bind_int64(statement, 1, charId);
    while (sqlite3_step(statement) == SQLITE_ROW) {
        CompanionBot bot;
        bot.id = sqlite3_column_int64(statement, 0);
        bot.charId = sqlite3_column_int64(statement, 1);
        const char* name =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 2));
        bot.botName = name ? name : "";
        bot.gender = sqlite3_column_int(statement, 3);
        bot.series = sqlite3_column_int(statement, 4);
        bot.factionId = sqlite3_column_int(statement, 5);
        bot.level = sqlite3_column_int(statement, 6);
        bot.equipBlob = columnBlob(statement, 7);
        bot.skillBlob = columnBlob(statement, 8);
        bot.isActive = sqlite3_column_int(statement, 9);
        bots.push_back(bot);
    }
    sqlite3_finalize(statement);
    return bots;
}

bool OfflineDBManager::quickCheck(const std::string& path) {
    sqlite3* database = nullptr;
    if (sqlite3_open_v2(path.c_str(),
                        &database,
                        SQLITE_OPEN_READONLY,
                        nullptr) != SQLITE_OK) {
        if (database) {
            sqlite3_close(database);
        }
        return false;
    }
    sqlite3_stmt* statement = nullptr;
    bool valid = false;
    if (sqlite3_prepare_v2(database,
                           "PRAGMA quick_check;",
                           -1,
                           &statement,
                           nullptr) == SQLITE_OK &&
        sqlite3_step(statement) == SQLITE_ROW) {
        const char* result =
            reinterpret_cast<const char*>(sqlite3_column_text(statement, 0));
        valid = result && std::strcmp(result, "ok") == 0;
    }
    if (statement) {
        sqlite3_finalize(statement);
    }
    sqlite3_close(database);
    return valid;
}

bool OfflineDBManager::createSnapshot(const std::string& snapshotPath) {
    closeDB();
    sqlite3* source = nullptr;
    sqlite3* destination = nullptr;
    bool result = false;

    if (sqlite3_open_v2(m_dbPath.c_str(),
                        &source,
                        SQLITE_OPEN_READONLY,
                        nullptr) != SQLITE_OK) {
        return openDB();
    }
    if (sqlite3_open_v2(snapshotPath.c_str(),
                        &destination,
                        SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE,
                        nullptr) == SQLITE_OK) {
        sqlite3_backup* backup = sqlite3_backup_init(destination, "main",
                                                      source, "main");
        if (backup) {
            result = sqlite3_backup_step(backup, -1) == SQLITE_DONE;
            sqlite3_backup_finish(backup);
        }
    }
    if (destination) {
        sqlite3_close(destination);
    }
    if (source) {
        sqlite3_close(source);
    }
    openDB();
    return result;
}

bool OfflineDBManager::exportSaveFile(const std::string& destPath) {
    if (destPath.empty()) {
        return false;
    }

    const std::string snapshotPath =
        replaceExtensionForTemp(destPath, ".snapshot.db");
    std::remove(snapshotPath.c_str());
    if (!createSnapshot(snapshotPath)) {
        std::remove(snapshotPath.c_str());
        return false;
    }

    std::vector<unsigned char> payload;
    if (!readFile(snapshotPath, payload)) {
        std::remove(snapshotPath.c_str());
        return false;
    }
    std::remove(snapshotPath.c_str());

    uLongf compressedCapacity =
        compressBound(static_cast<uLong>(payload.size()));
    std::vector<unsigned char> compressed(compressedCapacity);
    uLongf compressedSize = compressedCapacity;
    if (compress(compressed.data(),
                 &compressedSize,
                 payload.data(),
                 static_cast<uLong>(payload.size())) != Z_OK) {
        return false;
    }

    SaveHeader header;
    std::memset(&header, 0, sizeof(header));
    std::memcpy(header.signature, SAVE_SIGNATURE,
                sizeof(SAVE_SIGNATURE) - 1);
    header.payloadSize = static_cast<std::uint32_t>(payload.size());
    header.checksum = crc32(
        0L,
        Z_NULL,
        0);
    header.checksum = crc32(
        header.checksum,
        payload.data(),
        static_cast<uInt>(payload.size()));
    header.compressedSize = static_cast<std::uint32_t>(compressedSize);

    std::vector<unsigned char> output(sizeof(header) + compressedSize);
    std::memcpy(output.data(), &header, sizeof(header));
    if (compressedSize > 0) {
        std::memcpy(output.data() + sizeof(header),
                    compressed.data(),
                    compressedSize);
    }
    return writeFile(destPath, output.data(), output.size());
}

bool OfflineDBManager::importSaveFile(const std::string& srcPath) {
    if (srcPath.empty()) {
        return false;
    }

    std::vector<unsigned char> input;
    if (!readFile(srcPath, input) ||
        input.size() < sizeof(SaveHeader)) {
        return false;
    }

    SaveHeader header;
    std::memcpy(&header, input.data(), sizeof(header));
    if (std::memcmp(header.signature, SAVE_SIGNATURE,
                    sizeof(SAVE_SIGNATURE) - 1) != 0 ||
        header.compressedSize != input.size() - sizeof(header) ||
        header.payloadSize > 512u * 1024u * 1024u) {
        return false;
    }

    std::vector<unsigned char> payload(header.payloadSize);
    uLongf payloadSize = header.payloadSize;
    const int unzipResult = uncompress(
        payload.data(),
        &payloadSize,
        input.data() + sizeof(header),
        header.compressedSize);
    if (unzipResult != Z_OK ||
        payloadSize != header.payloadSize) {
        return false;
    }

    const std::uint32_t checksum =
        crc32(crc32(0L, Z_NULL, 0),
              payload.data(),
              static_cast<uInt>(payloadSize));
    if (checksum != header.checksum) {
        return false;
    }

    const std::string importPath =
        replaceExtensionForTemp(m_dbPath, ".import.db");
    std::remove(importPath.c_str());
    if (!writeFile(importPath, payload.data(), payload.size()) ||
        !quickCheck(importPath)) {
        std::remove(importPath.c_str());
        return false;
    }

    closeDB();
    const std::string backupPath = m_dbPath + ".bak";
    std::remove(backupPath.c_str());
    bool replaced = false;

    if (std::rename(m_dbPath.c_str(), backupPath.c_str()) == 0) {
        if (std::rename(importPath.c_str(), m_dbPath.c_str()) == 0) {
            replaced = true;
        } else {
            std::rename(backupPath.c_str(), m_dbPath.c_str());
        }
    } else {
        if (std::rename(importPath.c_str(), m_dbPath.c_str()) == 0) {
            replaced = true;
        }
    }

    if (!replaced) {
        openDB();
        return false;
    }

    std::remove(backupPath.c_str());
    return openDB();
}
