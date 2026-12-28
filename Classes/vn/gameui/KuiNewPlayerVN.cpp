#include "KuiNewPlayerVN.h"
#include "gamecore/KCore.h"
#include "gameui/KuiShowSprite.h"
#include <vn/gameui/Klogin_f_VN.h>
#include <vn/gameui/KTranSenceVN.h>

#include <vn/gameui/KuiWarnInfoVN.h>

CCScene *KuiNewPlayerVN::scene() {
    // 'scene' is an autorelease object
    CCScene *scene = CCScene::create();

    // 'layer' is an autorelease object
    KuiNewPlayerVN *layer = KuiNewPlayerVN::create();

    // add layer as a child to scene
    scene->addChild(layer);

    // return the scene
    return scene;
}

// on "init" you need to initialize your instance
bool KuiNewPlayerVN::init() {
    if (!CCLayer::init()) {
        return false;
    }

    visibleSize = Director::getInstance()->getVisibleSize();
    origin = Director::getInstance()->getVisibleOrigin();
    _pixeSize = Director::getInstance()->getWinSizeInPixels();
    winsize = Director::getInstance()->getWinSize();

    this->setTouchEnabled(true);
    this->scheduleUpdate();  //遥杆更新调用函数
    //this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
    char nSprName[128] = {0};
    int nFrams = 0;

    CCMenuItemImage *pCancelItem = NULL;

    Sprite *bgSprite = NULL;
    KIniFile loginInfo;
    char picPaht[256];
    int ImgType = 0;//0 为spr 1 为jpg
    ZeroMemory(picPaht, sizeof(picPaht));
    if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\登陆过程背景窗口.ini")) {
        loginInfo.GetString("Login2", "Image", "", picPaht, sizeof(picPaht));
        loginInfo.GetInteger("Login2", "ImgType", 0, &ImgType);
        if (picPaht[0]) {
            g_StrLower(picPaht);
            Texture2D *bgSpr = NULL;
            switch (ImgType) {
                case 0:
                    bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                        TYPE_CONVER_ALL);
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
        } else
            bgSprite = Sprite::create("login_bg1.png");//登陆背景

        //LOGO
        Sprite *logoSprite = NULL;
        ZeroMemory(picPaht, sizeof(picPaht));
        loginInfo.GetString("Login_Butterfly_2", "Image", "", picPaht, sizeof(picPaht));
        loginInfo.GetInteger("Login_Butterfly_2", "ImgType", 0, &ImgType);

        if (picPaht[0]) {
            g_StrLower(picPaht);
            Texture2D *bgSpr = NULL;
            switch (ImgType) {
                case 0:
                    bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                        TYPE_CONVER_ALL);
                    break;
                case 1:
                    bgSpr = _getinidata.getpicPath(picPaht, TYPE_CONVER_ALL);
                    break;
                default:
                    break;
            }

            if (bgSpr)
                logoSprite = Sprite::createWithTexture(bgSpr);

            if (logoSprite) {
                logoSprite = Sprite::createWithTexture(bgSpr);
                logoSprite->setAnchorPoint(Vec2(0, 0));
                logoSprite->setScale(0.8);
                logoSprite->setPosition(Vec2(origin.x + logoSprite->getContentSize().width,
                                             origin.y + visibleSize.height -
                                             logoSprite->getContentSize().height));
                this->addChild(logoSprite, 2, m_sprCount);
            }
        }
        loginInfo.Clear();
    } else
        bgSprite = Sprite::create("login_bg1.png");//登陆背景

    //CCSprite *bgSprite=CCSprite::create("loginbg_2-9.jpg");//登陆背景

    float scaleX = visibleSize.width / bgSprite->getContentSize().width;
    bgSprite->setScaleX(scaleX);
    float scaleY_y = visibleSize.height / bgSprite->getContentSize().height;
    bgSprite->setScaleY(scaleY_y);
    bgSprite->setAnchorPoint(ccp(0, 0));
    bgSprite->setPosition(ccp((_pixeSize.width - bgSprite->getContentSize().width * scaleX) / 2,
                              (_pixeSize.height - bgSprite->getContentSize().height * scaleY_y) /
                              2));

    this->addChild(bgSprite, 0);

    //登陆选择框 \Spr\Ui3\登入界面\选存档人物\角色
    t_sprintf(m_szPlayerImgPrefix, "%s",
              "\\spr\\Ui3\\loginui\\saverole\\role");//\\Spr\\Ui3\\登入界面\\选存档人物\\角色
    t_sprintf(nSprName, "%s",
              "\\ui\\newplayer\\newplayerbox.spr");//\\Spr\\Ui3\\登入界面\\登陆界面_7_角色名.spr
    g_StrLower(nSprName);
    CCTexture2D *SelCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (SelCur) {
        SelbgSprite = CCSprite::createWithTexture(SelCur);
        /*float scaleY = _pixeSize.height / SelbgSprite->getContentSize().height;
        SelbgSprite->setScaleX(scaleY);
        float scaleY_y = visibleSize.height / SelbgSprite->getContentSize().height;
        SelbgSprite->setScaleY(scaleY_y);*/
        SelbgSprite->setAnchorPoint(ccp(0, 0));
        //SelbgSprite->setPosition(ccp((_pixeSize.width - SelbgSprite->getContentSize().width)/ 2,_pixeSize.height - visibleSize.height-origin.y));
        SelbgSprite->setPosition(ccp((_pixeSize.width - SelbgSprite->getContentSize().width) /
                                     2, /*(_pixeSize.height - SelbgSprite->getContentSize().height) / 2-*/
                                     origin.y));
        this->addChild(SelbgSprite, 1);
    }

    //确认按钮
    nFrams = 0; //"\\spr\\Ui3\\loginui\\saverole\\ok_9_btn.spr"
    t_sprintf(nSprName, "%s",
              "\\ui\\newplayer\\btn_confirm.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_确定.spr"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_确定.spr");
    g_StrLower(nSprName);
    CCTexture2D *Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (Login) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        pLoginItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(KuiNewPlayerVN::mainEnterCallback));
    }
    //取消 退到登陆界面
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\ui\\newplayer\\btn_cancel.spr");//"\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_取消.spr\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
    g_StrLower(nSprName);
    CCTexture2D *Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (Cancel) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        pCancelItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(KuiNewPlayerVN::mExit));
    }

    //界面动画效果
    CCNode *yeziSpr = KuiShowSprite::create("\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr",
                                            visibleSize.width / 2 - 400, 40, this,
                                            callfuncN_selector(KuiNewPlayerVN::closeYeziSprPad));
    ((KuiShowSprite *) yeziSpr)->setShowVisible(true);
    ((KuiShowSprite *) yeziSpr)->setUpTime(true);
    this->addChild(yeziSpr, 10);

    CCMenu *pMenu = NULL;
    if (Login && Cancel) {
        pMenu = CCMenu::create(pLoginItem, pCancelItem, NULL);
        //pMenu->alignItemsInRows(1,2,3,4,NULL);     //四列一行
        //pMenu->alignItemsVertically();             //竖排排列 alignItemsHorizontally
        pMenu->alignItemsHorizontally();             //横排排列 默认间隔是kDefaultPadding=5??
        pMenu->alignItemsHorizontallyWithPadding(7);//指定横间隔??
        //pMenu->alignItemsVertically();             //默认间隔也是kDefaultPadding=5?
        //pMenu->alignItemsInRows(3,2,1,NULL);  ?
        //pMenu->alignItemsVerticallyWithPadding(20);//指定间隔
        pMenu->setPosition(ccp(446, 34));//CCPointMake(0,0)
        SelbgSprite->addChild(pMenu, 2);
    }
    CCMenuItemImage *pjinItem = NULL;
    CCMenuItemImage *pmuItem = NULL;
    CCMenuItemImage *pshuiItem = NULL;
    CCMenuItemImage *phuoItem = NULL;
    CCMenuItemImage *ptuItem = NULL;
    //金
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\ui\\picFaction\\btn_1.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_金.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
    g_StrLower(nSprName);
    CCTexture2D *jinTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                          &nFrams);
    if (jinTexture) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        pjinItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pSelectedTexture,
                pSelectedTexture, this, menu_selector(KuiNewPlayerVN::mSellistCallBack));
        pjinItem->setNewTag(1);
    }
    //木
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\ui\\picFaction\\btn_2.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_木.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
    g_StrLower(nSprName);
    CCTexture2D *muTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                         &nFrams);
    if (muTexture) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        pmuItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pSelectedTexture,
                pSelectedTexture, this, menu_selector(KuiNewPlayerVN::mSellistCallBack));
        pmuItem->setNewTag(2);
    }
    //水
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\ui\\picFaction\\btn_3.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_水.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
    g_StrLower(nSprName);
    CCTexture2D *shuiTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                           &nFrams);
    if (shuiTexture) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        pshuiItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pSelectedTexture,
                pSelectedTexture, this, menu_selector(KuiNewPlayerVN::mSellistCallBack));
        pshuiItem->setNewTag(3);
    }
    //火
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\ui\\picFaction\\btn_4.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_火.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
    g_StrLower(nSprName);
    CCTexture2D *huoTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                          &nFrams);
    if (huoTexture) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        phuoItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pSelectedTexture,
                pSelectedTexture, this, menu_selector(KuiNewPlayerVN::mSellistCallBack));
        phuoItem->setNewTag(4);
    }
    //土
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\ui\\picFaction\\btn_5.spr");//"\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_土.spr\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
    g_StrLower(nSprName);
    CCTexture2D *tuTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                         &nFrams);
    if (tuTexture) {
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);
        ptuItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pSelectedTexture,
                pSelectedTexture, this, menu_selector(KuiNewPlayerVN::mSellistCallBack));
        ptuItem->setNewTag(5);
    }
    //选择人物菜单背景
    CCSprite *nMenuBgSpr = NULL;
    nFrams = 0;
    t_sprintf(nSprName, "%s", "\\ui\\picFaction\\bg.spr");
    g_StrLower(nSprName);
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    CCTexture2D *muBgTexture = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight,
                                                           &nFrams, &nSprInfo);
    CCSize m_selSize = SelbgSprite->getTextureRect().size;
    float offsetY = 0;
    if (muBgTexture) {
        offsetY = m_selSize.height / 2 + muBgTexture->getContentSize().height / 2 + 250;
        nMenuBgSpr = CCSprite::createWithTexture(muBgTexture);
        nMenuBgSpr->setPosition(ccp(m_selSize.width / 2, offsetY - 200));
        SelbgSprite->addChild(nMenuBgSpr, 1);
    }
    CCMenu *pselMenu = NULL;
    pselMenu = CCMenu::create(pjinItem, pmuItem, pshuiItem, phuoItem, ptuItem, NULL);
    //pMenu->alignItemsInRows(1,2,3,4,NULL);     //四列一行
    //             //竖排排列 alignItemsHorizontally
    //pMenu->alignItemsHorizontally();             //横排排列 默认间隔是kDefaultPadding=5??
    //pMenu->alignItemsHorizontallyWithPadding(7);//指定横间隔??
    //pMenu->alignItemsVertically();               //默认间隔也是kDefaultPadding=5?
    //pMenu->alignItemsInRows(3,2,1,NULL);
    pselMenu->alignItemsVertically();
    pselMenu->alignItemsVerticallyWithPadding(31); //指定间隔
    pselMenu->setPosition(
            ccp(m_selSize.width / 2, offsetY - 200 - 11));           //CCPointMake(0,0)
    SelbgSprite->addChild(pselMenu, 2);


    ccColor4B color = ccc4(255, 255, 255, 0);
    colorSize = CCSizeMake(200, 420);
    nRolePoint = ccp(-300, -100);
    nOffsetY = 60;

    // static const char* pszAttribute[series_num] = {"金","木","水","火","土"};
    // static const char* pszGender[2] = { "男", "女" };
    //	char nInfoKey[64]={0};
    char szFileName[128] = {0};
    GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_MALE, m_Info.Attribute,
                     0);//2 灰色动画 0选中 1 为一性过渡动画
    //男
    m_Info.Gender = OBJ_G_MALE; //选中男的
    //GetRoleImageName(nCurRoleList[i].nSelPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute,0);//2 灰色动画 0选中 1 为一性过渡动画
    //GetRoleImageName(nCurRoleList[i].nSelGuoDuPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute,1);
    colorLayer_1 = CCLayerColor::create(color);//颜色层
    colorLayer_1->setContentSize(colorSize);
    colorLayer_1->setPosition(ccp(visibleSize.width / 2 - colorSize.width * 1.5 - 20,
                                  _pixeSize.height / 2 - colorSize.height / 2 + 70));
    this->addChild(colorLayer_1);

    CCPoint curPoint = nRolePoint;
    if (m_Info.Attribute == 2) {//	//1 为男　2为水系  水男
        curPoint.y -= nOffsetY;
    }

    RoleNode_1 = KuiShowSprite::create(szFileName, curPoint.x, curPoint.y, this,
                                       callfuncN_selector(KuiNewPlayerVN::closeRolePad_1));
    ((KuiShowSprite *) RoleNode_1)->setShowVisible(true);
    ((KuiShowSprite *) RoleNode_1)->setUpTime(true);
    colorLayer_1->addChild(RoleNode_1);

    //女
    GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_FEMALE, m_Info.Attribute, 2);
    colorLayer_2 = CCLayerColor::create(color);//颜色层
    colorLayer_2->setContentSize(colorSize);
    colorLayer_2->setPosition(ccp(visibleSize.width / 2 + colorSize.width / 2 + 20,
                                  _pixeSize.height / 2 - colorSize.height / 2 + 70));
    this->addChild(colorLayer_2);

    RoleNode_2 = KuiShowSprite::create(szFileName, nRolePoint.x, nRolePoint.y, this,
                                       callfuncN_selector(KuiNewPlayerVN::closeRolePad_2));
    ((KuiShowSprite *) RoleNode_2)->setShowVisible(true);
    ((KuiShowSprite *) RoleNode_2)->setUpTime(true);
    colorLayer_2->addChild(RoleNode_2);

    RoleNode_2->setVisible(false);

    //创建一个输入框
    ui::Scale9Sprite *pBg = ui::Scale9Sprite::create();
    proleNameEditBox = ui::EditBox::create(CCSize(130, 20), pBg);
    const ccColor3B nfcolor = {255, 255, 255};
    if (proleNameEditBox) {
        proleNameEditBox->setPlaceHolder(translate(strCoreInfo["G_TEXT_ROLE_NAME"].c_str()).c_str());
        proleNameEditBox->setFontColor(nfcolor);
        proleNameEditBox->setFontName(_language_FontPath.c_str());
        proleNameEditBox->setFontSize(16);    //fix by tuanln nhap ten nhan vao tao nhan vat moi
        proleNameEditBox->setMaxLength(16);
        proleNameEditBox->setPosition(ccp(300, 36));
        proleNameEditBox->setInputMode(ui::EditBox::InputMode::ANY);
        proleNameEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
        //pMoneyEditBox->setDelegate(this);8
        //pMoneyEditBox->setDefaultTouchPriority(-128);
        SelbgSprite->addChild(proleNameEditBox, 2, 500);
    }
    //DrawNode* drawNode = ccDrawNode::create();
    return true;
}

