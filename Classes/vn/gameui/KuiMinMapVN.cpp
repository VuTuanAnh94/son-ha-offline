#include "../../engine/KbugInfo.h"
#include "../../gamecore/KCore.h"
//#include "../Uiglobaldata.h"
#include "../../engine/CXmlStream.h"
#include "KuiMinMapVN.h"
#include "../../engine/KIniFile.h"
#include "../../gamecore/CoreShell.h"
#include "../../engine/KCodec.h"
#include "../../engine/KCodecLzo.h"
#include "../../engine/KFile.h"
#include "../../engine/KFilePath.h"
#include "../../engine/KList.h"
#include "../../engine/KMemBase.h"
#include "../../engine/KMemClass.h"
#include "../../engine/KMemStack.h"
#include "../../engine/KNode.h"
#include "../../engine/KPakFile.h"
#include "../../engine/KStrBase.h"
#include "../../engine/KPakList.h"
#include "../../engine/XPackFile.h"
#include "../../gamescene/KScenePlaceC.h"
#include "../../gamecore/KSubWorld.h"
#include "../../gamecore/KSubWorldSet.h"
#include "../../gamecore/KPlayer.h"

#include <gameui/KTranSence.h>

extern iCoreShell*	g_pCoreShell;
extern KImageStore2 m_ImageStore;
#include <list>
USING_NS_CC;
#define MAX_LOOP_TIME_M	90
KuiMinMapVN::KuiMinMapVN()
{
	isOpen = false;
	pointBatchNode = NULL;
	clipper           = NULL;
	//nPartNode         = NULL;
	content_Map       = NULL;
	nMapPicSpr  = NULL;
	//pPointLabel = NULL;
	pMapNameLabel = NULL;
	pMainPointLabel=NULL;
	BtnFlag     = NULL;
	__loopTime  = 0;
	nTouchBool=false;
	nmapInDex=-1;
	nDownTime = 0;
	isShow = true;
	IsSpr = false;
	_mapImageInfo = nullptr;
	_maxMapNode = nullptr;
	ptestLabel = NULL;
}

KuiMinMapVN::~KuiMinMapVN()
{
	isOpen = false;
//	Terminate(1);
}

//创建确定弹出框
KuiMinMapVN * KuiMinMapVN::create(unsigned int n_mapInDex,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	CCLOG("KuiMinMapVN::create(unsigned int n_mapInDex");
	KuiMinMapVN * popLayer = KuiMinMapVN::create();

	popLayer->nmapInDex = n_mapInDex;

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiMinMapVN::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//
	CCSize  nMapSize;
	nMapSize.width = 128;
	nMapSize.height = 128;
	CCPoint nStartPonit;

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\NewUI\\地图缩小.spr");
	t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiMinMap\\UiMinMap.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);

	if (bgCur)
		nMapSize =  bgCur->getContentSize();


	nStartPonit.x = visibleSize.width - nMapSize.width;
	nStartPonit.y = visibleSize.height - nMapSize.height;

	bgSize = nMapSize;
	Node * colorLayer;

	if (bgCur)
	{
		IsSpr = true;
		colorLayer = Sprite::createWithTexture(bgCur);//颜色层
		colorLayer->setAnchorPoint(Vec2(0,0));
	}
	else
	{
		ccColor4B color = ccc4(255, 255, 255, 0);
		colorLayer = CCLayerColor::create(color);//颜色层
		colorLayer->setContentSize(bgSize);      //setContentSize(CCSizeMake(129,129));//
	}
	
	ParentNode_Team= colorLayer;//-1+45  +43
	colorLayer->setPosition(ccp(nStartPonit.x+origin.x, nStartPonit.y+origin.y));
	ParentNode_Team->setZOrder(-1);
	this->addChild(colorLayer);
	//获得背景图片的大小
	//CCSize contentSize = colorLayer->getContentSize();
	m_size   = colorLayer->getContentSize();
	m_origin = colorLayer->getPosition();


	//pointBatchNode = SpriteBatchNode::create("map/white.png");
	////pointBatchNode->setPosition(ccp(nStartPonit.x + origin.x, nStartPonit.y + origin.y));
	//this->addChild(pointBatchNode);
	
    _npcDrawNode = DrawNode::create();
    this->addChild(_npcDrawNode);
	
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                     //调用函数
	this->setTouchMode(kCCTouchesOneByOne);     //禁止多点触摸
	return true;
}


Vec2 KuiMinMapVN::getcurPosition()
{
	if (ParentNode_Team)
		return ParentNode_Team->getPosition();
	return Vec2(0, 0);
}


void KuiMinMapVN::addDialogData()
{
	if  (!g_pCoreShell) return;

	if (IsSpr)
	{
		nTempOffSetX = 6;
		nTempOffSetY = 3;
	}
	else
	{
		nTempOffSetX = 0;
		nTempOffSetY = 0;
	}

	CCSize  nMapSize;
	nMapSize.width =128;
	nMapSize.height=128;
	CCPoint nStartPonit;
	nStartPonit.x =visibleSize.width-nMapSize.width;
	nStartPonit.y =visibleSize.height-nMapSize.height;

	int nRoleMpsX,nRoleMpsY,nMapidx;
	nMapidx = g_GameWorld->getMapIdx();
	g_ScenePlace.GetSceneFocus(nMapidx,nRoleMpsX,nRoleMpsY);
	nRoleDisX = nRoleMpsX-maxMapRc.left*512;     //人物距离原点的距离 offx  宽度
	nRoleDisY = nRoleMpsY-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度

	CCTexture2D* nPicTexture=NULL;
	char nSprFileKey[64]={0};
	char mjpgPath[256];
	t_sprintf(mjpgPath, "%s", maxMapPicPath.c_str());
	DWORD nFielpahtdwid = g_FileName2Id(mjpgPath);
	t_sprintf(nSprFileKey,"%u-%d",nFielpahtdwid,0);
	nPicTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFileKey);
	//CC_RGB_PREMULTIPLY_ALPHA
	if  (!nPicTexture)
	{
		if  (_nbPicMapType==1)
		{
			nPicTexture = CCTextureCache::sharedTextureCache()->addImage(maxMapPicPath.c_str(),true);
		}
		else
		{
			nPicTexture = _getinidata.getpicPath((char*)maxMapPicPath.c_str(), TYPE_CONVER_ALL);
		}

		if (!nPicTexture)
		    return;
	}

	nTextureSize = nPicTexture->getContentSize();

	clipper = CCClippingNode::create();//创建一个可显示区域
	clipper->setTag(1);
	clipper->setContentSize(CCSizeMake(nMapSize.width,nMapSize.height));
	clipper->setAnchorPoint(ccp(0.5,0.5));
	clipper->setPosition(ccp((nMapSize.width + nTempOffSetX +1)/2,(nMapSize.height+1)/2+ nTempOffSetY));
	//clipper->runAction(CCRepeatForever::create(CCRotateBy::create(1, 45)));
	ParentNode_Team->addChild(clipper);

	//m_pLayer = Layer::create();
	//ParentNode_Team->addChild(m_pLayer);

	ccColor3B nlineColor={0,0,0};//蓝色 //255,255,0 黄
	//pMapNameLabel = Label::createWithTTF("",_language_FontPath,12);//Arial
	pMapNameLabel = Label::createWithBMFont("fonts/font_12.fnt", "" /*, TextHAlignment::CENTER*/);
	//g_ScenePlace.GetSceneNameAndFocus(nMapName,nMapidx,nPosX,nPosY,nMapKind);
	ccColor3B nColor = { 0,255,0 }; //255,255,0 黄
	pMapNameLabel->setColor(nColor);
	ParentNode_Team->addChild(pMapNameLabel);
	//pMapNameLabel->setString(UTEXT(nMapName,1).c_str());
	pMapNameLabel->setPosition(ccp(/*visibleSize.width-*/nMapSize.width/2+nTempOffSetX / 2, m_size.height-7));

