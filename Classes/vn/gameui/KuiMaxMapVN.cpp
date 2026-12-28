#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "gameui/Uiglobaldata.h"
#include "engine/CXmlStream.h"
#include "KuiMaxMapVN.h"
#include "gamescene/KScenePlaceC.h"
#include "gamecore/KSubWorld.h"
#include "gamecore/KSubWorldSet.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
#include <gamecore/KPlayer.h>
USING_NS_CC;
#define MAX_LOOP_TIME_B 90


//创建确定弹出框
KuiMaxMapVN * KuiMaxMapVN::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiMaxMapVN* popLayer = KuiMaxMapVN::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


void KuiMaxMapVN::addDialogData()
{
	if (!g_pCoreShell) return;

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
	nMapSize.width = m_size.width - 40;
	nMapSize.height = 374;

	int nRoleMpsX, nRoleMpsY, nMapidx;
	nMapidx = g_GameWorld->getMapIdx();
	g_ScenePlace.GetSceneFocus(nMapidx, nRoleMpsX, nRoleMpsY);
	nRoleDisX = nRoleMpsX - maxMapRc.left * 512;     //人物距离原点的距离 offx  宽度 512
	nRoleDisY = nRoleMpsY - maxMapRc.top * 1024;     //1024 人物距离原点的距离 offy  高度 1024

	CCTexture2D* nPicTexture = NULL;
	char nSprFileKey[64] = { 0 };
	char mjpgPath[256];
	t_sprintf(mjpgPath, "%s", maxMapPicPath.c_str());
	DWORD nFielpahtdwid = g_FileName2Id(mjpgPath);
	t_sprintf(nSprFileKey, "%u-%d", nFielpahtdwid, 0);
	nPicTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFileKey);

	if (!nPicTexture)
	{
		if (_nbPicMapType == 1)
			nPicTexture = CCTextureCache::sharedTextureCache()->addImage(maxMapPicPath.c_str());

		if (!nPicTexture)
			return;
	}

	nTextureSize = nPicTexture->getContentSize();

	//ccColor4B color = ccc4(0,0,0,150);
	//CCLayerColor * bgLayer = CCLayerColor::create(color);//颜色层
	//bgLayer->setAnchorPoint(ccp(0.5,0.5));
	//bgLayer->setContentSize(CCSizeMake(376,326));
	//bgLayer->setPosition(ccp(m_size.width/2-bgLayer->getContentSize().width/2+45,m_size.height/2-bgLayer->getContentSize().height/2+43));
	////bgLayer->setZOrder(-1);
	//ParentNode_Team->addChild(bgLayer);
    
    //add by psm
    char nSprName[128]={0};
    int m_nWidth,m_nHeight,nFrams;
    //CCTexture2D* nPicTexture=NULL;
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
    spriteBox->setScaleY(1.17f);
    spriteBox->setPosition(ccp(m_size.width/2 ,m_size.height/2 ));
    //spriteBox->setColor(Color3B::BLACK);
    ParentNode_Team->addChild(spriteBox);

	clipper = CCClippingNode::create();//创建一个可显示区域
	clipper->setTag(1);
    clipper->setColor(Color3B::BLACK);
    
	clipper->setContentSize(CCSizeMake(618, 400));
	clipper->setAnchorPoint(ccp(0.5, 0.5));
	//clipper->setPosition(ccp((nMapSize.width + nTempOffSetX + 1) / 2 + 20, (nMapSize.height + 1) / 2 + nTempOffSetY)/*ccp(m_size.width/2+45,m_size.height/2+43)*/);//+20
    clipper->setPosition(ccp(m_size.width/2 ,m_size.height/2));
    
    clipper->setScaleX(0.98);
    clipper->setScaleY(0.98);
	ParentNode_Team->addChild(clipper);

	//m_pLayer = Layer::create();
	////m_pLayer->setZOrder(-1);
	//ParentNode_Team->addChild(m_pLayer);


	//绘画一个边框
	CCDrawNode* stencil = CCDrawNode::create();
	CCPoint rectangle[4];
	rectangle[0] = ccp(0, 0);
	rectangle[1] = ccp(clipper->getContentSize().width, 0);
	rectangle[2] = ccp(clipper->getContentSize().width, clipper->getContentSize().height);
	rectangle[3] = ccp(0, clipper->getContentSize().height);
	ccColor4F white = { 1, 1, 1, 1 };
	stencil->drawPolygon(rectangle, 4, white, 1, white);
	clipper->setStencil(stencil);
    
