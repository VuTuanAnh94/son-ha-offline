
#ifndef __KuiPlayerSelFun__
#define __KuiPlayerSelFun__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiPlayerSelFun:public CCLayer{
public: 
	KuiPlayerSelFun();
	~KuiPlayerSelFun();


	virtual bool init(int nSelIndex,int nRelation);
	//初始化
	//virtual bool init();
	//创建
	//CREATE_FUNC(KuiPlayerSelFun);

	static KuiPlayerSelFun * create(char * strNpcName,int nSelIndex,int nRelation,CCObject * callbackListener,SEL_CallFuncN callfun);
	//char* pszTitle, char* pszInitString,const int nNum,const char* pszCallback,const char* pszError
//	void    setRegisterWithTouchDispatcher(int ver);
	virtual void update(float delta);
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
protected:
	//增加技能图标
	void addDialogData(char * strNpcName);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	void  closeItemPadCallback(CCNode *pNode);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void okCallBackFunc(CCObject * pSender);

	void oktouchEvent(CCObject *pSender, TouchEventType type);
	//上层对象
	CCObject * m_callbackListener;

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
	LabelTTF* pNameLabel;
	bool m_descPadIsOpen;
	int __nSelIndex;
	int __nRelation;
	Layer *m_pMainLayer;
	char nRoleName[64];
	Button* button_jiaoyi;
	Button* button_chakan;
	Button* button_chousha;
	Button* button_rudui;
	Button* button_tanwei;
	Button* button_rubang;
	Button* button_liaotian;
	void setButtonEnble(bool ver);
};
#endif /* defined(__MyGame__PopLayer__) */