#include "KuiSelPlayerVN.h"
#include <gamecore/KCore.h>
#include <gameui/KuiShowSprite.h>
#include <vn/gameui/Klogin_f_VN.h>
#include <vn/gamescence/KgameWorldVN.h>
#include <gamescene/KgameWorld.h>
#include <vn/gameui/KuiSelNativePlaceVN.h>
#include <engine/CXmlStream.h>

#include <gameui/KTranSence.h>

CCScene* KuiSelPlayerVN::scene()
{
	// 'scene' is an autorelease object
	CCScene* scene = CCScene::create();

	// 'layer' is an autorelease object
	KuiSelPlayerVN* layer = KuiSelPlayerVN::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

bool KuiSelPlayerVN::init()
{
	if (!CCLayer::init())
		return false;

	setTouchEnabled(true);

	char nSprName[128] = { 0 };
	int nFrams = 0;
	CCMenuItemImage* pCancelItem = NULL;
	CCMenuItemImage* pLoginItem = NULL;
	CCMenuItemImage* pGameConfigItem = NULL;
	CCMenuItemImage* pOpenRepItem = NULL;

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	pRoela = LabelTTF::create("", _language_FontPath, 12);
	pRoelb = LabelTTF::create("", _language_FontPath, 12);
	pRoelc = LabelTTF::create("", _language_FontPath, 12);


	Sprite* bgSprite = NULL;
	KIniFile loginInfo;
	char picPaht[256];
	int ImgType = 0;//0 为spr 1 为jpg
	ZeroMemory(picPaht, sizeof(picPaht));
	if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\登陆过程背景窗口.ini"))
	{
		loginInfo.GetString("Login2", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login2", "ImgType", 0, &ImgType);
		if (picPaht[0])
		{
			g_StrLower(picPaht);
			Texture2D* bgSpr = NULL;
			switch (ImgType)
			{
			case 0:
				bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_ALL);
				break;
			case 1:
				bgSpr = _getinidata.getpicPath(picPaht, TYPE_CONVER_ALL);
				break;
			default:
				break;
			}

			if (bgSpr)
				bgSprite = Sprite::createWithTexture(bgSpr);//登陆背景
			else
				bgSprite = Sprite::create("login_bg1.png");//登陆背景
		}
		else
			bgSprite = Sprite::create("login_bg1.png");//登陆背景

		//LOGO
		Sprite* logoSprite = NULL;
		ZeroMemory(picPaht, sizeof(picPaht));
		loginInfo.GetString("Login_Butterfly_2", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login_Butterfly_2", "ImgType", 0, &ImgType);

		if (picPaht[0])
		{
			g_StrLower(picPaht);
			Texture2D* bgSpr = NULL;
			switch (ImgType)
			{
			case 0:
				bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_ALL);
				break;
			case 1:
				bgSpr = _getinidata.getpicPath(picPaht, TYPE_CONVER_ALL);
				break;
			default:
				break;
			}

			if (bgSpr)
				logoSprite = Sprite::createWithTexture(bgSpr);

			if (logoSprite)
			{
				logoSprite = Sprite::createWithTexture(bgSpr);
				logoSprite->setAnchorPoint(Vec2(0, 0));
				logoSprite->setScale(0.8);
				logoSprite->setPosition(Vec2(origin.x + logoSprite->getContentSize().width, origin.y + visibleSize.height - logoSprite->getContentSize().height));
				this->addChild(logoSprite, 2, m_sprCount);
			}
		}
		loginInfo.Clear();
	}
	else
		bgSprite = Sprite::create("login_bg1.png");//登陆背景



	//Sprite *bgSprite=Sprite::create("loginbg_2-9.jpg");//登陆背景
	float scaleX = visibleSize.width / bgSprite->getContentSize().width;
	bgSprite->setScaleX(scaleX);
	float scaleY_y = visibleSize.height / bgSprite->getContentSize().height;
	bgSprite->setScaleY(scaleY_y);

	//使资源居中
	bgSprite->setAnchorPoint(ccp(0, 0));
	bgSprite->setPosition(ccp((_pixeSize.width - bgSprite->getContentSize().width * scaleX) / 2, (_pixeSize.height - bgSprite->getContentSize().height * scaleY_y) / 2));
	bgSprite->setGlobalZOrder(-1);
	this->addChild(bgSprite, -1);

	//float m_Scalex,m_Scaley; //与背景 屏幕大小的缩放比例
	//登陆选择框 \Spr\Ui3\登入界面\选存档人物\角色
	t_sprintf(m_szPlayerImgPrefix, "%s", "\\spr\\Ui3\\loginui\\saverole\\role");
	t_sprintf(nSprName, "%s", "\\ui\\selplayer\\selplayerbox.spr");
	g_StrLower(nSprName);
	CCTexture2D* SelCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (SelCur)
	{
		SelbgSprite = CCSprite::createWithTexture(SelCur);

		SelbgSprite->setAnchorPoint(ccp(0, 0));
		SelbgSprite->setPosition(ccp((_pixeSize.width - SelbgSprite->getContentSize().width) / 2, origin.y));
		m_sprCount++;
		this->addChild(SelbgSprite);
	}


	//确认按钮
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_confirm_1.spr");
	g_StrLower(nSprName);
	CCTexture2D* Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Login)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pLoginItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KuiSelPlayerVN::mainEnterCallback));
	}
	//新建角色
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\selplayer\\btn_creplayer.spr");
	g_StrLower(nSprName);
	CCTexture2D* GameConfig = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (GameConfig)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pGameConfigItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KuiSelPlayerVN::mainNewCallback));
	}
	//删除角色
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\selplayer\\btn_delplayer.spr");
	g_StrLower(nSprName);
	CCTexture2D* Rep = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Rep)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pOpenRepItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KuiSelPlayerVN::mainDelCallback));
	}
	//取消 退到登陆界面
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_cancel_1.spr");
	g_StrLower(nSprName);
	CCTexture2D* Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Cancel)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pCancelItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KuiSelPlayerVN::mExit));
	}

	CCNode* yeziSpr = KuiShowSprite::create("\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr", visibleSize.width / 2 - 400, 40, this, callfuncN_selector(KuiSelPlayerVN::closeYeziSprPad));
	((KuiShowSprite*)yeziSpr)->setShowVisible(true);
	((KuiShowSprite*)yeziSpr)->setUpTime(true);
	this->addChild(yeziSpr, 10);

	MenuVN* pMenu = NULL;
	if (Login && Cancel)
	{
		pMenu = MenuVN::create(pLoginItem, pGameConfigItem, pOpenRepItem, pCancelItem, NULL);
		pMenu->alignItemsHorizontally();             //横排排列 默认间隔是kDefaultPadding=5??
		pMenu->alignItemsHorizontallyWithPadding(6);//指定横间隔??
		pMenu->setPosition(ccp(343, 35));//CCPointMake(0,0)
		SelbgSprite->addChild(pMenu, 2);
	}
	ccColor4B color = ccc4(255, 255, 255, 0);
	colorSize = CCSizeMake(200, 450);
	nRolePoint = ccp(-300, -30);
	nOffsetY = 60;
	int roleY = 70;
	if (m_nNumRole > 0)
	{//如果角色大于零的 就开始创建精灵
		static const char* pszAttribute[series_num] = { CLIENT_UI_SK_METAL,CLIENT_UI_SK_MOOD,CLIENT_UI_SK_WATER,CLIENT_UI_SK_FIRE,CLIENT_UI_SK_EARTH }; //{"金","木","水","火","土"};
		static const char* pszGender[2] = { CLIENT_UI_DE_SEX_1,CLIENT_UI_DE_SEX_2 };//{ "男", "女" };
		for (int i = 0; i < m_nNumRole; i++)
		{
			char nInfo[64] = { 0 };
			char szNoSelFileName[128] = { 0 };
			t_sprintf(nCurRoleList[i].Name, "%s", m_RoleList[i].Name);       //姓名
			nCurRoleList[i].nLevel = m_RoleList[i].nLevel;
			nCurRoleList[i].Attribute = m_RoleList[i].Attribute;
			nCurRoleList[i].Gender = m_RoleList[i].Gender;
			t_sprintf(nInfo, "%s %d", "lv", m_RoleList[i].nLevel);           //等级
			m_Gender[i] = m_RoleList[i].Gender;        //性别
			m_Attribute[i] = m_RoleList[i].Attribute;     //五行属性
			GetRoleImageName(nCurRoleList[i].nNoSelPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute, 2);//2 灰色动画 0选中 1 为一性过渡动画
			nFrams = 0;
			GetRoleImageName(nCurRoleList[i].nSelPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute, 0);//2 灰色动画 0选中 1 为一性过渡动画
			GetRoleImageName(nCurRoleList[i].nSelGuoDuPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute, 1);
			//角色1 默认是不选择的spr
			if (!nCurRoleList[i].nNoSelPicPaht[0]) continue;

			char nSexStr[8];
			ZeroMemory(nSexStr, sizeof(nSexStr));
			t_sprintf(nSexStr, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), pszAttribute[m_Attribute[i]]));

			char nGenStr[8];
			ZeroMemory(nGenStr, sizeof(nSexStr));
			t_sprintf(nGenStr, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), pszGender[m_Gender[i]]));

			CCString* msg = CCString::createWithFormat("%s\n %s, %s, %s", translate(nCurRoleList[i].Name).c_str(), nGenStr, translate(nInfo).c_str(), nSexStr); //fix by tuanln VH ten nhan vat man hinh chon nhan vat

			if (i == 0)
			{//颜色层  精灵曾 
				colorLayer_1 = CCLayerColor::create(color);//颜色层
				colorLayer_1->setContentSize(colorSize);
				colorLayer_1->setPosition(ccp(origin.x + visibleSize.width / 2 - colorSize.width / 2,/*origin.y+*/_pixeSize.height / 2 - colorSize.height / 2 + 20));
				this->addChild(colorLayer_1);
				pRoela->setPosition(ccp(360, roleY));
				pRoela->setString(msg->getCString());//名字
				ccColor3B nColor = { 255,255,0 };
				pRoela->setColor(nColor);
				SelbgSprite->addChild(pRoela, 2);

				CCPoint curPoint = nRolePoint;
				if (nCurRoleList[i].Gender == 0 && nCurRoleList[i].Attribute == 2)
				{//	//1 为男　2为水系  水男
					curPoint.y -= nOffsetY;
				}

				RoleNode_1 = KuiShowSprite::create(nCurRoleList[i].nNoSelPicPaht, curPoint.x, curPoint.y, this, callfuncN_selector(KuiSelPlayerVN::closeRolePad_1));
				((KuiShowSprite*)RoleNode_1)->setShowVisible(true);
				((KuiShowSprite*)RoleNode_1)->setUpTime(true);
				colorLayer_1->addChild(RoleNode_1);
				nStateSel[i].nSelState = SEL_NO_STATE;
			}
			//角色2
			if (i == 1)
			{
				colorLayer_2 = CCLayerColor::create(color);//颜色层
				colorLayer_2->setContentSize(colorSize);
				this->addChild(colorLayer_2);
				colorLayer_2->setPosition(ccp(origin.x + visibleSize.width / 2 - colorSize.width * 1.5 - 20,/* origin.y+*/_pixeSize.height / 2 - colorSize.height / 2 + 20));

				
				pRoelb->setPosition(ccp(140, roleY));
				pRoelb->setString(msg->getCString());//名字
				ccColor3B nColor = { 255,255,0 };
				pRoelb->setColor(nColor);
				SelbgSprite->addChild(pRoelb, 2);
				//开始增加ｓｐｒ
				CCPoint curPoint = nRolePoint;
				if (nCurRoleList[i].Gender == 0 && nCurRoleList[i].Attribute == 2)
				{//	//1 为男　2为水系  水男
					curPoint.y -= nOffsetY;
				}

				RoleNode_2 = KuiShowSprite::create(nCurRoleList[i].nNoSelPicPaht, curPoint.x, curPoint.y, this, callfuncN_selector(KuiSelPlayerVN::closeRolePad_2));
				((KuiShowSprite*)RoleNode_2)->setShowVisible(true);
				((KuiShowSprite*)RoleNode_2)->setUpTime(true);
				colorLayer_2->addChild(RoleNode_2);
				nStateSel[i].nSelState = SEL_NO_STATE;
				//RoleNode_1
			}
			//角色3
			if (i == 2)
			{
				colorLayer_3 = CCLayerColor::create(color);//颜色层
				colorLayer_3->setContentSize(colorSize);
				this->addChild(colorLayer_3);
				colorLayer_3->setPosition(ccp(origin.x + visibleSize.width / 2 + colorSize.width / 2 + 20,/*origin.y+*/_pixeSize.height / 2 - colorSize.height / 2 + 20));

				
				pRoelc->setPosition(ccp(590, roleY));
				pRoelc->setString(msg->getCString());
				ccColor3B nColor = { 255,255,0 };
				pRoelc->setColor(nColor);
				SelbgSprite->addChild(pRoelc, 2);
				CCPoint curPoint = nRolePoint;
				if (nCurRoleList[i].Gender == 0 && nCurRoleList[i].Attribute == 2)
				{//	//1 为男　2为水系  水男
					curPoint.y -= nOffsetY;
				}
				RoleNode_3 = KuiShowSprite::create(nCurRoleList[i].nNoSelPicPaht, curPoint.x, curPoint.y, this, callfuncN_selector(KuiSelPlayerVN::closeRolePad_3));
				((KuiShowSprite*)RoleNode_3)->setShowVisible(true);
				((KuiShowSprite*)RoleNode_3)->setUpTime(true);
				colorLayer_3->addChild(RoleNode_3);
				nStateSel[i].nSelState = SEL_NO_STATE;
			}
		}
	}
	this->scheduleUpdate();  //遥杆更新调用函数
	this->setTouchMode(Touch::DispatchMode::ONE_BY_ONE); //禁止多点触摸

	auto listener = EventListenerTouchOneByOne::create();
	listener->onTouchBegan = CC_CALLBACK_2(KuiSelPlayerVN::onTouchBegan, this);
	listener->onTouchMoved = CC_CALLBACK_2(KuiSelPlayerVN::onTouchMoved, this);
	listener->onTouchEnded = CC_CALLBACK_2(KuiSelPlayerVN::onTouchEnded, this);
	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

	return true;
}


