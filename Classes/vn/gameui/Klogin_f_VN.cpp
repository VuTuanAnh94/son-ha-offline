#include "Klogin_f_VN.h"
#include <gamecore/KCore.h>
#include <gamecore/CoreShell.h>
#include <gameui/KuiWarnInfo.h>
#include "KuiSelserverVN.h"
#include <engine/CXmlStream.h>
#include <vn/gameui/KuiWarnInfoVN.h>
#ifdef WIN32
#include <tchar.h>
#endif

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "jni/Java_org_cocos2dx_lib_Cocos2dxHelper.h"
#endif

#include <gameui/KuiOptions.h>
#include <cstdint>

extern iCoreShell* g_pCoreShell;
extern KImageStore2 m_ImageStore;

extern  KClientCallback g_ClientCallback;
static bool g_loginScreenActionInProgress = false;

Scene* Klogin_f_VN::scene()
{
	// 'scene' is an autorelease object
	Scene* scene = Scene::create();

	// 'layer' is an autorelease object
	Klogin_f_VN* layer = Klogin_f_VN::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}


bool Klogin_f_VN::init()
{
	if (!Layer::init())
	{
		return false;
	}
	g_loginScreenActionInProgress = false;
	_one = false;

	// Offline build skips KUpdateLayerVN::init(), so initialize language/font
	// fallbacks here instead of passing an empty font path to Cocos.
	language_mobile = "string_vn.xml";
	language_Btn = "btn_string_vn.xml";
	if (_language_FontPath.empty())
		_language_FontPath = "fonts/Roboto-Regular.ttf";
	if (_language_FontPath2.empty())
		_language_FontPath2 = "fonts/RobotoCondensed-Regular.ttf";
	if (m_SDcardDirPath.empty())
		m_SDcardDirPath = FileUtils::getInstance()->getWritablePath();

#ifdef WIN32
	TCHAR szExePath[MAX_PATH + 1] = { 0 };
	KPIGetExePath(szExePath, MAX_PATH); //程序运行的目录
	const char log_directory[] = "client_log";
	const size_t log_threshold = 512 * 1024;

	TCHAR szLogDir[MAX_PATH + 1] = { 0 };
	_tcscpy(szLogDir, szExePath);
	_tcscat(szLogDir, log_directory);
	//_tcscat(szLogDir, "\\");
	//_tcscat(szLogDir, nParmName);

	::CreateDirectory(szLogDir, NULL);

	if (g_LogFile.Initialize(szLogDir, log_threshold))
		g_LogFile.sLogProgram(TRUE, "client");

#endif

    bool isHave = false;
	//std::string m_WritablePath = FileUtils::getInstance()->getWritablePath(); //store
	//std::string m_WritablePath = ccFileUtils->getWritablePath(); //	
	//std::string m_WritablePath = m_SDcardDirPath.c_str(); //data//
	//t_sprintf(m_WritablePath,"%s",m_SDcardDirPath.c_str());
	std::string m_WritablePath = m_SDcardDirPath.c_str(); //data//
    //m_WritablePath +="music/Music001.mp3";
    int  n = GetRandomNumber(1, 3);
    switch (n) {
        case 1: {
            m_WritablePath += "/Music/Music001.mp3";
            isHave = true;
        }
            break;
        case 2: {
            isHave = true;
            m_WritablePath += "/Music/Music002.mp3";
        }
            break;
        case 3:
        {
            isHave = true;
            m_WritablePath += "/Music/Music003.mp3";
        }
            break;
        default:
            break;
    }
    if (isHave && __pSound)
    {
        //__pSound->playBackgroundMusic(m_WritablePath.c_str(), false);
		if (FileUtils::getInstance()->isFileExist(m_WritablePath)) {
			__pSound->playBackgroundMusic(m_WritablePath.c_str(), false);
			CCLOG("PlayMusic:2 dang phat nhac tu %s", m_WritablePath.c_str());
		} else {
			CCLOG("PlayMusic:2 tep k ton tai: %s", m_WritablePath.c_str());
		}
    }
	
    //SoundManager::GetInstance()->MyPlaySound("/music/music003.mp3");
    //AudioEngine::play2d(m_WritablePath.c_str(), false);
    //experimental::AudioPlayer::play2d();
    // AudioEngine::preload();

	m_sprCount = 0;
	nTimeCount = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	pMenu = NULL;
	m_AccPadIsOpen = false;

	m_bIsPlayerInGame = false;
	mainlayer = NULL;
	Animate* animate = NULL;
	setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(Touch::DispatchMode::ONE_BY_ONE); //禁止多点触摸

	char nSprName[128] = { 0 };
	int nFrams = 0;
	MenuItemImage* pCancelItem = NULL;
	MenuItemImage* pLoginItem = NULL;
	MenuItemImage* pGameConfigItem = NULL;
	MenuItemImage* pOpenRepItem = NULL;
	if (!nIsGaldInit)
	{
		CCLOG("Klogin_f_VN dang khoi tao.");
		g_pCoreShell = CoreGetShell();
		if (g_pCoreShell)
		{
			CCLOG("Klogin_f_VN Kh?i t?o CoreShell thành c?ng.");
			g_pCoreShell->SetRepresentAreaSize(visibleSize.width, visibleSize.height);
			g_pCoreShell->SetCallDataChangedNofify(&g_ClientCallback);
			nIsGaldInit = true; //是否已经初始化过了．．．．
		}
		else
		{
			MessageBox("CoreGetShell trả về NULL chưa khởi tạo vui lòng báo BQT !","Thong Bao");
		}
	}

		
	//	else
	//		timerStart.Passed(1);

#ifndef WIN32
	/*dataChecksum nappInfo;
	char nstrps[64] = { 0 }, destStr[128];
	ZeroMemory(destStr, sizeof(destStr));
	ZeroMemory(nstrps, sizeof(nstrps));
	nappInfo.SimplyDecrypt(nstrps, APP_STRINFO_1);
	strcat(destStr, nstrps);
	ZeroMemory(nstrps, sizeof(nstrps));
	nappInfo.SimplyDecrypt(nstrps, APP_STRINFO_2);
	strcat(destStr, nstrps);
	if (g_StrCmp(m_MobileKey.c_str(), destStr))
		nisgetinfo = true;
	else
		nisgetinfo = false;*/
	nisgetinfo = true;
#else
	nisgetinfo = true;
#endif

	t_sprintf(nSprName, "%s", "\\ui\\btn_start\\btn_start.spr"); //"\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);

	mainlayer = Layer::create();
	Texture2D* Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_UTF2GBK);
	if (Login)
	{
		char nSprFilePath[64] = { 0 };
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);//这个市用来标记缓存的 不需要转换编码
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		Texture2D* pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		Texture2D* pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		Texture2D* pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		if (pNormalTexture)
		{
			pLoginItem = MenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture ? pSelectedTexture : pNormalTexture,
				pDisabledTexture ? pDisabledTexture : pNormalTexture,
				this,
				menu_selector(Klogin_f_VN::mianLoginCallback));
			if (pLoginItem)
				pLoginItem->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y + 280));
		}
	}
	//系统选项
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\btn_start\\btn_setting.spr");
	g_StrLower(nSprName);
	Texture2D* GameConfig = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_UTF2GBK);
	if (GameConfig)
	{
		char nSprFilePath[64] = { 0 };
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		Texture2D* pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		Texture2D* pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		Texture2D* pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		if (pNormalTexture)
		{
			pGameConfigItem = MenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture ? pSelectedTexture : pNormalTexture,
				pDisabledTexture ? pDisabledTexture : pNormalTexture,
				this,
				menu_selector(Klogin_f_VN::mianCancelCallback));
			if (pGameConfigItem)
				pGameConfigItem->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y + 230));
		}
	}
	//注册帐号
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\btn_start\\btn_signup.spr");
	g_StrLower(nSprName);
	Texture2D* Rep = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Rep)
	{
		char nSprFilePath[64] = { 0 };
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		Texture2D* pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		Texture2D* pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		Texture2D* pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		if (pNormalTexture)
		{
			pOpenRepItem = MenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture ? pSelectedTexture : pNormalTexture,
				pDisabledTexture ? pDisabledTexture : pNormalTexture,
				this,
				menu_selector(Klogin_f_VN::accRegCallback));
			if (pOpenRepItem)
				pOpenRepItem->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y + 120));
		}
	}
	//退出游戏
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\btn_start\\btn_signout.spr");
	g_StrLower(nSprName);
	Texture2D* Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_UTF2GBK);
	if (Cancel)
	{
		char nSprFilePath[64] = { 0 };
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		Texture2D* pNormalTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		Texture2D* pSelectedTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		Texture2D* pDisabledTexture = Director::getInstance()->getTextureCache()->isFileExist(nSprFilePath);
		if (pNormalTexture)
		{
			pCancelItem = MenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture ? pSelectedTexture : pNormalTexture,
				pDisabledTexture ? pDisabledTexture : pNormalTexture,
				this,
				menu_selector(Klogin_f_VN::mExit));
			if (pCancelItem)
				pCancelItem->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y + 400));
		}
	}


	pMenu = MenuVN::create();
	if (pMenu)
	{
		if (pLoginItem) pMenu->addChild(pLoginItem);
		if (pGameConfigItem) pMenu->addChild(pGameConfigItem);
		if (pOpenRepItem) pMenu->addChild(pOpenRepItem);
		if (pCancelItem) pMenu->addChild(pCancelItem);
		pMenu->alignItemsVertically();
		pMenu->alignItemsVerticallyWithPadding(10);
		pMenu->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y - 100));
		mainlayer->addChild(pMenu, 0);
		m_sprCount++;
		this->addChild(mainlayer, 2, m_sprCount);
	}
	if (!pMenu)
	{
		this->addChild(KuiWarnInfoVN::ccMessageBox_new("Lỗi phiên bản không tương thích vui lòng báo BQT", "", 4), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
	}
	
	
	Sprite* bgSprite = NULL;
	KIniFile loginInfo;
	char picPaht[256];
	int ImgType = 0;//0 为spr 1 为jpg
	ZeroMemory(picPaht, sizeof(picPaht));
	if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\登陆过程背景窗口.ini"))
	{
		loginInfo.GetString("Login", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login", "ImgType", 0, &ImgType);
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
				bgSprite = Sprite::create("login_bg.png");//登陆背景
		}
		else
			bgSprite = Sprite::create("login_bg.png");//登陆背景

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
		bgSprite = Sprite::create("login_bg.png");//登陆背景

	if (bgSprite)
	{
		bgSprite->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
		float winw = visibleSize.width;
		float winh = visibleSize.height;
		float spx = bgSprite->getTextureRect().getMaxX();
		float spy = bgSprite->getTextureRect().getMaxY();
		if (spx > 0.0f && spy > 0.0f)
		{
			bgSprite->setScaleX(winw / spx);
			bgSprite->setScaleY(winh / spy);
		}
		m_sprCount++;
		this->addChild(bgSprite, 0, m_sprCount);
	}
	else
	{
		auto fallbackBg = LayerColor::create(Color4B(20, 28, 38, 255));
		fallbackBg->setContentSize(visibleSize);
		this->addChild(fallbackBg, 0);
	}


	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//t_sprintf(nSprName, "%s", "\\游戏资源\\logo.spr");//fix by tuanln logo game
	t_sprintf(nSprName, "%s", "\\spr\\ui3\\logo_vn.png");
	//g_StrLower(nSprName);
	nSprInfo.nIsClear = true;  //需要
	nSprInfo.nModel = true;  //
	//Texture2D* bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_UTF2GBK);
	Texture2D* bgCur = _getinidata.getpicPath(nSprName);
	if (bgCur)
	{
		Sprite* ySprite = Sprite::createWithTexture(bgCur);
		ySprite->setScale(0.4);
		ySprite->setOpacity(200);
		ySprite->setPosition(Vec2(origin.x + visibleSize.width - ySprite->getContentSize().width / 6 - 10, ySprite->getContentSize().height / 6 + origin.y + 5));
		m_sprCount++;
		this->addChild(ySprite, 2, m_sprCount);
	}

	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr");
	//t_sprintf(nSprName, "%s", "\\游戏资源\\地图动画\\熔岩\\10160.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_UTF2GBK);
	if (bgCur)
	{
		Sprite* ySprite = Sprite::createWithTexture(bgCur);
		ySprite->setPosition(Vec2(visibleSize.width / 2 + origin.x - 100, visibleSize.height / 2 + origin.y));
		m_sprCount++;
		this->addChild(ySprite, 2, m_sprCount);
		char nySprFilePath[64] = { 0 };
		Animation* animation = Animation::create();//创建一个动画
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		for (int i = 0; i < nFrams; i++)
		{
			t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, i);
			animation->addSpriteFrameWithSprName(nySprFilePath);//往这个动画增加纹理帧
		}
		//设置动画帧的时间间隔
		animation->setDelayPerUnit(0.10f);
		//设置播放循环 一直播放 为-1
		animation->setLoops(-1);
		//设置动画结束后恢复到第一帧 setRestoreOriginalFrame
		animation->setRestoreOriginalFrame(TRUE);
		// 创建一个永远循环的动画
		animate = Animate::create(animation);
		//CCRepeatForever* forever = CCRepeatForever::create(animate);
		if (ySprite)
			ySprite->runAction(Sequence::create(animate, CallFunc::create(this, callfunc_selector(Klogin_f_VN::finish)), NULL));
	}

	char nTempChar[128];
	t_sprintf(nTempChar, "Số hiệu phiên bản: %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_PHIENBAN"));
	if (FileUtils::getInstance()->isFileExist(_language_FontPath))
	{
		Label* PhienBan = Label::createWithTTF(nTempChar, _language_FontPath, 18);
		if (PhienBan)
		{
			PhienBan->setPosition(visibleSize.width / 2, visibleSize.height - 50);
			PhienBan->enableOutline(Color4B::BLACK, 1);
			PhienBan->setColor(Color3B::GREEN);
			this->addChild(PhienBan, 1);
		}
	}


	return true;
}


