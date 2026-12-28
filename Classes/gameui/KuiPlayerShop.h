
#ifndef __KuiPlayerShop__
#define __KuiPlayerShop__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/KuiEffect.h" 
#include "../gamecore/KCore.h"

USING_NS_CC;
USING_NS_CC_EXT;

#define FIGHT_SKILL_COUNT_PER_PAGE	25
#define ITEM_CELL_SIZE	51
#define PAGE_MAX_COUNT_ITEM	60
class KuiPlayerShop:public CCLayer{
public: 
	KuiPlayerShop();
	~KuiPlayerShop();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiPlayerShop);

	static KuiPlayerShop * create(KUiPlayerItem* pDest,CCObject * callbackListener,SEL_CallFuncN callfun);
	void UpdateItem();
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
protected:
	void UpdateData(KUiPlayerItem* pDest);
	//增加技能图标
	virtual void addDialoaData();
	virtual void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数onTouchBegan，返回true
	virtual bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
 
	//关闭弹出框

	void UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer, KUiDraggedObject no);
	virtual void closePopLayer(CCObject* pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buyCallBackFunc(CCObject * pSender);
	//上一页
	void backCallBackFunc(CCObject * pSender);
	//下一页
	void nextCallBackFunc(CCObject * pSender);
	virtual void closeCallBackFunc(CCObject * pSender);
	void closedescPadCallback(CCNode *pNode);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	//对话框背景精灵
	CCSprite *ParentNode_ItemEx;
	void SetPage(int nIndex);
	CCRect getRect(KuiEffect* pNode); 
	virtual int    AddObject(KUiDraggedObject* pObject, int nCount);
	void	Clear();
	LabelTTF* pNameLabel;
	CCLayerColor * colorLayer;
	CCNode * ItemNode;//一个层
	int m_nObjCount;
	int m_nPageCount;
	int	m_nCurrentPage;  //当前页
	int	m_nCurrentCount;
	int m_ItemIndex[PAGE_MAX_COUNT_ITEM];
	KUiObjAtContRegion* m_pObjsList;
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	bool m_descPadIsOpen;
	int m_selItemIndex;
	KUiPlayerItem m_Dest;
	int	m_nMark;
	void layerCallBakc(CCNode *pNode);
	Size  m_ItemSize;
	int space = 5;
	
};

#endif /* defined(__MyGame__PopLayer__) */