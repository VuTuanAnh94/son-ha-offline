#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuistoreBoxVN.h"
#include "engine/KIniFile.h"
#include "gamecore/CoreShell.h"
//#include "../engine/KPalette.h"
#include "engine/KCodec.h"
#include "engine/KCodecLzo.h"
#include "engine/KFile.h"
#include "engine/KFilePath.h"
#include "engine/KList.h"
#include "engine/KMemBase.h"
#include "engine/KMemClass.h"
#include "engine/KMemStack.h"
#include "engine/KNode.h"
#include "engine/KPakFile.h"
#include "engine/KStrBase.h"
#include "engine/KPakList.h"
#include "engine/XPackFile.h"
#include "gamecore/KItem.h"
#include "gamecore/KPlayer.h"
#include "vn/gameui/KuiItemdescVN.h"
#include "gameui/KuigetMoney.h"
#include "vn/gameui/KuiWarnInfoVN.h"
#include "vn/gamecore/KCoreVN.h"
#include "vn/gameui/KuiLockChestVN.h"
#include "vn/gameui/KuiUnLockChestVN.h"
#include "vn/gameui/KuiDelLockChestVN.h"
#include "vn/gameui/KuiChangeLockChestVN.h"

#include "gameui/KuiItemKuo_old.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuistoreBoxVN::KuistoreBoxVN()
{
    isOpen = false;
    m_bScrolling=false;
//	memset(m_ItemData,0,sizeof(KUiItemdObject) * 60);
    pMoneyLabel       = NULL;
    //pXuLabel          = NULL;
    colorLayer        = NULL;
    //red               = NULL;
    m_ItemData.clear();
    m_nMoney = 0;
    //m_nXu = 0;
    m_nNumObjects = 0;

    m_descPadIsOpen = false;
    m_getmoneyPadIsOpen =false;

    btnBackPic = NULL;
    nstrCurSelItemKey ="";
    m_MovePosX  = 0;

    _m_itemExPadIsOpen =false;
    sItemExLayer=NULL;

    m_savemoneyPadIsOpen = false;
    m_itemLockIsOpen = false;
    oldOpened = 0;
}


KuistoreBoxVN * KuistoreBoxVN::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
    KuistoreBoxVN * popLayer = KuistoreBoxVN::create();

    if (!popLayer)
        return NULL;

    //popLayer->setTitle(title);
    popLayer->addDialogData();
    //设置按钮
    popLayer->setcoloseButton(callbackListener,callfun);
    popLayer->isOpen = true;
    return popLayer;
}



bool KuistoreBoxVN::init()
{
    if ( !CCLayer::init() ){
        return false;
    }

    winSize = CCDirector::sharedDirector()->getWinSize();

    char nSprName[128]={0};
    ZeroMemory(nSprName,sizeof(nSprName));

    t_sprintf(nSprName, "%s", "\\ui\\store\\storebox.spr");

    g_StrLower(nSprName);
    int m_nWidth,m_nHeight,nFrams;
    CCTexture2D *bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo,sizeof(nSprInfo));
    bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
    if (bgCur==NULL)
        return false;
    CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
    ParentNode_Item = spriteBox;
    spriteBox->setPosition(ccp(origin.x+visibleSize.width/2-bgCur->getContentSize().width/2-40,origin.y+visibleSize.height/2));
    //spriteBox->setScale(0.9);
    this->addChild(spriteBox);

    //获得背景图片的大小
    CCSize contentSize = spriteBox->getContentSize();
    m_size = contentSize;
    m_origin_bak=m_origin = spriteBox->getPosition();      //背景的相对整个屏幕的位置
    //colorLayer->setContentSize(contentSize);//设置和窗口的大小
    //开启触摸响应
    this->setTouchEnabled(true);
    this->scheduleUpdate();                   //调用函数
    this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
    return true;
}

