#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "Uiglobaldata.h"
#include "../engine/CXmlStream.h"
#include "KuiShowSprite.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
//#include "../engine/KPalette.h"
#include "../engine/KCodec.h"
#include "../engine/KCodecLzo.h"
#include "../engine/KFile.h"
#include "../engine/KFilePath.h"
#include "../engine/KList.h"
#include "../engine/KMemBase.h"
#include "../engine/KMemClass.h"
#include "../engine/KMemStack.h"
#include "../engine/KNode.h"
#include "../engine/KPakFile.h"
#include "../engine/KStrBase.h"
#include "../engine/KPakList.h"
#include "../engine/XPackFile.h"
#include "../gamecore/ImgRef.h"
#include "../gamecore/KSubWorld.h"
//#include "../gamecore/KSkillManager.h"
//#include "../gamecore/KItem.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MAX_LOOP_TIME	180
KuiShowSprite::KuiShowSprite()
{
	_TouchEnble = false;
	_tga   = 0;
	isOpen = false;
	red               = NULL;
	sFarmsSprite      = NULL;
	sFarmsTexture     = NULL;
	pPointLabel = NULL;
	__loopTime  = 0;
	_nFarms     = 0;
    _curFarms   = 0;
	_nModel     = 0;
	_nInterval  = 0;		        //帧间隔
	_nFlipTime  = 0;
	ZeroMemory(nSprNamePath,sizeof(nSprNamePath));
	_nXpos = 0;
	_nYpos = 0;
	_bRenderFlag=0;
	ptestLabel =NULL;
	_pHwidth = 0;
	_pHheight = 0;
	_isTouch  = false;
	_showKind = -1;
	_isUpTime =false;
	_bSinglePlaneCoord=true;
	_isLoop=true;
	picPathKey=0;
	_isCallBack=false;
	_isCallBackAndReMove = false;
	m_bScrolling = false;
	_isClear=false;
	_moDelKind =false;
	_totalFrames = 0;
	_drawKind = 0;
}

KuiShowSprite::~KuiShowSprite()
{
	isOpen = false;
	if (red)
	    red->release();
}

//创建确定弹出框
KuiShowSprite * KuiShowSprite::create(char * nFilePath,int nXpos,int nYpos,CCObject * callbackListener,SEL_CallFuncN callfun, int totalFrames,bool nTouchesModel,int nRenderFlag,bool isTouch,int showKind,int bSinglePlaneCoord,int isClear,int moDelKind)
{
	if (!nFilePath) return NULL;

	KuiShowSprite * popLayer = KuiShowSprite::create();

	popLayer->_isClear = isClear;
	popLayer->_moDelKind = moDelKind;
	popLayer->_totalFrames = totalFrames;
	popLayer->mianDialogSet(nFilePath,nXpos,nYpos,nTouchesModel,nRenderFlag,isTouch,showKind,bSinglePlaneCoord);

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiShowSprite::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiShowSprite::mianDialogSet(char * nFilePath,int nXpos,int nYpos,bool nTouchesModel,int nRenderFlag,bool isTouch,int showKind,int bSinglePlaneCoord)
{
	if  (nTouchesModel)
	  this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	else
      this->setTouchMode(kCCTouchesAllAtOnce);

	int m_nWidth,m_nHeight,nFrams;
	//CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	nSprInfo.nIsClear = _isClear;
	nSprInfo.nModel   = _moDelKind;
	t_sprintf(nSprNamePath,"%s",nFilePath);
	g_StrLower(nSprNamePath);
	picPathKey = g_FileName2Id(nSprNamePath);
	sFarmsTexture	=_getinidata.findinidata_one(nSprNamePath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//bgCur   =_getinidata.findinidata_new(nSprNamePath,0,&m_nWidth,&m_nHeight,&nFrams);
	if  (!sFarmsTexture) return;
	_bSinglePlaneCoord = bSinglePlaneCoord;
	_isTouch  = isTouch;
	_showKind = showKind;
	_bRenderFlag = nRenderFlag;

	if  (_totalFrames)
		_nFarms = _totalFrames;
	else
	    _nFarms    = nFrams;

	_nInterval = nSprInfo.nInterval;
	 IR_UpdateTime();
	_nFlipTime = IR_GetCurrentTime();


	if  (nXpos<0)
	  _nXpos = visibleSize.width/2-sFarmsTexture->getContentSize().width/2+origin.x;
	else
      _nXpos = nXpos;

	 _nYpos = nYpos;

	_pHwidth = nSprInfo.pHwidth;
	_pHheight = nSprInfo.pHheight;
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0,0,0,0);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setAnchorPoint(ccp(0,0));
	bgSize  = CCSizeMake(nSprInfo.pHwidth,nSprInfo.pHheight);;//CCSizeMake(376,326);
	colorLayer->setContentSize(bgSize);
	ParentNode_Team= colorLayer;//-1+45  +43
	colorLayer->setPosition(ccp(nXpos/*- _pHwidth/2*/,nYpos/*- _pHheight/2*/));
	this->addChild(colorLayer);

	m_size   = bgSize;
	m_origin = colorLayer->getPosition();
}

void KuiShowSprite::addDialogData()
{
	if (!g_pCoreShell|| !sFarmsTexture) return;

	if (_nFarms <= 1)
	{
		sFarmsSprite = CCSprite::createWithTexture(sFarmsTexture);
		sFarmsSprite->setAnchorPoint(ccp(0, 0));
		sFarmsSprite->setPosition(ccp(0/*m_size.width/2*/, 0/* m_size.height / 2*/));
		ParentNode_Team->addChild(sFarmsSprite);
	}

}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiShowSprite::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiShowSprite::nodeCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
}

