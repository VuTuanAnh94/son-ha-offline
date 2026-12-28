
#ifndef __KuiItemEx_old__
#define __KuiItemEx_old__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "KuiEffect.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuiItemEx_old:public CCLayer{
public: 
	KuiItemEx_old();
	~KuiItemEx_old();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiItemEx_old);

	static KuiItemEx_old * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	//virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
	
	void	   UpdateItem(KUiObjAtRegion* pItem, int bAdd);//物品变化
	void    setCanMove(bool ver){__isCanMove =ver;};
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void qiCallBackFunc(CCObject * pSender);
	void quCallBackFunc(CCObject * pSender);
	void zenliCallBackFunc(CCObject * pSender);
	void closeItemPadCallback(CCNode *pNode);
	void layerCallBakc(CCNode *pNode);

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
	CCSprite *ParentNode_ItemEx;

	CCRect getRect(KuiEffect* pNode);

	void    UpdateData();

	int  m_nNumObjects;

	typedef std::unordered_map<std::string,KUiItemdObject> _ItemData;                 //SkillId,Echance
	_ItemData m_ItemData;

	int  m_nIstrue;

	std::string nstrCurSelItemKey;

	bool m_descPadIsOpen;
	void AddObject(KUiDraggedObject* pObject);
	CCSprite *btnBackPic;

	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;

	void	UpdateItemOrDer(unsigned int itemIndex, unsigned int uGenre, int nIsLock);
	void onTouchItem(CCTouch *pTouch);
	bool checkTouchItem(CCTouch *pTouch);
	bool isMove;
	bool _isTouchItem;
	Node *handNode;        // 手上的物品的节点

	POINT m_StartPos;
	CCSprite *testSpr;
	bool  checkFreePosition(CCTouch *pTouch);
};

#endif /* defined(__KuiItemEx_old__) */