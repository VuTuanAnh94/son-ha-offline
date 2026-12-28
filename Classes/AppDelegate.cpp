/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "AppDelegate.h"
#include "HelloWorldScene.h"
#include "gameui/Uiglobaldata.h"
#include "gamescene/KUpdateLayer.h"
#include "vn/gamescence/KUpdateLayerVN.h"
#include "vn/gameui/Klogin_f_VN.h"
#include "offline_server/OfflineServer.h"
#include "extensions/assets-manager/ZipArchive.h"
#include "engine/KIniFile.h"
#include <fstream>
//#include "gamescene/KgameWorld.h"
#include "gamecore/KCore.h"
//add by tuanln v2

//#define USE_AUDIO_ENGINE 1
//#define USE_SIMPLE_AUDIO_ENGINE 1

#if USE_AUDIO_ENGINE && USE_SIMPLE_AUDIO_ENGINE
#error "Don't use AudioEngine and SimpleAudioEngine at the same time. Please just select one in your game!"
#endif

#if USE_AUDIO_ENGINE
#include "audio/include/AudioEngine.h"
using namespace cocos2d::experimental;
#elif USE_SIMPLE_AUDIO_ENGINE
#include "audio/include/SimpleAudioEngine.h"
using namespace CocosDenshion;
#endif

USING_NS_CC;
using namespace cocos2d::extension;

static EmbeddedOfflineServer g_offlineServer;

static Scene* createResourceNoticeScene(const std::string& message)
{
    auto scene = Scene::create();
    auto layer = LayerColor::create(Color4B(20, 20, 30, 255));
    scene->addChild(layer);

    auto label = Label::createWithSystemFont(message, "Arial", 24);
    if (label)
    {
        label->setMaxLineWidth(900);
        label->setLineBreakWithoutSpace(true);
        label->setAlignment(TextHAlignment::CENTER);
        label->setPosition(Vec2(Director::getInstance()->getVisibleSize().width / 2,
                                Director::getInstance()->getVisibleSize().height / 2));
        layer->addChild(label);
    }
    return scene;
}

static bool copyResourceManifest(const std::string& externalFilesRoot)
{
    const std::string sourcePath = externalFilesRoot + "/package.ini";
    const std::string destinationDir = externalFilesRoot + "/data";
    const std::string destinationPath = destinationDir + "/package.ini";
    auto* fileUtils = FileUtils::getInstance();

    if (!fileUtils->isFileExist(sourcePath) ||
        fileUtils->isFileExist(destinationPath))
    {
        return true;
    }

    if (!fileUtils->isDirectoryExist(destinationDir) &&
        !fileUtils->createDirectory(destinationDir))
    {
        return false;
    }

    std::ifstream source(sourcePath.c_str(), std::ios::binary);
    std::ofstream destination(destinationPath.c_str(), std::ios::binary | std::ios::trunc);
    if (!source || !destination)
        return false;
    destination << source.rdbuf();
    return destination.good();
}

static bool validateResourceManifest(const std::string& externalFilesRoot)
{
    auto* fileUtils = FileUtils::getInstance();
    std::string packagePath = externalFilesRoot + "/package.ini";
    if (!fileUtils->isFileExist(packagePath))
        packagePath = externalFilesRoot + "/data/package.ini";
    if (!fileUtils->isFileExist(packagePath) ||
        !fileUtils->isDirectoryExist(externalFilesRoot + "/data"))
    {
        return false;
    }

    KIniFile packageIni;
    if (!packageIni.Load(const_cast<char*>(packagePath.c_str())))
        return false;

    char pakName[128];
    for (int i = 0; i < 64; ++i)
    {
        pakName[0] = '\0';
        const std::string key = std::to_string(i);
        if (!packageIni.GetString("Package", key.c_str(), "", pakName, sizeof(pakName)))
            continue;
        if (pakName[0] == '\0')
            continue;

        std::string pakPath = externalFilesRoot + "/data/" + pakName;
        if (!fileUtils->isFileExist(pakPath))
        {
            packageIni.Clear();
            return false;
        }
    }
    packageIni.Clear();
    return true;
}

