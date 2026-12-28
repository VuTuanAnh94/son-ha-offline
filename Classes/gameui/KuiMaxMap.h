//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiMaxMap__
#define __KuiMaxMap__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

#include "../network/Thread.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#include "Kuiplayerfun.h"
#define POINT_MAX_COUNT_M	100


class KuiMaxMap:public CCLayer/*, protected CThread*/ {
public: 
	KuiMaxMap();
	~KuiMaxMap();
	//初始化
	virtual bool init();

	//using CThread::Start;

	//创建
	CREATE_FUNC(KuiMaxMap);

	static KuiMaxMap * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	//增加技能图标
	virtual void addDialogData();
	virtual void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	bool    isOpen;
	//virtual bool Run();
	/*int  getFindPathState() {
		return findPathState;
	}*/
	//void setCurPos();
	//bool getIsHide(){ return isHide; }
	//vector<pair<int, int>> getPath() {
	//	return  path;
	//}
	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
protected:
	void oktouchEvent(CCObject *pSender, TouchEventType type);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	
	/*virtual void onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	virtual void onTouchesMoved(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	virtual void onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	*/

	CCTexture2D * ccgetTxtData(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh,int *nIsClear);
	CCTexture2D * ccgetTxtData_g(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh);
	CCTexture2D * ccgetTxtData_p(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh,int *nIsClear);
	void  setInRect_temp(const Mat4 &transform, uint32_t flags, Texture2D *Texture, const Rect& rect);
	void  onRead(const Mat4 &transform, uint32_t flags/*,Texture2D *Texture, const Rect& rect*/);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);


	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCPoint m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	Node/*CCLayerColor*/ *ParentNode_Team;

	CCRect getRect(CCNode* pNode,int i);

	//CCAction* red;
	
	//Layer *m_pLayer;
	ui::EditBox *pstrEditBox_d;

	CCSize bgSize;
	CCSize nTextureSize;
	CCSprite *nMapPicSpr;
	bool m_bScrolling;
    bool wasTouched; //add by khanh
    //unsigned int nBackTimeTouched; //add by khanh
    float nRoleDisX;
    float nRoleDisY;
	CCPoint m_lastPoint;
	CCClippingNode *clipper;
	//CCSprite *nPartNode;
	CCSprite *BtnFlag;
	CCSprite *content_Map;
	unsigned int __loopTime;
	CCLabelBMFont *pPointLabel;
	unsigned int nDownTime;
	CustomCommand _customCommand[POINT_MAX_COUNT_M];
	//int    msgCount;
	vector<pair<int, int>>   path ;
	bool isReMove;

//	typedef	vector<Coordinate>	CoordinateArray;
//	CoordinateArray	m_FoundPath;

	Label * nTempLabel;

	//typedef std::unordered_map<int, map_pos> _mapPionts;
//	_mapPionts mapPionts;
	//储存每个区域的开始点索引和结束索引
	//typedef std::unordered_map<std::string, reg_pos> _regPionts;
//	_regPionts regPionts;

	bool isStart;
	bool IsSpr;
	float nTempOffSetX;
	float nTempOffSetY;

	int    curPathStep;
	int    findPathState;
	bool isHide;
	unsigned int findPathtime;
	//Label *npcNameLabel[POINT_MAX_COUNT_M];
//	void PaintSymbol(int nX, int nPosX, int nPosY, char *nContent, int Kind);
};

#endif /* defined(__KuiMaxMap__) */
