#include "KUpdateLayerVN.h"
#include <gamecore/KCore.h>
#include <engine/dataChecksum.h>
#include <vn/gameui/Klogin_f_VN.h>
#include <engine/CXmlStream.h>
#include <vn/gamecore/ConnectionStatus.h>

#if CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID
#include "cocos/platform/android/jni/JniHelper.h";
#include <jni.h>;
#endif

#define ERROR_TIME_OUT 30
#define ERROR_OUT_STR "127.0.0.1:8011"

extern KImageStore2 m_ImageStore;

bool  KUpdateLayerVN::init()
{
	if (!Layer::init())
	{
		return false;
	}

	__pSound = SimpleAudioEngine::getInstance();
    ccFileUtils = FileUtils::getInstance();
    m_downloadDir = ccFileUtils->getWritablePath();
    //ios
    #if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        m_SDcardDirPath = m_WritablePath = m_downloadDir ;
        
    #elif (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
        //android
        JNIEnv* env = cocos2d::JniHelper::getEnv();
        jclass clazz = env->FindClass("org/cocos2dx/cpp/AppActivity");
        jmethodID methodID = env->GetStaticMethodID(clazz, "getStoragePath", "()Ljava/lang/String;");
        jstring jstr = (jstring)env->CallStaticObjectMethod(clazz, methodID);
        const char* str = env->GetStringUTFChars(jstr, nullptr);
        std::string g_storagePath;
        g_storagePath = std::string(str) + '/';
        //CCLOG("g_storagePath: %s", g_storagePath.c_str());
        env->ReleaseStringUTFChars(jstr, str);
        m_SDcardDirPath = m_WritablePath = m_downloadDir = g_storagePath;
    #endif
	//CCLOG("m_SDcardDirPath: %s", m_SDcardDirPath.c_str());
    //MessageBox(m_SDcardDirPath.c_str(), "Duong dan file download");
    ///data/data/com.konis.jx1m.cocos.mobile
	GLProgramState::getOrCreateWithGLProgramName(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_hue", 0); //色调 
	GLProgramState::getOrCreateWithGLProgramName(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_contrast", 0); //对比度 0.005

	GLProgramState::getOrCreateWithGLProgramName(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_saturation", 1.15); //饱和度 1.15
	GLProgramState::getOrCreateWithGLProgramName(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_brightness", 1.00);//亮度 1.25

	GLProgramState::getOrCreateWithGLProgramName(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_sharpen", 0.005);//锝化 0.005


	__FontSize = 14;

	_clientRunVer = GAME_RUN_MOBILE;

	_clientlanguage = LANGUAGE_KIND_VN;

	//__sound_model = SOUND_MODEL_FMOD;
	__sound_model = SOUND_MODEL_NOR;	//fix by tuanln am thanh skill
	//客户端和朝务器端匹酝的版本坷
	//curMobileVer = 40;

	//客户 54354350
	curMobileKey = 54354353;
	//54354353
	KIniFile accinfo;
	if (accinfo.Load(ACC_FILE_PATH))
	{
		accinfo.GetInteger("gameset", "showmodel", 0, &_ui_store_model);
		accinfo.Clear();
	}
	else
		_ui_store_model = UI_STORE_TYPE_OLD;//储存面板ui类型


	if (_clientlanguage == LANGUAGE_KIND_CN)
	{
		language_mobile = "string_cn.xml";
		language_Btn = "btn_string_cn.xml";
		_language_FontPath = "fonts/yahei_gb2312.ttf";
		_language_FontPath2 = "fonts/yahei_gb2312.ttf";
	}
	else
	{
		language_mobile = "string_vn.xml";
		language_Btn = "btn_string_vn.xml";
		//_language_FontPath = "fonts/arial.ttf"; //"fonts/vnavanb.ttf";
        _language_FontPath = "fonts/Roboto-Regular.ttf"; //"fonts/vnavanb.ttf";
        _language_FontPath2 = "fonts/RobotoCondensed-Regular.ttf"; //"fonts/vnavanb.ttf";
	}
    

	size_t pos = 0;
#ifdef WIN32
	pos = m_downloadDir.find_last_of("\\");
	if (pos == std::string::npos)
		pos = m_downloadDir.find_last_of("/");
#else
	pos = m_downloadDir.find_last_of("/");
#endif
	m_SDcardDirPathNoLine = m_downloadDir.substr(0, pos);

#ifndef WIN32
#if (CC_TARGET_PLATFORM != CC_PLATFORM_IOS)
	//m_MobileKey = getCurAppInfo_m();//getappstrInfo(); //Son note tuanln da check okay
#endif
#endif

	m_downloadDir += "data";

	initDownloadDir();

	creatDownloadDir("ogg");
	creatDownloadDir("ogg/music");
	creatDownloadDir("ogg/sound");
	creatDownloadDir("ogg/sound/skill");

	creatDownloadDir("jx50ai/autoset");
	creatDownloadDir("auto/autoset");

	creatDownloadDir("music");
	creatDownloadDir("sound");
	creatDownloadDir("UserData");

	m_bIsClientConnecting = false;
	nCurpFileName = "";
	writelen = 0;

	m_nAllLoadResources = 1000;
	m_nLoadedResources = 0;
	m_fProgressIndex = 0.0;
	m_nLoadedFinish = false;

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();


	copyData("package.ini");
	//copyData("update.pak");
	++m_nLoadedResources;
	std::string fielDir;

	fielDir = "data/package.ini";
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
	fielDir = "\\data\\package.ini";
#endif


	float winw = visibleSize.width;
	float winh = visibleSize.height;

#ifndef	CC_PLATFORM_WIN32

	//this->addChild(KuiWarnInfo::ccMessageBox_new((char *)getNativePath().c_str()), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
	Director::getInstance()->setClearColor(Color4F(0.0f, 0.0f, 0.0f, 0.0f));
	videoPlayer = cocos2d::ui::VideoPlayer::create();
	if (videoPlayer)
	{

		videoPlayer->setPosition(Point(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
		videoPlayer->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
		videoPlayer->setContentSize(Size(visibleSize.width, visibleSize.height - origin.y - 80));//-origin.y-50
		this->addChild(videoPlayer);

		videoPlayer->setOrderOnTop(false);
		videoPlayer->setLooping(true);
		videoPlayer->setFileName("OpenCG.mp4");
        //videoPlayer->setFileName("OpenCG_vn.mp4"); //fix by tuanln https://cloudconvert.com/avi-to-mp4 // https://online-video-cutter.com/vi/
		videoPlayer->setMediaVolume(50);
		videoPlayer->play();
		videoPlayer->addEventListener(CC_CALLBACK_2(KUpdateLayerVN::videoEventCallback, this));

		MenuItemFont* xuanItem_ti = MenuItemFont::create(CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(), CLIENT_UI_MUSIC_O), this, menu_selector(KUpdateLayerVN::menuTanCallback));
		CCSize _ITenSize = xuanItem_ti->getTextSize();
		xuanItem_ti->setFontSizeObj(20);
		xuanItem_ti->setPositionX(0);
		xuanItem_ti->setCustomTag(1);
        xuanItem_ti->setFontName(_language_FontPath.c_str());

		operatio_Menu = CCMenu::create(xuanItem_ti, NULL);
		operatio_Menu->setAnchorPoint(ccp(0, 0));
		operatio_Menu->setContentSize(_ITenSize);
		operatio_Menu->setPosition(Point(visibleSize.width - _ITenSize.width, visibleSize.height - 20));
		//this->addChild(operatio_Menu); //tuanln note
	}
	/*
		dataChecksum nappInfo;
		char nstrps[64] = { 0 }, destStr[128];
		ZeroMemory(destStr, sizeof(destStr));
		ZeroMemory(nstrps, sizeof(nstrps));
		nappInfo.SimplyDecrypt(nstrps, APP_STRINFO_1);
		strcat(destStr, nstrps);
		ZeroMemory(nstrps, sizeof(nstrps));
		nappInfo.SimplyDecrypt(nstrps, APP_STRINFO_2);
		strcat(destStr, nstrps);
		if  (g_StrCmp(m_MobileKey.c_str(), destStr))
			nisgetinfo = true;
		else
			nisgetinfo = false;
	*/
	nisgetinfo = true;


#else
	Sprite* sprite = Sprite::create("longin_bg.png");
	float spx = sprite->getTextureRect().getMaxX();
	float spy = sprite->getTextureRect().getMaxY();
	sprite->setScaleX(winw / spx);
	sprite->setScaleY(winh / spy);
	sprite->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
	this->addChild(sprite, 0);
	nisgetinfo = true;
#endif

#ifdef WIN32
	char nTempInfo[256];
	t_sprintf(nTempInfo, "%s", getNativePath().c_str());
	std::string verInfo = "";
	if (strstr(nTempInfo, "win"))
	{//win
		verInfo = "client:win32";
	}
	else if (strstr(nTempInfo, "x86"))
	{//模拟器
		verInfo = "client:x86";
	}
	else if (strstr(nTempInfo, "arm64"))
	{//android or IOS 64bit
		verInfo = "client:arm64";
	}
	else
	{//android or IOS 32bit
		verInfo = "client:armeabi";
	}
	t_sprintf(nTempInfo, "%s sdk:%d", verInfo.c_str(), getSDKVersion_());
	auto m_appLibPathLabel = Label::createWithTTF(nTempInfo, _language_FontPath, 14);
	//m_appLibPathLabel->enableOutline(Color4B::BLACK, 1);
	m_appLibPathLabel->setPosition(Vec2(origin.x + m_appLibPathLabel->getContentSize().width / 2 + 100, visibleSize.height/* - 20*/ + origin.y));
	//this->addChild(m_appLibPathLabel, 2);
	Director::getInstance()->setNotificationNode(m_appLibPathLabel);
#endif

	if (!_clientNoNetWork)
	{
		char nTempstr[128];
		t_sprintf(nTempstr, "%s", fielDir.c_str());
		//CCLOG("_clientNoNetWork: %s",nTempstr);
		char donwPath[64] = { 0 }, nTempPaht[128];
		dataChecksum nurlMask;
        //MessageBox(donwPath, "Thong bao");
		ZeroMemory(donwPath, sizeof(donwPath));
		ZeroMemory(nTempPaht, sizeof(nTempPaht));
		KIniFile dwmask;
		if (dwmask.Load(nTempstr))
		{//尝米 有坯能出现路径问题 导致downPtr为NULL
			dwmask.GetString("Package", "down", "", downUrlmask, sizeof(downUrlmask));
			dwmask.Clear();
		}
		else
			t_sprintf(downUrlmask, "%s", ERROR_OUT_STR);

        //KONIS ENCRYPTED===============================
        // dataChecksum nurlMask;
        // char donwPath[64] = {0}, nTempPath[128];
        // ZeroMemory(donwPath, sizeof(donwPath));
        // ZeroMemory(nTempPath, sizeof(nTempPath));
        // nurlMask.SimplyDecrypt(donwPath, downUrlmask);
        // sprintf(nTempPath, "http://%s/", donwPath);
        //KONIS ENCRYPTED===============================

        //luu y khi doi ip
        //KONIS ENCRYPTED===============================
         char nTempPath[128];
         ZeroMemory(nTempPath, sizeof(nTempPath));
         nurlMask.SimplyDecrypt(donwPath, downUrlmask);
         sprintf(nTempPath, "http://%s/", donwPath);
        //KONIS ENCRYPTED===============================


//        //HTTPS KONIS NOT ENCRYPTED===============================
       // char nTempPath[128];
       // ZeroMemory(nTempPath, sizeof(nTempPath));
       // sprintf(nTempPath, "https://%s/", downUrlmask);
//        //HTTPS KONIS NOT ENCRYPTED===============================

/*        //HTTP KONIS NOT ENCRYPTED===============================
         char nTempPath[128];
         ZeroMemory(nTempPath, sizeof(nTempPath));
         sprintf(nTempPath, "http://%s/", downUrlmask);
        //HTTP KONIS NOT ENCRYPTED===============================
*/
//		t_sprintf(donwPath, "%s", downUrlmask);
//		t_sprintf(nTempPath, "http://%s/", donwPath);
		downPtr = downloadFile::GetInst(nTempPath, m_WritablePath);
		startload();
	}

	//m_label = LabelTTF::create("tessttt", _language_FontPath,18);
	//m_label->setAnchorPoint(ccp(1,0.5));
	//m_label->setPosition(ccp(465,20));
	//this->addChild(m_label,2);

	m_ImageStore.Init();
	++m_nLoadedResources;
	//m_fWaitTime = 0;
	m_pLabelLoading = LabelTTF::create(CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(), "CLIENT_UI_LOADING_15"), _language_FontPath, 16);//tuanln note
	m_pLabelPercent = LabelTTF::create("0%", _language_FontPath, 16);
	m_pLabelLoading->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 30));
	m_pLabelPercent->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 50));
	this->addChild(m_pLabelLoading, 2);
	this->addChild(m_pLabelPercent, 2);

	mLabel = Label::createWithTTF("", _language_FontPath, 14);
	mLabel->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 60));
	this->addChild(mLabel, 2);

	m_pLoadBarStart = Sprite::create(/*"loading_di.png"*/"vn/updateStart.png"); //背景
	m_pLoadBarStart->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 68));	//fix by tuanln mac dinh 50 thanh progressbar khi update pak moi
	float sx = m_pLoadBarStart->getTextureRect().getMaxX();
	//float sy  = m_pLoadBarStart->getTextureRect().getMaxY();
	m_pLoadBarStart->setScaleX(winw / sx);
	this->addChild(m_pLoadBarStart, 2);

	Sprite* m_pLoadEndSpr = Sprite::create(/*"loading_dijindutiao.png"*/"vn/updateEnd.png");
	sx = m_pLoadEndSpr->getTextureRect().getMaxX();
	m_pLoadEndSpr->setScaleX(winw / sx);

	m_pLoadBarEnd = CCProgressTimer::create(m_pLoadEndSpr);
	m_pLoadBarEnd->setPercentage(1.0f);
	m_pLoadBarEnd->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 68)); //fix by tuanln mac dinh 50 thanh progressbar khi update pak moi
	m_pLoadBarEnd->setType(kCCProgressTimerTypeBar);
	m_pLoadBarEnd->setBarChangeRate(ccp(1, 0));
	m_pLoadBarEnd->setMidpoint(ccp(0, 0));
	m_pLoadBarEnd->setScaleX(winw / sx);
	this->addChild(m_pLoadBarEnd, 2);

	this->scheduleUpdate();

	//SoundManager::GetInstance()->LoadSoundList("ogg/sound.lst");

	std::string verStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_PHIENBAN");
	curMobileVer = atoi(verStr.c_str());	

	char nTempChar[128];
	t_sprintf(nTempChar, "Số hiệu phiên bản: %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_PHIENBAN"));
	Label *PhienBan = Label::createWithTTF(nTempChar , _language_FontPath, 18);
	PhienBan->setPosition(visibleSize.width / 2,  visibleSize.height - 50);
	PhienBan->enableOutline(Color4B::BLACK,1);
	PhienBan->setColor(Color3B::GREEN);
	this->addChild(PhienBan,1);


	return true;
}
#include <gameui/DeviceInfo.h>
#include <vn/gameui/KuiWarnInfoVN.h>
void KUpdateLayerVN::loadSuccess()
{
	int osVersion = DeviceInfo::getOSVersion();
	 char nTempChar[128];
    #if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
        //if (osVersion < 28) // Chỉ chạy trên anroid 10 trở lên 29
		if (osVersion < 25) // Chỉ chạy trên anroid 7.1 trở lên 25
        {
			t_sprintf(nTempChar, "Bạn cần cập nhật Thiết bị của bạn lên phiên bản Android 7.1 mới có thể vào game !");
			this->addChild(KuiWarnInfoVN::ccMessageBox_new(nTempChar, "", 4), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		}
		else
        {
			if (checkGameVersion())
			{
				// Nếu đạt yêu cầu phiên bản, vào game
				UiSoundLoadSetting();
				CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
			}
        }
    #elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        // Nếu đạt yêu cầu phiên bản, vào game
			if (checkGameVersion())
			{
				// Nếu đạt yêu cầu phiên bản, vào game
				UiSoundLoadSetting();
				CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
			}
    #endif
}

bool KUpdateLayerVN::checkGameVersion()
{
    KIniFile _mver;
    if (_mver.Load("\\settings\\ver\\xfsverjx.ini")) 
    {
        int curMobileVer = 0;
        _mver.GetInteger("CilentVer", "mobilever", 0, &curMobileVer);
		
		std::string verStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_PHIENBAN");

		int nCurVer = atoi(verStr.c_str()); // chuyển sang số nguyên

        if (curMobileVer == nCurVer)
        {
            _mver.Clear();
            return true; // Phiên bản hợp lệ
        }
        else
        {
            char nTempChar[128] = {0};
            t_sprintf(nTempChar, "Đã có phiên bản mới, vui lòng nâng cấp lên phiên bản: %d", curMobileVer);
            this->addChild(KuiWarnInfo::ccMessageBox_new(nTempChar, "", 4), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            _mver.Clear();
            return false; // Sai phiên bản
        }
    }
    else
    {
        char str[128] = {0};
        t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        return false;
    }
}
