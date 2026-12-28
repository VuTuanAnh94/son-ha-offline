//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiProgressbar__
#define __KuiProgressbar__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

//#define FIGHT_SKILL_COUNT_PER_PAGE	25
//#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度

class KuiProgressbar:public CCLayer{
public: 
	KuiProgressbar();
	~KuiProgressbar();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiProgressbar);

	static KuiProgressbar * create(KUiJinDuTiaoInfo* pJinDu,CCObject * callbackListener,SEL_CallFuncN callfun);

	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	virtual void update(float delta); 
	/*virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);*/

	bool    isOpen;
private:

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
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_ItemEx;
	CCRect getRect(CCNode* pNode,int i);
	nJinDuClient proData;

	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	CCSprite *proSpr;
	unsigned long starttime;
	char ntitle[32];
	
};

#endif /* defined(__KuiProgressbar__) */