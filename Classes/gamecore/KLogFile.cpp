
#include "KCore.h"

#ifdef WIN32
#include "assert.h"
#include "tchar.h"
#include "time.h"

//#ifdef _DEBUG
//#undef THIS_FILE
//static char THIS_FILE[]=__FILE__;
//#define new DEBUG_NEW
//#endif


//////////////////////////////////////////////////////////////////////

const char dirsuffix_log[] = "";
const char filesuffix_log[] = ".log";


//////////////////////////////////////////////////////////////////////
// Construction/Destruction
//////////////////////////////////////////////////////////////////////

CLogFile::CLogFile()
	: m_threshold(0), m_lBatch(0), m_hFile(INVALID_HANDLE_VALUE)
{
	nFileDwiD = 0;
	ZeroMemory(nOpendFileName,sizeof(nOpendFileName));
}

CLogFile::~CLogFile()
{
	//assert(m_threshold == 0);
	m_threshold == 0;
}


bool CLogFile::Initialize(const std::string& root, size_t threshold)
{
	if (m_threshold != 0)
		return false;

	if (threshold == 0)
		return false;


	std::string strRoot = root;
	if (!strRoot.empty())
	{
		if (*strRoot.rbegin() != CH_SEPARATOR)
			strRoot += CH_SEPARATOR;

		DWORD attr = ::GetFileAttributes(strRoot.c_str());
		if (attr == -1 || !(attr & FILE_ATTRIBUTE_DIRECTORY))
			return FALSE;
	}
	m_strRoot = strRoot;

	m_threshold = threshold;


	return true;
}

bool CLogFile::Uninitialize()
{
	if (m_hFile != INVALID_HANDLE_VALUE)
	{
		::CloseHandle(m_hFile);
		m_hFile = NULL;
	}
	m_lBatch = 0;

	m_threshold = 0;
	m_strRoot.resize(0);

	return true;
}

size_t CLogFile::TraceLog(const void* pData, size_t size,char *strDir)
{
	if (m_threshold == 0)
		return 0;

	//PrepareFile(strDir);

	if (!PrepareFile(strDir) && m_hFile == INVALID_HANDLE_VALUE)
		return FALSE;

	DWORD writesize = 0;
	if (!::WriteFile(m_hFile, pData, size, &writesize, NULL))
		return 0;

	return writesize;
}


bool CLogFile::PrepareFile(char *nDir)
{
	assert(m_threshold != 0);


	SYSTEMTIME systm;
	::GetLocalTime(&systm);

	char szDate[_MAX_PATH];
	bool IsSame = false;

	/*if (nDir)
	{
		t_sprintf(nOpendFileName, "%s", nDir);
		unsigned int nCurDw= _ccHash(nOpendFileName);
		if (nFileDwiD > 0)
		{
			if (nFileDwiD == nCurDw)
				IsSame = true;
			else
				IsSame = false;
		}
		else
			IsSame = true;

		nFileDwiD = nCurDw;

		sprintf(szDate, "%04d_%02d_%02d", systm.wYear, systm.wMonth, systm.wDay);
		std::string strTemp = m_strRoot + szDate;
		::CreateDirectory(strTemp.c_str(), NULL);
		sprintf(szDate, "%04d_%02d_%02d\\%s", systm.wYear, systm.wMonth, systm.wDay, nDir);
	}
	else*/
	{
		nFileDwiD = 0;
		sprintf(szDate, "%04d_%02d_%02d", systm.wYear, systm.wMonth, systm.wDay);
	}
	    

	std::string path;
	if ( !OpenUniDirectory(m_strRoot + szDate, &path))
		return false;
	//OpenUniDirectory(m_strRoot + szDate, &path);

	if (m_hFile != INVALID_HANDLE_VALUE)
	{
		if (m_lBatch)
			return TRUE;
		if (m_threshold == -1)
			return true;

		DWORD hisize = 0;

	//	if  (IsSame)
		{//如果和上一个相同文件夹就 检测大小
			DWORD losize = ::GetFileSize(m_hFile, &hisize);	//获取文件的大小
		    if (hisize <= 0 && losize <= m_threshold)
			  return true;
		}
	}
	//否则就新创建文件

	char szTime[_MAX_PATH];
	sprintf(szTime, "\\%02d_%02d_%02d_%03d", systm.wHour, systm.wMinute, systm.wSecond, systm.wMilliseconds);
	//sprintf(szTime, "\\%s","datafile");

	std::string file;
	HANDLE hFile = CreateUniFile(path + szTime, &file, IsSame, m_threshold);
	if (hFile == INVALID_HANDLE_VALUE)
		return false;

	if (m_hFile != INVALID_HANDLE_VALUE)
		::CloseHandle(m_hFile);

	m_hFile = hFile;


	return true;
}

unsigned int CLogFile::BeginBatch(char *strDir)
{
	if (m_threshold == 0)
		return 0;

	if (m_lBatch == -1)
		return 0;

	//PrepareFile(strDir);
	if (!PrepareFile(strDir))
		return 0;

	return ++m_lBatch;
}

unsigned int CLogFile::EndBatch()
{
	if (m_threshold == 0)
		return -1;

	if (m_lBatch == 0)
		return -1;
	return --m_lBatch;
}

