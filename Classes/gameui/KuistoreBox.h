
#ifndef __KuistoreBox__
#define __KuistoreBox__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "KuiEffect.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;


class KuistoreBox:public CCLayer{
public: 
	KuistoreBox();
	~KuistoreBox();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuistoreBox);

	static KuistoreBox * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	
	virtual void update(float delta); 
	//virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);//物品变化
	//扩展箱
	virtual void	UpdateExItem(KUiObjAtRegion* pItem, int bAdd,int exBoxIndex);
	bool    isOpen;
protected:
	//增加技能图标
	void addDialogData();
	virtual void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void getmoneyCallBackFunc(CCObject * pSender);
	void buttonCallBackFunc(CCObject * pSender);
	void openboxCallBackFunc(CCObject * pSender);

	void closeItemKuoPadCallback(CCNode *pNode);

	void zenliCallBackFunc(CCObject * pSender);
	void diuCallBackFunc(CCObject * pSender);
	void chuCallBackFunc(CCObject * pSender);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCPoint m_origin_bak;
	CCSize  m_size;
	CCSize winSize;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_Item;

	LabelTTF* pMoneyLabel;

	CCLayerColor * colorLayer;

	bool m_descPadIsOpen;
	bool m_getmoneyPadIsOpen;
	int  m_nMoney;


	void    UpdateData();
	void    clearAllColor();
	int       m_nNumObjects;
	ListView *ItemlistView;
	virtual void    selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);
	virtual void    AddObject(KUiDraggedObject* pObject);
	typedef std::unordered_map<std::string,KUiItemdObject> _ItemData;                 //SkillId,Echance
	_ItemData m_ItemData;
	virtual bool  getFreePosition(ReturnData_E *_data);
	void  freeAllPosition(bool clear = false);
	Size m_ItemSize;
	Vec2 touchBeginPos;
	std::string  nstrCurSelItemKey;
	void layerCallBakc(CCNode *pNode);
	CCRect getRect(KuiEffect* pNode);


	CCSprite *btnBackPic;
	//int   m_CurSelItemIndex;
	void  closeItemPadCallback(CCNode *pNode);
	void  closegetmonyPadCallback(CCNode *pNode);

	
	float m_MovePosX;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool _m_itemExPadIsOpen;
	CCLayer * sItemExLayer;
	
};

#endif /* defined(__MyGame__PopLayer__) */