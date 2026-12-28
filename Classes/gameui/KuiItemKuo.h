//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiItemKuo__
#define __KuiItemKuo__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "KuiEffect.h"

USING_NS_CC;
USING_NS_CC_EXT;


class KuiItemKuo:public CCLayer{
public: 
	KuiItemKuo();
	~KuiItemKuo();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiItemKuo);

	static KuiItemKuo * create(CCObject * callbackListener,SEL_CallFuncN callfun);
	
	virtual void update(float delta); 
	//virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
	
	void	   UpdateItem(KUiObjAtRegion* pItem, int bAdd,int nExBoxIndex);//物品变化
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
	void buttonCallBackFunc(CCObject * pSender);
	void buttonCallBackFunc_1(CCObject * pSender);
	void buttonCallBackFunc_2(CCObject * pSender);
	void buttonCallBackFunc_3(CCObject * pSender);

	void qiCallBackFunc(CCObject * pSender);
	void quCallBackFunc(CCObject * pSender);
	void zenliCallBackFunc(CCObject * pSender);
	void closeItemPadCallback(CCNode *pNode);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCPoint  m_origin_bak;
	CCSize  m_size;
	CCSize winSize;
	//对话框背景精灵

	CCSprite *ParentNode_ItemEx;

	int  m_nIstrue;

	bool m_descPadIsOpen;
	CCSprite *btnBackPic;
	bool m_bScrolling;
	CCPoint m_lastPoint;

	int nCurExPadIndex;

	void    UpdateData(int nExboxIndex);
	void    clearAllColor();
	int       m_nNumObjects;
	ListView *ItemlistView;
	void    selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);
	void    AddObject(KUiDraggedObject* pObject, int ExBoxIndex);
	typedef std::unordered_map<std::string, KUiItemdObject> _ItemData;                 //SkillId,Echance
	_ItemData m_ItemData;
	bool  getFreePosition(ReturnData_E *_data);
	void  freeAllPosition(bool clear = false);
	Size m_ItemSize;
	Vec2 touchBeginPos;
	std::string  nstrCurSelItemKey;
	void layerCallBakc(CCNode *pNode);
	CCRect getRect(KuiEffect* pNode);

};

#endif /* defined(__MyGame__PopLayer__) */