void KuistoreBoxVN::addDialogData() {
    if (!g_pCoreShell) return;
    pMoneyLabel = LabelTTF::create("", _language_FontPath, __FontSize);//Arial
    pMoneyLabel->setAnchorPoint(ccp(0, 0));
    //pMoneyLabel->setPosition(ccp(60,128));
    pMoneyLabel->setPosition(ccp(67, 100));
    pMoneyLabel->setColor(ccColor3B::YELLOW);
    ParentNode_Item->addChild(pMoneyLabel, 1);

    m_ItemSize = Size(50, 50);

    ItemlistView = ListView::create();
    ItemlistView->setTouchEnabled(true);
    ItemlistView->setBounceEnabled(true);
  /*  ItemlistView->setBackGroundImage("ui/btn_sel.png");
    ItemlistView->setBackGroundImageScale9Enabled(true);
    ItemlistView->setBackGroundImageOpacity(155);*/
    ItemlistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
    ItemlistView->setSize(Size(m_size.width - 50, m_size.height - 160));
    ItemlistView->setPosition(Size(31, 116));

    ItemlistView->setPropagateTouchEvents(true);//设置拖动不执行回调
    ItemlistView->addEventListenerListView(this, listvieweventselector(KuistoreBoxVN::selectedItemEvent));
    ParentNode_Item->addChild(ItemlistView);

    ccColor4B _ccColor = ccc4(0, 93, 57, 120);
    int nTempColor = 0;

    for (int i = 0; i < CELL_ITEM_COUNT_E_VN; i++)
    {
        Layout* custom_item = Layout::create();
        custom_item->setSize(Size(m_size.width - 40, 57));
        custom_item->setAnchorPoint(ccp(0, 0));

        KuiEffect* ncolorLayer_1 = KuiEffect::create(Vec2(0, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBoxVN::layerCallBakc));
        ncolorLayer_1->setDialogTagKey("color_1");
        ncolorLayer_1->setVisible_e(false);

        KuiEffect* ncolorLayer_2 = KuiEffect::create(Vec2(57, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBoxVN::layerCallBakc));
        ncolorLayer_2->setDialogTagKey("color_2");
        ncolorLayer_2->setVisible_e(false);

        KuiEffect* ncolorLayer_3 = KuiEffect::create(Vec2(57 * 2, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBoxVN::layerCallBakc));
        ncolorLayer_3->setDialogTagKey("color_3");
        ncolorLayer_3->setVisible_e(false);

        KuiEffect* ncolorLayer_4 = KuiEffect::create(Vec2(57 * 3, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBoxVN::layerCallBakc));
        ncolorLayer_4->setDialogTagKey("color_4");
        ncolorLayer_4->setVisible_e(false);

        KuiEffect* ncolorLayer_5 = KuiEffect::create(Vec2(57 * 4, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBoxVN::layerCallBakc));
        ncolorLayer_5->setDialogTagKey("color_5");
        ncolorLayer_5->setVisible_e(false);

        custom_item->addChild(ncolorLayer_1, 1, 1);
        custom_item->addChild(ncolorLayer_2, 1, 2);
        custom_item->addChild(ncolorLayer_3, 1, 3);
        custom_item->addChild(ncolorLayer_4, 1, 4);
        custom_item->addChild(ncolorLayer_5, 1, 5);
        custom_item->setTouchEnabled(true);

        ItemlistView->pushBackCustomItem(custom_item);
    }//end for
}

void KuistoreBoxVN::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
    m_callbackListener = callbackListener;
    m_callfun = callfun;

    char nSprName[128] = { 0 };
    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "\\ui\\store\\btn_get_money.spr");
    g_StrLower(nSprName);
    int m_nWidth, m_nHeight, nFrams;
    CCTexture2D* bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    CCPoint nStartPos;
    nStartPos.x = m_size.width / 2 + 20;
    nStartPos.y = m_size.height / 2;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_ok_btn_confirm_normal = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_ok_btn_confirm_select = CCSprite::createWithTexture(bgCur);
    CCMenuItemSprite* okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuistoreBoxVN::getmoneyCallBackFunc));
    okConfirm->setPosition(ccp(-100, 49));

    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "\\ui\\store\\btn_save_money.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_save_normal = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_save_select = CCSprite::createWithTexture(bgCur);
    CCMenuItemSprite* saveConfirm = CCMenuItemSprite::create(sprite_save_normal, sprite_save_select, this, menu_selector(KuistoreBoxVN::sendMoneyCallBackFunc));
    saveConfirm->setPosition(ccp(0, 49));

    //关闭
    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "\\ui\\item\\btn_close_big.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
    CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuistoreBoxVN::buttonCallBackFunc));
    closeConfirm->setPosition(ccp(0, 0));

    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "\\ui\\store\\btn_change_pass.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_changepass_normal = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_changepass_select = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 2, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_changepass_disable = CCSprite::createWithTexture(bgCur);
    ChangePassConfirm = CCMenuItemSprite::create(sprite_changepass_normal, sprite_changepass_select, sprite_changepass_disable, this, menu_selector(KuistoreBoxVN::ChangeLockCallBackFunc));
    ChangePassConfirm->setPosition(153, 416);

    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "\\ui\\store\\btn_del_pass.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_del_normal = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_del_select = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 2, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_del_disable = CCSprite::createWithTexture(bgCur);
    DelPassConfirm = CCMenuItemSprite::create(sprite_del_normal, sprite_del_select, sprite_del_disable, this, menu_selector(KuistoreBoxVN::DelLockCallBackFunc));
    DelPassConfirm->setPosition(153, 416 - 57 * 1);


    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "\\ui\\store\\btn_create_pass.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_unlock_normal = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_unlock_select = CCSprite::createWithTexture(bgCur);
    UnLockPassConfirm = CCMenuItemSprite::create(sprite_unlock_normal, sprite_unlock_select, NULL, this, menu_selector(KuistoreBoxVN::Lock_Unlock_CallBackFunc));
    UnLockPassConfirm->setPosition(ccp(100, 49));
    UnLockPassConfirm->setTag(CHEST_PW_CREATE);


    CCMenuItemImage* zenConfirm = NULL;
    t_sprintf(nSprName, "\\ui\\store\\btn_arrange.spr");
    g_StrLower(nSprName);
    CCTexture2D* pZhengliTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (pZhengliTexture)
    {
        char nSprFilePath[64] = { 0 };
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

        zenConfirm = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                pSelectedTexture,
                NULL, this, menu_selector(KuistoreBoxVN::zenliCallBackFunc));
        zenConfirm->setPosition(153, 416 - 57 * 2);
    }

    CCMenu* menu = CCMenu::create(okConfirm, closeConfirm, saveConfirm, zenConfirm, ChangePassConfirm, DelPassConfirm, UnLockPassConfirm, NULL);////,quConfirm,qiConfirm,openboxConfirm,ItemGopConfirm
    menu->setPosition(ccp(m_size.width / 2, 20));//菜单位置设置为弹出框左下
    menu->setTag(1009);
    ParentNode_Item->addChild(menu);


    for (int i = 0; i < 6; i++)
    {
        ZeroMemory(nSprName, sizeof(nSprName));
        t_sprintf(nSprName, "\\ui\\store\\btn_%d.spr", i + 1);//"\\spr\\Ui3\\储物箱\\扩展储物箱.spr"
        g_StrLower(nSprName);
        bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
        if (bgCur == NULL)
            return;
        CCSprite* sprite_1_normal = CCSprite::createWithTexture(bgCur);
        bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
        if (bgCur == NULL)
            return;
        CCSprite* sprite_1_select = CCSprite::createWithTexture(bgCur);
        CCMenuItemSprite* store1Confirm = CCMenuItemSprite::create(sprite_1_normal, sprite_1_select, this, menu_selector(KuistoreBoxVN::changeStoreCallBackFunc));
        store1Confirm->setTag(UOC_STORE_BOX + i);
        store1Confirm->setPosition(-152, 416 - 57 * i);
        menu->addChild(store1Confirm);

        if (i == 0)
            changeStoreCallBackFunc(store1Confirm);
    }

}

