//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiTalkDialog1__
#define __KuiTalkDialog1__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiTalkDialog1:public CCLayer{
public: 
	KuiTalkDialog1();
	~KuiTalkDialog1();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTalkDialog1);

	static KuiTalkDialog1 * create(char * pContent, char *OkbtnStr,char *NobtnStr,int nKind,CCObject * callbackListener,SEL_CallFuncN callfun,unsigned int nParam=0,char *strParam=NULL);

	int  getDialogKind(){return __Kind ;};
	//virtual void update(float delta); 
	//virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
protected:

	//增加技能图标
	virtual void addDialogData(char * pContent,int nKind);
	virtual void setcoloseButton(char *OkbtnStr,char *NobtnStr,CCObject * callbackListener,SEL_CallFuncN callfun);

	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	virtual void touchEvent(CCObject *pSender, TouchEventType type);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;

	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	//对话框背景精灵
	CCSprite *ParentNode_ItemEx;

	CCRect getRect(CCNode* pNode,int i);

	CCLayerColor * colorLayer;
	Layer *m_pLayer;
	int  __Kind;
	unsigned int  __nParam;
	char __strParam[32];
	CCMenu *btnMenu;

	void btnMuneallback(CCObject* pSender);
	
};

#endif /* defined(__MyGame__PopLayer__) */