#pragma once
//
//  KuiDelLockChestVNVN.h
//  KuiDelLockChestVN
//
//  Created by FongKieu
//
//
#ifndef __KuiDelLockChestVN__
#define __KuiDelLockChestVN__


#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "gameui/Uiglobaldata.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiDelLockChestVN : public CCLayer
{
public:
	KuiDelLockChestVN();
	~KuiDelLockChestVN();

	virtual bool init();

	CREATE_FUNC(KuiDelLockChestVN);

	static KuiDelLockChestVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;
private:
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void buttonCallBackFunc(CCObject* pSender);
	void DelLockChestCallBackFunc(CCObject* pSender);
	void closePopLayer(CCObject* pSender);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;
	CCPoint m_origin;
	CCSize  m_size;

	CCSprite* ParentNode_ItemEx;
	CCRect getRect(CCNode* pNode, int i);
};

#endif /* defined(__KuiDelLockChestVN__) */