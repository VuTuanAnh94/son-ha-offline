#include "KUpdateLayer.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "../gamecore/CoreShell.h"
#include "KgameWorld.h"
#include "../engine/KGbktoUtf8.h"
#include "../gameui/Klogin.h"
#include "../gameui/Klogin_f.h"
#include "../gameui/KuiInPutIp.h"
#include "../engine/dataChecksum.h"
#include "../gameui/KuiWarnInfo.h"
#include "../gameui/UiSoundSetting.h"
//#include "../../gameui/StrokeLabel.h"
#include "../manager/SoundManager.h"
#include "vn/gameui/UiglobaldataVN.h"
#include <stdio.h>
#include <string.h>

#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "jni/Java_org_cocos2dx_lib_Cocos2dxHelper.h"
#include <jni.h>
#endif

#include <memory.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>

#endif
#ifdef WIN32
#include <process.h>
#endif
iCoreShell *g_pCoreShell = NULL;
extern KImageStore2 m_ImageStore;
//extern KPakList * g_pPakList;
#define ERROR_TIME_OUT 30
#define ERROR_OUT_STR "192.168.1.106:8011"// "CC0h00WA0_S0VBZfDpBXFLQAcNJohHWD"
#define PAKLIST_FILE  "data/paklist.ini"

KUpdateLayer::KUpdateLayer()
{
    nDownState = STATE_NONE_UP;
    downPtr = 0;
    isOpenDown = true;
    errorLoop = 0;
    nPakCount = 0;
    pakDownCount = 0;
    nPakNumTitle = 0;
    nPakNumCurTitle = 0;
    //pakreload    = 0;
    m_WritablePath = "";
    pListData = 0;
    isHaveClient = false;
    m_IsInPutIpPadIsOpen = false;
    ZeroMemory(downUrlmask, sizeof(downUrlmask));
    isOver = false;
#ifndef CC_PLATFORM_WIN32
    videoPlayer = nullptr;
#endif
    mLabel = NULL;
}

KUpdateLayer::~KUpdateLayer() {
    if (downPtr)
        downPtr->release();
    if (pListData) {
        free(pListData);
        pListData = NULL;
    }
    isOver = false;
    m_IsInPutIpPadIsOpen = false;
}


