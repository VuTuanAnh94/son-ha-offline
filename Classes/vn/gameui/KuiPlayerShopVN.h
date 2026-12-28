#pragma once
#include "gameui/KuiPlayerShop.h"
#define ITEM_CELL_SIZE	39

class KuiPlayerShopVN : public KuiPlayerShop
{
public:
	CREATE_FUNC(KuiPlayerShopVN);
	static KuiPlayerShopVN* create(KUiPlayerItem* pDest, CCObject* callbackListener, SEL_CallFuncN callfun);
	bool init() override;
private:
	Size  m_ItemSize;
	int space = 5;

	void addDialoaData() override;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun) override;
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent) override;
	int AddObject(KUiDraggedObject* pObject, int nCount) override;

	void UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer, KUiDraggedObject no);
	void closePopLayer(CCObject* pSender) override;
	void closeCallBackFunc(CCObject* pSender) override;
};