void  KuistoreBoxVN::changeStoreCallBackFunc(CCObject* pSender)
{
    CCMenuItemSprite* curEx = (CCMenuItemSprite*)pSender;

    if (curEx->getTag() - UOC_STORE_BOX > 0)
    {
        if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExBoxId >= 0)
        {
            if (curEx->getTag() - UOC_STORE_BOX > Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExBoxId)
                return;
        }
        else
            return;
    }



    if (curEx->getTag() == oldOpened)
        return;

    char nSprName[128] = { 0 };
    ZeroMemory(nSprName, sizeof(nSprName));
    int m_nWidth, m_nHeight, nFrams;
    CCTexture2D* bgCur = NULL;
    SPRFRAMSINFO nSprInfo;

    if (oldOpened > 0)
    {
        CCNode* menu = ParentNode_Item->getChildByTag(1009);
        CCMenuItemSprite* oldEx = (CCMenuItemSprite*)menu->getChildByTag(oldOpened);


        // tat hien thi ruong da~ chon
        ZeroMemory(&nSprInfo, sizeof(nSprInfo));
        ZeroMemory(nSprName, sizeof(nSprName));
        t_sprintf(nSprName, "\\ui\\store\\btn_%d.spr", oldOpened - UOC_STORE_BOX + 1);//"\\spr\\Ui3\\储物箱\\扩展储物箱.spr"
        g_StrLower(nSprName);
        bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
        if (bgCur == NULL)
            return;
        CCSprite* sprite_1_normal = CCSprite::createWithTexture(bgCur);
        bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
        if (bgCur == NULL)
            return;
        CCSprite* sprite_1_sel = CCSprite::createWithTexture(bgCur);

        oldEx->setNormalImage(sprite_1_normal);

    }

    // bat hien thi ruong da~ chon

    oldOpened = curEx->getTag();

    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    ZeroMemory(nSprName, sizeof(nSprName));
    t_sprintf(nSprName, "\\ui\\store\\btn_%d.spr", oldOpened - UOC_STORE_BOX + 1);//"\\spr\\Ui3\\储物箱\\扩展储物箱.spr"
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_2_normal = CCSprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
        return;
    CCSprite* sprite_2_sel = CCSprite::createWithTexture(bgCur);

    curEx->setNormalImage(sprite_2_sel);


    if (oldOpened == UOC_EX_BOX1)
        UpdateData(GDI_ITEM_IN_EX_BOX1);
    else if (oldOpened == UOC_EX_BOX2)
        UpdateData(GDI_ITEM_IN_EX_BOX2);
    else if (oldOpened == UOC_EX_BOX3)
        UpdateData(GDI_ITEM_IN_EX_BOX3);
    else
        UpdateData(GDI_ITEM_IN_STORE_BOX);

}
void KuistoreBoxVN::sendMoneyCallBackFunc(CCObject* pSender)
{
    if (m_savemoneyPadIsOpen)
    {
        m_savemoneyPadIsOpen = false;
        this->removeChildByTag(1003, true);
    }
    if (m_getmoneyPadIsOpen)
    {
        m_getmoneyPadIsOpen = false;
        this->removeChildByTag(1002, true);
    }
    if (m_descPadIsOpen)
    {
        m_descPadIsOpen = false;
        this->removeChildByTag(1001, true);
    }
    //1为存钱　０　为取钱
    CCLayer* savemonyLayer = KuigetMoney::create(0, m_nMoney, 1, this, callfuncN_selector(KuistoreBoxVN::closesavemonyPadCallback));
    m_savemoneyPadIsOpen = true;
    this->addChild(savemonyLayer, 2, 1003);
}
void KuistoreBoxVN::closesavemonyPadCallback(CCNode* pNode)
{
    //int nMaxMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
    m_savemoneyPadIsOpen = false;
}
void KuistoreBoxVN::ChangeLockCallBackFunc(CCObject* pSender)
{
    if (m_itemLockIsOpen) return;
    if (_m_itemExPadIsOpen) return;

    CCLayer* savemonyLayer = KuiChangeLockChestVN::create(this, callfuncN_selector(KuistoreBoxVN::CloseLockCallback));
    m_itemLockIsOpen = true;
    this->addChild(savemonyLayer, 2);
}
void KuistoreBoxVN::DelLockCallBackFunc(CCObject* pSender)
{
    if (m_itemLockIsOpen) return;
    if (_m_itemExPadIsOpen) return;

    CCLayer* savemonyLayer = KuiDelLockChestVN::create(this, callfuncN_selector(KuistoreBoxVN::CloseLockCallback));
    m_itemLockIsOpen = true;
    this->addChild(savemonyLayer, 2);
}
void KuistoreBoxVN::Lock_Unlock_CallBackFunc(CCObject* pSender)
{
    if (m_itemLockIsOpen) return;
    if (_m_itemExPadIsOpen) return;

    if (!Player[CLIENT_PLAYER_INDEX].m_nChestPW)
    {//Chua co mat khau ruong
    	CCLayer* savemonyLayer = KuiLockChestVN::create(this, callfuncN_selector(KuistoreBoxVN::CloseLockCallback));
    	m_itemLockIsOpen = true;
    	this->addChild(savemonyLayer, 2);
    }
    else if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
    {//Co mat khau Ruong va dang khoa
    	CCLayer* savemonyLayer = KuiUnLockChestVN::create(this, callfuncN_selector(KuistoreBoxVN::CloseLockCallback));
    	m_itemLockIsOpen = true;
    	this->addChild(savemonyLayer, 2);
    }
    else
    {//Co mat khau ruong va dang mo (goi server khoa ruong)
        SendClientCPLockCmd();
    }
}
void KuistoreBoxVN::CloseLockCallback(CCNode* pNode)
{
    m_itemLockIsOpen = false;
}