bool KUpdateLayer::init() {
    
    if (!Layer::init()) {
        return false;
    }
    __pSound = SimpleAudioEngine::getInstance();
    ccFileUtils = FileUtils::getInstance();
    m_downloadDir = ccFileUtils->getWritablePath();
    
    m_SDcardDirPath = m_WritablePath = m_downloadDir;
    
    //ccLanguageType currentLanguageType = CCApplication::sharedApplication()->getCurrentLanguage();
    //switch (currentLanguageType)
    //{
    //	case kLanguageEnglish:
    //	{
    //		language_mobile = "string_vn";
    //		//_clientlanguage = 2;
    //	}
    //	break;
    //	case kLanguageChinese:
    //	{
    //		language_mobile = "string_cn";
    //		//_clientlanguage = 1;
    //	}
    //	break;
    //	default:
    //	{
    //		language_mobile = "string_cn";
    //		//_clientlanguage = 1;
    //	}
    //	break;
    //      }
    
    /*u_hue ： 色调H， 范围[0 ~1]， 默认0
     u_contrast ： 对比度[0 ~2]， 默认0
     u_saturation ： 饱和度[0 ~2], 默认1
     u_brightness ： 亮度[0 ~2], 默认1
     */
    GLProgramState::getOrCreateWithGLProgramName(
                                                 GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_hue",
                                                                                                                        0); //色调
    GLProgramState::getOrCreateWithGLProgramName(
                                                 GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_contrast",
                                                                                                                        1.25); //对比度 0.005
    
    GLProgramState::getOrCreateWithGLProgramName(
                                                 GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_saturation",
                                                                                                                        1.45); //饱和度 1.15
    GLProgramState::getOrCreateWithGLProgramName(
                                                 GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_brightness",
                                                                                                                        1.15);//亮度 1.25
    
    GLProgramState::getOrCreateWithGLProgramName(
                                                 GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_sharpen",
                                                                                                                        0.65);//锐化 0.005
    
    
    __FontSize = 14;
    
    _clientRunVer = GAME_RUN_MOBILE;
    
    _clientlanguage = LANGUAGE_KIND_VN;
    
    //__sound_model = SOUND_MODEL_FMOD;
    __sound_model = SOUND_MODEL_NOR;    //fix by tuanln am thanh skill
    //客户端和服务器端匹配的版本号
    //curMobileVer = 40;
	
    //客户 54354350
    curMobileKey = 54354353;
    //54354353
    KIniFile accinfo;
    if (accinfo.Load(ACC_FILE_PATH)) {
        accinfo.GetInteger("gameset", "showmodel", 0, &_ui_store_model);
        accinfo.Clear();
    } else
        _ui_store_model = UI_STORE_TYPE_OLD;//储存面板ui类型
    
    
    if (_clientlanguage == LANGUAGE_KIND_CN) {
        language_mobile = "string_cn.xml";
        language_Btn = "btn_string_cn.xml";
        _language_FontPath = "fonts/yahei_gb2312.ttf";
        _language_FontPath2 = "fonts/yahei_gb2312.ttf";
    } else {
        language_mobile = "string_vn.xml";
        language_Btn = "btn_string_vn.xml";
        //_language_FontPath = "fonts/arial.ttf"; //"fonts/vnavanb.ttf";
        _language_FontPath = "fonts/Roboto-Regular.ttf"; //"fonts/vnavanb.ttf";
        _language_FontPath2 = "fonts/RobotoCondensed-Regular.ttf"; //"fonts/vnavanb.ttf";
		
    }
    
    size_t pos = 0;
#ifdef WIN32
    pos = m_downloadDir.find_last_of("\\");
    if  (pos==std::string::npos)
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
    nPakNumTitle = 0;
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
    
#ifndef    CC_PLATFORM_WIN32
    
    //this->addChild(KuiWarnInfo::ccMessageBox_new((char *)getNativePath().c_str()), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
    Director::getInstance()->setClearColor(Color4F(0.0f, 0.0f, 0.0f, 0.0f));
    videoPlayer = cocos2d::ui::VideoPlayer::create();
    if (videoPlayer) {
        
        videoPlayer->setPosition(
                                 Point(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
        videoPlayer->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
        videoPlayer->setContentSize(
                                    Size(visibleSize.width, visibleSize.height - origin.y - 80));//-origin.y-50
        this->addChild(videoPlayer);
        
        videoPlayer->setOrderOnTop(false);
        videoPlayer->setLooping(true);
        videoPlayer->setFileName("OpenCG.mp4");
        videoPlayer->setMediaVolume(50);
        videoPlayer->play();
        videoPlayer->addEventListener(CC_CALLBACK_2(KUpdateLayer::videoEventCallback, this));
        
        MenuItemFont *xuanItem_ti = MenuItemFont::create(CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(), CLIENT_UI_MUSIC_O), this, menu_selector(KUpdateLayer::menuTanCallback));
        CCSize _ITenSize = xuanItem_ti->getTextSize();
        xuanItem_ti->setFontSizeObj(14);
        xuanItem_ti->setPositionX(0);
        xuanItem_ti->setCustomTag(1);
        
        operatio_Menu = CCMenu::create(xuanItem_ti, NULL);
        operatio_Menu->setAnchorPoint(ccp(0, 0));
        operatio_Menu->setContentSize(_ITenSize);
        operatio_Menu->setPosition(
                                   Point(visibleSize.width - _ITenSize.width, visibleSize.height - 20));
        this->addChild(operatio_Menu);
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
    CCSprite* sprite = CCSprite::create("login_bg.png");
    float spx = sprite->getTextureRect().getMaxX();
    float spy = sprite->getTextureRect().getMaxY();
    sprite->setScaleX(winw / spx);
    sprite->setScaleY(winh / spy);
    sprite->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));
    this->addChild(sprite, 0);
    nisgetinfo = true;
#endif
    
    /*
     char nTemStr[128],info[128],str[128];
     t_sprintf(str,"ת������");
     #ifdef WIN32
     t_sprintf(nTemStr,str);
     #else
     t_sprintf(nTemStr,U2G(str).c_str());
     #endif
     sprintf(info,"%08X len:%d",g_FileName2Id(nTemStr),strlen(nTemStr));
     auto m_pLabelLoading_1 = Label::createWithTTF(info,
     , 32);
     m_pLabelLoading_1->setPosition(Vec2(m_pLabelLoading_1->getContentSize().width+20, winsize.height/2));
     this->addChild(m_pLabelLoading_1,2);
     */
#ifdef WIN32
    char nTempInfo[256];
    t_sprintf(nTempInfo, "%s", getNativePath().c_str());
    std::string verInfo = "";
    if (strstr(nTempInfo,"win"))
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
    m_appLibPathLabel->setPosition(Vec2(origin.x+m_appLibPathLabel->getContentSize().width/2+100, visibleSize.height/* - 20*/+origin.y));
    //this->addChild(m_appLibPathLabel, 2);
    Director::getInstance()->setNotificationNode(m_appLibPathLabel);
#endif
    
    if (!_clientNoNetWork) {
        char nTempstr[128];
        t_sprintf(nTempstr, "%s", fielDir.c_str());
		//CCLOG("_clientNoNetWork: %s",nTempstr);
        char donwPath[64] = {0}, nTempPaht[128];
        dataChecksum nurlMask;
        ZeroMemory(donwPath, sizeof(donwPath));
        ZeroMemory(nTempPaht, sizeof(nTempPaht));
        KIniFile dwmask;
        if (dwmask.Load(nTempstr)) {//小米 有可能出现路径问题 导致downPtr为NULL
            dwmask.GetString("Package", "down", "", downUrlmask, sizeof(downUrlmask));
            dwmask.Clear();
        } else
            t_sprintf(downUrlmask, "%s", ERROR_OUT_STR);
        
        t_sprintf(donwPath, "%s", downUrlmask);
        //nurlMask.SimplyDecrypt(donwPath, downUrlmask);
        
        t_sprintf(nTempPaht, "http://%s/", donwPath);
        
        //#ifdef WIN32
        //				MessageBox(nTempPaht, "test");
        //#endif
        downPtr = downloadFile::GetInst(nTempPaht, m_WritablePath);
        startload();
    }
    
    m_label = LabelTTF::create("", _language_FontPath, 18);
    m_label->setAnchorPoint(ccp(1, 0.5));
    m_label->setPosition(ccp(465, 20));
    this->addChild(m_label, 2);
    
    m_ImageStore.Init();
    ++m_nLoadedResources;
    
    //m_fWaitTime = 0;
    m_pLabelLoading = LabelTTF::create(CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(), "CLIENT_UI_WARNING_5"), _language_FontPath, 16); //fix by tuanln
    m_pLabelPercent = LabelTTF::create("0%", _language_FontPath, 16);
    m_pLabelLoading->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 10));
    m_pLabelPercent->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 30));
    this->addChild(m_pLabelLoading, 2);
    this->addChild(m_pLabelPercent, 2);
    
    mLabel = Label::createWithTTF("", _language_FontPath, 14);
    mLabel->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 60));
    this->addChild(mLabel, 2);
    
    m_pLoadBarStart = Sprite::create(/*"loading_di.png"*/"loadingStart.png"); //背景
    m_pLoadBarStart->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 50));
    float sx = m_pLoadBarStart->getTextureRect().getMaxX();
    //float sy  = m_pLoadBarStart->getTextureRect().getMaxY();
    m_pLoadBarStart->setScaleY(4.0f);
    m_pLoadBarStart->setScaleX(winw / sx);
    this->addChild(m_pLoadBarStart, 2);
    
    CCSprite *m_pLoadEndSpr = CCSprite::create(/*"loading_dijindutiao.png"*/"loadingEnd.png");
    sx = m_pLoadEndSpr->getTextureRect().getMaxX();
    m_pLoadEndSpr->setScaleX(winw / sx);
    
    m_pLoadBarEnd = CCProgressTimer::create(m_pLoadEndSpr);
    m_pLoadBarEnd->setPercentage(1.0f);
    m_pLoadBarEnd->setPosition(ccp(visibleSize.width / 2 + origin.x, origin.y + 50));
    m_pLoadBarEnd->setType(kCCProgressTimerTypeBar);
    m_pLoadBarEnd->setBarChangeRate(ccp(1, 0));
    m_pLoadBarEnd->setMidpoint(ccp(0, 0));
    m_pLoadBarEnd->setScaleX(winw / sx);
    m_pLoadBarEnd->setScaleY(4.0f);
    this->addChild(m_pLoadBarEnd, 2);
    
    this->scheduleUpdate();
    
    //SoundManager::GetInstance()->LoadSoundList("ogg/sound.lst");
    
	std::string verStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_PHIENBAN");
	curMobileVer = atoi(verStr.c_str());		
	
    return true;
}

