//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __Kuiduan__
#define __Kuiduan__
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../engine/KIniFile.h"
#include "../engine/KTabFile.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;

class Kuiduan:public CCLayer,public ui::EditBoxDelegate
{
public: 
	Kuiduan();
	~Kuiduan();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(Kuiduan);

	static Kuiduan * create(int nType,CCObject * callbackListener,SEL_CallFuncN callfun);
	virtual void update(float delta);
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//重写触摸注册函数，重新给定触摸级别
	

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch,CCEvent *pEvent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	void  closeItemPadCallback(CCNode *pNode);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void okCallBackFunc(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;
	//回调函数
	SEL_CallFuncN m_callfun;

	bool  m_nIstrue;
	//对话框背景大小
	CCPoint m_origin, m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵
	CCSprite *ParentNode_ItemEx;
	CCRect getRectItem(CCNode* pNode,int i);
	CCLayerColor * colorLayer;
	bool m_descPadIsOpen;
	int  m_nItemType;
	unsigned int nBakChickTime;

	ui::EditBox  *xingEditBox;
	ui::EditBox  *levEditBox;

	LabelTTF *itemCountLabel;
	LabelTTF *itemMoneyLabel;
	LabelTTF *okDoLabel;

	KTabFile   nduanzhao;

	int  nXing;
	int  nLevel;
	bool isUpData;

	bool m_bScrolling;
	CCPoint m_lastPoint;

	//开始进入编辑
	virtual void editBoxEditingDidBegin(cocos2d::ui::EditBox* editBox);
	//结束编辑
	virtual void editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox);
	//编辑框文本改变
	virtual void editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text);
	//当触发return后的回调函数
	virtual void editBoxReturn(cocos2d::ui::EditBox* editBox);
};

#endif /* defined(__MyGame__PopLayer__) */