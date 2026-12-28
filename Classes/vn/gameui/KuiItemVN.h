//-----------------------------------
//  Created by 2021.09 
//-----------------------------------
#ifndef __KuiItemVN__
#define __KuiItemVN__

#include <gameui/KuiItem.h>

#define ITEM_CELL_SIZE	52  //每个格子的高度和宽度
class KuiItemVN:public KuiItem {
public:
	Size  m_ItemSize;
	CCMenuItemSprite* gaoConfirm;//loi rao
	CCMenuItemSprite* kuaiConfirm;//bay ban
	bool m_gaoPadIsOpen;
	char m_ShopName[64];
	int space = 6;

	bool m_PaintDinhGia;

	CREATE_FUNC(KuiItemVN);
	static KuiItemVN* create(int nBtnKind, CCObject* callbackListener, SEL_CallFuncN callfun, int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM);

	bool init();
	void addDialogData();
	void UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer, KUiDraggedObject no);
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void tanCallBackFunc(CCObject* pSender);
	void gaoCallBackFunc(CCObject* pSender);
	void biaoCallBackFunc(CCObject* pSender);
	void closeBiaoPadCallback(CCNode* pNode);
	void closegaoPadCallback(CCNode* pNode);
	void UpdateData() override;
	int AddObject(KUiDraggedObject* pObject) override;
	CCRect getRect(KuiEffect* pNode, int i) override;
	void onTouchItem(CCTouch* pTouch) override;
	void closeItemPadCallback(CCNode* pNode);
	void draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags) override;
    void postplayershopCallback(int p_dwNpcID, char p_playername[64], char p_shopname[64]) ;
	
	void BayBanCallBackFunc(CCObject* pSender);
	void closeBayBan(CCNode* pNode);
	
};

#endif /* defined(__MyGame__PopLayer__) */
