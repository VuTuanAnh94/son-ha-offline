//---------------------------------------------------------------------------
// Sword3 Engine (c) 1999-2000 by Kingsoft
//
// File:	KPakList.cpp
// Date:	2000.08.08
// Code:	WangWei(Daphnis)
// Desc:	Pack Data List Class
//---------------------------------------------------------------------------
//#include <windows.h>
//#include "KWin32.h"
//#include "KDebug.h"
#include "KStrBase.h"
#include "KFilePath.h"
#include "KIniFile.h"
#include "KPakList.h"
#include "KGbktoUtf8.h"
#include "../gameui/Uiglobaldata.h"
#include <cstring>
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "platform/android/jni/JniHelper.h"
#include <jni.h>
#endif
#ifdef WIN32
#include "../gamecore/KLogFile.h"
extern  CLogFile        g_LogFile;
#endif
//#include "crtdbg.h"

//---------------------------------------------------------------------------
KPakList* g_pPakList = NULL;

//---------------------------------------------------------------------------
// 功能:	购造函数
//---------------------------------------------------------------------------
KPakList::KPakList()
{
	g_pPakList   = this;
	m_nPakNumber = 0;
}

//---------------------------------------------------------------------------
// 功能:	分造函数
//---------------------------------------------------------------------------
KPakList::~KPakList()
{
	Close();
}

//---------------------------------------------------------------------------
// 功能:	关闭所有文件
//---------------------------------------------------------------------------
void KPakList::Close()
{
	for (int i = 0; i < m_nPakNumber; ++i)
	{
		if (m_PakFilePtrList[i])
		{
			delete m_PakFilePtrList[i];
			m_PakFilePtrList[i]=NULL;
		}
	}
	m_nPakNumber = 0;
}

//---------------------------------------------------------------------------
// 功能:	在所有包中扫描指定子文件
// 参数:	uId			文件名ID
//			ElemRef		用于存放（传出）文件信息
// 返回:	是否成功找到
//---------------------------------------------------------------------------
bool KPakList::pFindElemFileA(unsigned long uId, XPackElemFileRef& ElemRef)
{
	bool bFounded = false;
	for (int i = 0; i < m_nPakNumber; ++i)
	{
		if (m_PakFilePtrList[i]->XFindElemFile(uId, ElemRef))  //查找读取包内文件
		{
			bFounded = true;
			break;
		}
	}
	return bFounded;
}

//---------------------------------------------------------------------------
// 功能:	把文件名转换为包中的id
// 参数:	pszFileName	文件名
// 返回:	文件名对应的包中的id
//---------------------------------------------------------------------------
unsigned long KPakList::FileNameToId(const char* pszFileName)
{
	//_ASSERT(pszFileName && pszFileName[0]);
	if  (!pszFileName && !pszFileName[0])
		return 0;

	unsigned long id = 0;
	const char *ptr = pszFileName;
	int index = 0;
	while(*ptr)
	{
		if(*ptr >= 'A' && *ptr <= 'Z') 
			id = (id + (++index) * (*ptr + 'a' - 'A')) % 0x8000000b * 0xffffffef;
		else 
		    id = (id + (++index) * (*ptr)) % 0x8000000b * 0xffffffef;
		ptr++;
	}
	return (id ^ 0x12345678);
}

//---------------------------------------------------------------------------
// 功能:	在所有包中扫描指定文件
// 参数:	pszFileName	文件名
//			ElemRef	用于存放（传出）文件信息
// 返回:	是否成功找到
//---------------------------------------------------------------------------
bool KPakList::pFindElemFile(char* pszFileName, XPackElemFileRef& ElemRef)
{
	bool bFounded = false;
	if (pszFileName && pszFileName[0])
	{
		char szPackName[256];
		ZeroMemory(szPackName,sizeof(szPackName));
		#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
			szPackName[0] = '\\';
		#else
			szPackName[0] = '\\';
		#endif
		g_GetPackPath(szPackName + 1, (char*)pszFileName);//合并路径 去除.. 转换小写
		unsigned long uId = 0;
		uId      = g_FileName2Id(szPackName);
		bFounded = pFindElemFileA(uId, ElemRef);
	}
	return bFounded;
}

