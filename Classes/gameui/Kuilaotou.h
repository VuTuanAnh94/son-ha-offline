//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __Kuilaotou__
#define __Kuilaotou__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

class Kuilaotou:public CCLayer{
public: 
	Kuilaotou();
	~Kuilaotou();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(Kuilaotou);

	static Kuilaotou * create(char* szTitleAww, int param1, int param2, int param3, CCObject * callbackListener,SEL_CallFuncN callfun);

	virtual void update(float delta); 
	/*virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);*/

	bool	isOpen;
	int		item1, item2, item3;
private:
	//增加技能图标 //by tuanln
	char szTitleAW[256];
	void AddDialogTitle(char* title);
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;

	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_ItemEx;
	CCRect getRect(CCNode* pNode,int i);
	CCLayerColor * colorLayer;
	CCAction* red;

	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	
};

#endif /* defined(__Kuilaotou__) */