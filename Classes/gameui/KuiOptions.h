//---------------------------------------------------------------------------
// File:	Klogin_f_MrTuan.h
// Date:	2021.08.31
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------

#ifndef __KuiOptions__
#define __KuiOptions__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "engine/KIniFile.h"
#include <vn/gameui/CCLayerUI.h>

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;


enum CHECK_BOX_TAG_OPTIONS {
    BOX_TAG_HIDE_NPC = 5,
    BOX_TAG_HIDE_PLAYER,
    BOX_TAG_HIDE_NAME,
    BOX_TAG_HIDE_MISSLE,
    BOX_TAG_HIDE_HOME_TREE,
    BOX_TAG_SAME_PLAYER,
	BOX_TAG_SAME_SKILL,
	BOX_TAG_AUTO_PLAY,
};


class KuiOptions :public CCLayerUI {
public:
	KuiOptions();
	~KuiOptions();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiOptions);

	static KuiOptions* create(bool isInGame, CCObject* callbackListener, SEL_CallFuncN callfun);

	virtual void update(float delta);
	virtual void draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags);

	bool    isOpen;
	void    setCanMove(bool ver) { __isCanMove = ver; };
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别


	void leaveCallBackFunc(CCObject* pSender);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);
	void onTouchMoved(CCTouch* pTouch, CCEvent* pEvent);
	void onTouchEnded(CCTouch* pTouch, CCEvent* pEvent);
	//关闭弹出框
	void closePopLayer(CCObject* pSender);
	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject* pSender);
	void valueChanged(CCObject* sender, Control::EventType controlEvent);
	void btnUyThacBackFunc(CCObject* pSender);
	void btnLogoutBackFunc(CCObject* pSender);
	void checkboxValueChanged(CCObject* sender);
	void delConfigCallBackFunc(CCObject* pSender);
	
	//上层对象
	CCObject* m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵

	CCSprite* ParentNode_Task;

	CCRect getRect(CCNode* pNode, int i);

	CCLayerColor* colorLayer;


	CCSize btnSize;

	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;

	int   __nSelIndex;

	KIniFile n_SettingFile;
	Label* m_bgSoundLabel;
	Label* m_bgMusicLabel;
	Label* m_bgScaleLabel;
	Label* m_bgLimit_FPS_Label;

	bool isLoad;
	bool isInGame;
};

#endif /* defined(__KuiOptions__) */