void KuistoreBoxVN::UpdateExItem(KUiObjAtRegion* pItem, int bAdd,int exBoxIndex)
{
    if (oldOpened == exBoxIndex)
        UpdateItem(pItem, bAdd);
}

void KuistoreBoxVN::selectedItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{

    /*if (!m_nIstrue)
    {
        ccMessageBox_new("子母袋还没有开启", 0, true);
        return;
    }*/

    if (!pSender) return;

    ListView* listViewEx = static_cast<ListView*>(pSender);

    switch (type)
    {
        case LISTVIEW_ONSELECTEDITEM_START:
        {
            if (!pTouch)  break;

            if (listViewEx)
            {
                touchBeginPos = listViewEx->convertToWorldSpace(Vec2(0, 0));
                int _curSelListIndex = listViewEx->getCurSelectedIndex();
                clearAllColor();
            }

            break;
        }
        case LISTVIEW_ONSELECTEDITEM_END:
        {
            if (!pTouch)  break;

            Vec2 newPos = listViewEx->convertToWorldSpace(Vec2(0, 0));
            float dis = newPos.distance(touchBeginPos);
            if (dis > 10) {//移动中
                touchBeginPos = Vec2(0, 0);
                nstrCurSelItemKey.clear();
                break;
            }


            touchBeginPos = Vec2(0, 0);

            int nCellIndex = listViewEx->getCurSelectedIndex();
            Widget *cell = ItemlistView->getItem(nCellIndex);
            if (!cell) break;
            KuiEffect  *itemBgColor = NULL;
            float nTempOffsetWidth;
            bool isHit = false;
            char nItemKey[64];
            for (int i = 0; i < ITEM_COUNT_E_VN; i++)
            {
                itemBgColor = (KuiEffect  *)cell->getChildByTag(i + 1);
                if (itemBgColor && itemBgColor->isVisible_e())
                {
                    CCPoint point = cell->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));

                    CCRect rect;
                    rect = CCRectMake(57 * i, 0, 57, 57);

                    bool m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
                    if (m_bScrolling)
                    {//点中了背景
                        isHit = true;
                        sprintf(nItemKey, "item_%d", i + 1); //第几个精灵 1 2 3
                        Sprite *_itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
                        if (_itemSpr)
                            _itemSpr->setColor(Color3B::RED);

                        break;
                    }
                }
            }

            if (!isHit) return;

            nstrCurSelItemKey = itemBgColor->getTempString_e();

            Point _posCell = cell->getPosition();
            Point _itemPos = itemBgColor->getDialogPosition();

            CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
            KUiItemdObject nTempItemData;
            ZeroMemory(&nTempItemData, sizeof(nTempItemData));
            m_ItemData[nstrCurSelItemKey].nRect = getRect(itemBgColor);

            m_ItemData[nstrCurSelItemKey].nRect.origin.x = 0;// point.x;
            m_ItemData[nstrCurSelItemKey].nRect.origin.y = 0;// point.y;

            nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
            m_ItemData[nstrCurSelItemKey].nindex = -1;
            CCLayer * sDescLayer = KuiItemdescVN::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuistoreBoxVN::closeItemPadCallback), 0, BTN_ITME_BAOFU);
            m_descPadIsOpen = true;

            //if (nBtnLayerNode)
            //	((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);

            Size _mainSize = ((KuiItemdescVN*)sDescLayer)->getLayerSize();
            ((KuiItemdescVN*)sDescLayer)->setLayerPos(Vec2(point.x - _mainSize.width, point.y));
            //左边
            if (m_origin.x + point.x - _mainSize.width - m_size.width / 2 < origin.x)
                ((KuiItemdescVN*)sDescLayer)->setLayerPos(Vec2(point.x + 25, point.y));

            //上边
            if (m_origin.y + point.y + _mainSize.height - m_size.height / 2 > origin.y + visibleSize.height)
                ((KuiItemdescVN*)sDescLayer)->setLayerPosY(origin.y + visibleSize.height - _mainSize.height - 50 + m_size.height / 2 - m_origin.y);

            ParentNode_Item->addChild(sDescLayer, 2, 1001);

            break;
        }
        default:
            break;
    }
}