#ifdef WIN32
	//ptestLabel = Label::createWithTTF("", _language_FontPath, 12);
	ptestLabel = Label::createWithBMFont("fonts/font_12.fnt", "");
	//ptestLabel->enableOutline(ccColor4B::BLACK, 1);//开始描边
	ParentNode_Team->addChild(ptestLabel);
	ptestLabel->setPosition(ccp(/*visibleSize.width-*/nMapSize.width / 2 + nTempOffSetX / 2, m_size.height - 27));
#endif

	pMainPointLabel   = CCLabelBMFont::create("0/0", UI_GAME_FONT_NUMBER); //by tuanln set toa do ban do nho toa do minimap
	//char nPoinInfo[32];
	//t_sprintf(nPoinInfo,"%d/%d",nPosX/8,nPosY/8);
	//pMainPointLabel->setString(nPoinInfo);
	pMainPointLabel->setColor(Color3B::GREEN);
	pMainPointLabel->setPosition(ccp(/*visibleSize.width-*/m_size.width/2- nTempOffSetX/2-8,/*visibleSize.height-*/8));
	ParentNode_Team->addChild(pMainPointLabel);

	//绘画一个边框
	CCDrawNode *stencil = CCDrawNode::create();
	CCPoint rectangle[4];
	rectangle[0] = ccp(0,0);
	rectangle[1] = ccp(clipper->getContentSize().width, 0);
	rectangle[2] = ccp(clipper->getContentSize().width, clipper->getContentSize().height);
	rectangle[3] = ccp(0,clipper->getContentSize().height);
	ccColor4F white = {1, 1, 1, 1};
	stencil->drawPolygon(rectangle,4,white,1,white);
	clipper->setStencil(stencil);
	
	if (_mapImageInfo=nPicTexture->getImageInfo())
	{
		//ccMessageBox_new("图像数据存在");
		//auto pinfo = AutoPolygon::generatePolygonWithTexture2D(nPicTexture);  //PNG 格式才可以
		//content_Map = Sprite::create(pinfo, nPicTexture);
		content_Map = CCSprite::createWithTexture(nPicTexture);
	}
	else
	    content_Map = CCSprite::createWithTexture(nPicTexture);

	if (content_Map)
	{
		content_Map->setTag(2);
		content_Map->setAnchorPoint(ccp(0, 0));
		//content->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));
		content_Map->setPosition(ccp(-nRoleDisX / 16 + clipper->getContentSize().width / 2, -(nPicTexture->getContentSize().height - nRoleDisY / 32) + clipper->getContentSize().height / 2));
		//nRoleDisX/16，nRoleDisY/32，图内的这个偏移就是主角的位置(相对于图片的大小来说)
		clipper->addChild(content_Map);
	}
	
	////绘制小黄点
	//nPartNode = CCSprite::create();
	//nPartNode->setAnchorPoint(ccp(0,0));
	////nPartNode->setOpacity(100);//255;//设置透明度为完全不透明（范围0～255）
	//CCRect CCRectZero = CCRectMake(0,0,5,5);
	//nPartNode->setTextureRect(CCRectZero,false,CCRectZero.size);
	//nPartNode->setColor(Color3B::YELLOW);
	//nPartNode->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));
	//nPartNode->setVisible(false);
	//clipper->addChild(nPartNode,5);
	
	m_bScrolling = false;


	//小旗子 \Spr\Ui3\小地图\地图小旗帜.spr
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\小地图\\地图小旗帜.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	BtnFlag = CCSprite::createWithTexture(bgCur);
	BtnFlag->setVisible(false);
	BtnFlag->setScale(1.5);
	BtnFlag->setAnchorPoint(ccp(0, 0));
	BtnFlag->setPosition(ccp(0, 0));
	content_Map->addChild(BtnFlag, 5);
	//启动线程
//	Start();
}

 

void KuiMinMapVN::upDataMap(int nRoleMpsX,int nRoleMpsY,int nMapidx,unsigned int nFielpahtdwid)
{
	if  (!g_GameWorld) return;
	
    //CCLOG("upDataMap 305");
	//nMapidx = g_GameWorld->getMapIdx();
	if  (nFielpahtdwid==nmapInDex) return;  //保证 只运行一次

	//ccMessageBox_new((char *)maxMapPicPath.c_str());
	CCTexture2D* nPicTexture=NULL;
	char nSprFileKey[64]={0};
	char mjpgPath[256];

	t_sprintf(mjpgPath,"%s",maxMapPicPath.c_str());
	DWORD n_Fielpahtdwid = g_FileName2Id(mjpgPath);
	t_sprintf(nSprFileKey,"%u-%d",n_Fielpahtdwid,0);
	nPicTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFileKey);

	if  (!nPicTexture)
	{
		if  (_nbPicMapType==1)
			nPicTexture = CCTextureCache::sharedTextureCache()->addImage(maxMapPicPath.c_str());
	}

	if  (!nPicTexture || !content_Map || !clipper) return;
	//CCLOG("KuiMinMapVN::upDataMap: 1 SubWorld[0].m_SubWorldID: %d nFielpahtdwid: %d ",SubWorld[0].m_SubWorldID,nFielpahtdwid);
	CCRect picRect = CCRectMake(0,0,0,0);
	picRect.size = nPicTexture->getContentSize();
	/*content_Map->setTexture(nPicTexture);
	content_Map->setTextureRect(picRect,false,picRect.size);*/
	content_Map->initWithTexture(nPicTexture);
	content_Map->setTag(2);
	content_Map->setAnchorPoint(ccp(0,0)); 
	//nRoleDisX = nRoleMpsX-maxMapRc.left*512;     //人物距离原点的距离 offx  宽度
	//nRoleDisY = nRoleMpsY-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度
	nTextureSize=picRect.size;
	//content_Map->setPosition(ccp(-nRoleDisX/16+clipper->getContentSize().width/2,-(nTextureSize.height-nRoleDisY/32)+clipper->getContentSize().height/2));
	nmapInDex=nFielpahtdwid;
