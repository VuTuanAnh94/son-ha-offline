//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiPlayerTradeVN__
#define __KuiPlayerTradeVN__

#include "gameui/KuiPlayerTrade.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuiPlayerTradeVN:public KuiPlayerTrade{
public:

	CREATE_FUNC(KuiPlayerTradeVN);

	virtual bool init();

	static KuiPlayerTradeVN * create(KUiPlayerItem* pOther,CCObject * callbackListener,SEL_CallFuncN callfun);





	//char* pszTitle, char* pszInitString,const int nNum,const char* pszCallback,const char* pszError

	void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);
	void	UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd);
	void	UpdateTarGiveItem(KUiObjAtRegion* pObj, int bAdd);
	void	UpdateTradeOperData();


	bool    isOpen;
private:
	//增加技能图标
	void addDialogData();





	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);




	//执行上层对象的回调函数，关闭弹出框


	void btnCallBackFunc_quxia(CCObject * pSender);



	typedef std::unordered_map<std::string,KUiItemdObject> _ItemData;                             //SkillId,Echance
	_ItemData m_ItemData;
	//本人的物品栏
	typedef std::unordered_map<unsigned int,KUiItemdObject> _giveItemData;                 //SkillId,Echance
	_giveItemData m_giveItemData;
	//对面的物品栏
	typedef std::unordered_map<unsigned int,KUiItemdObject> _targiveItemData;
	_targiveItemData m_targiveItemData;
	
	bool  m_nIstrue;
	void AddObject(KUiDraggedObject* pObject);        //本人包袱的操作
    int AddGiveObject(KUiDraggedObject* pObject, int nindex); //自己面板 可操作
    int AddtarGiveObject(KUiDraggedObject* pObject, int nindex); //自己面板 可操作
	void   OnModififyMoney() override;
	void okCallBackFunc_(CCObject* pSender) override;
	//void  UpdateItemData();
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;


	CCNode *ParentNode_Item;
	CCNode *ParentNode_Give;


	CCMenuItemSprite * okConfirm;







	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	POINT m_StartPos_g; //格子开始的偏移 相对偏移 左上角(0,0)
	POINT m_StartPos_t; //对方物品栏


	bool m_descPadIsOpen;
	int m_itemNum,m_giveNum,m_nNeed,m_targiveNum;

	unsigned int nBakChickTime;
	int  m_nMoney;

	KUiPlayerItem m_OtherData;



	void    clearAllColor(int type);
	int       m_nNumObjects;
	ListView *ItemlistView;
	void    selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);

	//typedef std::unordered_map<std::string, KUiItemdObject> _ItemData;                 //SkillId,Echance
	//_ItemData m_ItemData;

	void UpdateData();

	bool getFreePosition(ReturnData_E* _data, int type);
	void freeAllPosition(bool clear = false);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);

	Size m_ItemSize;
	Vec2 touchBeginPos;
	std::string  nstrCurSelItemKey;

	ListView* ItemlistViewPlayerTrade;
	ListView* ItemlistViewOtherTrade;
    _ItemData m_ItemOtherData;
	_ItemData m_ItemPlayerData;

};

#endif /* defined(__MyGame__PopLayer__) */