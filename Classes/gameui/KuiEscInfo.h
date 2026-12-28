//
//  KuiEscInfo.h
//  KuiEscInfo
//
//  Created by 横刀向天笑 QQ:25557432.
//
//
#ifndef __KuiEscInfo__
#define __KuiEscInfo__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiEscInfo:public CCLayer{
public: 
	KuiEscInfo();
	~KuiEscInfo();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiEscInfo);

	static KuiEscInfo * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
	void    setCanMove(bool ver){__isCanMove =ver;};
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	void oktouchEvent(CCObject *pSender, TouchEventType type);
	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc(CCObject * pSender);
	void closeOptionCallback(CCNode *pNode);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin, m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	CCLayerColor *ParentNode_Task;
	CCRect getRect(CCNode* pNode,int i);
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;
	CCMenu * menu;
	CCSprite * spriteBox;
    int   __nSelIndex;
};


#endif /* defined(__KuiEscInfo__) */