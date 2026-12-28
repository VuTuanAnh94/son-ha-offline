#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "Uiglobaldata.h"
#include "../engine/CXmlStream.h"
#include "KuiMaxMap.h"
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

#include "../gamecore/KSubWorld.h"
#include "../gamecore/KSubWorldSet.h"
#include "../gamecore/KPlayer.h"
#include "../gamecore/KNpcAI.h"

#include "../gameui/KuiEffect.h"

#include "../gamescene/KScenePlaceC.h"
#include "../gamescene/AutoPathFinder.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MAX_LOOP_TIME_B 90
KuiMaxMap::KuiMaxMap()
{
	isOpen = false;
	//red               = NULL;
	clipper           = NULL;
	//nPartNode         = NULL;
	content_Map           = NULL;
	nMapPicSpr = NULL;
	pPointLabel = NULL;
	BtnFlag     = NULL;
	__loopTime = 0;
	nDownTime  = 0;
	m_lastPoint = ccp(0,0);
	//path.clear();
	isReMove = false;
	nTempLabel = NULL;

	//mapPionts.clear();
	//regPionts.clear();
	isStart = false;
	IsSpr = false;

	nTempOffSetX=0;
	nTempOffSetY=0;

	curPathStep = 0;
	findPathState = 0;
	isHide = false;
	findPathtime = 0;

	//for (int i;i<POINT_MAX_COUNT_M;i++)
	//	npcNameLabel[i] = NULL;
}

KuiMaxMap::~KuiMaxMap()
{
	isOpen = false;
	//mapPionts.clear();
	//regPionts.clear();

	//if (isStart)
	//	Terminate(1);
}

//创建确定弹出框
KuiMaxMap * KuiMaxMap::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiMaxMap * popLayer = KuiMaxMap::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiMaxMap::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//精灵帧缓存
	//CCSpriteFrameCache * sfCache = CCSpriteFrameCache::sharedSpriteFrameCache();
	//sfCache->addSpriteFramesWithFile("p_tips.plist");
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(255,255,255,0);
	Node * colorLayer=NULL;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\activityguideui.spr");
	//t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\activityguideui2.png");//fix by tuanln ban do lon
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo); //fix by tuanln
	bgCur = _getinidata.getpicPath(nSprName);
	if (bgCur)
	{
		colorLayer = CCSprite::createWithTexture(bgCur);
		colorLayer->setAnchorPoint(Vec2(0,0));
		CCSprite *pageSprite;
		/*t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\calendarpage.spr");
		g_StrLower(nSprName);
		bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		
		if (bgCur)
			pageSprite  = CCSprite::createWithTexture(bgCur);
		else*/
		pageSprite = CCSprite::create("ui/selcolor.png");
		pageSprite->setAnchorPoint(ccp(0, 0));
		pageSprite->setPosition(ccp(19, 23));
		colorLayer->addChild(pageSprite, -1);
		IsSpr = true;
	}
	else
	{
		colorLayer = CCLayerColor::create(color);//颜色层
		colorLayer->setContentSize(winSize);
	}

	bgSize = colorLayer->getContentSize();//CCSizeMake(376,326);

	ParentNode_Team= colorLayer;//-1+45  +43
	colorLayer->setPosition(ccp(visibleSize.width/2-bgSize.width/2+ origin.x, origin.y+visibleSize.height/2-bgSize.height/2));
	ParentNode_Team->setZOrder(-1);
	this->addChild(colorLayer);
	//获得背景图片的大小
	CCSize contentSize = colorLayer->getContentSize();

	m_size = contentSize;
	m_origin_bak=m_origin = colorLayer->getPosition();

	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}



