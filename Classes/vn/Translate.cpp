#include "Translate.h"
#include "../engine/KGbktoUtf8.h"
#include "../gamecore/KCore.h"

#include <string>


using namespace std;
#include "cocos2d.h"
USING_NS_CC;


// Bản đồ sửa hiển thị sai → đúng theo người dùng nhìn
static const std::unordered_map<std::string, std::string> visualFix = {
    {"Ý", "í"},
   //{"õ", "ừ"},
    {"Ê", "ấ"},
	{"Ò", "ề"},	
	{"Õ", "ế"},		
	{"ñ", "ủ"},		
	{"ñ", "ủ"},			
    // Thêm nếu cần
};

std::string visualFallbackFix(const std::string& input) {
    std::string result = input;
    for (const auto& pair : visualFix) {
        size_t pos = 0;
        while ((pos = result.find(pair.first, pos)) != std::string::npos) {
            result.replace(pos, pair.first.length(), pair.second);
            pos += pair.second.length();
        }
    }
    return result;
}

std::string translate(const char* inbuf) {
    if (!inbuf || !inbuf[0])
        return "";

    std::string strRet;

    try {
        if (_clientlanguage == LANGUAGE_KIND_CN) {
            strRet = UTEXT(inbuf, 1);
        } else {
            // Mẹo: thêm khoảng trắng để tránh mất ký tự
            std::string padded = std::string(inbuf) + " ";
            strRet = V2U(padded.c_str());

            // Xử lý fallback hiển thị nếu có
            strRet = visualFallbackFix(strRet);
        }
    }
    catch (const std::string& e) {
        strRet = e;
    }

    return strRet;
}




/*
std::string translate(const char* inbuf) {
	if (!inbuf || !inbuf[0])
		return "";
	std::string strRet = "";
	try {
		if (_clientlanguage == LANGUAGE_KIND_CN)
			strRet = UTEXT(inbuf, 1);
		else {
			strRet = inbuf;
			strRet = strRet + " ";
			strRet = V2U(strRet.c_str());
		}
	}
	catch(string name){
		strRet = name;
	}
	return strRet;
}
*/

std::string translate2(const char* inbuf) {
	std::string strRet = "";
	try {
		if (_clientlanguage == LANGUAGE_KIND_CN)
			strRet = UTEXT(inbuf, 1);
		else
			strRet = V2U(W2U(inbuf ).c_str());
	}
	catch (string name) {
		strRet = name;
	}
	return strRet;
}

std::string translate3(const char* inbuf) {	//add by tuanln bo dau cach khi convert sang UTF8
	if (!inbuf || !inbuf[0])
		return "";
	std::string strRet = "";
	try {
		if (_clientlanguage == LANGUAGE_KIND_CN)
			strRet = UTEXT(inbuf, 1);
		else {
			strRet = inbuf;
			strRet = V2U(strRet.c_str());
		}
	}
	catch(string name){
		strRet = name;
	}
	return strRet;
}

std::string translateUTF8ToTCVN3(const char* inbuf) {	//add by tuanln convert text tcvn sang utf8 
	std::string strRet = "";
	try {
		if (_clientlanguage == LANGUAGE_KIND_CN)
			strRet = UTEXT(inbuf, 1);
		else {
			strRet = inbuf;
			strRet = strRet + " ";
			strRet = U2V(strRet.c_str());
		}
	}
	catch (string name) {
		strRet = name;
	}
	return strRet;
}

std::string translateChinaToUTF8(const char* inbuf) {    //add by tuanln convert text tcvn sang utf8 lengoctuan.dl@gmail.com 0917427342
    std::string strRet = "";
    try {
        if (_clientlanguage == LANGUAGE_KIND_CN)
            strRet = UTEXT(inbuf, 1);
        else {
            strRet = W2U(strRet.c_str());
        }
    }
    catch (string name) {
        strRet = name;
    }
    return strRet;
}

std::string translate_UTF8ToTCVN3(const char* inbuf) {	//add by tuanln convert text tcvn sang utf8 lengoctuan.dl@gmail.com 0917427342
	std::string strRet = "";
	try {
		if (_clientlanguage == LANGUAGE_KIND_CN)
			strRet = UTEXT(inbuf, 1);
		else {
			strRet = inbuf;
			strRet = U2V(strRet.c_str());
		}
	}
	catch (string name) {
		strRet = name;
	}
	return strRet;
}






std::string UTF8To8859_1(const char* utf8)
{
    std::string latin1;

    if (!utf8) return latin1; // kiểm tra nullptr

    const unsigned char* p = reinterpret_cast<const unsigned char*>(utf8);
    while (*p)
    {
        if (*p < 128) {
            latin1 += *p; // ASCII
            ++p;
        }
        else if ((*p & 0xE0) == 0xC0 && *(p + 1)) {
            unsigned char c1 = *p;
            unsigned char c2 = *(p + 1);
            unsigned int ch = ((c1 & 0x1F) << 6) | (c2 & 0x3F);
            if (ch >= 160 && ch <= 255) {
                latin1 += static_cast<char>(ch);
            } else {
                latin1 += '?'; // không hỗ trợ ký tự này trong Latin-1
            }
            p += 2;
        }
        else {
            latin1 += '?'; // không phải UTF-8 2 byte
            ++p;
        }
    }

    return latin1;
}