//--------------------------------------------------------------------
// 功能:	Open package ini file
// 参数:	char* filename
// 返回:	BOOL
//---------------------------------------------------------------------------
int KPakList::Open(char* pPakListFile,int nKind)
{
	g_pPakList = NULL;
	Close();

	KIniFile IniFile;
	#define	SECTION "Package"
	bool bResult = false;
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	cocos2d::JniMethodInfo externalFilesMethod;
	if (cocos2d::JniHelper::getStaticMethodInfo(
			externalFilesMethod,
			"com/sonha/offline/AppActivity",
			"getExternalFilesPath",
			"()Ljava/lang/String;")) {
		jstring path = static_cast<jstring>(
			externalFilesMethod.env->CallStaticObjectMethod(
				externalFilesMethod.classID,
				externalFilesMethod.methodID));
		if (path) {
			const char* utfPath =
				externalFilesMethod.env->GetStringUTFChars(path, nullptr);
			if (utfPath) {
				char externalPackagePaths[2][MAX_PATH];
				t_sprintf(externalPackagePaths[0], "%s/package.ini", utfPath);
				t_sprintf(externalPackagePaths[1], "%s/data/package.ini", utfPath);
				for (int i = 0; i < 2; ++i) {
					if (IniFile.Load(externalPackagePaths[i])) {
						pPakListFile = externalPackagePaths[i];
						break;
					}
					IniFile.Clear();
				}
				externalFilesMethod.env->ReleaseStringUTFChars(path, utfPath);
			}
			externalFilesMethod.env->DeleteLocalRef(path);
		}
		externalFilesMethod.env->DeleteLocalRef(externalFilesMethod.classID);
	}
#endif
	if (IniFile.Load(pPakListFile)) //加载本地的 packpage.ini
	{
		//ccMessageBox_new(pPakListFile,"KPakList::Open::IniFile.Load");

		char szBuffer[32]={0}, szKey[32]={0}, szFile[MAX_PATH]={0};

		if (IniFile.GetString(SECTION, "Path","\\data", szBuffer, sizeof(szBuffer)))
		{
#ifndef WIN32
			//strcat(szBuffer,"");
			strcpy(szBuffer,"/data");
#endif 
			g_GetFullPath(szFile, szBuffer);
			//MessageBox(NULL, szFile,"Information",MB_OK | MB_ICONEXCLAMATION);
			//ccMessageBox_new(szFile,"IniFile.GetString");

			int nNameStartPos = strlen(szFile);
			if (szFile[nNameStartPos - 1] != '\\' || szFile[nNameStartPos - 1] != '/')
			{
				#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
					szFile[nNameStartPos++] = '\\';
				#else
					szFile[nNameStartPos++] = '/';
				#endif

				szFile[nNameStartPos] = 0;
			}

			for (int i = 0; i < MAX_PAK; ++i)   //PAK数量限制
			{
				//itoa(i, szKey, 10);
				t_sprintf(szKey,"%d",i);

				if (!IniFile.GetString(SECTION,szKey,"", szBuffer, sizeof(szBuffer)))
					continue;
				
				if (szBuffer[0] == 0)
					continue;

				strcpy(szFile + nNameStartPos, szBuffer);
				m_PakFilePtrList[m_nPakNumber] = new XPackFile;  //分配内存

				//printf("--(%s)PAK包分配内存:%u b..--\n",szBuffer,sizeof(XPackFile));
					
				if (m_PakFilePtrList[m_nPakNumber])
				{
					if (m_PakFilePtrList[m_nPakNumber]->Open(szFile, m_nPakNumber)) //检测是否能打开PAK包
					{
						t_sprintf(m_PakFilePtrList[m_nPakNumber]->nPakPageName, "%s", szBuffer);
						m_nPakNumber++;
					}
					else
					{
						delete (m_PakFilePtrList[m_nPakNumber]);
						m_PakFilePtrList[m_nPakNumber]=NULL;
					}
				}
			}
			bResult = true;
		}
	}
	 IniFile.Clear();
	if (m_nPakNumber > 0)
		g_pPakList = this;
	else
		g_pPakList = NULL;
	return m_nPakNumber;
}

//读取包内的子文件
int KPakList::ElemFileRead(XPackElemFileRef& ElemRef,void* pBuffer, unsigned uSize)
{
	if (!g_pPakList || pBuffer == NULL)
		return 0;
	if (ElemRef.nPackIndex >= 0 && ElemRef.nPackIndex < m_nPakNumber)
		return m_PakFilePtrList[ElemRef.nPackIndex]->XElemFileRead(ElemRef, pBuffer, uSize);

	//MessageBox(NULL,"包中找不到文件A","Information",MB_OK | MB_ICONEXCLAMATION);
	return 0;
}

