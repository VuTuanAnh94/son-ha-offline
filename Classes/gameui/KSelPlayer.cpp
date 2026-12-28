#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "KSelPlayer.h"
//#include "Klogin.h"
#include "Klogin_f.h"
#include "KTranSence.h"
#include "../engine/CXmlStream.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
//#include "../gameui/PopupLayer.h"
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
#include "../gamecore/KNpc.h"
#include "../gamecore/KNpcSet.h"
#include "../gamecore/KPlayer.h"
#include "../gamecore/KPlayerSet.h"
#include "../gamecore/KSubWorldSet.h"
#include "../gamescene/KUpdateLayer.h"
#include "../gameui/KuiSelNativePlace.h"
#include "../gameui/KuiShowSprite.h"
#include "../gameui/KuiWarnInfo.h"

extern iCoreShell *g_pCoreShell; //ȫ�ֵ���
extern KImageStore2 m_ImageStore; //ȫ�ֵ���
//extern KPakList     g_pPakList;
//extern KPakList * g_pPakList;
#include <list>

USING_NS_CC;

CCScene *KSelPlayer::scene() {
    // 'scene' is an autorelease object
    CCScene *scene = CCScene::create();

    // 'layer' is an autorelease object
    KSelPlayer *layer = KSelPlayer::create();

    // add layer as a child to scene
    scene->addChild(layer);

    // return the scene
    return scene;
}

