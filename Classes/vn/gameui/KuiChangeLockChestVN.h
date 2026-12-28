#pragma once
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "gameui/Uiglobaldata.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiChangeLockChestVN : public CCLayer
{
public:
	KuiChangeLockChestVN();
	~KuiChangeLockChestVN();

	virtual bool init();

	CREATE_FUNC(KuiChangeLockChestVN);

	static KuiChangeLockChestVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;
private:
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void buttonCallBackFunc(CCObject* pSender);
	void ChangePassCallBackFunc(CCObject* pSender);
	void closePopLayer(CCObject* pSender);
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;
	CCPoint m_origin;
	CCSize  m_size;

	CCSprite* ParentNode_ItemEx;
	EditBox* pOldPassEditBox;
	EditBox* pPassEditBox;
	EditBox* pRePassEditBox;

	CCRect getRect(CCNode* pNode, int i);
};