//执行上层对象的回调函数，关闭弹出框
void KuiShowSprite::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void KuiShowSprite::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}


CCRect KuiShowSprite::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true:穿透 false 不穿透
bool KuiShowSprite::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	if  (!sFarmsSprite) return _isTouch;

	if  (_TouchEnble)
	{
		CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
		CCRect rect = CCRectMake(sFarmsSprite->getPosition().x,sFarmsSprite->getPosition().y,m_size.width,m_size.height);
		m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动

		if  (m_bScrolling)
		{
			if (m_callfun &&  m_callbackListener)
				(m_callbackListener->*m_callfun)(ParentNode_Team); //sFarmsSprite
		}
		
	}

	return _isTouch;
}
//移动中
void KuiShowSprite::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	__loopTime = MAX_LOOP_TIME;
}
//移动结束
void KuiShowSprite::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	__loopTime = MAX_LOOP_TIME;
}

void KuiShowSprite::setShowPosition(int nPosX,int nPosY)
{
	if (ParentNode_Team)
	    ParentNode_Team->setPosition(ccp(nPosX,nPosY));
}

void KuiShowSprite::removeShowSprite()
{
	buttonCallBackFunc(NULL);
}

CCSize KuiShowSprite::getShowSize()
{
	return m_size;
}

void KuiShowSprite::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
		if  (_isUpTime)
		{
		    IR_UpdateTime();
		}
	}
}


CCTexture2D * KuiShowSprite::ccgetTxtData_s(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh)
{
	    if  (sprPath==NULL)
			return NULL;

	    char nSprName[128]={0};
		ZeroMemory(nSprName,sizeof(nSprName));
		t_sprintf(nSprName,"%s",sprPath);
		g_StrLower(nSprName);
		int m_nWidth,m_nHeight,nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo,sizeof(nSprInfo));
		nSprInfo.nIsClear = _isClear;
		nSprInfo.nModel   = _moDelKind;

		bgCur = _getinidata.findinidata_one(nSprName,nFramIndex,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
		
		if (bgCur==NULL)
			return NULL;

		*mHeadw = nSprInfo.pHwidth;
		*mHeadh = nSprInfo.pHheight;

#define CENTERX		160
#define	CENTERY		192
		//转化成象素坐标
		//SubWorld[0].GetMpsByLocalPosition(nMpsX,nMpsY,0);
		
		int nX = nMpsX;  //位置
		int nY = nMpsY;  //位置

		if (bSinglePlaneCoord == false)//转换成屏幕坐标 
			SubWorld[0].GetLocalPositionByMps(nX,nY,nMpsZ);

		if (bRenderFlag & RUIMAGE_RENDER_FLAG_REF_SPOT)
		{//渲染模式
		//****to be modify****
		  int nCenterX = nSprInfo.pHCenterX; //重心的水平位移
		  int nCenterY = nSprInfo.pHCenterY; //重心的垂直位移

		   if (nCenterX || nCenterY)
		   {
			 nX -= nCenterX;
			 nY -= nCenterY;
		   }
		   else if (nSprInfo.pHwidth > CENTERX)
		   {
			  nX -= CENTERX;
			  nY -= CENTERY;
		   }
		}
		
		if ((bRenderFlag & RUIMAGE_RENDER_FLAG_FRAME_DRAW) == 0)
		{//帧内有偏移的
			nX += nSprInfo.pFoffsetX;
			nY += nSprInfo.pFoffsetY;
		}
		//开始裁剪
		
		*mScreeX = nX;
		*mScreeY = nY;

	return bgCur;
}

