//---------------------------------------------------------------------------
// Sword3 Engine (c) 1999-2000 by Kingsoft
//
// File:	KStrBase.cpp
// Date:	2000.08.08
// Code:	WangWei(Daphnis)
// Desc:	String Utility Functions
//---------------------------------------------------------------------------
#include "KMemBase.h"
#include "KStrBase.h"
#include "KPaklist.h"
#ifndef WIN32
#include "KGbktoUtf8.h"
#include <ctype.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#endif
#ifdef WIN32
#include <direct.h>
#endif
#include <string.h>
#include <stdarg.h>
//isgraph ����ַ��Ƿ�Ϊ����ʾ�ַ���������
//ispunct ����ַ��Ƿ�Ϊ�����ţ�������
//isalnum ����ַ��Ƿ�����ĸ�������֣�������
//isspace ����ַ��Ƿ�Ϊ�հף�������
//isprint �ж��Ƿ��ӡ�ַ� isdigit
//isxdigit ������c�Ƿ�Ϊ16 �������֣�ֻҪcΪ��������һ������ͼ��ɹ� 0123456789ABCDEF
//isalnum,isalpha,isdigit,isxdigit,iscntrl,isgraph,isprint,ispunct

int GetBig5Count(char *str)
{
	int lnBIG5 = 0;//���ͳ�ƿ����Ƿ����ֵĺ��ָ���
	int lnGB = 0;//���ͳ�ƿ����Ǽ����ֵĺ��ָ���
	int liTranLen = strlen(str);

	for(int liT = 0; liT<liTranLen-1; liT++)
	{
		//β�ֽ�40-7E��BGI5�����е�,���ɨ�赽���ֱ���˵������Ԫ���Ƿ���(������:������,�����Ǻ��ֵ�����һ��������Ӣ�ı�����϶��ɵ�)
		if((BYTE)(BYTE)str[liT]>=161 && (BYTE)(BYTE)str[liT]<=254 && (BYTE)(BYTE)str[liT+1]>=64 && (BYTE)(BYTE)str[liT+1]<=126)
			lnBIG5 ++;

		if((BYTE)(BYTE)str[liT]>=129 && (BYTE)(BYTE)str[liT]<=160 && (BYTE)(BYTE)str[liT+1]>=64 && (BYTE)(BYTE)str[liT+1]<=126)
			lnBIG5 ++;

		if((BYTE)(BYTE)str[liT]>=129 && (BYTE)(BYTE)str[liT]<=160 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
			lnBIG5 ++;

		//���ֽ�A4-A9��GB��Ϊ���ļ���,ϣ����ĸ,������ĸ���Ʊ��,�����ı��к��ٳ���,�������Χ��BIG5�ĳ��ú���,������Ϊ����BIG5��
		if((BYTE)(BYTE)str[liT]>=164 && (BYTE)(BYTE)str[liT]<=169 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
			lnBIG5 ++;

		//GB�����ֽ�AA-AFû�ж���,�������ֽ�λ�AA-AF֮��,β�ֽ�λ�A1-FE�ı��뼸��100%��BIG5(������:û��100%),��Ϊ��BIG5��
		/*if((BYTE)(BYTE)str[liT]>=170 && (BYTE)(BYTE)str[liT]<=175 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
			lnBIG5 ++;
		*/
		//���ֽ�C6-D7,β�ֽ�A1-FE��GB�����һ���ֿ�,�ǳ��ú���,����BIG5��,C6-C7û����ȷ����,��ͨ�����������ļ��������,C8-D7��춺��ú�����,���Կ���Ϊ��GB��
		//if((BYTE)(BYTE)str[liT]>=196 && (BYTE)(BYTE)str[liT]<=215 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
		//	lnGB ++;
	}

	//���ɨ����������Ԫ��,�����Ǽ����ֵ���Ŀ�ȿ����Ƿ����ֵ���Ŀ�����Ϊ�Ǽ����ֲ�ת��(��һ��׼ȷ)
	//return lnBIG5-lnGB;
	return lnBIG5;
}

UINT g_Atoui(LPSTR str)
{
	UINT result = 0, i = 0;

	char *tmp = NULL;

	for (i = 0; isspace(str[i]) && i < strlen(str); i++)
		;
	tmp = str+i;

	while (*tmp)
	{
		result = result * 10 + *tmp - '0';
		tmp++;
	}

	return result;
}

int g_Round2Int(double d){
	return static_cast<int>(d+(d > 0.0 ? 0.5 : -0.5));
}

float g_Int2Round(int d){
	return static_cast<float>(0.0 + d);
}

int g_ExtractChar(const char *inStr,char scrchar,char destchar,char *outStr,char *outStra,int nMoedel)
{
	char *tmp=NULL,*tmpa=NULL;         //����һ����ʱ����ռ䣬����ַ���
	tmp=outStr,tmpa=outStra; 
	int nLen=0;
	while(*inStr!='\0')
	{//һֱǰ��,ֱ���н������Ž�ֹͣ��
		if(nMoedel==0 && *inStr==scrchar)
		{//��ȡ�����ַ�֮������� ����� tmpa��
			inStr++;                      //���˵���ʼ�ַ���ָ���¸������бȽϡ�     
           	while(*inStr!='\0')
			{//����ǰ��   
                  if (*inStr==destchar)   //�����еĵڶ���Ԫ��������ַ���ͬ
				  {		            
					  //*inStr='|';       //�滻�������ַ�
                      inStr++;            //���˵���������ָ���¸�����
					  break;              //�ҵ��������� ���˵� ����ѭ����
				  }
				  *tmpa=*inStr;           //��ȡ�ַ��Ž�tempa��
				  tmpa++;	              //��һ��Ԫ��			  
	              inStr++;                //��һ��Ԫ��
			}
			*tmpa='\0';                  //��ȡ��󣬼Ӹ���������
		}
		else if (nMoedel==1 && *inStr==scrchar)
		{//��ȡ�ַ�ǰ������� ����� tmp��
              break;
		}
		else if (nMoedel==2 && *inStr==scrchar)
		{//��ȡ�ַ���������� ����� tmpa��
			inStr++;                      //���˵���ʼ�ַ���ָ���¸������бȽϡ�     
           	while(*inStr!='\0')
			{//����ǰ��,������ȡ���������   
                  /*if (*inStr==destchar)   //�����еĵڶ���Ԫ��������ַ���ͬ
				  {		            
					  //*inStr='|';       //�滻�������ַ�
                      inStr++;            //���˵���������ָ���¸�����
					  break;              //�ҵ��������� ���˵� ����ѭ����
				  }*/
				  *tmpa=*inStr;           //��ȡ�ַ��Ž�tempa��
				  tmpa++;	              //��һ��Ԫ��			  
	              inStr++;                //��һ��Ԫ��
			}
			*tmpa='\0';                  //��ȡ��󣬼Ӹ���������
		}

		if (*inStr=='\0')                //���û���ҵ��������������Ѿ����˽�β���������ˣ���
			break;

		*tmp=*inStr;                     //Ԫ������ͬ�����ŵ�tmp�С�
		tmp++;                           //������һ��Ԫ���ıȽ�
		inStr++;                    
		nLen++;
	}
	*tmp='\0';                           //Դ�ַ��� ��ȡ��� �Ӹ������� ��ֹ����
    return nLen;
}

/*UINT g_Atoui(LPSTR str)
{
	UINT result = 0, i = 0;

	char *tmp = NULL;

	for (i = 0; isspace(str[i]) && i < strlen(str); i++)//�����հ׷�;  
		;
	tmp = str+i;

	while (*tmp)
	{
		result = result * 10 + *tmp - '0';
		tmp++;
	}

	return result;
}*/

int g_StrLen(LPCSTR lpStr)
{
/*#ifdef WIN32
	register int nLen;

	__asm
	{
		mov		edi, lpStr
		mov		ecx, 0xffffffff
		xor		al, al
		repne	scasb
		not		ecx
		dec		ecx
		mov		nLen, ecx
	}
	return nLen;
#else*/
     return strlen(lpStr);
//#endif
}
//---------------------------------------------------------------------------
// ����:	StrEnd
// ����:	�����ַ�����βָ��
// ����:	lpStr	:	�ַ�����ͷ��ָ��
// ����:	lpEnd	:	�ַ���ĩβ��ָ��
//---------------------------------------------------------------------------
LPSTR g_StrEnd(LPCSTR lpStr)
{
/*#ifdef WIN32
	register LPSTR lpEnd;

	__asm
	{
		mov		edi, lpStr
		mov		ecx, 0xffffffff
		xor		al, al
		repne	scasb
		lea		eax, [edi - 1]
		mov		lpEnd, eax
	}
	return lpEnd;
#else*/
     return (char *)lpStr + strlen(lpStr);
//#endif
}
//---------------------------------------------------------------------------
// ����:	StrCpy
// ����:	�ַ�������
// ����:	lpDest	:	Ŀ���ַ���
//			lpSrc	:	Դ�ַ���
// ����:	void
//---------------------------------------------------------------------------
void g_StrCpy(LPSTR lpDest, LPCSTR lpSrc)
{
#ifdef WIN32
	__asm
	{
		mov		edi, lpSrc
		mov		ecx, 0xffffffff
		xor		al, al
		repne	scasb
		not		ecx
		mov		edi, lpDest
		mov		esi, lpSrc
		mov		edx, ecx
		shr		ecx, 2
		rep		movsd
		mov		ecx, edx
		and		ecx, 3
		rep		movsb
	};
#else
	t_sprintf(lpDest,"%s",lpSrc);
#endif
}
//---------------------------------------------------------------------------
// ����:	StrCpyLen
// ����:	�ַ�������,����󳤶�����
// ����:	lpDest	:	Ŀ���ַ���
//			lpSrc	:	Դ�ַ���
//			nMaxLen	:	��󳤶�
// ����:	void
//---------------------------------------------------------------------------
void g_StrCpyLen(LPSTR lpDest, LPCSTR lpSrc, int nMaxLen)
{
#ifdef WIN32
//	__asm
//	{
//		xor		al, al
//		mov		edx, nMaxLen
//		dec		edx
//		jg		copy_section
//
//		jl		finished
//		mov		edi, lpDest
//		stosb
//		jmp		finished
//
//copy_section:
//		mov		edi, lpSrc
//		mov		ecx, 0xffffffff
//		repne	scasb
//		not		ecx
//		dec		ecx
//		cmp		ecx, edx
//		jle		loc_little_equal
//		mov		ecx, edx
//
//loc_little_equal:
//
//		mov		edi, lpDest
//		mov		esi, lpSrc
//		mov		edx, ecx
//		shr		ecx, 2
//		rep		movsd
//		mov		ecx, edx
//		and		ecx, 3
//		rep		movsb
//		stosb
//		
//finished:
//	};
	strncpy(lpDest, lpSrc, nMaxLen);
	//memcpy(&lpDest,lpSrc,nMaxLen);
#else
    strncpy(lpDest, lpSrc, nMaxLen);
	/*if (nMaxLen>0)
		t_sprintf(lpDest,"%s",lpSrc);
	else
		t_sprintf(lpDest,"%s",lpSrc);*/
	//memcpy(&lpDest,lpSrc,nMaxLen);
#endif
}
//---------------------------------------------------------------------------
// ����:	StrCat
// ����:	�ַ���ĩβ׷����һ���ַ���
// ����:	lpDest	:	Ŀ���ַ���
//			lpSrc	:	Դ�ַ���
// ����:	void
//---------------------------------------------------------------------------
void g_StrCat(LPSTR lpDest, LPCSTR lpSrc)
{
	register LPSTR lpEnd;

	lpEnd = g_StrEnd(lpDest);
	g_StrCpy(lpEnd, lpSrc);
}
//---------------------------------------------------------------------------
// ����:	StrCatLen
// ����:	�ַ���ĩβ׷����һ���ַ���,����󳤶�����
// ����:	lpDest	:	Ŀ���ַ���
//			lpSrc	:	Դ�ַ���
//			nMaxLen	:	��󳤶�
// ����:	void û�е���
//---------------------------------------------------------------------------
void g_StrCatLen(LPSTR lpDest, LPCSTR lpSrc, int nMaxLen)
{
	register LPSTR lpEnd;

	lpEnd = g_StrEnd(lpDest);
	g_StrCpyLen(lpEnd, lpSrc, nMaxLen);
}
//---------------------------------------------------------------------------
// ����:	StrCmp
// ����:	�ַ����Ƚ�
// ����:	lpDest	:	�ַ���1	
//			lpSrc	:	�ַ���2
// ����:	TRUE	:	��ͬ
//			FALSE	:	��ͬ
//---------------------------------------------------------------------------
BOOL g_StrCmp(LPCSTR lpDest, LPCSTR lpSrc)
{
	register int nLen1, nLen2;

	nLen1 = g_StrLen(lpDest);
	nLen2 = g_StrLen(lpSrc);
	if (nLen1 != nLen2)
		return FALSE;
	return g_MemComp((void*)lpDest, (void*)lpSrc, nLen1);
}


//---------------------------------------------------------------------------
// ����:	StrCmpLen
// ����:	�ַ����Ƚ�,�޶�����
// ����:	lpDest	:	�ַ���1	
//			lpSrc	:	�ַ���2
//			nLen	:	����
// ����:	TRUE	:	��ͬ
//			FALSE	:	��ͬ
//---------------------------------------------------------------------------
BOOL g_StrCmpLen(LPCSTR lpDest, LPCSTR lpSrc, int nMaxLen)
{
	register int nLen1, nLen2;

	nLen1 = g_StrLen(lpDest);
	nLen2 = g_StrLen(lpSrc);
	if (nMaxLen > nLen1)
		nMaxLen = nLen1;
	if (nMaxLen > nLen2)
		nMaxLen = nLen2;
	return g_MemComp((void*)lpDest, (void*)lpSrc, nMaxLen);
}
//---------------------------------------------------------------------------
// ����:	StrUpper
// ����:	Сд��ĸת��д��ĸ
// ����:	lpDest	:	�ַ���
// ����:	void
//---------------------------------------------------------------------------
void g_StrUpper(LPSTR lpDest)
{
/*#ifdef WIN32
	__asm
	{
		mov		esi, lpDest
loc_lodsb:
		lodsb
		or		al, al
		je		loc_exit
		cmp		al, 'a'
		jb		loc_lodsb
		cmp		al, 'z'
		ja		loc_lodsb
		sub		al, 0x20
		mov		[esi - 1], al
		jmp		loc_lodsb
loc_exit:
	}
#else*/
     char *ptr = lpDest;
     while(*ptr) {
         if(*ptr >= 'a' && *ptr <= 'z') //*ptr += 'A' - 'a';
          *ptr = toupper(*ptr);
          ptr++;
     }
//#endif
}
//---------------------------------------------------------------------------
// ����:	StrLower
// ����:	��д��ĸתСд��ĸ
// ����:	lpDest	:	�ַ���
// ����:	void
//---------------------------------------------------------------------------
void g_StrLower(LPSTR lpDest)
{
/*#ifdef WIN32
	__asm
	{
		mov		esi, lpDest
loc_lodsb:
		lodsb
		or		al, al
		je		loc_exit
		cmp		al, 'A'
		jb		loc_lodsb
		cmp		al, 'Z'
		ja		loc_lodsb
		add		al, 0x20
		mov		[esi - 1], al
		jmp		loc_lodsb
loc_exit:
	}
#else*/

	
	/*std::string lowerCase(lpDest);
	for (unsigned int i = 0; i < lowerCase.length(); ++i)
	{
	  lowerCase[i] = tolower(lowerCase[i]);
	}*/
	
	char *ptr = lpDest;
	while(*ptr) {
		if(*ptr >= 'A' && *ptr <= 'Z')
			//*ptr += 'a' - 'A';
		    *ptr = tolower(*ptr);
		++ptr;
	}
//#endif
}
//---------------------------------------------------------------------------û�е���
void g_StrRep(LPSTR lpDest, LPSTR lpSrc, LPSTR lpRep)
{
	int		nSrcLen = g_StrLen(lpSrc);
	int		nDestLen = g_StrLen(lpDest);
	int		nMaxLen = nDestLen - nSrcLen + g_StrLen(lpRep) + 1;
	char	*pStart = NULL;
        int i;
	for (i = 0; i < nDestLen - nSrcLen; i++)
	{
		if (g_StrCmpLen(&lpDest[i], lpSrc, nSrcLen))
			break;
	}
	if (i == nDestLen - nSrcLen)
		return;

	pStart = new char[nMaxLen];

	if (i != 0)
	{
		g_StrCpyLen(pStart, lpDest, i);
		g_StrCat(pStart, lpRep);
		g_StrCat(pStart, &lpDest[i + nSrcLen]);
	}
	else
	{
		g_StrCpy(pStart, lpRep);
		g_StrCat(pStart, &lpDest[nSrcLen]);
	}
	g_StrCpy(lpDest, pStart);
	if (pStart)
	{
		delete [] pStart;
		pStart = NULL;
	}
}


static void t_printchar(char **str, int c)
{
/*#ifndef WIN32
	extern int putchar(int c);
#endif*/
	if (str) {
		**str = c;
		++(*str);
	}
	//else (void)putchar(c);
}

#define PAD_RIGHT 1
#define PAD_ZERO 2

static int t_prints(char **out, const char *string, int width, int pad)
{
	register int pc = 0, padchar = ' ';

	if (width > 0) {
		register int len = 0;
		register const char *ptr;
		for (ptr = string; *ptr; ++ptr) ++len;
		if (len >= width) width = 0;
		else width -= len;
		if (pad & PAD_ZERO) padchar = '0';
	}
	if (!(pad & PAD_RIGHT)) {
		for ( ; width > 0; --width) {
			t_printchar(out, padchar);
			++pc;
		}
	}
	for ( ; *string ; ++string) {
		t_printchar(out, *string);
		++pc;
	}
	for ( ; width > 0; --width) {
		t_printchar(out, padchar);
		++pc;
	}

	return pc;
}

/* the following should be enough for 32 bit int */
#define PRINT_BUF_LEN 12

static int t_printi(char **out, int i, int b, int sg, int width, int pad, int letbase)
{
	char print_buf[PRINT_BUF_LEN];
	register char *s;
	register int t, neg = 0, pc = 0;
	register unsigned int u = i;

	if (i == 0) {
		print_buf[0] = '0';
		print_buf[1] = '\0';
		return t_prints(out, print_buf, width, pad);
	}

	if (sg && b == 10 && i < 0) {
		neg = 1;
		u = -i;
	}

	s = print_buf + PRINT_BUF_LEN-1;
	*s = '\0';

	while (u) {
		t = u % b;
		if( t >= 10 )
			t += letbase - '0' - 10;
		*--s = t + '0';
		u /= b;
	}

	if (neg) {
		if( width && (pad & PAD_ZERO) ) {
			t_printchar(out, '-');
			++pc;
			--width;
		}
		else {
			*--s = '-';
		}
	}

	return pc + t_prints(out, s, width, pad);
}

static int t_print( char **out, const char *format, va_list args )
{
	register int width, pad;
	register int pc = 0;
	char scr[2];

	for (; *format != 0; ++format) {
		if (*format == '%') {
			++format;
			width = pad = 0;
			if (*format == '\0') break;
			if (*format == '%') goto out_t;
			if (*format == '-') {
				++format;
				pad = PAD_RIGHT;
			}
			while (*format == '0') {
				++format;
				pad |= PAD_ZERO;
			}
			for ( ; *format >= '0' && *format <= '9'; ++format) {
				width *= 10;
				width += *format - '0';
			}
			if( *format == 's' ) {
				register char *s = (char *)va_arg( args, int );
				pc += t_prints(out, s?s:"(null)", width, pad);
				continue;
			}
			if( *format == 'd' ) {
				pc += t_printi(out, va_arg( args, int ), 10, 1, width, pad, 'a');
				continue;
			}
			if( *format == 'x' ) {
				pc += t_printi(out, va_arg( args, int ), 16, 0, width, pad, 'a');
				continue;
			}
			if( *format == 'X') {
				pc += t_printi(out, va_arg( args, int ), 16, 0, width, pad, 'A');
				continue;
			}
			if( *format == 'u' ) {
				pc += t_printi(out, va_arg( args, int ), 10, 0, width, pad, 'a');
				continue;
			}
			if( *format == 'c' ) {
				/* char are converted to int then pushed on the stack */
				scr[0] = (char)va_arg( args, int );
				scr[1] = '\0';
				pc += t_prints(out, scr, width, pad);
				continue;
			}
		}
		else {
out_t:
			t_printchar(out, *format);
			++pc;
		}
	}
	if (out) **out = '\0';
	va_end( args );
	return pc;
}

int t_printf(const char *format, ...)
{
	va_list args;

	va_start( args, format );
	return t_print( 0, format, args );
}
/*
int t_sprintf(char *out, const char *format, ...)
{
	int n;
#ifdef WIN32
	va_list args;
	va_start(args, format);
	return t_print(&out, format, args);
#else
	va_list args;
	va_start(args, format);
	//n = vsprintf_s(out,1024,format, args);
	//n = vsnprintf(out,1024, format, args);
	n =  vsprintf(out, format, args);
	va_end(args);

	if(n<0){
		CCLOGERROR("t_sprintf %d",n);
		n =  t_sprintf(out, "%s", format);
	}
    return n;
#endif
}
*/

int t_sprintf(char *out, const char *format, ...) {
    if (!out) {
        return -1;
    }

    const size_t OUT_SIZE = 1024; // giả định buffer đủ lớn (bạn có thể chỉnh)

    va_list args;
    va_start(args, format);
    int n = vsnprintf(out, OUT_SIZE, format, args);
    va_end(args);

    if (n < 0) {
        out[0] = '\0'; // lỗi format
        return -1;
    } else if ((size_t)n >= OUT_SIZE) {
        out[OUT_SIZE - 1] = '\0'; // đảm bảo null-terminate
        return (int)(OUT_SIZE - 1);
    }

    return n;
}

int t_snprintf(char *buf, unsigned int count, const char *format, ... )
{
	va_list args;

	(void) count;

	va_start( args, format );
	return t_print( &buf, format, args );
}

/*
��ҫ7(PLK-CL00)���޷��������ģ����ı��ضϣ�����Ӣ�����������������ڲ�ʵ�ֵ���UTF-8
����5360�ﴦ�����������������ڲ�ʹ�õ���ANSIC
�޸ķ�����ȫ���ĳ�std::string�ļӺŲ�����������std::ostringstream��<<�������������ֻ���������
--------------------- 
*/
static bool _mysprintf(LPTSTR szDst ,size_t nSize,LPCTSTR szFmt,...)
{
	assert(NULL != szDst && 0 < nSize || NULL != szFmt);
	va_list args;
	va_start(args, szFmt);
	const bool bRet =(0!= vsnprintf(szDst,nSize,szFmt,args) );//  2013-7-26 ����1:19:29
	va_end(args);
	szDst[nSize-1] = '\0' ;
	return bRet ;
}


bool __replaceNmae(char * nPath,bool isClear)
{
	if (!nPath) return false;

	for (int i = 0; i < (int)strlen(nPath); i++)
	{
		if (nPath[i] == '\\') 
		{
			nPath[i] = '/';
		}
	}
	return true;
}


//�����ļ���
bool __CreateFolder(std::string nSdcardPath, char * nPath)
{
	if (!nPath || nSdcardPath.empty()) return false;
	/* ��ʽ��·��������Ŀ¼ */
	/*for (int i = 0; i < (int)strlen(nPath); i++)
	{
		if (nPath[i] == '/') 
		{
			nPath[i] = '\\';
		}
	}
	if(nPath[0]=='\\'||nPath[0]=='/')
	{
		memcpy(oPath,nPath+1,strlen(nPath)-1);
	}
	else 
	{
		memcpy(oPath, nPath, strlen(nPath));
	}*/

	char tPath[255];
	if (nPath[0]=='/'|| nPath[0]=='\\')
	{
		nPath[0]='/';
		//nPath++;
	}

	for (size_t i = 0; i < strlen(nPath); i++)
	{
		if (nPath[i] == '\\') nPath[i] = '/';
		if (nPath[i] == '/')
		{
			memcpy(tPath, nPath, i);
			tPath[i] = 0;
			char nTempDir[256];
			ZeroMemory(nTempDir,sizeof(nTempDir));
			t_sprintf(nTempDir,"%s%s",nSdcardPath.c_str(),tPath);
#ifdef WIN32 //����·��
			_mkdir(nTempDir);//tPath
#else
			mkdir(nTempDir,S_IRWXU|S_IRWXG|S_IRWXO);
#endif
		}
	}

	return true;

}



bool g_isFileExist(const char* pFileName)
{
	if( !pFileName) return false;
	//strFilePathName is :/data/data/ + package name
	//std::string filePath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();

	//std::string filePath = nSdcardPath;
	//filePath +=  "/";
	//filePath +=pFileName;
	//filePath +=pFileName;
	int pSize = 0;
	/*FILE *fp = fopen(pFileName,"r");
	if(fp)
	{
		fseek(fp,0,SEEK_END);
		pSize = ftell(fp);
		fseek(fp,0,SEEK_SET);
		fclose(fp);
		fp=NULL;
	}
	return pSize;*/
	FILE *fp = fopen(pFileName, "r");
	bool bRet = false;

	if (fp)
	{
		bRet = true;
		fclose(fp);
		fp=NULL;
	}

	return bRet;
}

void g_StrCopy(std::string nSdcardPath, char *pMusicName,int m_converType)
{
	if (!pMusicName || nSdcardPath==""|| nSdcardPath.empty() || !g_pPakList) return;

	char m_szEntireMapFile[256];
	ZeroMemory(m_szEntireMapFile,sizeof(m_szEntireMapFile));
	XPackElemFileRef m_PackRef;
	ZeroMemory(&m_PackRef,sizeof(XPackElemFileRef));
	int nIsHave = 0;
#ifdef WIN32
	t_sprintf(m_szEntireMapFile,"%s%s",nSdcardPath.c_str(),pMusicName);
#else
	t_sprintf(m_szEntireMapFile,"%s%s",nSdcardPath.c_str(),G2U(pMusicName).c_str());
	__replaceNmae(m_szEntireMapFile);
#endif
	if (g_isFileExist(m_szEntireMapFile))
	{//�Ѿ�����
		//ccMessageBox_new(m_szEntireMapFile,pMusicName);
	    return;
	}
	nIsHave  = g_pPakList->pGetFilePath(pMusicName,m_PackRef,m_converType);
	if (nIsHave)
	{//��������������
		//ccMessageBox_new(pMusicName,"�ҵ��ļ�");
		char * sBuf=NULL;
		sBuf = (char *)malloc(m_PackRef.nSize+1);
		if (sBuf)
		{
			__CreateFolder(nSdcardPath,pMusicName);
			g_pPakList->ElemFileRead(m_PackRef,sBuf,m_PackRef.nSize);
			//ccMessageBox_new(m_szEntireMapFile,"��ʼ����");
			FILE *oFp = NULL;
			if((oFp=fopen(m_szEntireMapFile,"wb+"))==0)
				return;

			fseek(oFp,0,0);
			fwrite(sBuf,m_PackRef.nSize,1,oFp);
			fclose(oFp);
			oFp = NULL;

			free(sBuf);
			sBuf = NULL;
		}
	}
}

unsigned int _ccHash(const char *key)
{
	unsigned int len = strlen(key);
	const char *end=key+len;
	unsigned int hash;

	for (hash = 0; key < end; key++)
	{
		hash *= 16777619;
		hash ^= (unsigned int)(unsigned char)toupper(*key);
	}
	return (hash);
}


size_t _utf_length(const char* utf8str_) 
{
	size_t cnt = 0;
	while (*utf8str_++)
		cnt++;
	return cnt;
}

size_t _utf_length(const wchar_t* utf16str_)
{
	size_t cnt = 0;
	while (*utf16str_++)
		cnt++;
	return cnt;
}

size_t _encoded_size(wchar_t codepoint_)
{
	if (codepoint_ < 0x80)
		return 1;
	else if (codepoint_ < 0x0800)
		return 2;
	else if (codepoint_ < 0x10000)
		return 3;
	else
		return 4;
}

size_t Utf8ToUtf16(const char* src_, wchar_t* dest_, size_t destlen_, size_t srclen_ /*= 0*/) 
{
	if (srclen_ == 0)
		srclen_ = _utf_length(src_);
	size_t destcapacity = destlen_;
	for (size_t idx = 0; ((idx < srclen_) && (destcapacity > 0));)
	{
		wchar_t	cp;
		unsigned char	cu = src_[idx++];
		if (cu < 0x80)
			cp = (wchar_t)(cu);
		else if (cu < 0xE0)
		{
			cp = ((cu & 0x1F) << 6);
			cp |= (src_[idx++] & 0x3F);
		}
		else if (cu < 0xF0)
		{
			cp = ((cu & 0x0F) << 12);
			cp |= ((src_[idx++] & 0x3F) << 6);
			cp |= (src_[idx++] & 0x3F);
		}
		else
		{
			cp = L'?';
		}
		*dest_++ = cp;
		--destcapacity;
	}
	return destlen_ - destcapacity;
}

size_t Utf16ToUtf8(const wchar_t* src_, char* dest_, size_t destlen_, size_t srclen_)
{
	if (srclen_ == 0)
		srclen_ = _utf_length(src_);
	size_t destcapacity = destlen_;
	for (size_t idx = 0; idx < srclen_; ++idx)
	{
		wchar_t cp = src_[idx];
		if (destcapacity < _encoded_size(cp))
			break;
		if (cp < 0x80)
		{
			*dest_++ = (char)cp;
			--destcapacity;
		}
		else if (cp < 0x0800)
		{
			*dest_++ = (char)((cp >> 6) | 0xC0);
			*dest_++ = (char)((cp & 0x3F) | 0x80);
			destcapacity -= 2;
		}
		else if (cp < 0x10000)
		{
			*dest_++ = (char)((cp >> 12) | 0xE0);
			*dest_++ = (char)(((cp >> 6) & 0x3F) | 0x80);
			*dest_++ = (char)((cp & 0x3F) | 0x80);
			destcapacity -= 3;
		}
		else
		{
			*dest_++ = (char)'?';
			*dest_++ = (char)'?';
			*dest_++ = (char)'?';
			*dest_++ = (char)'?';
			destcapacity -= 4;
		}
	}
	return destlen_ - destcapacity;
}

void GetFormatedTimeString(struct tm* ptm, char* pString)
{
	   /*sprintf(pString, "%d/%d/%d %d:%02d",
		ptm->tm_mday,
		ptm->tm_mon + 1,
		ptm->tm_year + 1900,
		ptm->tm_hour,
		ptm->tm_min);*/
	   sprintf(pString, "%02d:%02d:%02d",
		   ptm->tm_hour,
		   ptm->tm_min,
		   ptm->tm_sec);
	//return sprintf(pString, "[%04d/%02d/%02d %02d:%02d:%02d]",
	//		ptm->tm_year + 1900, ptm->tm_mon + 1, ptm->tm_mday, ptm->tm_hour, ptm->tm_min, ptm->tm_sec);
}