void KuiMaxMap::addDialogData()
{
	if  (!g_pCoreShell) return;

	if (IsSpr)
	{
		nTempOffSetX = 0;
		nTempOffSetY = 20;
	}
	else
	{
		nTempOffSetX = 0;
		nTempOffSetY = 0;
	}

	CCSize  nMapSize;
	nMapSize.width = m_size.width-40;
	nMapSize.height = 374;
    CCLOG("DRAW Mini Map: %d", m_size.width);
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

	if  (!nPicTexture)
	{
        CCLOG("!nPicTexture: %s", maxMapPicPath.c_str());
		if  (_nbPicMapType==1)
			nPicTexture = CCTextureCache::sharedTextureCache()->addImage(maxMapPicPath.c_str());

		if (!nPicTexture)
			return;
	}
    CCLOG("nPicTexture->getContentSize().width: %d", nPicTexture->getContentSize().width);
	nTextureSize = nPicTexture->getContentSize();

	//ccColor4B color = ccc4(0,0,0,150);
	//CCLayerColor * bgLayer = CCLayerColor::create(color);//颜色层
	//bgLayer->setAnchorPoint(ccp(0.5,0.5));
	//bgLayer->setContentSize(CCSizeMake(376,326));
	//bgLayer->setPosition(ccp(m_size.width/2-bgLayer->getContentSize().width/2+45,m_size.height/2-bgLayer->getContentSize().height/2+43));
	////bgLayer->setZOrder(-1);
	//ParentNode_Team->addChild(bgLayer);

	clipper = CCClippingNode::create();//创建一个可显示区域
	clipper->setTag(1);
	clipper->setContentSize(CCSizeMake(nMapSize.width, nMapSize.height));
	clipper->setAnchorPoint(ccp(0.5,0.5));
	clipper->setPosition(ccp((nMapSize.width + nTempOffSetX + 1) / 2+20, (nMapSize.height + 1) / 2 + nTempOffSetY)/*ccp(m_size.width/2+45,m_size.height/2+43)*/);
	ParentNode_Team->addChild(clipper);

	//m_pLayer = Layer::create();
	////m_pLayer->setZOrder(-1);
	//ParentNode_Team->addChild(m_pLayer);

	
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

	//绘制地图 
	content_Map = CCSprite::createWithTexture(nPicTexture);
	content_Map->setTag(2);
	content_Map->setAnchorPoint(ccp(0,0));
	content_Map->setPosition(ccp(-nRoleDisX/16+clipper->getContentSize().width/2,-(nPicTexture->getContentSize().height-nRoleDisY/32)+clipper->getContentSize().height/2));
	//nRoleDisX/16，nRoleDisY/32，图内的这个偏移就是主角的位置(相对于图片的大小来说)
	clipper->addChild(content_Map);
	////绘制小黄点
	//nPartNode = CCSprite::create();
	//nPartNode->setAnchorPoint(ccp(0,0));
	////nPartNode->setOpacity(100);//255;//设置透明度为完全不透明（范围0～255）
	//CCRect CCRectZero = CCRectMake(0,0,10,10);
	//nPartNode->setTextureRect(CCRectZero,false,CCRectZero.size);
	//nPartNode->setColor(Color3B::YELLOW);
	//nPartNode->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2)); //在中间
	//clipper->addChild(nPartNode,5);
	
	//显示坐标
	pPointLabel   = CCLabelBMFont::create("0/0","fonts/number_16_w.fnt");
	pPointLabel->setPosition(ccp(0,0));
	pPointLabel->setVisible(false);
	content_Map->addChild(pPointLabel,6);
	m_bScrolling = false;

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\小地图\\地图小旗帜.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//if (bgCur==NULL)
	//	return ;
	BtnFlag = CCSprite::createWithTexture(bgCur);
	BtnFlag->setVisible(false);
	BtnFlag->setScale(3.0);
	BtnFlag->setAnchorPoint(ccp(0,0));
	//nPartNode->setOpacity(100);//255;//设置透明度为完全不透明（范围0～255）
	BtnFlag->setPosition(ccp(0,0));
	content_Map->addChild(BtnFlag,5);


	int nType = 0, nPosX, nPosY;
	char nContent[128] = { 0 }, nSection[64] = { 0 }, nKeyName[64] = { 0 };
	sprintf(nSection, "%d", SubWorld[0].m_SubWorldID);
	if (g_MapTraffic.IsSectionExist(nSection))
	{
		for (int i = 1; i < POINT_MAX_COUNT_M; i++)
		{
			sprintf(nKeyName, "%d_Type", i);
			g_MapTraffic.GetInteger(nSection, nKeyName, 0, &nType);

			if (nType == 0)
				continue;

			sprintf(nKeyName, "%d_Point", i);
			g_MapTraffic.GetInteger2(nSection, nKeyName, &nPosX, &nPosY); //偏移的像素坐标
			sprintf(nKeyName, "%d_Content", i);
			g_MapTraffic.GetString(nSection, nKeyName, "a", nContent, sizeof(nContent));
			switch (nType)
			{
			case 1:	//字符串
			{
				Label * npcNameLabel = Label::createWithTTF(translate(nContent).c_str(), _language_FontPath, __FontSize-2, CCSizeMake(0, 0), TextHAlignment::CENTER);
				npcNameLabel->setColor(Color3B::YELLOW);
				npcNameLabel->setAnchorPoint(ccp(0, 0));
				npcNameLabel->enableOutline(Color4B::BLACK,1);
				npcNameLabel->setPosition(ccp(nPosX- npcNameLabel->getContentSize().width/2, content_Map->getContentSize().height- nPosY-5));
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

	//for (int i; i < POINT_MAX_COUNT_M; i++)
		

 //  if (g_fp.getFindPathState())
	//{
	//    path = g_fp.getCurPath();
	//    int nIndex = path.size();
	//	POINT curPos = { 0,0 };
	//	curPos = g_ScenePlace.getMpsPos(path[nIndex-1].first, path[nIndex - 1].second);
	//	if (curPos.x!=0&& curPos.y!=0)
	//	{
	//		__loopTime = MAX_LOOP_TIME_B;
	//		if (BtnFlag)
	//		{
	//			BtnFlag->setVisible(true);
	//			BtnFlag->setPosition(ccp(clipper->getContentSize().width / 2, clipper->getContentSize().height / 2 + 5));
	//		}
	//	}

	//}
	ui::Scale9Sprite *pBg;
	pBg = ui::Scale9Sprite::create("ui/editbg.png");
	pstrEditBox_d = ui::EditBox::create(CCSize(70, 24), pBg);
	if (pstrEditBox_d)
	{
		pstrEditBox_d->setFontName(_language_FontPath.c_str());
		pstrEditBox_d->setTouchEnabled(true);
		pstrEditBox_d->setPlaceHolder("0/0");
		pstrEditBox_d->setFontColor(Color3B::YELLOW);
		pstrEditBox_d->setFontSize(16);
		pstrEditBox_d->setMaxLength(12);
		pstrEditBox_d->setPosition(ccp(m_size.width / 2 + 100, m_size.height- 19 /*+ 55*/));
		pstrEditBox_d->setInputMode(ui::EditBox::InputMode::ANY);
		pstrEditBox_d->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		pstrEditBox_d->setGlobalZOrder(_globalZOrder);
		ParentNode_Team->addChild(pstrEditBox_d,10);

		//增加启动　保存按钮
		Button* button = Button::create();
		button->setTouchEnabled(true);
		button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		button->setScale9Enabled(true);
		//button->setSize(Size(80,20));
		//button->setFocusEnabled(false);
		button->setTitleFontSize(14);
		button->setTitleText(translate("B¶n ®å").c_str());
		button->setPosition(ccp(m_size.width / 2 /*+145*/, m_size.height - 19));
		button->setTag(1);
		button->setTagbyKey("1");
		button->addTouchEventListener(this, toucheventselector(KuiMaxMap::oktouchEvent));
		//button->addTouchEventListener(CC_CALLBACK_2(KuiMaxMap::oktouchEvent, this));
		button->setPressedActionEnabled(true);
		button->setGlobalZOrder(_globalZOrder);
		ParentNode_Team->addChild(button,10);

		nTempLabel = Label::createWithTTF("0", _language_FontPath, __FontSize, CCSizeMake(0, 0), TextHAlignment::CENTER);
		nTempLabel->setPosition(ccp(m_size.width / 2- 150, m_size.height / 2 - clipper->getContentSize().height / 2 /*+ 55*/));
		ParentNode_Team->addChild(nTempLabel, 10);

	// int k=0,r=0,b=0;
	// for (r = maxMapRc.left; r < maxMapRc.right; r++)
	//// for (int r = 100; r < 101; r++)
	// {
	//	for (b = maxMapRc.top; b < maxMapRc.bottom; b++)
	//	// for (int b = 100; b < 101; b++)
	//	{
	//		KRULine	Line[4];
	//		int		nNumLine, i, j, nX, nY;
	//		for (i = 0; i < 4; ++i)
	//		{
	//			Line[i].Color.Color_dw = 0xffffffff;
	//			Line[i].oPosition.nZ = 0;
	//			Line[i].oEndPos.nZ = 0;
	//		}
	//		nX = r * 512;
	//		int nStarIndx = 0, nEndIndex = 0;
	//		for (i = 0; i < 16; ++i, nX += 32)
	//		{//512*
	//			nY = b * 1024;// m_LeftTopCornerScenePos.y;
	//			for (j = 0; j < 32; ++j, nY += 32)
	//			{
	//				int nRegion = (b - maxMapRc.top) *  g_ScenePlace.m_nMapWidth + r - maxMapRc.left;//格子坐标

	//				if (nRegion<0) continue;

	//				int *nTmepSr = g_ScenePlace.m_ObstacleInfo[nRegion];

	//				if (!nTmepSr) continue;

	//				long nType = (nTmepSr[j * REGION_GRID_WIDTH + i] >> 4) & 0x0000000f;  //判断障碍的 16 32 * 16
	//				/*if (nType == Obstacle_Empty)
	//				continue;*/
	//				Line[2].oEndPos.nX = Line[1].oEndPos.nX = Line[0].oEndPos.nX =
	//					Line[2].oPosition.nX = Line[1].oPosition.nX = Line[0].oPosition.nX = nX;

	//				Line[2].oEndPos.nY = Line[1].oEndPos.nY = Line[0].oEndPos.nY =
	//					Line[2].oPosition.nY = Line[1].oPosition.nY = Line[0].oPosition.nY = nY;
	//				nNumLine = 0;
	//				switch (nType)
	//				{
	//				case Obstacle_Empty:
	//					Line[0].oEndPos.nX += 32;	//上
	//					Line[1].oEndPos.nY += 32;	//左
	//					Line[2].oPosition.nX += 32;	//右
	//					Line[2].oEndPos.nX += 32;
	//					Line[2].oEndPos.nY += 32;
	//					Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
	//					Line[3].oPosition.nY = Line[2].oEndPos.nY;
	//					Line[3].oEndPos.nX = Line[2].oEndPos.nX;
	//					Line[3].oEndPos.nY = Line[2].oEndPos.nY;
	//					nNumLine = 4;
	//					mapPionts[k].canWalk = true;
	//					break;
	//				case Obstacle_Full:
	//					Line[0].oEndPos.nX += 32;	//上
	//					Line[1].oEndPos.nY += 32;	//左
	//					Line[2].oPosition.nX += 32;	//右
	//					Line[2].oEndPos.nX += 32;
	//					Line[2].oEndPos.nY += 32;
	//					Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
	//					Line[3].oPosition.nY = Line[2].oEndPos.nY;
	//					Line[3].oEndPos.nX = Line[2].oEndPos.nX;
	//					Line[3].oEndPos.nY = Line[2].oEndPos.nY;
	//					nNumLine = 4;
	//					break;
	//				case Obstacle_LT:
	//					Line[0].oEndPos.nX += 32;	//上
	//					Line[1].oEndPos.nY += 32;	//左
	//					Line[2].oPosition.nY += 32;	//左斜
	//					Line[2].oEndPos.nX += 32; //+64
	//					nNumLine = 3;
	//					break;
	//				case Obstacle_RT:
	//					Line[0].oEndPos.nX += 32;	//上
	//					Line[1].oPosition.nX += 32;	//右
	//					Line[1].oEndPos.nX += 32;
	//					Line[1].oEndPos.nY += 32;
	//					Line[2].oEndPos.nX += 32;	//右斜
	//					Line[2].oEndPos.nY += 32;
	//					nNumLine = 3;
	//					break;
	//				case Obstacle_LB:
	//					Line[0].oEndPos.nY += 32;	//左
	//					Line[1].oPosition.nY += 32;	//下
	//					Line[1].oEndPos.nX += 32;
	//					Line[1].oEndPos.nY += 32;
	//					Line[2].oEndPos.nX += 32;	//右斜
	//					Line[2].oEndPos.nY += 32;
	//					nNumLine = 3;
	//					break;
	//				case Obstacle_RB:
	//					Line[0].oPosition.nX += 32;	//右
	//					Line[0].oEndPos.nX += 32;
	//					Line[0].oEndPos.nY += 32;
	//					Line[1].oPosition.nY += 32;	//左斜
	//					Line[1].oEndPos.nX += 32;
	//					Line[2].oPosition.nY += 32;	//下
	//					Line[2].oEndPos.nX += 32;
	//					Line[2].oEndPos.nY += 32;
	//					nNumLine = 3;
	//					break;
	//				}
	//				mapPionts[k].nNumLine = nNumLine;
	//				mapPionts[k].nType  = nType;

	//				mapPionts[k].Line[0].oPosition.nX = Line[0].oPosition.nX;
	//				mapPionts[k].Line[0].oPosition.nY = Line[0].oPosition.nY;
	//				mapPionts[k].Line[0].oEndPos.nX = Line[0].oEndPos.nX;
	//				mapPionts[k].Line[0].oEndPos.nY = Line[0].oEndPos.nY;

	//				mapPionts[k].Line[1].oPosition.nX = Line[1].oPosition.nX;
	//				mapPionts[k].Line[1].oPosition.nY = Line[1].oPosition.nY;
	//				mapPionts[k].Line[1].oEndPos.nX = Line[1].oEndPos.nX;
	//				mapPionts[k].Line[1].oEndPos.nY = Line[1].oEndPos.nY;

	//				mapPionts[k].Line[2].oPosition.nX = Line[2].oPosition.nX;
	//				mapPionts[k].Line[2].oPosition.nY = Line[2].oPosition.nY;
	//				mapPionts[k].Line[2].oEndPos.nX = Line[2].oEndPos.nX;
	//				mapPionts[k].Line[2].oEndPos.nY = Line[2].oEndPos.nY;

	//				mapPionts[k].Line[3].oPosition.nX = Line[3].oPosition.nX;
	//				mapPionts[k].Line[3].oPosition.nY = Line[3].oPosition.nY;
	//				mapPionts[k].Line[3].oEndPos.nX = Line[3].oEndPos.nX;
	//				mapPionts[k].Line[3].oEndPos.nY = Line[3].oEndPos.nY;
	//				//if (g_GameWorld)
	//				//	g_GameWorld->getIniDataForGame(nNumLine, &Line[0], RU_T_LINE, false, 0, 0, TYPE_CONVER_ALL, nType);
	//				Point centerPos = {0,0};
	//				KRULine* pTemp = &Line[0];
	//				int p;
	//				for (p = 0; p < nNumLine; ++p, ++pTemp)
	//				{
	//					int nX1 = pTemp->oPosition.nX;
	//					int nY1 = pTemp->oPosition.nY;

	//					int nX2 = pTemp->oEndPos.nX;
	//					int nY2 = pTemp->oEndPos.nY;

	//					if (p == 0)
	//						mapPionts[k].centerMpsX = (nX1 + abs(nX2 - nX1)/2);  //像素坐标
	//					if (p == 1)
	//						mapPionts[k].centerMpsY = (nY1 + abs(nY1 - nY2)/2);
	//					

	//					SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);//转成屏幕坐标
	//					SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);//转成屏幕坐标

	//					//ccDrawColor4B(nLineColor.r, nLineColor.g, nLineColor.b, nLineColor.a);
	//					//ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY2));
	//					if (p == 0)
	//						centerPos.x = (nX1 + abs(nX2 - nX1) / 2);//屏幕坐标
	//					if (p== 1)
	//						centerPos.y = (visibleSize.height - nY1 + abs(nY1 - nY2) / 2);	
	//				}

	//				mapPionts[k].centerpos = centerPos;
	//				mapPionts[k].index = k;

	//				mapPionts[k].maxMapRc_left =r;//属于某个区域X
	//				mapPionts[k].maxMapRc_top =b;//属于某个区域Y

	//				if  (i==0 &&j==0)
	//					nStarIndx = k;//某个区域的第一点的开始索引

	//				if (i == 15 && j == 31)
	//					nEndIndex = k;//某个区域的最后点的结束索引

	//				if (r <= maxMapRc.left+1&&b <= maxMapRc.top+1)
	//				{
	//					char nTmpInfo[64];
	//					t_sprintf(nTmpInfo, "%d %d-%d", k, mapPionts[k].centerMpsX, mapPionts[k].centerMpsY);
	//					g_LogFile.gTraceLogFile(nTmpInfo, strlen(nTmpInfo), "RU_T_LINE");
	//				}
	//				k++;
	//			}//end for j
	//		}//end for i
	//		//std::string nVer.format("",);
	//		char nKey[64];
	//		t_sprintf(nKey,"%d_%d",r,b);
	//		regPionts[nKey].count = 16 * 32;
	//		regPionts[nKey].start_index = nStarIndx;
	//	    regPionts[nKey].end_index  = nEndIndex;

	//		if (r <= maxMapRc.left + 1 && b <= maxMapRc.top + 1)
	//		{
	//			char nTmpInfo[64];
	//			t_sprintf(nTmpInfo, "%s %d-%d", nKey, regPionts[nKey].start_index, regPionts[nKey].end_index);
	//			g_LogFile.gTraceLogFile(nTmpInfo, strlen(nTmpInfo), "regPionts");
	//		}

	//	}//end for b
	//}//maxMapRc.left  end for r

	//if (nTempLabel)
	//{
	//	char info[64];
	//	t_sprintf(info, "count:%d", k);
	//	nTempLabel->setString(info);
	//}


	//char nKey[64];
	//t_sprintf(nKey, "%d_%d", maxMapRc.left, maxMapRc.top);

	//int nStarMapsX = mapPionts[regPionts[nKey].start_index].centerMpsX; //第一个点的像素坐标
	//int nStarMapsY = mapPionts[regPionts[nKey].start_index].centerMpsY; //第一个点的像素坐标

	//int n = 0, m = 0;

	int High_point   = (maxMapRc.bottom - maxMapRc.top + 1) * REGION_GRID_HEIGHT;
	int Width_point = (maxMapRc.right - maxMapRc.left + 1) * REGION_GRID_WIDTH;

	//for (m=0;m<High_point;m++) //y轴有多少个点
	//{//Y
	//	int nTempMapsY = nStarMapsY + m * 32;//对应的坐标

	//	for (n = 0; n <Width_point; n++) //x轴有多少个点
	//	{//X
	//		int nTempMapsX = nStarMapsX + n * 32;

	//	}
	//}

//----------------------------------------------------------------------------------------------------------------
			if (g_ScenePlace.IsInitFindPath) return;

			//g_fp.InitFaceBook(Width_point, High_point);

			//isStart = true;
		    // Start();
			
	}//end if pstrEditBox_d
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiMaxMap::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\closebutton.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite * sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiMaxMap::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(0, 0));

	CCMenu * menu = CCMenu::create(closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 13));//菜单位置设置为弹出框左下
	ParentNode_Team->addChild(menu);         //加到父层里

	return;
}

//void KuiMaxMap::setCurPos()
//{
//	if  (ParentNode_Team)
//	    ParentNode_Team->setPosition(ccp(visibleSize.width / 2 - bgSize.width / 2 + origin.x, origin.y + visibleSize.height / 2 - bgSize.height / 2));
//
//	isHide = false;
//}
//执行上层对象的回调函数，关闭弹出框
void KuiMaxMap::buttonCallBackFunc(CCObject * pSender)
{

	/*if (g_fp.getFindPathState())
	{
		isHide = true;
		ParentNode_Team->setPosition(ccp(visibleSize.width*2, origin.y + visibleSize.height / 2 - bgSize.height / 2));
		return;
	}*/


	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParent();
}

//关闭弹出框
void KuiMaxMap::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}
//点击按钮回调函数
void KuiMaxMap::oktouchEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;

	char str[128] = { 0 };

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::YELLOW);
				if  (nTbtn->getTag()==1)
				{//激活取消
					if  (pstrEditBox_d)
					{
						//char nPoint[64];
						//ZeroMemory(nPoint,sizeof(nPoint));
						std::string nPoint = pstrEditBox_d->getText();

						if (g_pCoreShell->GetAutoplayid(true))	//获取挂机的状态
						{
							t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Is_Finding"].c_str()).c_str());
							ccMessageBox_new(str);
							return;
						}

						if (g_fp.getFaceBookState())
						{
							t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Is_Loading"].c_str()).c_str());
							ccMessageBox_new(str);
							return;
						}

						if (!g_ScenePlace.IsInitFindPath)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Is_Loading"].c_str()).c_str());
							ccMessageBox_new(str);
							return;
						}

						if  (nPoint.empty())
						{
							t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Not_Null"].c_str()).c_str());
							ccMessageBox_new(str);
							return;
						}
						//开始检测字符的合法性
						std::string ntempstr = nPoint;
						std::string::size_type pos = ntempstr.find("/");
						//ntempstr.replace(pos, ntempstr.length(),"1"); //某个位置后面的全部替换掉
						ntempstr.replace(ntempstr.begin(), ntempstr.end(),'/','1');//整个字符串的 某个字符给替换掉
						std::string strcheck ="1";
						strcheck +=ntempstr;
						int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0;

						//std::string strcheck = G2U(strcheck_.c_str());

						for (int i = 0; i < strcheck.length(); i++)
						{
							if (isdigit((unsigned char)strcheck[i]))           //是否为十进制数字
								count++;
							else if (isspace((unsigned char)strcheck[i]))//空格
								++spaceNum;
							else if (isupper((unsigned char)strcheck[i]))
								//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper  
								++letter;
							else if (islower((unsigned char)strcheck[i]))
								//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
								++xiaoxie;
							//else if ((unsigned char)strcheck[i] > 0x80) //中文
							else if(strcheck[i]&0x80)//if(strcheck[0]>=0x80)
								++chineseNum;    //中文
							else//其他得 特殊符号
								++other;
						}

						if (spaceNum>0 || chineseNum>0 || xiaoxie >0 || other>0 || letter>0)
						{ 	//system("pause");
							t_sprintf(str, "%s", translate(strCoreInfo["Input_Invalid_Number"].c_str()).c_str());
							ccMessageBox_new(str);
							return;
						} 
						isReMove = true;
						std::string _xPos = nPoint.substr(0, pos);
						std::string _yPos = nPoint.substr(pos+1, nPoint.length());
						//ccMessageBox_new(_xPos.c_str(),_yPos.c_str());
						char nTempPoint[64];
						ZeroMemory(nTempPoint,sizeof(nTempPoint));
						t_sprintf(nTempPoint, "%s", _xPos.c_str());
						int nXpos = g_Atoui(nTempPoint);
						t_sprintf(nTempPoint, "%s", _yPos.c_str());
						int nYpos = g_Atoui(nTempPoint);
						//开始转换成象素坐标
						//伪装成地图主角的坐标
						int _nRoleDisX = nXpos*8*32-maxMapRc.left*512;       //人物距离原点的距离 offx  宽度
						int _nRoleDisY = nYpos*8*64-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度
						//if (clipper && content)
						//	content->setPosition(ccp(-_nRoleDisX/16+clipper->getContentSize().width/2,-(nTextureSize.height-_nRoleDisY/32)+clipper->getContentSize().height/2));
						if (pPointLabel)
						{
							__loopTime = MAX_LOOP_TIME_B;
							pPointLabel->setVisible(true);
							char nPoinInfo[32];
							t_sprintf(nPoinInfo,"%d/%d",nXpos,nYpos);
							pPointLabel->setString(nPoinInfo);
							//CCPoint point = nPartNode->getPosition();//clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
							CCPoint destpoint;
							destpoint.x = -_nRoleDisX/16+clipper->getContentSize().width/2;
							destpoint.y = -(nTextureSize.height-_nRoleDisY/32)+clipper->getContentSize().height/2;
							CCPoint diff = ccpSub(destpoint,content_Map->getPosition());
							//nPartNode->setPosition(ccpAdd(nPartNode->getPosition(),diff)); 

							if (BtnFlag)
							{
								BtnFlag->setVisible(true);
								//BtnFlag->setPosition(ccp(clipper->getContentSize().width / 2, clipper->getContentSize().height / 2 + 5));
								BtnFlag->setPosition(ccp(_nRoleDisX/16, nTextureSize.height - _nRoleDisY / 32));
								pPointLabel->setPosition(ccp(_nRoleDisX/16/*- pPointLabel->getContentSize().width/2*/, nTextureSize.height - _nRoleDisY / 32));
							}

							content_Map->setPosition(ccp(destpoint.x,destpoint.y)); //背景的移动
							//if (clipper && nPartNode)
							//	pPointLabel->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));
						
						}
						//自动走向这个坐标
						path.clear();

						int _curNpcIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
					
						int _mpsX, _mpsY, _mapID;

						Npc[_curNpcIndex].GetMpsPos(&_mpsX, &_mpsY, &_mapID);

						POINT rolePosIndex = {0,0};
						POINT destPosIndex= {-1,-1};

						rolePosIndex  = g_ScenePlace.checkPos(_mpsX, _mpsY);
						destPosIndex = g_ScenePlace.checkPos(nXpos * 256, nYpos * 512);
						
						if (destPosIndex.x == -1 && destPosIndex.y == -1)
						{
							//MessageBox("not find dest pos", "pos");
							t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Dest_Invalid"].c_str()).c_str());
							ccMessageBox_new(str);
							break;
						}
						
						//int High_point = (maxMapRc.bottom - maxMapRc.top + 1) * REGION_GRID_HEIGHT;
						//int Width_point = (maxMapRc.right - maxMapRc.left + 1) * REGION_GRID_WIDTH;

						g_fp.reSet();

						path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));
						
						if (path.size()>1)              //如果找到了路径
						{
							findPathState = true;
							//ccMessageBox_new("开始寻路");
							g_fp.setFaceBookState(true,true);// findPathState = true; //点下  就重新寻路
							g_fp.setFaceBookStep(0);
							g_fp.setFaceBooktime(0);
							//curPathStep = 0;
							//findPathtime = 0;
						}
						//char nTempStr[128];
						//for (int i = 0; i < path.size(); i++) {
						/////	printf("第%d行%d列\n", path[i].first, path[i].second);
						//	t_sprintf(nTempStr, "第%d行%d列 --%d", path[i].first, path[i].second, i+1);
						//	//g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "KuiMaxMap-findpath");
						//	Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(nTempStr);
						//}
					//	t_sprintf(nTempStr, "--------------------------------------------------------------------------");
					//	g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "KuiMaxMap-findpath");
					//	for (auto &p : path)
					//	{
					//#ifdef WIN32
					//		//cout << '(' << p->x << ',' << p->y << ',' << _nMapMaze[p->x][p->y] << ')' << endl;
					//		//t_sprintf(nTempStr,"----%d %d %d----%d----", maxMapRc.left * 2+p->x, maxMapRc.top * 2+ p->y, g_ScenePlace._nMapMaze[p->x][p->y], k);
					//		int x = p.GetX(), y = p.GetY();
					//		POINT curPos = {0,0};
					//		//curPos = g_ScenePlace.getMpsPos(x, y);
					//		t_sprintf(nTempStr, "----%d %d-(%d %d)--%d----", p.GetX(), p.GetY(), (int)curPos.x, (int)curPos.y,k);
					//		g_LogFile.gTraceLogFile(nTempStr,strlen(nTempStr),"KuiMaxMap-findpath");
					//		k++;
					//#endif
					//	}
						isReMove = false;
					}//end edit
				}
			}
		}
		break;
	case TOUCH_EVENT_MOVED://Touch Move
		break;
	case TOUCH_EVENT_ENDED://Touch Up
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::WHITE);
				if  (nTbtn->getTag()==1)
				{

				}
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;

	default:
		break;
	}
}