//float  curSalx = 0.52;
float  curSalx = 0.58;
static cocos2d::Size designResolutionSize = cocos2d::Size(480, 320); //480 320 1.5
static cocos2d::Size smallResolutionSize = cocos2d::Size(900, 540);  //cocos2d::Size(900,540);
static cocos2d::Size mediumResolutionSize = cocos2d::Size(1040, (1040 * curSalx) ); //cocos2d::Size(1024,curSalx*1024);//768 1024
static cocos2d::Size largeResolutionSize = cocos2d::Size(1200, (1200 * curSalx) );//cocos2d::Size(1200, curSalx*1200);//1536

//static cocos2d::Size designResolutionSize = cocos2d::Size(600, 360); //480 320
//static cocos2d::Size smallResolutionSize = cocos2d::Size(600, 360);  //cocos2d::Size(900,540);
//static cocos2d::Size mediumResolutionSize = cocos2d::Size(800, 480); //cocos2d::Size(1024,curSalx*1024);//768
//static cocos2d::Size largeResolutionSize = cocos2d::Size(1024,curSalx*1024);//cocos2d::Size(1200, curSalx*1200);//1536

AppDelegate::AppDelegate()
{
}

AppDelegate::~AppDelegate() 
{
#if USE_AUDIO_ENGINE
    AudioEngine::end();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::end();
#endif
}

// if you want a different context, modify the value of glContextAttrs
// it will affect all platforms
void AppDelegate::initGLContextAttrs()
{
    // set OpenGL context attributes: red,green,blue,alpha,depth,stencil,multisamplesCount
    //GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 0};
    GLContextAttrs glContextAttrs = {8, 8, 8, 8, 24, 8, 3}; // B?t OpenGL ES 3.0
    GLView::setGLContextAttrs(glContextAttrs);
}

// if you want to use the package manager to install more packages,  
// don't modify or remove this function
static int register_all_packages()
{
    return 0; //flag for packages manager
}

bool AppDelegate::applicationDidFinishLaunching() {
    g_offlineServer.start();
    // initialize director
    auto director = Director::getInstance();
    auto glview = director->getOpenGLView();
    if(!glview) {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32) || (CC_TARGET_PLATFORM == CC_PLATFORM_MAC) || (CC_TARGET_PLATFORM == CC_PLATFORM_LINUX)
        glview = GLViewImpl::createWithRect("Win32 - JX1Mobile", cocos2d::Rect(0, 0, mediumResolutionSize.width, mediumResolutionSize.height));
#else
        glview = GLViewImpl::create("Son Ha Offline");
#endif
        //glview->setFrameZoomFactor(1.5f);
        director->setProjection(Director::Projection::_2D);
		director->setDepthTest(false);//关闭深度测试
        director->setOpenGLView(glview);
    }

    std::string externalFilesRoot;
#ifndef WIN32
    cocos2d::JniMethodInfo externalFilesMethod;
    if (cocos2d::JniHelper::getStaticMethodInfo(
            externalFilesMethod,
            "com/sonha/offline/AppActivity",
            "getExternalFilesPath",
            "()Ljava/lang/String;")) {
        jstring path = static_cast<jstring>(
            externalFilesMethod.env->CallStaticObjectMethod(
                externalFilesMethod.classID,
                externalFilesMethod.methodID));
        if (path) {
            const char* utfPath = externalFilesMethod.env->GetStringUTFChars(path, nullptr);
            if (utfPath) {
                externalFilesRoot = utfPath;
                g_SetRootPath(const_cast<char*>(utfPath));
                m_SDcardDirPath = externalFilesRoot + "/";
                m_SDcardDirPathNoLine = externalFilesRoot;
                externalFilesMethod.env->ReleaseStringUTFChars(path, utfPath);
            }
            externalFilesMethod.env->DeleteLocalRef(path);
        }
        externalFilesMethod.env->DeleteLocalRef(externalFilesMethod.classID);
    } else {
        g_SetRootPath(NULL);
    }
	// turn on display FPS
	director->setDisplayStats(false);
#else
	director->setDisplayStats(false);
