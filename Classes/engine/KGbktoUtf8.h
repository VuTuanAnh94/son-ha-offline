#pragma once
/*
#ifdef WIN32 //(CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#else //if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <android/log.h>

#define UTEXT(str,need) gbk2utf8_(str,1)
#define G2U(str)   gbk2utf8_(str,1)
#define U2G(str)   utf2gbk_(str)
#include "../libiconv/include/iconv.h"
#endif
*/
#include "cocos2d.h"
USING_NS_CC;
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32)
#define UTEXT(str,need) gbk2utf8(str,need)
#define G2U(str)   gbk2utf8(str,1)
#define U2G(str)   utf2gbk(str)
#define V2U(str)   tcvn2utf(str)
#define U2V(str)   utf2tcvn(str)
#define W2U(str)   cp2u(str)
#include "external/win32-specific/icon/include/iconv.h"
#pragma comment(lib,"libiconv.lib")
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <android/log.h>
#define UTEXT(str,need) gbk2utf8(str,1)
#define G2U(str)   gbk2utf8(str,1)
#define U2G(str)   utf2gbk(str)
#define V2U(str)   tcvn2utf(str)
#define U2V(str)   utf2tcvn(str)
#define W2U(str)   cp2u(str)
#include "../../iconv/include/android/iconv/iconv.h"

//#include <iconv.h>
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <sys/mman.h>

#define UTEXT(str,need) gbk2utf8_(str,1)
#define G2U(str)   gbk2utf8_(str,1)
#define U2G(str)   utf2gbk_(str)
#define V2U(str)   tcvn2utf(str)
#define U2V(str)   utf2tcvn(str)
#define W2U(str)   cp2u(str)

#include "iconv/include/ios/iconv/iconv.h"

//namespace iconcus{
//#include "iconv/iconv.h"
//}
//#pragma comment(lib,"libiconv.lib")

//#include <iconv.h>

//#include "iconv/iconv.h"

#endif


#include <string>
using namespace std;

static std::string gbk2utf8(const char *inbuf,int need=0);
static std::string gbk2utf8_(const char *inbuf,int need=0);

static int code_convert(const char *from_charset, const char *to_charset,const char *inbuf, size_t inlen, char *outbuf, size_t outlen)
{
    iconv_t cd;
    #if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        char *temp = (char *)inbuf;
        char **pin = &temp;
        //Son note tuanln fix okay
        char **pout = &outbuf;
        memset(outbuf, 0, outlen);
        cd = iconv_open(to_charset, from_charset);
        if (cd == 0)
            return -1;
        if (iconv(cd, pin,&inlen,pout,&outlen) == -1)
            return -1;
        iconv_close(cd);
    #elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
        const char *temp = inbuf;
        const char **pin = &temp;
        char **pout = &outbuf;
        memset(outbuf, 0, outlen);
        cd = iconv_open(to_charset, from_charset);
        if (cd == 0) return -1;
        if (iconv(cd, pin,&inlen,pout,&outlen) == -1) return -1;
        iconv_close(cd);
    #endif
    
    return 0;
}
/*TCVN to UTF8*/
static std::string cp2u(const char* inbuf)
{
	std::string strRet = "";
	size_t inlen = strlen(inbuf);  //size_t
	char* outbuf = new char[inlen * 2 + 2];
	//char outbuf[255]={0};gb2312
	int ret = -1;
	if (ret = code_convert("cp1252", "utf-8", inbuf, inlen, outbuf, inlen * 2 + 2) == 0)
	{
		strRet = outbuf;
	}

	if (ret == -1 || strRet == "")
		strRet = inbuf;

	delete[] outbuf;
	return strRet;
}


/*TCVN to UTF8*/
static std::string tcvn2utf(const char* inbuf)
{
	std::string strRet = "";
	size_t inlen = strlen(inbuf);  //size_t
	char* outbuf = new char[inlen * 2 + 2];
	//char outbuf[255]={0};gb2312
	int ret = -1;
	if (ret = code_convert("TCVN", "utf-8", inbuf, inlen, outbuf, inlen * 2 + 2) == 0)
	{
		strRet = outbuf;
	}

	if (ret == -1 || strRet == "")
		strRet = inbuf;

	delete[] outbuf;
	return strRet;
}