CCRect KuiMaxMap::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiMaxMap::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
    //小黄点 就是主角的坐标 
	if (!clipper) return false;

	char str[128] = { 0 };

	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect_clipper = CCRectMake(20,20, clipper->getContentSize().width, clipper->getContentSize().height);
	m_bScrolling = rect_clipper.containsPoint(point); //如果在范围内 就可以拖动
	
	if (m_bScrolling)
	{//在范围内就可以 打开大地图
		m_lastPoint = point;

		if (nDownTime)
		{ 
			unsigned int nBackTime = nDownTime;
			nDownTime =  g_SubWorldSet.GetGameTime();//pInfo.npTime;
			if ((nDownTime-nBackTime) < 6)
			{//是双击
				nDownTime = 0;

				findPathState = false;
				g_fp.setFaceBookState(false);
				g_fp.setFaceBookStep(0);
				g_fp.setFaceBooktime(0);


				CCPoint point_map_2 = clipper->convertToWorldSpaceAR(content_Map->getPosition());

				int nMpsX, nMpsY;

				int nNpcIdx = Player[CLIENT_PLAYER_INDEX].m_nIndex;

				SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex, Npc[nNpcIdx].m_MapX, Npc[nNpcIdx].m_MapY, Npc[nNpcIdx].m_OffX, Npc[nNpcIdx].m_OffY, &nMpsX, &nMpsY);

				int nNpcOffsetX = (nMpsX - maxMapRc.left * 512) / 16;       //本人在小地图内的偏移 offx  宽度
				int nNpcOffsetY = (nMpsY - maxMapRc.top * 1024) / 32;     //本人在小地图内的偏移 offy  高度

				float   nNpcPosX = point_map_2.x - clipper->getContentSize().width / 2 + nNpcOffsetX;
				float   nNpcPosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - nNpcOffsetY);

				Point _rolePos = Point(nNpcPosX, nNpcPosY);

				CCPoint diff = ccpSub(point, _rolePos);  //获取触摸点与小黄点直接的 偏移
		
				Point destPos = ccpAdd(_rolePos, diff);
				
				if (BtnFlag)
				{
					if (!g_ScenePlace.IsInitFindPath)
					{
						t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Is_Loading"].c_str()).c_str());
						ccMessageBox_new(str);
						return true;
					}

					if (g_pCoreShell->GetAutoplayid(true))	//获取挂机的状态
					{
						t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Is_Finding"].c_str()).c_str());
						ccMessageBox_new(str);
						return true;
					}

					

					BtnFlag->setVisible(true);
					BtnFlag->setPosition(destPos);

					float nFlagMpsX = (destPos.x - point_map_2.x + clipper->getContentSize().width / 2) * 16 + maxMapRc.left * 512 + 13 * 256;
					float nFlagMpsY = (point_map_2.y - clipper->getContentSize().width / 2 + content_Map->getContentSize().height - destPos.y) * 32 + maxMapRc.top * 1024 + 512;

					//自动走向这个坐标
					path.clear();

					int _curNpcIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

					int _mpsX, _mpsY, _mapID;

					Npc[_curNpcIndex].GetMpsPos(&_mpsX, &_mpsY, &_mapID);

					POINT rolePosIndex = { 0,0 };
					POINT destPosIndex = {-1,-1};

					rolePosIndex = g_ScenePlace.checkPos(_mpsX, _mpsY);
					destPosIndex = g_ScenePlace.checkPos(nFlagMpsX, nFlagMpsY);

					if (destPosIndex.x == -1 && destPosIndex.y == -1)
					{
						//MessageBox("not find dest pos", "pos");
						t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Dest_Invalid"].c_str()).c_str());
						ccMessageBox_new(str);
						return true;
					}

					g_fp.reSet();

					int k = 0;
					path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));

					if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_isGm == 1)
					{//GM 可以穿越障碍物
						if (path.size())              //如果找到了路径
						{
							findPathState = true;//开始寻路
							g_fp.setFaceBookState(true, true);
							g_fp.setFaceBookStep(0);
							g_fp.setFaceBooktime(0);
						}
					}
					else
					{
						if (path.size() > 1)              //如果找到了路径
						{
							findPathState = true;//开始寻路
							g_fp.setFaceBookState(true, true);
							g_fp.setFaceBookStep(0);
							g_fp.setFaceBooktime(0);
						}
					}
		  
				}
				return true;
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

	/*CCRect rect_main = CCRectMake(0, 0, m_size.width, m_size.height);
	if (rect_main.containsPoint(point))
		return true;
	else*/
	   return true;
}
//移动中
void KuiMaxMap::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;

	if (!clipper) return;
	//CCTouch *touch = (CCTouch*)pTouches->anyObject();
	//if  (nPartNode)
	//	nPartNode->setVisible(false);
	__loopTime = MAX_LOOP_TIME_B;
	//CCNode *clipper = ParentNode_Team->getChildByTag(1);
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff = ccpSub(point,m_lastPoint);
	content_Map->setPosition(ccpAdd(content_Map->getPosition(),diff));
	//nPartNode->setPosition(ccpAdd(nPartNode->getPosition(),diff));         //这个点一起移动
	//if  (pPointLabel)
	//	pPointLabel->setPosition(ccpAdd(pPointLabel->getPosition(),diff)); //这个点一起移动
	//if  (BtnFlag)
	//	BtnFlag->setPosition(ccpAdd(BtnFlag->getPosition(),diff));              //这个点一起移动
	
	m_lastPoint = point;
}
//移动结束
void KuiMaxMap::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_Team->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Team->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	   m_bScrolling = false;

	__loopTime = MAX_LOOP_TIME_B;
}

