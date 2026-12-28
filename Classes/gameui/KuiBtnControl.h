//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiBtnControl__
#define __KuiBtnControl__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/Uiglobaldata.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiBtnControl:public CCLayer{
public: 
	KuiBtnControl();
	~KuiBtnControl();
	//初始化
	virtual bool init(CCSize nCurSize,CCPoint nCurPos);
	//创建
	//CREATE_FUNC(KuiBtnControl);

	static KuiBtnControl * create(int  nItemIndex,KUiItemdObject *nItemData,CCObject * callbackListener,SEL_CallFuncN callfun,int nKind,int nModel,CCSize nCurSize,CCPoint nCurPos);
	
	virtual void update(float delta); 

	bool    isOpen;

	void    setCanMove(bool ver){__isCanMove =ver;};
	void    setTouchBool(bool ver){nTouchBool=ver;};
	bool    getScrolling(){return m_bScrolling;};
	void    moveLayer(CCPoint n_location,CCPoint n_LocationInView);
	void    EndedLayer();

	int     getUseModel(){return m_useModel;};
	void    setBtnPosition(CCPoint n_pos);
	void    UpItemData(KUiItemdObject *nItemData);
private:
	//增加技能图标
	void addDialogData(int nKind,int nModel);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数ccTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	void touchBtnEvent_baofu(CCObject *pSender, TouchEventType type);
	//上层对象
	CCObject * m_callbackListener;
	//回调函数
	SEL_CallFuncN m_callfun;

	Layer *m_pUiLayer;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	CCLayerColor *ParentNode_ItemEx;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);
//	unsigned int nBakChickTime;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;
	bool nTouchBool;
	float offsetX;
	float offsetY;
	CCMenu * pControlMenu;


	int  m_useModel;
	CCTexture2D *pNormalTexture;  //锁住
	CCTexture2D *pDisabledTexture;//取下

	int  m_CurItemIndex;
	int  m_Kind;
	int  m_Model;
	Button *btnPageBox_1;
	CCTexture2D * check_btn_normal;
	CCTexture2D * check_btn_active;

	KUiItemdObject *m_ItemData;
	CCNode *sendItemInfoNode;
	bool _oneCe; 
};

#endif /* defined(__MyGame__PopLayer__) */