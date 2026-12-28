/*****************************************************************************************
//	文字串处理
//	Copyright : Kingsoft 2002
//	Author	:   Wooy(Wu yue)
//	CreateTime:	2002-8-31
------------------------------------------------------------------------------------------
*****************************************************************************************/
#ifndef TEXT_H
#define TEXT_H
#include "cocos2d.h"
using namespace cocos2d;

//颜色结构
typedef struct _KColorTable
{
	char			Token[8];		//颜色的字符表示
	unsigned char	Red;			//颜色的R分量
	unsigned char	Green;			//颜色的G分量
	unsigned char	Blue;			//颜色的B分量
}KColorTable;

//颜色列表
static	const KColorTable	s_ColorTable[] =
{
	{ "black",	0,		0,		0	}, //0
	{ "white",	255,	255,	255	}, //1
	{ "red",	255,	0,		0	}, //2
	{ "green",	0,		255,	0	}, //3
	{ "blue",	100,	100,	255 }, //4
	{ "yellow",	234,	189,	11  }, //5
	{ "pink",	255,	0,		255	}, //6
	{ "cyan",	0,		255,	255	}, //7
	{ "metal",	246,	255,	117	}, //8
	{ "wood",	0,		255,	120	}, //9
	{ "water",	78,		124,	255	}, //10
	{ "fire",	255,	90,		0	}, //11
	{ "earth",	254,	207,	179	}, //12
	{ "dblue",	120,	120,	120 }, //13
	{ "hblue",	100,	100,	255 }, //14
	{ "dyellow",110,	110,	0   }, //15  { "DYellow",155,	155,	120 },	255,217,78
	{ "hyellow",234,	189,	11  }, //16
	{ "purple", 170,	 30,	255 }, //17
	{ "dgreen",   0,	 75,	   0}, //18 
	{ "hgreen",   0,    175,	   0}, //19
	{ "orange", 249,     81,       0}, //20
	{ "gyellow", 255,     255,     0}, //21
	{ "Black",	0,		0,		0 }, //22
	{ "White",	255,	255,	255 }, //23
	{ "Red",	255,	0,		0 }, //24
	{ "Blue",	100,	100,	255 }, //26
	{ "Yellow",	234,	189,	11 }, //27
	{ "Pink",	255,	0,		255 }, //28
	{ "Cyan",	0,		255,	255 }, //29
	{ "Metal",	246,	255,	117 }, //30
	{ "Wood",	0,		255,	120 }, //31
	{ "Water",	78,		124,	255 }, //32
	{ "Fire",	255,	90,		0 }, //33
	{ "Earth",	254,	207,	179 }, //34
	{ "Dblue",	120,	120,	120 }, //35
	{ "Hblue",	100,	100,	255 }, //36
	{ "Dyellow",110,	110,	0 }, //37  { "DYellow",155,	155,	120 },	255,217,78
	{ "Hyellow",234,	189,	11 }, //38
	{ "Purple", 170,	 30,	255 }, //39
	{ "Dgreen",   0,	 75,	   0 }, //40
	{ "Hgreen",   0,    175,	   0 }, //41
	{ "Orange", 249,     81,       0 }, //42
	{ "Gyellow", 255,     255,     0 }, //43
	{ "Green",	0,		255,	0 }, //44
};

//颜色的数目
static	const int	s_nColorCount = sizeof(s_ColorTable)/sizeof(KColorTable);

//字符串控制码的内部编码
enum KTEXT_CTRL_CODE
{
	KTC_INVALID			=	0,
	KTC_ENTER			=	0x0a,
	KTC_COLOR			=	0x02,	//后面跟随三个BYTE数据分别为RGB三色分量
	KTC_COLOR_RESTORE	=	0x03,	//回复到原来设置的颜色
	KTC_BORDER_COLOR	=	0x04,	//设置边缘色，后面跟随三个BYTE数据分别为RGB三色分量
	KTC_BORDER_RESTORE	=	0x05,	//设置边缘色还原
	KTC_INLINE_PIC		=	0x06,	//嵌入式图片[wxb 2003-6-19]
	KTC_LINK			=	0x07,	//嵌入图形描述控件[ChenWeiMing 2004-11-9]
	//KTC_ITEM			=	0x08,	//嵌入式窗口（带物品信息）
	KTC_TAB				=	0x09,	//tab
	KTC_SPACE			=	0x20,	//空格
	KTC_TAIL			=	0xFF,	//字符串结束
};

struct KTP_CTRL
{
	unsigned char	cCtrl;	//此成员取值为Text.h中梅举KTEXT_CTRL_CODE中的一个值
	union
	{
	    struct
	    {
   			unsigned char cParam0;	//此及以下两个成员的取值与含义依据cCtrl的取值而定
		    unsigned char cParam1;
		    unsigned char cParam2;
	    };
	    unsigned short wParam;
   };
};

//## 表述颜色的结构
union KERColor
{
	struct {unsigned char b, g, r, a; } Color_b;
	unsigned int	Color_dw;
};