void KuiMaxMap::update(float delta)
{
	if (g_GameWorld && isOpen && g_pCoreShell)
	{
		if  (!m_bScrolling)
		{//不是拖动状态
			if (__loopTime>0)
				__loopTime--;

			if (__loopTime==0)
			{//恢复原样
				int nRoleMpsX,nRoleMpsY,nMapidx;
				nMapidx = g_GameWorld->getMapIdx();
				g_ScenePlace.GetSceneFocus(nMapidx,nRoleMpsX,nRoleMpsY);
				nRoleDisX = nRoleMpsX-maxMapRc.left*512;     //人物距离原点的距离 offx  宽度
				nRoleDisY = nRoleMpsY-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度
				CCPoint diff;// = ccpSub(destpoint,content->getPosition());
				diff.x = 0;
				diff.y = 0;
				if (clipper && content_Map)
				{
					CCPoint destpoint;
					destpoint.x = -nRoleDisX/16+clipper->getContentSize().width/2;
					destpoint.y = -(nTextureSize.height-nRoleDisY/32)+clipper->getContentSize().height/2;
					diff = ccpSub(destpoint,content_Map->getPosition());   //移动多少偏移
					content_Map->setPosition(ccp(destpoint.x,destpoint.y));//地图移动
				}

				//if (clipper && nPartNode)
				//{
				//	if (g_GameWorld) //小黄点
				//	   nPartNode->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));
				//}
				//nPartNode->setPosition(ccpAdd(nPartNode->getPosition(),diff)); 
				//content->setPosition(ccp(destpoint.x,destpoint.y)); //背景的移动
				//if (clipper && nPartNode)
				//	pPointLabel->setPosition(ccpAdd(pPointLabel->getPosition(),diff)); 
				
				//if (BtnFlag)
				//{
				//	//BtnFlag->setVisible(true);
				//	BtnFlag->setPosition(ccpAdd(BtnFlag->getPosition(),diff));
				//	//BtnFlag->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));
				//}
			
			}
		}	

	////	开始寻路 
	//	if (findPathState && path.size())              //如果找到了路径
	//	{
	//		if (curPathStep >= path.size())
	//		{
	//			findPathtime = 0;
	//			curPathStep =0;
	//			findPathState = false;
	//			return;
	//		}

	//		//path[curPathStep].first;
	//		//path[curPathStep].second;

	//		POINT curPos = { 0,0 };
	//		curPos = g_ScenePlace.getMpsPos(path[curPathStep].first, path[curPathStep].second);

	//		if (curPos.x == 0 && curPos.y == 0)
	//		{
	//			curPathStep += 2;    //设置下一个点的坐标
	//			findPathtime = 0;
	//			return;
	//		}

	//		int npcMpsX = 0, npcMpsY=0, Mmap;
	//		
	//		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&npcMpsX, &npcMpsY, &Mmap);

	//		if (NpcAI.AiCheckDistance(npcMpsX, npcMpsY, curPos.x, curPos.y, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentRunSpeed))//16
	//		{
	//			curPathStep += 2;    //设置下一个点的坐标
	//			findPathtime = 0;
	//			return;
	//		}

	//		findPathtime++;

	//		if (findPathtime > MAX_LOOP_TIME_B)
	//		{
	//			findPathtime=0;
	//			do {
	//				curPathStep += 2;    //设置下一个点的坐标
	//				curPos = g_ScenePlace.getMpsPos(path[curPathStep].first, path[curPathStep].second);
	//				if (curPos.x != 0 && curPos.y != 0)
	//					break;
	//			} while (true);

	//			SendClientCmdSunyi(SubWorld[0].m_SubWorldID, curPos.x, curPos.y, 0); //发送瞬移命令
	//			return;
	//		}

	//		if (Player[CLIENT_PLAYER_INDEX].m_RunStatus)
	//		{
	//			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_run, curPos.x, curPos.y);
	//			SendClientCmdRun(curPos.x, curPos.y);
	//		}
	//		else
	//		{
	//			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_walk, curPos.x, curPos.y);  //跑向目标
	//			SendClientCmdWalk(curPos.x, curPos.y); //跑向目标
	//		}
	//	}
	}
}

CCTexture2D * KuiMaxMap::ccgetTxtData_g(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh)
{
	    if  (sprPath==NULL)
			return NULL;

	    char nSprName[128]={0};
		ZeroMemory(nSprName,sizeof(nSprName));
		t_sprintf(nSprName, "%s", sprPath);
		g_StrLower(nSprName);
		int m_nWidth,m_nHeight,nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo,sizeof(nSprInfo));
		//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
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

CCTexture2D * KuiMaxMap::ccgetTxtData_p(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh,int *nIsClear)
{
	    if  (sprPath==NULL)
			return NULL;

	    char nSprName[128]={0};
		ZeroMemory(nSprName,sizeof(nSprName));
		t_sprintf(nSprName, "%s", sprPath);
		g_StrLower(nSprName);
		int m_nWidth,m_nHeight,nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo,sizeof(nSprInfo));
		//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
		bgCur = _getinidata.findinidata_one(nSprName,nFramIndex,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
		
		if (bgCur==NULL)
			return NULL;

		*nIsClear=nSprInfo.nIsClear;
		*mHeadw = nSprInfo.pHwidth;
		*mHeadh = nSprInfo.pHheight;

		int nX = nMpsX;  //位置
		int nY = nMpsY;  //位置

		if (bSinglePlaneCoord == false)//转换成屏幕坐标 
			SubWorld[0].GetLocalPositionByMps(nX,nY,nMpsZ);

		if (bRenderFlag & RUIMAGE_RENDER_FLAG_REF_SPOT)
		{//渲染模式
			 nX -= nSprInfo.pHCenterX;
			 nY -= nSprInfo.pHCenterY;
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


CCTexture2D * KuiMaxMap::ccgetTxtData(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh,int *nIsClear)
{
	    if  (sprPath==NULL)
			return NULL;

	    char nSprName[128]={0};
		ZeroMemory(nSprName,sizeof(nSprName));
		t_sprintf(nSprName, "%s", sprPath);
		g_StrLower(nSprName);
		int m_nWidth,m_nHeight,nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo,sizeof(nSprInfo));
		//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
		bgCur = _getinidata.findinidata_one(nSprName,nFramIndex,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
		
		if (bgCur==NULL)
			return NULL;

		*nIsClear=nSprInfo.nIsClear;
		*mHeadw = nSprInfo.pHwidth;
		*mHeadh = nSprInfo.pHheight;

#define CENTERX		160
#define	CENTERY		192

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

void KuiMaxMap::setInRect_temp(const Mat4 &transform, uint32_t flags, Texture2D *Texture, const Rect& rect)
{
	if (!Texture) return;

	float _maxT = Texture->getMaxT();
	float _maxS = Texture->getMaxS();
	GLuint _name = Texture->getName();

	GLfloat    coordinates[] = {
		0.0f,    _maxT,
		_maxS,_maxT,
		0.0f,    0.0f,
		_maxS,0.0f };

	GLfloat    vertices[] = { rect.origin.x,        rect.origin.y,                            /*0.0f,*/
		rect.origin.x + rect.size.width,        rect.origin.y,                            /*0.0f,*/
		rect.origin.x,                            rect.origin.y + rect.size.height,        /*0.0f,*/
		rect.origin.x + rect.size.width,        rect.origin.y + rect.size.height,        /*0.0f*/ };

	//GL::VERTEX_ATTRIB_FLAG_POS_COLOR_TEX
	GL::enableVertexAttribs(GL::VERTEX_ATTRIB_FLAG_POSITION | GL::VERTEX_ATTRIB_FLAG_TEX_COORD);

	Texture->getGLProgram()->use();
	//getGLProgram()->setUniformsForBuiltins(transform);
	Texture->getGLProgram()->setUniformsForBuiltins();
	GL::blendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	GL::bindTexture2D(_name);
	//glBindTexture(GL_TEXTURE_2D, _name);
	//glBindBuffer(GL_ARRAY_BUFFER, 0);
	glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_POSITION, 2, GL_FLOAT, GL_FALSE, 0, vertices);
	glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_TEX_COORD, 2, GL_FLOAT, GL_FALSE, 0, coordinates);
	glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);

	CC_INCREMENT_GL_DRAWN_BATCHES_AND_VERTICES(1, 4);
	//MessageBox("TEST", "TEST");
}

