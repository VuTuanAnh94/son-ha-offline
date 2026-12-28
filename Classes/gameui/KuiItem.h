//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiItem__
#define __KuiItem__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "KuiEffect.h"
#include <map>
#include <gamecore/GameDataDef.h>
#include <gameui/Uiglobaldata.h>


USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

#define FIGHT_SKILL_COUNT_PER_PAGE	25
#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
#define MAX_ITEM_COUNT  60

class KEquipmentArray
{
public:
	KLinkArray	m_Link;
	int		FindSame(int nIdx);
};


class KuiItem:public CCLayer{
public: 
	KuiItem();
	~KuiItem();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiItem);

	static KuiItem * create(int nBtnKind,CCObject * callbackListener,SEL_CallFuncN callfun);

	//virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	void	UpdateItemOrDer(/*KUiObjAtRegion* pItem*/unsigned int itemIndex, unsigned int uGenre, int nIsLock);
	virtual void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);//物品变化
	void    setCanMove(bool ver){__isCanMove =ver;};
	void    setItemUiPos(CCPoint _nPos);
	void    setTouchModel(bool ver){__TouchModel=ver;}
    void 	kuaiCallBackFunc(CCObject * pSender);
	Vec2 	convertPixelToGrid(Vec2 pixelPos);
	bool 	HasItemAtGrid(int place, int gridX, int gridY);
	bool    isOpen;
protected:
	//增加技能图标
	void addDialogData();
	//设置确定取消按钮,参数：调用层对象，调用层回调函数
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch,CCEvent *pEvent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	virtual void onTouchItem(CCTouch *pTouch);
	bool checkTouchItem(CCTouch *pTouch);

	void closePadCallback(CCNode *pNode);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	
	void zhengCallBackFunc(CCObject * pSender);


	void saveMoneyCallBackFunc(CCObject * pSender);

	void  layerCallBakc(CCNode *pNode);
	
	void closesavemonyPadCallback(CCNode *pNode);

	KEquipmentArray	m_sListEquipment;
	
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCPoint m_origin_bak;
	CCSize  m_size;
	CCSize winSize;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_Item;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	virtual CCRect getRect(KuiEffect* pNode,int i);
	LabelTTF* pMoneyLabel;
	LabelTTF* pXuLabel;
	LabelTTF* pJifenLabel;
	LabelTTF* pLimitItemLabel;
	
	CCLayerColor * colorLayer;
	//CCAction* red;
	CCMenu * savemenu;

	bool m_descPadIsOpen;
	bool m_TempPadIsOpen;
	bool m_EqdescPadIsOpen;
	int  m_nMoney;
	int  m_nXu;
	int  m_nNumObjects;
	POINT m_StartPos;//格子开始的偏移 相对偏移 左上角(0,0)
	//KUiItemdObject m_ItemData[MAX_ITEM_COUNT];//KUiItemObject
	virtual int AddObject(KUiDraggedObject* pObject);
	typedef std::map<std::string,KUiItemdObject> _ItemData;                 //SkillId,Echance
	_ItemData m_ItemData;

	//int   m_CurSelItemIndex;
	void  closeItemPadCallback(CCNode *pNode);
	virtual void  UpdateData();
	std::string  nstrCurSelItemKey;
	float m_MovePosX;
	bool  m_nIstrue;
	bool  m_savemoneyPadIsOpen;
	unsigned int nBakChickTime;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;

	CCLayer *nBtnLayerNode;
	int  m_BtnKind;
	bool __TouchModel;

	Layer *m_pUiLayer;

	void touchBtnEvent_zimudai(CCObject *pSender, TouchEventType type);

	bool isMove;
	bool _isTouchItem;

	Node *handNode;        // 手上的物品的节点
	HandNode _handData;
};

#endif /* defined(__MyGame__PopLayer__) */
