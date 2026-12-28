
#ifndef __KuiDynamicShop__
#define __KuiDynamicShop__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#define FIGHT_SKILL_COUNT_PER_PAGE	25
#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
#define PAGE_MAX_COUNT_ITEM	60
#define	MAX_DYNANMIC_PAGETAB 12
class KuiDynamicShop:public CCLayer{
public: 
	KuiDynamicShop();
	~KuiDynamicShop();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiDynamicShop);

	static KuiDynamicShop * create(BuySellInfo* pBSinfo,CCObject * callbackListener,SEL_CallFuncN callfun);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
protected:
	void UpdateData(int nSellIdx=0);
	//增加技能图标
	virtual void addDialoaData();
	virtual void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);


	void touchPageBtnEvent(CCObject *pSender, TouchEventType type);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buyCallBackFunc(CCObject * pSender);
	//上一页
	void backCallBackFunc(CCObject * pSender);
	//下一页
	void nextCallBackFunc(CCObject * pSender);
	void closeCallBackFunc(CCObject * pSender);
	void closedescPadCallback(CCNode *pNode);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCPoint m_origin_bak;
	CCSize  m_size;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_ItemEx;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	virtual CCRect getRect(CCNode* pNode,int i);
	virtual void   SetPage(int nIndex);
    virtual int    AddObject(KUiDraggedObject* pObject, int nCount);
	void	Clear();
	void	SellSortChange(int i);
	Layer *m_pLayer;
	Button* btnPageBox[MAX_DYNANMIC_PAGETAB];
	Label* pMoneyLabel;
	Label* pXuLabel;
	CCLayerColor * colorLayer;

	CCNode * ItemNode;//一个层
	//int  m_nMoney;
	//int  m_nXu;
	//int  m_nNumObjects;
	int m_nObjCount;
	int m_CurShopIdx;
	int m_nPageCount;
	int	m_nCurrentPage;  //当前页
	int	m_nCurrentCount;
	int m_ItemIndex[PAGE_MAX_COUNT_ITEM];
	KUiObjAtContRegion* m_pObjsList;
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	bool m_descPadIsOpen;
	int m_selItemIndex;
	ui::EditBox *pstrEditBox_count;
	BuySellInfo m_pBSinfo;
	int m_nSellTypeCount;
	int m_nCurrentShopId[MAX_DYNANMIC_PAGETAB];

	bool m_bScrolling;
	CCPoint m_lastPoint;
};

#endif /* defined(__MyGame__PopLayer__) */