void KuiSelPlayerVN::onBack() {
	Director::getInstance()->replaceScene(Klogin_f_VN::scene());
}

void KuiSelPlayerVN::onSuccess() {
//#ifndef WIN32
//#endif

	CCSprite *bgSprite = CCSprite::create("transence.png");//???????
	if (bgSprite != nullptr)
	{
		bgSprite->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));
		float winw = visibleSize.width;   //?????????
		float spx  = bgSprite->getTextureRect().getMaxX();
		float spy  = bgSprite->getTextureRect().getMaxY();
		if (spx > 0.0f && spy > 0.0f)
		{
			bgSprite->setScaleX(winw/spx); //????????????????
			bgSprite->setScaleY(winw/spx);
		}
		this->addChild(bgSprite,0,1009);
	}
	else
	{
		auto fallbackBg = LayerColor::create(Color4B(0, 0, 0, 255));
		fallbackBg->setContentSize(visibleSize);
		this->addChild(fallbackBg, 0);
	}
	
    //Director::getInstance()->replaceScene(KgameWorld::scene());
//fix toi uu
//	Director::getInstance()->replaceScene(KgameWorldVN::scene());
	Director::getInstance()->replaceScene(KTranSence::scene());
	
}

void KuiSelPlayerVN::mainNewCallback(CCObject* pSender)
{
	int nSel;
	if (GetRoleCount(nSel) < MAX_PLAYER_PER_ACCOUNT)
	{//打开新建立角色窗口
		Director::getInstance()->replaceScene(KuiSelNativePlaceVN::scene());
	}
}

void KuiSelPlayerVN::mExit(CCObject* pSender) {

	if (nAcclient)
	{//断开连接
		m_bIsClientConnecting = false;
		m_bIsPlayerInGame = false;
		nAcclient->setBreakTheead(true);
		nAcclient->setBufferEmpty();
		nAcclient->Cleanup();
 
	}

	if (g_pClient)
	{
		m_bIsPlayerInGame = false;
		m_bIsGameSevConnecting = false;
		g_pClient->setBreakTheead(true);
		g_pClient->setBufferEmpty();
		g_pClient->Cleanup();

		//delete g_pClient;
		//g_pClient=NULL;
	}
	//退到 开始登陆界面
	CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
}

