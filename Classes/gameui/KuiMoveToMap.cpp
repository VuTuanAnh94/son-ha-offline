#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "Uiglobaldata.h"
#include "../engine/CXmlStream.h"
#include "KuiMoveToMap.h"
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
#include "../gamescene/KScenePlaceC.h"
#include "../gamecore/KSubWorld.h"
#include "KuiShowSprite.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define	WORLD_MAP_POS_FILE		"\\ui\\小地图_山洞地图版_透明按钮.ini"
KuiMoveToMap::KuiMoveToMap()
{
	isOpen = false;
	red               = NULL;
	clipper           = NULL;
	content_Map       = NULL;
	m_PosCount        = 0;
	nMapPicSpr = NULL;
	ZeroMemory(m_MoveMapBtn,sizeof(mapListData)*MAX_COUNT_MAPS);
	m_Sign = NULL;
}

KuiMoveToMap::~KuiMoveToMap()
{
	isOpen = false;
	if (red)
	    red->release();
}

//创建确定弹出框
KuiMoveToMap * KuiMoveToMap::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiMoveToMap * popLayer = KuiMoveToMap::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiMoveToMap::init()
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
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	bgSize  = winSize;//CCSizeMake(376,326);
	colorLayer->setContentSize(winSize); //整个屏幕
	ParentNode_Team= colorLayer;         //-1+45  +43
	colorLayer->setPosition(ccp((winSize.width/2-bgSize.width/2),winSize.height/2-bgSize.height/2));
	this->addChild(colorLayer);
	//获得背景图片的大小
	CCSize contentSize = colorLayer->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = colorLayer->getPosition();

	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiMoveToMap::addDialogData()
{
	if  (!g_pCoreShell) return;

	/*int nRoleMpsX,nRoleMpsY,nMapidx;
	nMapidx = g_GameWorld->getMapIdx();
	g_ScenePlace.GetSceneFocus(nMapidx,nRoleMpsX,nRoleMpsY);
	nRoleDisX = nRoleMpsX-maxMapRc.left*512;     //人物距离原点的距离 offx  宽度
	nRoleDisY = nRoleMpsY-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度
	/*char msg[64];
	int  NewscrX= nRoleMpsX,NewscrY= nRoleMpsY;
	SubWorld[0].GetLocalPositionByMps(NewscrX,NewscrY,0);      //像素坐标－－－＞屏幕坐标
	sprintf(msg,"x:%d,y:%d",NewscrX,NewscrY);
	ccMessageBox_new(msg,"DSTEN");*/
	//\Spr\Ui3\小地图\打怪向导山洞图.spr


	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
    
	CCTexture2D* nPicTexture=NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	ZeroMemory(nSprName,sizeof(nSprName));
    
    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\activityguideui.spr");
    //t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\activityguideui1.png");//fix by tuanln
    g_StrLower(nSprName);
    
    CCTexture2D* bgCur = NULL;
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    //bgCur = _getinidata.getpicPath(nSprName);//fix by tuanln viet hoa bang thong bao
    if (bgCur == NULL)
        return;
    //CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
    CCSprite* spriteBox = CCSprite::create("ui/selcolor.png");
    
    spriteBox->setPosition(ccp(m_size.width/2 ,m_size.height/2 ));
    spriteBox->setZOrder(0);
    ParentNode_Team->addChild(spriteBox);
    //ParentNode_Team->setZOrder(0);
    
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\小地图\\打怪向导山洞图.spr");//fix by tuanln thay doi hinh cave map
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\worldmap.png");
	g_StrLower(nSprName);

	nPicTexture = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//nPicTexture = _getinidata.getpicPath(nSprName);
	if (nPicTexture==NULL)
		return ;
    
    
	nTextureSize = nPicTexture->getContentSize();
    
	//ccColor4B color = ccc4(0,0,0,150);
	//CCLayerColor * bgLayer = CCLayerColor::create(color);//颜色层
	//bgLayer->setAnchorPoint(ccp(0.5,0.5));
	//bgLayer->setContentSize(CCSizeMake(376,326));  //CCSizeMake(376,326)
	//bgLayer->setPosition(ccp(m_size.width/2-bgLayer->getContentSize().width/2+45,m_size.height/2-bgLayer->getContentSize().height/2+43));
	//ParentNode_Team->addChild(bgLayer);

    
	clipper = CCClippingNode::create();//创建一个可显示区域
	clipper->setTag(1);
	//clipper->setContentSize(CCSizeMake(spriteBox->getContentSize().width, spriteBox->getContentSize().height)); //CCSizeMake(370,320)
    //nTextureSize.width, nTextureSize.height
	clipper->setAnchorPoint(ccp(0.5,0.5));
	//clipper->setPosition(ccp(m_size.width/2-clipper->getContentSize().width/2+45,m_size.height/2-clipper->getContentSize().height/2+43));
	clipper->setPosition(ccp(m_size.width/2, m_size.height/2));//GL POIT
	//clipper->runAction(CCRepeatForever::create(CCRotateBy::create(1, 45)));
    clipper->setScaleX(0.98);
    clipper->setScaleY(0.98);
    //clipper->getEventDispatcher()->setEnabled(false);
    
	ParentNode_Team->addChild(clipper);

	CCSize nSize;
	nSize.width =nTextureSize.width;
	nSize.height=16;
    CCLOG("KuiMoveToMap 144");
	Label *pdescInfo =  Label::createWithTTF(translate(strCoreInfo["Label_MoveToMap_Guide"].c_str()).c_str(), _language_FontPath, 14, nSize, kCCTextAlignmentCenter);//Arial
    CCLOG("KuiMoveToMap 146");
	//pdescInfo->setColor(Color3B::YELLOW);
	pdescInfo->enableOutline(Color4B::BLACK, 2);
	pdescInfo->setPosition(ccp(m_size.width/2,m_size.height/2-clipper->getContentSize().height/2+20));
	//ParentNode_Team->addChild(pdescInfo,10); //text phia duoi

	content_Map = CCSprite::create("ui/worldmap.png");//createWithTexture(nPicTexture)
	content_Map->setTag(2);
	content_Map->setAnchorPoint(ccp(0,0));
    //content_Map->getEventDispatcher()->setEnabled(false);
	//content->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));
	//content_Map->setPosition(ccp(-nRoleDisX/16+clipper->getContentSize().width/2,-(nPicTexture->getContentSize().height-nRoleDisY/32)+clipper->getContentSize().height/2));
	//nRoleDisX/16，nRoleDisY/32，图内的这个偏移就是主角的位置(相对于图片的大小来说)
    //content_Map->setContentSize(CCSizeMake(clipper->getContentSize().width, clipper->getContentSize().height));
	content_Map->setPosition(0, 0);//相对主节点的坐标
    clipper->setContentSize(CCSizeMake(content_Map->getContentSize().width, content_Map->getContentSize().height));
    
	clipper->addChild(content_Map);//设置被裁剪的精灵
    
    spriteBox->setContentSize(CCSizeMake(content_Map->getContentSize().width, content_Map->getContentSize().height));
	m_pLayer = Layer::create();
	//ParentNode_Team->addChild(m_pLayer);
	content_Map->addChild(m_pLayer);

	KIniFile	Ini;
//	if (Ini.Load(WORLD_MAP_POS_FILE))
//	{
//		Ini.GetInteger("BUTTON_COUNT","Count",0,&m_PosCount);
//		//Width=754
//		//Height=578
//		if (m_PosCount>0 && m_PosCount<MAX_COUNT_MAPS)
//		{
//			char nBtn[32]={0};
//			int nLeft,nTop,nWidth,nHeight,nSubwordId,nPosX,nPosY;
//			for (int i=0;i<m_PosCount;++i)
//			{
//				sprintf(nBtn,"BUTTON_%d",i);
//				Ini.GetInteger(nBtn,"Left",0,&nLeft);
//				Ini.GetInteger(nBtn,"Top",0,&nTop);
//				Ini.GetInteger(nBtn,"Width",0,&nWidth);
//				Ini.GetInteger(nBtn,"Height",0,&nHeight);
//				Ini.GetInteger(nBtn,"SubwordId",0,&nSubwordId);
//				Ini.GetInteger(nBtn,"TargetPosX",0,&nPosX);
//				Ini.GetInteger(nBtn,"TargetPosY",0,&nPosY);
//				m_MoveMapBtn[i].m_SubwordId = nSubwordId;
//				m_MoveMapBtn[i].m_PosX      = nPosX;
//				m_MoveMapBtn[i].m_PosY      = nPosY;
//				m_MoveMapBtn[i].m_MoveMapBtn = Button::create();
//				m_MoveMapBtn[i].m_MoveMapBtn->setTouchEnabled(true);
//				m_MoveMapBtn[i].m_MoveMapBtn->loadTextures("btn_n.png", "loadingStart.png","");
//				m_MoveMapBtn[i].m_MoveMapBtn->setScale9Enabled(true);
//				m_MoveMapBtn[i].m_MoveMapBtn->setSize(CCSizeMake(nWidth,nHeight));
//				//m_MoveMapBtn[i].m_MoveMapBtn->setContentSize(CCSizeMake(nWidth,nHeight));
//				//m_MoveMapBtn[i].m_MoveMapBtn->ignoreContentAdaptWithSize(true);
//				m_MoveMapBtn[i].m_MoveMapBtn->setPosition(ccp(nLeft+20,nTextureSize.height-nTop-8));
//				m_MoveMapBtn[i].m_MoveMapBtn->setTag(i+1);
//				m_MoveMapBtn[i].m_MoveMapBtn->setTagbyKey(nBtn);
//				m_MoveMapBtn[i].m_MoveMapBtn->addTouchEventListener(this,toucheventselector(KuiMoveToMap::oktouchEvent));
//				/*char nTemp[64],mapName[128];
//				ZeroMemory(nTemp,sizeof(nTemp));
//				ZeroMemory(mapName,sizeof(mapName));
//				t_sprintf(nTemp,"%d_name",nSubwordId);
//				g_NpcMapDropRate.GetString("List",nTemp,0,mapName,sizeof(mapName));
//				m_MoveMapBtn[i].m_MoveMapBtn->setTitleText(UTEXT(mapName,1).c_str());
//				*/
//				m_pLayer->addChild(m_MoveMapBtn[i].m_MoveMapBtn);
//			}
//		}
//
//	}
	Ini.Clear(); 
    CCLOG("KuiMoveToMap 210");
	CCDrawNode *stencil = CCDrawNode::create();
	CCPoint rectangle[4];
	rectangle[0] = ccp(0,0);
	rectangle[1] = ccp(clipper->getContentSize().width, 0);
	rectangle[2] = ccp(clipper->getContentSize().width, clipper->getContentSize().height);
	rectangle[3] = ccp(0,clipper->getContentSize().height);

	ccColor4F white = {1, 1, 1, 1};
	stencil->drawPolygon(rectangle,4,white,1,white);
	clipper->setStencil(stencil); //设置模板

	m_bScrolling = false;
    
	//增加一个标签
	m_Sign = KuiShowSprite::create("\\spr\\ui3\\小地图\\arrow.spr", clipper->getContentSize().width/2, clipper->getContentSize().height, this, callfuncN_selector(KuiMoveToMap::closeShowSpritePad));
    CCLOG("KuiMoveToMap 226");
	((KuiShowSprite *)m_Sign)->setShowVisible(false);
    content_Map->addChild(m_Sign);
    
}