/*	
	// show loading
	KUILoadingScreen* loading = KUILoadingScreen::create();
	CCDirector::sharedDirector()->getRunningScene()->addChild(loading, 9999, 12345);

	// update tr?ng thái
	loading->setStatus("Dang load...");
	loading->setPercent(10);

	// gi?i phóng
	CCTextureCache::sharedTextureCache()->removeUnusedTextures();
	//CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();
	loading->setPercent(50);

	// n?p map m?i
	// ...
	loading->setStatus("Dang tai map...");
	loading->setPercent(100);

	// g? màn hình loading sau khi xong
	loading->runAction(CCSequence::create(
		CCDelayTime::create(1.0f),
		CCCallFuncN::create([](CCNode* node){ node->removeFromParentAndCleanup(true); }),
		NULL
	));
*/	
	
/*	
   //add by psm
    char nSprName[128]={0};
    int m_nWidth,m_nHeight,nFrams;
    //CCTexture2D* nPicTexture=NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo,sizeof(nSprInfo));
    ZeroMemory(nSprName,sizeof(nSprName));
    CCTexture2D* bgCur = NULL;
	
	int nType = 0, nPosX, nPosY;
	char nContent[128] = { 0 }, nSection[64] = { 0 }, nKeyName[64] = { 0 };
	sprintf(nSection, "%d", SubWorld[0].m_SubWorldID);
	
	
	if (g_MapTraffic.IsSectionExist(nSection))
	{
		for (int i = 1; i < POINT_MAX_COUNT; i++)
		{
			sprintf(nKeyName, "%d_Type", i);
			g_MapTraffic.GetInteger(nSection, nKeyName, 0, &nType);

			if (nType == 0)
				continue;

			sprintf(nKeyName, "%d_Point", i);
			g_MapTraffic.GetInteger2(nSection, nKeyName, &nPosX, &nPosY); //偏移的像素坐标
			sprintf(nKeyName, "%d_Content", i);
			g_MapTraffic.GetString(nSection, nKeyName, "", nContent, sizeof(nContent));
			std::string pContent = translate(nContent);
			
			switch (nType)
			{
			case 1:	//字符串
			{
				Label* npcNameLabel = Label::createWithTTF(pContent.c_str(), _language_FontPath, __FontSize - 2, CCSizeMake(0, 0), TextHAlignment::CENTER);
				npcNameLabel->setColor(Color3B::YELLOW);
				npcNameLabel->setAnchorPoint(ccp(0, 0));
				npcNameLabel->enableOutline(Color4B::BLACK, 1);
				npcNameLabel->setPosition(ccp(nPosX - npcNameLabel->getContentSize().width / 2, content_Map->getContentSize().height - nPosY - 5));
				content_Map->addChild(npcNameLabel, 4);
			}
			break;
			case 2:	//小黄点
			{
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				t_sprintf(nSprName, "%s", nContent);
				g_StrLower(nSprName);
				bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (nContent)
				{
					auto nTemp = Sprite::createWithTexture(bgCur);
					nTemp->setAnchorPoint(Vec2(0, 0));
					nTemp->setPosition(ccp(nPosX - nTemp->getContentSize().width / 2, content_Map->getContentSize().height - nPosY));
					content_Map->addChild(nTemp, 4);
				}
			}
			break;
			default:
				break;
			}
		}
	}
*/	
}
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiMinMapVN::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiMinMapVN::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParent();
}

//关闭弹出框
void KuiMinMapVN::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuiMinMapVN::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiMinMapVN::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	//CCTouch *touch = (CCTouch*)pTouches->anyObject();
	//CCNode *clipper = ParentNode_Team->getChildByTag(1);

	if (!clipper) return nTouchBool;
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	//m_lastPoint = point;

	if (m_bScrolling)
	{//在范围内就可以 打开大地图
		m_lastPoint = point;

		if (nDownTime)
		{ 
			unsigned int nBackTime = nDownTime;
			nDownTime =  g_SubWorldSet.GetGameTime();//pInfo.npTime;
			if ((nDownTime-nBackTime) < 6)
			{//是双击
				nDownTime =0;
				if (g_GameWorld)
					g_GameWorld->openMaxMap();
				return false;
			}
			else
				nDownTime =g_SubWorldSet.GetGameTime();
		}
		else
		   nDownTime= g_SubWorldSet.GetGameTime();
	}
	else
	{
		nDownTime = 0;
		return false;
	}
	//if (m_bScrolling)
	//   ccMessageBox_new("TEST","TEST");
	return nTouchBool; //如果返回false 就不传递给 当层的移动回调 需要手动从主层自定义移动改层 ....
}
//移动中
void KuiMinMapVN::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	if (!clipper) return;
	//CCTouch *touch = (CCTouch*)pTouches->anyObject();
	//if  (nPartNode)
	//	nPartNode->setVisible(false);
	__loopTime = MAX_LOOP_TIME_M;
//	CCNode *clipper = ParentNode_Team->getChildByTag(1);
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff = ccpSub(point,m_lastPoint);
	//CCNode *content = clipper->getChildByTag(2);//设置图片的位置
	if (content_Map)
		content_Map->setPosition(ccpAdd(content_Map->getPosition(),diff));
	//nPartNode->setPosition(ccpAdd(nPartNode->getPosition(),diff)); //这个点一起移动
	//if  (pPointLabel)
	//	pPointLabel->setPosition(ccpAdd(pPointLabel->getPosition(),diff)); //这个点一起移动
	//if  (BtnFlag)
	//	BtnFlag->setPosition(ccpAdd(BtnFlag->getPosition(),diff));         //这个点一起移动
	
	m_lastPoint = point;
}
//移动结束
void KuiMinMapVN::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//if  (nPartNode)
	//	nPartNode->setVisible(true);

	if (!m_bScrolling) return;
	   m_bScrolling = false;

	__loopTime = MAX_LOOP_TIME_M;
}

//自定义从调用层移动
void KuiMinMapVN::moveLayer(CCPoint n_location,CCPoint n_LocationInView)
{
	if (!m_bScrolling) return;
	__loopTime = MAX_LOOP_TIME_M;
	CCNode *clipper = ParentNode_Team->getChildByTag(1);
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(n_LocationInView));
	CCPoint diff = ccpSub(point,m_lastPoint);
	//CCNode *content = clipper->getChildByTag(2);//设置图片的位置
	if  (content_Map)
	    content_Map->setPosition(ccpAdd(content_Map->getPosition(),diff));
	//nPartNode->setPosition(ccpAdd(nPartNode->getPosition(),diff)); //这个点一起移动
	//if  (pPointLabel)
	//	pPointLabel->setPosition(ccpAdd(pPointLabel->getPosition(),diff)); //这个点一起移动
	//if  (BtnFlag)
	//	BtnFlag->setPosition(ccpAdd(BtnFlag->getPosition(),diff));         //这个点一起移动

	m_lastPoint = point;
}

void KuiMinMapVN::EndedLayer()
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	__loopTime = MAX_LOOP_TIME_M;
}

void KuiMinMapVN::setMapNameAndPoint(char *nMapNmae,char *nPoint)
{
	
	if  (pMapNameLabel && nMapNmae)
		pMapNameLabel->setString(translate(nMapNmae).c_str());
	if (pMainPointLabel && nPoint)
		pMainPointLabel->setString(nPoint);
}