void KuiMaxMap::onRead(const Mat4 &transform, uint32_t flags/*, Texture2D *Texture, const Rect& rect*/)
{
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

	if (g_GameWorld && isOpen && g_pCoreShell)
	{//层内绘画
		//绘制路线
		if (g_fp.getFaceBookState() && g_fp.getFaceModel() == P_MODEL_NONE)
		{
			path = g_fp.getCurFaceBook();
			for (int i = 0; i < path.size(); i++)
			{
				//已经走过的就不显示了
				if (i < g_fp.getFaceBookStep() - 3) continue;

				Point _startPos;
				POINT curPos = { 0,0 };
				curPos.x = g_ScenePlace.nStartMpsPosX + (path[i].first << 5);// g_ScenePlace.getMpsPos(path[i].first, path[i].second);
				curPos.y = g_ScenePlace.nStartMpsPosY + (path[i].second << 5);

				int  nMpsX_ = curPos.x;// (maxMapRc.left + p->x / 16) * 16 * 32;
				int  nMpsY_ = curPos.y;//(maxMapRc.top + p->y/32) * 16 * 64;

				_startPos.x = (nMpsX_ - maxMapRc.left * 512) / 16;
				_startPos.y = (nMpsY_ - maxMapRc.top * 1024) / 32;

				float   nlinePosX = point_map_2.x - clipper->getContentSize().width / 2 + _startPos.x;
				float   nlinePosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - _startPos.y);

				if (nlinePosX < m_origin.x + clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
					nlinePosX >= m_origin.x + clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
					nlinePosY < m_origin.y + clipper->getPosition().y - clipper->getContentSize().height / 2 /*+ origin.y*/ ||//下边
					nlinePosY >= m_origin.y + (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
					)
					continue;

				if (BtnFlag && i == path.size() - 1)
				{
					BtnFlag->setVisible(true);
					pPointLabel->setVisible(true);
					BtnFlag->setPosition(ccp(_startPos.x, content_Map->getContentSize().height - _startPos.y));

					curPos.x = g_ScenePlace.nStartMpsPosX + (path[path.size() - 1].first << 5);// g_ScenePlace.getMpsPos(path[path.size() - 1].first, path[path.size() - 1].second);
					curPos.y = g_ScenePlace.nStartMpsPosY + (path[path.size() - 1].second << 5);

					char nPoinInfo[32];
					t_sprintf(nPoinInfo, "%d/%d", curPos.x / 256, curPos.y / 512);
					pPointLabel->setString(nPoinInfo);
					pPointLabel->setPosition(ccp(_startPos.x, content_Map->getContentSize().height - _startPos.y));
				}

				if (clipper)
				{
					Vec2 points_[] = { Vec2(nlinePosX,nlinePosY) };
					DrawPrimitives::setPointSize(4);
					DrawPrimitives::setDrawColor4B(0, 255, 255, 130);
					DrawPrimitives::drawPoints(points_, 1);
				}
			}
		}
		else
		{
			if (BtnFlag&&BtnFlag->isVisible())
			{
				BtnFlag->setVisible(false);
				if (pPointLabel)
					pPointLabel->setVisible(false);
			}

		}
 //绘画npc位置
		int	 nIsInTeam = Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag;
		int nNpcIdx = 0;
		int i = 0;
		while (nNpcIdx = NpcSet.GetNextIdx(nNpcIdx))
		{
			if (Npc[nNpcIdx].m_RegionIndex == -1)
				continue;

			int nMpsX, nMpsY;
			SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex, Npc[nNpcIdx].m_MapX, Npc[nNpcIdx].m_MapY, Npc[nNpcIdx].m_OffX, Npc[nNpcIdx].m_OffY, &nMpsX, &nMpsY);
			
			int nNpcOffsetX = (nMpsX - maxMapRc.left * 512) / 16;      //怪物在小地图内的偏移 offx  宽度
			int nNpcOffsetY = (nMpsY - maxMapRc.top * 1024) / 32;     //怪物在小地图内的偏移 offy  高度

			float   nNpcPosX = point_map_2.x - clipper->getContentSize().width / 2 + nNpcOffsetX;
			float   nNpcPosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - nNpcOffsetY);

			if (nNpcPosX < m_origin.x + clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
				nNpcPosX >= m_origin.x + clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
				nNpcPosY < m_origin.y + clipper->getPosition().y - clipper->getContentSize().height / 2 + origin.y ||//下边
				nNpcPosY >= m_origin.y + (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
				)
				continue;

			bool bValidNpc = false;
			unsigned int uColor = 0;

			if (Npc[nNpcIdx].m_Kind == kind_normal)
			{//怪物
				bValidNpc = true;
				uColor = 0; //紫色

			}
			else if (Npc[nNpcIdx].m_Kind == kind_dialoger)
			{//对话
				bValidNpc = true;
				uColor = 1;//紫色
			}
			else if (Npc[nNpcIdx].m_Kind == kind_player && nNpcIdx != Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{
				if (nIsInTeam && ((DWORD)g_Team[0].m_nCaptain == Npc[nNpcIdx].m_dwID ||	    //是主角所在队伍的队长
					g_Team[0].FindMemberID(Npc[nNpcIdx].m_dwID) >= 0))
				{//组队队员
					bValidNpc = true;
					uColor = 2;//绿色
				}
				else
				{//玩家 255,72,0
					bValidNpc = true;
					uColor = 3;//红色
				}
				//隐藏的就不绘画了
				if (NpcSet.GetRelation(nNpcIdx, Player[CLIENT_PLAYER_INDEX].m_nIndex) == relation_enemy && Npc[nNpcIdx].m_Hide.nTime > 0)
					bValidNpc = false;
			}
			else if (nNpcIdx == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{//本人
				bValidNpc = true;
				uColor = -1;//黄色
			}

			if (bValidNpc)
			{
				/*CCPoint destpoint;
				destpoint.x = clipper->getContentSize().width / 2 - nNpcOffsetX;
				destpoint.y = clipper->getContentSize().height / 2 - (nTextureSize.height - nNpcOffsetY);
				std:string nColorPointPic;*/
				Color4B nPonitColor = Color4B(0, 255, 255, 255);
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

				if (clipper)
				{
					Vec2 points[] = { Vec2(nNpcPosX,nNpcPosY) };
					DrawPrimitives::setPointSize(8);
					DrawPrimitives::setDrawColor4B(nPonitColor.r, nPonitColor.g, nPonitColor.b, nPonitColor.a);
					DrawPrimitives::drawPoints(points, 1);
				}
			}
		}

		//绘画路线
		//glLineWidth(5.0f);
		//DrawPrimitives::setDrawColor4B(0, 255, 255, 130);
		//int k = 0;
		
		//CoordinateArray::reverse_iterator itIdx = m_FoundPath.rbegin();
		//CoordinateArray::reverse_iterator itEnd = m_FoundPath.rend();
		//char nTempPath[128];
		//for (; itIdx != itEnd; ++itIdx)
		//{
		//	/*t_sprintf(nTempPath, "(%d, %d)", itIdx->x / 256, itIdx->y / 512);
		//	g_LogFile.gTraceLogFile(nTempPath, strlen(nTempPath), "FindPath");*/
		//	#ifdef WIN32
		//					Point _startPos;
		//					int  nMpsX_ = itIdx->x;// (maxMapRc.left + p->x / 16) * 16 * 32;
		//					int  nMpsY_ = itIdx->y;// (maxMapRc.top + p->y / 32) * 16 * 64;
		//	
		//					_startPos.x = (nMpsX_ - maxMapRc.left * 512) / 16;
		//					_startPos.y = (nMpsY_ - maxMapRc.top * 1024) / 32;
		//	
		//					float   nlinePosX = point_map_2.x - clipper->getContentSize().width / 2 + _startPos.x;
		//					float   nlinePosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - _startPos.y);
		//	
		//					if (nlinePosX < clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
		//						nlinePosX >= clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
		//						nlinePosY < clipper->getPosition().y - clipper->getContentSize().height / 2 + origin.y ||//下边
		//						nlinePosY >= (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
		//						)
		//					{
		//						continue;
		//					}
		//	
		//					if (clipper)
		//					{
		//						Vec2 points_[] = { Vec2(nlinePosX,nlinePosY) };
		//						DrawPrimitives::setPointSize(5);
		//						DrawPrimitives::setDrawColor4B(0, 255, 255, 130);
		//						DrawPrimitives::drawPoints(points_, 1);
		//					}
		//					//DrawPrimitives::drawLine(ccp(m_origin.x - m_size.width / 2 + _startPos.x, m_origin.y - m_size.height / 2 + _startPos.y), ccp(m_origin.x - m_size.width / 2 + _endPos.x, m_origin.y - m_size.height / 2 + _endPos.y));
		//	
		//					k++;
		//	#endif
		//}

//------------------------------------------------
		//if (isReMove) return;
//		for (auto &p : path)
//		{
//#ifdef WIN32
//			int x = p.GetX(), y = p.GetY();
//			POINT curPos = { 0,0 };
//			//curPos = g_ScenePlace.getMpsPos(x, y);
//			t_sprintf(nTempStr, "----%d %d-(%d %d)--%d----", p.GetX(), p.GetY(), (int)curPos.x, (int)curPos.y, k);
//			g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "KuiMaxMap-findpath");
//			k++;
//#endif
//		}


//--------------------------------------------------------------------------------------
//		for (auto &p : path)
//		{
//
//#ifdef WIN32
//				Point _startPos;
//				int x = p.GetX(), y = p.GetY();
//				POINT curPos = { 0,0 };
//				curPos = g_ScenePlace.getMpsPos(x, y);
//
//				int  nMpsX_ = curPos.x;// (maxMapRc.left + p->x / 16) * 16 * 32;
//				int  nMpsY_ = curPos.y;//(maxMapRc.top + p->y/32) * 16 * 64;
//
//				_startPos.x = (nMpsX_ - maxMapRc.left * 512) / 16;
//				_startPos.y = (nMpsY_ - maxMapRc.top * 1024) / 32;
//
//				float   nlinePosX = point_map_2.x - clipper->getContentSize().width / 2 + _startPos.x;
//				float   nlinePosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - _startPos.y);
//
//				if (nlinePosX < clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
//					nlinePosX >= clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
//					nlinePosY < clipper->getPosition().y - clipper->getContentSize().height / 2 + origin.y ||//下边
//					nlinePosY >= (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
//					)
//				{
//					continue;
//				}
//
//				if (clipper)
//				{
//					Vec2 points_[] = { Vec2(nlinePosX,nlinePosY) };
//					DrawPrimitives::setPointSize(2);
//					DrawPrimitives::setDrawColor4B(0, 255, 255, 130);
//					DrawPrimitives::drawPoints(points_, 1);
//				}
//				//DrawPrimitives::drawLine(ccp(m_origin.x - m_size.width / 2 + _startPos.x, m_origin.y - m_size.height / 2 + _startPos.y), ccp(m_origin.x - m_size.width / 2 + _endPos.x, m_origin.y - m_size.height / 2 + _endPos.y));
//
//				k++;
//#endif
//		}
		

		//for (int i = 0; i < g_ScenePlace.m_nMapWidth * REGION_GRID_WIDTH; i++)
		//{

		//	for (int j = 0; j < g_ScenePlace.m_nMapHeight * REGION_GRID_HEIGHT; j++)
		//	{
		//		if (g_ScenePlace._nMapMaze[i][j] ==1)
		//		{
		//			   Point _startPos;
		//			
		//				int  nMpsX_ = (maxMapRc.left  + i/16) *16 * 32;
		//				int  nMpsY_ = (maxMapRc.top + j/32) * 16 * 64;
		//			
		//				_startPos.x = (nMpsX_ - maxMapRc.left * 512) / 16;
		//				_startPos.y = (nMpsY_ - maxMapRc.top * 1024) / 32;
		//			
		//				float   nlinePosX = point_map_2.x - clipper->getContentSize().width / 2 + _startPos.x;
		//				float   nlinePosY = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - _startPos.y);
		//			
		//				//if (nlinePosX < clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
		//				//	nlinePosX >= clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
		//				//	nlinePosY < clipper->getPosition().y - clipper->getContentSize().height / 2 + origin.y ||//下边
		//				//	nlinePosY >= (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
		//				//	)
		//				//{
		//				//	continue;
		//				//}
		//			
		//				if (clipper)
		//				{
		//					Vec2 points_[] = { Vec2(nlinePosX,nlinePosY) };
		//					DrawPrimitives::setPointSize(5);
		//					DrawPrimitives::setDrawColor4B(0, 255, 255, 130);
		//					DrawPrimitives::drawPoints(points_, 1);
		//				}
		//				k++;
		//			
		//		}
		//	}
		//}
		//char nInfo[64];
		//t_sprintf(nInfo, "%d",k );
		//ccMessageBox_new(nInfo, "", true);
		//glLineWidth(1);
//-------------------------------------------------------------
	 // for (int r = maxMapRc.left; r </*maxMapRc.left+1*/ maxMapRc.right; r++)
  //    // for (int r = 100; r < 101; r++)
		//{
		//	for (int b= maxMapRc.top;b < maxMapRc.bottom; b++)
		//   //  for (int b= 100; b < 102; b++)
		//	{
		//		KRULine	Line[4];
		//		int		nNumLine, i, j, nX, nY;
		//		for (i = 0; i < 4; ++i)
		//		{
		//			Line[i].Color.Color_dw = 0xffffffff;
		//			Line[i].oPosition.nZ = 0;
		//			Line[i].oEndPos.nZ = 0;
		//		}
		//		nX = r*512;
		//		for (i = 0; i < 16; ++i, nX += 32)
		//		{//512*
		//			nY = b * 1024;// m_LeftTopCornerScenePos.y;
		//			for (j = 0; j < 32; ++j, nY += 32)
		//			{
		//				int nRegion = (b - maxMapRc.top) *  g_ScenePlace.m_nMapWidth + r - maxMapRc.left;//格子坐标

		//				if  (nRegion<0) continue;

		//				int *nTmepSr = g_ScenePlace.m_ObstacleInfo[nRegion];

		//				if  (!nTmepSr) continue;

		//				long nType = (nTmepSr[j * REGION_GRID_WIDTH + i] >> 4) & 0x0000000f;  //判断障碍的 16 32 * 16
		//				/*if (nType == Obstacle_Empty)
		//					continue;*/
		//				Line[2].oEndPos.nX = Line[1].oEndPos.nX = Line[0].oEndPos.nX =
		//					Line[2].oPosition.nX = Line[1].oPosition.nX = Line[0].oPosition.nX = nX;

		//				Line[2].oEndPos.nY = Line[1].oEndPos.nY = Line[0].oEndPos.nY =
		//					Line[2].oPosition.nY = Line[1].oPosition.nY = Line[0].oPosition.nY = nY;
		//				nNumLine = 0;
		//				ccDrawColor4B(0, 255, 255, 255);
		//				//ccDrawColor4B(255, 255, 255, 255);
		//				switch (nType)
		//				{
		//				case Obstacle_Empty:
		//					ccDrawColor4B(255, 255, 255, 255);//没有障碍的地方为白色
		//					Line[0].oEndPos.nX += 32;	//上
		//					Line[1].oEndPos.nY += 32;	//左
		//					Line[2].oPosition.nX += 32;	//右
		//					Line[2].oEndPos.nX += 32;
		//					Line[2].oEndPos.nY += 32;
		//					Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
		//					Line[3].oPosition.nY = Line[2].oEndPos.nY;
		//					Line[3].oEndPos.nX = Line[2].oEndPos.nX;
		//					Line[3].oEndPos.nY = Line[2].oEndPos.nY;
		//					nNumLine = 4;
		//					break;
		//				case Obstacle_Full:
		//					//ccDrawColor4B(0, 0, 0, 130);
		//					Line[0].oEndPos.nX += 32;	//上
		//					Line[1].oEndPos.nY += 32;	//左
		//					Line[2].oPosition.nX += 32;	//右
		//					Line[2].oEndPos.nX += 32;
		//					Line[2].oEndPos.nY += 32;
		//					Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
		//					Line[3].oPosition.nY = Line[2].oEndPos.nY;
		//					Line[3].oEndPos.nX = Line[2].oEndPos.nX;
		//					Line[3].oEndPos.nY = Line[2].oEndPos.nY;
		//					nNumLine = 4;
		//					break;
		//				case Obstacle_LT:
		//				//	ccDrawColor4B(80, 240,120, 130); //绿色
		//					Line[0].oEndPos.nX += 32;	//上
		//					Line[1].oEndPos.nY += 32;	//左
		//					Line[2].oPosition.nY += 32;	//左斜
		//					Line[2].oEndPos.nX += 32; //+64
		//					nNumLine = 3;
		//					break;
		//				case Obstacle_RT:
		//					//ccDrawColor4B(235, 235, 120, 130); //红色
		//					Line[0].oEndPos.nX += 32;	//上
		//					Line[1].oPosition.nX += 32;	//右
		//					Line[1].oEndPos.nX += 32;
		//					Line[1].oEndPos.nY += 32;
		//					Line[2].oEndPos.nX += 32;	//右斜
		//					Line[2].oEndPos.nY += 32;
		//					nNumLine = 3;
		//					break;
		//				case Obstacle_LB:
		//					//ccDrawColor4B(161, 235, 120, 130); //蓝色
		//					Line[0].oEndPos.nY += 32;	//左
		//					Line[1].oPosition.nY += 32;	//下
		//					Line[1].oEndPos.nX += 32;
		//					Line[1].oEndPos.nY += 32;
		//					Line[2].oEndPos.nX += 32;	//右斜
		//					Line[2].oEndPos.nY += 32;
		//					nNumLine = 3;
		//					break;
		//				case Obstacle_RB:
		//					//ccDrawColor4B(41, 229, 120, 130); //黄色
		//					Line[0].oPosition.nX += 32;	//右
		//					Line[0].oEndPos.nX += 32;
		//					Line[0].oEndPos.nY += 32;
		//					Line[1].oPosition.nY += 32;	//左斜
		//					Line[1].oEndPos.nX += 32;
		//					Line[2].oPosition.nY += 32;	//下
		//					Line[2].oEndPos.nX += 32;
		//					Line[2].oEndPos.nY += 32;
		//					nNumLine = 3;
		//					break;
		//				}

		//				//if (g_GameWorld)
		//				//	g_GameWorld->getIniDataForGame(nNumLine, &Line[0], RU_T_LINE, false, k, 0, TYPE_CONVER_ALL, nType);

		//				k++;
		//				/*if (nTempLabel)
		//				{
		//					char info[64];
		//					t_sprintf(info,"count:%d",k);
		//					nTempLabel->setString(info);
		//				}*/
		//					
		//				POINT centerPos = {0,0};
		//				KRULine* pTemp = &Line[0];
		//				int w;
		//				for (w = 0; w < nNumLine; ++w, ++pTemp)
		//				{

		//					int nX1 = pTemp->oPosition.nX;
		//					int nY1 = pTemp->oPosition.nY;

		//					int nX2 = pTemp->oEndPos.nX;
		//					int nY2 = pTemp->oEndPos.nY;

		//					//像素坐标转成屏幕坐标
		//					//SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
		//					//SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
		//					int nlineOffsetX_1 = (nX1 - maxMapRc.left * 512) / 16;
		//					int nlineOffsetY_1 = (nY1 - maxMapRc.top * 1024) / 32;

		//					int nlineOffsetX_2 = (nX2 - maxMapRc.left * 512) / 16;
		//					int nlineOffsetY_2 = (nY2 - maxMapRc.top * 1024) / 32;
		//					//CCPoint point_map_2 = clipper->convertToWorldSpaceAR(content_Map->getPosition());
		//					float   nPosX_start = point_map_2.x - clipper->getContentSize().width / 2 + nlineOffsetX_1;
		//					float   nPosY_start = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - nlineOffsetY_1);

		//					float   nPosX_end = point_map_2.x - clipper->getContentSize().width / 2 + nlineOffsetX_2;
		//					float   nPosY_end = point_map_2.y - clipper->getContentSize().height / 2 + (content_Map->getContentSize().height - nlineOffsetY_2);

		//					if (nPosX_start < clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
		//						nPosX_start >= clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
		//						nPosY_start < clipper->getPosition().y - clipper->getContentSize().height / 2 + origin.y ||//下边
		//						nPosY_start >= (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
		//						)
		//					{
		//						continue;
		//					}
		//					ccDrawLine(ccp(nPosX_start, nPosY_start), ccp(nPosX_end, nPosY_end));

		//					if (nNumLine == 4)
		//					{
		//						if (w == 0)
		//							centerPos.x = (nPosX_start + abs(nPosX_end - nPosX_start) / 2);
		//						if (w == 1)
		//							centerPos.y = (nPosY_start + abs(nPosY_end - nPosY_start) / 2);
		//				     }
		//				}//end for nNumLine

		//				//if (nNumLine == 4)
		//				//{//一个四边形 就绘画一个点
		//				//	//pTemp -= 3; //0
		//				//	if (centerPos.x < clipper->getPosition().x - clipper->getContentSize().width / 2 ||//左边 
		//				//		centerPos.x >= clipper->getPosition().x + clipper->getContentSize().width / 2 ||//右边
		//				//		centerPos.y < clipper->getPosition().y - clipper->getContentSize().height / 2 + origin.y ||//下边
		//				//		centerPos.y >= (clipper->getPosition().y + clipper->getContentSize().height / 2)//上方
		//				//		)
		//				//	{
		//				//		continue;
		//				//	}
		//				//	Vec2 points_[] = { Vec2(centerPos.x,centerPos.y) };
		//				//	DrawPrimitives::setPointSize(1);
		//				//	DrawPrimitives::setDrawColor4B(0, 255, 255, 255);
		//				//	DrawPrimitives::drawPoints(points_, 1);
		//				//} //end if

		//			} //end for j
		//		}  // end for i
		//	} // end for b
		//}//maxMapRc.left  end for r

		//
				//int nType = 0, nPosX, nPosY;
				//char nContent[64] = { 0 }, nSection[64] = { 0 }, nKeyName[64] = { 0 };
				//sprintf(nSection, "%d", SubWorld[0].m_SubWorldID);
				//if (g_MapTraffic.IsSectionExist(nSection))
				//{
				//	for (int i = 1; i < 100; i++)
				//	{
				//		sprintf(nKeyName, "%d_Type", i);
				//		g_MapTraffic.GetInteger(nSection, nKeyName, 0, &nType);

				//		if (nType == 0)
				//			continue;

				//		sprintf(nKeyName, "%d_Point", i);
				//		g_MapTraffic.GetInteger2(nSection, nKeyName, &nPosX, &nPosY); //偏移的像素坐标
				//		sprintf(nKeyName, "%d_Content", i);
				//		g_MapTraffic.GetString(nSection, nKeyName, "", nContent, sizeof(nContent));
				//		switch (nType)
				//		{
				//		case 1:	//字符串
				//		{
				//			  
				//		}
				//		break;
				//		case 2:	//小黄点
				//		{
				//			  
				//		}
				//		break;
				//		default:
				//			break;
				//	     }
				//		//PaintPointYellow(nX + nPosX*16 - m_MapCoverArea.left - 1,nY + nPosY*16 - m_MapCoverArea.top  - 1,nPosX*16,nPosY*16,nContent,nType);
				//		//PaintSymbol(nX, nPosX, nPosY, nContent, nType);
				//	}
				//}

	}//end isopen

	//end draw
	director->popMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);
}

