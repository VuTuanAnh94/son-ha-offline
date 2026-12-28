
#ifndef __KuiShopVN__
#define __KuiShopVN__

#include <gameui/KuiShop.h>
USING_NS_CC;
USING_NS_CC_EXT;


#define ITEM_CELL_SIZE	51
#define PAGE_MAX_COUNT_ITEM	30

class KuiShopVN:public KuiShop {
public: 
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiShopVN);

	static KuiShopVN * create(int nshopIdx,CCObject * callbackListener,SEL_CallFuncN callfun);
	void addDialoaData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	int AddObject(KUiDraggedObject* pObject, int nCount) override;
	void SetPage(int nIndex) override;
	void UpdateData() override;
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent) override;
};

#endif /* defined(__MyGame__PopLayer__) */