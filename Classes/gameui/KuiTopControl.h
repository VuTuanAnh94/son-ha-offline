
#ifndef __KuiTopControl__
#define __KuiTopControl__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

//快捷物品描绘 
//class KImmediaItem_
//{
//public:
//	int m_nIndex;
//	int m_uid;
//	KImmediaItem_() :m_nIndex(-1){}
//};

USING_NS_CC;
USING_NS_CC_EXT;

class KuiTopControl:public CCLayer{
public: 
	KuiTopControl();
	~KuiTopControl();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTopControl);

	static KuiTopControl * create_(int nCurIndex=0);
	
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;

	void    setCanMove(bool ver){__isCanMove =ver;};
	void    setTouchBool(bool ver){nTouchBool=ver;};
	void    setNpcIndex(bool ver){n_CurNpcIndex=ver;};
	bool    getScrolling(){return m_bScrolling;};
	void    moveLayer(CCPoint n_location,CCPoint n_LocationInView);
	void    EndedLayer();
	//void    setRegisterWithTouchDispatcher(int nVer);

	void    upRoleInfo(float nMinVer,float nMaxVer,int nKind);
protected:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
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
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	CCLayerColor *ParentNode_ItemEx;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);
	unsigned int nBakChickTime;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;
	bool nTouchBool;

	Label* plifeLabel; //生命
	Label* pNeiLiLabel;//内力
	Label* pTiLiLabel;//体力
	Label * pExpLabel;//经
	CCLabelBMFont* plevelLabel;//等级
	//CCLabelBMFont* pPaiLabel; //排名
	Label* pPaiLabel;//fix by tuanln

	CCSprite *bgSprite;
	CCSprite* plife_spr; //生命
	CCSprite* pNeiLi_spr;//内力
	CCSprite* pTiLi_spr;//体力
	CCSprite* pExp_spr;//经验


	bool m_RoleStatePadIsOpen;
	int  n_CurNpcIndex;
};

#endif /* defined(__MyGame__PopLayer__) */