void KUpdateLayer::menuTanCallback(CCObject *pSender) {
    if (!pSender) return;
    
#ifndef CC_PLATFORM_WIN32
    MenuItemFont *nCurMenuTtem = (MenuItemFont *) pSender;
    
    if (nCurMenuTtem) {
        switch (nCurMenuTtem->getCustomTag()) {
            case 1: {
                if (videoPlayer)
                    videoPlayer->setMediaVolume(0);
                
                nCurMenuTtem->setCustomTag(0);
                nCurMenuTtem->setNewString(
                                           CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                                                  CLIENT_UI_MUSIC_C));
            }
                break;
            case 0: {
                if (videoPlayer)
                    videoPlayer->setMediaVolume(50);
                nCurMenuTtem->setCustomTag(1);
                nCurMenuTtem->setNewString(
                                           CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                                                  CLIENT_UI_MUSIC_O));
            }
                break;
            default:
                break;
        }
    }
#endif
    
}

void KUpdateLayer::startInPutCallback(CCNode *pNode) {
    if (!pNode) return;
    
    if (pNode->getTag() == 2) {//??????
        m_IsInPutIpPadIsOpen = false;
        return;
    }
    
    m_IsInPutIpPadIsOpen = false;
    KIniFile dwmask;
    char nTempstr[128];
    t_sprintf(nTempstr, "%s", "data\\package_temp.ini");
    if (dwmask.Load(nTempstr)) {
        dwmask.GetString("Package", "down", "", downUrlmask, sizeof(downUrlmask));
        dwmask.Clear();
        char nTempPaht[128];
        ZeroMemory(nTempPaht, sizeof(nTempPaht));
        t_sprintf(nTempPaht, "http://%s:%d/", downUrlmask, 8080);
        downPtr = downloadFile::GetInst(nTempPaht, m_WritablePath);
        isOver = true;
        startload();
        return;
    }
    
    this->addChild(KuiWarnInfo::ccMessageBox_new("The Server Ip Error", "Error"), ORDER_UI_DIALOD,
                   OBJ_NODE_WARNING);
    //ccMessageBox_new("The Server Ip Error","Error");
}

void KUpdateLayer::creatDownloadDir(std::string nTempPath) {
    
    //??????????????????????????
    std::string m_TempDir = ccFileUtils->getWritablePath();
    m_TempDir += nTempPath; //download
    //ccMessageBox_new(m_TempDir.c_str(),"creatDownloadDir");
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
    DIR *pDir = NULL;
    pDir = opendir(m_TempDir.c_str());
    if (!pDir) {
        mkdir(m_TempDir.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);
    } else
        closedir(pDir);
#else
    if ((GetFileAttributesA(m_TempDir.c_str())) == INVALID_FILE_ATTRIBUTES)
    {
        CreateDirectoryA(m_TempDir.c_str(), 0);
    }
#endif
}

void KUpdateLayer::initDownloadDir() {
    
    //??????????????????????????
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
    DIR *pDir = NULL;
    
    pDir = opendir(m_downloadDir.c_str());
    if (!pDir) {
        mkdir(m_downloadDir.c_str(), S_IRWXU | S_IRWXG | S_IRWXO); //S_IRWXU | S_IRWXG | S_IRWXO
    }
#else
    if ((GetFileAttributesA(m_downloadDir.c_str())) == INVALID_FILE_ATTRIBUTES)
    {
        CreateDirectoryA(m_downloadDir.c_str(), 0);
    }
#endif
}

//?????
void KUpdateLayer::deleteDir(std::string dir) {
    // Remove downloaded files
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
    std::string command = "rm -r ";
    // Path may include space.
    command += "\"" + dir + "\"";
    system(command.c_str());
#else
    std::string command = "rd /s /q ";
    // Path may include space.
    command += "\"" + dir + "\"";
    system(command.c_str());
#endif
}

//???????
void KUpdateLayer::updates(CCObject *pSender) {
    // ???????????
    initDownloadDir();
}

//???????
void KUpdateLayer::reset(CCObject *pSender) {
    if ("" != m_downloadDir) {
        // ?????????
        deleteDir(m_downloadDir);
    }
    
}

//????��
void KUpdateLayer::getClientVersion(CCObject *pSender) {
    CCString *msg = CCString::createWithFormat("current client version : %s", "test");
    //CCLOG("%s",msg->getCString());
    m_label->setString(msg->getCString());
}

//??????
void KUpdateLayer::checkUpdate(CCObject *pSender) {
    
}