void KuiMinMapVN::setMpsPos(float x, float y)
{

#ifdef WIN32
	int nX = x - origin.x;
	int nY = y - origin.y; //实际位置 是向下移动了 所以要把提升位置..
	int nZ = 0;
	SubWorld[0].GetMpsByLocalPosition(nX, nY, nZ);  //将屏幕坐标 换成 转成像素坐标
	if (ptestLabel)
	{
		char nTempStr[64];
		t_sprintf(nTempStr, "%d,%d", nX, nY);
		ptestLabel->setString(nTempStr);
	}
#endif

}

//void KuiMinMapVN::update(float delta)
//{
//	if (g_GameWorld && isOpen && g_pCoreShell)
//	{
//		if  (!m_bScrolling)
//		{//不是拖动状态
//			if (__loopTime>0)
//				__loopTime--;
//
//			if (__loopTime==0)
//			{//恢复原样
//				int nRoleMpsX,nRoleMpsY,nMapidx;
//				nMapidx = g_GameWorld->getMapIdx();
//				g_ScenePlace.GetSceneFocus(nMapidx,nRoleMpsX,nRoleMpsY);
//				nRoleDisX = nRoleMpsX-maxMapRc.left*512;     //人物距离原点的距离 offx  宽度
//				nRoleDisY = nRoleMpsY-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度
//				CCPoint diff;// = ccpSub(destpoint,content->getPosition());
//				diff.x = 0;
//				diff.y = 0;
//				if (clipper && content_Map)
//				{
//					CCPoint destpoint;
//					destpoint.x = -nRoleDisX/16+clipper->getContentSize().width/2;
//					destpoint.y = -(nTextureSize.height-nRoleDisY/32)+clipper->getContentSize().height/2;
//					if (!_nbPicMapType)
//					{
//						diff = ccpSub(destpoint, content_Map->getPosition());
//						content_Map->setPosition(ccp(destpoint.x, destpoint.y));
//				   }
//					else
//						content_Map->setPosition(ccp(-1, -1));
//				}
//
//				/*if (clipper && nPartNode)
//					nPartNode->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));*/
//			}
//		}	
//	}
//}


//void KuiMinMapVN::draw_(int nNpcIdx)
//{
//	if (!isShow || nIsHidePoint || !content_Map) return;
//
//	if (g_GameWorld && isOpen && g_pCoreShell)
//	{//层内绘画
//		    int	nIsInTeam = Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag;
//			if (Npc[nNpcIdx].m_RegionIndex == -1)
//				return;   
//			int nMpsX,nMpsY;
//			SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex,Npc[nNpcIdx].m_MapX,Npc[nNpcIdx].m_MapY,Npc[nNpcIdx].m_OffX,Npc[nNpcIdx].m_OffY, &nMpsX, &nMpsY);
//			
//			int nNpcOffsetX = (nMpsX-maxMapRc.left*512)/16;     //怪物在小地图内的偏移 offx  宽度
//			int nNpcOffsetY = (nMpsY-maxMapRc.top*1024)/32;     //怪物在小地图内的偏移 offy  高度
//
//			CCPoint point_map_2 = clipper->convertToWorldSpaceAR(content_Map->getPosition());
//			float   nNpcPosX=point_map_2.x-clipper->getContentSize().width/2+nNpcOffsetX;
//			float   nNpcPosY=point_map_2.y-clipper->getContentSize().height/2+(content_Map->getContentSize().height-nNpcOffsetY);
//
//			/*if  (nNpcPosX<clipper->getPosition().x-clipper->getContentSize().width/2 ||
//				nNpcPosX>=clipper->getPosition().x+clipper->getContentSize().width/2 ||
//				nNpcPosY<clipper->getPosition().y-clipper->getContentSize().height/2 ||
//				nNpcPosY>=(clipper->getPosition().y+clipper->getContentSize().height/2-20)
//				)
//			{
//				return;
//			}*/
//
//			bool bValidNpc = false;
//			unsigned int uColor=0;;
//
//			if (Npc[nNpcIdx].m_Kind == kind_normal)
//			{//怪物
//				bValidNpc = true;
//				uColor = 1; //紫色
//
//			}
//			else if (Npc[nNpcIdx].m_Kind == kind_dialoger)
//			{//对话
//				bValidNpc = true;
//				uColor = 1;//紫色
//			}
//			else if (Npc[nNpcIdx].m_Kind == kind_player && nNpcIdx != Player[CLIENT_PLAYER_INDEX].m_nIndex)
//			{
//				if (nIsInTeam && ((DWORD)g_Team[0].m_nCaptain == Npc[nNpcIdx].m_dwID ||	    //是主角所在队伍的队长
//					g_Team[0].FindMemberID(Npc[nNpcIdx].m_dwID) >= 0))	
//				{//组队队员
//					bValidNpc = true;
//					uColor = 2;//绿色
//				}
//				else
//				{//玩家 255,72,0
//					bValidNpc = true;
//					uColor = 3;//红色
//				}
//				//隐藏的就不绘画了
//				if(NpcSet.GetRelation(nNpcIdx,Player[CLIENT_PLAYER_INDEX].m_nIndex) == relation_enemy && Npc[nNpcIdx].m_Hide.nTime > 0)
//				{
//					bValidNpc =false;
//				}
//			}
//
//			if (bValidNpc)
//			{
//
//				ccPointSize(4);
//				ccDrawColor4B(0,255,255,130);
//				ccDrawPoint(ccp(nNpcPosX,nNpcPosY));
//			}
//	}
//}


//void KuiMinMapVN::setInRect_temp(const Mat4 &transform, uint32_t flags, Texture2D *Texture, const Rect& rect)
//{
//	if (!Texture) return;
//
//	float _maxT = Texture->getMaxT();
//	float _maxS = Texture->getMaxS();
//	GLuint _name = Texture->getName();
//
//	//glScalef(2.0f, 2.0f, 1.0f);
//
//	GLfloat    coordinates[] = {
//		0.0f,    _maxT,
//		_maxS,_maxT,
//		0.0f,    0.0f,
//		_maxS,0.0f };
//
//	GLfloat    vertices[] = { rect.origin.x,        rect.origin.y,                            /*0.0f,*/
//		rect.origin.x + rect.size.width,        rect.origin.y,                            /*0.0f,*/
//		rect.origin.x,                            rect.origin.y + rect.size.height,        /*0.0f,*/
//		rect.origin.x + rect.size.width,        rect.origin.y + rect.size.height,        /*0.0f*/ };
//
//	//GL::VERTEX_ATTRIB_FLAG_POS_COLOR_TEX
//	GL::enableVertexAttribs(GL::VERTEX_ATTRIB_FLAG_POSITION | GL::VERTEX_ATTRIB_FLAG_TEX_COORD);
//
//	Texture->getGLProgram()->use();
//	//getGLProgram()->setUniformsForBuiltins(transform);
//	Texture->getGLProgram()->setUniformsForBuiltins();
//	GL::blendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//	GL::bindTexture2D(_name);
//	//glBindTexture(GL_TEXTURE_2D, _name);
//	//glBindBuffer(GL_ARRAY_BUFFER, 0);
//	glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_POSITION, 2, GL_FLOAT, GL_FALSE, 0, vertices);
//	glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_TEX_COORD, 2, GL_FLOAT, GL_FALSE, 0, coordinates);
//	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
//	CC_INCREMENT_GL_DRAWN_BATCHES_AND_VERTICES(1, 4);
//
//	//glScalef(0.5f, 0.5f, 1.0f);
//}
//

