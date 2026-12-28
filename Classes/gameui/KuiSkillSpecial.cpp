#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "Uiglobaldata.h"
#include "../engine/CXmlStream.h"
#include "KuiSkillSpecial.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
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

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MAX_LOOP_TIME_KS	180
KuiSkillSpecial::KuiSkillSpecial()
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
	_nZpos = 0;
	_bRenderFlag=0;
	ptestLabel =NULL;
	_pHwidth = 0;
	_pHheight = 0;
	_isTouch  = false;
	_isUpTime =false;
	_bSinglePlaneCoord=true;
	_isLoop=true;
	picPathKey=0;
	_isCallBack=false;
	_isCallBackAndReMove = false;
	m_bScrolling = false;
	_isClear=false;
	_moDelKind =false;
   _nNpcIndex = 0;
}

KuiSkillSpecial::~KuiSkillSpecial()
{
	isOpen = false;
	if (red)
	    red->release();
}

//创建确定弹出框
KuiSkillSpecial * KuiSkillSpecial::create(char * nFilePath,int nXpos,int nYpos, int nZpos,int nNpcIndex,CCObject * callbackListener,SEL_CallFuncN callfun,bool nTouchesModel,int nRenderFlag,bool isTouch,int showKind,int bSinglePlaneCoord,int isClear,int moDelKind)
{
	if (!nFilePath) return NULL;

	KuiSkillSpecial * popLayer = KuiSkillSpecial::create();

	popLayer->_isClear = isClear;
	popLayer->_moDelKind = moDelKind;
	popLayer->_nNpcIndex = nNpcIndex;
	popLayer->_nXpos = nXpos;
	popLayer->_nYpos = nYpos;
	popLayer->_nZpos = nZpos;
	popLayer->mianDialogSet(nFilePath,nTouchesModel,nRenderFlag,isTouch,bSinglePlaneCoord);

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiSkillSpecial::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiSkillSpecial::mianDialogSet(char * nFilePath,bool nTouchesModel,int nRenderFlag,bool isTouch,int bSinglePlaneCoord)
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
	_bRenderFlag = nRenderFlag;
	_nFarms    = nFrams;
	_nInterval = nSprInfo.nInterval;
	 IR_UpdateTime();
	_nFlipTime = IR_GetCurrentTime();

	//if  (nXpos<0)
	//  _nXpos = visibleSize.width/2-sFarmsTexture->getContentSize().width/2+origin.x;
	//else
 //     _nXpos = nXpos;

	// _nYpos = nYpos;
	int x= _nXpos, y= _nYpos, z= _nZpos;

	SubWorld[0].GetLocalPositionByMps(x, y, z);

	_pHwidth = nSprInfo.pHwidth;
	_pHheight = nSprInfo.pHheight;
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0,0,0,0);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setAnchorPoint(ccp(0,0));
	bgSize  = CCSizeMake(nSprInfo.pHwidth,nSprInfo.pHheight);;//CCSizeMake(376,326);
	colorLayer->setContentSize(bgSize);
	ParentNode_Team= colorLayer;//-1+45  +43
	colorLayer->setPosition(ccp(x+origin.x ,visibleSize.height-y + origin.y));
	this->addChild(colorLayer);
	//获得背景图片的大小
	//CCSize contentSize = colorLayer->getContentSize();
	m_size   = bgSize;
	m_origin = colorLayer->getPosition();
}

void KuiSkillSpecial::addDialogData()
{
	if (!g_pCoreShell|| !sFarmsTexture) return;

	/*int nRoleMpsX,nRoleMpsY,nMapidx;
	nMapidx = g_GameWorld->getMapIdx();
	g_ScenePlace.GetSceneFocus(nMapidx,nRoleMpsX,nRoleMpsY);
	nRoleDisX = nRoleMpsX-maxMapRc.left*512;     //人物距离原点的距离 offx  宽度
	nRoleDisY = nRoleMpsY-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度
	*/
	sFarmsSprite=CCSprite::create();
	sFarmsSprite->setAnchorPoint(ccp(0,0));
	sFarmsSprite->setPosition(ccp(0,0));
	ParentNode_Team->addChild(sFarmsSprite);

	/*ptestLabel = LabelTTF::create("x:0/y:0",_language_FontPath,14);//Arial
	ptestLabel->setAnchorPoint(ccp(0,0));
	ptestLabel->setColor(Color3B::YELLOW);
	ptestLabel->setPosition(ccp(0,0));
	ParentNode_Team->addChild(ptestLabel,1);
	*/
	if  (_nFarms>0)
	{//动画图
	}
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiSkillSpecial::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiSkillSpecial::nodeCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
}

//执行上层对象的回调函数，关闭弹出框
void KuiSkillSpecial::buttonCallBackFunc(CCObject * pSender)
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
void KuiSkillSpecial::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}


CCRect KuiSkillSpecial::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true:穿透 false 不穿透
bool KuiSkillSpecial::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	if  (!sFarmsSprite) return _isTouch;

	//if  (_TouchEnble)
	//{
	//	CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	//	CCRect rect = CCRectMake(sFarmsSprite->getPosition().x,sFarmsSprite->getPosition().y,m_size.width,m_size.height);
	//	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动

	//	if  (m_bScrolling)
	//	{
	//		if (m_callfun &&  m_callbackListener)
	//			(m_callbackListener->*m_callfun)(sFarmsSprite);
	//	}
	//	
	//}

	return _isTouch;
}
//移动中
void KuiSkillSpecial::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	__loopTime = MAX_LOOP_TIME_KS;
}
//移动结束
void KuiSkillSpecial::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	__loopTime = MAX_LOOP_TIME_KS;
}

