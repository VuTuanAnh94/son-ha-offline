
#include "../../gameui/Uiglobaldata.h"
#include "UiglobaldataVN.h"
#include <gamecore/KPlayer.h>
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
#include <dirent.h>
#endif

std::string InitAuto(char* path)
{
	std::string  clientSaveDir = creatAutoPlayDir("jx50ai/autoset");

	CreateFolder(path);

	if (!isFileExist(path))
	{
		copyData("jx50ai/autobasic.ini", path);
	}

	char* copydst[6] = { SCHEME_INI_AUTO_NEED_PICKUP,SCHEME_INI_AUTO_USE_ITEM_DOUBLE,SCHEME_INI_AUTO_DONT_NEED_PICKUP,SCHEME_INI_AUTO_NEED_SELL,SCHEME_INI_AUTO_AVOID_TEAM,FILE_ITEM_ATTRIB_AND_NAME };
	char* copysrc[6] = { "jx50ai/itemName.txt","jx50ai/itemUseName.txt","jx50ai/itemDontNeedName.txt","jx50ai/itemSellName.txt","jx50ai/teamAvoidName.txt","jx50ai/itemNameAttr.txt" };
	for (int i = 0; i < 6; i++)
	{
		if (!isFileExist(copydst[i]))
		{
			//copyData(copysrc[i], copydst[i]);//-- /storage/emulated/0/Download/com.konis.jx1m.cocos.mobile/jx50ai/
			copyFileResource(copysrc[i], copydst[i]);//-- /data/user/0/com.konis.jx1m.cocos.mobile/files/jx50ai/
		}
	}
	return clientSaveDir;
}
std::string  creatAutoPlayDir(std::string nTempPath)
{
	//std::string m_TempDir = CCFileUtils::sharedFileUtils()->getWritablePath();
	//std::string m_TempDir = m_SDcardDirPath.c_str();
	std::string m_TempDir = getTempDirectory();
	m_TempDir += nTempPath;
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)

	DIR* pDir = opendir(m_TempDir.c_str());
	if (!pDir)
	{
		mkdir(m_TempDir.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);
	}
#else
	if ((GetFileAttributesA(m_TempDir.c_str())) == INVALID_FILE_ATTRIBUTES)
	{
		CreateDirectoryA(m_TempDir.c_str(), 0);
	}
#endif
	return m_TempDir;
}

int CreateFolder(char* nPath)
{
	char tPath[255];
	if (nPath[0] == '/' || nPath[0] == '\\')
	{
		nPath[0] = '/';
		nPath++;
	}

	for (size_t i = 1; i < strlen(nPath); i++)
	{
		if (nPath[i] == '\\') nPath[i] = '/';
		if (nPath[i] == '/')
		{
			memcpy(tPath, nPath, i);
			tPath[i] = 0;
			char nTempDir[256];
			ZeroMemory(nTempDir, sizeof(nTempDir));
			t_sprintf(nTempDir, "%s%s", m_SDcardDirPath.c_str(), tPath);
#ifdef WIN32 //����·��
			_wmkdir((wchar_t*)nTempDir);//tPath
#else
			//DIR *pDir = NULL;
			//pDir = opendir(nTempDir);
			//if (!pDir)
			mkdir(nTempDir, S_IRWXU | S_IRWXG | S_IRWXO);
			//else
			//closedir(pDir);
#endif
		}
	}
	return true;
}


int DelFile(char* nPath)
{
    // Sau khi tạo folder, tiến hành xóa file config.ini (nếu có)
	char nTempDir[256];
	ZeroMemory(nTempDir, sizeof(nTempDir));
	std::string m_TempRootPath = getTempDirectory();
	t_sprintf(nTempDir, "%s%s", m_TempRootPath.c_str(), nPath);
    if (remove(nTempDir) != 0)
    {
		//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Lỗi khi xóa file config.ini");
        // Có thể trả về mã lỗi nếu cần
    }
    else
    {
		//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Xóa file config.ini thành công");
    }
    return true;
}

bool isFileExist(const char* pFileName, bool iscreate)
{
	if (!pFileName) return false;

	//std::string filePath = CCFileUtils::sharedFileUtils()->getWritablePath();
	//std::string filePath = m_SDcardDirPath.c_str();
	
	std::string filePath = getTempDirectory();
	filePath += pFileName;

	FILE* fp = fopen(filePath.c_str(), "r");
	if (fp)
	{
		fclose(fp);
		fp = NULL;
		return true;
	}
	if (iscreate)
	{
		KTabFile txt;
		txt.CreatFile((char*)pFileName);
	}
	return iscreate;
}

