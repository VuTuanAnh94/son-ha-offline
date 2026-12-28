//---------------------------------------------------------------------------
// Sword3 Engine (c) 1999-2000 by Kingsoft
//
// File:	KStrBase.h
// Date:	2000.08.08
// Code:	WangWei(Daphnis)
// Desc:	Header File
//---------------------------------------------------------------------------
#ifndef KStrBase_H
#define KStrBase_H
#include "cocos2d.h"
#include <iostream>
#include <cstring>
USING_NS_CC;
#include "KbugInfo.h"

/*
typedef void (APIENTRY *PFNWGLEXTSWAPCONTROLPROC) (int); 
typedef int (*PFNWGLEXTGETSWAPINTERVALPROC) (void); 

PFNWGLEXTSWAPCONTROLPROC wglSwapIntervalEXT = NULL; 
PFNWGLEXTGETSWAPINTERVALPROC wglGetSwapIntervalEXT = NULL; 
*/
//---------------------------------------------------------------------------
int		g_StrLen(LPCSTR lpStr);
LPSTR	g_StrEnd(LPCSTR lpStr);
void	g_StrCpy(LPSTR lpDest, LPCSTR lpSrc);
void	g_StrCpyLen(LPSTR lpDest, LPCSTR lpSrc, int nMaxLen);
void	g_StrCat(LPSTR lpDest, LPCSTR lpSrc);
void	g_StrCatLen(LPSTR lpDest, LPCSTR lpSrc, int nMaxLen);
BOOL	g_StrCmp(LPCSTR lpDest, LPCSTR lpSrc);
BOOL	g_StrCmpLen(LPCSTR lpDest, LPCSTR lpSrc, int nMaxLen);
void	g_StrUpper(LPSTR lpDest);
void	g_StrLower(LPSTR lpDest);
void	g_StrRep(LPSTR lpDest, LPSTR lpSrc, LPSTR lpRep);
UINT    g_Atoui(LPSTR str);  //���ַ���ר��UINT
void    g_StrCopy(std::string nSdcardPath, char *pMusicName,int m_converType=0);
bool    g_isFileExist(/*std::string nSdcardPath,*/const char* pFileName);
int     g_ExtractChar(const char *inStr,char scrchar,char destchar,char *outStr=NULL,char *outStra=NULL,int nMoedel=0);
int     g_Round2Int(double d);
float   g_Int2Round(int d);
int     GetBig5Count(char *str);

int t_snprintf(char *buf, unsigned int count, const char *format, ... );
int t_sprintf(char *out, const char *format, ...);
int t_printf(const char *format, ...);
bool __CreateFolder(std::string nSdcardPath,char * nPath);
bool __replaceNmae(char * nPath,bool isClear=false);
unsigned int _ccHash(const char *key);

size_t _utf_length(const char* utf8str_);
size_t _utf_length(const wchar_t* utf16str_);
size_t _encoded_size(wchar_t codepoint_);
size_t Utf8ToUtf16(const char* src_, wchar_t* dest_, size_t destlen_, size_t srclen_ /*= 0*/) ;
size_t Utf16ToUtf8(const wchar_t* src_, char* dest_, size_t destlen_, size_t srclen_);

void GetFormatedTimeString(struct tm* ptm, char* pString);
//---------------------------------------------------------------------------
#endif
