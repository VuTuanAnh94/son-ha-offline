/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.

 http://www.cocos2d-x.org

 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#ifndef __KUPDATEVNSCENE_H__
#define __KUPDATEVNSCENE_H__

#include "cocos2d.h"
#include "cocos-ext.h"

USING_NS_CC;

class KTest : public cocos2d::Scene
{
public:
    static cocos2d::Scene* createScene();

    virtual bool init();

    void onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event* event);

    // a selector callback
    void menuCloseCallback(cocos2d::Ref* pSender);

    // implement the "static create()" method manually
    CREATE_FUNC(KTest);

};

#endif // __HELLOWORLD_SCENE_H__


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
#define U_TCVN(str)   utf_tcvn(str)
#define TCVN_G(str)   tcvn_gbk(str)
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
#define U2TCVN(str)   utf2tcvn(str)
#define TCVN2G(str)   tcvn2gbk(str)
#include "../../iconv/include/android/iconv/iconv.h"
#endif


#include <string>
using namespace std;



static int _code_convert(const char* from_charset, const char* to_charset, const char* inbuf, size_t inlen, char* outbuf, size_t outlen)
{
	
    iconv_t cd;
	//std::string nTempStr = inbuf;
	//char *temp = (char *)inbuf;
	//char **pin = &temp;
	const char* temp = inbuf;
	const char** pin = &temp;

	char** pout = &outbuf;
	memset(outbuf, 0, outlen);
	cd = iconv_open(to_charset, from_charset);
	if (cd == 0) return -1;
	if (iconv(cd, pin, &inlen, pout, &outlen) == -1) return -1;
	iconv_close(cd);
	return 0;
}
/*UTF8 to TCVN*/
static std::string utf_tcvn(const char* inbuf)
{
	std::string strRet = "";
	size_t inlen = strlen(inbuf);  //size_t
	char* outbuf = new char[inlen * 2 + 2];
	//char outbuf[255]={0};gb2312
	int ret = -1;
	if (ret = _code_convert("UTF-8", "TCVN", inbuf, inlen, outbuf, inlen * 2 + 2) == 0)
	{
		strRet = outbuf;
	}

	if (ret == -1 || strRet == "")
		strRet = inbuf;

	delete[] outbuf;
	return strRet;
}

/*TCVN to GB2312*/
static std::string tcvn_gbk(const char* inbuf)
{
	std::string strRet = "";
	size_t inlen = strlen(inbuf);  //size_t
	char* outbuf = new char[inlen * 2 + 2];
	//char outbuf[255]={0};gb2312
	int ret = -1;
	if (ret = _code_convert("UTF-8", "TCVN", inbuf, inlen, outbuf, inlen * 2 + 2) == 0)
	{
		strRet = outbuf;
	}

	if (ret == -1 || strRet == "")
		strRet = inbuf;

	delete[] outbuf;
	return strRet;
}

//------------------------------------------------------------------
