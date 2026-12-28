//---------------------------------------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//---------------------------------------------------------------
#ifndef __KuigetStringInUI__
#define __KuigetStringInUI__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuigetStringInUI:public CCLayer, public cocos2d::ui::EditBoxDelegate
{
public: 
	KuigetStringInUI();
	~KuigetStringInUI();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuigetStringInUI);
	static KuigetStringInUI * create(char* pszTitle,int nMinLen, int nMaxLen,const char* pszCallback,const char* pszError,int bNum,CCObject * callbackListener,SEL_CallFuncN callfun,int outKind=0);

	virtual void editBoxEditingDidBegin(cocos2d::ui::EditBox* editBox);
	virtual void editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox);
	virtual void editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text);
	virtual void editBoxReturn(cocos2d::ui::EditBox* editBox);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
protected:
	//增加技能图标
	void addDialogData(char* pszTitle);
	//设置确定取消按钮,参数：调用层对象，调用层回调函数
	virtual  void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	/*void editBoxEditingDidBegin(ui::EditBox *editBox); //开始时的函数
	void editBoxEditingDidEnd(ui::EditBox *editBox); //结束时的函数
	void editBoxReturn(ui::EditBox *editBox); //输入完后点击回车时的处理
	void editBoxTextChanged(ui::EditBox *editBox, const std::string &text); //文字更改函数
	*/
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	virtual void getstringgCallBackFunc(CCObject * pSender);
	void _getstringgCallBackFunc(CCObject * pSender);
	void getStringNew(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;

	CCSprite *ParentNode_ItemEx;
	CCRect getRect(CCNode* pNode,int i);
	Label* ptitleLabel;

	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	ui::EditBox *pMoneyEditBox;
	char strCallBackfun[64];
	char strErrorfun[16];
	int  minMsgLen;
	int  maxMsgLen;
	int  inPutKind;
	int  outPutKind;
};

#endif /* defined(__MyGame__PopLayer__) */