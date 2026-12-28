
#ifndef __KuiAttackSkillsMenu__
#define __KuiAttackSkillsMenu__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#include "Kuiplayerfun.h"
#define MAX_COUNT_C	 1

class KuiAttackSkillsMenu:public CCLayer{
public: 
	KuiAttackSkillsMenu();
	~KuiAttackSkillsMenu();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiAttackSkillsMenu);

	static KuiAttackSkillsMenu * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	bool    isOpen;
	//void _setPlayerFun(Kuiplayerfun * ver){nPlayerFun=ver;};
private:

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	void  teseCallBakc(CCNode *pNode);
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
	CCSize  winSize;
	CCLayerColor *ParentNode_Team;

	CCRect getRect(CCNode* pNode,int i);

	CCSize bgSize;
	CCSize nTextureSize;
	CCSprite *nMapPicSpr;
	bool m_bScrolling;
    float nRoleDisX;
    float nRoleDisY;
	CCPoint m_lastPoint;
	CCClippingNode *clipper[MAX_COUNT_C];
	CCSprite *nPartNode;
	CCSprite *BtnFlag;
	CCSprite *content_Map[MAX_COUNT_C];
	unsigned int __loopTime;
	CCLabelBMFont *pPointLabel;
	unsigned int nDownTime;
	CustomCommand _customCommand[MAX_COUNT_C];
	//int    msgCount;
	Sprite  *mask;
};

#endif /* defined(__KuiAttackSkillsMenu__) */