#ifndef __KuiItemImmediaBoxVN__
#define __KuiItemImmediaBoxVN__
#pragma once
#include<gameui/KuiItemImmediaBox.h>

using namespace cocos2d;

USING_NS_CC;
USING_NS_CC_EXT;

#define	UPB_IMMEDIA_ITEM_COUNT	3

class KuiItemImmediaBoxVN : public KuiItemImmediaBox
{
public:
	CREATE_FUNC(KuiItemImmediaBoxVN);
	static KuiItemImmediaBoxVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);
	bool init() override;
	void UpdateImmediaItem(int nIndex, unsigned int uGenre, unsigned long nameID);
	void TempUpdataImmediacy();
	void clearItemData();

private:
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void  HoldObject_(int nType, int nBoxIndex, unsigned long nameID, bool isAdd);
	void ImmediaCallback(CCObject* pSender);
	CCMenu* ImmediaMenu_1;
};

#endif