//
//void KuiMaxMap::PaintSymbol(int nX, int nPosX, int nPosY, char *nContent, int Kind)
//{
//
//		int nNpcX = 0, nNpcY = 0;
//		if (Kind <= -1)
//			return;
//
//		//nNpcX = nPosX + nX + (m_FocusLimit.left / MAP_SCALE_H - m_Size.cx / 2) - m_MapCoverArea.left - 5;
//		//nNpcY = nPosY + m_MapPos.top + (m_FocusLimit.top / MAP_SCALE_V - m_Size.cy / 2) - m_MapCoverArea.top - 5;
//
//		switch (Kind)
//		{
//		case 0:
//			break;
//		case 1:	//字符串
//		{
//			POINT NamePoint;
//			RECT NamePos;
//			int NameLen = g_StrLen(nContent) * NORMAL_FONTSIZE / 2;
//			NamePoint.x = NamePos.left = nNpcX - (NameLen / 2);
//			NamePos.right = nNpcX + (NameLen / 2);
//			NamePoint.y = NamePos.top = nNpcY;
//			NamePos.bottom = nNpcY + (NORMAL_FONTSIZE + 1);
//
//			if (NamePos.left < m_MapPos.left)
//				NamePoint.x = m_MapPos.left;
//			if (NamePos.right > m_MapPos.right - (NORMAL_FONTSIZE / 2))
//				NamePoint.x -= (NamePos.right - m_MapPos.right + (NORMAL_FONTSIZE / 2));
//			if (NamePos.top < m_MapPos.top)
//				NamePoint.y = m_MapPos.top;
//			if (NamePos.bottom > m_MapPos.bottom)
//				NamePoint.y -= (NamePos.bottom - m_MapPos.bottom);
//
//			if (NamePoint.x > nNpcX)
//				return;
//			if (NamePoint.y + (NORMAL_FONTSIZE + 1) < nNpcY)
//				return;
//			if (NamePoint.x < NamePos.left - (NameLen / 2))
//				return;
//			if (NamePoint.y > NamePos.bottom)
//				return;
//
//			//g_pRepresent->OutputText(NORMAL_FONTSIZE, nContent, KRF_ZERO_END, NamePoint.x, NamePoint.y, 0x00ffff00);
//		}
//		break;
//		case 2:	//小黄点
//		{
//			KRUImage	RUSymbol;
//			strcpy(RUSymbol.szImage, nContent);
//
//			//KImageParam	Param;
//			//g_i->GetImageParam(nContent, &Param, ISI_T_SPR);
//
//			BYTE btSymbolW = Param.nWidth;
//			BYTE btSymbolH = Param.nHeight;
//
//			RUSymbol.nType = ISI_T_SPR;
//			RUSymbol.Color.Color_b.a = 255;
//			RUSymbol.bRenderStyle = IMAGE_RENDER_STYLE_ALPHA;
//			RUSymbol.uImage = 0;
//			RUSymbol.nISPosition = IMAGE_IS_POSITION_INIT;
//			RUSymbol.bRenderFlag = 0;
//			RUSymbol.nFrame = 0;
//			RUSymbol.oPosition.nX = nNpcX;
//			RUSymbol.oPosition.nY = nNpcY;
//			RUSymbol.oPosition.nZ = 0;
//
//			RECT PosSymbol;
//
//			PosSymbol.left = RUSymbol.oPosition.nX + btSymbolW;
//			PosSymbol.right = RUSymbol.oPosition.nX;
//			PosSymbol.top = RUSymbol.oPosition.nY + btSymbolH;
//			PosSymbol.bottom = RUSymbol.oPosition.nY + btSymbolH;
//
//			if ((PosSymbol.left - btSymbolW) < m_MapPos.left)
//				RUSymbol.oPosition.nX += m_MapPos.left - (PosSymbol.left - btSymbolW);
//			if (PosSymbol.top - btSymbolH < m_MapPos.top)
//				RUSymbol.oPosition.nY += m_MapPos.top - (PosSymbol.bottom - btSymbolH);
//			if (PosSymbol.bottom > m_MapPos.bottom)
//				RUSymbol.oPosition.nY -= PosSymbol.bottom - m_MapPos.bottom;
//			if (PosSymbol.right + btSymbolW > m_MapPos.right)
//				RUSymbol.oPosition.nX -= (PosSymbol.right + btSymbolW) - m_MapPos.right;
//
//			if (PosSymbol.left < m_MapPos.left ||
//				PosSymbol.top < m_MapPos.top ||
//				PosSymbol.right > m_MapPos.right ||
//				PosSymbol.bottom > m_MapPos.bottom + btSymbolH)
//				break;
//
//			//g_pRepresent->DrawPrimitives(1, &RUSymbol, RU_T_IMAGE, true);
//		}
//		break;
//		default:
//			break;
//		}
//}
//


