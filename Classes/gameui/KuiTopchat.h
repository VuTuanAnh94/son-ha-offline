//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiTopchat__
#define __KuiTopchat__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiTopchat:public CCLayer{
public: 
	KuiTopchat();
	~KuiTopchat();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTopchat);

	static KuiTopchat * create(char *msg, char *name, float posX, float posY,CCObject * callbackListener,SEL_CallFuncN callfun);

	void mianDialogSet( float posX, float posY);
	//virtual void update(float delta); 
	//virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	void setChatPosition(Point _pos);
	bool    isOpen;
	
	void	Show(char* pInformation, const char* pName);//显示窗口
private:
	
	//增加技能图标
	void addDialogData(char *msg, char *name);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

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
//	CCSprite * m_bgSprite;
	CCSprite *ParentNode_ItemEx;

	CCRect getRect(CCNode* pNode,int i);
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	ui::RichText* chatRickText;
	CCSize nRenderSize;
	unsigned int  chatKey;
	float oldPosX;
	float oldPosY;
};

#endif /* defined(__MyGame__PopLayer__) */