//---------------------------------------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//---------------------------------------------------------------
#ifndef __KuigetMoney__
#define __KuigetMoney__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuigetMoney:public CCLayer{
public: 
	KuigetMoney();
	~KuigetMoney();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuigetMoney); //初始化

	static KuigetMoney * create(int nMoney,int nMaxMoney,int nKind,CCObject * callbackListener,SEL_CallFuncN callfun);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
private:
	//增加技能图标
	void addDialogData();
	//设置确定取消按钮,参数：调用层对象，调用层回调函数
	void setConfirmCancelButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	void editBoxEditingDidBegin(ui::EditBox *editBox); //开始时的函数
	void editBoxEditingDidEnd(ui::EditBox *editBox); //结束时的函数
	void editBoxReturn(ui::EditBox *editBox); //输入完后点击回车时的处理
	void editBoxTextChanged(ui::EditBox *editBox, const std::string &text); //文字更改函数
	//重写触摸注册函数，重新给定触摸级别
	
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void getmoneyCallBackFunc(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;
	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSprite *ParentNode_ItemEx;
	CCRect getRect(CCNode* pNode,int i);
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	ui::EditBox *pMoneyEditBox;
    int  nKind;
	unsigned int seveMoney;
};

#endif /* defined(__MyGame__PopLayer__) */