//??????
void KUpdateLayer::enterScene(CCObject *pSender) {
    
    /*if (nAcclient)
     {
     if (!nAcclient->FsGameServerConnectTo("192.168.100.8",56722))
     {
     m_bIsClientConnecting = true;
     nAcclient->Startup();     //??????????????????
     ccMessageBox_new("?????????????","???:");
     return;
     }
     }
     else
     return;*/
    //CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
}
//???????? ??????? ???????????


int KUpdateLayer::isFileExist(const char *pFileName) 
{
    if (!pFileName) return false;
    //strFilePathName is :/data/data/ + package name
    //std::string filePath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();
    
    std::string filePath = m_downloadDir;
    //filePath +=  "/";
    //filePath +=pFileName;
    
    char m_szEntireMapFile[256];

	std::string m_TempDir = getTempDirectory();
		
    // Đường dẫn đích (nằm trong bộ nhớ ghi được của ứng dụng)
    std::string destinationDir = m_TempDir + "Music/";
    // Tạo thư mục đích nếu chưa tồn tại
    if (!FileUtils::getInstance()->isDirectoryExist(destinationDir)) {
        if (!FileUtils::getInstance()->createDirectory(destinationDir)) {
            CCLOG("copyMusicToExternal: Failed to create directory: %s", destinationDir.c_str());
			MessageBox(destinationDir.c_str(), "create folder");
            return false;
        }
    }
	
	
#ifdef WIN32
    t_sprintf(m_szEntireMapFile,"%s%s\\%s",m_WritablePath.c_str(),"Music",pFileName);
#else
    t_sprintf(m_szEntireMapFile, "%s%s/%s", m_WritablePath.c_str(), "Music", pFileName);	//data/user/0/com.konis.jx1m.cocos.mobile/files/
	//std::string m_TempDir = ccFileUtils->getWritablePath();						 //			/storage/emulated/0/Download/com.konis.jx1m.cocos.mobile/
    //t_sprintf(m_szEntireMapFile, "%s%s/%s", m_TempDir.c_str(), "music", pFileName);
	CCLOG("downLoadAllMapmusic: check isFileExist %s", m_szEntireMapFile); 
    __replaceNmae(m_szEntireMapFile);
#endif
    FILE *fp = fopen(m_szEntireMapFile, "r");
    bool bRet = false;
    
    if (fp) {
        bRet = true;
        fclose(fp);
        fp = NULL;
    }
    
    return bRet;
}

void KUpdateLayer::copyData(const char *pFileName) {
    nCurpFileName = pFileName;
    writelen = 0;
#ifndef WIN32
    if (!ccFileUtils->isFileExist(nCurpFileName)) {
        MessageBox(nCurpFileName.c_str(), "file is Noexist!");
        return;
    }
#endif
    std::string strPath = ccFileUtils->fullPathForFilename(pFileName);
    ssize_t readlen = 0;
    unsigned char *buffer = NULL;
    buffer = ccFileUtils->getFileData(strPath.c_str(), "rb+", &readlen);
    if (!buffer) {
        MessageBox(strPath.c_str(), "copy Error");
    }
    nCurpFileName = pFileName;
    std::string destPath = m_downloadDir;
    destPath += "/";
    //destPath +=pFileName;
    destPath = ccFileUtils->fullPathFromRelativeFile(pFileName, destPath);
    
    FILE *fp = fopen(destPath.c_str(), "wb+"); //��??
    
    
    
    if (fp) {
        
        while (writelen < readlen) {//???��??
            writelen += fwrite(buffer + writelen, 1, (readlen - writelen),
                               fp);//1???1???��??dstFile?????buffer + writelen?????????��?????��
            
#ifdef WIN32
            Sleep(10);
#else
            sleep(1);
#endif
            //loadingCallBack_new(pFileName,0,writelen);
        }
        //fwrite(data,sizeof(unsigned char),len,fp);
        fclose(fp);
    } else {
        
        auto userdefaults = cocos2d::UserDefault::getInstance();
        userdefaults->deleteValueForKey("install");
    }
    
    ++m_nLoadedResources;
    
    if (buffer) {
        delete[] buffer;
        buffer = NULL;
    }
}

