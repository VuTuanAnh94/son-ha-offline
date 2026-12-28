#ifndef KMagicDescH
#define	KMagicDescH

#include "../engine/KIniFile.h"

class KMagicDesc
{
private:
	KIniFile	m_MIniFile;
	char		m_szDesc[512];
public:
	KMagicDesc();
	~KMagicDesc();
	BOOL		Init();
	void        scat(char* p,char const* q);
	const char*	GetDesc(void* pData);
	const void 	GetDesc_New(char *strReturn,void* pData);
};

extern KMagicDesc	g_MagicDesc;
#endif