void KuiNewPlayerVN::mExit(CCObject *pSender) {
    nPlaceId = -1;
    nNativePlaceId = -1;
    isthisVer = false;
    if (nAcclient) {//断开连接
        m_bIsClientConnecting = false;
        m_bIsPlayerInGame = false;
        nAcclient->setBreakTheead(true);
        nAcclient->setBufferEmpty();
        nAcclient->Cleanup();

    }

    if (g_pClient) {
        m_bIsPlayerInGame = false;
        m_bIsGameSevConnecting = false;
        g_pClient->setBreakTheead(true);
        g_pClient->setBufferEmpty();
        g_pClient->Cleanup();

        delete g_pClient;
        g_pClient = NULL;
    }
    //退到 开始登陆界面
    CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
}


void KuiNewPlayerVN::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags) {

    if (m_Result != LL_R_NOTHING) {
        if (nAcclient) {
            m_bIsPlayerInGame = false;
            m_bIsClientConnecting = false;
            nAcclient->setBreakTheead(true);
            nAcclient->setBufferEmpty();
            nAcclient->Cleanup();
        }

        if (g_pClient) { ;
            m_bIsPlayerInGame = false;
            m_bIsGameSevConnecting = false;
            g_pClient->setBreakTheead(true);
            g_pClient->setBufferEmpty();
            g_pClient->Cleanup();

            delete g_pClient;
            g_pClient = NULL;
        }
        isthisVer = false;
        CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
        return;
    }

    if (m_Status == LL_S_ENTERING_GAME) {//马上跳转画面
        CCDirector::sharedDirector()->replaceScene(KTranSenceVN::scene());
        //CCDirector::sharedDirector()->replaceScene(KgameWorld::scene());
        return;
    }
}

