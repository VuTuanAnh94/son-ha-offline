#pragma once
#include <gameui/KuiGive_New.h>
#include "gameui/KuiEffect.h"
#include "gamecore/KCore.h"
#include "gamecore/GameDataDef.h"

#define ITEM_CELL_SIZE	40

class KuiGiveVN : public KuiGive_New
{
public:
	CREATE_FUNC(KuiGiveVN);

	bool init() override;
	static KuiGiveVN* create(char* strTitel, char* pContent, int nNum, char* pszCallback, char* pszError, CCObject* callbackListener, SEL_CallFuncN callfun);
private:
	Size  m_ItemSize;
	int space = 4;

	void UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer, KUiDraggedObject no);

	void addDialogData(char* strTitel, char* pContent) override;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun) override;
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent) override;
	int AddGiveObject(KUiDraggedObject* pObject, int nindex) override;
};