void KuiMinMapVN::onRead(const Mat4 &transform, uint32_t flags/*, Texture2D *Texture, const Rect& rect*/)
{
	if (_npcDrawNode)
    _npcDrawNode->clear(); // Xóa d? li?u c? tr??c khi v? m?i

	//if (pointBatchNode)
	//	pointBatchNode->removeAllChildrenWithCleanup(true);

	Director* director = Director::getInstance();
	director->pushMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);
	director->loadMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW, transform);
	//draw
	CHECK_GL_ERROR_DEBUG();
	// draw 4 small points
	/*Vec2 points[] = { Vec2(60,60), Vec2(70,70), Vec2(60,70), Vec2(70,60) };
	DrawPrimitives::setPointSize(4);
	DrawPrimitives::setDrawColor4B(0, 255, 255, 255);
	DrawPrimitives::drawPoints(points, 4);*/

	CCPoint point_map_2 = clipper->convertToWorldSpaceAR(content_Map->getPosition());

	if (content_Map && g_GameWorld && isOpen && g_pCoreShell)
	{//层内绘画

	 //绘画路线
		if (g_fp.getFaceBookState() && g_fp.getFaceModel()==P_MODEL_NONE)
		{
			vector<pair<int, int>>   path = g_fp.getCurFaceBook();
			for (int i = 0; i < path.size(); i++) {

				//已经走过的就不显示了
				if (i < g_fp.getFaceBookStep() - 3) continue;

				Point _startPos;
				POINT curPos = { 0,0 };
				//curPos = g_ScenePlace.getMpsPos(path[i].first, path[i].second);

				curPos.x = g_ScenePlace.nStartMpsPosX + (path[i].first << 5);
				curPos.y = g_ScenePlace.nStartMpsPosY + (path[i].second << 5);

				int  nMpsX_ = curPos.x;// (maxMapRc.left + p->x / 16) * 16 * 32;
				int  nMpsY_ = curPos.y;//(maxMapRc.top + p->y/32) * 16 * 64;

				_startPos.x = (nMpsX_ - maxMapRc.left * 512) / 16;
				_startPos.y = (nMpsY_ - maxMapRc.top * 1024) / 32;

				float   nlinePosX = point_map_2.x - clipper->getContentSize().width / 2 + _startPos.x;
				float   nlinePosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - _startPos.y);

				if (nlinePosX < m_origin.x + clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
					nlinePosX >= m_origin.x + clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
					nlinePosY < m_origin.y + clipper->getPosition().y - clipper->getContentSize().height / 2/* + origin.y*/ ||//下边
					nlinePosY >= m_origin.y + (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
					)
				{
					continue;
				}

				if (BtnFlag && i == path.size() - 1)
				{
					BtnFlag->setVisible(true);
					BtnFlag->setPosition(ccp(_startPos.x, content_Map->getContentSize().height - _startPos.y));
				}

				if (clipper)
				{
					Vec2 points_[] = { Vec2(nlinePosX,nlinePosY) };
					DrawPrimitives::setPointSize(3);
					DrawPrimitives::setDrawColor4B(0, 255, 255, 130);
					DrawPrimitives::drawPoints(points_, 1);
				}
			}
		}//end  _maxMapNode
		else
		{
			if (BtnFlag&&BtnFlag->isVisible())
				BtnFlag->setVisible(false);
		}
		//绘画NPC位置
		int	 nIsInTeam = Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag;
		int nNpcIdx = 0;
		int i = 0;

		//if (!pointBatchNode) return;

		while (nNpcIdx = NpcSet.GetNextIdx(nNpcIdx))
		{
			if (Npc[nNpcIdx].m_RegionIndex == -1)
				continue;

			/*char _NpcKey[64];
			t_sprintf(_NpcKey, "point_%u", Npc[nNpcIdx].m_dwID);
			Sprite *_poimt =(Sprite*) pointBatchNode->getChildByName(_NpcKey);*/

			if (nIsHidePoint &&  nNpcIdx != Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{
				//if (_poimt)
			//		pointBatchNode->removeChild(_poimt,true);
				continue;
			}

			int nMpsX, nMpsY;
			SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex, Npc[nNpcIdx].m_MapX, Npc[nNpcIdx].m_MapY, Npc[nNpcIdx].m_OffX, Npc[nNpcIdx].m_OffY, &nMpsX, &nMpsY);
			int nNpcOffsetX = (nMpsX - maxMapRc.left * 512) / 16;       //怪物在小地图内的偏移 offx  宽度
			int nNpcOffsetY = (nMpsY - maxMapRc.top * 1024) / 32;     //怪物在小地图内的偏移 offy  高度

			//CCPoint point_map_2 = clipper->convertToWorldSpaceAR(content_Map->getPosition());
			float   nNpcPosX = point_map_2.x - clipper->getContentSize().width / 2 + nNpcOffsetX;
			float   nNpcPosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - nNpcOffsetY);

			if (nNpcPosX < m_origin.x+clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
				nNpcPosX >= m_origin.x + clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
				nNpcPosY < m_origin.y + clipper->getPosition().y - clipper->getContentSize().height / 2 + origin.y ||//下边
				nNpcPosY >= m_origin.y+(clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
				)
			{
				//if (_poimt)
				//	pointBatchNode->removeChild(_poimt, true);
				continue;
			}

			bool bValidNpc = false;
			unsigned int uColor = 0;;

			if (Npc[nNpcIdx].m_Kind == kind_normal)
			{//怪物 165,48,255
				bValidNpc = true;
				uColor = 0; //紫色

			}
			else if (Npc[nNpcIdx].m_Kind == kind_dialoger)
			{//对话 165,48,255
				bValidNpc = true;
				uColor = 1;//紫色
			}
			else if (Npc[nNpcIdx].m_Kind == kind_player && nNpcIdx != Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{
				if (nIsInTeam && ((DWORD)g_Team[0].m_nCaptain == Npc[nNpcIdx].m_dwID ||	    //是主角所在队伍的队长
					g_Team[0].FindMemberID(Npc[nNpcIdx].m_dwID) >= 0))
				{//组队队员 0,255,0
					bValidNpc = true;
					uColor = 2;//绿色
				}
				else
				{//玩家  255,72,0
					bValidNpc = true;
					uColor = 3;//红色
				}
				//隐藏的就不绘画了
				//if (NpcSet.GetRelation(nNpcIdx, Player[CLIENT_PLAYER_INDEX].m_nIndex) == relation_enemy && Npc[nNpcIdx].m_Hide.nTime > 0)
				if (Npc[nNpcIdx].m_Hide.nTime > 0 && Npc[nNpcIdx].m_Kind == kind_player && nNpcIdx != Player[CLIENT_PLAYER_INDEX].m_nIndex)
					bValidNpc = false; //tang hinh
				else if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag && ((DWORD)g_Team[0].m_nCaptain == Npc[nNpcIdx].m_dwID || g_Team[0].FindMemberID(Npc[nNpcIdx].m_dwID) >= 0))
					bValidNpc = true;
				
				if (Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(249) > 0)
				{
					if(Npc[nNpcIdx].m_CurrentCamp == Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentCamp)
					{ 
						bValidNpc = true;
						uColor = 2;
					}
					else
					{
						bValidNpc = true;
						uColor = 3;
					}
				}
/*				else if((Npc[nNpcIdx].TongName[0] || Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].TongName[0]) && 
						!strcmp(Npc[nNpcIdx].TongName, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].TongName))
				{
						bValidNpc = true;
						uColor = 6;
				}
				else
				{
					bValidNpc = true;
					uColor = 3;
				}	*/					
			}
			else if (nNpcIdx == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{//客户端自己
				bValidNpc = true;
				uColor = -1; //黄色
			}

			if (bValidNpc)
			{
				Color4B nPonitColor = Color4B(165, 48, 255, 255);
				switch (uColor)
				{
				case 0:
				{//动物 对话
					nPonitColor = Color4B(165, 48, 255, 255);
				}
				case 1:
				{//对话
					nPonitColor = Color4B(165, 48, 255, 255);
				}
				break;
				case 2:
				{//队友
					nPonitColor = Color4B(0, 255, 0, 255);
				}
				break;
				case 3:
				{//其他玩家
					nPonitColor = Color4B(255, 72, 0, 255);
				}
				break;
				default:
					nPonitColor = Color4B(255, 255, 0, 255);
					break;
				}

				if (clipper /*&& pointBatchNode*/)
				{
					//if (!_poimt)
					//{
					//	_poimt = Sprite::createWithTexture(pointBatchNode->getTexture());
					//	_poimt->setColor(ccColor3B(nPonitColor.r, nPonitColor.g, nPonitColor.b));
					//	//_poimt->autorelease();
					//	pointBatchNode->addChild(_poimt, _globalZOrder, _NpcKey);
				 //   }
     //               _poimt->setPosition(Vec2(nNpcPosX, nNpcPosY));
	 
	 				Vec2 pos(nNpcPosX, nNpcPosY);
					Color4F color(nPonitColor.r / 255.0f, nPonitColor.g / 255.0f, nPonitColor.b / 255.0f, 1.0f);
					_npcDrawNode->drawDot(pos, 4, color); // V? ch?m tròn thay vì drawPoints()
	 
					//Vec2 points[] = { Vec2(nNpcPosX,nNpcPosY) };
					//DrawPrimitives::setPointSize(8);
					//DrawPrimitives::setDrawColor4B(nPonitColor.r, nPonitColor.g, nPonitColor.b, nPonitColor.a);
					//DrawPrimitives::drawPoints(points, 1);
				}
			}
		}
		

	}

	//end draw
	director->popMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);
}