#endif
    if (externalFilesRoot.empty())
    {
        externalFilesRoot = FileUtils::getInstance()->getWritablePath();
    }
    for (std::string::size_type i = 0; i < externalFilesRoot.size(); ++i)
    {
        if (externalFilesRoot[i] == '\\')
            externalFilesRoot[i] = '/';
    }
    while (externalFilesRoot.size() > 1 &&
           externalFilesRoot[externalFilesRoot.size() - 1] == '/')
    {
        externalFilesRoot.erase(externalFilesRoot.size() - 1);
    }
    m_SDcardDirPath = externalFilesRoot + "/";
    m_SDcardDirPathNoLine = externalFilesRoot;
    g_SetRootPath(const_cast<char*>(externalFilesRoot.c_str()));
    FileUtils::getInstance()->addSearchPath(externalFilesRoot, true);
    FileUtils::getInstance()->addSearchPath(externalFilesRoot + "/data", true);

	//CCRANDOM_0_1();
    // set FPS. the default value is 1.0/60 if you don't call this
    director->setAnimationInterval(1.0f/60);
	//director->setScreenWidthAndHeight(800,600);
	//director->getTextureCache()->getCachedTextureInfo();
	//director->getTextureCache()->removeUnusedTextures();
	
	
	
	
    // Set the design resolution
    glview->setDesignResolutionSize(mediumResolutionSize.width, mediumResolutionSize.height , ResolutionPolicy::EXACT_FIT);
    auto frameSize = glview->getFrameSize();
    curSalx = ((frameSize.height) / frameSize.width ) ;
    //curSalx = 0.65f;
	//----------------Note view man hinh xa--------------------
    //CCLOG("curSalx: %.2f", curSalx);
    //glview->setDesignResolutionSize(mediumResolutionSize.width, (mediumResolutionSize.width * curSalx) , ResolutionPolicy::FIXED_WIDTH);
    //----------------Note view man hinh xa--------------------
    CCLOG("frameSize.height: %.2f", frameSize.height);
    // if the frame's height is larger than the height of medium size.
    if (frameSize.height > mediumResolutionSize.height)
    {    
        __scaleFactor = MIN(largeResolutionSize.height / designResolutionSize.height, largeResolutionSize.width / designResolutionSize.width);
        //__scaleFactor = 0.4f;
        CCLOG("curSalx: %.2f", __scaleFactor);
       // director->setContentScaleFactor(MIN(largeResolutionSize.height/designResolutionSize.height, largeResolutionSize.width/designResolutionSize.width));
    }
    // if the frame's height is larger than the height of small size.
    else if (frameSize.height > smallResolutionSize.height)
    {        
		__scaleFactor = MIN(mediumResolutionSize.height / designResolutionSize.height, mediumResolutionSize.width / designResolutionSize.width);
       // director->setContentScaleFactor(MIN(mediumResolutionSize.height/designResolutionSize.height, mediumResolutionSize.width/designResolutionSize.width));
    }
    // if the frame's height is smaller than the height of medium size.
    else
    {      
		__scaleFactor = MIN(smallResolutionSize.height / designResolutionSize.height, smallResolutionSize.width / designResolutionSize.width);
        //director->setContentScaleFactor(MIN(smallResolutionSize.height/designResolutionSize.height, smallResolutionSize.width/designResolutionSize.width));
    }

    register_all_packages();

#ifndef WIN32
#if (CC_TARGET_PLATFORM != CC_PLATFORM_IOS)
    struct sigaction sa;
    sa.sa_handler = SIG_IGN;//设定接受到指定信号后的动作为忽略
    sa.sa_flags = 0;
    if (sigemptyset(&sa.sa_mask) == -1 ||     //初始化信号集为空
        sigaction(SIGPIPE, &sa, 0) == -1) {    //屏蔽SIGPIPE信号
        MessageBox("failed to Init", "Init Error");
        exit(EXIT_FAILURE);
    }
    sigset_t signal_mask;
    sigemptyset(&signal_mask);
    sigaddset(&signal_mask, SIGPIPE);
    int rc = pthread_sigmask(SIG_BLOCK, &signal_mask, NULL);
    if (rc != 0) {
        MessageBox("failed to Init", "Init Error");
    }
