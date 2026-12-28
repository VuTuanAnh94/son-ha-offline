
#ifndef __KuistoreBoxVN__
#define __KuistoreBoxVN__

#include "gameui/KuistoreBox.h"
USING_NS_CC;
USING_NS_CC_EXT;

enum ChestPWState
{
	CHEST_PW_CREATE = 101,
	CHEST_PW_CLOSE,
	CHEST_PW_OPEN
};


class KuistoreBoxVN:public KuistoreBox{
public:
	bool init();
	KuistoreBoxVN();
	//初始化
	//创建
	CREATE_FUNC(KuistoreBoxVN);

	static KuistoreBoxVN * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);


	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun) override;

	void changeStoreCallBackFunc(CCObject* pSender);
	void sendMoneyCallBackFunc(CCObject* pSender);
	void closesavemonyPadCallback(CCNode* pNode);
	void ChangeLockCallBackFunc(CCObject* pSender);
	void DelLockCallBackFunc(CCObject* pSender);
	void CloseLockCallback(CCNode* pNode);
	void Lock_Unlock_CallBackFunc(CCObject* pSender);
	void UpdateData(int nExboxIndex);
	void	UpdateExItem(KUiObjAtRegion* pItem, int bAdd,int exBoxIndex) override;

	void    selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch) override;
	void update(float delta) override;
private:
	bool m_savemoneyPadIsOpen;
	bool m_itemLockIsOpen;
	int oldOpened;

	CCMenuItemSprite* UnLockPassConfirm;
	CCMenuItemSprite* DelPassConfirm;
	CCMenuItemSprite* ChangePassConfirm;

	//增加技能图标
	void addDialogData();

	bool  getFreePosition(ReturnData_E* _data) override;
	void  AddObject(KUiDraggedObject* pObject)override;
};

#endif /* defined(__KuistoreBoxVN__) */