// LogFile.h: interface for the CLogFile class.
//
//////////////////////////////////////////////////////////////////////

#ifndef  _KLOGFILE_
#define	 _KLOGFILE_

//#if _MSC_VER > 1000
//#pragma once
//#endif // _MSC_VER > 1000

#ifdef WIN32

#include <string>

class CLogFile  
{
public:
	CLogFile();
	virtual ~CLogFile();

public:
	bool Initialize(const std::string& root, size_t threshold);
	bool Uninitialize();

	unsigned int BeginBatch(char *strDir);
	unsigned int EndBatch();
	bool IsBatched();
	void sLogProgram(bool bEnter,char *nAppName);
	void gTraceLogFile(LPCTSTR pBuffer, long nLen, char *strDir);

private:
	enum {
		CH_SEPARATOR	= '\\',
		CH_EXTSPLIT		= '~',
	};

	std::string m_strRoot;
	size_t m_threshold;

	HANDLE m_hFile;
	unsigned int m_lBatch;
	char  nOpendFileName[64];
	unsigned int nFileDwiD;
private:
	bool PrepareFile(char *nDir);
	static bool OpenUniDirectory(const std::string& dirname, std::string* pNewdir);
	static HANDLE CreateUniFile(const std::string& filename, std::string* pNewfile,bool IsSame,size_t fileSize);
	int CLogFile::gTimeStamp(char* sDest, char* pTail);
	size_t TraceLog(const void* pData, size_t size, char *strDir);
};
#endif 



#endif // !defined(_KLOGFILE_)