bool CLogFile::IsBatched()
{
	if (m_threshold == 0)
		return false;

	return m_lBatch;
}

bool CLogFile::OpenUniDirectory(const std::string& dirname, std::string* pNewdir)
{
	assert(!dirname.empty() && *dirname.rbegin() != CH_SEPARATOR);

	std::string path = dirname + dirsuffix_log;

	DWORD attr = ::GetFileAttributes(path.c_str());
	if (attr != -1)
	{
		if (attr & FILE_ATTRIBUTE_DIRECTORY)
			goto on_skipcreate;

		for (DWORD c = 0; ; ++c)
		{
			char buff[9];
			sprintf(buff, "%08X", c);

			std::string exp = dirname;
			exp += CH_EXTSPLIT;
			exp += buff;
			exp += dirsuffix_log;
			DWORD attr2 = ::GetFileAttributes(exp.c_str());
			if (attr2 == -1)
			{
				path = exp;
				break;
			}
			else
			{
				if (attr2 & FILE_ATTRIBUTE_DIRECTORY)
				{
					path = exp;
					goto on_skipcreate;
				}
			}

			if (c == -1)
				return false;
		}
	}
	if (!::CreateDirectory(path.c_str(), NULL))
		return false;

on_skipcreate:
	if (pNewdir != NULL)
		*pNewdir = path;

	return true;
}
//创建文件
HANDLE CLogFile::CreateUniFile(const std::string& filename, std::string* pNewfile,bool IsSame, size_t fileSize)
{
	assert(!filename.empty() && *filename.rbegin() != CH_SEPARATOR);

	std::string file = filename + filesuffix_log;
	HANDLE hFile = NULL;

	//if (!IsSame)
	//{//如果不相同
	//	DWORD hisize = 0;
	//	hFile = ::CreateFile(file.c_str(), GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);

	//	if (hFile == INVALID_HANDLE_VALUE)
	//		return FALSE;
	//
	//	DWORD losize = ::GetFileSize(hFile, &hisize);	//获取源文件的大小
	//	::CloseHandle(hFile);
	//	if (hisize <= 0 && losize <= fileSize)           //如果足够大 就不需要重新建立
	//		return INVALID_HANDLE_VALUE;
	//}

	if (::GetFileAttributes(file.c_str()) != -1)
	{//不相同才需要重新建立文件
		for (DWORD c = 0; ; ++c)
		{
			char buff[9];
			sprintf(buff, "%08X", c);

			std::string exf = filename;
			exf += CH_EXTSPLIT;
			exf += buff;
			exf += filesuffix_log;
			if (::GetFileAttributes(exf.c_str()) == -1)
			{
				file = exf;
				break;
			}
			if (c == -1)
				return FALSE;
		}
	}

	hFile = ::CreateFile(file.c_str(), GENERIC_WRITE, FILE_SHARE_READ, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
	
	if (hFile == INVALID_HANDLE_VALUE)
		return FALSE;

	if (pNewfile != NULL)
		*pNewfile = file;

	return hFile;
}

void CLogFile::sLogProgram(bool bEnter,char *nAppName)
{
	SYSTEMTIME systm;
	::GetLocalTime(&systm);
	TCHAR buff[256]={0};
	int len = 0;
	
	if (bEnter)
		len = _stprintf(buff, "\r\n*\r\n***** %s Start (@ %04d/%02d/%02d %02d:%02d:%02d.%03d) >>>>>\r\n*\r\n\r\n",
		nAppName,systm.wYear, systm.wMonth, systm.wDay, systm.wHour, systm.wMinute, systm.wSecond, systm.wMilliseconds);
	else
		len = _stprintf(buff, "\r\n*\r\n***** %s Stop (@ %04d/%02d/%02d %02d:%02d:%02d.%03d) <<<<<\r\n*\r\n\r\n",
		nAppName,systm.wYear, systm.wMonth, systm.wDay, systm.wHour, systm.wMinute, systm.wSecond, systm.wMilliseconds);
	
	TraceLog(buff, len * sizeof(TCHAR),NULL);
}

int CLogFile::gTimeStamp(char* sDest, char* pTail)
{
	_ASSERT(sDest);
	time_t curtm = ::time(NULL);
	struct tm* ptm = localtime(&curtm);
	return sprintf(sDest, "[%04d/%02d/%02d %02d:%02d:%02d]%s",
		ptm->tm_year + 1900, ptm->tm_mon + 1, ptm->tm_mday, ptm->tm_hour, ptm->tm_min, ptm->tm_sec, pTail);
}

void CLogFile::gTraceLogFile(LPCTSTR pBuffer, long nLen,char *strDir)
{
	if (!BeginBatch(strDir))
		return;

	char szTime[256]={0};
	int nTime = gTimeStamp(szTime, " ");
	TraceLog(szTime, nTime, NULL);
	TraceLog("\t", 1 * sizeof(TCHAR), NULL);
	TraceLog(pBuffer, nLen, NULL);
	if (strDir)
	{
		TraceLog("\t", 1 * sizeof(TCHAR), NULL);
		TraceLog(strDir, strlen(strDir), NULL);
	}
	TraceLog("\r\n", 2 * sizeof(TCHAR), NULL);
	
	EndBatch();
}

#endif