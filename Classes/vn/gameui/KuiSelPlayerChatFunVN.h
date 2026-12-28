#pragma once
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "gameui/KuiEffect.h"

USING_NS_CC;
USING_NS_CC_EXT;

class KuiSelPlayerChatFunVN :public CCLayer {
public:
	KuiSelPlayerChatFunVN();
	~KuiSelPlayerChatFunVN();

	virtual bool init();

	CREATE_FUNC(KuiSelPlayerChatFunVN);

	static KuiSelPlayerChatFunVN* create(char* playerName, Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun);

	bool isOpen;

	void SetPlayerName(std::string name) { playerName = name; };

	virtual void update(float delta);
private:

	void setcoloseButton(Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun);

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;

	std::string playerName;
	CCLayerColor* colorLayer;
	CCPoint pos;

	bool m_bScrolling;
	CCPoint m_lastPoint;

	bool needClose;

	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	void buttonCallBackFunc(CCObject* pSender);

	void ChatCallBackFunc(CCObject* pSender);
	void FriendCallBackFunc(CCObject* pSender);
	void BackListCallBackFunc(CCObject* pSender);
	void SearchNameCallBackFunc(CCObject* pSender);
};