void KuistoreBoxVN::UpdateData(int nExboxIndex)
{
    nstrCurSelItemKey = "";

    //开始增加物品
    KUiObjAtRegion* pObjs = NULL;
    int nCount = g_pCoreShell->GetGameData(nExboxIndex, 0, 0); //得到随身带物品的数量

    m_nNumObjects = nCount;

    if (nCount == 0)
        return;

    if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
    {
        freeAllPosition(true);

        g_pCoreShell->GetGameData(nExboxIndex, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变


        for (int i = 0; i < nCount; ++i)
        {
            KUiDraggedObject no;
            no.uGenre = pObjs[i].Obj.uGenre;
            no.uId = pObjs[i].Obj.uId;
            no.DataX = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
            no.DataY = pObjs[i].Region.v;     //包袱中的起点Y位置
            no.DataW = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
            no.DataH = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)

            if (Item && pObjs[i].Obj.uId > 0 && pObjs[i].Obj.uId < MAX_ITEM)
            {
                ReturnData_E _pos;
                ZeroMemory(&_pos, sizeof(ReturnData_E));

                if (!getFreePosition(&_pos)) return;

                Widget* cell = ItemlistView->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
                if (cell)
                {//某个cell
                    KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(_pos.itemIndex);
                    if (itemBgColor)
                    {//某个cell中的某个精灵
                        itemBgColor->setVisible_e(true);

                        int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObjs[i].Obj.uId);
                        char nItemSprPath[256];
                        ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
                        if (Item[pObjs[i].Obj.uId].GetImagePath())
                            t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
                        else
                            t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

                        if (nItemSprPath[0])
                        {
                            g_StrLower(nItemSprPath);
                            int m_nWidth, m_nHeight, nFrams;
                            CCTexture2D* bgCur = NULL;
                            SPRFRAMSINFO nSprInfo;
                            ZeroMemory(&nSprInfo, sizeof(nSprInfo));
                            bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
                            if (bgCur == NULL)
                                return;
                            char nItemKey[64];
                            t_sprintf(nItemKey, "item_%d", _pos.itemIndex); //第几个精灵 1 2 3
                            std::string nKey = nItemKey;
                            Sprite* nItemSpr = (Sprite*)itemBgColor->findChildByKey(nKey);
                            if (!nItemSpr)
                            {
                                nItemSpr = Sprite::createWithTexture(bgCur);
                                nItemSpr->setTagbyKey(nKey);
                                Size n_TempS = nItemSpr->getContentSize();

                                if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
                                {
                                    if (n_TempS.height > 50)
                                        if (n_TempS.width < 30)
                                            nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
                                        else if (n_TempS.width < 50)
                                            nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
                                        else
                                            nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
                                    else
                                        nItemSpr->setContentSize(m_ItemSize);
                                }

                                //nItemSpr->setAnchorPoint(ccp(0, 0));
                                nItemSpr->setPosition(ccp(m_ItemSize.width / 2, m_ItemSize.height / 2));

                                if (nIsLock)
                                    itemBgColor->addChild_e(nItemSpr, 0);
                                else
                                    itemBgColor->addChild_e(nItemSpr, 1);

                                if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
                                {//不是装备 可叠加物品
                                    char stack[32];
                                    t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
                                    LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
                                    stuckCountlabel->setColor(Color3B::YELLOW);
                                    stuckCountlabel->setAnchorPoint(ccp(0, 0));
                                    stuckCountlabel->setPosition(ccp(0, 0));
                                    t_sprintf(stack, "stack_%d", _pos.itemIndex); //第几个精灵 1 2 3
                                    stuckCountlabel->setTagbyKey(stack);
                                    itemBgColor->addChild_e(stuckCountlabel, 3);
                                }
                            }
                            char nItemKey_[64];
                            t_sprintf(nItemKey_, "item_%u_spr", Item[pObjs[i].Obj.uId].GetID());
                            //KUiItemdObject itemData;
                            //memset(&itemData, 0, sizeof(itemData));
                            //开始填充书库
                            m_ItemData[nItemKey_].nCellIndex = _pos.cellIndex;
                            m_ItemData[nItemKey_].nItemIndex = _pos.itemIndex;
                            m_ItemData[nItemKey_].dwIdx = Item[pObjs[i].Obj.uId].GetID();
                            m_ItemData[nItemKey_].uGenre = pObjs[i].Obj.uGenre;
                            m_ItemData[nItemKey_].uId = pObjs[i].Obj.uId;
                            m_ItemData[nItemKey_].nindex = i;
                            m_ItemData[nItemKey_].DataX = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
                            m_ItemData[nItemKey_].DataY = pObjs[i].Region.v;     //包袱中的起点Y位置
                            m_ItemData[nItemKey_].DataW = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
                            m_ItemData[nItemKey_].DataH = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)

                            if (nExboxIndex == GDI_ITEM_IN_EX_BOX1)
                                m_ItemData[nItemKey_].nGenkind = UOC_EX_BOX1;         //随身携带
                            if (nExboxIndex == GDI_ITEM_IN_EX_BOX2)
                                m_ItemData[nItemKey_].nGenkind = UOC_EX_BOX2;         //随身携带
                            if (nExboxIndex == GDI_ITEM_IN_EX_BOX3)
                                m_ItemData[nItemKey_].nGenkind = UOC_EX_BOX3;         //随身携带
                            if (nExboxIndex == GDI_ITEM_IN_STORE_BOX)
                                m_ItemData[nItemKey_].nGenkind = UOC_STORE_BOX;         //随身携带

                            itemBgColor->setTempString_e(nItemKey_);

                            ccColor4B _ccColor = ccc4(0, 93, 57, 120);//ccc4(112, 128, 144, 150);
                            CCSize _ccPointOffset = CCSizeMake(0, 0);
                            int nTempColor = 0;
                            if (Item[pObjs[i].Obj.uId].GetGenre() == item_equip)
                            {
                                if (Item[pObjs[i].Obj.uId].GetGoldId() > 0)
                                {
                                    if (Item[pObjs[i].Obj.uId].IsPlatina())
                                        nTempColor = 3;//白金
                                    else
                                        nTempColor = 2;//黄金
                                }
                                if (Item[pObjs[i].Obj.uId].IsPurple()) //紫装
                                    nTempColor = 1;

                                itemBgColor->upItemColor(nTempColor);
                            }
                        }

                        KUiObjAtContRegion	Obj;
                        Obj.Obj.uGenre = no.uGenre;
                        Obj.Obj.uId = no.uId;
                        Obj.Region.h = Obj.Region.v = 0;
                        Obj.Region.Width = Obj.Region.Height = 0;

                        if(nExboxIndex == GDI_ITEM_IN_STORE_BOX)
                            Obj.nContainer = UOC_STORE_BOX;
                        else
                            Obj.nContainer = UOC_ITEM_EX;

                        ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
                                GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);

                        /*; 各颜色的透明度
                        Alpha = 120
                        ; 一般 / 正常 / 可用
                        NormalColor = 0, 93, 57
                        ; 不可用 / 不可装配
                        NotUseableColor = 97, 2, 0
                        ; 特定的不同情况
                        SpecialColor = 101, 73, 21
                        ; 鼠标指针指向的物品
                        MouseOverColor = 3, 0, 68
                        ; 放下物品的位置的颜色
                        PutdownColor = 138, 92, 25
                        ; 标过价用于摆摊的物品底色
                        PriceMarkedColor = 173, 181, 121*/

                        if (eProp == IIEP_NOT_USEABLE)  //不可用
                        {
                            ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0, 125);
                            itemBgColor->setDialogColor(color_);
                        }
                        if (nIsLock)
                            itemBgColor->setDialogColor(ccc4(0, 0, 140, 125));
                    }   //end colorBg
                } //end cell

            }
        } //end for

        free(pObjs); //释放内存
        pObjs = NULL; //清空
    }

}