void  KuiMoveToMap::closeShowSpritePad(CCNode* pNode)
{

}
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiMoveToMap::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
    char nSprName[128] = { 0 };
    ZeroMemory(nSprName, sizeof(nSprName));
    
    int m_nWidth, m_nHeight, nFrams;
    CCTexture2D* bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    //t_sprintf(nSprName, "%s", "\\ui\\task\\btn_cancel_small.spr");
    t_sprintf(nSprName, "%s", "\\ui\\maxmap\\btn_close.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
    //bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    //bgCur = _getinidata.getpicPath(nSprName);//fix by tuanln viet hoa button close
    if (bgCur == NULL)
        return;
    CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
    //bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    bgCur = _getinidata.getpicPath(nSprName);//fix by tuan ln viet hoa button close
    if (bgCur == NULL)
        return;
    CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
    CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiMoveToMap::buttonCallBackFunc));
    closeConfirm->setPosition(ccp(0, 0));
    closeConfirm->setScale(1.3f);
    closeConfirm->setZOrder(1);
    
    CCMenu* menu = CCMenu::create(closeConfirm, NULL);
    float test = (content_Map->getContentSize().height );
    t_sprintf(nSprName, "m_size.height: %.0f", test);
    //ccMessageBox_new(nSprName);
    menu->setPosition(ccp(clipper->getContentSize().width -60, clipper->getContentSize().height -10));
    menu->setZOrder(1);
    menu->setTouchEnabled(true);
    //菜单位置设置为弹出框左下
    clipper->addChild(menu);
    
    
    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\pagebutton.spr");
    g_StrLower(nSprName);

    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCTexture2D* check_btn_normal = bgCur;
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCTexture2D* check_btn_active = bgCur;
    float nTempFontSize = 18;
    float nOffsetY = 45;
    float curPosX = 20;
    
