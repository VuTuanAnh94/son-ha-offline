//-----------------------------------
//  Created by ∫·µ∂œÚÃÏ–¶ QQ:25557432
//-----------------------------------
#ifndef __KuiRoleStateVN__
#define __KuiRoleStateVN__

#include <gameui/KuiRoleState.h>
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

#define ITEM_CELL_SIZE	35

class KuiRoleStateVN:public KuiRoleState {
public: 
	enum AddPointType
	{
		POWERTYPE = 1,
		LIFETYPE,
		SPEEDTYPE,
		MANADAMAGETYPE,
	};

	bool m_addPadIsOpen;
	int m_addType;
	CCMenuItemImage* AvatarSpr;
	CREATE_FUNC(KuiRoleStateVN);
	static KuiRoleStateVN* create(char* title, CCObject* callbackListener, SEL_CallFuncN callfun, int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE);
	bool init() override;
	void AvatarCallback(CCObject* pSender);
	void DinhCallBack(CCObject* pSender);
	void AddPointCallBack(CCObject* pObject, TouchEventType pEvent);
	void addDialogData() override;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void addpicBox(int index, int nItemIndx, bool isAdd);
	void onTouchEnded(CCTouch* pTouch, CCEvent* pEvent) override;
	void onTouchItem(CCTouch* pTouch) override;
    void onTouchItemByIdx(int itemIdx);
	void BreathAttributeUpdate() override;
	void DoAddPointCallback(CCNode* pNode);
	void CheckBoxCallBackFunc(CCObject* pObject, CheckBoxEventType pEvent);

    void layerCallBakc(CCNode *pNode);
private:
	LabelTTF* p_PuFang;
	LabelTTF* p_BingFang;
	LabelTTF* p_LeiFang;
	LabelTTF* p_HuoFang;
	LabelTTF* p_DuFang;
};

#endif /* defined(__MyGame__PopLayer__) */