void KuiSkillSpecial::setShowPosition(int nPosX,int nPosY)
{
	if (ParentNode_Team)
	    ParentNode_Team->setPosition(ccp(nPosX,nPosY));
}

void KuiSkillSpecial::removeShowSprite()
{
	buttonCallBackFunc(NULL);
}

CCSize KuiSkillSpecial::getShowSize()
{
	return m_size;
}

void KuiSkillSpecial::update(float delta)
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


CCTexture2D * KuiSkillSpecial::ccgetTxtData_s(char *sprPath, int nFramIndex, int nMpsX, int nMpsY, int nMpsZ, int *mScreeX, int *mScreeY, int bRenderFlag, int bSinglePlaneCoord, int *mHeadw, int *mHeadh, int *nIsClear, int m_converType)
{
	if (sprPath == NULL)
	{
		return NULL;
	}

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", sprPath);
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
	//if (strstr(nSprName,"游戏资源"))
	//    MessageBox(nSprName, "22222");// 最后不带斜杠的路径

	bgCur = _getinidata.findinidata_one(nSprName, nFramIndex, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, m_converType);

	if (bgCur == NULL)
		return NULL;

	*nIsClear = nSprInfo.nIsClear;
	*mHeadw = nSprInfo.pHwidth;
	*mHeadh = nSprInfo.pHheight;

#define CENTERX		160
#define	CENTERY		192

	int nX = nMpsX;  //λ??
	int nY = nMpsY;  //λ??

	if (bSinglePlaneCoord == false)//???????????? 
		SubWorld[0].GetLocalPositionByMps(nX, nY, nMpsZ);

	if (bRenderFlag & RUIMAGE_RENDER_FLAG_REF_SPOT)
	{//?????
	 //****to be modify****
		int nCenterX = nSprInfo.pHCenterX; //???????λ??
		int nCenterY = nSprInfo.pHCenterY; //???????λ??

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
	{//?????????
		nX += nSprInfo.pFoffsetX;
		nY += nSprInfo.pFoffsetY;
	}
	//????ü?

	*mScreeX = nX;
	*mScreeY = nY;

	return bgCur;
}

//更换纹理数据
void   KuiSkillSpecial::upSpriteData(char *nPicPath)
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

void  KuiSkillSpecial::setShowTga(int ver)
{
	if  (sFarmsSprite)
		sFarmsSprite->setTag(ver);
}

int  KuiSkillSpecial::getShowTga()
{
	if  (sFarmsSprite)
		return sFarmsSprite->getTag();
	 
	return -1;
}

void KuiSkillSpecial::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if  (isOpen && _nFarms>0){
		int nbackFarms =_curFarms;

       IR_NextFrame(_curFarms,_nFarms,_nInterval,_nFlipTime);

	     KRUImage	    m_RUImage;
		 ZeroMemory(&m_RUImage,sizeof(KRUImage));

	     if (_nNpcIndex > 0 && _nNpcIndex < MAX_NPC)
		 {
			 int nSrcX = 0;
			 int nSrcY = 0;
			 SubWorld[0].NewMap2Mps(Npc[_nNpcIndex].m_RegionIndex, Npc[_nNpcIndex].m_MapX, Npc[_nNpcIndex].m_MapY, Npc[_nNpcIndex].m_OffX, Npc[_nNpcIndex].m_OffY, &nSrcX, &nSrcY);
			 m_RUImage.oPosition.nX  = nSrcX;
			 m_RUImage.oPosition.nY  = nSrcY + 1;
			 m_RUImage.oPosition.nZ = Npc[_nNpcIndex].m_MapZ;
		 }
		 else
		 {
			 m_RUImage.oPosition.nX = _nXpos;
			 m_RUImage.oPosition.nY = _nYpos;
			 m_RUImage.oPosition.nZ = _nZpos;
		 }

	   if (_curFarms!=nbackFarms)
	   {//已经换帧了
		   int m_nWidth,m_nHeight,mScreeX,mScreeY, mScreeZ, IsClear;
		   sFarmsTexture = ccgetTxtData_s(nSprNamePath,_curFarms, m_RUImage.oPosition.nX, m_RUImage.oPosition.nY, m_RUImage.oPosition.nZ,&mScreeX,&mScreeY,_bRenderFlag,_bSinglePlaneCoord,&m_nWidth,&m_nHeight,&IsClear);
		   //sFarmsTexture	=_getinidata.findinidata_one(nSprNamePath,_curFarms,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
		   if (sFarmsSprite && sFarmsTexture)
		   {//设置精灵纹理
			   CCRect CCRectSize = CCRectMake(0,0,0,0);
			   CCRectSize.size   = sFarmsTexture->getContentSize();
			   sFarmsSprite->initWithTexture(sFarmsTexture);
			   //sFarmsSprite->setPosition(ccp(mScreeX,bgSize.height-mScreeY-CCRectSize.size.height)); 
			//   ParentNode_Team->setPosition(Vec2(mScreeX,visibleSize.height- mScreeY));
			   mScreeX = m_RUImage.oPosition.nX;
			   mScreeY = m_RUImage.oPosition.nY;
			   mScreeZ = m_RUImage.oPosition.nZ;

			   SubWorld[0].GetLocalPositionByMps(mScreeX, mScreeY, mScreeZ);
			   ParentNode_Team->setPosition(Vec2(mScreeX+origin.x, visibleSize.height- mScreeY+origin.y));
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