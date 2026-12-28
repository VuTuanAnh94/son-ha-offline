//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiMinMap__
#define __KuiMinMap__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

#include "../gamescene/AutoPathFinder.h"
#include "../network/Thread.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#include "Kuiplayerfun.h"

#define POINT_MAX_COUNT	100

class KuiMinMap:public CCLayer/*, protected CThread*/ {
public: 
	KuiMinMap();
	~KuiMinMap();
	//初始化
	virtual bool init();

	///using CThread::Start;

	//创建
	CREATE_FUNC(KuiMinMap);

	void custom_update(float dt);

	static KuiMinMap * create(unsigned int n_mapInDex,CCObject * callbackListener,SEL_CallFuncN callfun);
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	
//	void   setRegisterWithTouchDispatcher(int nVer);
	bool   isOpen;
	void   setTouchBool(bool ver){nTouchBool=ver;};
	bool   getScrolling(){return m_bScrolling;};
	void   moveLayer(CCPoint n_location,CCPoint n_LocationInView);
	void   EndedLayer();

	void    setMapNameAndPoint(char *nMapNmae,char *nPoint);
	void    upDataMap(int nRoleMpsX,int nRoleMpsY,int nMapidx,unsigned int nFielpahtdwid);
	//void    draw_(int nNpcIdx);
	void    setIsShow(bool ver) {isShow = ver;};
	//virtual bool Run();
	void    setMaxNode(Node *curNode) {
		_maxMapNode = curNode;
	}
	void     setMpsPos(float x, float y);

	Vec2   getcurPosition();

	SpriteBatchNode * getBatchNode() {
		return pointBatchNode;
	};
protected:
	
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	void  onRead(const Mat4 &transform, uint32_t flags/*,Texture2D *Texture, const Rect& rect*/);
	//void  setInRect_temp(const Mat4 &transform, uint32_t flags, Texture2D *Texture, const Rect& rect);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	Node *ParentNode_Team;

	CCRect getRect(CCNode* pNode,int i);

	//CCAction* red;
	

	//Layer *m_pLayer;
	//ui::EditBox *pstrEditBox_d;

	CCSize bgSize;
	CCSize nTextureSize;
	CCSprite *nMapPicSpr;
	bool m_bScrolling;
    float nRoleDisX;
    float nRoleDisY;
	CCPoint m_lastPoint;
	CCClippingNode *clipper;
	//CCSprite *nPartNode;
	CCSprite *BtnFlag;
	CCSprite *content_Map;
	unsigned int __loopTime;
	//CCLabelBMFont *pPointLabel;

	CCLabelBMFont *pMainPointLabel;
	Label    *pMapNameLabel;
	Label    *ptestLabel;
	bool  nTouchBool;
	unsigned int   nmapInDex;
	unsigned int   nDownTime;
	bool     isShow;
	CustomCommand _customCommand/*[POINT_MAX_COUNT]*/;
	//int    msgCount;
	bool IsSpr;
	float nTempOffSetX;
	float nTempOffSetY;
	Image *_mapImageInfo;
	Node *_maxMapNode;
	SpriteBatchNode  *pointBatchNode;
};

#endif /* defined(__KuiMinMap__) */