void KuiMaxMap::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	_customCommand[0].init(_globalZOrder);//, transform, flags
	_customCommand[0].func = CC_CALLBACK_0(KuiMaxMap::onRead, this, transform, flags/*, bgCur, nTempRc*/);
	//_customCommand.isMany = true;
	renderer->addCommand(&_customCommand[0]);
	return;

   if (g_GameWorld && isOpen && g_pCoreShell)
   {//层内绘画
	int	nIsInTeam = Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag;
    int nNpcIdx=0;
	int i = 0;
	while (nNpcIdx = NpcSet.GetNextIdx(nNpcIdx))
	{
		if (Npc[nNpcIdx].m_RegionIndex == -1)

			continue;
		//int nNpcX = LOWORD(Npc[nNpcIdx].m_dwRegionID) * 32 + Npc[nNpcIdx].m_MapX * 2;
		//int nNpcY = HIWORD(Npc[nNpcIdx].m_dwRegionID) * 32 + Npc[nNpcIdx].m_MapY;
		int nMpsX,nMpsY;
		SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex,Npc[nNpcIdx].m_MapX,Npc[nNpcIdx].m_MapY,Npc[nNpcIdx].m_OffX,Npc[nNpcIdx].m_OffY, &nMpsX, &nMpsY);
		
		int nNpcOffsetX = (nMpsX-maxMapRc.left*512)/16;     //怪物在小地图内的偏移 offx  宽度
		int nNpcOffsetY = (nMpsY-maxMapRc.top*1024)/32;     //怪物在小地图内的偏移 offy  高度
		//int nPlayerOffsetX = nRoleDisX/16;               //当前客户端人物在小地图内的偏移
		//int nPlayerOffsetY = nRoleDisX/32;               //当前客户端人物在小地图内的偏移

		CCPoint point_map_2 = clipper->convertToWorldSpaceAR(content_Map->getPosition());
		float nNpcPosX=point_map_2.x-clipper->getContentSize().width/2+nNpcOffsetX;
		float nNpcPosY=point_map_2.y-clipper->getContentSize().height/2+(content_Map->getContentSize().height-nNpcOffsetY);

		if  (nNpcPosX<clipper->getPosition().x-clipper->getContentSize().width/2 || 
			nNpcPosX>=clipper->getPosition().x+clipper->getContentSize().width/2 ||
			nNpcPosY<clipper->getPosition().y-clipper->getContentSize().height/2 ||
			nNpcPosY>=clipper->getPosition().y+clipper->getContentSize().height/2
			)
		{
			continue;
		}

		bool bValidNpc = false;
		unsigned int uColor=0;;

		if (Npc[nNpcIdx].m_Kind == kind_normal)
		{//怪物
			bValidNpc = true;
			uColor = 1; //紫色

		}
		else if (Npc[nNpcIdx].m_Kind == kind_dialoger)
		{//对话
			bValidNpc = true;
			uColor = 1;//紫色
		}
		else if (Npc[nNpcIdx].m_Kind == kind_player && nNpcIdx != Player[CLIENT_PLAYER_INDEX].m_nIndex)
		{
			if (nIsInTeam && ((DWORD)g_Team[0].m_nCaptain == Npc[nNpcIdx].m_dwID ||	    //是主角所在队伍的队长
					g_Team[0].FindMemberID(Npc[nNpcIdx].m_dwID) >= 0))	
			{//组队队员
				bValidNpc = true;
				uColor = 2;//绿色
			}
			else
			{//玩家 255,72,0
				bValidNpc = true;
				uColor = 3;//红色
			}
			//隐藏的就不绘画了
			if(NpcSet.GetRelation(nNpcIdx,Player[CLIENT_PLAYER_INDEX].m_nIndex) == relation_enemy && Npc[nNpcIdx].m_Hide.nTime > 0)
			{
				bValidNpc =false;
			}
		}

		if (bValidNpc)
		{
			CCPoint destpoint;
			destpoint.x = clipper->getContentSize().width/2-nNpcOffsetX;
			destpoint.y = clipper->getContentSize().height/2-(nTextureSize.height-nNpcOffsetY);
            std:string nColorPointPic;
			switch(uColor)
			{
			case 1:
				{//动物 对话
                   nColorPointPic="map/zisePoint.png";
				}
				break;
			case 2:
				{//队友
					nColorPointPic="map/greenPoint.png";
				}
				break;
			case 3:
				{//其他玩家
					nColorPointPic="map/redPoint.png";
				}
				break;
			default:
				    nColorPointPic="map/YellowPoint.png";
				break;
			}

			if (clipper)
			{
				CCTexture2D *bgCur = NULL;
				//int NewscrX =0,NewscrY=0,nCavesWidth=0,nCavesHeight=0,nIsClear=0;
				//bgCur = ccgetTxtData(PIONT_YELLOW_SPR,0,0,0,0,&NewscrX,&NewscrY,0,true,&nCavesWidth,&nCavesHeight,&nIsClear);
				bgCur = CCTextureCache::sharedTextureCache()->addImage(nColorPointPic.c_str());
				if (bgCur)
				{//整个主层的大小   ccp(m_size.width/2+45,m_size.height/2+43)  //本客户端的坐标
				 ///CCPoint point_map_1 = clipper->convertToNodeSpace(content_Map->getPosition());
					CCRect  nTempRc = CCRectMake(nNpcPosX, nNpcPosY, bgCur->getContentSize().width, bgCur->getContentSize().height);
					//bgCur->drawInRect(nTempRc);
					if (renderer)
					{
						if (i < POINT_MAX_COUNT_M)
						{
							// CustomCommand _customCommand;
							_customCommand[i].init(_globalZOrder);//, transform, flags
							_customCommand[i].func = CC_CALLBACK_0(KuiMaxMap::setInRect_temp, this, transform, flags, bgCur, nTempRc);
							//_customCommand.isMany = true;
							renderer->addCommand(&_customCommand[i]);
						}
						i++;
					}
				}

			}
		}
	}
	
  }
	
}