void KuiNewPlayerVN::mSellistCallBack(CCObject *pSender) {
    if (!pSender) return;
    CCMenuItemImage *nCurSelItem = (CCMenuItemImage *) pSender;
    int nSelSeries = nCurSelItem->getNewTag();
    m_Info.Attribute = nSelSeries - 1; //0 1 2 3 4
    char szFileName[128] = {0};

    RoleNode_1->setVisible(true);
    RoleNode_2->setVisible(true);

    if (m_Info.Attribute == 0) {
        RoleNode_2->setVisible(false);
        m_Info.Gender = OBJ_G_MALE;
    } else if (m_Info.Attribute == 2) {
        RoleNode_1->setVisible(false);
        m_Info.Gender = OBJ_G_FEMALE;
    }


    if (m_Info.Gender == OBJ_G_MALE) //男
    {//开始更新为 选中状态

        GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_MALE, m_Info.Attribute,
                         1);//2 灰色动画 0选中 1 为一性过渡动画
        if (RoleNode_1 && szFileName[0]) {
            ((KuiShowSprite *) RoleNode_1)->setIsCallBack(true);
            ((KuiShowSprite *) RoleNode_1)->upSpriteData(szFileName);
        }
        //女为灰色
        GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_FEMALE, m_Info.Attribute, 2);
        if (RoleNode_2 && szFileName[0])
            ((KuiShowSprite *) RoleNode_2)->upSpriteData(szFileName);
    } else {//开始更新为 选中状 女
        GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_FEMALE, m_Info.Attribute, 1);
        if (RoleNode_2 && szFileName[0]) {
            ((KuiShowSprite *) RoleNode_2)->setIsCallBack(true);
            ((KuiShowSprite *) RoleNode_2)->upSpriteData(szFileName);
        }

        GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_MALE, m_Info.Attribute,
                         2);//2 灰色动画 0选中 1 为一性过渡动画
        if (RoleNode_1 && szFileName[0])
            ((KuiShowSprite *) RoleNode_1)->upSpriteData(szFileName);
    }


}

