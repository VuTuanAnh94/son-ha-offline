#pragma once
//
//  KuiTongChangeCam.h
//  KuiTongChangeCam
//
//  Created by FongKieu
//
//
#ifndef __KuiTongSearchVN__
#define __KuiTongSearchVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "engine/KbugInfo.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiTongSearchVN : public CCLayer {
public:
	KuiTongSearchVN();
	~KuiTongSearchVN();

	virtual bool init();

	CREATE_FUNC(KuiTongSearchVN);


	static KuiTongSearchVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;

private:
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);

	void closePopLayer(CCObject* pSender);
	void btnCallBackFunc(CCObject* pSender);
	void btnConfirmCallBackFunc(CCObject* pSender);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);
	void buttonCallBackFunc(CCObject* pSender);

	CCMenuItemSprite* itemLevel;
	CCMenuItemSprite* itemPosition;
	CCMenuItemSprite* itemPoint;

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	CCSprite* ParentNode_Task;

	BYTE __nSelCamp;
};

#endif /* defined(__KuiTongSearchVN__) */