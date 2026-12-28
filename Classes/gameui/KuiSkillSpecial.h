//----------------------------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//----------------------------------------------------
#ifndef __KuiSkillSpecial__
#define __KuiSkillSpecial__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gamescene/KScenePlaceC.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
//#include "Kuiplayerfun.h"
//#define FIGHT_SKILL_COUNT_PER_PAGE	25

class KuiSkillSpecial:public CCLayer{
public: 
	KuiSkillSpecial();
	~KuiSkillSpecial();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiSkillSpecial);

	static KuiSkillSpecial * create(char * nFilePath,int nXpos,int nYpos, int nZpos, int nNpcIndex,  CCObject * callbackListener,SEL_CallFuncN callfun,bool nTouchesModel=true,int nRenderFlag=0,bool isTouch=false,int showKind=-1,int bSinglePlaneCoord=true,int isClear=false,int moDelKind=false);
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	bool    isOpen;
	CCSize getShowSize();
	void   removeShowSprite();
	void   setShowPosition(int nPosX,int nPosY);

	void   setUpTime(bool ver){_isUpTime = ver;};
	void   upSpriteData(char  *nPicPath);
	void   setIsCallBack(bool ver){_isCallBack=ver;};
	void   setCallBackAndReMove(bool ver) { _isCallBackAndReMove = ver; };
	
	void   setShowTga(int ver);
	int    getShowTga();

	void   setShowTouchEnble(bool ver){_TouchEnble = ver;};
	int    getShowTouchEnble(){return _TouchEnble;};

	void   setFarmScale(float ver){
		if (sFarmsSprite &&ver>0)
			sFarmsSprite->setScale(ver);
		else
			sFarmsSprite->setScale(1.0);

	};

	//void _setPlayerFun(Kuiplayerfun * ver){nPlayerFun=ver;};
private:
	//增加技能图标
	void addDialogData();
	void mianDialogSet(char * nFilePath,bool nTouchesModel=true,int nRenderFlag=0,bool isTouch=false,int bSinglePlaneCoord=true);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//CCTexture2D * ccgetTxtData_s(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh);
	CCTexture2D * ccgetTxtData_s(char *sprPath, int nFramIndex, int nMpsX, int nMpsY, int nMpsZ, int *mScreeX, int *mScreeY, int bRenderFlag, int bSinglePlaneCoord, int *mHeadw, int *mHeadh, int *nIsClear, int m_converType=0);
	bool onTouchBegan(CCTouch *pTouch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	
	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void nodeCallBackFunc(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵
	CCLayerColor *ParentNode_Team;
	CCRect getRect(CCNode* pNode,int i);
	LabelTTF* ptestLabel;
	CCAction* red;
	
	//Layer *m_pLayer;
	//ui::EditBox *pstrEditBox_d;
	CCSize bgSize;
	CCSize nTextureSize;
	bool m_bScrolling;
    float nRoleDisX;
    float nRoleDisY;
	CCPoint m_lastPoint;
	CCSprite *sFarmsSprite;
	CCTexture2D *sFarmsTexture; 
	unsigned int __loopTime;
	CCLabelBMFont *pPointLabel;
	int    _nFarms;
	int    _curFarms;
	int    _nModel;
	char   nSprNamePath[128];
	int		_nInterval;		        //帧间隔
	unsigned int _nFlipTime;		//当前帧切换出来的时间
	int   _nXpos;
	int   _nYpos;
	int  _nZpos;
	int   _pHwidth;
	int   _pHheight;
	int   _bRenderFlag;
	bool  _isTouch;
	bool  _isUpTime;
	int   _bSinglePlaneCoord;
	bool  _isLoop;
    bool  _isCallBack;
	bool  _isCallBackAndReMove;
	int   _tga;
	bool  _TouchEnble;
	unsigned int picPathKey;

	unsigned int _isClear;
	unsigned int _moDelKind;
	int   _nNpcIndex;
};

#endif /* defined(__KuiSkillSpecial__) */