//    stencil->drawDot(ccp(clipper->getContentSize().width / 2, clipper->getContentSize().height / 2),
//                      clipper->getContentSize().width / 2,
//                      white);
//    clipper->setStencil(stencil);

	//绘制地图
    

    content_Map = CCSprite::createWithTexture(nPicTexture);//
    content_Map->setTag(2);
    content_Map->setAnchorPoint(ccp(0,0));
    //content_Map->getEventDispatcher()->setEnabled(false);
    //content->setPosition(ccp(clipper->getContentSize().width/2,clipper->getContentSize().height/2));
    //content_Map->setPosition(ccp(-nRoleDisX/16+clipper->getContentSize().width/2,-(nPicTexture->getContentSize().height-nRoleDisY/32)+clipper->getContentSize().height/2));
    //nRoleDisX/16，nRoleDisY/32，图内的这个偏移就是主角的位置(相对于图片的大小来说)
    content_Map->setPosition(17, 17);//相对主节点的坐标
    //content_Map->setScale(0.8);
    //spriteBox->setColor(Color3B::BLACK);
    
    
    clipper->addChild(content_Map);
    
//	content_Map = CCSprite::createWithTexture(nPicTexture);
//	content_Map->setTag(2);
//    content_Map->setColor(Color3B::YELLOW);
//	content_Map->setAnchorPoint(ccp(0, 0));
//    content_Map->setContentSize(CCSize(nPicTexture->getContentSize().width/2, nPicTexture->getContentSize().height/2));
//	content_Map->setPosition(ccp(0, 0));
//	//nRoleDisX/16，nRoleDisY/32，图内的这个偏移就是主角的位置(相对于图片的大小来说)
//	clipper->addChild(content_Map);
    
	////绘制小黄点
    
//    CCSprite *nPartNode = CCSprite::create("mainskillmix.png");
//	nPartNode->setAnchorPoint(ccp(0,0));
//	//nPartNode->setOpacity(100);//255;//设置透明度为完全不透明（范围0～255）
//	CCRect CCRectZero = CCRectMake(0,0,30,30);
//	nPartNode->setTextureRect(CCRectZero,false,CCRectZero.size);
//	nPartNode->setColor(Color3B::YELLOW);
//	nPartNode->setPosition(ccp(100,100)); //在中间
//	clipper->addChild(nPartNode,5);

	//显示坐标
	pPointLabel = CCLabelBMFont::create("0/0", UI_GAME_FONT_NUMBER);
	pPointLabel->setPosition(ccp(0, 0));
	pPointLabel->setVisible(false);
	content_Map->addChild(pPointLabel, 6);
	m_bScrolling = false;
    wasTouched = false;

	//char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\小地图\\地图小旗帜.spr");
	g_StrLower(nSprName);