void KUpdateLayer::update(float delta) {
    //MessageBox("SDSDS", "DSDS");
    if (!nisgetinfo) {
        mExit(NULL);
        return;
    }
    //nDownState
    
    CCLOG("m_nLoadedResources 660: %d", m_nLoadedResources);
    //CCLOG("nPakCount: %d", nPakCount);
    if (_clientNoNetWork && !isOver) return;
    
    if (!downPtr) {
        errorLoop++;
        if (errorLoop >= ERROR_TIME_OUT) {
            errorLoop = 0;
            this->addChild(KuiWarnInfo::ccMessageBox_new(
                                                         (char *) CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(),
                                                                                                     CLIENT_UI_WARNING_1)),
                           ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        }
        return;
    }
    
    char tmp[64] = {0};
    
    if (!isHaveClient) {
        errorLoop++;
        if (errorLoop >= ERROR_TIME_OUT) {
            errorLoop = 0;
            char str[128] = {0};
            t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_TIME_OUT"].c_str()).c_str());
            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            
            //this->addChild(KuiWarnInfo::ccMessageBox_new("线程启动失败"),ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        }
        return;
    }
    
    if (nDownState == STATE_ON_NET_UP) {
        errorLoop++;
        if (errorLoop >= ERROR_TIME_OUT) {
            errorLoop = 0;
            
            this->addChild(KuiWarnInfo::ccMessageBox_new(
                                                         (char *) CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(),
                                                                                                     CLIENT_UI_WARNING_2)),
                           ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        }
        return;
    }
    
    if (nDownState == STATE_ON_URLFIEL_UP) {//网络障碍或补丁不存在
        errorLoop++;
        if (errorLoop >= ERROR_TIME_OUT) {
            errorLoop = 0;
            
            this->addChild(KuiWarnInfo::ccMessageBox_new(
                                                         (char *) CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(),
                                                                                                     CLIENT_UI_WARNING_3)),
                           ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        }
        return;
    }
    
    if (nDownState == STATE_ON_FIEL_UP) {
        errorLoop++;
        if (errorLoop >= ERROR_TIME_OUT) {
            errorLoop = 0;
            //补丁丢失
            this->addChild(KuiWarnInfo::ccMessageBox_new(
                                                         (char *) CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(),
                                                                                                     CLIENT_UI_WARNING_4)),
                           ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        }
        return;
    }
    errorLoop = 0;
    if (nDownState == STATE_LOAD_LISTDATA) {//??????????????
        KIniFile pPakList;
        char nTempStr[128];
        ZeroMemory(nTempStr, sizeof(nTempStr));
        
        t_sprintf(nTempStr, "%s", PAKLIST_FILE);
        
        if (pPakList.Load(nTempStr)) {//???????��???
            if (pListData) {
                free(pListData);
                pListData = NULL;
            }
            
            int nPakNum = 0, reload = 0, _isOpen = 0;
            pPakList.GetInteger("list", "count", 0, &nPakNum);
            CCLOG("nPakNum: %d", nPakNum);
            //pPakList.GetInteger("list","reload",0,&reload);//???????????
            
            pakDownCount = nPakNum;
            pPakList.GetInteger("list", "isopen", 1, &_isOpen);
            isOpenDown = _isOpen;
            //pakreload    = reload;
            pListData = (Kpaklistdata *) malloc(sizeof(Kpaklistdata) * nPakNum);
            
            if (pListData && nPakNum > 0) {
                Kpaklistdata *pInfo = (Kpaklistdata *) pListData;
                for (int i = 0; i < nPakNum; i++) {
                    char nKey[32];
                    t_sprintf(nKey, "pak_%d", i);
                    pPakList.GetString("list", nKey, "", pInfo->pakName, sizeof(pInfo->pakName));
                    t_sprintf(nKey, "pak_%d_r", i);
                    pPakList.GetInteger("list", nKey, 0, &pInfo->_pakreload);
                    
                    if (pInfo->_pakreload)
                        pInfo->_isbreak = false;
                    else
                        pInfo->_isbreak = true;
                    
                    pInfo++;
                }
                //???????
                nDownState = STATE_DWON_LISTDATA;
            }
            pPakList.Clear();
        }
    }
    
    if (nDownState == STATE_LOAD_PAK) {
        nDownState = STATE_LOAD_MUSIC;
        std::string fielDir;
        
        //if (_clientlanguage!=1)
        //{
        //	     fielDir = "package_vn.ini";
        //#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
        //	     fielDir = "data\\package_vn.ini";
        //#endif
        //}
        //else
        //{
        fielDir = "data/package.ini";
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
        fielDir = "data\\package.ini";
#endif
        //}
        char nTempstr[128];
        t_sprintf(nTempstr, fielDir.c_str());
        
        //MessageBox(nTempstr,"test");
        nPakCount = g_pcPakList.Open(nTempstr);
        
        CCLOG("nPakNumTitle 799: %d", nPakNumTitle);
        if (nPakCount) {
            //t_sprintf(nTempstr,"count:%d", nPakCount);
            //MessageBox(nTempstr,"test111111");
            ++m_nLoadedResources;
            nDownState = STATE_DWON_MUSIC;
        }
    }
    
    if (nDownState == STATE_FLS_UP) {
        CCLOG("m_nAllLoadResources 811: %d", m_nAllLoadResources);
        if (m_nLoadedResources < m_nAllLoadResources)
            m_nLoadedResources = m_nAllLoadResources + 1;
        
        nDownState = STATE_NONE_UP;
    }
    
    if (nCurpFileName.length() > 0) {
        if (nDownState == STATE_DWON_MUSIC)
            t_sprintf(tmp, "%d%%,%s",
                      (int) GetPercentDownload(),
                      CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                             CLIENT_UI_WARNING_5));
        else
            //t_sprintf(tmp,"%.2f%%, %s:%u", ((float)m_nLoadedResources/m_nAllLoadResources)*100, nCurpFileName.c_str(), writelen);
            t_sprintf(tmp, "%s: %d%%", CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                                              "CLIENT_UI_TOTAL_10"),(int)GetPercentDownload()); //fix by tuanln
    } else
        t_sprintf(tmp, "%s: %d%%", CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                                          "CLIENT_UI_TOTAL_10"),(int)GetPercentDownload());
    
    if (m_nLoadedFinish) {
        if (nCurpFileName.length() > 0)
            //t_sprintf(tmp,"%d%%,%s:%u",100,nCurpFileName.c_str(),writelen);
            t_sprintf(tmp, "%s: %d%%",
                      CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                             "CLIENT_UI_TOTAL_10"), 100);
        else
            t_sprintf(tmp, "%s: %d%%",
                      CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                             "CLIENT_UI_TOTAL_10"), 100);
    }
    
    if (downPtr) {
        char tmpallper[128] = {0};
        t_sprintf(tmpallper, "%s: %.0f%% | %s ",
                  CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                         "CLIENT_UI_CURENT_11"),
                  downPtr->getCurpercent(), tmp);
        m_pLabelPercent->setString(tmpallper);
        
        char mstrInfo[128];
        
        sprintf(mstrInfo, "%s %s %d/%d %s",
                CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(),
                                                       "CLIENT_UI_SIZECUR_1"),
                downPtr->getCurFileSizeInfo().c_str(), nPakNumCurTitle, nPakNumTitle, " File"); //vh by tuanln
        
        CCLOG("mstrInfo: %s", mstrInfo);//
        
        m_pLabelLoading->setString(mstrInfo);
    }
    
    m_fProgressIndex = GetPercentDownload(); //fix by tuanln
    
    if (m_nLoadedFinish) {
        m_fProgressIndex = (float) 100;
        m_pLoadBarEnd->setPercentage(m_fProgressIndex);
    } else
        m_pLoadBarEnd->setPercentage(m_fProgressIndex);
    //m_pLoadBarEnd->setPercentage(m_fProgressIndex);
    
    if (m_nLoadedResources >= m_nAllLoadResources && nDownState == STATE_NONE_UP) {
        m_nLoadedResources = 0;
        m_nLoadedFinish = true;
        loadSuccess();
        return;
    }
}