#define MAX_SYSTEM_INLINE_PICTURES	500 	//系统预留的嵌入式图片个数  4096

struct IInlinePicEngineSink
{
	//获取指定嵌入图片的大小
	virtual long GetPicSize(unsigned short wIndex, int& cx, int& cy) = 0;
	//绘制指定图片
	virtual long DrawPic(unsigned short wIndex, int x, int y) = 0;
	//动态加载图片,获取一个WORD,即图片的索引
	virtual long AddCustomInlinePic(unsigned short& wIndex, const char* szSprPathName) = 0;
	//动态卸载图片
	virtual long RemoveCustomInlinePic(unsigned short wIndex) = 0;
};

//接口 IInlinePicEngineSink 由应用层实现并挂接进 Engine 模块 [wxb 2003-6-19]
//相关挂接函数:
// AdviseEngine(IInlinePicEngineSink*);
// UnAdviseEngine(IInlinePicEngineSink*);
extern "C"
{
	int getColorIndex(std::string colorKey);

	int EGetBit(int nIntValue,int nBitNumber);
	int ESetBit(int nIntValue,int nBitNumber,int nBitValue);
	int EGetByte(int nIntValue,int nByteNumber);
	int ESetByte(int nIntValue,int nByteNumber,int nByteValue);
	int FilterTextColor(char* pMsgBuff, unsigned short nMsgLength);
	unsigned int TGetColor(const char* pColor);
	const char* TGetColorStr(unsigned int nColor);
	void TReplaceText(char* pBuffer, const char* pszKey, const char* pszText);
	//获取本行的下个显示字符
	const char* TGetSecondVisibleCharacterThisLine(const char* pCharacter, int nPos, int nLen);
	//检测某个字符是否为不许放置行首的字符，不是限制字符则返回0，否则返回字符占的子节数
	int TIsCharacterNotAlowAtLineHead(const char* pCharacter);
	//如果原字符串长度（包括结尾符）超过限定的长度，则截短它并加上..后缀
	const char* TGetLimitLenString(const char* pOrigString, int nOrigLen, char* pLimitLenString, int nLimitLen);
	//如果原(包含控制符)字符串长度（包括结尾符）超过限定的长度，则截短它并加上..后缀
	const char* TGetLimitLenEncodedString(const char* pOrigString, int nOrigLen, int nFontSize,
		int nWrapCharaNum, char* pLimitLenString, int& nShortLen, int nLineLimit, int bPicPackInSingleLine = false);
	//寻找分割字符串的合适位置
	int	TSplitString(const char* pString, int nDesirePos, int bLess);
	//在编码字串寻找分割字符串的合适位置
	int	TSplitEncodedString(const char* pString, int nCount, int nDesirePos, int bLess);
	//获得指定行的开始位置
	int TGetEncodeStringLineHeadPos(const char* pBuffer, int nCount, int nLine, int nWrapCharaNum, int nFontSize, int bPicPackInSingleLine = false);
	//对文本串中的控制标记进行转换，去除无效字符，缩短文本串存储长度
	int	TEncodeText(char* pBuffer, int nCount);
	int	TEncodeText_(char* pBuffer, int nCount);
	int	_TEncodeText(char* pBuffer, int nCount);
 //   void DelChar(char *inStr,char delchar,char *outStr);
	//int	TEGetTextString(char* pBuffer,char * nYStr,char * nDStr,int nCount,char* nFHBuffer);
	//对文本串中的控制标记进行转换，去除无效字符，缩短文本串存储长度
	int TFilterEncodedText(char* pBuffer, int nCount);
	//去除编码文本中的控制符号
	int	TRemoveCtrlInEncodedText(char* pBuffer, int nCount);
	//获取编码文本的行数与最大行宽
	int	TGetEncodedTextLineCount(const char* pBuffer, int nCount, int nWrapCharaNum, int& nMaxLineLen, int nFontSize, int nSkipLine = 0, int nLineLimit = 0, int bPicSingleLine = false);
	//对已经编码的文本，从指定位置开始查找指定的控制符号的位置，返回-1表示未找到
	int	TFindSpecialCtrlInEncodedText(const char* pBuffer, int nCount, int nStartPos, char cControl);
	//对已经编码的文本，去除指定类型的控制符
	int	TClearSpecialCtrlInEncodedText(char* pBuffer, int nCount, char cControl);
	//对已经编码的文本，指定输出长度的在缓冲区中位置
	int TGetEncodedTextOutputLenPos(const char* pBuffer, int nCount, int& nLen, bool bLess, int nFontSize);
	//对已经编码的文本，指定的前段缓冲区中控制符，对后面的输出产生效果影响
	int TGetEncodedTextEffectCtrls(const char* pBuffer, int nSkipCount, KTP_CTRL& Ctrl0, KTP_CTRL& Ctrl1);

	long AdviseEngine(IInlinePicEngineSink*);
	long UnAdviseEngine(IInlinePicEngineSink*);

}
#endif
