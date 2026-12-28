
#ifndef __KuiDynamicShopVN__
#define __KuiDynamicShopVN__

#include <gameui/KuiDynamicShop.h>

#define ITEM_CELL_SIZE	51   
#define PAGE_MAX_COUNT_ITEM	12
#define ITEM_BG_SIZE_X 205 
#define ITEM_BG_SIZE_Y 95

class KuiDynamicShopVN:public KuiDynamicShop {
public:
	bool m_buyPadIsOpen;
	//����
	CREATE_FUNC(KuiDynamicShopVN);

	static KuiDynamicShopVN * create(BuySellInfo* pBSinfo,CCObject * callbackListener,SEL_CallFuncN callfun);

	bool init();
	void addDialoaData() override;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun) override;
	void buyCallBackFunc(CCObject* pSender);
	void closeBuyPadCallback(CCNode* pNode);
	void CardCallBackFunc(CCObject* pSender);
	string MoneyDescType(int nSeries);
	int  AddObject(KUiDraggedObject* pObject, int nCount) override;
	void SetPage(int nIndex) override;
	Label* m_CurPageText;
	//CCRect getRect(CCNode* pNode, int i) override;
};

#endif /* defined(__MyGame__PopLayer__) */