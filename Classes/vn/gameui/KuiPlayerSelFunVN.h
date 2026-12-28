
#ifndef __KuiPlayerSelFunVN__
#define __KuiPlayerSelFunVN__

//#include <gameui/KuiPlayerSelFun.h>

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include <map>

#define	OBJ_NODE_ROLE	1
#define	ROLE_NODE_SEX 	2
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiPlayerSelFunVN:public CCLayer{
public: 
	KuiPlayerSelFunVN();
	~KuiPlayerSelFunVN();


	virtual bool init();
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	static KuiPlayerSelFunVN* create(char* strNpcName,int nSelIndex,int nRelation,CCObject * callbackListener,SEL_CallFuncN callfun);
	bool    isOpen;
protected:
	void addDialogData();
	
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);

	void PlayerItemTurn(bool visible);
	void playerItemChatCallback(CCObject* pSender);
	void playerItemFriendCallback(CCObject* pSender);
	void playerItemInviteTeamCallback(CCObject* pSender);
	void playerItemTeamCallback(CCObject* pSender);
	void playerItemFollowCallback(CCObject* pSender);
	void playerItemInfoCallback(CCObject* pSender);
    void playerItemSellCallback(CCObject* pSender);
	void playerItemBangCallback(CCObject* pSender);
	void playerItemPkCallback(CCObject* pSender);
	void playerItemTradeCallback(CCObject* pSender);
	void playerItemBlackListCallback(CCObject* pSender);
	
	void okCallBackFunc(CCObject * pSender);
	
	CCNode* ParentNode_roleInfostate;
	
	
	CCObject * m_callbackListener;
	CCMenu* pPlayerMenu;
	//回调函数
	SEL_CallFuncN m_callfun;

	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵
	CCLayerColor *ParentNode_ItemEx;

	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRectItem(CCNode* pNode,int i);
	bool m_descPadIsOpen;
	int __nSelIndex;
	int __nSelnRelation;
	Layer *m_pMainLayer;
	char nRoleName[64];
	
	CCSprite* plife_spr;
	Label* 		plifeLabel;
	CCSprite* ShowAvatar;
	Label* 	pRoleNameLabel;
	Label* 		pRoleLevelLabel;
};

#endif /* defined(__MyGame__PopLayer__) */