void KuistoreBoxVN::AddObject(KUiDraggedObject* pObject)
{
    if (!pObject || !ItemlistView) return;

    KUiDraggedObject no;
    no.uGenre = pObject->uGenre;
    no.uId = pObject->uId;
    no.DataX = pObject->DataX;
    no.DataY = pObject->DataY;
    no.DataW = pObject->DataW;
    no.DataH = pObject->DataH;

    if (Item && pObject->uId > 0 && pObject->uId < MAX_ITEM)
    {
        ReturnData_E _pos;
        ZeroMemory(&_pos, sizeof(ReturnData_E));

        if (!getFreePosition(&_pos)) return;

        Widget* cell = ItemlistView->getItem(_pos.cellIndex);
        if (cell)
        {
            KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(_pos.itemIndex);
            if (itemBgColor)
            {
                itemBgColor->setVisible_e(true);

                int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObject->uId);
                char nItemSprPath[256];
                ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
                if (Item[pObject->uId].GetImagePath())
                    t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
                else
                    t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

                if (nItemSprPath[0])
                {
                    g_StrLower(nItemSprPath);
                    int m_nWidth, m_nHeight, nFrams;
                    CCTexture2D* bgCur = NULL;
                    SPRFRAMSINFO nSprInfo;
                    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
                    bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
                    if (bgCur == NULL)
                        return;
                    char nItemKey[64];
                    sprintf(nItemKey, "item_%d", _pos.itemIndex);
                    std::string nKey = nItemKey;
                    Sprite* nItemSpr = (Sprite*)itemBgColor->findChildByKey(nKey);
                    if (!nItemSpr)
                    {
                        nItemSpr = Sprite::createWithTexture(bgCur);
                        nItemSpr->setTagbyKey(nKey);
                        Size n_TempS = nItemSpr->getContentSize();

                        if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
                        {
                            if (n_TempS.height > 50)
                                if (n_TempS.width < 30)
                                    nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
                                else if (n_TempS.width < 50)
                                    nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
                                else
                                    nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
                            else
                                nItemSpr->setContentSize(m_ItemSize);
                        }

                        //nItemSpr->setAnchorPoint(ccp(0, 0));
                        nItemSpr->setPosition(ccp(m_ItemSize.width / 2, m_ItemSize.height / 2));

                        if (nIsLock)
                            itemBgColor->addChild_e(nItemSpr, 0);
                        else
                            itemBgColor->addChild_e(nItemSpr, 1);

                        if (Item[pObject->uId].GetGenre() != item_equip && Item[pObject->uId].IsStack())
                        {//不是装备 可叠加物品
                            char stack[32];
                            t_sprintf(stack, "%d", Item[pObject->uId].GetStackNum());
                            LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
                            stuckCountlabel->setColor(Color3B::YELLOW);
                            stuckCountlabel->setAnchorPoint(ccp(0, 0));
                            stuckCountlabel->setPosition(ccp(0, 0));
                            t_sprintf(stack, "stack_%d", _pos.itemIndex); //第几个精灵 1 2 3
                            stuckCountlabel->setTagbyKey(stack);
                            itemBgColor->addChild_e(stuckCountlabel, 3);
                        }
                    }
                    char nItemKey_[64];
                    t_sprintf(nItemKey_, "item_%u_spr", Item[pObject->uId].GetID());
                    //KUiItemdObject itemData;
                    //memset(&itemData, 0, sizeof(itemData));
                    //开始填充书库
                    m_ItemData[nItemKey_].nCellIndex = _pos.cellIndex;
                    m_ItemData[nItemKey_].nItemIndex = _pos.itemIndex;
                    m_ItemData[nItemKey_].dwIdx = Item[pObject->uId].GetID();
                    m_ItemData[nItemKey_].uGenre = pObject->uGenre;
                    m_ItemData[nItemKey_].uId = pObject->uId;
                    m_ItemData[nItemKey_].nindex = 0;
                    m_ItemData[nItemKey_].DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
                    m_ItemData[nItemKey_].DataY = pObject->DataY;     //包袱中的起点Y位置
                    m_ItemData[nItemKey_].DataW = pObject->DataW; //物品的高度(占用了多少个格子)
                    m_ItemData[nItemKey_].DataH = pObject->DataH;//物品的宽度(占用了多少个格子)
                    m_ItemData[nItemKey_].nGenkind = UOC_STORE_BOX;  //随身携带

                    itemBgColor->setTempString_e(nItemKey_);

                    ccColor4B _ccColor = ccc4(0, 93, 57, 120);//ccc4(112, 128, 144, 150);
                    CCSize _ccPointOffset = CCSizeMake(0, 0);
                    int nTempColor = 0;
                    if (Item[pObject->uId].GetGenre() == item_equip)
                    {
                        if (Item[pObject->uId].GetGoldId() > 0)
                        {
                            if (Item[pObject->uId].IsPlatina())
                                nTempColor = 3;//白金
                            else
                                nTempColor = 2;//黄金
                        }
                        if (Item[pObject->uId].IsPurple()) //紫装
                            nTempColor = 1;

                        itemBgColor->upItemColor(nTempColor);
                    }
                }

                KUiObjAtContRegion	Obj;
                Obj.Obj.uGenre = no.uGenre;
                Obj.Obj.uId = no.uId;
                Obj.Region.h = Obj.Region.v = 0;
                Obj.Region.Width = Obj.Region.Height = 0;
                Obj.nContainer = UOC_STORE_BOX;

                ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
                    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);

                /*; 各颜色的透明度
                Alpha = 120
                ; 一般 / 正常 / 可用
                NormalColor = 0, 93, 57
                ; 不可用 / 不可装配
                NotUseableColor = 97, 2, 0
                ; 特定的不同情况
                SpecialColor = 101, 73, 21
                ; 鼠标指针指向的物品
                MouseOverColor = 3, 0, 68
                ; 放下物品的位置的颜色
                PutdownColor = 138, 92, 25
                ; 标过价用于摆摊的物品底色
                PriceMarkedColor = 173, 181, 121*/

                if (eProp == IIEP_NOT_USEABLE)  //不可用
                {
                    ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0, 125);
                    itemBgColor->setDialogColor(color_);
                }
                if (nIsLock)
                    itemBgColor->setDialogColor(ccc4(0, 0, 140, 125));
            }   //end colorBg
        } //end cell

    }
}