//    Button* btnPageBox_3 = Button::create();
//    btnPageBox_3->setTouchEnabled(true);
//    btnPageBox_3->setScale9Enabled(true);
//    btnPageBox_3->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
//    btnPageBox_3->setTitleFontSize(nTempFontSize);
//    btnPageBox_3->setTitleText(translate(strCoreInfo["Btn_Title_Map"].c_str()).c_str());
//    btnPageBox_3->setAnchorPoint(ccp(0, 0.5f));
//    btnPageBox_3->setSize(CCSizeMake(btnPageBox_3->getTitleContentSize().width +50, 30));
//    btnPageBox_3->setPosition(ccp((m_size.width /4 + 10), content_Map->getContentSize().height +17));
//    btnPageBox_3->setTag(AUTOBTN_PAGE_ITEM_1);
//    btnPageBox_3->setTagbyKey("3");
//
//    content_Map->addChild(btnPageBox_3);
    
    
    
	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiMoveToMap::buttonCallBackFunc(CCObject * pSender)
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
void KuiMoveToMap::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}
//点击按钮回调函数
void KuiMoveToMap::oktouchEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				if (nTbtn)
				{
					nTbtn->setTitleColor(Color3B::YELLOW);
					int nSelIndex = nTbtn->getTag()-1;
					g_pCoreShell->OperationRequest(GOI_MAP_SUNYI,m_MoveMapBtn[nSelIndex].m_SubwordId,1); 
				}
				buttonCallBackFunc(NULL);
				break;