/*TCVN to UTF8*/
static std::string utf2tcvn(const char* inbuf)
{
	std::string strRet = "";
	size_t inlen = strlen(inbuf);  //size_t
	char* outbuf = new char[inlen * 2 + 2];
	//char outbuf[255]={0};gb2312
	int ret = -1;
	if (ret = code_convert("utf-8", "TCVN", inbuf, inlen, outbuf, inlen * 2 + 2) == 0)
	{
		strRet = outbuf;
	}

	if (ret == -1 || strRet == "")
		strRet = inbuf;

	delete[] outbuf;
	return strRet;
}

/*UTF8 to GB2312*/
static std::string utf2gbk(const char *inbuf)
{
	std::string strRet="";
    size_t inlen = strlen(inbuf);  //size_t
	char * outbuf = new char[inlen * 2 + 2];
	//char outbuf[255]={0};gb2312
	int ret=-1;
	if (ret = code_convert("utf-8","gb2312",inbuf,inlen,outbuf,inlen * 2 + 2)==0)
	{
		strRet = outbuf;
	}

	if (ret==-1 ||strRet=="")
		strRet =inbuf;

	delete [] outbuf;
	return strRet;
}

/*GB2312 to UTF8*/
static std::string gbk2utf8(const char *inbuf,int need)
{
	std::string strRet="";

	if (!need)
	{
		strRet = inbuf;
		return strRet;
	}
	//gb2312
	unsigned int inlen = strlen(inbuf);
	char * outbuf = new char[inlen * 2 + 2];
	int ret=-1;
	if (ret = code_convert("gb2312", "utf-8", inbuf, inlen,outbuf,inlen * 2 + 2) == 0)
	{
		strRet = outbuf;
	}

	if (ret==-1 || strRet=="")
		strRet =inbuf;
	delete [] outbuf;
	return strRet;
}
//------------------------------------------------------------------

#ifndef WIN32
//#include <libcnv.h>
/* use dl API include file */

/* typedef a function pointer to pointer ucnv_convert method */
/*
see the source code define
int32_t ucnv_convert(const char *toConverterName, const char *fromConverterName,
     char *target, int32_t targetSize,
     const char *source, int32_t sourceSize,
     int32_t * err)
*/

typedef int32_t (*TUCNVCONVERT)(
		const char *lpcOutEcd,
		const char *lpcInEcd,
		char* lpOutBuf,
		int32_t nOutBufLen,
		const char* lpcInStr,
		int32_t nInStrLen,
		int32_t *pnErrCode);
/* pointer libicuuc.so dl lib */
static void* g_lpdlIcuuc = 0;

/* ucnv_convert method pointer */
static TUCNVCONVERT g_lpfnUcnvConvert = 0;

//��libicuuc.so���ҵ�����ucnv_convert
static int dl_icuuc_init(const char *path)
{
   if  (!path)  return 0;
   // const char *path = "/system/lib/libicuuc.so";
    int libFile = open(path, O_RDONLY);
    if (libFile < 0) {
        return -1;
    }
    struct stat libBuf;
    if (fstat(libFile, &libBuf) < 0) {
        return -2;
    }

    void *lib = mmap(NULL, (size_t) libBuf.st_size, PROT_READ, MAP_PRIVATE, libFile, 0);
    if (lib == MAP_FAILED) {
        return  -3;
    }

	g_lpfnUcnvConvert = 0;
	g_lpdlIcuuc = dlopen(path, RTLD_LAZY);
    char *libName = (char*) memmem(lib, (size_t) libBuf.st_size,"ucnv_convert_",13);
    if (libName == NULL) {
        return -4;
    }

    if (g_lpdlIcuuc != 0)
	{
		int i, j;
		char szDLFnName[32] = {0};
		i = 3;
		j = 1;

		g_lpfnUcnvConvert = (TUCNVCONVERT)dlsym(g_lpdlIcuuc, libName);

		if  (g_lpfnUcnvConvert != 0)
            return 1;

		while (0 == g_lpfnUcnvConvert)
		{
			memset(szDLFnName, 0, 32 * sizeof(char));
			sprintf(szDLFnName, "ucnv_convert_%d%d", i, j);
			g_lpfnUcnvConvert = (TUCNVCONVERT)dlsym(g_lpdlIcuuc, szDLFnName);
			if (g_lpfnUcnvConvert != 0)
				return 1;

			sprintf(szDLFnName, "ucnv_convert_%d_%d", i, j);
			g_lpfnUcnvConvert = (TUCNVCONVERT)dlsym(g_lpdlIcuuc, szDLFnName);
			if (g_lpfnUcnvConvert != 0)
				return 1;

			j++;
			if (j > 9)
			{
				j = 1;
				i++;
				if (i > 9)
				{
					break;
				}
			}
		}
	}
	return 0;
}

