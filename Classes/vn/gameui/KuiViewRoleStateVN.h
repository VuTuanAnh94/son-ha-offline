#pragma once
#ifndef __KuiViewRoleStateVN_H__
#define __KuiViewRoleStateVN_H__
#include <gameui/KuiViewRoleState.h>

using namespace cocos2d;
using namespace std;

#define ITEM_CELL_SIZE	35

class KuiViewRoleStateVN : public KuiViewRoleState
{
public:
	CREATE_FUNC(KuiViewRoleStateVN);

	bool init() override;
	static KuiViewRoleStateVN* create(KUiPlayerItem* pDest, CCObject* callbackListener, SEL_CallFuncN callfun);
private:
	void addDialogData() override;
	void addpicBox(int index, int nItemIndx, bool isAdd) override;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun) override;
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent) override;
	void UpdateBaseData(KUiPlayerItem* pDest) override;

	Sprite* AvatarSpr;
	LabelTTF* pTongName;
	LabelTTF* pRank;
	CCLabelBMFont* pPhucDuyen;
	CCLabelBMFont* pDanhVong;
};

#endif