bool KuistoreBoxVN::getFreePosition(ReturnData_E* _data)
{//
 /*ReturnData _data;
 ZeroMemory(&_data, sizeof(ReturnData));*/
    bool isFind = false;
    if (ItemlistView)
    {
        for (int i = 0; i < CELL_ITEM_COUNT_E_VN; i++)
        {
            Widget* cell = ItemlistView->getItem(i);
            if (cell)
            {//某个cell
                for (int j = 0; j < ITEM_COUNT_E_VN; j++)
                {//每个cell中的 item
                    KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(j + 1);
                    if (itemBgColor)
                    {
                        char nKey[32];
                        t_sprintf(nKey, "item_%d", j + 1);
                        if (!itemBgColor->findChildByKey(nKey))
                        {//如果不存在这图标 就表示这个是空位置 可以使用
                            isFind = true;
                            _data->cellIndex = i;
                            _data->itemIndex = j + 1;
                            break;
                        }
                    }
                }//end j
            }//end cell
            if (isFind)
                break;
        }//end i

    }//end ItemTableView

    return isFind;
}
void KuistoreBoxVN::update(float delta)
{
    if (isOpen && g_pCoreShell)
    {
        m_nMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
        char nPointCount[64];
        if (pMoneyLabel)
        {
            if (m_nMoney < 10000)
                t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nMoney, MoneyDescType(moneyunit_money).c_str());
            else
            {
                int vPrice = m_nMoney / 10000;
                int lPrice = m_nMoney % 10000;
                if (lPrice == 0)
                    t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
                else
                    t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());
            }
            pMoneyLabel->setString(nPointCount);
            pMoneyLabel->setString(nPointCount);
        }
    }

    if ((DelPassConfirm->isEnabled() && !Player[CLIENT_PLAYER_INDEX].m_CUnlocked) || !Player[CLIENT_PLAYER_INDEX].m_nChestPW)
        DelPassConfirm->setEnabled(false);
    else if (!DelPassConfirm->isEnabled() && Player[CLIENT_PLAYER_INDEX].m_CUnlocked)
        DelPassConfirm->setEnabled(true);

    if ((ChangePassConfirm->isEnabled() && !Player[CLIENT_PLAYER_INDEX].m_CUnlocked) || !Player[CLIENT_PLAYER_INDEX].m_nChestPW)
        ChangePassConfirm->setEnabled(false);
    else if (!ChangePassConfirm->isEnabled() && Player[CLIENT_PLAYER_INDEX].m_CUnlocked)
        ChangePassConfirm->setEnabled(true);
    
    char nSprName[128];
    int m_nWidth, m_nHeight, nFrams;
    if (!Player[CLIENT_PLAYER_INDEX].m_nChestPW && UnLockPassConfirm->getTag() != CHEST_PW_CREATE)
    {
        ZeroMemory(nSprName, sizeof(nSprName));
        t_sprintf(nSprName, "\\ui\\store\\btn_create_pass.spr");
        g_StrLower(nSprName);
        CCTexture2D* pCreate = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
        if (pCreate)
        {
            char nSprFilePath[64] = { 0 };

            DWORD nFielpahtdwid = g_FileName2Id(nSprName);
            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
            CCSprite* pNormalSprite = CCSprite::createWithTexture(CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath));

            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
            CCSprite* pSelectedSprite = CCSprite::createWithTexture(CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath));

            UnLockPassConfirm->setNormalImage(pNormalSprite);
            UnLockPassConfirm->setSelectedImage(pSelectedSprite);
            UnLockPassConfirm->setTag(CHEST_PW_CREATE);
        }
    }
    else if (Player[CLIENT_PLAYER_INDEX].m_CUnlocked && UnLockPassConfirm->getTag() != CHEST_PW_CLOSE && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
    {
        ZeroMemory(nSprName, sizeof(nSprName));
        t_sprintf(nSprName, "\\ui\\store\\btn_lock_pass.spr");
        g_StrLower(nSprName);
        CCTexture2D* pLock = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
        if (pLock)
        {
            char nSprFilePath[64] = { 0 };

            DWORD nFielpahtdwid = g_FileName2Id(nSprName);
            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
            CCSprite* pNormalSprite = CCSprite::createWithTexture(CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath));

            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
            CCSprite* pSelectedSprite = CCSprite::createWithTexture(CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath));

            UnLockPassConfirm->setNormalImage(pNormalSprite);
            UnLockPassConfirm->setSelectedImage(pSelectedSprite);
            UnLockPassConfirm->setTag(CHEST_PW_CLOSE);
        }
    }
    else if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && UnLockPassConfirm->getTag() != CHEST_PW_OPEN && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
    {
        ZeroMemory(nSprName, sizeof(nSprName));
        t_sprintf(nSprName, "\\ui\\store\\btn_unlock_pass.spr");
        g_StrLower(nSprName);
        CCTexture2D* pUnLock = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
        if (pUnLock)
        {
            char nSprFilePath[64] = { 0 };

            DWORD nFielpahtdwid = g_FileName2Id(nSprName);
            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
            CCSprite* pNormalSprite = CCSprite::createWithTexture(CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath));

            t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
            CCSprite* pSelectedSprite = CCSprite::createWithTexture(CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath));

            UnLockPassConfirm->setNormalImage(pNormalSprite);
            UnLockPassConfirm->setSelectedImage(pSelectedSprite);
            UnLockPassConfirm->setTag(CHEST_PW_OPEN);
        }
    }
}