//	int m_nWidth, m_nHeight, nFrams;
//	CCTexture2D* bgCur = NULL;
//	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	//if (bgCur==NULL)
	//	return ;
	BtnFlag = CCSprite::createWithTexture(bgCur);
	BtnFlag->setVisible(false);
	BtnFlag->setScale(3.0);
	BtnFlag->setAnchorPoint(ccp(0, 0));
	//nPartNode->setOpacity(100);//255;//设置透明度为完全不透明（范围0～255）
	BtnFlag->setPosition(ccp(0, 0));
	content_Map->addChild(BtnFlag, 5);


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
				content_Map->addChild(npcNameLabel, 7);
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
					content_Map->addChild(nTemp, 7);
				}
			}
			break;
			default:
				break;
			}
		}
	}

	ui::Scale9Sprite* pBg;
	pBg = ui::Scale9Sprite::create("ui/btn/btn_bg_auto.png");
	pstrEditBox_d = ui::EditBox::create(CCSize(84, 30), pBg);
	if (pstrEditBox_d)
	{
		pstrEditBox_d->setFontName(_language_FontPath.c_str());
		pstrEditBox_d->setTouchEnabled(true);
		pstrEditBox_d->setPlaceHolder("0/0");
		pstrEditBox_d->setFontColor(Color3B::YELLOW);
		pstrEditBox_d->setFontSize(14);
		pstrEditBox_d->setMaxLength(12);
		//pstrEditBox_d->setPosition(ccp(clipper->getContentSize().width/2, clipper->getContentSize().height -10));
		pstrEditBox_d->setPosition(ccp(m_size.width / 2 +10, m_size.height / 2 + 210));
		pstrEditBox_d->setInputMode(ui::EditBox::InputMode::ANY);
		pstrEditBox_d->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		pstrEditBox_d->setGlobalZOrder(_globalZOrder);
		pstrEditBox_d->setTempTag(999);
        pstrEditBox_d->setOpacity(255);
        ParentNode_Team->addChild(pstrEditBox_d, 1);

		t_sprintf(nSprName, "\\ui\\maxmap\\btn_location.spr");
		g_StrLower(nSprName);
		CCTexture2D* pLocationTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pLocationTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			//增加启动　保存按钮
			Button* button = Button::create();
			button->setTouchEnabled(true);
			button->loadTexturesByData(pNormalTexture, pSelectedTexture, pSelectedTexture);
			button->setScale9Enabled(true);
            float test = (content_Map->getContentSize().width );
            t_sprintf(nSprName, "m_size.height: %.0f", test);
            //ccMessageBox_new(nSprName);
			//button->setPosition(ccp(clipper->getContentSize().width/2 + 105, clipper->getContentSize().height -10));
            button->setPosition(ccp(m_size.width / 2+115, m_size.height / 2 + 210));
			button->setTag(1);
			button->setTagbyKey("1");
			button->addTouchEventListener(this, toucheventselector(KuiMaxMapVN::oktouchEvent));
			//button->addTouchEventListener(CC_CALLBACK_2(KuiMaxMap::oktouchEvent, this));
			button->setPressedActionEnabled(true);
			button->setGlobalZOrder(_globalZOrder);
			button->setTempTag(999);
            button->setScale(1.3, 1.3);
            ParentNode_Team->addChild(button, 1);
            
		}
        
        t_sprintf(nSprName, "%s", "\\ui\\maxmap\\btn_close.spr");
        g_StrLower(nSprName);
        CCTexture2D* pCloseTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
        if (pCloseTexture)
        {
            char nSprFilePath[64] = { 0 };
            DWORD nFielpahtdwid = g_FileName2Id(nSprName);
            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
            CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
            CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

            //增加启动　保存按钮
            Button* button2 = Button::create();
            button2->setTouchEnabled(true);
            button2->loadTexturesByData(pNormalTexture, pSelectedTexture, pSelectedTexture);
            button2->setScale9Enabled(true);
            
           // button2->setPosition(ccp(clipper->getContentSize().width/2 + 240, clipper->getContentSize().height +10));
            button2->setPosition(ccp(m_size.width / 2 + 240, m_size.height / 2 + 210));
            button2->setTag(2);
            button2->setTagbyKey("2");
            button2->addTouchEventListener(this, toucheventselector(KuiMaxMap::buttonCallBackFunc));
            button2->setPressedActionEnabled(true);
            button2->setGlobalZOrder(_globalZOrder);
            button2->setTempTag(999);
            button2->setScale(1.3, 1.3);
            ParentNode_Team->addChild(button2, 1); 
        } 
		int nMapidx, nPosX, nPosY;
		 char nMapName[32],nMapKind[32];
		g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapidx, nPosX, nPosY, nMapKind);
		
		Label* MapNameLabel = Label::createWithTTF(translate(nMapName).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), TextHAlignment::CENTER);
		MapNameLabel->setColor(Color3B::GREEN);
		MapNameLabel->setAnchorPoint(ccp(0, 0));
		MapNameLabel->enableOutline(Color4B::BLACK, 1);
		MapNameLabel->setPosition(ccp(m_size.width / 2 -250, m_size.height / 2 + 200));
		ParentNode_Team->addChild(MapNameLabel, 1);
		

		int High_point = (maxMapRc.bottom - maxMapRc.top + 1) * REGION_GRID_HEIGHT;
		int Width_point = (maxMapRc.right - maxMapRc.left + 1) * REGION_GRID_WIDTH;

		//----------------------------------------------------------------------------------------------------------------
		if (g_ScenePlace.IsInitFindPath) return;

	}//end if pstrEditBox_d

}

void KuiMaxMapVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

