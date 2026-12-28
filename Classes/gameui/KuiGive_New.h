//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------

#ifndef __KuiGive_New__
#define __KuiGive_New__
#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
#define MAX_ITEM_COUNT  60
#define MAX_GIVE_COUNT  24
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include <map>

#include "KuiEffect.h"
#include "../gamecore/KCore.h"

USING_NS_CC;
USING_NS_CC_EXT;

//#define FIGHT_SKILL_COUNT_PER_PAGE	25
//#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度

class KuiGive_New:public CCLayer{
public: 
	KuiGive_New();
	~KuiGive_New();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiGive_New);

	static KuiGive_New * create(char * strTitel,char *pContent,int nNum,char* pszCallback,char* pszError,CCObject * callbackListener,SEL_CallFuncN callfun);
	void	UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd);
	virtual void update(float delta);
	//virtual void draw();

	bool    isOpen;
protected:
	//增加技能图标
	virtual void addDialogData(char * strTitel,char *pContent);
	virtual void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数ccTouchBegan，返回true
	virtual bool onTouchBegan(CCTouch *pTouch,CCEvent *pEvent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	void  closeItemPadCallback(CCNode *pNode);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc_quxia(CCObject * pSender);
	void okCallBackFunc(CCObject * pSender);

	void  layerCallBakc(CCNode *pNode);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	typedef std::unordered_map<std::string,KUiItemdObject> _giveItemData;                 //SkillId,Echance
	_giveItemData m_giveItemData;

	bool  m_nIstrue;
	virtual int AddGiveObject(KUiDraggedObject* pObject, int nindex);
	//void  UpdateGiveItemData();
	//对话框背景大小
	CCPoint m_origin;
	CCPoint m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵
	CCSprite *ParentNode_ItemEx;
	CCRect getGiveItem(CCNode* pNode);
	POINT m_StartPos_g; //格子开始的偏移 相对偏移 左上角(0,0)
	int  m_ngiveItemNumObjects;
	std::string inCurGiveItemKey;
	bool m_descPadIsOpen;
	int m_itemNum,m_giveNum,m_nNeed;
	char   m_Callback[64];
	char   m_Error[16];
	//unsigned int nBakChickTime;

	bool m_bScrolling;
	CCPoint m_lastPoint;
	//unsigned int nDownTime;
	//CCLayer * sDescLayer;
};

#endif /* defined(__MyGame__PopLayer__) */