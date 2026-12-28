#ifndef OFFLINE_DB_MANAGER_H
#define OFFLINE_DB_MANAGER_H

#include <cstdint>
#include <string>
#include <vector>

#include "sqlite3.h"

struct OfflineAccount {
    std::int64_t id = 0;
    std::string account;
    std::string passwordMd5;
    int vipLevel = 0;
    std::int64_t xu = 0;
    std::string createdAt;
};

struct OfflineRole {
    std::int64_t id = 0;
    std::int64_t accountId = 0;
    std::string name;
    int gender = 0;
    int series = 0;
    int factionId = 0;
    int level = 1;
    std::int64_t exp = 0;
    int mapId = 0;
    int posX = 0;
    int posY = 0;
    std::int64_t moneyBag = 0;
    std::int64_t moneyBox = 0;
    int str = 0;
    int dex = 0;
    int vit = 0;
    int eng = 0;
    int remainPoint = 0;
    int skillPoint = 0;
    int repute = 0;
    int fuyuan = 0;
    int reborn = 0;
    std::string updatedAt;
};

struct OfflineItem {
    std::int64_t id = 0;
    std::int64_t charId = 0;
    int equipPlace = 0;
    int gridX = 0;
    int gridY = 0;
    int genre = 0;
    int detail = 0;
    int particular = 0;
    int level = 0;
    int series = 0;
    std::int64_t randSeed = 0;
    std::vector<unsigned char> magicAttribBlob;
};

struct OfflineSkill {
    std::int64_t id = 0;
    std::int64_t charId = 0;
    int skillId = 0;
    int skillLevel = 0;
    std::int64_t skillExp = 0;
};

struct OfflineTask {
    std::int64_t id = 0;
    std::int64_t charId = 0;
    int taskId = 0;
    std::int64_t taskValue = 0;
};

struct CompanionBot {
    std::int64_t id = 0;
    std::int64_t charId = 0;
    std::string botName;
    int gender = 0;
    int series = 0;
    int factionId = 0;
    int level = 1;
    std::vector<unsigned char> equipBlob;
    std::vector<unsigned char> skillBlob;
    int isActive = 1;
};

class OfflineDBManager {
public:
    OfflineDBManager();
    ~OfflineDBManager();

    bool openDB();
    void closeDB();
    bool isOpen() const;
    std::string getDBPath() const;

    bool loginOrRegisterAccount(const std::string& account,
                                const std::string& passwordMd5,
                                OfflineAccount& outAccount);

    std::vector<OfflineRole> getRoleListByAccount(std::int64_t accountId);
    std::int64_t createNewRole(std::int64_t accountId,
                               const std::string& name,
                               int gender,
                               int series,
                               int factionId = 0,
                               int level = 1,
                               int mapId = 0,
                               int posX = 0,
                               int posY = 0);

    bool loadRoleDetail(std::int64_t charId, OfflineRole& outRole);
    bool saveRoleDetail(const OfflineRole& role);

    bool saveRoleItems(std::int64_t charId,
                       const std::vector<OfflineItem>& items);
    std::vector<OfflineItem> loadRoleItems(std::int64_t charId);

    bool saveCharacterSkills(std::int64_t charId,
                             const std::vector<OfflineSkill>& skills);
    std::vector<OfflineSkill> loadCharacterSkills(std::int64_t charId);

    bool saveCharacterTasks(std::int64_t charId,
                            const std::vector<OfflineTask>& tasks);
    std::vector<OfflineTask> loadCharacterTasks(std::int64_t charId);

    bool saveCompanionBot(const CompanionBot& bot);
    std::vector<CompanionBot> loadCompanionBots(std::int64_t charId);

    bool exportSaveFile(const std::string& destPath);
    bool importSaveFile(const std::string& srcPath);

private:
    sqlite3* m_db;
    std::string m_dbPath;

    bool initializeSchema();
    bool executeSql(const char* sql);
    bool quickCheck(const std::string& path);
    bool createSnapshot(const std::string& snapshotPath);
};

#endif
