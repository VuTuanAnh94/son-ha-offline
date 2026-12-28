//
//  KuiTongNameVN.h
//  KuiTongNameVN
//
//  Created by FongKieu
//
//
#ifndef __KuiTongNameVN__
#define __KuiTongNameVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiTongNameVN :public CCLayer {
public:
	KuiTongNameVN();
	~KuiTongNameVN();

	virtual bool init();

	CREATE_FUNC(KuiTongNameVN);

	static KuiTongNameVN* create(BYTE, BYTE, char*, int, CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;
	void    setCanMove(bool ver) { __isCanMove = ver; };

	BYTE typ;
	char curName[64];
	BYTE figure;
	int m_nCurPos;
	EditBox* pNameEditBox;

	void buttonCallBackFunc(CCObject* pSender);
	void confirmCallBackFunc(CCObject* pSender);
private:
	void addDialogData(BYTE);
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);

	void closePopLayer(CCObject* pSender);
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	CCSprite* ParentNode_Positon;

	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;
};

#endif /* defined(__KuiTongNameVN__) */