// on "init" you need to initialize your instance
bool KSelPlayer::init() {
    //////////////////////////////
    // 1. super init first
    if (!CCLayer::init()) {
        return false;
    }
    /*visibleSize        = CCDirector::sharedDirector()->getVisibleSize();//�ɼ���
    origin             = CCDirector::sharedDirector()->getVisibleOrigin();
    CCSize size        = CCDirector::sharedDirector()->getWinSize();
    */
    m_sprCount = 0;
    //nTimeCount = 0;
    m_nWidth = 0;
    m_nHeight = 0;
    clicked = false;
    //pWW        =NULL;
    CCAnimate *animate = NULL;
    CCAnimate *Roleanimatea = NULL;
    CCAnimate *Roleanimateb = NULL;
    CCAnimate *Roleanimatec = NULL;
    SelbgSprite = NULL;
    setTouchEnabled(true);

    m_Status = LL_S_ROLE_LIST_READY; //�ȴ���ɫ������Ϸ������
    m_Result = LL_R_NOTHING;
    /////////////////////////////
    // 2. add a menu item with "X" image, which is clicked to quit the program
    //    you may modify it.

    // add a "close" icon to exit the progress. it's an autorelease object
    //CCMenuItemImage *pCloseItem = CCMenuItemImage::createWithTexture();
    char nSprName[128] = {0};
    int nFrams = 0;
    m_CurSelIndex = 0;
    CCMenuItemImage *pCancelItem = NULL;
    CCMenuItemImage *pLoginItem = NULL;
    CCMenuItemImage *pGameConfigItem = NULL;
    CCMenuItemImage *pOpenRepItem = NULL;
    //CCLayer *mainlayer = CCLayer::create();
    actionManager = CCDirector::sharedDirector()->getActionManager();
    pRoela = LabelTTF::create("", _language_FontPath, 12);
    pRoelb = LabelTTF::create("", _language_FontPath, 12);
    pRoelc = LabelTTF::create("", _language_FontPath, 12);

    //float m_Scalex,m_Scaley; //�뱳�� ��Ļ��С�����ű���
    //��½ѡ��� \Spr\Ui3\�������\ѡ�浵����\��ɫ

    t_sprintf(m_szPlayerImgPrefix, "%s",
              "\\spr\\Ui3\\loginui\\saverole\\role"); //"\\Spr\\Ui3\\�������\\ѡ�浵����\\��ɫ"  "\\spr\\Ui3\\loginui\\saverole\\role"
    t_sprintf(nSprName, "%s",
              "\\spr\\Ui3\\loginui\\longin_9_big_b.spr");//"\\Spr\\Ui3\\�������\\��½����_9_���߿�.spr"  "\\spr\\Ui3\\loginui\\longin_9_big_b.spr"
    g_StrLower(nSprName);
    CCTexture2D *SelCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (SelCur) {
        SelbgSprite = CCSprite::createWithTexture(SelCur);
        SelbgSprite->setPosition(
                ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y + 50));
        m_sprCount++;
        this->addChild(SelbgSprite, 1, m_sprCount);
    }
    //ȷ�ϰ�ť
    nFrams = 0; //"\\spr\\Ui3\\loginui\\saverole\\ok_9_btn.spr"
    t_sprintf(nSprName, "%s",
              "\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_9_ȷ��.spr");//"\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_9_ȷ��.spr");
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
                pSelectedTexture, this, menu_selector(KSelPlayer::mainEnterCallback));
        //pLoginItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));//һ����ť
        //pLoginItem->setOrderOfArrival(1);
        //pLoginItem->setScaleX(m_Scalex); //���þ��������ű���
        //pLoginItem->setScaleY(m_Scaley);
        //pLoginItem->setEnabled(false);
    }
    //�½���ɫ
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\spr\\Ui3\\loginui\\saverole\\newrole_9_btn.spr");//"\\spr\\Ui3\\loginui\\saverole\\newrole_9_btn.spr");//"\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_9_�½���ɫ.spr");
    g_StrLower(nSprName);
    CCTexture2D *GameConfig = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                          &nFrams);
    if (GameConfig) {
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
        pGameConfigItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(KSelPlayer::mainNewCallback));
        //pGameConfigItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));//һ����ť
        //pGameConfigItem->setOrderOfArrival(1);
        //pGameConfigItem->setScaleX(m_Scalex); //���þ��������ű���
        //pGameConfigItem->setScaleY(m_Scaley);
    }
    //ɾ����ɫ
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\spr\\Ui3\\loginui\\saverole\\delrole_9_btn.spr");//"\\spr\\Ui3\\loginui\\saverole\\delrole_9_btn.spr");//"\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_9_ɾ����ɫ.spr");
    g_StrLower(nSprName);
    CCTexture2D *Rep = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (Rep) {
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
        pOpenRepItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pDisabledTexture,
                pSelectedTexture, this, menu_selector(KSelPlayer::mainDelCallback));
        //pOpenRepItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));//һ����ť
        //pOpenRepItem->setOrderOfArrival(1);
        //pOpenRepItem->setScaleX(m_Scalex); //���þ��������ű���
        //pOpenRepItem->setScaleY(m_Scaley);
    }
    //ȡ�� �˵���½����
    nFrams = 0;
    t_sprintf(nSprName, "%s",
              "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_9_ȡ��.spr");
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
                pSelectedTexture, this, menu_selector(KSelPlayer::mExit));
        //pCancelItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));//һ����ť
        //pCancelItem->setScaleX(m_Scalex); //���þ��������ű���
        //pCancelItem->setScaleY(m_Scaley);
        //pCancelItem->setOrderOfArrival(1);
    }
    CCSprite *bgSprite = CCSprite::create("loginbg_2-9.jpg");//��½����
    float winw = visibleSize.width;   //��ȡ��Ļ���
    float winh = visibleSize.height;  //��ȡ��Ļ�߶�
    float spx = bgSprite->getTextureRect().getMaxX();
    float spy = bgSprite->getTextureRect().getMaxY();
    bgSprite->setScaleX(winw / spx); //���þ��������ű���
    bgSprite->setScaleY(winh / spy);
    bgSprite->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
    m_sprCount++;
    this->addChild(bgSprite, 0, m_sprCount);
    //���涯��Ч��
    //t_sprintf(nSprName,"\\spr\\Ui3\\loginui\\uidonghua\\yezi.spr");
    m_sprCount++;
    yeziSpr = KuiShowSprite::create("\\spr\\Ui3\\loginui\\uidonghua\\yezi.spr",
                                    visibleSize.width / 2 - 400, 40, this,
                                    callfuncN_selector(KSelPlayer::closeYeziSprPad));
    ((KuiShowSprite *) yeziSpr)->setShowVisible(true);
    ((KuiShowSprite *) yeziSpr)->setUpTime(true);
    this->addChild(yeziSpr, 10);

    /* CCTexture2D *bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
     if  (bgCur)
     {
        CCSprite *ySprite=CCSprite::createWithTexture(bgCur);
        ySprite->setPosition(ccp(visibleSize.width/2 + origin.x-100, visibleSize.height/2 + origin.y));

        //float winw = visibleSize.width;   //��ȡ��Ļ���
        //float winh = visibleSize.height;  //��ȡ��Ļ�߶�
        //float spx  = bgSprite->getTextureRect().getMaxX();
        //float spy  = bgSprite->getTextureRect().getMaxY();
        //ySprite->setScaleX(winw/spx); //���þ��������ű���
        //ySprite->setScaleY(winh/spy);

        m_sprCount++;
        this->addChild(ySprite,2,m_sprCount);
        char nySprFilePath[64]={0};
        CCAnimation*animation = CCAnimation::create();//����һ������
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        for (int i=0;i<nFrams;i++)
        {
            t_sprintf(nySprFilePath,"%u-%d",nFielpahtdwid,i);
            //ccMessageBox_new(nSprFilePath,"animation");
            animation->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
        }
        //���ö���֡��ʱ����
        animation->setDelayPerUnit(0.10f);
        //���ò���ѭ�� һֱ���� Ϊ-1
        animation->setLoops(-1);
        //���ö���������ָ�����һ֡ setRestoreOriginalFrame
        animation->setRestoreOriginalFrame(TRUE);
        // ����һ����Զѭ���Ķ���
        animate = CCAnimate::create(animation);
        //CCRepeatForever* forever = CCRepeatForever::create(animate);
        if (ySprite)
           ySprite->runAction(CCSequence::create(animate,CCCallFunc::create(this, callfunc_selector(KSelPlayer::finish)),NULL));
     }
     */
    // create menu, it's an autorelease object
    CCMenu *pMenu = NULL;
    if (Login && Cancel) {
        /*pLoginItem->setPositionX(testSprite->getPositionX()-75);
        pLoginItem->setPositionY(testSprite->getPositionY()-80); //ȷ�ϰ�ť
        pCancelItem->setPositionX(testSprite->getPositionX()+75);//�ı䰴ť
        pCancelItem->setPositionY(testSprite->getPositionY()-80);*/
        pMenu = CCMenu::create(pLoginItem, pGameConfigItem, pOpenRepItem, pCancelItem, NULL);
        //pMenu->alignItemsInRows(1,2,3,4,NULL);     //����һ��
        //pMenu->alignItemsVertically();             //�������� alignItemsHorizontally
        pMenu->alignItemsHorizontally();             //�������� Ĭ�ϼ����kDefaultPadding=5??
        pMenu->alignItemsHorizontallyWithPadding(5);//ָ������??
        //pMenu->alignItemsVertically();             //Ĭ�ϼ��Ҳ��kDefaultPadding=5?
        //pMenu->alignItemsInRows(3,2,1,NULL);  ?
        //pMenu->alignItemsVerticallyWithPadding(20);//ָ�����
        pMenu->setPosition(ccp(246, 40));//CCPointMake(0,0)
        m_sprCount++;
        SelbgSprite->addChild(pMenu, 2, m_sprCount);
    }
    //CCSpriteFrameCache
    //CCTextureCache ������
    /*

    void addSpriteFramesWithFile(const char *pszPlist)
    ����һ��.plist�ļ���Ӷ������֡�� һ���������Զ����ء��������ƽ���.plist��׺���滻Ϊ.png����ɡ�
    void addSpriteFramesWithFile(const char* plist, const char* textureFileName)
    ��ͨ��һ��.plist�ļ���Ӷ������֡�������뱻�����ľ���֡��ϡ�
    void addSpriteFramesWithFile(const char *pszPlist, CCTexture2D *pobTexture)
    ��ͨ��һ��.plist�ļ���Ӷ������֡�������뱻�����ľ���֡��ϡ�
    void addSpriteFrame(CCSpriteFrame *pobFrame, const char *pszFrameName)
    ��ͨ���������������һ������֡�� ��������Ѿ����ڣ���ôԭ�����Ƶ����ݽ����µ������
    */
    /*
    float winw = visibleSize.width;   //��ȡ��Ļ���
    float winh = visibleSize.height;  //��ȡ��Ļ�߶�
    float spx = testSprite->getTextureRect().getMaxX();
    float spy = testSprite->getTextureRect().getMaxY();
    testSprite->setScaleX(winw/spx);  //���þ��������ű���
    testSprite->setScaleY(winh/spy);
    */
    //this->draw();

    if (m_nNumRole > 0) {//�����ɫ������� �Ϳ�ʼ��������
        static const char *pszAttribute[series_num] = {"��", "ľ", "ˮ", "��", "��"};
        static const char *pszGender[2] = {"��", "Ů"};
        for (int i = 0; i < m_nNumRole; ++i) {
            char nInfo[64] = {0};
            char szFileName[128] = {0};
            t_sprintf(nCurRoleList[i].Name, "%s", m_RoleList[i].Name);       //����
            nCurRoleList[i].nLevel = m_RoleList[i].nLevel;
            nCurRoleList[i].Attribute = m_RoleList[i].Attribute;
            nCurRoleList[i].Gender = m_RoleList[i].Gender;
            t_sprintf(nInfo, "%d ��", m_RoleList[i].nLevel);             //�ȼ�
            m_Gender[i] = m_RoleList[i].Gender;        //�Ա�
            m_Attribute[i] = m_RoleList[i].Attribute;     //��������
            GetRoleImageName(szFileName, m_szPlayerImgPrefix, m_RoleList[i].Gender,
                             m_RoleList[i].Attribute, 2);//2 ��ɫ���� 0ѡ�� 1Ϊһ�Թ��ɶ���
            nFrams = 0;
            g_StrLower(szFileName);
            //��ɫ1
            if (i == 0) {
                CCTexture2D *RoleCura = _getinidata.findinidata_new(szFileName, 0, &m_nWidth,
                                                                    &m_nHeight, &nFrams);
                CCSprite *RoleSpritea = NULL;
                if (RoleCura) {
                    RoleSpritea = CCSprite::createWithTexture(RoleCura);
                    RoleSpritea->setPosition(ccp(visibleSize.width / 2 + origin.x - 210,
                                                 visibleSize.height / 2 + origin.y + 40));
                    //RoleSpritea->setScaleX(m_Scalex); //���þ��������ű���
                    //RoleSpritea->setScaleY(m_Scaley); SelbgSprite
                    m_sprCount++;
                    this->addChild(RoleSpritea, 2, 1000);
                    CCString *msg = CCString::createWithFormat("%s\n %s,%s,%s", translate(
                            nCurRoleList[i].Name).c_str(), pszGender[m_Gender[i]],
                                                               translate(nInfo).c_str(),
                                                               pszAttribute[m_Attribute[i]]);
                    pRoela->setPosition(ccp(visibleSize.width / 2 + origin.x - 210,
                                            visibleSize.height / 2 + origin.y - 175));
                    pRoela->setString(msg->getCString());//����
                    ccColor3B nColor = {255, 255, 0};
                    pRoela->setColor(nColor);
                    this->addChild(pRoela, 2);
                }
                char nySprFilePath[64] = {0};
                CCAnimation *animation = CCAnimation::create();//����һ������
                DWORD nFielpahtdwid = g_FileName2Id(szFileName);
                int j;
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animation->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animation->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animation->setLoops(-1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animation->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                Roleanimatea = CCAnimate::create(animation);
                //���붯������
                //t_sprintf(nySprFilePath,"%u",nFielpahtdwid);
                CCAnimationCache::sharedAnimationCache()->addAnimation(animation, "0_2");
                //CCRepeatForever* forever = CCRepeatForever::create(animate);

                GetRoleImageName(szFileName, m_szPlayerImgPrefix, m_RoleList[i].Gender,
                                 m_RoleList[i].Attribute, 0);
                g_StrLower(szFileName);
                _getinidata.findinidata_new(szFileName, 0, &m_nWidth, &m_nHeight, &nFrams);
                CCAnimation *animationb = CCAnimation::create();//����һ������
                nFielpahtdwid = g_FileName2Id(szFileName);
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animationb->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animationb->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animationb->setLoops(-1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animationb->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                //Roleanimatea = CCAnimate::create(animationb);
                //���붯������
                //t_sprintf(nySprFilePath,"%u",nFielpahtdwid);
                CCAnimationCache::sharedAnimationCache()->addAnimation(animationb, "0_0");

                GetRoleImageName(szFileName, m_szPlayerImgPrefix, m_RoleList[i].Gender,
                                 m_RoleList[i].Attribute, 1);
                g_StrLower(szFileName);
                _getinidata.findinidata_new(szFileName, 0, &m_nWidth, &m_nHeight, &nFrams);
                CCAnimation *animationc = CCAnimation::create();//����һ������
                nFielpahtdwid = g_FileName2Id(szFileName);
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animationc->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animationc->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animationc->setLoops(1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animationc->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                //Roleanimatea = CCAnimate::create(animationb);
                //���붯������
                CCAnimationCache::sharedAnimationCache()->addAnimation(animationc, "0_1");

                if (RoleSpritea)
                    RoleSpritea->runAction(CCSequence::create(Roleanimatea, CCCallFunc::create(this,
                                                                                               callfunc_selector(
                                                                                                       KSelPlayer::finish)),
                                                              NULL));

                //RoleSpritea->getBoundingBox();
                //CCMenuItemSprite* sprite2 = CCMenuItemSprite::create(RoleSpritea, RoleSpritea, this, menu_selector(KuiSelNativePlace::finish));
                //CCMenu* dddmenu = CCMenu::create(sprite2, NULL);
                //dddmenu->alignItemsVerticallyWithPadding(100);
                //dddmenu->setPosition(ccp(size.width / 2, size.height / 2));
            }
            //��ɫ2
            if (i == 1) {
                CCTexture2D *RoleCurb = _getinidata.findinidata_new(szFileName, 0, &m_nWidth,
                                                                    &m_nHeight, &nFrams);
                CCSprite *RoleSpriteb = NULL;
                if (RoleCurb) {
                    RoleSpriteb = CCSprite::createWithTexture(RoleCurb);
                    RoleSpriteb->setPosition(ccp(visibleSize.width / 2 + origin.x,
                                                 visibleSize.height / 2 + origin.y + 40));
                    //RoleSpriteb->setScaleX(m_Scalex); //���þ��������ű���
                    //RoleSpriteb->setScaleY(m_Scaley);
                    m_sprCount++;
                    this->addChild(RoleSpriteb, 2, 999);
                    CCString *msg = CCString::createWithFormat("%s\n %s,%s,%s", translate(
                            nCurRoleList[i].Name).c_str(), pszGender[m_Gender[i]],
                                                               translate(nInfo).c_str(),
                                                               pszAttribute[m_Attribute[i]]);
                    pRoelb->setPosition(ccp(visibleSize.width / 2 + origin.x,
                                            visibleSize.height / 2 + origin.y - 175));
                    pRoelb->setString(msg->getCString());
                    ccColor3B nColor = {255, 255, 0};
                    pRoelb->setColor(nColor);
                    this->addChild(pRoelb, 2);
                }
                char nySprFilePath[64] = {0};
                CCAnimation *animation = CCAnimation::create();//����һ������
                DWORD nFielpahtdwid = g_FileName2Id(szFileName);
                int j;
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animation->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animation->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animation->setLoops(-1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animation->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                Roleanimateb = CCAnimate::create(animation);
                //���붯������
                CCAnimationCache::sharedAnimationCache()->addAnimation(animation, "1_2");
                //CCRepeatForever* forever = CCRepeatForever::create(animate);

                GetRoleImageName(szFileName, m_szPlayerImgPrefix, m_RoleList[i].Gender,
                                 m_RoleList[i].Attribute, 0);
                g_StrLower(szFileName);
                _getinidata.findinidata_new(szFileName, 0, &m_nWidth, &m_nHeight, &nFrams);
                CCAnimation *animationb = CCAnimation::create();//����һ������
                nFielpahtdwid = g_FileName2Id(szFileName);
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animationb->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animationb->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animationb->setLoops(-1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animationb->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                //Roleanimatea = CCAnimate::create(animationb);
                //���붯������
                //t_sprintf(nySprFilePath,"%u",nFielpahtdwid);
                CCAnimationCache::sharedAnimationCache()->addAnimation(animationb, "1_0");

                GetRoleImageName(szFileName, m_szPlayerImgPrefix, m_RoleList[i].Gender,
                                 m_RoleList[i].Attribute, 1);
                g_StrLower(szFileName);
                _getinidata.findinidata_new(szFileName, 0, &m_nWidth, &m_nHeight, &nFrams);
                CCAnimation *animationc = CCAnimation::create();//����һ������
                nFielpahtdwid = g_FileName2Id(szFileName);
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animationc->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animationc->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animationc->setLoops(1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animationc->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                //Roleanimatea = CCAnimate::create(animationb);
                //���붯������
                CCAnimationCache::sharedAnimationCache()->addAnimation(animationc, "1_1");

                if (RoleSpriteb)
                    RoleSpriteb->runAction(CCSequence::create(Roleanimateb, CCCallFunc::create(this,
                                                                                               callfunc_selector(
                                                                                                       KSelPlayer::finish)),
                                                              NULL));
            }
            //��ɫ3
            if (i == 2) {
                CCTexture2D *RoleCurc = _getinidata.findinidata_new(szFileName, 0, &m_nWidth,
                                                                    &m_nHeight, &nFrams);
                CCSprite *RoleSpritec = NULL;
                if (RoleCurc) {
                    RoleSpritec = CCSprite::createWithTexture(RoleCurc);
                    RoleSpritec->setPosition(ccp(visibleSize.width / 2 + origin.x + 190,
                                                 visibleSize.height / 2 + origin.y + 40));
                    //RoleSpritec->setScaleX(m_Scalex); //���þ��������ű���
                    //RoleSpritec->setScaleY(m_Scaley);
                    m_sprCount++;
                    this->addChild(RoleSpritec, 2, 998);
                    CCString *msg = CCString::createWithFormat("%s\n %s,%s,%s", translate(
                            nCurRoleList[i].Name).c_str(), pszGender[m_Gender[i]],
                                                               translate(nInfo).c_str(),
                                                               pszAttribute[m_Attribute[i]]);
                    pRoelc->setPosition(ccp(visibleSize.width / 2 + origin.x + 190,
                                            visibleSize.height / 2 + origin.y - 175));
                    pRoelc->setString(msg->getCString());
                    ccColor3B nColor = {255, 255, 0};
                    pRoelc->setColor(nColor);
                    this->addChild(pRoelc, 2);
                }
                //CCRect::
                char nySprFilePath[64] = {0};
                CCAnimation *animation = CCAnimation::create();//����һ������
                DWORD nFielpahtdwid = g_FileName2Id(szFileName);
                int j;
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animation->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animation->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animation->setLoops(-1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animation->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                Roleanimatec = CCAnimate::create(animation);
                //���붯������
                CCAnimationCache::sharedAnimationCache()->addAnimation(animation, "2_2");
                //CCRepeatForever* forever = CCRepeatForever::create(animate);

                GetRoleImageName(szFileName, m_szPlayerImgPrefix, m_RoleList[i].Gender,
                                 m_RoleList[i].Attribute, 0);
                g_StrLower(szFileName);
                _getinidata.findinidata_new(szFileName, 0, &m_nWidth, &m_nHeight, &nFrams);
                CCAnimation *animationb = CCAnimation::create();//����һ������
                nFielpahtdwid = g_FileName2Id(szFileName);
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animationb->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animationb->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animationb->setLoops(-1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animationb->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                //Roleanimatea = CCAnimate::create(animationb);
                //���붯������
                //t_sprintf(nySprFilePath,"%u",nFielpahtdwid);
                CCAnimationCache::sharedAnimationCache()->addAnimation(animationb, "2_0");

                GetRoleImageName(szFileName, m_szPlayerImgPrefix, m_RoleList[i].Gender,
                                 m_RoleList[i].Attribute, 1);
                g_StrLower(szFileName);
                _getinidata.findinidata_new(szFileName, 0, &m_nWidth, &m_nHeight, &nFrams);
                CCAnimation *animationc = CCAnimation::create();//����һ������
                nFielpahtdwid = g_FileName2Id(szFileName);
                for (j = 0; j < nFrams; j++) {
                    t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, j);
                    //ccMessageBox_new(nSprFilePath,"animation");
                    animationc->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
                }
                //���ö���֡��ʱ����
                animationc->setDelayPerUnit(0.10f);
                //���ò���ѭ�� һֱ���� Ϊ-1
                animationc->setLoops(1);
                //���ö���������ָ�����һ֡ setRestoreOriginalFrame
                animationc->setRestoreOriginalFrame(TRUE);
                // ����һ����Զѭ���Ķ���
                //Roleanimatea = CCAnimate::create(animationb);
                //���붯������
                CCAnimationCache::sharedAnimationCache()->addAnimation(animationc, "2_1");

                if (RoleSpritec)
                    RoleSpritec->runAction(CCSequence::create(Roleanimatec, CCCallFunc::create(this,
                                                                                               callfunc_selector(
                                                                                                       KSelPlayer::finish)),
                                                              NULL));
            }
        }
    }

    //DrawNode* drawNode = ccDrawNode::create();
    this->scheduleUpdate();  //ң�˸��µ��ú���
    //this->setTouchMode(kCCTouchesOneByOne); //��ֹ��㴥��
    return true;
}

void KSelPlayer::closeYeziSprPad(CCNode *pNode) {

}

//�½�����ɫ
void KSelPlayer::mainNewCallback(CCObject *pSender) {
    int nSel;
    if (GetRoleCount(nSel) < MAX_PLAYER_PER_ACCOUNT) {//���½�����ɫ����
        CCDirector::sharedDirector()->replaceScene(KuiSelNativePlace::scene());
    }
}

int KSelPlayer::GetRoleCount(int &nAdviceChoice) {
    nAdviceChoice = 0;
    if (m_ClientChoices.szProcessingRoleName[0]) {
        for (int i = 0; i < m_nNumRole; ++i) {
            //if (strcmp(m_ClientChoices.szProcessingRoleName, m_RoleList[i].Name) == 0)
            if (g_StrCmp(m_ClientChoices.szProcessingRoleName, m_RoleList[i].Name)) {
                nAdviceChoice = i;
                break;
            }
        }
    }
    return m_nNumRole;
}

//ɾ����ɫ
void KSelPlayer::mainDelCallback(CCObject *pSender) {
    if (nAcclient) //fix by tuanln mo tinh nang xoa nhan vat
    {
        nAcclient->Cleanup();
        m_bIsClientConnecting=false;
    }

    CCDirector::sharedDirector()->replaceScene(KUpdateLayer::scene());
}

//������Ϸ
void KSelPlayer::mainEnterCallback(CCObject *pSender) {//
    if (nAcclient/* && g_pClient*/) {
        if (pSender)
            ((CCMenuItemImage *) pSender)->setEnabled(false);

        EnterGame();
    }
}

//ѭ�������麯�� Ĭ���Զ�����
void KSelPlayer::update(float delta) {
    size_t nSize = 0;
    const char *pBuffer = NULL;
    if (m_bIsClientConnecting) { //�˺ŷ�����
        while (true) {
            if (!nAcclient)
                break;
            //����ѭ���ӷ�������ȡ����С��
            nSize = 0;
            pBuffer = NULL;

            pBuffer = (const char *) nAcclient->GetPackFromServer(nSize);
            if (!(pBuffer && nSize))
                break;
            PROTOCOL_MSG_TYPE *pMsg = (PROTOCOL_MSG_TYPE *) pBuffer;
            PROTOCOL_MSG_TYPE Msg = *pMsg;  //Э��ͷ
            //CCAssert(Msg > s2c_multiserverbegin || Msg < s2c_end,"");
            if (Msg == s2c_login || Msg == s2c_roleserver_getrolelist_result ||
                Msg == s2c_notifypl_ayerlogin_hfkqotivbhd || Msg == s2c_rolenewdelresponse)
                AcceptNetMsg(pMsg);
        }
    }
    //----����������Ϸ������������----
    if (/*m_bIsGameSevConnecting && */g_pClient) {
        while (true) {
            if (!g_pClient)    //GS�����ݰ�
                break;
            //����ѭ���ӷ�������ȡ����С��
            nSize = 0;
            pBuffer = NULL;
            pBuffer = (const char *) g_pClient->GetPackFromServer(nSize);

            if (!(pBuffer && nSize))
                break;
            PROTOCOL_MSG_TYPE *pMsg = (PROTOCOL_MSG_TYPE *) pBuffer; //��ǰ��

            while (pMsg < (PROTOCOL_MSG_TYPE *) (pBuffer + nSize)) {//˧ѡ���ݰ�
                PROTOCOL_MSG_TYPE Msg = *pMsg;
                // ���������Э��
                if (Msg == s2c_notifyplayerexchange) {//ת����ͼ��ת��
                    //ProcessSwitchGameSvrMsg(pMsg);
                    break;
                } else if (g_pCoreShell) {
                    if (Msg <= s2c_clientbegin || Msg >= s2c_end ||
                        g_pCoreShell->GetProtocolSize(Msg) == 0)
                        break;

                    g_pCoreShell->NetMsgCallbackFunc(pMsg);          //���ܴӷ�����������Э����Ϣ

                    if (g_pCoreShell->GetProtocolSize(Msg) > 0)
                        pMsg = (PROTOCOL_MSG_TYPE *) (((char *) pMsg) +
                                                      g_pCoreShell->GetProtocolSize(Msg));
                    else //û�����Ƴ��ȵ� -1
                        pMsg = (PROTOCOL_MSG_TYPE *) (((char *) pMsg) + PROTOCOL_MSG_SIZE +
                                                      (*(unsigned short *) (((char *) pMsg) +
                                                                            PROTOCOL_MSG_SIZE)));
                }
            }
        }
    }
}

CCRect KSelPlayer::getRect(CCNode *pNode) {
    CCRect rc;
    rc.origin = pNode->getPosition();
    rc.size = pNode->getContentSize();
    rc.origin.x -= 50;//rc.size.width;
    rc.origin.y -= 80;//rc.size.height;
    rc.size.width /= 6;
    rc.size.height /= 4;
    //CCSize s = pNode->getContentSize();
    //return CCRectMake(-s.width / 2, -s.height / 2, s.width, s.height);
    return rc;
}

void KSelPlayer::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags) {
    //if  (yeziSpr)
    //	((KuiShowSprite*)yeziSpr)->draw_new();

    if (m_Result != LL_R_NOTHING) {
        if (nAcclient) {
            m_bIsPlayerInGame = false;
            m_bIsClientConnecting = false;
            nAcclient->setBreakTheead(true);
            nAcclient->setBufferEmpty();
            nAcclient->Cleanup();
        }

        if (g_pClient) {
            g_pClient->setBreakTheead(true);
            m_bIsPlayerInGame = false;
            m_bIsGameSevConnecting = false;
            g_pClient->setBufferEmpty();
            g_pClient->Cleanup();

            delete g_pClient;
            g_pClient = NULL;
        }
        if (m_Result == LL_R_INVALID_PROTOCOLVERSION) {//�汾����
            char str[128];
            t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //this->addChild(KuiWarnInfo::ccMessageBox_new("�汾����","��ʾ"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        }
        CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
        return;
    }

    if (m_Status == LL_S_ENTERING_GAME) {//������ת����
        //CCDirector::sharedDirector()->replaceScene(KTranSence::scene());
        CCDirector::sharedDirector()->replaceScene(KgameWorld::scene());
        return;
    }
}

//
bool KSelPlayer::isFileExist(const char *pFileName) {
    if (!pFileName) return false;
    //strFilePathName is :/data/data/ + package name
    std::string filePath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();

    filePath += pFileName;

    FILE *fp = fopen(filePath.c_str(), "r");
    if (fp) {
        fclose(fp);
        fp = NULL;
        return true;
    }
    return false;
}

void KSelPlayer::copyData(const char *pFileName) {
    std::string strPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(pFileName);
    ssize_t len = 0;
    unsigned char *data = NULL;
    data = CCFileUtils::sharedFileUtils()->getFileData(strPath.c_str(), "r", &len);
    std::string destPath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();
    destPath += pFileName;
    FILE *fp = fopen(destPath.c_str(), "w+");
    fwrite(data, sizeof(unsigned char), len, fp);
    fclose(fp);
    fp = NULL;
    delete[] data;
    data = NULL;
}

// default implements are used to call script callback if exist
void KSelPlayer::onTouchesBegan(CCSet *pTouches, CCEvent *pEvent) {
    if (clicked) {
        clicked = false;
        MessageBox("˫��", "����");
    } else {
        //��ʱ0.25sִ�У�ע������0.25s����ʱ������clicked�Ѿ�Ϊtrue����??
        //���������������ٴ�click����ô��ִ�������˫���¼�������??
        //������ô��ִ������Ļص������ˣ��������¼�?
        scheduleOnce(schedule_selector(KSelPlayer::CheckClick), 0.25f);
        clicked = false;
        //��ʱ��
        //this->schedule(schedule_selector(LoginScenes::movebd));
    }
}

void KSelPlayer::CheckClick(float tt) {
    if (clicked) {//����
        clicked = false;
        MessageBox("����", "����");
    }
}

void KSelPlayer::onTouchesMoved(CCSet *pTouches, CCEvent *pEvent) {

}

void KSelPlayer::onTouchesEnded(CCSet *pTouches, CCEvent *pEvent) {
    CCSetIterator it = pTouches->begin();
    CCTouch *touch = (CCTouch *) (*it);
    //containsPoint(convertTouchToNodeSpaceAR(touch))
    CCPoint location = touch->getLocation();//Ŀ�ĵ�����?��Ļ�����
    RoleNodea = (CCSprite *) this->getChildByTag(1000);
    RoleNodeb = (CCSprite *) this->getChildByTag(999);
    RoleNodec = (CCSprite *) this->getChildByTag(998);
    char nRoleInfo[128] = {0};
    if (RoleNodea) {
        if (getRect(RoleNodea).containsPoint(location)) {
            m_CurSelIndex = 0;
            if (m_CurSelIndex == 0) {//ԭ���͵���0 ��ɫ��
                actionManager->removeAllActionsFromTarget(RoleNodea);
                //RoleNodea->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimationCache::sharedAnimationCache()->animationByName("0_1"))));
                RoleNodea->runAction(CCSequence::create(CCAnimate::create(
                        CCAnimationCache::sharedAnimationCache()->animationByName("0_1")),
                                                        CCCallFunc::create(this, callfunc_selector(
                                                                KSelPlayer::finish)), NULL));
                if (RoleNodeb) {
                    actionManager->removeAllActionsFromTarget(RoleNodeb);
                    RoleNodeb->runAction(CCSequence::create(CCAnimate::create(
                            CCAnimationCache::sharedAnimationCache()->animationByName("1_2")), NULL,
                                                            NULL));
                }
                if (RoleNodec) {
                    actionManager->removeAllActionsFromTarget(RoleNodec);
                    RoleNodec->runAction(CCSequence::create(CCAnimate::create(
                            CCAnimationCache::sharedAnimationCache()->animationByName("2_2")), NULL,
                                                            NULL));
                }
            }
            //EnterGame();
        }
    }


    if (RoleNodeb) {
        if (getRect(RoleNodeb).containsPoint(location)) {
            m_CurSelIndex = 1;
            if (m_CurSelIndex == 1) {//ԭ���͵���0 ��ɫ��
                actionManager->removeAllActionsFromTarget(RoleNodeb);
                //RoleNodea->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimationCache::sharedAnimationCache()->animationByName("0_1"))));
                RoleNodeb->runAction(CCSequence::create(CCAnimate::create(
                        CCAnimationCache::sharedAnimationCache()->animationByName("1_1")),
                                                        CCCallFunc::create(this, callfunc_selector(
                                                                KSelPlayer::finish)), NULL));
                if (RoleNodea) {
                    actionManager->removeAllActionsFromTarget(RoleNodea);
                    RoleNodea->runAction(CCSequence::create(CCAnimate::create(
                            CCAnimationCache::sharedAnimationCache()->animationByName("0_2")), NULL,
                                                            NULL));
                }
                if (RoleNodec) {
                    actionManager->removeAllActionsFromTarget(RoleNodec);
                    RoleNodec->runAction(CCSequence::create(CCAnimate::create(
                            CCAnimationCache::sharedAnimationCache()->animationByName("2_2")), NULL,
                                                            NULL));
                }
            }

            //EnterGame();
        }
    }


    if (RoleNodec) {
        if (getRect(RoleNodec).containsPoint(location)) {
            m_CurSelIndex = 2;
            if (m_CurSelIndex == 2) {//ԭ���͵���0 ��ɫ��
                actionManager->removeAllActionsFromTarget(RoleNodec);
                //RoleNodea->runAction(CCRepeatForever::create(CCAnimate::create(CCAnimationCache::sharedAnimationCache()->animationByName("0_1"))));
                RoleNodec->runAction(CCSequence::create(CCAnimate::create(
                        CCAnimationCache::sharedAnimationCache()->animationByName("2_1")),
                                                        CCCallFunc::create(this, callfunc_selector(
                                                                KSelPlayer::finish)), NULL));
                if (RoleNodea) {
                    actionManager->removeAllActionsFromTarget(RoleNodea);
                    RoleNodea->runAction(CCSequence::create(CCAnimate::create(
                            CCAnimationCache::sharedAnimationCache()->animationByName("0_2")), NULL,
                                                            NULL));
                }
                if (RoleNodeb) {
                    actionManager->removeAllActionsFromTarget(RoleNodeb);
                    RoleNodeb->runAction(CCSequence::create(CCAnimate::create(
                            CCAnimationCache::sharedAnimationCache()->animationByName("1_2")), NULL,
                                                            NULL));
                }
            }
            //EnterGame();
        }
    }
}

void KSelPlayer::finish() {
    CCAnimation *nCurAnimat = NULL;
    if (m_CurSelIndex == 0) {
        //actionManager->removeAllActionsFromTarget(RoleNodea);
        nCurAnimat = CCAnimationCache::sharedAnimationCache()->animationByName("0_0");
        if (nCurAnimat)
            RoleNodea->runAction(CCSequence::create(CCAnimate::create(nCurAnimat), NULL, NULL));
    }

    if (m_CurSelIndex == 1) {
        //actionManager->removeAllActionsFromTarget(RoleNodeb);
        nCurAnimat = CCAnimationCache::sharedAnimationCache()->animationByName("1_0");
        if (nCurAnimat)
            RoleNodeb->runAction(CCSequence::create(CCAnimate::create(nCurAnimat), NULL, NULL));
    }

    if (m_CurSelIndex == 2) {
        //actionManager->removeAllActionsFromTarget(RoleNodec);
        nCurAnimat = CCAnimationCache::sharedAnimationCache()->animationByName("2_0");
        if (nCurAnimat)
            RoleNodec->runAction(CCSequence::create(CCAnimate::create(nCurAnimat), NULL, NULL));
    }

}

void KSelPlayer::onTouchesCancelled(CCSet *pTouches, CCEvent *pEvent) {

}

void KSelPlayer::mExit(CCObject *pSender) {

    if (nAcclient) {//�Ͽ�����
        m_bIsClientConnecting = false;
        m_bIsPlayerInGame = false;
        nAcclient->Cleanup();
        nAcclient->setBreakTheead(true);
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
    //�˵� ��ʼ��½����
    CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
}

void KSelPlayer::GetRoleImageName(char *pszName, const char *pszPrefix, unsigned char bGender,
                                  unsigned char bAttribute, int nIndex) {
    //CCAssert(pszName && bAttribute >= series_metal && bAttribute < series_num,"");
    if (!pszName || bAttribute < series_metal || bAttribute >= series_num)
        return;

    static const char *pszAttribute[series_num] = {"��", "ľ", "ˮ", "��", "��"};
    static const char *pszGender[2] = {"��", "Ů"};
    t_sprintf(pszName, "%s_%s_%s_%d.spr", pszPrefix, pszAttribute[bAttribute],
              (bGender ? pszGender[1] : pszGender[0]),
              nIndex);  //spr��ʽ ���� ����spr  ��ɫ_ϵ_�Ա�_�Ա����
}

void KSelPlayer::AcceptNetMsg(void *pMsgData) //ѭ�����ܴ�����Ϣ
{
    if (pMsgData == NULL)  //���ݰ�Ϊ�� �򷵻�
        return;
    //ccMessageBox_new("�ص��ɹ�","GetPackFromServer");
    switch (m_Status)       //�������ݰ���ʶ����
    {
        case LL_S_ACCOUNT_CONFIRMING:  //�˺���֤
            //ProcessAccountLoginResponse((KLoginStructHead*) (((char*)pMsgData) + PROTOCOL_MSG_SIZE));
            break;
        case LL_S_WAIT_ROLE_LIST:      //�ȴ���ɫ�嵥
            //ProcessRoleListResponse((TProcessData*)pMsgData);   //����Э���ɫ��Ϣ
            break;
        case LL_S_CREATING_ROLE:       //������ɫ
            //ProcessCreateRoleResponse((tagNewDelRoleResponse*)pMsgData); //������ɫ
            break;
        case LL_S_DELETING_ROLE:       //ɾ����ɫ
            //ProcessDeleteRoleResponse((tagNewDelRoleResponse*)pMsgData);
            break;
        case LL_S_WAIT_TO_DEL:         //�Ѿ�ȡ���ȴ� ɾ����ɫ
            //ProcessGetRoleResponse((tagNotifyPlayerLogin*)pMsgData);
            break;
        case LL_S_WAIT_TO_LOGIN_GAMESERVER:  //�ȴ����ӵ�������
            ProcessToLoginGameServResponse(
                    (tagNotifyPlayerLogin *) pMsgData); //�������ӵ��������ĺ���
            break;
    }
}

//--------------------------------------------------------------------------
//	���ܣ�׼����½��Ϸ����������Ӧ---�����߳̽Ӱ�-������ �հ�
//	״̬�л���LL_S_WAIT_TO_LOGIN_GAMESERVER -> LL_S_ENTERING_GAME
//--------------------------------------------------------------------------
void KSelPlayer::ProcessToLoginGameServResponse(tagNotifyPlayerLogin *pResponse) {
    char str[128] = {0};
    //ccMessageBox_new("�հ��ɹ�","��ʾ");
    if (pResponse->cProtocol == s2c_notifypl_ayerlogin_hfkqotivbhd)  ///bishop ��������Э��ͷ
    {
        char pzAc[32] = {0};
        for (int k = 0; k < 32; k++) {
            pzAc[k] = ~m_ClientChoices.Account[k];
        }

        if (!pResponse->bPermit && (pResponse->nIPAddr == 0 || pResponse->nPort == 0)) {
            m_Result = LL_R_OPNE_ACCOUNT; //���� ���ڳ��Դ��˺�

            t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_SERVER_BUSY"].c_str()).c_str());

            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //	this->addChild(KuiWarnInfo::ccMessageBox_new("��ǰ����������Ԥ������ɫ״̬,���ܵ�½","��ʾ"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
            return;
        }

        if (!pResponse->bPermit) {
            //ReturnToIdle();
            m_Result = LL_R_OPNE_ACCOUNT; //���� ���ڳ��Դ��˺�
            //ccMessageBox_new("���ڳ��Դ��˺�","��ʾ:");
            t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_ACCOUNT_LOCKED"].c_str()).c_str());

            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //this->addChild(KuiWarnInfo::ccMessageBox_new("���ڳ��Դ��˺�","��ʾ"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
            return;
        }
        //��ʼ���Ԥ��������ɫ
        /*if (pInfo->ProtocolVersion==0)
            {
#ifdef WIN32
                ccMessageBox_new("��ǰ����������Ԥ������ɫ״̬,���ܵ�½","��ʾ:");
#else
                ccMessageBox_new(UTEXT("��ǰ����������Ԥ������ɫ״̬,���ܵ�½",1).c_str(),UTEXT("��ʾ:",1).c_str());
#endif
                return;
            }*/
        /*if (strcmp((const char*)pResponse->szRoleName, m_ClientChoices.szProcessingRoleName) == 0
            && strcmp((const char*)pResponse->szAccountName, pzAc) == 0)*/
        if (g_StrCmp((const char *) pResponse->szRoleName, m_ClientChoices.szProcessingRoleName) &&
            g_StrCmp((const char *) pResponse->szAccountName, pzAc)) {
            // g_NetConnectAgent.UpdateClientRequestTime(true); //ʱ�����
            if (NULL == g_pClient) {
                const size_t bufferSize = 1024;   //Scoket���������Ĵ�С ������ڴ�(m_bufferSize > 0) ? m_bufferSize : (1024*64);
                const size_t bufferSize_Cache = 1024 * 512; //������ڴ� ���� �Ӱ��Ļ����С
                const size_t maxFreeBuffers = 1024;        //Scoket����������
                const size_t maxFreeBuffers_Cache = 2;        //���� �Ӱ��Ļ��� ����������
                g_pClient = new CGameClient(maxFreeBuffers, maxFreeBuffers_Cache, bufferSize_Cache,
                                            bufferSize, 1); //2,2   8
            }
            if (g_pClient) {   // (const unsigned char*)&pResponse->nIPAddr
                const unsigned char *pIpAddress = (const unsigned char *) &pResponse->nIPAddr;
                char Address[128] = {0}; //IP��ַ
                t_sprintf(Address, "%d.%d.%d.%d", pIpAddress[0], pIpAddress[1], pIpAddress[2],
                          pIpAddress[3]);
                //  ccMessageBox_new(Address,"��ʼ���ӷ�����..!");
                if (g_pClient->FsGameServerConnectTo(Address, pResponse->nPort)) {
                    //	ccMessageBox_new(Address,"���ӷ������ɹ�!");
                    g_pClient->setBreakTheead(false);
                    g_pClient->Startup();
                    m_bIsGameSevConnecting = true;                 //�������Ѿ�����
                    g_pClient->setSocketStates(true);            //�����Ѿ�����
                    tagLogicLogin ll;
                    ll.cProtocol = c2s__loginfs_kfjghtueodnchsf; //֪ͨGS��������ʼ��½	  ��ֵ������źŸ���ɫ

                    GUID *pGuid = &pResponse->guid;//��������Ψһ�ı�ʾ
                    memcpy(&ll.guid, pGuid, sizeof(GUID));
                    //ll.model = 0;
                    if (!g_pClient->SendPackToServer(&ll, sizeof(tagLogicLogin))) {
                        m_Result = LL_R_CONNECT_SERV_BUSY; //���� ���ڳ��Դ��˺�
                        g_pClient->setBreakTheead(true);
                        g_pClient->setBufferEmpty();
                        g_pClient->Cleanup();

                        t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());

                        this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
                        //	this->addChild(KuiWarnInfo::ccMessageBox_new("���ӷ�����ʧ��","��ʾ"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
                        return;
                    }
                    //��ʼ�Ͽ����ص�����
                    if (nAcclient) {
                        m_bIsClientConnecting = false;
                        nAcclient->Cleanup(true); //ֻɱ���̣߳����Ͽ�����
                        nAcclient->Shutdown();
                        nAcclient->setBreakTheead(true);
                    }
                    m_Status = LL_S_ENTERING_GAME;//���ڽ�����Ϸ��
                    m_Result = LL_R_NOTHING;      //���ӳɹ���
                } else {//����ʧ��
                    m_Result = LL_R_CONNECT_FAILED;
                    t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());

                    this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
                    //	this->addChild(KuiWarnInfo::ccMessageBox_new("���ӷ�����ʧ��","��ʾ"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
                }
            }
            // �Ͽ������ص�����
            //g_NetConnectAgent.DisconnectClient();
        } else {
            //ReturnToIdle();
            m_Result = LL_R_SERVER_SHUTDOWN; //��ʾ��������Ա��������
            t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());

            this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
            //	this->addChild(KuiWarnInfo::ccMessageBox_new("���ӷ�����ʧ��","��ʾ"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
        }
    }
}

void KSelPlayer::EnterGame() {
    if (!isthisVer) {
        m_Result = LL_R_INVALID_PROTOCOLVERSION;
        return;
    }
    if (m_bIsClientConnecting && nAcclient) {//�ʺŷ���������ǿ����õ�
        if (m_Status == LL_S_ROLE_LIST_READY && m_CurSelIndex >= 0 && m_CurSelIndex < m_nNumRole) {
            //ccMessageBox_new("EnterGame","2222");
            tagDBSelPlayer NetCommand;
            NetCommand.cProtocol = c2s_dbplayerselect;
            strcpy(NetCommand.szRoleName, nCurRoleList[m_CurSelIndex].Name);
            nAcclient->SendPackToServer(&NetCommand, sizeof(tagDBSelPlayer));
            //g_NetConnectAgent.UpdateClientRequestTime(false);
            strcpy(m_ClientChoices.szProcessingRoleName, nCurRoleList[m_CurSelIndex].Name);
            m_Status = LL_S_WAIT_TO_LOGIN_GAMESERVER;     //���ӷ�����
            m_Result = LL_R_NOTHING;
        } else {
            m_Result = LL_R_CONNECT_TIMEOUT;
            //m_Result = LL_R_CONNECT_FAILED; //����ʧ�ܣ�
        }
    }
}
