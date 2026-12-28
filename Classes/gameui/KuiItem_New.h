//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiItem_New__
#define __KuiItem_New__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "KuiEffect.h"
#include <map>

USING_NS_CC;
USING_NS_CC_EXT;

//#define FIGHT_SKILL_COUNT_PER_PAGE	25
//#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
//#define CELL_ITEM_COUNT  20

class KuiItem_New :public Layer/*, public TableViewDataSource, public TableViewDelegate*/
{
public: 
	KuiItem_New();
	~KuiItem_New();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiItem_New);

	static KuiItem_New * create(int nBtnKind,CCObject * callbackListener,SEL_CallFuncN callfun);

	//virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	void  upItemToOnePosition(ReturnData _pos, KUiObjAtRegion* pItem, int bAdd);
	void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);//物品变化
	void	UpdateItemOrDer(KUiObjAtRegion* pItem);
	void  setTouchModel(bool ver) { __TouchModel = ver; }
protected:
	typedef std::map<std::string, KUiItemdObject> _ItemData;                 //SkillId,Echance
	_ItemData m_ItemData;
	//增加技能图标
	void addDialogData();
	//设置确定取消按钮,参数：调用层对象，调用层回调函数
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//触摸函数onTouchBegan，返回true
	void closePadCallback(CCNode *pNode);
	void saveMoneyCallBackFunc(CCObject * pSender);
	void kuaiCallBackFunc(CCObject * pSender);
	void zhengCallBackFunc(CCObject * pSender);
	void ziCallBackFunc(CCObject * pSender);
	//void chaiCallBackFunc(CCObject * pSender);


	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	CCSize  m_size;
	CCSize winSize;
	CCPoint m_origin, m_origin_bak;
	int  m_BtnKind;
	CCSprite *ParentNode_Item;
	//上层对象
	CCObject * m_callbackListener;
	//回调函数
	SEL_CallFuncN m_callfun;

	CCLayer *nBtnLayerNode;

	void  layerCallBakc(CCNode *pNode);

	bool  getFreePosition(ReturnData *_data);

	void  freeAllPosition(bool clear=false);

	TableView * ItemTableView;

	Size  m_ItemSize;
	//Layout *m_pLayer;
	int  m_nNumObjects;
	ListView *ItemlistView;
	void selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);
	void touchBtnEvent_zimudai(CCObject *pSender, TouchEventType type);
	bool m_bScrolling;
	CCPoint m_lastPoint;
	Vec2 touchBeginPos;

	bool m_EqdescPadIsOpen;
	bool m_descPadIsOpen;
	bool m_isClicked;
	std::string m_doubleClickKey;
	std::string m_selectedNodeKey;
	//void ClickCallback(float dt, std::string selKey);			//点击回调
	void  closeItemPadCallback(CCNode *pNode);
	void  closesavemonyPadCallback(CCNode *pNode);

	CCRect getRect(KuiEffect* pNode);
	std::string  nstrCurSelItemKey;
	void chuanCallBackFunc(CCObject * pSender);
	void clearAllColor();
	void AddObject(KUiDraggedObject* pObject);
   void  UpdateData();
   LabelTTF* pMoneyLabel;
   LabelTTF* pXuLabel;
   LabelTTF* pJifenLabel;
   int  m_nMoney;
   int  m_nXu;
   bool  m_nIstrue;
   bool isOpen;
   bool  m_savemoneyPadIsOpen;
   bool   __TouchModel;

  //CCSprite *handNode; // 手上的物品的节点
};

#endif /* defined(__MyGame__PopLayer__) */