
#ifndef __KuiItemEx__
#define __KuiItemEx__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "KuiEffect.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuiItemEx:public CCLayer{
public: 
	KuiItemEx();
	~KuiItemEx();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiItemEx);

	static KuiItemEx * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	
	//virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
	
	void	   UpdateItem(KUiObjAtRegion* pItem, int bAdd);//物品变化
	void    setCanMove(bool ver){__isCanMove =ver;};
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
//	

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
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(KuiEffect* pNode);

	void    UpdateData();
	void    clearAllColor();
	int  m_nNumObjects;
	ListView *ItemlistView;
	void selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);
	typedef std::unordered_map<std::string,KUiItemdObject> _ItemData;                 //SkillId,Echance
	_ItemData m_ItemData;

	int  m_nIstrue;

	std::string nstrCurSelItemKey;
	Vec2 touchBeginPos;

	bool m_descPadIsOpen;
	void AddObject(KUiDraggedObject* pObject);
	CCSprite *btnBackPic;
//	unsigned int nBakChickTime;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;


	bool  getFreePosition(ReturnData_E *_data);
	void  freeAllPosition(bool clear = false);

	Size m_ItemSize;
};

#endif /* defined(__MyGame__PopLayer__) */