void KuiNewPlayerVN::mainEnterCallback(CCObject *pSender) {
    char str[128] = {0};
    if (!nAcclient) return;

    const char* pText = proleNameEditBox->getText();
    if (!pText || strlen(pText) == 0) {
        t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_NULL_STRING"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        return;
    }

    std::string nameInput = pText;

    int len = cc_utf8_strlen(pText);
    if (len < 6 || len > 16) {
        t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_MIN"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        return;
    }

    // --- Kiểm tra ký tự hợp lệ ---
    auto isValidVietnameseChar = [](unsigned int c) -> bool {
        if ((c >= '0' && c <= '9') ||
            (c >= 'A' && c <= 'Z') ||
            (c >= 'a' && c <= 'z') ||
            (c == ' '))
            return true;

        // ký tự tiếng Việt có dấu trong Unicode
        if ((c >= 0x00C0 && c <= 0x024F) ||  // Latin có dấu
            (c >= 0x1EA0 && c <= 0x1EF9))    // Tiếng Việt đầy đủ
            return true;

        return false;
    };

    const char* utf8Str = nameInput.c_str();
    int i = 0;
    bool valid = true;

    while (utf8Str[i]) {
        unsigned char c = utf8Str[i];
        unsigned int unicode = 0;

        if ((c & 0x80) == 0x00) {
            unicode = c;
            i += 1;
        } else if ((c & 0xE0) == 0xC0 && utf8Str[i + 1]) {
            unicode = ((utf8Str[i] & 0x1F) << 6) | (utf8Str[i + 1] & 0x3F);
            i += 2;
        } else if ((c & 0xF0) == 0xE0 && utf8Str[i + 1] && utf8Str[i + 2]) {
            unicode = ((utf8Str[i] & 0x0F) << 12) |
                      ((utf8Str[i + 1] & 0x3F) << 6) |
                      (utf8Str[i + 2] & 0x3F);
            i += 3;
        } else {
            valid = false;
            break;  // Không cho phép ký tự 4 byte (emoji, chữ Trung...)
        }

        if (!isValidVietnameseChar(unicode)) {
            valid = false;
            break;
        }
    }

    if (!valid) {
        t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_STRING"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str, "ERROR"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        return;
    }

    // --- Chuyển sang TCVN3 và xóa khoảng trắng cuối nếu có ---
    std::string tcvnName = translate_UTF8ToTCVN3(nameInput.c_str());
    while (!tcvnName.empty() && std::isspace((unsigned char)tcvnName.back())) {
        tcvnName.pop_back();
    }
	 
    t_sprintf(m_Info.Name, "%s", tcvnName.c_str());
//    CCLOG("Chuyển sang TCVN3 translate: (%s)-(%s)", m_Info.Name, nameInput.c_str());
   if (CreateRole()) {
        if (pLoginItem)
            pLoginItem->setEnabled(false);
    }
}


