#pragma once
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "gameui/KuiEffect.h"

USING_NS_CC;
USING_NS_CC_EXT;

enum UI_CONTROL_PK
{
	UI_CONTROL_PK_0,
	UI_CONTROL_PK_1,
	UI_CONTROL_PK_2,
};

class KuiSelPKStateVN :public CCLayer {
public:
	KuiSelPKStateVN();
	~KuiSelPKStateVN();

	virtual bool init();

	CREATE_FUNC(KuiSelPKStateVN);

	static KuiSelPKStateVN* create(Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun);

	bool isOpen;

	virtual void update(float delta);
private:

	void setcoloseButton(Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun);

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;

	CCLayerColor* colorLayer;
	CCPoint pos;

	bool m_bScrolling;
	CCPoint m_lastPoint;

	bool needClose;

	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	void buttonCallBackFunc(CCObject* pSender);

	void mainPkSwitchCallback(CCObject* pSender);
};