//更换纹理数据
void   KuiShowSprite::upSpriteData(char *nPicPath)
{
	if (!nPicPath) return;

	t_sprintf(nSprNamePath,"%s",nPicPath);
	g_StrLower(nSprNamePath);
	unsigned nTempKey=0;
	nTempKey= g_FileName2Id(nSprNamePath);

	_curFarms  = 0;
	if  (picPathKey == nTempKey) return;
	picPathKey=nTempKey;

	int m_nWidth,m_nHeight,nFrams;
	//CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	nSprInfo.nIsClear = _isClear;
	nSprInfo.nModel   = _moDelKind;
	sFarmsTexture	=_getinidata.findinidata_one(nSprNamePath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//bgCur   =_getinidata.findinidata_new(nSprNamePath,0,&m_nWidth,&m_nHeight,&nFrams);
	if  (!sFarmsTexture) return;
	//_bSinglePlaneCoord = bSinglePlaneCoord;
	//_isTouch  = isTouch;
	//_showKind = showKind;
	//_bRenderFlag = nRenderFlag;
	
	_nFarms    = nFrams;
	_nInterval = nSprInfo.nInterval;
	IR_UpdateTime();
	_nFlipTime = IR_GetCurrentTime();
	//_nXpos = nXpos;
	//_nYpos = nYpos;
	_pHwidth  = nSprInfo.pHwidth;
	_pHheight = nSprInfo.pHheight;
}

void  KuiShowSprite::setShowTga(int ver)
{
	if  (ParentNode_Team)
		ParentNode_Team->setTag(ver);
}


void   KuiShowSprite::setShowVisible(bool ver)
{
	if (sFarmsSprite)
		sFarmsSprite->setVisible(ver);
}

int  KuiShowSprite::getShowTga()
{
	if  (ParentNode_Team)
		return ParentNode_Team->getTag();
	 
	return -1;
}

void KuiShowSprite::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{

	if  (isOpen && _nFarms>1){
		int nbackFarms =_curFarms;

       IR_NextFrame(_curFarms,_nFarms,_nInterval,_nFlipTime);

	   if (_curFarms!=nbackFarms)
	   {//已经换帧了
		   int m_nWidth,m_nHeight,mScreeX,mScreeY;
		   sFarmsTexture = ccgetTxtData_s(nSprNamePath,_curFarms,0,0,0,&mScreeX,&mScreeY,_bRenderFlag,_bSinglePlaneCoord,&m_nWidth,&m_nHeight);
		   
		   if (sFarmsTexture)
		   {
			   CCRect CCRectSize = CCRectMake(0, 0, 0, 0);
			   CCRectSize.size = sFarmsTexture->getContentSize();
			   if (sFarmsSprite)
			   {//设置精灵纹理			 
				   sFarmsSprite->setTexture(sFarmsTexture);
				   sFarmsSprite->setTextureRect(CCRectSize, false, CCRectSize.size);
				   // sFarmsSprite->initWithTexture(sFarmsTexture);
				  // sFarmsSprite->setPosition(ccp(mScreeX, bgSize.height - mScreeY - CCRectSize.size.height));
			   }
			   else
			   {
				    sFarmsSprite = CCSprite::createWithTexture(sFarmsTexture);
				    sFarmsSprite->setAnchorPoint(ccp(0, 0));
				   // sFarmsSprite->setPosition(ccp(mScreeX, bgSize.height - mScreeY - CCRectSize.size.height));
				    ParentNode_Team->addChild(sFarmsSprite);
			   }
			   if  (_drawKind)
				   sFarmsSprite->setPosition(ccp(mScreeX- bgSize.width/2, bgSize.height - mScreeY - CCRectSize.size.height- bgSize.height / 2));
			   else
			       sFarmsSprite->setPosition(ccp(mScreeX, bgSize.height - mScreeY - CCRectSize.size.height));
			  
		   }

		   if  (_isCallBack && _curFarms==_nFarms-1)
		   {//播放完了回调
			   _isCallBack=false;
			   nodeCallBackFunc(NULL);
		   }
		   else  if (_isCallBackAndReMove && _curFarms == _nFarms - 1)
		   {
			   _isCallBackAndReMove = false;
			   buttonCallBackFunc(NULL);
		   }
	   }
	}
}