#endif
#endif
    // create a scene. it's an autorelease object KUpdateLayer::scene();//
    //auto scene = KUpdateLayer::scene();
	//auto scene = HelloWorld::createScene();
    // Offline mode: initialize local PAK packages and enter login directly.
    const bool resourcesReady = validateResourceManifest(externalFilesRoot);
    if (resourcesReady)
    {
        copyResourceManifest(externalFilesRoot);
    }
    else
    {
        std::string zipPath;
        const char* zipCandidates[] = {
            "/data.zip",
            "/sdcard/Download/SonHaOffline/data.zip",
            "data.zip"
        };

        for (int i = 0; i < 3; ++i)
        {
            std::string candidate;
            if (i == 0)
                candidate = externalFilesRoot + zipCandidates[i];
            else if (i == 1)
                candidate = zipCandidates[i];
            else
                candidate = FileUtils::getInstance()->fullPathForFilename(zipCandidates[i]);

            if (!candidate.empty() &&
                FileUtils::getInstance()->isFileExist(candidate))
            {
                zipPath = candidate;
                break;
            }
        }

        if (!zipPath.empty())
        {
            FileUtils::getInstance()->addSearchPath(
                FileUtils::getInstance()->getWritablePath(), true);
            static ZipArchive resourceArchive;
            resourceArchive.setRootPath(externalFilesRoot);
            resourceArchive.startDecompression(zipPath);
            director->runWithScene(
                createResourceNoticeScene("Dang giai nen tai nguyen Son Ha Offline..."));
            return true;
        }

        std::string instruction =
            "Thieu tai nguyen Son Ha Offline.\n"
            "Hay chep data.zip vao /Android/data/com.sonha.offline/files/";
        director->runWithScene(createResourceNoticeScene(instruction));
        g_pPakList = NULL;
        return true;
    }

    char manifestPath[256];
    const char* pakManifests[] = {
        "/package.ini",
        "/data/package.ini",
        "data\\package.ini",
        "data/package.ini",
        "package.ini"
    };
    bool pakLoaded = false;
    for (int i = 0; i < 5; ++i) {
        if (i < 2 && !externalFilesRoot.empty()) {
            std::snprintf(manifestPath, sizeof(manifestPath),
                          "%s%s", externalFilesRoot.c_str(), pakManifests[i]);
        } else if (i >= 2) {
            std::snprintf(manifestPath, sizeof(manifestPath),
                          "%s", pakManifests[i]);
        } else {
            continue;
        }
        if (g_pcPakList.Open(manifestPath) > 0) {
            pakLoaded = true;
            break;
        }
    }
    if (!pakLoaded)
        g_pPakList = NULL;

    auto scene = Klogin_f_VN::scene();
    
    director->runWithScene(scene);

    return true;
}

// This function will be called when the app is inactive. Note, when receiving a phone call it is invoked.
void AppDelegate::applicationDidEnterBackground() 
{
    CCDirector::sharedDirector()->stopAnimation();
	CCDirector::sharedDirector()->pause();
	bInBackground = true;
	
#ifndef  WIN32
   Director::getInstance()->stopAnimation(); //停止绘画场景
#endif

#if USE_AUDIO_ENGINE
    AudioEngine::pauseAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
    SimpleAudioEngine::getInstance()->pauseAllEffects();
#endif
}

// this function will be called when the app is active again
void AppDelegate::applicationWillEnterForeground() 
{
    CCDirector::sharedDirector()->startAnimation();
    CCDirector::sharedDirector()->resume();
    bInBackground = false;
	
    timerStart.Start();           // reset moc thoi gian 
    bSkipBreatheOnce = true;   // skip khung dau

#ifndef  WIN32
    Director::getInstance()->startAnimation();//开始绘画场景
#endif

#if USE_AUDIO_ENGINE
    AudioEngine::resumeAll();
#elif USE_SIMPLE_AUDIO_ENGINE
    SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
    SimpleAudioEngine::getInstance()->resumeAllEffects();
#endif
}