void copyData(const char* SrcName, const char* DstName)
{
	std::string strPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(SrcName);//file resource
	ssize_t len = 0;
	unsigned char* data = CCFileUtils::sharedFileUtils()->getFileData(strPath.c_str(), "r", &len);
	//std::string destPath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();
	std::string destPath = getTempDirectory();
	destPath += DstName;
	FILE* fp = fopen(destPath.c_str(), "w+");
	if (fp)
	{
		fwrite(data, sizeof(unsigned char), len, fp);
		fclose(fp);
		fp = NULL;
	}
	if (data)
	{
		delete[] data;
		data = NULL;
	}
}

void copyFileResource(const char* SrcName, const char* DstName)
{
    std::string srcPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(SrcName);
    
    ssize_t len = 0;
    unsigned char* data = CCFileUtils::sharedFileUtils()->getFileData(srcPath.c_str(), "r", &len);

	char destPath[256];
	ZeroMemory(destPath, sizeof(destPath));
	std::string m_TempRootPath = getTempDirectory();
	t_sprintf(destPath, "%s%s", m_TempRootPath.c_str(), DstName);
	
    FILE* fp = fopen(destPath, "wb+");  // Sửa "w+" thành "wb" để ghi file nhị phân
    if (fp)
    {
        fwrite(data, sizeof(unsigned char), len, fp);
        fclose(fp);
        //CCLOG("DEBUG filePath File đã được sao chép: %s", destPath);
    }
    else
    {
        //CCLOG("DEBUG filePath Không thể mở file đích để ghi: %s", destPath);
    }

    delete[] data;
}

vector<string> split_str(char* phrase, string delimiter) {
	vector<string> list;
	string s = string(phrase);
	size_t pos = 0;
	string token;
	while ((pos = s.find(delimiter)) != string::npos) {
		token = s.substr(0, pos);
		list.push_back(token);
		s.erase(0, pos + delimiter.length());
	}
	list.push_back(s);
	return list;
}

std::string getTempDirectory()
{
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	return m_SDcardDirPath.c_str();  // Android: Sử dụng đường dẫn thẻ nhớ SD
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	return CCFileUtils::sharedFileUtils()->getWritablePath();  // iOS: Sử dụng thư mục có thể ghi
#else
	return CCFileUtils::sharedFileUtils()->getWritablePath();  // Mặc định trả về chuỗi rỗng nếu không phải Android/iOS
#endif
}

int32_t KSG_GetCurSec()
{
    time_t curtime;
    time(&curtime);

    struct tm timeinfo;
#ifdef _WIN32
    localtime_s(&timeinfo, &curtime);  // Windows (VS Compiler)
#else
    localtime_r(&curtime, &timeinfo);  // Linux/macOS
#endif

    // Lưu trữ dạng YYYYMMDDHH (VD: 2024040315 -> ngày 3/4/2024, 15h)
    int32_t timeCode = (timeinfo.tm_year + 1900) * 1000000 + 
                       (timeinfo.tm_mon + 1) * 10000 + 
                       timeinfo.tm_mday * 100 + 
                       timeinfo.tm_hour;
    
    return timeCode; // Trả về kiểu int32_t
}

int32_t KSG_StringGetValue(int t, int n, int p) 
{
    int r = 0, i = 0, l1 = 0, c = 0;
    if (p < 1 || p > BLOCKNUM / t) return n;

    char str[BLOCKNUM + 1], str1[BLOCKNUM], str2[BLOCKNUM];
    while (i < BLOCKNUM) { str[i] = '0'; i++; } i = 0;

    // Sử dụng sprintf thay cho itoa
    sprintf(str1, "%d", n);
    l1 = strlen(str1);
    str1[l1] = '\0';

    // Sao chép chuỗi n vào str và đảm bảo chiều dài là BLOCKNUM
    memcpy(str + (BLOCKNUM - l1), str1, l1);
    str[BLOCKNUM] = '\0';

    while (str[i]) {
        if (p * t - t == i) {
            while (c < t) { str2[c] = str[i + c]; c++; }
            str2[t] = '\0';
            break;
        }
        i++;
    }

    r = atoi(str2);
    return r;
}