/*				
				CCNode *clipper = ParentNode_Team->getChildByTag(1);
				CCNode *content = clipper->getChildByTag(2);
				CCPoint diff = ccpSub(content->getPosition(),ccp(0,0));//偏移了原来的地方的距离坐标差值
				CCPoint curPos = ccpAdd(nTbtn->getPosition(),diff);
				curPos = ccpAdd(curPos,ccp(clipper->getPosition().x-clipper->getContentSize().width/2,clipper->getPosition().y-clipper->getContentSize().height/2));
				//CCPoint point = clipper->convertToNodeSpace(curPos);
				//CCRect rect = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
				//m_bScrolling = rect.containsPoint(point);
				char nTempPoit[128];
				sprintf(nTempPoit,"%s:%f/%f",nTbtn->getTitleText(),curPos.x,curPos.y);
				ccMessageBox_new(nTempPoit,"test");
*/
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

CCRect KuiMoveToMap::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiMoveToMap::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCNode *clipper = ParentNode_Team->getChildByTag(1);
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	if (m_bScrolling)
		return true;  //不能穿透 
	else
		return false; //穿透到底层
	
}
//移动中
void KuiMoveToMap::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
    //ccMessageBox_new("KuiMoveToMap::onTouchMoved");
	CCNode *clipper = ParentNode_Team->getChildByTag(1);
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff = ccpSub(point,m_lastPoint);
	CCNode *content = clipper->getChildByTag(2);//设置图片的位置
	content->setPosition(ccpAdd(content->getPosition(),diff));	
	m_lastPoint = point;
}
//移动结束
void KuiMoveToMap::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

	Point curPos = ParentNode_Team->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Team->setPosition(m_origin_bak);
	}

	if (!m_bScrolling) return;
	   m_bScrolling = false;

}


