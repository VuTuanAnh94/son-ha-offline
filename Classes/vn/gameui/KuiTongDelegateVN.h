//
//  KuiTongCreate.h
//  KuiTongCreate
//
//  Created by FongKieu
//
//
#ifndef __KuiTongDelegateVN__
#define __KuiTongDelegateVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiTongDelegateVN :public CCLayer {
public:
	KuiTongDelegateVN();
	~KuiTongDelegateVN();

	virtual bool init();

	CREATE_FUNC(KuiTongDelegateVN);

	static KuiTongDelegateVN* create(char* title, int figure, CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;
	void buttonCallBackFunc(CCObject* pSender);
	void confirmCallBackFunc(CCObject* pSender);
private:
	void addDialogData(char* usr, int figure);
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);

	void closePopLayer(CCObject* pSender);
	void btnCallBackFunc(CCObject* pSender);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);

	char curName[64];
	unsigned char title;

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	CCSprite* ParentNode_Positon;

	CCMenuItemImage* m_btnStudent;
	CCMenuItemImage* m_btnCatain;
	CCMenuItemImage* m_btnElder;

};

#endif /* defined(__KuiTongCreate__) */