//	char nSprName[128] = { 0 };
//	ZeroMemory(nSprName, sizeof(nSprName));
//
//	t_sprintf(nSprName, "%s", "\\ui\\maxmap\\btn_close.spr");
//	g_StrLower(nSprName);
//	int m_nWidth, m_nHeight, nFrams;
//	CCTexture2D* bgCur = NULL;
//	SPRFRAMSINFO nSprInfo;
//	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
//	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//	if (bgCur == NULL)
//		return;
//	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
//	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//	if (bgCur == NULL)
//		return;
//	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
//	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiMaxMap::buttonCallBackFunc));
//	closeConfirm->setPosition(ccp(0, 0));
//    closeConfirm->setScale(1.3, 1.3);
//	CCMenu* menu = CCMenu::create(closeConfirm, NULL);
//	menu->setPosition(ccp(clipper->getContentSize().width/2 - 100, clipper->getContentSize().height/2 -30));
//	menu->setTempTag(999);
//    clipper->addChild(menu);
    
//    t_sprintf(nSprName, "%s", "\\ui\\task\\btn_cancel_small.spr");
//    g_StrLower(nSprName);
//    bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
//    //bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//    //bgCur = _getinidata.getpicPath(nSprName);//fix by tuanln viet hoa button close
//    if (bgCur == NULL)
//        return;
//    CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
//    //bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//    bgCur = _getinidata.getpicPath(nSprName);//fix by tuan ln viet hoa button close
//    if (bgCur == NULL)
//        return;
//    CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
//    CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiMaxMap::buttonCallBackFunc));
//    closeConfirm->setPosition(ccp(0, 0));
//    closeConfirm->setScale(1.3f);
//    closeConfirm->setZOrder(1);
//
//    CCMenu* menu = CCMenu::create(closeConfirm, NULL);
//    float test = (content_Map->getContentSize().height );
//    t_sprintf(nSprName, "width: %.0f-height: %.0f", content_Map->getContentSize().width, test);
//    ccMessageBox_new(nSprName);
//    menu->setPosition(ccp(content_Map->getContentSize().width/4 + 50, content_Map->getContentSize().height/2 + content_Map->getContentSize().height/9));
//    menu->setZOrder(1);
//    menu->setTouchEnabled(true);
//    //菜单位置设置为弹出框左下
//    clipper->addChild(menu);
    
//
//    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\pagebutton.spr");
//    g_StrLower(nSprName);
//
//    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//    if (bgCur == NULL)
//        return;
//    CCTexture2D* check_btn_normal = bgCur;
//    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//    if (bgCur == NULL)
//        return;
//    CCTexture2D* check_btn_active = bgCur;
//    float nTempFontSize = 18;
//    float nOffsetY = 45;
//    float curPosX = 20;
//
//    Button* btnPageBox_3 = Button::create();
//    btnPageBox_3->setTouchEnabled(true);
//    btnPageBox_3->setScale9Enabled(true);
//    btnPageBox_3->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
//    btnPageBox_3->setTitleFontSize(nTempFontSize);
//    btnPageBox_3->setTitleText(translate(strCoreInfo["Btn_Title_Map"].c_str()).c_str());
//    btnPageBox_3->setAnchorPoint(ccp(0, 0.5f));
//    btnPageBox_3->setSize(CCSizeMake(btnPageBox_3->getTitleContentSize().width +50, 30));
//    btnPageBox_3->setPosition(ccp((m_size.width /2 + 10), content_Map->getContentSize().height ));
//    btnPageBox_3->setTag(AUTOBTN_PAGE_ITEM_1);
//    btnPageBox_3->setTagbyKey("3");
//
//    content_Map->addChild(btnPageBox_3);
    
	return;
}