//void KuiMoveToMap::onTouchesBegan(CCSet *pTouches, CCEvent *pEvent)
//{
//	CCTouch *touch = (CCTouch*)pTouches->anyObject();
//	CCNode *clipper = ParentNode_Team->getChildByTag(1);
//	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(touch->getLocationInView()));
//	CCRect rect = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
//	m_bScrolling = rect.containsPoint(point);
//	m_lastPoint = point;
//}
//
//void KuiMoveToMap::onTouchesMoved(CCSet *pTouches, CCEvent *pEvent)
//{
//	if (!m_bScrolling) return;
//	CCTouch *touch = (CCTouch*)pTouches->anyObject();
//	CCNode *clipper = ParentNode_Team->getChildByTag(1);
//	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(touch->getLocationInView()));
//	CCPoint diff = ccpSub(point, m_lastPoint);
//	CCNode *content = clipper->getChildByTag(2);
//	content->setPosition(ccpAdd(content->getPosition(),diff));
//	m_lastPoint = point;
//}
//
//void KuiMoveToMap::onTouchesEnded(CCSet *pTouches, CCEvent *pEvent)
//{
//	if (!m_bScrolling) return;
//	m_bScrolling = false;
//}
void KuiMoveToMap::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (g_GameWorld && isOpen && g_pCoreShell)
	{
		if  (clipper)
		{
			CCNode *content = clipper->getChildByTag(2);//设置图片的位置)
			if (!content) return;
			//CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
			for (int i=0;i<m_PosCount;++i)
			{
				if (m_MoveMapBtn[i].m_SubwordId>0 && m_MoveMapBtn[i].m_MoveMapBtn)
				{

					CCPoint diff = ccpSub(content->getPosition(),ccp(0,0));//偏移了原来的地方的距离坐标差值
					CCPoint curPos = ccpAdd(m_MoveMapBtn[i].m_MoveMapBtn->getPosition(),diff);
					curPos = ccpAdd(curPos,ccp(clipper->getPosition().x-clipper->getContentSize().width/2,clipper->getPosition().y-clipper->getContentSize().height/2));

					CCPoint newPoint = clipper->convertToNodeSpace(curPos);
					CCRect rect = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
					bool m_IsIn = rect.containsPoint(newPoint);

					//CCRect rect = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
					//bool m_IsIn = rect.containsPoint(clipper->convertToNodeSpace(ccpAdd(content->getPosition(),diff)));
					if  (m_IsIn)//在范围内
						m_MoveMapBtn[i].m_MoveMapBtn->setTouchEnabled(true);
					else
						m_MoveMapBtn[i].m_MoveMapBtn->setTouchEnabled(false);
				}
			}
			
		}
		return;
	}
}

void KuiMoveToMap::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{

	if (!g_GameWorld || !isOpen || !g_pCoreShell || !content_Map || !m_Sign) return;
	KIniFile	Ini;
	if (Ini.Load("\\settings\\caveList.ini"))
	{
		//取得世界地图的图形文件明
		CHAR szBuffer[32] = { 0 };
		int nAreaX = -1, nAreaY = 0;
		KUiSceneTimeInfo Info;
		g_pCoreShell->SceneMapOperation(GSMOI_SCENE_TIME_INFO, (unsigned long)&Info, 0);
		sprintf(szBuffer, "%d_MapPos", Info.nSceneId);
		Ini.GetInteger2("List", szBuffer, &nAreaX, &nAreaY);
		if (nAreaX != -1)
		{
			Size nS = ((KuiShowSprite *)m_Sign)->getShowSize();
			((KuiShowSprite *)m_Sign)->setShowPosition(nAreaX - nS.width / 2, content_Map->getContentSize().height-nAreaY/*-nS.height / 2*/);
			((KuiShowSprite *)m_Sign)->setShowVisible(true);
		}
		else
			((KuiShowSprite *)m_Sign)->setShowVisible(false);

		Ini.Clear();
	}

}
