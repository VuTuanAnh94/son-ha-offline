//-----------------------------------
//技能状态小图显示
// 2018.10 Created by 横刀向天笑 QQ:25557432 
//-----------------------------------

#ifndef __KuiStateSkillControl__
#define __KuiStateSkillControl__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

USING_NS_CC;
USING_NS_CC_EXT;

class KuiStateSkillControl:public CCLayer{
public: 

	struct skillIcondata
	{
		int	 buffid;
		int IsDebuff;
		char buffName[64];
		char  buffPath[128];
		char  buffdesc[128];
	};


	KuiStateSkillControl();
	~KuiStateSkillControl();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiStateSkillControl);

	static KuiStateSkillControl * create_(int nCurIndex=0);
	
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;

	void    setCanMove(bool ver){__isCanMove =ver;};
	void    setTouchBool(bool ver){nTouchBool=ver;};
	void    setNpcIndex(bool ver){n_CurNpcIndex=ver;};
	void    setLayerVisible(bool ver);
	bool    getScrolling(){return m_bScrolling;};
	void    moveLayer(CCPoint n_location,CCPoint n_LocationInView);
	void    EndedLayer();
	void    upRoleInfo(float nMinVer,float nMaxVer,int nKind);
protected:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数ccTouchBegan，返回true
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

	//CCLabelBMFont* plifeLabel; //生命
	typedef std::unordered_map<int, skillIcondata> _SkillBuffData;
	_SkillBuffData skillBuffData;

	bool m_RoleStatePadIsOpen;
	int  n_CurNpcIndex;
};

#endif /* defined(__MyGame__PopLayer__) */