//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiPlayerTrade_old__
#define __KuiPlayerTrade_old__
#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
#define MAX_ITEM_COUNT  60
#define MAX_TRADE_COUNT  32
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/KuiEffect.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;

class KuiPlayerTrade_old:public CCLayer{
public: 
	KuiPlayerTrade_old();
	~KuiPlayerTrade_old();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiPlayerTrade_old);

	static KuiPlayerTrade_old * create(KUiPlayerItem* pOther,CCObject * callbackListener,SEL_CallFuncN callfun);
	//char* pszTitle, char* pszInitString,const int nNum,const char* pszCallback,const char* pszError

	void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);     //包袱的物品变化
	void	UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd);
	void	UpdateTarGiveItem(KUiObjAtRegion* pObj, int bAdd);
	void	UpdateTradeOperData();
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	void	__ClosePad();
	bool    isOpen;
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	void  closeItemPadCallback(CCNode *pNode);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc_fangzhi(CCObject * pSender);
	void btnCallBackFunc_quxia(CCObject * pSender);
	void okCallBackFunc_(CCObject * pSender);
	void tradeCallBackFunc(CCObject * pSender);
	void zhengCallBackFunc(CCObject * pSender);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//本人的包袱
	typedef std::unordered_map<std::string,KUiItemdObject> _ItemData;                             //SkillId,Echance
	_ItemData m_ItemData;
	//本人的物品栏
	typedef std::unordered_map<unsigned int,KUiItemdObject> _giveItemData;                 //SkillId,Echance
	_giveItemData m_giveItemData;
	//对面的物品栏
	typedef std::unordered_map<unsigned int,KUiItemdObject> _targiveItemData;
	_targiveItemData m_targiveItemData;
	
	bool  m_nIstrue;
	//int AddObject(KUiDraggedObject* pObject, int nCount);        //本人包袱的操作

	int AddGiveObject(KUiDraggedObject* pObject, int nindex); //自己面板 可操作
	int AddtarGiveObject(KUiDraggedObject* pObject, int nindex); //自己面板 可操作

	//void  UpdateItemData();
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	CCSprite *ParentNode_ItemEx;

	CCNode *ParentNode_Item;
	CCNode *ParentNode_Give;
	CCNode *ParentNode_tarGive;

	CCMenuItemSprite * okConfirm;
	CCMenuItemSprite * tradeConfirm;

	CCRect getRectItem(KuiEffect* pNode);
	CCRect getGiveItem(KuiEffect* pNode);
	CCRect gettarGiveItem(KuiEffect* pNode);
	void   OnAdjustedMoney();
	void   OnModififyMoney();
	LabelTTF* pMoneyLabel;
	LabelTTF* ptradeInfo;
	LabelTTF* m_OtherMoney;

	ui::EditBox *m_SelfMoneyBox;

	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	POINT m_StartPos_g; //格子开始的偏移 相对偏移 左上角(0,0)
	POINT m_StartPos_t; //对方物品栏

	int inCurSelItemKey;
	bool m_descPadIsOpen;
	int m_itemNum,m_giveNum,m_nNeed,m_targiveNum;

	unsigned int nBakChickTime;
	int  m_nMoney;

	KUiPlayerItem m_OtherData;
	int	 m_bAdjustingMoney;
	int	 m_nTakewithMoney;
	int	 m_nSelfTradeMoney;
	bool __IsLock;//自己时候锁定
	int bOtherLock;//对方是否锁定


	void    UpdateData();
	void    clearAllColor();
	int       m_nNumObjects;
	ListView *ItemlistView;
	void    selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);
	void    AddObject(KUiDraggedObject* pObject);
	//typedef std::unordered_map<std::string, KUiItemdObject> _ItemData;                 //SkillId,Echance
	//_ItemData m_ItemData;
	bool  getFreePosition(ReturnData_E *_data);
	void  freeAllPosition(bool clear = false);
	Size m_ItemSize;
	Vec2 touchBeginPos;
	std::string  nstrCurSelItemKey;
	void layerCallBakc(CCNode *pNode);
	CCRect getRect(KuiEffect* pNode);

};

#endif /* defined(__MyGame__PopLayer__) */