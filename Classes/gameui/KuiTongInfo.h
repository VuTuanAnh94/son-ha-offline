//------------------------------------
//  Created by 横刀向天笑 QQ:25557432.
//------------------------------------

#ifndef __KuiTongInfo__
#define __KuiTongInfo__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "ui/UIVideoPlayer.h"
#include "ui/CocosGUI.h"

enum BTN_PAGE_TONG
{
	TONG_PAGE_BASE = 1, //基本信息
	TONG_PAGE_ZHAOMU_0,
	TONG_PAGE_ZHAOMU_1,//招募
	TONG_PAGE_FUN_0,//功能分配
	TONG_PAGE_WORK,//作坊
	TONG_PAGE_FUN_1, //功能使用
	TONG_PAGE_COUNT,
};

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiTongInfo:public CCLayer{
public: 
	KuiTongInfo();
	~KuiTongInfo();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTongInfo);

	static KuiTongInfo * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	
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

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc(CCObject * pSender);
	
	void touchPageBtnEvent(CCObject *pSender, TouchEventType type);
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


	Layer *m_pMainLayer;


	Button* btnPageBox_1;//分页按钮
	Button* btnPageBox_2;
	Button* btnPageBox_3;
	Button* btnPageBox_4;
	Button* btnPageBox_5;
	Button* btnPageBox_6;
	Button* btnPageBox_7;

	Layer * _PageLayer_1;//分页面板
	Layer * _PageLayer_2;
	Layer * _PageLayer_3;
	Layer * _PageLayer_4;
	Layer * _PageLayer_5;
	Layer * _PageLayer_6;
	Layer * _PageLayer_7;

	int  pege_state;

	CCSize btnSize;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;

    int   __nSelIndex;

};

#endif /* defined(__KuiTongInfo__) */