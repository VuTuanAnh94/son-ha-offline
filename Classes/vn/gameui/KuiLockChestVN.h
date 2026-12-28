#pragma once
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "gameui/Uiglobaldata.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiLockChestVN : public CCLayer
{
public:
	KuiLockChestVN();
	~KuiLockChestVN();

	virtual bool init();

	CREATE_FUNC(KuiLockChestVN);

	static KuiLockChestVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;
private:
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void buttonCallBackFunc(CCObject* pSender);
	void CreatePassCallBackFunc(CCObject* pSender);
	void closePopLayer(CCObject* pSender);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;

	CCSprite* ParentNode_ItemEx;
	EditBox* pPassEditBox;
	EditBox* pRePassEditBox;
	CCRect getRect(CCNode* pNode, int i);
};
