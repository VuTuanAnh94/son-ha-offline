#pragma once
#ifndef __KuiFriendList__
#define __KuiFriendList__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "Engine/LinkStruct.h"

USING_NS_CC;
USING_NS_CC_EXT;

#define MAX_TASK_MESSAGE_LENGTH 128

struct KFriendIndexNode// : public KListIndex
{
	char name[MAX_TASK_MESSAGE_LENGTH]; //����
	int nIndex;
	KFriendIndexNode* next;
	KFriendIndexNode* previous;
};

class KuiFriendListVN : public CCLayer
{
public:
	KuiFriendListVN();
	~KuiFriendListVN();
	virtual bool init();

	CREATE_FUNC(KuiFriendListVN);

	static KuiFriendListVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);
	virtual void update(float delta);

	bool    isOpen;
	char mName[64];

	void InitPage(BYTE sec);
private:
	char section;
	char page, numbers;
	void LoadPage();

	void mianUpCallback(CCObject* pSender);
	void mianDownCallback(CCObject* pSender);

	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);
	void onTouchMoved(CCTouch* pTouch, CCEvent* pEvent);
	void onTouchEnded(CCTouch* pTouch, CCEvent* pEvent);

	void buttonCallBackFunc(CCObject* pSender);

	void selectedMainListItemEvent(CCObject* pSender, ListViewEventType type, Touch* touch);

	void AddCustomItem(int index, char* m_Name, BYTE state);

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSprite* ParentNode_ItemEx;

	CCRect getRect(CCNode* pNode, int i);

	ListView* pmainListView;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;
	int __nSelIndex;
	KLinkStruct<KFriendIndexNode> m_IndexData;
};

#endif