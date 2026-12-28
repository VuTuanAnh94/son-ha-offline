#ifndef TRANSLATE_H
#define TRANSLATE_H
#include <string>
using namespace std;
#include "cocos2d.h"
USING_NS_CC;
std::string translate(const char* inbuf);
std::string translate2(const char* inbuf);
std::string translate3(const char* inbuf); //add by tuanln
std::string translateUTF8ToTCVN3(const char* inbuf); //add by tuanln
//translateChinaToUTF8
std::string translateChinaToUTF8(const char* inbuf);
std::string UTF8To8859_1(const char* utf8);
std::string translate_UTF8ToTCVN3(const char* inbuf);
#endif
