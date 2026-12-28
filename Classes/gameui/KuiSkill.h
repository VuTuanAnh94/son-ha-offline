//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------

#ifndef __Kuiskill__
#define __Kuiskill__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

#define LIVE_SKILL_COUNT			10
#define	FIGHT_SKILL_COUNT			50
#define FIGHT_SKILL_COUNT_PER_PAGE	25
#define	FIGHT_SKILL_SUB_PAGE_COUNT	FIGHT_SKILL_COUNT / FIGHT_SKILL_COUNT_PER_PAGE

class Kuiskill:public CCLayer{
public: 
	Kuiskill();
	~Kuiskill();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(Kuiskill);

	static Kuiskill * create(int m_Kind,CCObject * callbackListener,SEL_CallFuncN callfun);

	virtual void UpdateSkill(KUiSkillData* pSkill, int nIndex);
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
protected:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch,CCEvent *pEvent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	void   addskillpoint(CCObject* pSender);

	void  closeDescCallback(CCNode *pNode);
	void  closeSkilldescPadCallback(CCNode *pNode);
	int   getfreeSkillNode(int skillidx);
	CCTexture2D * GetiniData(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag=0,int bSinglePlaneCoord=0, int m_converType = 0);
	//对话框背景大小
	CCPoint m_origin, m_origin_bak;
	CCSize  m_size;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_Fight;

	Sprite * m_selMask;
	KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);
	int nRemainSkillPoint;
	LabelTTF* pSkillPointLabel;
	LabelTTF* pSkillInfoLabel;
	CCLayerColor * colorLayer;

	int  nSkillCount;
	int  nCurSelindex;

	bool m_bScrolling;
	CCPoint m_lastPoint;
};

#endif /* defined(__MyGame__PopLayer__) */