bool KuiMaxMapVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	//小黄点 就是主角的坐标
	if (!clipper) return false;

	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));


	CCRect rect_clipper;
	rect_clipper = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
    //CCLOG("clipper: %d-%d", clipper->getContentSize().width, clipper->getContentSize().height);
	m_bScrolling = rect_clipper.containsPoint(point); //如果在范围内 就可以拖动
    //CCLOG("m_bScrolling: %d", m_bScrolling);
	if (m_bScrolling)
	{//在范围内就可以 打开大地图
		m_lastPoint = point;

        //CCLOG("nDownTime: %d", nDownTime);
		if (nDownTime)
		{
            unsigned int nBackTime = nDownTime;
            //nBackTimeTouched = nDownTime;
            nDownTime = g_SubWorldSet.GetGameTime();//pInfo.npTime;
//            char nSprName[128] = { 0 };
//            ZeroMemory(nSprName, sizeof(nSprName));
//            t_sprintf(nSprName, "nDownTime: %d-height: %d", nDownTime, nBackTime);
//            ccMessageBox_new(nSprName);
            if ((nDownTime - nBackTime) < 6)
            {
                wasTouched = true;
            }
			if ((nDownTime - nBackTime) < 1500)
			{//是双击
				//nDownTime = 1;
                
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
					char sTitle[64], sText[128];
					t_printf(sTitle, "%s", translate(strCoreInfo["G_TITLE_NOTIFY"].c_str()).c_str());
					if (!g_ScenePlace.IsInitFindPath)
					{

						t_printf(sText, "%s", translate(strCoreInfo["G_TEXT_LOADING"].c_str()).c_str());

						ccMessageBox_new(sText, sTitle);
						return true;
					}

					if (g_pCoreShell->GetAutoplayid(true))	//获取挂机的状态
					{
						t_printf(sText, "%s", translate(strCoreInfo["G_TEXT_WAITING"].c_str()).c_str());

						ccMessageBox_new(sText, sTitle);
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
					POINT destPosIndex = { -1,-1 };

					rolePosIndex = g_ScenePlace.checkPos(_mpsX, _mpsY);
					destPosIndex = g_ScenePlace.checkPos(nFlagMpsX, nFlagMpsY);

					if (destPosIndex.x == -1 && destPosIndex.y == -1)
					{
						//MessageBox("not find dest pos", "pos");
						t_printf(sText, "%s", translate(strCoreInfo["MINMAP_INVALID_POS"].c_str()).c_str());

						ccMessageBox_new(sText, sTitle);
						return true;
					}

					g_fp.reSet();

					int k = 0;
					path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));

                   // CCLOG("FIND PATCH: %d %d ",nFlagMpsX, nFlagMpsY);
                    if(wasTouched)
                    {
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
                        wasTouched = false;
                    }
				}
				return true;
			}
			else
				nDownTime = g_SubWorldSet.GetGameTime();
		}
		else
        {
            CCLOG("Else nDownTime: %d", nDownTime);
            nDownTime = g_SubWorldSet.GetGameTime();
        }
			
	}
	else
	{
		nDownTime = 0;
		/*Vector<Node*> childs = ParentNode_Team->getChildren();

		int cnt = childs.size();

		for (int i = 0; i < childs.size(); i++) {
			Node* ch = childs.at(i);
			int tag = ch->getTempTag();
			if (ch && tag==999) {
				CCRect rect = CCRect(ch->getPosition(), ch->getContentSize());
				if(rect.containsPoint(point))
					return false;
			}
		}*/
	}

	/*CCRect rect_main = CCRectMake(0, 0, m_size.width, m_size.height);
	if (rect_main.containsPoint(point))
		return true;
	else*/
	return false;
}

void KuiMaxMapVN::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
    if (!m_bScrolling) return;
    //ccMessageBox_new("MaxMapVN Touch Move");
    if (!clipper) return;
    //CCTouch *touch = (CCTouch*)pTouches->anyObject();
    //if  (nPartNode)
    //    nPartNode->setVisible(false);
    __loopTime = MAX_LOOP_TIME_B;
    //CCNode *clipper = ParentNode_Team->getChildByTag(1);
    CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
    CCPoint diff = ccpSub(point,m_lastPoint);
    content_Map->setPosition(ccpAdd(content_Map->getPosition(),diff));
    //nPartNode->setPosition(ccpAdd(nPartNode->getPosition(),diff));         //
    //if  (pPointLabel)
    //    pPointLabel->setPosition(ccpAdd(pPointLabel->getPosition(),diff)); //
    //if  (BtnFlag)
    //    BtnFlag->setPosition(ccpAdd(BtnFlag->getPosition(),diff));              //
    
    m_lastPoint = point;
}
//
void KuiMaxMapVN::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
    //
    Point curPos = ParentNode_Team->getPosition();
    CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
    bool _bScrolling = rect.containsPoint(curPos); //
    if (!_bScrolling)
    {//
        ParentNode_Team->setPosition(m_origin_bak);
        m_origin = m_origin_bak;
    }

    if (!m_bScrolling) return;
       m_bScrolling = false;

    __loopTime = MAX_LOOP_TIME_B;
}