void KuiMinMapVN::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if (!isShow /*|| nIsHidePoint */|| !content_Map) return;

	

	_customCommand.init(_globalZOrder);//, transform, flags
	_customCommand.func = CC_CALLBACK_0(KuiMinMapVN::onRead, this, transform, flags/*, bgCur, nTempRc*/);
	//_customCommand.isMany = true;
	renderer->addCommand(&_customCommand);

	if (g_GameWorld && isOpen && g_pCoreShell)
	{
		if (!m_bScrolling)
		{//不是拖动状态
			if (__loopTime>0)
				__loopTime--;

			if (__loopTime == 0)
			{//恢复原样
				int nRoleMpsX, nRoleMpsY, nMapidx;
				nMapidx = g_GameWorld->getMapIdx();
				g_ScenePlace.GetSceneFocus(nMapidx, nRoleMpsX, nRoleMpsY);
				nRoleDisX = nRoleMpsX - maxMapRc.left * 512;     //人物距离原点的距离 offx  宽度
				nRoleDisY = nRoleMpsY - maxMapRc.top * 1024;     //人物距离原点的距离 offy  高度
				CCPoint diff;// = ccpSub(destpoint,content->getPosition());
				diff.x = 0;
				diff.y = 0;
				if (clipper && content_Map)
				{
					CCPoint destpoint;
					destpoint.x = -nRoleDisX / 16 + clipper->getContentSize().width / 2;
					destpoint.y = -(nTextureSize.height - nRoleDisY / 32) + clipper->getContentSize().height / 2;
					if (!_nbPicMapType)
					{
						diff = ccpSub(destpoint, content_Map->getPosition());
						content_Map->setPosition(ccp(destpoint.x, destpoint.y));
					}
					else
						content_Map->setPosition(ccp(-1, -1));
				}

				/*if (clipper && nPartNode)
				nPartNode->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));*/
			}
		}
	}

	return;

	//if (g_GameWorld && isOpen && g_pCoreShell)
 //  {//层内绘画
	//int	nIsInTeam = Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag;
 //   int nNpcIdx=0;
	//int i = 0;
	//while (nNpcIdx = NpcSet.GetNextIdx(nNpcIdx))
	//{
	//	if (Npc[nNpcIdx].m_RegionIndex == -1)
	//		continue;

	//	int nMpsX,nMpsY;
	//	SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex,Npc[nNpcIdx].m_MapX,Npc[nNpcIdx].m_MapY,Npc[nNpcIdx].m_OffX,Npc[nNpcIdx].m_OffY, &nMpsX, &nMpsY);
	//	int nNpcOffsetX = (nMpsX-maxMapRc.left*512)/16;     //怪物在小地图内的偏移 offx  宽度
	//	int nNpcOffsetY = (nMpsY-maxMapRc.top*1024)/32;     //怪物在小地图内的偏移 offy  高度

	//	CCPoint point_map_2 = clipper->convertToWorldSpaceAR(content_Map->getPosition());
	//	float   nNpcPosX=point_map_2.x-clipper->getContentSize().width/2+nNpcOffsetX;
	//	float   nNpcPosY=point_map_2.y-clipper->getContentSize().height/2+(content_Map->getContentSize().height-nNpcOffsetY);

	//	if  (nNpcPosX<clipper->getPosition().x-clipper->getContentSize().width/2 ||//左边 
	//		nNpcPosX>=clipper->getPosition().x+clipper->getContentSize().width/2 ||//右边
	//		nNpcPosY<clipper->getPosition().y-clipper->getContentSize().height/2+origin.y ||//下边
	//		nNpcPosY>=(clipper->getPosition().y+clipper->getContentSize().height/2)//上方
	//		)
	//	{
	//		continue;
	//	}

	//	bool bValidNpc = false;
	//	unsigned int uColor=0;

	//	if (Npc[nNpcIdx].m_Kind == kind_normal)
	//	{//战斗怪物 165,48,255
	//		bValidNpc = true;
	//		uColor = 1; //紫色

	//	}
	//	else if (Npc[nNpcIdx].m_Kind == kind_dialoger)
	//	{//对话NPC 165,48,255
	//		bValidNpc = true;
	//		uColor = 1;//紫色
	//	}
	//	else if (Npc[nNpcIdx].m_Kind == kind_player && nNpcIdx != Player[CLIENT_PLAYER_INDEX].m_nIndex)
	//	{
	//		if (nIsInTeam && ((DWORD)g_Team[0].m_nCaptain == Npc[nNpcIdx].m_dwID ||	    //是主角所在队伍的队长
	//				g_Team[0].FindMemberID(Npc[nNpcIdx].m_dwID) >= 0))	
	//		{//组队队员 0,255,0
	//			bValidNpc = true;
	//			uColor = 2;//绿色
	//		}
	//		else
	//		{//玩家 255,72,0
	//			bValidNpc = true;
	//			uColor = 3;//红色
	//		}
	//		//隐藏的就不绘画了
	//		if(NpcSet.GetRelation(nNpcIdx,Player[CLIENT_PLAYER_INDEX].m_nIndex) == relation_enemy && Npc[nNpcIdx].m_Hide.nTime > 0)
	//		{
	//			bValidNpc =false;
	//		}
	//	}

	//	if (bValidNpc)
	//	{
	//		CCPoint destpoint;
	//		destpoint.x = clipper->getContentSize().width/2-nNpcOffsetX;
	//		destpoint.y = clipper->getContentSize().height/2-(nTextureSize.height-nNpcOffsetY);
 //           std:string nColorPointPic;
	//		switch(uColor)
	//		{
	//		case 1:
	//			{//动物 对话
 //                  nColorPointPic="map/zisePoint.png";
	//			}
	//			break;
	//		case 2:
	//			{//队友
	//				nColorPointPic="map/greenPoint.png";
	//			}
	//			break;
	//		case 3:
	//			{//其他玩家
	//				nColorPointPic="map/redPoint.png";
	//			}
	//			break;
	//		default:
	//			    nColorPointPic="map/YellowPoint.png";
	//			break;
	//		}

	//		if (clipper)
	//		{
	//			CCTexture2D *bgCur = NULL;
	//			//int NewscrX =0,NewscrY=0,nCavesWidth=0,nCavesHeight=0,nIsClear=0;
	//			//bgCur = ccgetTxtData(PIONT_YELLOW_SPR,0,0,0,0,&NewscrX,&NewscrY,0,true,&nCavesWidth,&nCavesHeight,&nIsClear);
	//			bgCur = CCTextureCache::sharedTextureCache()->addImage(nColorPointPic.c_str());
	//			if (bgCur)
	//			{//整个主层的大小   ccp(m_size.width/2+45,m_size.height/2+43)  //本客户端的坐标
	//			 ///CCPoint point_map_1 = clipper->convertToNodeSpace(content_Map->getPosition());
	//				CCRect  nTempRc = CCRectMake(nNpcPosX, nNpcPosY, bgCur->getContentSize().width*0.8, bgCur->getContentSize().height*0.8);
	//				//bgCur->drawInRect(nTempRc);
	//				if (renderer)
	//				{
	//					if (i < POINT_MAX_COUNT)
	//					{
	//						_customCommand[i].init(_globalZOrder);//, transform, flags
	//						_customCommand[i].func = CC_CALLBACK_0(KuiMinMapVN::setInRect_temp, this, transform, flags, bgCur, nTempRc);
	//						//_customCommand.isMany = true;
	//						renderer->addCommand(&_customCommand[i]);
	//					}
	//					i++;
	//				}
	//			}

	//		}
	//	}
	//}
	//
 // }
}