static int dl_icuuc_uninit()
{
	if (g_lpdlIcuuc != 0)
	{
		dlclose(g_lpdlIcuuc);
		g_lpdlIcuuc = 0;
	}
	return 1;
}

//utf-8,gb2312,ucs4
//utf-8:  һ��Ӣ����ĸ����������ռ��һ���ֽڣ�����ռ3���ֽ�
//gb2312: һ��Ӣ����ĸ����������ռ��һ���ֽڣ�����ռ2���ֽ�
static int32_t dl_icuuc_gbk2utf8(char *outbuf, int32_t buflen, const char *instring, int32_t inlen)
{
	int32_t iret;
	iret = 0;
	if (outbuf != 0 && instring != 0)
	{
		if (g_lpfnUcnvConvert != 0)
		{
			int32_t err_code = 0;
			iret = g_lpfnUcnvConvert(
					"utf-8", "gb2312", outbuf, buflen, instring, inlen, &err_code);
		}
	}

	return iret;
}

/*GB2312 to UTF8*/
static std::string gbk2utf8_(const char *inbuf,int need)
{

    //return  changeCharset_a(inbuf,"UTF-8");
	std::string strRet="";

	if (!need)
	{
		strRet = inbuf;
		return strRet;
	}
	//gb2312
	unsigned int inlen = strlen(inbuf);
	char * outbuf = new char[inlen * 2 + 2];
	int ret=0;
	if (g_lpfnUcnvConvert != 0)
	{
        int32_t err_code = 0;
		ret = g_lpfnUcnvConvert(
				"utf-8", "gb2312", outbuf, inlen * 2 + 2,inbuf, inlen, &err_code);
      // if (err_code==0)
            strRet = outbuf;
	}

	if (strRet=="")
		strRet =inbuf;

	delete [] outbuf;

	return strRet;
}

static int32_t dl_icuuc_utf82gbk(char *outbuf, int32_t buflen, const char *instring, int32_t inlen)
{
	int32_t iret;
	iret = 0;
	if (outbuf != 0 && instring != 0)
	{
		if (g_lpfnUcnvConvert != 0)
		{
			int32_t err_code = 0;
			iret = g_lpfnUcnvConvert(
					"gb2312", "utf-8", outbuf, buflen, instring, inlen, &err_code);
		}
	}

	return iret;
}

static std::string utf2gbk_(const char *inbuf)
{
   // return  changeCharset_a(inbuf,"GBK");
	std::string strRet="";

	unsigned int inlen = strlen(inbuf);  //size_t
	char * outbuf = new char[inlen * 2 + 2];
	//char outbuf[255]={0};gb2312
	int ret=0;

	if (g_lpfnUcnvConvert != 0)
	{
		int32_t err_code = 0;
		ret = g_lpfnUcnvConvert(
				"gb2312", "utf-8", outbuf, inlen * 2 + 2, inbuf, inlen, &err_code);
      //  if (err_code==0)
            strRet = outbuf;

	}
	if (strRet=="")
		strRet =inbuf;

	delete [] outbuf;
	return strRet;
}

static int32_t dl_icuuc_unicode2utf8(char *outbuf, int32_t buflen, const unsigned short *instring, int32_t inlen)
{
	int32_t iret;
	iret = 0;
	if (outbuf != 0 && instring != 0)
	{
		if (g_lpfnUcnvConvert != 0)
		{
			int32_t err_code = 0;
			iret = g_lpfnUcnvConvert(
					"utf-8", "ucs4", outbuf, buflen, (const char *)instring,
					inlen*sizeof(unsigned short)/sizeof(char), &err_code);
		}
	}

	return iret;
}

static int32_t dl_icuuc_utf82unicode(unsigned short *outbuf, int32_t buflen, const char *instring, int32_t inlen)
{
	int32_t iret;
	iret = 0;
	if (outbuf != 0 && instring != 0)
	{
		if (g_lpfnUcnvConvert != 0)
		{
			int32_t err_code = 0;
			iret = g_lpfnUcnvConvert(
					"ucs4", "utf-8", (char *)outbuf,
					buflen*sizeof(unsigned short)/sizeof(char),
					instring, inlen, &err_code);
		}
	}

	return iret;
}

#endif
