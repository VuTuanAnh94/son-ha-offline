//
//  KuiTongCreate.h
//  KuiTongCreate
//
//  Created by FongKieu
//
//
#ifndef __KuiTongMemberChangeVN__
#define __KuiTongMemberChangeVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiTongMemberChangeVN :public CCLayer {
public:
	KuiTongMemberChangeVN();
	~KuiTongMemberChangeVN();

	virtual bool init();

	CREATE_FUNC(KuiTongMemberChangeVN);

	static KuiTongMemberChangeVN* create(BYTE, BYTE, char*, int, CCObject* callbackListener, SEL_CallFuncN callfun);


	bool    isOpen;

	BYTE typ;
	char curName[NAME_LENGHT];
	BYTE figure;
	int m_nPos;

	void buttonCallBackFunc(CCObject* pSender);
	void confirmCallBackFunc(CCObject* pSender);
private:
	void addDialogData(BYTE);
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	void closePopLayer(CCObject* pSender);

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	CCSprite* ParentNode_Positon;
};

#endif /* defined(__KuiTongCreate__) */