//bool KuiMinMapVN::Run()
//{
//
//
//	while (true)
//	{
//
//		if  (g_ScenePlace.IsInitFindPath)
//		{//阻塞线程
//#ifndef WIN32
//			sleep(0.5);
//#else
//			Sleep(500);
//#endif
//		continue;
//		}
//					int k = 0, r = 0, b = 0, firstMpsX = 0, firstMpsY = 0;
//					for (r = maxMapRc.left; r < maxMapRc.right; r++)
//					{
//						for (b = maxMapRc.top; b < maxMapRc.bottom; b++)
//						{
//							KRULine	Line[4];
//							int		nNumLine, i, j, nX, nY;
//							for (i = 0; i < 4; ++i)
//							{
//								Line[i].Color.Color_dw = 0xffffffff;
//								Line[i].oPosition.nZ = 0;
//								Line[i].oEndPos.nZ = 0;
//							}
//							nX = r * 512;
//							//int nStarIndx = 0, nEndIndex = 0;
//							for (i = 0; i < 16; ++i, nX += 32)
//							{//512*
//								nY = b * 1024;// m_LeftTopCornerScenePos.y;
//								for (j = 0; j < 32; ++j, nY += 32)
//								{
//									int nRegion = (b - maxMapRc.top) *  g_ScenePlace.m_nMapWidth + r - maxMapRc.left;//格子坐标
//
//									if (nRegion < 0) continue;
//
//									int *nTmepSr = g_ScenePlace.m_ObstacleInfo[nRegion];
//
//									if (!nTmepSr) continue;
//
//									long nType = (nTmepSr[j * REGION_GRID_WIDTH + i] >> 4) & 0x0000000f;  //判断障碍的 16 32 * 16
//									/*if (nType == Obstacle_Empty)
//									continue;*/
//									Line[2].oEndPos.nX = Line[1].oEndPos.nX = Line[0].oEndPos.nX =
//										Line[2].oPosition.nX = Line[1].oPosition.nX = Line[0].oPosition.nX = nX;
//
//									Line[2].oEndPos.nY = Line[1].oEndPos.nY = Line[0].oEndPos.nY =
//										Line[2].oPosition.nY = Line[1].oPosition.nY = Line[0].oPosition.nY = nY;
//									nNumLine = 0;
//									switch (nType)
//									{
//									case Obstacle_Empty:
//										Line[0].oEndPos.nX += 32;	//上
//										Line[1].oEndPos.nY += 32;	//左
//										Line[2].oPosition.nX += 32;	//右
//										Line[2].oEndPos.nX += 32;
//										Line[2].oEndPos.nY += 32;
//										Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
//										Line[3].oPosition.nY = Line[2].oEndPos.nY;
//										Line[3].oEndPos.nX = Line[2].oEndPos.nX;
//										Line[3].oEndPos.nY = Line[2].oEndPos.nY;
//										nNumLine = 4;
//										//mapPionts[k].canWalk = true;
//										break;
//									case Obstacle_Full:
//										Line[0].oEndPos.nX += 32;	//上
//										Line[1].oEndPos.nY += 32;	//左
//										Line[2].oPosition.nX += 32;	//右
//										Line[2].oEndPos.nX += 32;
//										Line[2].oEndPos.nY += 32;
//										Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
//										Line[3].oPosition.nY = Line[2].oEndPos.nY;
//										Line[3].oEndPos.nX = Line[2].oEndPos.nX;
//										Line[3].oEndPos.nY = Line[2].oEndPos.nY;
//										nNumLine = 4;
//										break;
//									case Obstacle_LT:
//										Line[0].oEndPos.nX += 32;	//上
//										Line[1].oEndPos.nY += 32;	//左
//										Line[2].oPosition.nY += 32;	//左斜
//										Line[2].oEndPos.nX += 32; //+64
//										nNumLine = 3;
//										break;
//									case Obstacle_RT:
//										Line[0].oEndPos.nX += 32;	//上
//										Line[1].oPosition.nX += 32;	//右
//										Line[1].oEndPos.nX += 32;
//										Line[1].oEndPos.nY += 32;
//										Line[2].oEndPos.nX += 32;	//右斜
//										Line[2].oEndPos.nY += 32;
//										nNumLine = 3;
//										break;
//									case Obstacle_LB:
//										Line[0].oEndPos.nY += 32;	//左
//										Line[1].oPosition.nY += 32;	//下
//										Line[1].oEndPos.nX += 32;
//										Line[1].oEndPos.nY += 32;
//										Line[2].oEndPos.nX += 32;	//右斜
//										Line[2].oEndPos.nY += 32;
//										nNumLine = 3;
//										break;
//									case Obstacle_RB:
//										Line[0].oPosition.nX += 32;	//右
//										Line[0].oEndPos.nX += 32;
//										Line[0].oEndPos.nY += 32;
//										Line[1].oPosition.nY += 32;	//左斜
//										Line[1].oEndPos.nX += 32;
//										Line[2].oPosition.nY += 32;	//下
//										Line[2].oEndPos.nX += 32;
//										Line[2].oEndPos.nY += 32;
//										nNumLine = 3;
//										break;
//									}
//
//									int p, centerMpsX = 0, centerMpsY = 0;
//									centerMpsX = (Line[0].oPosition.nX + abs(Line[0].oEndPos.nX - Line[0].oPosition.nX) / 2);  //像素坐标
//									centerMpsY = (Line[1].oPosition.nY + abs(Line[1].oPosition.nY - Line[1].oEndPos.nY) / 2);
//
//									char nkeyInfop[64];
//									t_sprintf(nkeyInfop, "%d_%d", centerMpsX, centerMpsY);
//
//									if (nType)
//										g_ScenePlace.mapPionts[nkeyInfop].isBar = true;
//
//									g_ScenePlace.mapPionts[nkeyInfop].nKey = nkeyInfop;
//									g_ScenePlace.mapPionts[nkeyInfop].centerMpsX = centerMpsX;
//									g_ScenePlace.mapPionts[nkeyInfop].centerMpsY = centerMpsY;
//
//									g_ScenePlace.mapPionts[nkeyInfop].nNumLine = nNumLine;
//									g_ScenePlace.mapPionts[nkeyInfop].nType = nType;
//
//									g_ScenePlace.mapPionts[nkeyInfop].Line[0].oPosition.nX = Line[0].oPosition.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[0].oPosition.nY = Line[0].oPosition.nY;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[0].oEndPos.nX = Line[0].oEndPos.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[0].oEndPos.nY = Line[0].oEndPos.nY;
//
//									g_ScenePlace.mapPionts[nkeyInfop].Line[1].oPosition.nX = Line[1].oPosition.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[1].oPosition.nY = Line[1].oPosition.nY;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[1].oEndPos.nX = Line[1].oEndPos.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[1].oEndPos.nY = Line[1].oEndPos.nY;
//
//									g_ScenePlace.mapPionts[nkeyInfop].Line[2].oPosition.nX = Line[2].oPosition.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[2].oPosition.nY = Line[2].oPosition.nY;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[2].oEndPos.nX = Line[2].oEndPos.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[2].oEndPos.nY = Line[2].oEndPos.nY;
//
//									g_ScenePlace.mapPionts[nkeyInfop].Line[3].oPosition.nX = Line[3].oPosition.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[3].oPosition.nY = Line[3].oPosition.nY;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[3].oEndPos.nX = Line[3].oEndPos.nX;
//									g_ScenePlace.mapPionts[nkeyInfop].Line[3].oEndPos.nY = Line[3].oEndPos.nY;
//
//									g_ScenePlace.mapPionts[nkeyInfop].maxMapRc_left = r;//属于某个区域X
//									g_ScenePlace.mapPionts[nkeyInfop].maxMapRc_top = b;//属于某个区域Y
//
//									if (r == maxMapRc.left && b == maxMapRc.top && i == 0 && j == 0)
//									{//第一个区域 第一个点
//										firstMpsX = centerMpsX;
//										firstMpsY = centerMpsY;
//										//	nStarIndx = k;//某个区域的第一点的开始索引
//									}
//
//									//if (i == 15 && j == 31)
//									//	nEndIndex = k;//某个区域的最后点的结束索引
//
//									/*if (nTempLabel)
//									{
//										char info[64];
//										t_sprintf(info, "count:%d \n%d %d", k, firstMpsX, firstMpsY);
//										nTempLabel->setString(info);
//									}*/
//
//									k++;
//								}//end for j
//							}//end for i
//						}//end for b
//					}//maxMapRc.left  end for r
//
//					int nStarMapsX = firstMpsX;// regPionts[nKey].start_MpsX;// mapPionts[nkeyInfop].centerMpsX; //第一个点的像素坐标
//					int nStarMapsY = firstMpsY;// regPionts[nKey].start_MpsY;// mapPionts[nkeyInfop].centerMpsY; //第一个点的像素坐标
//
//					int x = 0, y = 0;
//					k = 0;
//					char nTempStr[128];
//
//					int Width_point = (maxMapRc.right - maxMapRc.left + 1) * REGION_GRID_WIDTH;
//					int High_point = (maxMapRc.bottom - maxMapRc.top + 1) * REGION_GRID_HEIGHT;
//
//					//重新构造地图数据结构
//					for (x = 0; x < Width_point; x++)
//					{
//						int nTempMapsX = nStarMapsX + x * 32;
//
//						for (y = 0; y < High_point; y++)
//						{
//							int nTempMapsY = nStarMapsY + y * 32;//对应的坐标
//
//							char nkeyInfop[64];
//							t_sprintf(nkeyInfop, "%d_%d", nTempMapsX, nTempMapsY);
//							if (g_ScenePlace.mapPionts.count(nkeyInfop))
//							{
//								char nkey[64];
//								t_sprintf(nkey, "%d_%d", x, y);
//
//								g_ScenePlace.mapPionts[nkeyInfop].index_x = x;
//								g_ScenePlace.mapPionts[nkeyInfop].index_y = y;
//
//								g_ScenePlace.regPionts[nkey].index_x = x;
//								g_ScenePlace.regPionts[nkey].index_y = y;
//								g_ScenePlace.regPionts[nkey].start_MpsX = nTempMapsX;
//								g_ScenePlace.regPionts[nkey].start_MpsY = nTempMapsY;
//
//								if (g_ScenePlace.mapPionts[nkeyInfop].isBar)  //如果有障碍
//									g_fp.setBar(x, y, 1);
//								/*t_sprintf(nTempStr, "----%d %d (%d %d)--%d--%d----", nStarMapsX, nStarMapsY, nTempMapsX, nTempMapsY, canWalk, k);
//								g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "KuiMaxMap::Run()");*/
//							}
//							k++;
//						}
//					}
//
//					g_ScenePlace.IsInitFindPath = true;
//   } //end while
//
//	while (true)
//	{
//#ifndef WIN32
//		sleep(0.5);
//#else
//		Sleep(500);
//#endif
//	}
//
//}
