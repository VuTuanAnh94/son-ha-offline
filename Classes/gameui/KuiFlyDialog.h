//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiFlyDialog__
#define __KuiFlyDialog__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#include "Kuiplayerfun.h"
#include "../gamecore/GameDataDef.h"
//一般消息最多滚动出现的次数
#define	MAX_NORMAL_SHOW_TIMES	1
//#define FIGHT_SKILL_COUNT_PER_PAGE	25

struct KXinNewsMessageNode : public KNewsMessage
{
	unsigned int		uTime;			//一般消息-此数固定为0；倒计数消息-表示倒计数的毫秒数
	unsigned int        uColorModel;
	//定时消息，定时时间限，(time()的时间量)
	union
	{
		unsigned int	uShowTimes;		// 此消息已经显示的次数（用于一般消息）
		unsigned int	uStartTime;		// 到计时开始的时间（用于倒计时消息）
		unsigned int	uLastShowTime;	// 最后一次显示的时间（用于定时消息）
	};
	KXinNewsMessageNode*	pNext;
};

class KuiFlyDialog:public CCLayer{
public: 
	KuiFlyDialog();
	~KuiFlyDialog();

	//初始化
	virtual bool init(int  nKind);
	//创建
	//CREATE_FUNC(KuiFlyDialog);

	static KuiFlyDialog * create(KNewsMessage* pMsg,CCObject * callbackListener,SEL_CallFuncN callfun,int nKind);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	//void   setRegisterWithTouchDispatcher(int nVer);
	bool   isOpen;
	void   setTouchBool(bool ver){nTouchBool=ver;};
	bool   getScrolling(){return m_bScrolling;};

	bool   AddMessage(KNewsMessage* pMsg, unsigned int uTime, unsigned int uTimeParam = 0,int nColorModle=1);
private:
	//增加技能图标
	void addDialogData(KNewsMessage* pMsg,int nKind);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	//
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);


	void    upListData(char *curMsg);
	bool    PickAMessage();
	
	KXinNewsMessageNode* 	SeparateMsg();			// 把m_pHandling所指的消息从链表分离出来！！！！！
	void	AddToTail(KXinNewsMessageNode* pNode);	// 把pNode所指的消息加到链表末端！
	void    Clear();

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	void onUpdatePosition(float dt);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵
	CCLayerColor *ParentNode_Team;
	CCRect getRect(CCNode* pNode,int i);

	bool m_bScrolling;
	CCPoint m_lastPoint;
	CCClippingNode *clipper;
	unsigned int __loopTime;

	RichText  * msgRickText;
	bool  nTouchBool;
	float m_fAngle;
	CCPoint pcurFlyMsgPoint;

	KXinNewsMessageNode*	m_pHead;			// 消息链表中的头一个消息
	KXinNewsMessageNode*	m_pHandling;		// 正在显示/处理的新闻消息
	bool isShowEnd;
	CCSize  nMapSize;
	
};

#endif /* defined(__KuiFlyDialog__) */