float KUpdateLayer::GetPercentDownload() {
    int fkCur = m_nLoadedResources;
    int fkTotal = 32;   //fix by tuanln tinh phan tram khi tai file
    if(fkCur > fkTotal)
        fkCur = fkTotal;
    float resutlPer = ((float) fkCur / (float) fkTotal) * 100;
    return resutlPer;
}

void KUpdateLayer::loadSuccess() {
    //Terminate(1);
    UiSoundLoadSetting();
    CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
    //CCDirector::sharedDirector()->pushScene(loginSuccessScene);
}

void KUpdateLayer::loadingCallBack(CCObject *obj) {
    ++m_nLoadedResources;
    //CCLOG("m_nLoadedResources 902: %d", m_nLoadedResources);
    char tmp[10];
    t_sprintf(tmp, "%%%d", (int) GetPercentDownload());
    m_pLabelPercent->setString(tmp);
    m_fProgressIndex = GetPercentDownload();
    m_pLoadBarEnd->setPercentage(m_fProgressIndex);
}

void KUpdateLayer::loadingCallBack_new(const char *nFileNane, int nTalSize, int nCurSize) {
    ++m_nLoadedResources;
    //CCLOG("m_nLoadedResources 913: %d", m_nLoadedResources);
    char tmp[64] = {0};
    if (nFileNane)
        t_sprintf(tmp, "%%%d,%s:%u",
                  (int) GetPercentDownload(), nFileNane,
                  nCurSize);
    else
        t_sprintf(tmp, "%%%d", (int) GetPercentDownload());
    
    m_pLabelPercent->setString(tmp);
    m_fProgressIndex = GetPercentDownload();
    m_pLoadBarEnd->setPercentage(m_fProgressIndex);
}