//bool KuiMaxMap::Run()
//{
//
//	int k = 0, r = 0, b = 0, firstMpsX = 0, firstMpsY = 0;
//	for (r = maxMapRc.left; r <maxMapRc.left+1; r++)
//	{
//		for (b = maxMapRc.top; b <maxMapRc.top+1; b++)
//		{
//			KRULine	Line[4];
//			int		nNumLine, i, j, nX, nY;
//			nX = r * 512;
//			for (i = 0; i <1 /*16*/; ++i, nX += 32)
//			{//512*
//				nY = b * 1024;
//				for (j = 0; j < 1/*32*/; ++j, nY += 32)
//				{
//					int nRegion = (b - maxMapRc.top) *  g_ScenePlace.m_nMapWidth + r - maxMapRc.left;//格子坐标
//
//					if (nRegion<0) continue;
//
//					int *nTmepSr = g_ScenePlace.m_ObstacleInfo[nRegion];
//
//					if (!nTmepSr) continue;
//
//					long nType = (nTmepSr[j * REGION_GRID_WIDTH + i] >> 4) & 0x0000000f;  //判断障碍的 16 32 * 16
//					/*if (nType == Obstacle_Empty)
//					continue;*/
//					Line[2].oEndPos.nX = Line[1].oEndPos.nX = Line[0].oEndPos.nX =
//						Line[2].oPosition.nX = Line[1].oPosition.nX = Line[0].oPosition.nX = nX;
//
//					Line[2].oEndPos.nY = Line[1].oEndPos.nY = Line[0].oEndPos.nY =
//						Line[2].oPosition.nY = Line[1].oPosition.nY = Line[0].oPosition.nY = nY;
//					nNumLine = 0;
//					switch (nType)
//					{
//					case Obstacle_Empty:
//						Line[0].oEndPos.nX += 32;	//上
//						Line[1].oEndPos.nY += 32;	//左
//						Line[2].oPosition.nX += 32;	//右
//						Line[2].oEndPos.nX += 32;
//						Line[2].oEndPos.nY += 32;
//						Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
//						Line[3].oPosition.nY = Line[2].oEndPos.nY;
//						Line[3].oEndPos.nX = Line[2].oEndPos.nX;
//						Line[3].oEndPos.nY = Line[2].oEndPos.nY;
//						nNumLine = 4;
//						break;
//					case Obstacle_Full:
//						Line[0].oEndPos.nX += 32;	//上
//						Line[1].oEndPos.nY += 32;	//左
//						Line[2].oPosition.nX += 32;	//右
//						Line[2].oEndPos.nX += 32;
//						Line[2].oEndPos.nY += 32;
//						Line[3].oPosition.nX = Line[0].oPosition.nX;	//下
//						Line[3].oPosition.nY = Line[2].oEndPos.nY;
//						Line[3].oEndPos.nX = Line[2].oEndPos.nX;
//						Line[3].oEndPos.nY = Line[2].oEndPos.nY;
//						nNumLine = 4;
//						break;
//					case Obstacle_LT:
//						Line[0].oEndPos.nX += 32;	//上
//						Line[1].oEndPos.nY += 32;	//左
//						Line[2].oPosition.nY += 32;	//左斜
//						Line[2].oEndPos.nX += 32; //+64
//						nNumLine = 3;
//						break;
//					case Obstacle_RT:
//						Line[0].oEndPos.nX += 32;	//上
//						Line[1].oPosition.nX += 32;	//右
//						Line[1].oEndPos.nX += 32;
//						Line[1].oEndPos.nY += 32;
//						Line[2].oEndPos.nX += 32;	//右斜
//						Line[2].oEndPos.nY += 32;
//						nNumLine = 3;
//						break;
//					case Obstacle_LB:
//						Line[0].oEndPos.nY += 32;	//左
//						Line[1].oPosition.nY += 32;	//下
//						Line[1].oEndPos.nX += 32;
//						Line[1].oEndPos.nY += 32;
//						Line[2].oEndPos.nX += 32;	//右斜
//						Line[2].oEndPos.nY += 32;
//						nNumLine = 3;
//						break;
//					case Obstacle_RB:
//						Line[0].oPosition.nX += 32;	//右
//						Line[0].oEndPos.nX += 32;
//						Line[0].oEndPos.nY += 32;
//						Line[1].oPosition.nY += 32;	//左斜
//						Line[1].oEndPos.nX += 32;
//						Line[2].oPosition.nY += 32;	//下
//						Line[2].oEndPos.nX += 32;
//						Line[2].oEndPos.nY += 32;
//						nNumLine = 3;
//						break;
//					}
//
//					int p, centerMpsX = 0, centerMpsY = 0;
//					//取这个小格子的中心点
//					centerMpsX = (Line[0].oPosition.nX + abs(Line[0].oEndPos.nX - Line[0].oPosition.nX) / 2);
//					centerMpsY = (Line[1].oPosition.nY + abs(Line[1].oPosition.nY - Line[1].oEndPos.nY) / 2);
//
//					//char nkeyInfop[64];
//					//t_sprintf(nkeyInfop, "%d_%d", centerMpsX, centerMpsY);
//					//
//					//map_pos nTemp;
//					//if (nType)
//					//	nTemp.isBar = true;
//					//else
//					//	nTemp.isBar = false;
//
//					////g_ScenePlace.mapPionts[nkeyInfop] = nTemp;
//					//g_ScenePlace.mapPionts.insert(make_pair(nkeyInfop, nTemp));
//					//
//					if (r == maxMapRc.left && b == maxMapRc.top && i == 0 && j == 0)
//					{//第一个区域 第一个点
//						firstMpsX = centerMpsX;
//						firstMpsY = centerMpsY;
//					}
//
//					if (nTempLabel)
//					{
//						char info[64];
//						t_sprintf(info, "count:%d \n%d %d", k,firstMpsX, firstMpsY);
//						nTempLabel->setString(info);
//					}
//
//					k++;
//				}//end for j
//			}//end for i
//		}//end for b
//	}//maxMapRc.left  end for r
//
//	int nStarMapsX = firstMpsX;// regPionts[nKey].start_MpsX;// mapPionts[nkeyInfop].centerMpsX; //第一个点的像素坐标
//	int nStarMapsY = firstMpsY;// regPionts[nKey].start_MpsY;// mapPionts[nkeyInfop].centerMpsY; //第一个点的像素坐标
//
//	int x = 0, y = 0;
//	k = 0;
////	char nTempStr[128];
//
//	int Width_point = (maxMapRc.right - maxMapRc.left + 1) * REGION_GRID_WIDTH;
//	int High_point   = (maxMapRc.bottom - maxMapRc.top + 1) * REGION_GRID_HEIGHT;
//
//	//重新构造地图数据结构
//	char nkey[64];
//	for (x = 0; x< Width_point; x++)
//	{
//		int nTempMapsX  = nStarMapsX +(x<<5);
//
//		for (y = 0; y < High_point; y++)
//		{
//			   int nTempMapsY = nStarMapsY + (y<<5);
//			//char nkeyInfop[64];
//			//t_sprintf(nkeyInfop, "%d_%d", nTempMapsX, nTempMapsY);
//		//	if (g_ScenePlace.mapPionts.count(nkeyInfop))
//			{
//				t_sprintf(nkey, "%d_%d", x, y);
//
//				//g_ScenePlace.mapPionts[nkeyInfop].index_x = x;
//				//g_ScenePlace.mapPionts[nkeyInfop].index_y = y;
//				reg_pos nTemp;
//				nTemp.index_x = x;
//				nTemp.index_y = y;
//				nTemp.centerMpsX = nTempMapsX; //其实就是中心坐标
//				nTemp.centerMpsY = nTempMapsY;
//
//				g_ScenePlace.regPionts.insert(make_pair(nkey, nTemp));
//				//g_ScenePlace.regPionts[nkey] = nTemp;
//				//g_ScenePlace.regPionts[nkey].index_x = x;
//				//g_ScenePlace.regPionts[nkey].index_y = y;
//				//g_ScenePlace.regPionts[nkey].centerMpsX = nTempMapsX; //其实就是中心坐标
//				//g_ScenePlace.regPionts[nkey].centerMpsY = nTempMapsY;
//
//				int nRegion = ((nTempMapsY>>10) - maxMapRc.top) *  g_ScenePlace.m_nMapWidth + (nTempMapsX>>9) - maxMapRc.left;//格子坐标
//
//				if (nRegion < 0) continue;
//
//				int *nTmepSr = g_ScenePlace.m_ObstacleInfo[nRegion];
//
//				if (!nTmepSr) continue;
//
//				//POINT nTempOS = SubWorld[0].getCellPos(nTempMapsX, nTempMapsY);
//				//nMapX = nTempOS.x;// (nCellX / 1024);
//				//nMapY = nTempOS.y;// (nCellY/1024) ;
//
//				int i = x&15; //%16;
//				int j = y&31; //%32;
//
//				long nType = (nTmepSr[j * REGION_GRID_WIDTH + i] >> 4) & 0x0000000f;  //判断障碍的 16 32 * 16
//
//				///if (g_ScenePlace.mapPionts[nkeyInfop].isBar)  //如果有障碍
//			    if  (nType)
//					g_fp.setBar(x, y, 1);
//				/*t_sprintf(nTempStr, "----%d %d (%d %d)--%d--%d----", nStarMapsX, nStarMapsY, nTempMapsX, nTempMapsY, canWalk, k);
//				g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "KuiMaxMap::Run()");*/		
//			}
//			//k++;
//		}//end for y
//	} //end for x
//
//	g_ScenePlace.IsInitFindPath = true;
//
//	while (true)
//	{
//
//#ifndef WIN32
//		sleep(0.5); 
//#else
//		Sleep(500);
//#endif
//	}
//
//}