/*
void KuiNewPlayerVN::mainEnterCallback(CCObject *pSender) {//
    char str[128] = {0};

    if (nAcclient) {
        //开始创建角色
        //开始获取编辑框的内容和 检测字符串
        if (!proleNameEditBox->getText()) {
            t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_NULL_STRING"].c_str()).c_str());
            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            return;
        }
        //char msg[64];
        //t_sprintf(msg,"地图:%d",m_Info.NativePlaceId);
        //ccMessageBox_new(msg,"提示:");

        char nRoleName[64];
        t_sprintf(nRoleName, "%s", proleNameEditBox->getText());

        int len = 0;
        len = cc_utf8_strlen(nRoleName);
        if (len < 6 || len > 12) //edit by tuanln quy dinh do dai ten toi thieu toi da
        {
            t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_MIN"].c_str()).c_str());
            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            return;
        }

        //开始检测禁止的字符串
        //开始检测字符的合法性
        std::string strcheck = "check";
        strcheck += nRoleName;
        //int count = 0, spaceNum = 0, chineseNum = 0, other = 0, letter = 0, xiaoxie = 0, biaodian = 0;

        //std::string strcheck = G2U(strcheck_.c_str());
        bool checkLetterUTF8 = true;

        for (int i = 0; i < strcheck.length(); i++) {
            //if (isdigit((unsigned char)strcheck[i]))                        //是否为十进制数字
            //	count++;
            //else if (isspace((unsigned char)strcheck[i]))             //空格
            //	++spaceNum;
            //else if (isupper((unsigned char)strcheck[i]))
            //	//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper
            //	++letter;
            //else if (islower((unsigned char)strcheck[i]))
            //	//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
            //	++xiaoxie;
            ////else if ((unsigned char)strcheck[i] > 0x80)                //中文
            //else if (strcheck[i] & 0x80)//if(strcheck[0]>=0x80)
            //	++chineseNum;    //中文
            //else//其他得 特殊符号
            //	++other;

            unsigned int c;
            c = (unsigned char) strcheck[i];
            if (
                //c>=0   &&
                    c <= 127)
                i += 0;
            else if ((c & 0xE0) == 0xC0) i += 1;
            else if ((c & 0xF0) == 0xE0) i += 2;
            else if ((c & 0xF8) == 0xF0) i += 3;
                //else if (($c & 0xFC) == 0xF8) i+=4; // 111110bb //byte 5, unnecessary in 4 byte UTF-8
                //else if (($c & 0xFE) == 0xFC) i+=5; // 1111110b //byte 6, unnecessary in 4 byte UTF-8
            else checkLetterUTF8 = false;//invalid utf8
            if (!checkLetterUTF8) {
                t_sprintf(str, "%s",translate(strCoreInfo["G_NEW_PLAYER_INVALID_STRING"].c_str()).c_str());
                this->addChild(KuiWarnInfo::ccMessageBox_new(str, "提示"), ORDER_UI_DIALOD,
                               OBJ_NODE_WARNING);
                return;
            }
        }

        //char mesInfo[128];
        //t_sprintf(mesInfo, "0:%d,1:%d,2:%d,3:%d,4:%d,5:%d,6:%d", strcheck.length(), count, spaceNum , letter, xiaoxie, chineseNum, other);
        //MessageBox(mesInfo,strcheck.c_str());
        //return;


        //if (spaceNum > 0 || count > 0 || other > 0)
        //{ 	//system("pause");
        //	t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_STRING"].c_str()).c_str());
        //	this->addChild(KuiWarnInfo::ccMessageBox_new(str, "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
        //	return;
        //}

        //t_sprintf(m_Info.Name, "%s", nRoleName);//将uf8 专成 中文编码然后发送
        t_sprintf(m_Info.Name, U2V(nRoleName).c_str()); //edit by tuanln tao nhan vat moi tcvn3 playername
        if (CreateRole()) 
		{
            if (pLoginItem)
                pLoginItem->setEnabled(false);
        }
    }
}
*/