bool KUpdateLayer::Run() {
    if (downPtr) {
        int ndwonstate = 0;
        bool ret = false;
        //std::string nFullPath = m_WritablePath;
        //nFullPath +="";
        int isReLoad = 1;
        bool isBreak = true;
        while (true) {
            /*  if (_clientlanguage!=1)
             ret = downPtr->DownLoadFile(m_WritablePath,"data/paklist_vn.ini",isReLoad);
             else*/
            ret = downPtr->DownLoadFile(m_WritablePath, PAKLIST_FILE, isReLoad);
            isReLoad = 0;
            if (downPtr->getDownState() == STATE_NO_NET) {
                nDownState = STATE_ON_NET_UP;
                //++m_nLoadedResources;
            }
            if (downPtr->getDownState() == STATE_NO_FILE) {
                nDownState = STATE_ON_FIEL_UP;
                //++m_nLoadedResources;
            }
            if (downPtr->getDownState() == STATE_NO_URLFILE) {
                nDownState = STATE_ON_URLFIEL_UP;
                //++m_nLoadedResources;
            }
            
            if (ret) { //???????
                //  nDownState =STATE_LOAD_LISTDATA;
                //CCLOG("m_nLoadedResources 956: %d", m_nLoadedResources);
                ++m_nLoadedResources;
                break;
            }
#ifndef WIN32
            sleep(0.5); //????????��???0.5??
#else
            Sleep(500);
#endif
        }
        
        //???????music.txt
        isReLoad = 1;
        isBreak = true;
        while (true) //???????��?
        { // ??????? ?30????????? ??????????
            
            ret = downPtr->DownLoadFile(m_WritablePath, MUSICLIST_PATH,
                                        isReLoad); //??????? ???��??????
            //??????��?????????????
            isReLoad = 0;
            if (downPtr->getDownState() == STATE_NO_NET) {
                nDownState = STATE_ON_NET_UP;
                //++m_nLoadedResources;
            }
            if (downPtr->getDownState() == STATE_NO_FILE) {
                nDownState = STATE_ON_FIEL_UP;
                //++m_nLoadedResources;
            }
            if (downPtr->getDownState() == STATE_NO_URLFILE) {
                nDownState = STATE_ON_URLFIEL_UP;
                //++m_nLoadedResources;
            }
            
            if (ret) { //???????
                nDownState = STATE_LOAD_LISTDATA;
                //CCLOG("m_nLoadedResources 992: %d", m_nLoadedResources);
                ++m_nLoadedResources;
                break;
            }
#ifndef WIN32
            sleep(0.5); //????????��???0.5??
#else
            Sleep(500);
#endif
        }
        
        
        while (true) //???????��?
        { // ??????????????????????????
            if (nDownState == STATE_DWON_LISTDATA)
                break;
#ifndef WIN32
            sleep(0.5); //????????��???0.5??
#else
            Sleep(500);
#endif
        }
        
        /*if  (!isOpenDown && nDownState==STATE_DWON_LISTDATA)
         {//?????��????????
         ++m_nLoadedResources;
         nDownState = STATE_FLS_UP;
         return;
         }*/
        
        int nCurSelCount = 0;
        char strVer[128];
        Kpaklistdata *pInfo = (Kpaklistdata *) pListData;
        t_sprintf(strVer, pInfo->pakName);
        isReLoad = pInfo->_pakreload;
        isBreak = pInfo->_isbreak;
        
        CCLOG("pakDownCount: %d", pakDownCount);
        nPakNumTitle = pakDownCount;
        while (true) { // ??????? ?30????????? ?????????? foldername + "/"
            nDownState = STATE_RUN_UP;
            if (!isOpenDown && isBreak &&
                !isReLoad) {//?????��???????? ??????????????? ???????? ?????????
                CCLOG("nCurSelCount 1034: %d", nCurSelCount);
                nCurSelCount++;
                if (nCurSelCount >= pakDownCount) {
                    nDownState = STATE_LOAD_PAK;
                    break;
                } else
                    pInfo++;
                
                t_sprintf(strVer, "%s", pInfo->pakName);
                isReLoad = pInfo->_pakreload;
                isBreak = pInfo->_isbreak;
                //CCLOG("m_nLoadedResources 1043: %d", m_nLoadedResources);
                ++m_nLoadedResources;
                
                continue;
            }
            
            ret = downPtr->DownLoadFile(m_WritablePath, strVer,
                                        (bool) isReLoad); //??????? ???��??????
            if (isReLoad)
                isReLoad = 0;
            if (downPtr->getDownState() == STATE_NO_NET) {
                nDownState = STATE_ON_NET_UP;
                //++m_nLoadedResources;
            }
            if (downPtr->getDownState() == STATE_NO_FILE) {
                nDownState = STATE_ON_FIEL_UP;
                //++m_nLoadedResources;
            }
            if (downPtr->getDownState() == STATE_NO_URLFILE) {
                nDownState = STATE_ON_URLFIEL_UP;
                //++m_nLoadedResources;
            }
            
            if (ret && downPtr->getDownState() == STATE_WANCHENG_FILE) { //???????
                nCurSelCount++;
                CCLOG("nCurSelCount 1070: %d", nCurSelCount);
                nPakNumCurTitle = nCurSelCount;
                if (nCurSelCount >= pakDownCount) {
                    nDownState = STATE_LOAD_PAK;
                    break;
                } else
                    pInfo++;
                
                t_sprintf(strVer, "%s", pInfo->pakName);
                isReLoad = pInfo->_pakreload;
                //CCLOG("m_nLoadedResources 1076: %d", m_nLoadedResources);
                ++m_nLoadedResources;
                //continue;
            }
#ifndef WIN32
            sleep(0.5); //????????��???0.5??
#else
            Sleep(500);
#endif
        }
        
        //?????????????????????
        while (true) //???????��?
        { // ??????????????????????????
            if (nDownState == STATE_DWON_MUSIC)
                break;
#ifndef WIN32
            sleep(0.5); //????????��???0.5??
#else
            Sleep(500);
#endif
        }
        //??????????? ??????????
        KTabFile nLoadMusic;
        char nTempStr[128];
        int i;
        t_sprintf(nTempStr, "data/musiclist.txt");
        if (nLoadMusic.Load(nTempStr)) {
            int nListCount = nLoadMusic.GetHeight();
            char nMusicPaht[64];
            for (i = 1; i <= nListCount; i++) {
                ZeroMemory(nMusicPaht, sizeof(nMusicPaht));
                nLoadMusic.GetString(i, 1, "", nMusicPaht, sizeof(nMusicPaht));
                if (nMusicPaht[0]) {
                    if (isFileExist(nMusicPaht))
                        ++m_nLoadedResources;
                    else {
                        ++m_nLoadedResources;
                        downLoadAllMapmusic(nMusicPaht);
                    }
                }
            }
            //???????
            //nDownState=STATE_FLS_UP;
            nLoadMusic.Clear();
        } else
            nDownState = STATE_ON_FIEL_UP;
        
        char szSection[8];
        char nSoundPath[128];
        KIniFile nLoadSound;
        if (nLoadSound.Load(SOUND_SETTING_FILE)) {
            ZeroMemory(nSoundPath, sizeof(nSoundPath));
            
            //				std::string tempPath =m_SDcardDirPath;
            //				size_t pos=0;
            //#ifdef WIN32
            //				pos = tempPath.find_last_of("\\");
            //#else
            //				pos = tempPath.find_last_of("/");
            //#endif
            //				tempPath = tempPath.substr(0, pos);  //????? ???????
            for (i = 0; i < (int) UI_SOUND_COUNT; i++) {
                t_sprintf(szSection, "%d", i);
                nLoadSound.GetString("Ui", szSection, "", nSoundPath, sizeof(nSoundPath));
                if (nSoundPath[0]) {//????????????
                    g_StrCopy(m_SDcardDirPathNoLine, nSoundPath, TYPE_CONVER_COUNT);
                    ++m_nLoadedResources;
                }
            }
            ZeroMemory(nSoundPath, sizeof(nSoundPath));
            for (i = 0; i < (int) UI_SOUND_COUNT + 8; i++) {
                t_sprintf(szSection, "%d", i);
                nLoadSound.GetString("Game", szSection, "", nSoundPath, sizeof(nSoundPath));
                if (nSoundPath[0]) {//????????????
                    g_StrCopy(m_SDcardDirPathNoLine, nSoundPath, TYPE_CONVER_COUNT);
                    ++m_nLoadedResources;
                }
            }
            nLoadSound.Clear();
            //nDownState=STATE_FLS_UP;
        } else
            nDownState = STATE_ON_FIEL_UP;
        
        KTabFile nObjSound;
        if (nObjSound.Load(OBJ_DATA_FILE_NAME)) {
            ZeroMemory(nSoundPath, sizeof(nSoundPath));
            int nRows = nObjSound.GetHeight() + 1;
            for (i = 2; i < nRows; i++) {
                nObjSound.GetString(i, 6/*ObjDataField_SoundName*/, "", nSoundPath,
                                    sizeof(nSoundPath));
                if (nSoundPath[0]) {//????????????
                    g_StrCopy(m_SDcardDirPathNoLine, nSoundPath, TYPE_CONVER_COUNT);
                    ++m_nLoadedResources;
                }
            }
            nObjSound.Clear();
            nDownState = STATE_FLS_UP;
        } else
            nDownState = STATE_ON_FIEL_UP;
        
    }
    ++m_nLoadedResources;
    
    //CCLOG("m_nLoadedResources 1180: %d", m_nLoadedResources);
    //copyData("update.pak");
    //nDownState = STATE_FLS_UP;
    
//    while (true) {
//#ifndef WIN32
//        sleep(500);//0.5
//#else
//        Sleep(500);
//#endif
//    }
    
    
    return true;
}

