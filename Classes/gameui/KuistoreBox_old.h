
#ifndef __KuistoreBox_old__
#define __KuistoreBox_old__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "KuiEffect.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;


class KuistoreBox_old:public CCLayer{
public: 
	KuistoreBox_old();
	~KuistoreBox_old();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuistoreBox_old);

	static KuistoreBox_old * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	
	virtual void update(float delta); 
	//virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);//物品变化
	//扩展箱
	void	UpdateExItem(KUiObjAtRegion* pItem, int bAdd,int exBoxIndex);
	bool    isOpen;
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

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
	int       m_nNumObjects;

	//void    selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);
	void    AddObject(KUiDraggedObject* pObject);
	typedef std::unordered_map<std::string,KUiItemdObject> _ItemData;                 //SkillId,Echance
	_ItemData m_ItemData;

	std::string  nstrCurSelItemKey;
	void layerCallBakc(CCNode *pNode);
	CCRect getRect(KuiEffect* pNode);


	CCSprite *btnBackPic;

	void  closeItemPadCallback(CCNode *pNode);
	void  closegetmonyPadCallback(CCNode *pNode);

	
	float m_MovePosX;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool _m_itemExPadIsOpen;
	CCLayer * sItemExLayer;

	POINT m_StartPos;

	void	UpdateItemOrDer(unsigned int itemIndex, unsigned int uGenre, int nIsLock);
	void onTouchItem(CCTouch *pTouch);
	bool checkTouchItem(CCTouch *pTouch);
	bool isMove;
	bool _isTouchItem;
	Node *handNode;        // 手上的物品的节点
	
};

#endif /* defined(__KuistoreBox_old__) */