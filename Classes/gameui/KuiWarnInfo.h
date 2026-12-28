//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiWarnInfo__
#define __KuiWarnInfo__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

#include "../network/Thread.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiWarnInfo:public CCLayer, protected CThread {
public: 
	KuiWarnInfo();
	~KuiWarnInfo();

	using CThread::Start;
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiWarnInfo);
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	static KuiWarnInfo * ccMessageBox_new(char * title,char *nWarnText=NULL,int nShowKind=1, int nType=0, int ver = 0);
	static KuiWarnInfo * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun,int nShowKind);
	
	virtual void update(float delta); 
	bool    isOpen;
	void    setCanMove(bool ver){__isCanMove =ver;};
	int       getShowKind() {
		return __nShowKind;
	};
	virtual bool Run();
	virtual void sendAccInfoToRelink();
protected:
	//增加技能图标
	void addDialogData(char *title);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	//

	void touchEvent(CCObject *pSender, TouchEventType type);
	//触摸函数ccTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin, m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	CCSprite *ParentNode_Task;
	CCRect getRect(CCNode* pNode,int i);
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;
	CCSprite * spriteBox;
	void  onUpdate(float dt);
	//Layer *m_pUiLayer;
	int  __nShowKind;
	int  __ver;
	int  __nType;
	int __count;
	bool isStart;
	Label *pInformationLabel;
	Label *pnetCountLabel;
	
	virtual void EnterGame();
	void coloseAccServer();
	//====iKNetMsgTargetObject接口函数====
	void	AcceptNetMsg(void* pMsgData);	//接受网络消息
	LOGIN_LOGIC_STATUS			m_Status;  //发送标识变量
	LOGIN_LOGIC_RESULT_INFO		m_Result; //接受标识变量


 //====各操作的网络响应的返回处理====
	void	ProcessAccountLoginResponse(KLoginStructHead* pResponse);		   //处理账号登陆的响应
	void	ProcessRoleListResponse(TProcessData* pResponse);				           //角色列表返回
	void ProcessToLoginGameServResponse(tagNotifyPlayerLogin* pResponse);//准备登陆游戏服务器的响应
};

#endif /* defined(__KuiWarnInfo__) */