void Klogin_f_VN::mianLoginCallback(CCObject* pSender)
{
	if (g_loginScreenActionInProgress)
		return;
	g_loginScreenActionInProgress = true;
	//开始检测是否配套客户端	
	KIniFile _mver;
	if (_mver.Load("\\settings\\ver\\xfsverjx.ini"))
	{
		int nCurVer = 0;
		_mver.GetInteger("CilentVer", "mobilever", 0, &nCurVer);
		if (curMobileVer == nCurVer)
		{
			_mver.Clear();
			Director::getInstance()->replaceScene(KuiSelserverVN::scene());
		}
		else
		{
			g_loginScreenActionInProgress = false;
			char nTempChar[128];
			ZeroMemory(nTempChar, sizeof(nTempChar));
		//	_mver.GetString("CilentVer", "mobileinfo", UTEXT("请下载最新app版本", 1).c_str(), nTempChar, sizeof(nTempChar));
			t_sprintf(nTempChar, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
			//ccMessageBox_new(UTEXT(nTempChar,1).c_str(),UTEXT("提示:",1).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(nTempChar, "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			_mver.Clear();
		}
	}
	else 
	{
		g_loginScreenActionInProgress = false;
		//ccMessageBox_new(UTEXT("请下载最新app版本",1).c_str(),UTEXT("提示:",1).c_str());
		char str[128] = {0};
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		//this->addChild(KuiWarnInfo::ccMessageBox_new("请下载最新app版本", "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
	}
}

void Klogin_f_VN::mianCancelCallback(CCObject* pSender)
{
	CCLayer* LayerNode = KuiOptions::create(false, this, callfuncN_selector(Klogin_f_VN::closeOptionCallback));
	this->addChild(LayerNode, ORDER_UI_DIALOD);
	//pMenu->setVisible(false);	//fix by tuanln button close option bi out game
	//mainlayer->setVisible(false);
	//setTouchEnabled(false);
}