//读取spr文件头部或整个spr
SPRHEAD* KPakList::GetSprHeader(XPackElemFileRef& ElemRef, SPROFFS*& pOffsetTable)
{
	if (!g_pPakList)
		return NULL;
	if (ElemRef.nPackIndex >= 0 && ElemRef.nPackIndex < m_nPakNumber)
		return (m_PakFilePtrList[ElemRef.nPackIndex]->GetSprHeader(ElemRef, pOffsetTable));
	return NULL;
}

//读取按帧压缩的spr的一帧的数据
SPRFRAME* KPakList::GetSprFrame(int nPackIndex, SPRHEAD* pSprHeader, int nFrame,unsigned int &nSingFrameSize)
{
	if (!g_pPakList || pSprHeader == NULL)
		return NULL;
	if (nPackIndex >= 0 && nPackIndex < m_nPakNumber)
		return m_PakFilePtrList[nPackIndex]->GetSprFrame(pSprHeader, nFrame,nSingFrameSize);
	return NULL;
}

bool KPakList::pGetFilePath(char* pszFileName, XPackElemFileRef& ElemRef,int m_converType)
{
	if (!g_pPakList)
		return false;
	bool bFounded = false;
	if (pszFileName && pszFileName[0])
	{
		char szPackName[256];
		ZeroMemory(szPackName,sizeof(szPackName));
		#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
			szPackName[0] = '\\';
		#else
			szPackName[0] = '\\';
		#endif

		g_GetPackPath(szPackName + 1, (char*)pszFileName);//合并路径 去除.. 转换小写

		unsigned int uId = 0;

		switch(m_converType)
		{
		case TYPE_CONVER_ALL:
			{
				uId = g_CheckFileExist(szPackName);   //不需用药转换 只有英文数字等一个字节的文本
				bFounded = pFindElemFileA(uId, ElemRef);
				if (!bFounded)
				{
					uId = g_CheckFileExist(U2G(szPackName).c_str());  //utf8-->gbk
					bFounded = pFindElemFileA(uId, ElemRef);
					if (!bFounded)
					{
						uId = g_CheckFileExist(G2U(szPackName).c_str()); //gbk-->utf8
						bFounded = pFindElemFileA(uId, ElemRef);
					}
				}
			}
			break;
		case TYPE_CONVER_UTF2GBK:
			{//utf8-->gbk
				if (!bFounded)
				{//不转再查找一次 还找不到 就是没有的了 
					uId = g_CheckFileExist(U2G(szPackName).c_str());        //不需用药转换 只有英文数字等一个字节的文本
					bFounded = pFindElemFileA(uId, ElemRef);
				}
			}
			break;
		case TYPE_CONVER_GBK2UTF:
			{//gbk-->utf8
				if (!bFounded)
				{//不转再查找一次 还找不到 就是没有的了 
					uId = g_CheckFileExist(G2U(szPackName).c_str());        //不需用药转换 只有英文数字等一个字节的文本
					bFounded = pFindElemFileA(uId, ElemRef);
				}
			}
			break;
		default:
			{
				if (!bFounded)
				{//不转再查找一次 还找不到 就是没有的了 
					uId = g_CheckFileExist(szPackName);        //不需用药转换 只有英文数字等一个字节的文本
					bFounded = pFindElemFileA(uId, ElemRef);
				}
			}
			break;
		}
	}

#ifdef WIN32
	char nTmep[512];
	ZeroMemory(nTmep, sizeof(nTmep));
	if (bFounded)
	{//找到了输出日志	
		t_sprintf(nTmep,"%s\t%d\t%s", pszFileName, ElemRef.nPackIndex, m_PakFilePtrList[ElemRef.nPackIndex]->nPakPageName);
		g_LogFile.gTraceLogFile(nTmep,strlen(nTmep), NULL);
	}
	else
	{//没有找到的
		t_sprintf(nTmep, "%s\t%d\t%s", pszFileName,0, "nulldata");
		g_LogFile.gTraceLogFile(nTmep, strlen(nTmep), NULL);
	}
#endif 

	return bFounded;
}