void KUpdateLayer::downLoadUiSound(char *pMusicName) {
    
}

//??????????
void KUpdateLayer::downLoadAllMapmusic(char *pMusicName, int m_converType) {
    if (!pMusicName || m_WritablePath == "" || !g_pPakList) return;
    //??????PAK???????
    char m_szEntireMapFile[256];
    char nTempMusicPak[64];
    t_sprintf(nTempMusicPak, "sound\\%s", pMusicName);
    ZeroMemory(m_szEntireMapFile, sizeof(m_szEntireMapFile));
    CCLOG("downLoadAllMapmusic: %s", nTempMusicPak);
    XPackElemFileRef m_PackRef;
    ZeroMemory(&m_PackRef, sizeof(XPackElemFileRef));
    int nIsHave = 0;
    //ccMessageBox_new(pMusicName,nSdcardPath.c_str());
    nIsHave = g_pPakList->pGetFilePath(nTempMusicPak, m_PackRef, m_converType);
    if (nIsHave) {//??????????????
        //ccMessageBox_new(pMusicName,"??????");
        char *sBuf = NULL;
        sBuf = (char *) malloc(m_PackRef.nSize + 1);
        if (sBuf) {
            //CreateFolder(pMusicName);
            g_pPakList->ElemFileRead(m_PackRef, sBuf, m_PackRef.nSize);
            //t_sprintf(m_szEntireMapFile,"%s%s",nSdcardPath.c_str(),pMusicName);
#ifdef WIN32
            t_sprintf(m_szEntireMapFile,"%s%s\\%s",m_WritablePath.c_str(),"Music",pMusicName);
#else
            t_sprintf(m_szEntireMapFile, "%s%s/%s", m_WritablePath.c_str(), "Music", pMusicName);
//			std::string m_TempDir = ccFileUtils->getWritablePath();						 //			/storage/emulated/0/Download/com.konis.jx1m.cocos.mobile/
//           t_sprintf(m_szEntireMapFile, "%s%s/%s", m_TempDir.c_str(), "music", pMusicName);
//			t_sprintf(m_szEntireMapFile, "%s%s/%s", m_SDcardDirPath.c_str(), "music", pMusicName);
#endif
			CCLOG("downLoadAllMapmusic: 2 %s", m_szEntireMapFile);
            FILE *oFp = NULL;
            if ((oFp = fopen(m_szEntireMapFile, "wb+")) == 0)
                return;
            
            fseek(oFp, 0, 0);
            fwrite(sBuf, m_PackRef.nSize, 1, oFp);
            fclose(oFp);
            oFp = NULL;
            
            free(sBuf);
            sBuf = NULL;
        }
    }
}

void KUpdateLayer::startload() {
    if (isHaveClient) return;
    //MessageBox("OKKKK","OKKKK");
    isHaveClient = true;
    //Start();
    std::thread t(&KUpdateLayer::Run, this);
    t.detach();
    
    return;
}

void KUpdateLayer::mExit(CCObject *pSender) {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
    ccMessageBox_new("You pressed the close button. Windows Store Apps do not implement a close button.", "Alert");
#else
    CCDirector::sharedDirector()->end();
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    exit(0);
#endif
#endif
    
}

void KUpdateLayer::videoPlayOverCallback() {
    
}

bool KUpdateLayer::CheckZipComplete() {
    bool res = false;
    const std::string rootPath = FileUtils::getInstance()->getWritablePath();// zip.substr(0, pos + 1);
    std::string filePath = rootPath + "zipOver";
    if (FileUtils::getInstance()->isFileExist(filePath)) {
        //存在返回true
        res = true;
    }
    return res;
}


//void KUpdateLayer::onEnter()
//{
//	Layer::onEnter();
//	//SoundManager::GetInstance()->LoadSoundList("ogg/sound.lst");
//	if (!CheckZipComplete())
//	{
//		std::thread t(&KUpdateLayer::LoadingResources, this);
//		t.detach();
//		schedule(schedule_selector(KUpdateLayer::updateProgress), 0.02f);
//	}
//	else
//	{
//		mLabel->setString(G2U("正在下载资源......."));
//		scheduleOnce(schedule_selector(KUpdateLayer::complete), 0.5f);
//	}
//}

void KUpdateLayer::complete(float dt) {
    //startload();
}


void KUpdateLayer::updateProgress(float dt) {
    //string sbuf = "正在解压资源,不耗费流量(" + Itoa(m_Za.getCurProgress()) + "%)";
    char str[128] = {0};
    t_sprintf(str, "%s (%d)", translate(strCoreInfo["G_TEXT_EXTRACT_FILE"].c_str()).c_str(),
              m_Za.getCurProgress());
    mLabel->setString(str);
    if (m_Za.getCurProgress() >= 100) {
        unschedule(schedule_selector(KUpdateLayer::updateProgress));
        scheduleOnce(schedule_selector(KUpdateLayer::complete), 0.3f);
    }
}


void KUpdateLayer::LoadingResources() {
    m_Za.startDecompression("res/res.zip");
}

#ifndef CC_PLATFORM_WIN32

void KUpdateLayer::videoEventCallback(Ref *sender,
                                      cocos2d::ui::VideoPlayer::EventType eventType) {
    switch (eventType) {
        case cocos2d::ui::VideoPlayer::EventType::PLAYING:
            break;
        case cocos2d::ui::VideoPlayer::EventType::PAUSED:
            break;
        case cocos2d::ui::VideoPlayer::EventType::STOPPED:
            break;
        case cocos2d::ui::VideoPlayer::EventType::COMPLETED:
            videoPlayOverCallback();
            break;
        default:
            break;
    }
}

#endif



