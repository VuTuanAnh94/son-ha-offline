#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "Kuiplayerfun.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KPlayer.h"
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
#include "../gamecore/KSkillManager.h"
#include "../gamecore/KItem.h"
#include "../engine/Text.h"
#include "../gamecore/ImgRef.h"
#include "../gameui/KuiShowSprite.h"
#include "../gameui/KuiFaceSelector.h"
#include "../vn/gameui/KuiSelPlayerChatFunVN.h"
#include "KuiEffect.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define  MSG_MAX_COUNT 50

Kuiplayerfun::Kuiplayerfun()
{
	picSelbtn    = NULL;
	isOpen = false;
	__isCanMove=true;
	m_bScrolling = false;

	m_pLayer = NULL;

	pListView_all= NULL;
	pListView_fujing = NULL;
	pListView_shijie= NULL;
	pListView_chengshi= NULL;
	pListView_duiwu= NULL;
	pListView_siliao= NULL;
	pListView_bangpai= NULL;
	pListView_faction= NULL;

	__nSelIndex          = -1;
	__playrSelIndex      = -1;
	__playerListCount    = 0;
	checkBox =NULL;
	pfindEditBox =NULL;
	btnPageBox_q =NULL;//附近
	btnPageBox_fj = NULL;//全部
	btnPageBox_s =NULL;//世界
	btnPageBox_c =NULL;//城市
	btnPageBox_d =NULL;//队伍
	btnPageBox_sl=NULL;//私聊
	btnPageBox_f =NULL;//门派
	btnPageBox_b =NULL;//帮派
	m_pActivateChannel=NULL;
	m_nActivateChannels = 0;
	m_nChannelsResource = 0;


	pTatCa		= NULL;
	pTheGioi	= NULL;
	pMat		= NULL;
	pToDoi		= NULL;
	pBangHoi	= NULL;
	pHeThong	= NULL;


	_colorTable[0]=Color3B::WHITE;
	_colorTable[1]=Color3B::YELLOW;
	_colorTable[2]=ccc3(128,128,255);//Color3B::BLUE;
	_colorTable[3]=Color3B::MAGENTA;
	_colorTable[4]=Color3B::RED;
	_colorTable[5]=Color3B::GREEN;
	_colorTable[6]=Color3B::BLACK;
	_colorTable[7]=Color3B::ORANGE;
	_colorTable[8]=ccc3(169,255,224);

	isPadOpened = false;
	isPadOpenSelPlayerChat = false;
	__CurSelPad = CH_ALL_LIST;
	nlinkItemData.clear();
	elementRenderer_Bak = nullptr;
}

Kuiplayerfun::~Kuiplayerfun()
{
	isOpen = false;

	__nSelIndex  = -1;
	__NearbyListCount = 0;

	ReleaseActivateChannelAll();

}

//创建确定弹出框
Kuiplayerfun * Kuiplayerfun::create(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	Kuiplayerfun * popLayer = Kuiplayerfun::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool Kuiplayerfun::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	//t_sprintf(nSprName, "%s", "\\ui\\playerfun\\bg.spr"/*"\\spr\\ui3\\玩家交互\\玩家交互2.spr"*/);
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\UiPlayerFun\\playerfun.spr");
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	//spriteBox->setScaleY(1.3);
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;

	ParentNode_Team = spriteBox;
	spriteBox->setPosition(ccp(origin.x +/* m_size.width/2*/+10, origin.y + visibleSize.height / 2));
	this->addChild(spriteBox);
	//获得背景图片的大小

	m_origin_bak = m_origin = spriteBox->getPosition();

	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);  
	return true;
}

void Kuiplayerfun::addDialogData()
{
    
    if (!g_pCoreShell) return;
    
    btnSize.width = 70;
    btnSize.height = 14;
    
    isPadOpened = false;
    
    int nCh;
    KIniFile pIni;
    if (!pIni.Load("\\Ui\\Ui3\\UiPlayerFunVN.ini"/*"\\Ui\\Ui3\\消息集合面板_左.ini"*/))//dang bi thieu file ini nay edit by tuanln da unpack xong
    {
        char sText[128];
        t_sprintf(sText, "%s %s", translate(strCoreInfo["G_ERROR_LOAD"].c_str()).c_str(), "File UiPlayerFunVN Miss");
        ccMessageBox_new(sText, "Warning");
    }
    char ChName[64];
    ZeroMemory(ChName, sizeof(ChName));
    for (nCh = 0; nCh < MAX_CHANNELRESOURCE; nCh++)
    {
        sprintf(ChName, "%s%d", "Channel", nCh);
        if (pIni.GetString("Channels", ChName, "", m_ChannelsResource[nCh].cTitle, 32))
        {
            //ccMessageBox_new(m_ChannelsResource[nCh].cTitle,"TITLE");
            pIni.GetString(m_ChannelsResource[nCh].cTitle, "TextColor", "0,0,0", ChName, sizeof(ChName));
            m_ChannelsResource[nCh].uTextColor.Color_dw = TGetColor(ChName);
            m_ChannelsResource[nCh].uTextColor.Color_b.a = KTC_COLOR;
            
            pIni.GetString(m_ChannelsResource[nCh].cTitle, "TextBorderColor", "0,0,0", ChName, sizeof(ChName));
            m_ChannelsResource[nCh].uTextBorderColor.Color_dw = TGetColor(ChName);
            m_ChannelsResource[nCh].uTextBorderColor.Color_b.a = KTC_BORDER_COLOR;  //文字边缘颜色
            
            for (int m = 0; m < MAX_CHANNELRESOURCE; m++)
            {
                m_ChannelsResource[nCh].cShortTitle[m][0] = 0;
                t_sprintf(ChName, "%s%d", "ShortName", m); //有问题,修复
                pIni.GetString(m_ChannelsResource[nCh].cTitle, ChName, "", m_ChannelsResource[nCh].cShortTitle[m], sizeof(m_ChannelsResource[nCh].cShortTitle[m]));  //频道简称
            }
            
            pIni.GetString(m_ChannelsResource[nCh].cTitle, "FormatName", "", m_ChannelsResource[nCh].cFormatName, sizeof(m_ChannelsResource[nCh].cFormatName)); //频道格式名称
            
            pIni.GetString(m_ChannelsResource[nCh].cTitle, "MenuText", "", m_ChannelsResource[nCh].cMenuText, sizeof(m_ChannelsResource[nCh].cMenuText));
            pIni.GetString(m_ChannelsResource[nCh].cTitle, "DeactivateMenuText", m_ChannelsResource[nCh].cMenuText, m_ChannelsResource[nCh].cMenuDeactivateText, sizeof(m_ChannelsResource[nCh].cMenuDeactivateText));
            m_ChannelsResource[nCh].nMenuPicIndex = -1;
            //if (pIni.GetString(m_ChannelsResource[nCh].cTitle, "MenuImage", "", szImage, MAX_PATH))
            //{
            //}
            m_ChannelsResource[nCh].nMenuDeactivatePicIndex = m_ChannelsResource[nCh].nMenuPicIndex;
            m_ChannelsResource[nCh].nMenuDeactivatePicHeight = m_ChannelsResource[nCh].nMenuPicHeight;
            //if (pIni.GetString(m_ChannelsResource[nCh].cTitle, "DeactivateMenuImage", "", szImage, MAX_PATH))
            //{
            //}
            m_ChannelsResource[nCh].nTextPicIndex = -1;
            //if (pIni.GetString(m_ChannelsResource[nCh].cTitle, "TextImage", "", szImage, MAX_PATH))
            //{
            
            //}
            pIni.GetString(m_ChannelsResource[nCh].cTitle, "MenuBkColor", "0,0,0", ChName, sizeof(ChName));
            m_ChannelsResource[nCh].uMenuBkColor.Color_dw = TGetColor(ChName);
            m_ChannelsResource[nCh].uMenuBkColor.Color_b.a = 0;
            
            pIni.GetInteger(m_ChannelsResource[nCh].cTitle, "NeverClose", 0, &m_ChannelsResource[nCh].nNeverClose); //是否从来没有关闭？----开着
            pIni.GetString(m_ChannelsResource[nCh].cTitle, "Sound", "", m_ChannelsResource[nCh].szSoundFileName, sizeof(m_ChannelsResource[nCh].szSoundFileName));
            
            pIni.GetInteger(m_ChannelsResource[nCh].cTitle, "SendMsgInterval", 0, (int*)(&m_ChannelsResource[nCh].uSendMsgInterval));
            pIni.GetInteger(m_ChannelsResource[nCh].cTitle, "SendMsgNum", 0, (int*)(&m_ChannelsResource[nCh].uSendMsgNum));
            
            m_ChannelsResource[nCh].uSendMsgNum++;
            
            if (m_ChannelsResource[nCh].uSendMsgNum > 10)
                m_ChannelsResource[nCh].uSendMsgNum = 10;
            if (m_ChannelsResource[nCh].uSendMsgNum <= 0)
                m_ChannelsResource[nCh].uSendMsgNum = 1;
        }
        else
            break;
    }
    if (nCh < MAX_CHANNELRESOURCE)
    {
        m_ChannelsResource[nCh].cTitle[0] = 0;
        for (int m = 0; m < MAX_CHANNELRESOURCE; m++)
        {
            m_ChannelsResource[nCh].cShortTitle[m][0] = 0;
        }
    }
    m_nChannelsResource = nCh;
    
    m_nDefaultChannelResource = -1;
    if (pIni.GetString("Channels", "DefaultChannel", "", ChName, 32)) //系统  红色消息
    {
        m_nDefaultChannelResource = FindChannelResourceIndex(ChName);
    }
    
    pIni.GetString("Channels", "DefaultChannelSendName", "系统", m_DefaultChannelSendName, 32);  //红色提示信息
    
    pIni.Clear();
    //结束
    float nTempFontSize = 14;
    m_pLayer = Layout::create();
    ParentNode_Team->addChild(m_pLayer);
    
    // Create the checkbox
    char nSprName[128] = { 0 };
    int m_nWidth, m_nHeight, nFrams;
    CCTexture2D* bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    ZeroMemory(nSprName, sizeof(nSprName));
    //
    t_sprintf(nSprName, "%s", "ui\\playerfun\\btn_bg.spr");
    
    CCTexture2D* check_btn_normal, * check_btn_active, * check_btn_disable;
    CCTexture2D* ptask = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (ptask)
    {
        char nSprFilePath[64] = { 0 };
        
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        check_btn_normal = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
        check_btn_active = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
        check_btn_disable = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
    }
    
    float offsetXpos = 48;
    float offsetYpos = m_size.height - 45;
    float offsetY_ = 38; //2
    
    Size btnSize = Size(91, 35);
	
	CCMenuItemToggle * pChonMotNguoi = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/chonmotnguoi.png", "KuiChatList/chonmotnguoi2.png");
	//CCMenuItemToggle * pThanhThi = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/chonmotnguoi.png", "KuiChatList/chonmotnguoi2.png");
	//CCMenuItemToggle * pMonPhai = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/chonmotnguoi.png", "KuiChatList/chonmotnguoi2.png");
	pTatCa			 = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/tatca.png", "KuiChatList/tatca2.png");
	pTheGioi		 = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/thegioi.png", "KuiChatList/thegioi2.png");
	pMat			 = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/mat.png", "KuiChatList/mat2.png");
	pToDoi			 = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/todoi.png", "KuiChatList/todoi2.png");
	pBangHoi		 = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/banghoi.png", "KuiChatList/banghoi2.png");
	pHeThong		 = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(Kuiplayerfun::checkboxValueChanged), "KuiChatList/hethong.png", "KuiChatList/hethong2.png");
	pTatCa->CheckButton(true);
	
    pTatCa->setTag(1);
    pTheGioi->setTag(2);	
    pMat->setTag(5);
    pToDoi->setTag(4);
    pBangHoi->setTag(3);	
    pHeThong->setTag(6);
    pChonMotNguoi->setTag(10);
	//pMonPhai->setTag(6);
	//pThanhThi->setTag(7);

	
	
    CCMenu* pListMenu = CCMenu::create(pChonMotNguoi ,pTatCa, pTheGioi, pMat, pToDoi, pBangHoi, pHeThong, NULL);
	//pListMenu->alignItemsVertically();
    //pListMenu->alignItemsHorizontallyWithPadding(0);
	pListMenu->alignItemsVerticallyWithPadding(2);
    //pListMenu->setTouchEnabled(true);
    //pListMenu->setVisible(true);
    pListMenu->setPosition(ccp(ParentNode_Team->getContentSize().width + 35,ParentNode_Team->getContentSize().height/2 - 80));
    m_pLayer->addChild(pListMenu, 1);
	pChonMotNguoi->setPositionX(18);	
	
	
/*	
    //tat ca
    btnPageBox_q = Button::create();
    btnPageBox_q->setTouchEnabled(true);
    btnPageBox_q->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_q->setScale9Enabled(true);
    btnPageBox_q->setSize(btnSize);
    btnPageBox_q->setTitleFontSize(nTempFontSize);
    btnPageBox_q->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_ALL"].c_str()).c_str());
    btnPageBox_q->setPosition(ccp(offsetXpos, offsetYpos));
    btnPageBox_q->setTag(1);
    btnPageBox_q->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_q);
    
    //gan
    btnPageBox_fj = Button::create();
    btnPageBox_fj->setTouchEnabled(true);
    btnPageBox_fj->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_fj->setScale9Enabled(true);
    btnPageBox_fj->setSize(btnSize);
    btnPageBox_fj->setTitleFontSize(nTempFontSize);
    btnPageBox_fj->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_NEAR"].c_str()).c_str());
    btnPageBox_fj->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 1));
    btnPageBox_fj->setTag(8);
    btnPageBox_fj->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_fj);
    
	//the gioi
    btnPageBox_s = Button::create();
    btnPageBox_s->setTouchEnabled(true);
    btnPageBox_s->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_s->setScale9Enabled(true);
    btnPageBox_s->setSize(btnSize);
    btnPageBox_s->setTitleFontSize(nTempFontSize);
    btnPageBox_s->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_WORLD"].c_str()).c_str());
    btnPageBox_s->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 2));
    btnPageBox_s->setTag(2);
    btnPageBox_s->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_s);
     
	//doi
    btnPageBox_d = Button::create();
    btnPageBox_d->setTouchEnabled(true);
    btnPageBox_d->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_d->setScale9Enabled(true);
    btnPageBox_d->setSize(btnSize);
    btnPageBox_d->setTitleFontSize(nTempFontSize);
    btnPageBox_d->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_TEAM"].c_str()).c_str());
    btnPageBox_d->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 3));
    btnPageBox_d->setTag(4);
    btnPageBox_d->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_d);
    
	//chat mat
    btnPageBox_sl = Button::create();
    btnPageBox_sl->setTouchEnabled(true);
    btnPageBox_sl->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_sl->setScale9Enabled(true);
    btnPageBox_sl->setSize(btnSize);
    btnPageBox_sl->setTitleFontSize(nTempFontSize);
    btnPageBox_sl->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_PRIVATE"].c_str()).c_str());
    btnPageBox_sl->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 4));
    btnPageBox_sl->setTag(5);
    btnPageBox_sl->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_sl);
    
	//bang
    btnPageBox_c = Button::create();
    btnPageBox_c->setTouchEnabled(true);
    btnPageBox_c->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_c->setScale9Enabled(true);
    btnPageBox_c->setSize(btnSize);
    btnPageBox_c->setTitleFontSize(nTempFontSize);
    btnPageBox_c->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_TONG"].c_str()).c_str());
    btnPageBox_c->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 5));
    btnPageBox_c->setTag(3);
    btnPageBox_c->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_c);
	
	//phai
    btnPageBox_f = Button::create();
    btnPageBox_f->setTouchEnabled(true);
    btnPageBox_f->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_f->setScale9Enabled(true);
    btnPageBox_f->setSize(btnSize);
    btnPageBox_f->setTitleFontSize(nTempFontSize);
    btnPageBox_f->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_FACTION"].c_str()).c_str());
    btnPageBox_f->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 6));
    btnPageBox_f->setTag(7);
    btnPageBox_f->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_f);
    
	//thong bao
    btnPageBox_b = Button::create();
    btnPageBox_b->setTouchEnabled(true);
    btnPageBox_b->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_b->setScale9Enabled(true);
    btnPageBox_b->setSize(btnSize);
    btnPageBox_b->setTitleFontSize(nTempFontSize);
    btnPageBox_b->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_NOTIFY"].c_str()).c_str());
    btnPageBox_b->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 7));
    btnPageBox_b->setTag(6);
    btnPageBox_b->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    m_pLayer->addChild(btnPageBox_b);
*/	
	
    //btnPageBox_t = Button::create();
    //btnPageBox_t->setTouchEnabled(true);
    //btnPageBox_t->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    //btnPageBox_t->setScale9Enabled(true);
    //btnPageBox_t->setSize(btnSize);
    //btnPageBox_t->setTitleFontSize(nTempFontSize);
    //btnPageBox_t->setTitleText(translate(strCoreInfo["CHAT_CHANNEL_NOTIFY"].c_str()).c_str());
    //btnPageBox_t->setPosition(ccp(offsetXpos, offsetYpos - offsetY_ * 8));
    //btnPageBox_t->setTag(9);
    //btnPageBox_t->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
    //m_pLayer->addChild(btnPageBox_t);
    
    
    
    
    
    //Event click list chat show info equiment player in list chat
    //CCSize nPageListSize = CCSizeMake(415, 401);  //390.158
    CCSize nPageListSize = CCSizeMake(340, 340);//340, 278
    bgSize = nPageListSize;
    
    CCPoint viewPos = ccp(5,24);
    float opacity = 120;
    
    pListView_all = ListView::create();
    // set list view direction
    pListView_all->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_all->setBackGroundImage("ui/btn_sel.png");
    pListView_all->setBackGroundImageScale9Enabled(true);
    pListView_all->setBackGroundImageOpacity(opacity);
    pListView_all->setSize(nPageListSize);
    pListView_all->setPosition(viewPos);
    pListView_all->setTouchEnabled(true);
    pListView_all->setBounceEnabled(true);
    pListView_all->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_all->setTag(CH_ALL_LIST);
    m_pLayer->addChild(pListView_all);
    pListView_all->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_all->refreshView();
    pListView_all->jumpToBottom();
    
    
    
    pListView_fujing = ListView::create();
    // set list view direction
    pListView_fujing->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_fujing->setTouchEnabled(false);
    pListView_fujing->setBounceEnabled(false);
    pListView_fujing->setBackGroundImage("ui/btn_sel.png");
    pListView_fujing->setBackGroundImageScale9Enabled(true);
    pListView_fujing->setBackGroundImageOpacity(opacity);
    pListView_fujing->setSize(nPageListSize);
    pListView_fujing->setPosition(viewPos);
    pListView_fujing->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_fujing->setTag(CH_FUJING_LIST);
    m_pLayer->addChild(pListView_fujing);
    pListView_fujing->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_fujing->refreshView();
    pListView_fujing->jumpToBottom();
    pListView_fujing->setVisible(false);
    
    
    
    pListView_shijie = ListView::create();
    // set list view direction
    pListView_shijie->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_shijie->setTouchEnabled(false);
    pListView_shijie->setBounceEnabled(false);
    pListView_shijie->setBackGroundImage("ui/btn_sel.png");
    pListView_shijie->setBackGroundImageScale9Enabled(true);
    pListView_shijie->setBackGroundImageOpacity(opacity);
    pListView_shijie->setSize(nPageListSize);
    pListView_shijie->setPosition(viewPos);
    pListView_shijie->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_shijie->setTag(CH_SHIJIE_LIST);
    m_pLayer->addChild(pListView_shijie);
    pListView_shijie->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_shijie->refreshView();
    pListView_shijie->jumpToBottom();
    pListView_shijie->setVisible(false);
    
    pListView_chengshi = ListView::create();
    // set list view direction
    pListView_chengshi->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_chengshi->setTouchEnabled(false);
    pListView_chengshi->setBounceEnabled(false);
    pListView_chengshi->setBackGroundImage("ui/btn_sel.png");
    pListView_chengshi->setBackGroundImageScale9Enabled(true);
    pListView_chengshi->setBackGroundImageOpacity(opacity);
    pListView_chengshi->setSize(nPageListSize);
    pListView_chengshi->setPosition(viewPos);
    pListView_chengshi->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_chengshi->setTag(CH_CHENGSHI_LIST);
    m_pLayer->addChild(pListView_chengshi);
    pListView_chengshi->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_chengshi->refreshView();
    pListView_chengshi->jumpToBottom();
    pListView_chengshi->setVisible(false);
    
    pListView_duiwu = ListView::create();
    // set list view direction
    pListView_duiwu->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_duiwu->setTouchEnabled(false);
    pListView_duiwu->setBounceEnabled(false);
    pListView_duiwu->setBackGroundImage("ui/btn_sel.png");
    pListView_duiwu->setBackGroundImageScale9Enabled(true);
    pListView_duiwu->setBackGroundImageOpacity(opacity);
    pListView_duiwu->setSize(nPageListSize);
    pListView_duiwu->setPosition(viewPos);
    pListView_duiwu->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_duiwu->setTag(CH_DUIWU_LIST);
    m_pLayer->addChild(pListView_duiwu);
    pListView_duiwu->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_duiwu->refreshView();
    pListView_duiwu->jumpToBottom();
    pListView_duiwu->setVisible(false);
    
    pListView_siliao = ListView::create();
    // set list view direction
    pListView_siliao->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_siliao->setTouchEnabled(false);
    pListView_siliao->setBounceEnabled(false);
    pListView_siliao->setBackGroundImage("ui/btn_sel.png");
    pListView_siliao->setBackGroundImageScale9Enabled(true);
    pListView_siliao->setBackGroundImageOpacity(opacity);
    pListView_siliao->setSize(nPageListSize);
    pListView_siliao->setPosition(viewPos);
    pListView_siliao->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_siliao->setTag(CH_SILIAO_LIST);
    m_pLayer->addChild(pListView_siliao);
    pListView_siliao->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_siliao->refreshView();
    pListView_siliao->jumpToBottom();
    pListView_siliao->setVisible(false);
    
    pListView_bangpai = ListView::create();
    pListView_bangpai->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_bangpai->setTouchEnabled(false);
    pListView_bangpai->setBounceEnabled(false);
    pListView_bangpai->setBackGroundImage("ui/btn_sel.png");
    pListView_bangpai->setBackGroundImageScale9Enabled(true);
    pListView_bangpai->setBackGroundImageOpacity(opacity);
    pListView_bangpai->setSize(nPageListSize);
    pListView_bangpai->setPosition(viewPos);
    pListView_bangpai->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_bangpai->setTag(CH_BANGPAI_LIST);
    m_pLayer->addChild(pListView_bangpai);
    pListView_bangpai->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_bangpai->refreshView();
    pListView_bangpai->jumpToBottom();
    pListView_bangpai->setVisible(false);
    
    
    pListView_faction = ListView::create();
    // set list view direction
    pListView_faction->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_faction->setTouchEnabled(false);
    pListView_faction->setBounceEnabled(false);
    pListView_faction->setBackGroundImage("ui/btn_sel.png");
    pListView_faction->setBackGroundImageScale9Enabled(true);
    pListView_faction->setBackGroundImageOpacity(opacity);
    pListView_faction->setSize(nPageListSize);
    pListView_faction->setPosition(viewPos);
    pListView_faction->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_faction->setTag(CH_FACTION_LIST);
    m_pLayer->addChild(pListView_faction);
    pListView_faction->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_faction->refreshView();
    pListView_faction->jumpToBottom();
    pListView_faction->setVisible(false);
    
    
    pListView_tongzhi = ListView::create();
    // set list view direction
    pListView_tongzhi->setDirection(SCROLLVIEW_DIR_VERTICAL);
    pListView_tongzhi->setTouchEnabled(false);
    pListView_tongzhi->setBounceEnabled(false);
    pListView_tongzhi->setBackGroundImage("ui/btn_sel.png");
    pListView_tongzhi->setBackGroundImageScale9Enabled(true);
    pListView_tongzhi->setBackGroundImageOpacity(opacity);
    pListView_tongzhi->setSize(nPageListSize);
    pListView_tongzhi->setPosition(viewPos);
    pListView_tongzhi->addEventListenerListView(this, listvieweventselector(Kuiplayerfun::selectedPlayersListItemEvent));
    pListView_tongzhi->setTag(CH_TONGZHI_LIST);
    m_pLayer->addChild(pListView_tongzhi);
    pListView_tongzhi->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
    pListView_tongzhi->refreshView();
    pListView_tongzhi->jumpToBottom();
    pListView_tongzhi->setVisible(false);
    
//    if(!g_GameWorld->mCurStatusChatList)
//    {
//        CreateListViewObj();
//    }
}

void Kuiplayerfun::checkboxValueChanged(CCObject* pSender)
{
	CCMenuItemToggle* pSwitch = (CCMenuItemToggle*)pSender;

	switch (pSwitch->getTag())
	{
					case 10:
					{//门派
							isPadOpenSelPlayerChat = pSwitch->IsButtonChecked();
					}
					break;
					case 9:
					{//通知 提示

						g_GameWorld->setchatCurChannel("CH_NEARBY");

						pListView_tongzhi->setTouchEnabled(true);
						pListView_tongzhi->setBounceEnabled(true);
						pListView_tongzhi->setVisible(true);
						setBtnTouchEnabled(pListView_tongzhi, true);

						pListView_fujing->setTouchEnabled(false);
						pListView_fujing->setBounceEnabled(false);
						pListView_fujing->setVisible(false);
						setBtnTouchEnabled(pListView_fujing, false);

						pListView_all->setTouchEnabled(false);
						pListView_all->setBounceEnabled(false);
						pListView_all->setVisible(false);
						setBtnTouchEnabled(pListView_all, false);

						pListView_siliao->setTouchEnabled(false);
						pListView_siliao->setBounceEnabled(false);
						pListView_siliao->setVisible(false);
						setBtnTouchEnabled(pListView_siliao, false);

						pListView_duiwu->setTouchEnabled(false);
						pListView_duiwu->setBounceEnabled(false);
						pListView_duiwu->setVisible(false);
						setBtnTouchEnabled(pListView_duiwu, false);

						pListView_chengshi->setTouchEnabled(false);
						pListView_chengshi->setBounceEnabled(false);
						pListView_chengshi->setVisible(false);
						setBtnTouchEnabled(pListView_chengshi, false);

						pListView_shijie->setTouchEnabled(false);
						pListView_shijie->setBounceEnabled(false);
						pListView_shijie->setVisible(false);
						setBtnTouchEnabled(pListView_shijie, false);

						pListView_bangpai->setTouchEnabled(false);
						pListView_bangpai->setBounceEnabled(false);
						pListView_bangpai->setVisible(false);
						setBtnTouchEnabled(pListView_bangpai, false);

						pListView_faction->setTouchEnabled(false);
						pListView_faction->setBounceEnabled(false);
						pListView_faction->setVisible(false);
						setBtnTouchEnabled(pListView_faction, false);
					}
					break;
					case 8:
					{//附近
					
						g_GameWorld->setchatCurChannel("CH_NEARBY");

						pListView_fujing->setTouchEnabled(true);
						pListView_fujing->setBounceEnabled(true);
						pListView_fujing->setVisible(true);
						setBtnTouchEnabled(pListView_fujing, true);

						pListView_all->setTouchEnabled(false);
						pListView_all->setBounceEnabled(false);
						pListView_all->setVisible(false);
						setBtnTouchEnabled(pListView_all, false);

						pListView_siliao->setTouchEnabled(false);
						pListView_siliao->setBounceEnabled(false);
						pListView_siliao->setVisible(false);
						setBtnTouchEnabled(pListView_siliao, false);

						pListView_duiwu->setTouchEnabled(false);
						pListView_duiwu->setBounceEnabled(false);
						pListView_duiwu->setVisible(false);
						setBtnTouchEnabled(pListView_duiwu, false);

						pListView_chengshi->setTouchEnabled(false);
						pListView_chengshi->setBounceEnabled(false);
						pListView_chengshi->setVisible(false);
						setBtnTouchEnabled(pListView_chengshi, false);

						pListView_shijie->setTouchEnabled(false);
						pListView_shijie->setBounceEnabled(false);
						pListView_shijie->setVisible(false);
						setBtnTouchEnabled(pListView_shijie, false);

						pListView_bangpai->setTouchEnabled(false);
						pListView_bangpai->setBounceEnabled(false);
						pListView_bangpai->setVisible(false);
						setBtnTouchEnabled(pListView_bangpai, false);

						pListView_faction->setTouchEnabled(false);
						pListView_faction->setBounceEnabled(false);
						pListView_faction->setVisible(false);
						setBtnTouchEnabled(pListView_faction, false);

						pListView_tongzhi->setTouchEnabled(false);
						pListView_tongzhi->setBounceEnabled(false);
						pListView_tongzhi->setVisible(false);
						setBtnTouchEnabled(pListView_tongzhi, false);
					}
					break;
				case 1:
					{//全部频道
							pTatCa->CheckButton(true); //1
							pTheGioi->CheckButton(false); //2
							pMat->CheckButton(false); //5
							pToDoi->CheckButton(false); //4
							pBangHoi->CheckButton(false); //3
							pHeThong->CheckButton(false); //6
							
							g_GameWorld->setchatCurChannel("CH_NEARBY");
							
							pListView_all->setTouchEnabled(true);
							pListView_all->setBounceEnabled(true);
							pListView_all->setVisible(true);
							setBtnTouchEnabled(pListView_all,true);

							pListView_fujing->setTouchEnabled(false);
							pListView_fujing->setBounceEnabled(false);
							pListView_fujing->setVisible(false);
							setBtnTouchEnabled(pListView_fujing, false);


							pListView_siliao->setTouchEnabled(false);
							pListView_siliao->setBounceEnabled(false);
							pListView_siliao->setVisible(false);
							setBtnTouchEnabled(pListView_siliao,false);

							pListView_duiwu->setTouchEnabled(false);
							pListView_duiwu->setBounceEnabled(false);
							pListView_duiwu->setVisible(false);
							setBtnTouchEnabled(pListView_duiwu,false);

							pListView_chengshi->setTouchEnabled(false);
							pListView_chengshi->setBounceEnabled(false);
							pListView_chengshi->setVisible(false);
							setBtnTouchEnabled(pListView_chengshi,false);

							pListView_shijie->setTouchEnabled(false);
							pListView_shijie->setBounceEnabled(false);
							pListView_shijie->setVisible(false);
							setBtnTouchEnabled(pListView_shijie,false);

							pListView_bangpai->setTouchEnabled(false);
							pListView_bangpai->setBounceEnabled(false);
							pListView_bangpai->setVisible(false);
							setBtnTouchEnabled(pListView_bangpai,false);

							pListView_faction->setTouchEnabled(false);
							pListView_faction->setBounceEnabled(false);
							pListView_faction->setVisible(false);
							setBtnTouchEnabled(pListView_faction,false);

							pListView_tongzhi->setTouchEnabled(false);
							pListView_tongzhi->setBounceEnabled(false);
							pListView_tongzhi->setVisible(false);
							setBtnTouchEnabled(pListView_tongzhi, false);
					}
					break;
				case 2:
					{//世界频道
							pTatCa->CheckButton(false); //1
							pTheGioi->CheckButton(true); //2
							pMat->CheckButton(false); //5
							pToDoi->CheckButton(false); //4
							pBangHoi->CheckButton(false); //3
							pHeThong->CheckButton(false); //6
							
							g_GameWorld->setchatCurChannel("CH_WORLD");
							
							pListView_all->setTouchEnabled(false);
							pListView_all->setBounceEnabled(false);
							pListView_all->setVisible(false);
							setBtnTouchEnabled(pListView_all,false);

							pListView_fujing->setTouchEnabled(false);
							pListView_fujing->setBounceEnabled(false);
							pListView_fujing->setVisible(false);
							setBtnTouchEnabled(pListView_fujing, false);

							pListView_siliao->setTouchEnabled(false);
							pListView_siliao->setBounceEnabled(false);
							pListView_siliao->setVisible(false);
							setBtnTouchEnabled(pListView_siliao,false);

							pListView_duiwu->setTouchEnabled(false);
							pListView_duiwu->setBounceEnabled(false);
							pListView_duiwu->setVisible(false);
							setBtnTouchEnabled(pListView_duiwu,false);

							pListView_chengshi->setTouchEnabled(false);
							pListView_chengshi->setBounceEnabled(false);
							pListView_chengshi->setVisible(false);
							setBtnTouchEnabled(pListView_chengshi,false);

							pListView_shijie->setTouchEnabled(true);
							pListView_shijie->setBounceEnabled(true);
							pListView_shijie->setVisible(true);
							setBtnTouchEnabled(pListView_shijie,true);

							pListView_bangpai->setTouchEnabled(false);
							pListView_bangpai->setBounceEnabled(false);
							pListView_bangpai->setVisible(false);
							setBtnTouchEnabled(pListView_bangpai,false);

							pListView_faction->setTouchEnabled(false);
							pListView_faction->setBounceEnabled(false);
							pListView_faction->setVisible(false);
							setBtnTouchEnabled(pListView_faction,false);

							pListView_tongzhi->setTouchEnabled(false);
							pListView_tongzhi->setBounceEnabled(false);
							pListView_tongzhi->setVisible(false);
							setBtnTouchEnabled(pListView_tongzhi, false);
					}
					break;
				case 3:
					{//城市频道
						pTatCa->CheckButton(false); //1
						pTheGioi->CheckButton(false); //2
						pMat->CheckButton(false); //5
						pToDoi->CheckButton(false); //4
						pBangHoi->CheckButton(true); //3
						pHeThong->CheckButton(false); //6
						
						g_GameWorld->setchatCurChannel("CH_CITY");

						pListView_all->setTouchEnabled(false);
						pListView_all->setBounceEnabled(false);
						pListView_all->setVisible(false);
						setBtnTouchEnabled(pListView_all,false);

						pListView_fujing->setTouchEnabled(false);
						pListView_fujing->setBounceEnabled(false);
						pListView_fujing->setVisible(false);
						setBtnTouchEnabled(pListView_fujing, false);

						pListView_siliao->setTouchEnabled(false);
						pListView_siliao->setBounceEnabled(false);
						pListView_siliao->setVisible(false);
						setBtnTouchEnabled(pListView_siliao,false);

						pListView_duiwu->setTouchEnabled(false);
						pListView_duiwu->setBounceEnabled(false);
						pListView_duiwu->setVisible(false);
						setBtnTouchEnabled(pListView_duiwu,false);

						pListView_chengshi->setTouchEnabled(true);
						pListView_chengshi->setBounceEnabled(true);
						pListView_chengshi->setVisible(true);
						setBtnTouchEnabled(pListView_chengshi,true);

						pListView_shijie->setTouchEnabled(false);
						pListView_shijie->setBounceEnabled(false);
						pListView_shijie->setVisible(false);
						setBtnTouchEnabled(pListView_shijie,false);

						pListView_bangpai->setTouchEnabled(false);
						pListView_bangpai->setBounceEnabled(false);
						pListView_bangpai->setVisible(false);
						setBtnTouchEnabled(pListView_bangpai,false);

						pListView_faction->setTouchEnabled(false);
						pListView_faction->setBounceEnabled(false);
						pListView_faction->setVisible(false);
						setBtnTouchEnabled(pListView_faction,false);

						pListView_tongzhi->setTouchEnabled(false);
						pListView_tongzhi->setBounceEnabled(false);
						pListView_tongzhi->setVisible(false);
						setBtnTouchEnabled(pListView_tongzhi, false);
					}
					break;
				case 4:
					{//队伍频道
						pTatCa->CheckButton(false); //1
						pTheGioi->CheckButton(false); //2
						pMat->CheckButton(false); //5
						pToDoi->CheckButton(true); //4
						pBangHoi->CheckButton(false); //3
						pHeThong->CheckButton(false); //6
					
						g_GameWorld->setchatCurChannel("CH_TEAM");

						pListView_all->setTouchEnabled(false);
						pListView_all->setBounceEnabled(false);
						pListView_all->setVisible(false);
						setBtnTouchEnabled(pListView_all,false);

						pListView_fujing->setTouchEnabled(false);
						pListView_fujing->setBounceEnabled(false);
						pListView_fujing->setVisible(false);
						setBtnTouchEnabled(pListView_fujing, false);

						pListView_siliao->setTouchEnabled(false);
						pListView_siliao->setBounceEnabled(false);
						pListView_siliao->setVisible(false);
						setBtnTouchEnabled(pListView_siliao,false);

						pListView_duiwu->setTouchEnabled(true);
						pListView_duiwu->setBounceEnabled(true);
						pListView_duiwu->setVisible(true);
						setBtnTouchEnabled(pListView_duiwu,true);

						pListView_chengshi->setTouchEnabled(false);
						pListView_chengshi->setBounceEnabled(false);
						pListView_chengshi->setVisible(false);
						setBtnTouchEnabled(pListView_chengshi,false);

						pListView_shijie->setTouchEnabled(false);
						pListView_shijie->setBounceEnabled(false);
						pListView_shijie->setVisible(false);
						setBtnTouchEnabled(pListView_shijie,false);

						pListView_bangpai->setTouchEnabled(false);
						pListView_bangpai->setBounceEnabled(false);
						pListView_bangpai->setVisible(false);
						setBtnTouchEnabled(pListView_bangpai,false);

						pListView_faction->setTouchEnabled(false);
						pListView_faction->setBounceEnabled(false);
						pListView_faction->setVisible(false);
						setBtnTouchEnabled(pListView_faction,false);

						pListView_tongzhi->setTouchEnabled(false);
						pListView_tongzhi->setBounceEnabled(false);
						pListView_tongzhi->setVisible(false);
						setBtnTouchEnabled(pListView_tongzhi, false);
					}
					break;
				case 5:
					{//私聊频道
						pTatCa->CheckButton(false); //1
						pTheGioi->CheckButton(false); //2
						pMat->CheckButton(true); //5
						pToDoi->CheckButton(false); //4
						pBangHoi->CheckButton(false); //3
						pHeThong->CheckButton(false); //6
						
						g_GameWorld->setchatCurChannel("CH_JABBER");

						pListView_all->setTouchEnabled(false);
						pListView_all->setBounceEnabled(false);
						pListView_all->setVisible(false);
						setBtnTouchEnabled(pListView_all,false);

						pListView_fujing->setTouchEnabled(false);
						pListView_fujing->setBounceEnabled(false);
						pListView_fujing->setVisible(false);
						setBtnTouchEnabled(pListView_fujing, false);

						pListView_siliao->setTouchEnabled(true);
						pListView_siliao->setBounceEnabled(true);
						pListView_siliao->setVisible(true);
						setBtnTouchEnabled(pListView_siliao,true);

						pListView_duiwu->setTouchEnabled(false);
						pListView_duiwu->setBounceEnabled(false);
						pListView_duiwu->setVisible(false);
						setBtnTouchEnabled(pListView_duiwu,false);

						pListView_chengshi->setTouchEnabled(false);
						pListView_chengshi->setBounceEnabled(false);
						pListView_chengshi->setVisible(false);
						setBtnTouchEnabled(pListView_chengshi,false);

						pListView_shijie->setTouchEnabled(false);
						pListView_shijie->setBounceEnabled(false);
						pListView_shijie->setVisible(false);
						setBtnTouchEnabled(pListView_shijie,false);

						pListView_bangpai->setTouchEnabled(false);
						pListView_bangpai->setBounceEnabled(false);
						pListView_bangpai->setVisible(false);
						setBtnTouchEnabled(pListView_bangpai,false);

						pListView_faction->setTouchEnabled(false);
						pListView_faction->setBounceEnabled(false);
						pListView_faction->setVisible(false);
						setBtnTouchEnabled(pListView_faction,false);

						pListView_tongzhi->setTouchEnabled(false);
						pListView_tongzhi->setBounceEnabled(false);
						pListView_tongzhi->setVisible(false);
						setBtnTouchEnabled(pListView_tongzhi, false);
					}
					break;
				case 6:
					{//队伍频道 \Spr\Ui3\主界面\主界面按钮-闲聊频道选择.spr
						pTatCa->CheckButton(false); //1
						pTheGioi->CheckButton(false); //2
						pMat->CheckButton(false); //5
						pToDoi->CheckButton(false); //4
						pBangHoi->CheckButton(false); //3
						pHeThong->CheckButton(true); //6
						
						g_GameWorld->setchatCurChannel("CH_TONG");

						pListView_all->setTouchEnabled(false);
						pListView_all->setBounceEnabled(false);
						pListView_all->setVisible(false);
						setBtnTouchEnabled(pListView_all,false);

						pListView_fujing->setTouchEnabled(false);
						pListView_fujing->setBounceEnabled(false);
						pListView_fujing->setVisible(false);
						setBtnTouchEnabled(pListView_fujing, false);

						pListView_siliao->setTouchEnabled(false);
						pListView_siliao->setBounceEnabled(false);
						pListView_siliao->setVisible(false);
						setBtnTouchEnabled(pListView_siliao,false);

						pListView_duiwu->setTouchEnabled(false);
						pListView_duiwu->setBounceEnabled(false);
						pListView_duiwu->setVisible(false);
						setBtnTouchEnabled(pListView_duiwu,false);

						pListView_chengshi->setTouchEnabled(false);
						pListView_chengshi->setBounceEnabled(false);
						pListView_chengshi->setVisible(false);
						setBtnTouchEnabled(pListView_chengshi,false);

						pListView_shijie->setTouchEnabled(false);
						pListView_shijie->setBounceEnabled(false);
						pListView_shijie->setVisible(false);
						setBtnTouchEnabled(pListView_shijie,false);

						pListView_bangpai->setTouchEnabled(true);
						pListView_bangpai->setBounceEnabled(true);
						pListView_bangpai->setVisible(true);
						setBtnTouchEnabled(pListView_bangpai,true);

						pListView_faction->setTouchEnabled(false);
						pListView_faction->setBounceEnabled(false);
						pListView_faction->setVisible(false);
						setBtnTouchEnabled(pListView_faction,false);

						pListView_tongzhi->setTouchEnabled(false);
						pListView_tongzhi->setBounceEnabled(false);
						pListView_tongzhi->setVisible(false);
						setBtnTouchEnabled(pListView_tongzhi, false);
					}
					break;
				case 7:
					{//门派
						g_GameWorld->setchatCurChannel("CH_FACTION");

						pListView_faction->setTouchEnabled(true);
						pListView_faction->setBounceEnabled(true);
						pListView_faction->setVisible(true);
						setBtnTouchEnabled(pListView_faction,true);

						pListView_fujing->setTouchEnabled(false);
						pListView_fujing->setBounceEnabled(false);
						pListView_fujing->setVisible(false);
						setBtnTouchEnabled(pListView_fujing, false);

						pListView_all->setTouchEnabled(false);
						pListView_all->setBounceEnabled(false);
						pListView_all->setVisible(false);
						setBtnTouchEnabled(pListView_all,false);

						pListView_siliao->setTouchEnabled(false);
						pListView_siliao->setBounceEnabled(false);
						pListView_siliao->setVisible(false);
						setBtnTouchEnabled(pListView_siliao,false);

						pListView_duiwu->setTouchEnabled(false);
						pListView_duiwu->setBounceEnabled(false);
						pListView_duiwu->setVisible(false);
						setBtnTouchEnabled(pListView_duiwu,false);

						pListView_chengshi->setTouchEnabled(false);
						pListView_chengshi->setBounceEnabled(false);
						pListView_chengshi->setVisible(false);
						setBtnTouchEnabled(pListView_chengshi,false);

						pListView_shijie->setTouchEnabled(false);
						pListView_shijie->setBounceEnabled(false);
						pListView_shijie->setVisible(false);
						setBtnTouchEnabled(pListView_shijie,false);

						pListView_bangpai->setTouchEnabled(false);
						pListView_bangpai->setBounceEnabled(false);
						pListView_bangpai->setVisible(false);
						setBtnTouchEnabled(pListView_bangpai,false);

						pListView_tongzhi->setTouchEnabled(false);
						pListView_tongzhi->setBounceEnabled(false);
						pListView_tongzhi->setVisible(false);
						setBtnTouchEnabled(pListView_tongzhi, false);
					}
			break;
		default:
			break;
	}
}


void Kuiplayerfun::touchPageBtnEvent(CCObject *pSender, TouchEventType type)
{
    CCLOG("Kuiplayerfun touchPageBtnEvent 603");
	if  (!g_pCoreShell || !g_GameWorld) return;

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::YELLOW);
				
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
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}


void Kuiplayerfun::setchatCurChannel(char  *name)
{

}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void Kuiplayerfun::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_close_3.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_colse_normal = CCSprite::createWithTexture(bgCur);
	sprite_colse_normal->setAnchorPoint(ccp(0, 0));
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_colse_select = CCSprite::createWithTexture(bgCur);
	sprite_colse_select->setAnchorPoint(ccp(0, 0));

	CCMenuItemSprite* colseConfirm = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(Kuiplayerfun::buttonCallBackFunc));
	colseConfirm->setScale(0.7);
	colseConfirm->setPosition(ccp(m_size.width / 2 + 100, -4));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\playerfun\\btn_new.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Refresh_normal = CCSprite::createWithTexture(bgCur);
	sprite_Refresh_normal->setAnchorPoint(ccp(0, 0));
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Refresh_select = CCSprite::createWithTexture(bgCur);
	sprite_Refresh_select->setAnchorPoint(ccp(0, 0));

	CCMenuItemSprite* RefreshConfirm = CCMenuItemSprite::create(sprite_Refresh_normal, sprite_Refresh_select, this, menu_selector(Kuiplayerfun::btnCallBackFunc));
	RefreshConfirm->setScale(0.7);
	RefreshConfirm->setPosition(ccp(m_size.width / 2 - 100, -4));
	RefreshConfirm->setTag(4);

	//加入菜单
	CCMenu* menu = CCMenu::create(colseConfirm, RefreshConfirm, NULL);
	menu->setAnchorPoint(ccp(0, 0));
	menu->setPosition(ccp(0, 17));
	ParentNode_Team->addChild(menu);


	//---------------------------------------------------------------------------
	KUiPlayerTeam mTeam;
	ZeroMemory(&mTeam, sizeof(mTeam));
	if (g_pCoreShell->TeamOperation(TEAM_OI_GD_INFO, (unsigned long)&mTeam, 0)) //没有队伍 就创建一支队伍
	{//有队伍
		if (mTeam.bTeamLeader)
		{//队长
			//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("提示:已经是队长,不能选择队员！");
		}
		else
		{//队员
		}
	}
	else
	{//没有队伍
	}

	//QueryAllChannel();
}




void Kuiplayerfun::_removeDelegate(bool isThis)
{
	/*pNearbyPlayerslistView->setTouchEnabled(isThis);
	pNearbyPlayerslistView->setBounceEnabled(isThis);

	pPlayersListView->setTouchEnabled(isThis);
	pPlayersListView->setBounceEnabled(isThis);*/
	this->setTouchEnabled(isThis);

	if (isThis)
		ParentNode_Team->setPosition(ccp(origin.x+ m_size.width/2+10, origin.y + visibleSize.height/2));
	else
		ParentNode_Team->setPosition(ccp(-(m_size.width+ origin.x),winSize.height/2));
	//CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this);//删除委托
}
//刷新按钮 删除聊天信息
void Kuiplayerfun::btnCallBackFunc(CCObject * pSender)
{
	if (pListView_all)
	   pListView_all->removeAllItems();

	if (pListView_fujing)
		pListView_fujing->removeAllItems();

	if (pListView_shijie)
		pListView_shijie->removeAllItems();
	if (pListView_chengshi)
		pListView_chengshi->removeAllItems();
	if (pListView_duiwu)
		pListView_duiwu->removeAllItems();
	if (pListView_bangpai)
		pListView_bangpai->removeAllItems();
	if (pListView_faction)
		pListView_faction->removeAllItems();

	if (pListView_tongzhi)
		pListView_tongzhi->removeAllItems();
}
//执行上层对象的回调函数，关闭弹出框
void Kuiplayerfun::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	//this->removeFromParent();
}

//关闭弹出框
void Kuiplayerfun::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

//点击按钮回调函数
//void Kuiplayerfun::oktouchEvent(CCObject *pSender, TouchEventType type)
//{
//	if  (!g_pCoreShell || !g_GameWorld) return;
//
//	switch (type)
//	{
//	case TOUCH_EVENT_BEGAN://Touch Down
//		{
//			if (pSender)
//			{
//				Button* nTbtn = (Button*)pSender;
//				nTbtn->setTitleColor(Color3B::YELLOW);
//
//				if (nTbtn->getTag()==7)
//				{
//			      char nRoleName[64];
//			      ZeroMemory(nRoleName,sizeof(nRoleName));
//			      if (pfindEditBox)
//				     t_sprintf(nRoleName, "%s", pfindEditBox->getText());
//
//			      if  (nRoleName[0]==0)
//			      {
//				   ccMessageBox_new("玩家名称错误","提示");
//				   break;
//			      }
//				  //开始查找某人是否在线的
//			      g_GameWorld->setchatCurChannel("CH_JABBER");
//				  setchatCurChannel("CH_JABBER");
//			      pListView_all->setTouchEnabled(false);
//			      pListView_all->setBounceEnabled(false);
//			      pListView_all->setVisible(false);
//				  setBtnTouchEnabled(pListView_all,false);
//
//			      pListView_siliao->setTouchEnabled(true);
//			      pListView_siliao->setBounceEnabled(true);
//			      pListView_siliao->setVisible(true);
//				  setBtnTouchEnabled(pListView_siliao,true);
//
//			      pListView_duiwu->setTouchEnabled(false);
//			      pListView_duiwu->setBounceEnabled(false);
//			      pListView_duiwu->setVisible(false);
//				  setBtnTouchEnabled(pListView_duiwu,false);
//
//			      pListView_chengshi->setTouchEnabled(false);
//			      pListView_chengshi->setBounceEnabled(false);
//			      pListView_chengshi->setVisible(false);
//				  setBtnTouchEnabled(pListView_chengshi,false);
//
//			      pListView_shijie->setTouchEnabled(false);
//			      pListView_shijie->setBounceEnabled(false);
//			      pListView_shijie->setVisible(false);
//				  setBtnTouchEnabled(pListView_shijie,false);
//
//			      pListView_bangpai->setTouchEnabled(false);
//			      pListView_bangpai->setBounceEnabled(false);
//				  setBtnTouchEnabled(pListView_bangpai,false);
//			      pListView_bangpai->setVisible(false);
//
//				  pListView_faction->setTouchEnabled(false);
//				  pListView_faction->setBounceEnabled(false);
//				  setBtnTouchEnabled(pListView_faction,false);
//				  pListView_faction->setVisible(false);
//				  
//
//				  char nTempName[64];
//				  ZeroMemory(nTempName,sizeof(nTempName));
//				  t_sprintf(nTempName,"%s%s%s","/",nRoleName," ");
//
//				  if  (inputEditBox)
//					    inputEditBox->setText(UTEXT(nTempName,1).c_str());
//
//				  if (g_GameWorld)
//				     g_GameWorld->setchatInputText(UTEXT(nTempName,1).c_str());
//		          break;
//				}
//				//if (__nSelIndex >0)
//				//{		
//				//	if (g_pCoreShell)  
//				//	{
//				//		switch(nTbtn->getTag())
//				//		{
//				//		case 1:
//				//			{//申请交易　　m_cMenuState.m_nState
//				//				if (g_pCoreShell)
//				//					g_pCoreShell->TradeApplyStart(__nSelIndex);
//				//			}
//				//			break;
//				//		case 2:
//				//			{//察看装备
//				//				g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERITEM,0,__nSelIndex);
//				//			}
//				//			break;
//				//		case 3:
//				//			{//仇杀
//				//				g_pCoreShell->OperationRequest(GOI_REVENGE_SOMEONE,0,__nSelIndex);
//				//			}
//				//			break;
//				//		case 4:
//				//			{//申请入队伍
//				//				g_pCoreShell->__ApplyAddTeam(__nSelIndex);
//				//			}
//				//			break;
//				//		case 5:
//				//			{//打开看摊面板
//				//				g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM,0,__nSelIndex);//打开看摊面板
//				//			}
//				//			break;
//				//		case 6:
//				//			{////申请入帮
//
//				//				KTongOperationParam Param;
//				//				KTongMemberItem Player;
//				//				memset(&Player, 0, sizeof(KTongMemberItem));
//				//				memset(&Param, 0, sizeof(KTongOperationParam));
//				//				Param.eOper = TONG_ACTION_APPLY; //操作命令枚举
//				//				/*if(nType == TONG_ACTION_LEAVE)
//				//				{//叛离帮派
//				//					Param.nData[0] = m_nRelation;//客户端本人和帮会的关系
//				//					Param.nData[1] = -1;
//				//				}
//				//				else*/
//				//				{
//				//					Param.nData[0] = Npc[__nSelIndex].m_nFigure; // 被操作成员与帮会的关系
//				//					Param.nData[1] = __nSelIndex;             // 索引号
//				//				}
//				//				//strcpy(Param.szPassword, m_szPassword);
//				//				strcpy(Player.Name, Npc[__nSelIndex].Name);  //操作对象的名称
//				//				g_pCoreShell->TongOperation(GTOI_TONG_ACTION, (unsigned long)&Param, (long)&Player);
//				//				//g_pCoreShell->TongOperation(GTOI_TONG_ACTION, 0,__nSelIndex);
//				//			}
//				//			break;
//				//		default:
//				//			break;
//				//		}
//				//	}
//				//	break;
//				//}
//			}
//		}
//		break;
//	case TOUCH_EVENT_MOVED://Touch Move
//		break;
//
//	case TOUCH_EVENT_ENDED://Touch Up
//		{
//			if (pSender)
//			{
//				Button* nTbtn = (Button*)pSender;
//				nTbtn->setTitleColor(Color3B::WHITE);
//			}
//		}
//		break;
//	case TOUCH_EVENT_CANCELED:
//		break;
//	default:
//		break;
//	}
//}

void Kuiplayerfun::selectedBoxStateEvent(CCObject* pSender, CheckBoxEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;
	switch (type)
	{
	case CHECKBOX_STATE_EVENT_UNSELECTED:
		{
		if (!g_pCoreShell->TeamOperation(TEAM_OI_CLOSE, 0,0))
		    break;

		if  (checkBox)
			checkBox->setSelectedState(false);
		}
		break;
	case CHECKBOX_STATE_EVENT_SELECTED:
		//m_pDisplayValueLabel->setText(CCString::createWithFormat("Selected")->getCString());
		//ccMessageBox_new("选中","选中");
		if (!g_pCoreShell->TeamOperation(TEAM_OI_CLOSE,0,1))
		{//打开失败
		   if  (checkBox)
			   checkBox->setSelectedState(false);
		}
		break;
	default:
		break;
	}
}
void Kuiplayerfun::selectedPlayersListItemEvent(CCObject *pSender, ListViewEventType type,Touch*pTouch)
{
    //ccMessageBox_new("Kuiplayerfun view trang bi o chatlist 749");
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
	{
		ListView* listViewEx = static_cast<ListView*>(pSender);
		if (listViewEx)
		{
			CCMenuItemFont* elementRenderer = nullptr;
			__playrSelIndex = listViewEx->getCurSelectedIndex();
			__CurSelPad = listViewEx->getTag();
			Widget* item = listViewEx->getItem(__playrSelIndex);
			if (item)
			{
				RichText* textRich = static_cast<RichText*>(item);

				if (textRich)
				{
					Vector<RichElement*> textRichElements = textRich->getAllElements();
					for (ssize_t i = 0, size = textRichElements.size(); i < size; ++i)
					{
						RichElement* element = textRichElements.at(i);
						switch (element->getType())
						{
						case RichElement::Type::CUSTOM:
						{
							RichElementCustomNode* elmtCustom = static_cast<RichElementCustomNode*>(element);
							elementRenderer = (CCMenuItemFont*)elmtCustom->getNode();
                            elementRenderer->setFontName(_language_FontPath);
							unsigned int _itemDwIdx = elementRenderer->getCustomTag();
							if (elementRenderer && _itemDwIdx > 0)
							{
								ccColor3B ccColor = { 255,127,0 };
								Vec2 nPos = elementRenderer->getPosition();
								Vec2 nPos1 = textRich->getPosition();
								Vec2 nPos2 = listViewEx->getPosition();
								Vec2 nPos3 = ParentNode_Team->getPosition();
								Size nSizeInfo = elementRenderer->getTextSize();
								Vec2 nPos4 = textRich->convertToNodeSpace(listViewEx->getTouchBeganPosition());

								CCRect rect = CCRectMake(nPos.x, 0, nSizeInfo.width / 2, nSizeInfo.height);
								if (rect.containsPoint(nPos4))
								{
									elementRenderer_Bak = elementRenderer;
									elementRenderer_BakColor = elementRenderer->getTextColor();
									elementRenderer->setTextColor(ccColor);

									UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
									std::string nPlayerName = elementRenderer->GetTagbyKey();
									Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = _itemDwIdx;
									KUiItemLian nLian;
									memset(&nLian, 0, sizeof(KUiItemLian));
									t_sprintf(nLian.nPlayerName, "%s", nPlayerName.c_str());
									nLian.nItemDWID = _itemDwIdx;
									g_pCoreShell->OperationRequest(GOI_ITEM_LIANJIE, (long)&nLian, false);
									Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = 0;
								}
							}
							break;
						}
						default:
							break;
						}
					}

					if (isPadOpenSelPlayerChat)
					{
						if (textRich->getRichTag())
						{
							char nTempName[64], nTempStr[64];
							ZeroMemory(nTempName, sizeof(nTempName));
							ZeroMemory(nTempStr, sizeof(nTempStr));
							std::string nSendNameStr = textRich->getRichString();
							if (nSendNameStr.empty())
								break;
							/*t_sprintf(nTempStr, "%s", nSendNameStr.c_str());
							int nLen = strlen(nTempStr);*/

							/*if (nLen > 0)
								nTempStr[nLen - 1] = ' ';*/
							size_t startpos = std::string::npos;
							int k = 0;
							startpos = nSendNameStr.find(":", k);
							if (startpos != std::string::npos)
							{
								std::string nFirstContent = nSendNameStr.substr(k, startpos - k);
								t_sprintf(nTempStr, "%s", nFirstContent.c_str());//fix by tuanln bo dau cach sau %s
							}

							if (g_StrCmp(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name, nTempStr))
								break;

							Vec2 nPosition = ParentNode_Team->convertToNodeSpace(listViewEx->getTouchBeganPosition());

							if (isPadOpened)
								ParentNode_Team->removeChildByTag(1001);

							KuiSelPlayerChatFunVN* chatfun = KuiSelPlayerChatFunVN::create(nTempStr, nPosition, this, NULL);
							ParentNode_Team->addChild(chatfun, 1, 1001);
							isPadOpened = true;
							/*t_sprintf(nTempName, "%s%s%s", "/", nTempStr, ": "); //vh by tuanln tan gau
							if (g_GameWorld)
								g_GameWorld->setchatInputText(translate(nTempName).c_str());*/

						}
					}
				}
			}
		}
		break;
	}
	case LISTVIEW_ONSELECTEDITEM_END:
	{
		if (elementRenderer_Bak)
		{
			elementRenderer_Bak->setTextColor(elementRenderer_BakColor);
			elementRenderer_Bak = nullptr;
		}
	}
	break;
	default:
		break;
	}
}


void Kuiplayerfun::setBtnTouchEnabled(ListView*listView,bool mEnabled)
{
	if  (!listView) return;
	/*CCArray *items  = listView->getItems();
	int items_count = items->count();*/
	Vector<Widget*> items = listView->getItems();
	int items_count = items.size();

	if  (items_count>0)
	{
		int i;
		for (i=0;i<items_count;i++)
		{
			Widget *item = listView->getItem(i);
			if  (item)
			{
			  Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
			  if  (button)
				  button->setTouchEnabled(mEnabled);
			}
		}
	}
}

//void Kuiplayerfun::selectedItemEvent(CCObject *pSender, ListViewEventType type)
//{
//	switch (type)
//	{
//	case LISTVIEW_ONSELECTEDITEM_START:
//		{
//			ListView* listViewEx = static_cast<ListView*>(pSender);
//			if (listViewEx)
//			{
//				int nCurSelindex = listViewEx->getCurSelectedIndex();
//				if (pfindEditBox)
//				{
//					Widget *item = listViewEx->getItem(nCurSelindex);
//					Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
//					__nSelIndex = button->getTag();//npcindex;
//					pfindEditBox->setText(button->getTitleText().c_str());
//				}
//			}
//				//CCLOG("select child start index = %d", listViewEx->getCurSelectedIndex());
//			break;
//		}
//	case LISTVIEW_ONSELECTEDITEM_END:
//		{
//			break;
//		}
//	default:
//		break;
//	}
//
//	//ccMessageBox_new(msg,"点击事件");
//}


////重写触摸注册函数，重新给定触摸级别
//void Kuiplayerfun::registerWithTouchDispatcher()
//{
//	//这里的触摸优先级设置为－128，与CCMenu同级，保证了屏蔽下方的触摸
//	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,128, true);
//}

CCRect Kuiplayerfun::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void Kuiplayerfun::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_Team->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Team->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}


	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void Kuiplayerfun::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	CCPoint point   = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_Team->setPosition(ccpAdd(ParentNode_Team->getPosition(),diff));
	m_origin      = ParentNode_Team->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool Kuiplayerfun::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{

	CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/,m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	if (m_bScrolling)
	   return true;
	else
	   return false;
}

void Kuiplayerfun::addchatmsg(char * typeName,char * sendName,char * contentt, ListView* listView,int nKind,int nColor,unsigned int nItemDwidx,char*scrSendName,int nPackage)
{
	if  (!listView || !contentt) return;
	
    CCLOG("addchatmsg Kuiplayerfun 1928 nTempTypeName: %s sendName: %s contentt: %s nKind: %d nColor: %d nItemDwidx: %d scrSendName: %s nPackage: %d", typeName, sendName, contentt, nKind, nColor, nItemDwidx, scrSendName, nPackage);
	
    //CCLOG("ADD chat msg: %d", listView->getContentSize().width);
    //ccMessageBox_new("add message Kuiplayerfun 1928");
	/*CCArray *items = listView->getItems();
	int items_count = items->count();*/
/*	Vector<Widget*> items = listView->getItems();
	int items_count = items.size();

	if (items_count>=MSG_MAX_COUNT/2)
	{
		listView->removeItem(0);//删除第一条
		listView->refreshView();
	}
*/
	if (listView->getItems().size() >= MSG_MAX_COUNT/2) 
	{
		listView->removeItem(0); // t? ??ng h?y node con bên trong
		listView->refreshView();
	}

	
	ccColor3B ccNameColor={255,255,255};
	ccColor3B ccContColor={255,255,255};
	ccColor3B Color3B_GREEN_ ={146,255,143}; //146,255,143
	ccColor3B Color3B_BLUE_ ={100,100,255};
	ccColor3B ccZIse_ ={188,64,255};
    //chinh icon spr chat tai day
	//char  *PicPath = "\\update10\\spr\\ui3\\chat\\system.spr";//mau do thong bao" "\\spr\\ui3\\主界面\\聊天频道图示－gm频道.spr";
	
    const char* iconPath = "ui/chat/system.png"; //

	ccColor3B ccBlue_ ={100,100,255};
	ccColor3B ccMauDaCam ={255,227,173};
	ccColor3B ccHongNhat ={255,150,255}; //mat
	ccColor3B ccXanhNhat ={148,255,140}; //thanh thi
	ccColor3B ccXanhLaMa ={173,255,231}; //the gioi
	ccColor3B ccXanhDuongNhat ={66,190,255}; //nhom

	switch(listView->getTag())
	{
	case CH_TONGZHI_LIST:
	case CH_ALL_LIST://all
		{//全部
			switch(nKind)
			{
			case 0:
			case 1:
			case 2:
			case 3:
				{
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
				}
				break;
			case 4:
				{//世界
					ccNameColor=ccWHITE;
					ccContColor=ccXanhLaMa;
                    iconPath = "ui/chat/global.png"; 
				}
				break;
			case 5:
				{//城市
					ccNameColor=ccWHITE;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/bang.png"; 
				}
				break;
			case 6:
				{//帮会 
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
                    const std::string translatedSendName = translate(strCoreInfo["K_MESSAGE_SYSTEM_ANNOUCE_HEAD"].c_str());//cong bo
                    sendName = new char[translatedSendName.length() + 1];
                    strcpy(sendName, translatedSendName.c_str());
					iconPath = "ui/chat/system.png"; 
				}
				break;
			case 7:
				{//队伍
					ccNameColor=ccWHITE;
					ccContColor=ccXanhDuongNhat;
                    iconPath = "ui/chat/team.png"; 
				}
				break; 
			case 8:
				{//门派
					ccNameColor=ccWHITE;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/faction.png"; 
				}
				break;
			case 9:
				{//系统
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
				}
				break;
			case 10:
				{//附近聊天
                   /* if (strcmp("CH_TEAM", g_GameWorld->mCurChannelName) == 0) 
					{
						ccNameColor=ccWHITE;
						ccContColor=ccXanhDuongNhat;
						iconPath = "ui/chat/team.png"; 
                    }
                    else if (strcmp("CH_JABBER", g_GameWorld->mCurChannelName) == 0) 
					{
						if (nColor)
						{//己方
							ccNameColor=ccWHITE;
							ccContColor=ccMauDaCam;
							iconPath = "ui/chat/private1.png"; 
						}
						else
						{//对方
							ccNameColor=ccWHITE;
							ccContColor=ccHongNhat;
							iconPath = "ui/chat/private.png"; 
						}
                    }
                    else if (strcmp("CH_NEARBY", g_GameWorld->mCurChannelName) == 0) 
					{
						ccContColor=Color3B::WHITE;
                        iconPath = "ui/chat/nearby.png"; 
                    }
                    else if (strcmp("CH_TONG", g_GameWorld->mCurChannelName) == 0) 
					{
						ccNameColor=ccWHITE;
						ccContColor=ccYELLOW;
						iconPath = "ui/chat/bang.png"; 
                    }
                    else
                    {
						ccContColor=Color3B::WHITE;*/
                        iconPath = "ui/chat/nearby.png"; 
                   // }
				}
				break;
			case 11:
				{//其他的信息 //muc thong bao
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
				}
				break;
			case 12:
				{//通知
						ccNameColor=ccRED;
						ccContColor=ccYELLOW;
						iconPath = "ui/chat/system.png"; 
				}
			break;
			case 13:
				{//私聊天
					if (nColor)
					{//己方
						ccNameColor=ccWHITE;
						ccContColor=ccMauDaCam;
						iconPath = "ui/chat/private1.png"; 
					}
					else
					{//对方
						ccNameColor=ccWHITE;
						ccContColor=ccHongNhat;
						iconPath = "ui/chat/private.png"; 
					}
				}
			break;
			default:
				{
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
				}
				break;
			}
		}//add chat mat hien thi
		break;
	case CH_FUJING_LIST:
		{//phu can
			ccNameColor=ccWHITE;
			ccContColor=ccWHITE;
			iconPath = "ui/chat/nearby.png"; 
		}
		break;
	case CH_SHIJIE_LIST:
		{//世界
			ccNameColor=ccWHITE;
			ccContColor=ccXanhLaMa;
			iconPath = "ui/chat/global.png"; 
		}
		break;
	case CH_CHENGSHI_LIST:
		{//城市 -> kenh bang
			ccNameColor=ccWHITE;
			ccContColor=ccYELLOW;
			iconPath = "ui/chat/bang.png"; 
		}
		break;
	case CH_DUIWU_LIST:
		{//队伍
			ccNameColor=ccWHITE;
			ccContColor=ccBlue_;
			iconPath = "ui/chat/team.png"; 
		}
		break;
	case CH_SILIAO_LIST:
		{//私聊
		  if  (nKind)
		  {//客户端本人
			  ccNameColor=ccWHITE;
			  ccContColor=ccMauDaCam;
			  iconPath = "ui/chat/private1.png"; 
		  }
		  else
		  {//对方
			ccNameColor=ccWHITE;
			ccContColor=ccHongNhat;
			iconPath = "ui/chat/private.png"; 
		  }
		}
		break;
	case CH_BANGPAI_LIST:
		{//帮派 -> cong bo
			//ccNameColor=ccc3(255,244,0);
            const std::string translatedSendName = translate(strCoreInfo["K_MESSAGE_SYSTEM_ANNOUCE_HEAD"].c_str());//cong bo
            sendName = new char[translatedSendName.length() + 1];
            strcpy(sendName, translatedSendName.c_str());
			ccNameColor=ccRED;
			ccContColor=ccYELLOW;
			iconPath = "ui/chat/system.png"; 
		}
		break;
	case CH_FACTION_LIST:
		{//门派
			ccNameColor=ccWHITE;
			ccContColor=ccYELLOW;
			iconPath = "ui/chat/faction.png";
		}
		break;
	default:
		{
			ccNameColor=ccRED;
			ccContColor=ccYELLOW;
			iconPath = "ui/chat/system.png"; 
		}
		break;
	}

	CCSize nRenderSize;
	nRenderSize.width  = bgSize.width;
	nRenderSize.height = 14;
	RichText  * chatRickText = RichText::create();
	chatRickText->setTouchEnabled(true);
//	chatRickText->setAnchorTextBold(true);
//	chatRickText->setAnchorTextOutline(true, Color3B::BLACK, 2);
	chatRickText->setVerticalSpace(2.0);
	chatRickText->setContentSize(nRenderSize);
	chatRickText->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
	chatRickText->setAnchorPoint(ccp(0,0));

	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
/*	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_one(PicPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur)
	{
		RichElementImage* Pic = RichElementImage::create(2,Color3B::WHITE,255,bgCur); 
		if (Pic)
		{
			Pic->setTextureType(1);
			//Pic->setUrl("http://www.hao123.com");
            if(checksize)
            {
                Pic->setWidth(25);
                Pic->setHeight(25);
            }
			chatRickText->pushBackElement(Pic);
		}
	}
	bgCur = NULL;*/
	
    RichElementImage* Pic = RichElementImage::create(3, Color3B::WHITE, 255, iconPath);
	if (Pic)
	{
		//Pic->setTextureType(1);
        Pic->setWidth(23);
        Pic->setHeight(13);
		chatRickText->pushBackElement(Pic);
	}

	float  _fontSize = 14;


	/*ccColor4B _ccColor = ccc4(0, 93, 57, 120);
	int nTempColor =2;
	KuiEffect *ncolorLayer_1 = KuiEffect::create(Vec2(0, 0), Size(50,50), _ccColor, nTempColor, this, NULL);
	RichElementCustomNode *A_custTomNode = RichElementCustomNode::create(2, ccNameColor, 255, ncolorLayer_1);
	chatRickText->pushBackElement(A_custTomNode);*/
	
	/*RichElementText* senname = RichElementText::create(1, ccNameColor, 255, UTEXT(sendName, 1).c_str(), _language_FontPath, 12);
	if (senname)
		chatRickText->pushBackElement(senname);*/
	//Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
/*	CCMenuItemFont *senNameItem = CCMenuItemFont::create(sendName, this, menu_selector(Kuiplayerfun::menuNameCallback)); //fix by tuanln vh ten nhan vat
	CCSize _iTenSize = senNameItem->getTextSize();
	senNameItem->setTextColor(ccNameColor); //ccNameColor
	senNameItem->setFontSizeObj(_fontSize);
    senNameItem->setFontName(_language_FontPath);
	//senNameItem->setPositionX(_iTenSize.width/2);
	//senNameItem->setPositionY(_fontSize/2);
    CCLOG("sendName 2182: %s", sendName);
	if (typeName)
	{
		senNameItem->setTag(1);
		senNameItem->setTempString(sendName);
	}*/

	Label* label = Label::create(sendName, _language_FontPath, _fontSize);
	label->enableOutline(Color4B::BLACK, 1);
	label->setColor(ccNameColor);
	CCMenuItemLabel* senNameItem = CCMenuItemLabel::create(label, this, menu_selector(Kuiplayerfun::menuNameCallback));
	CCSize _iTenSize = senNameItem->getContentSize();
	CCLOG("sendName 2182: %s", sendName);
	if (typeName)
	{
		senNameItem->setTag(1);
		senNameItem->setTempString(sendName);
	}

	/*CCMenu *ItemMenu = CCMenu::create(senNameItem,NULL);
	ItemMenu->setTouchEnabled(true);
	ItemMenu->setTouchMode(kCCTouchesOneByOne);
	ItemMenu->setAnchorPoint(ccp(0,0));
	ItemMenu->setGlobalZOrder(_globalZOrder);
	ItemMenu->setContentSize(_iTenSize);*/

	RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2,ccNameColor,255, senNameItem);
    
	chatRickText->pushBackElement(_custTomNode);


	//ui::Button* custom_button = ui::Button::create();
	////custom_button->setAnchorPoint(ccp(0,0));
	//custom_button->setName("TextButton");
	//custom_button->setTouchEnabled(true);
	//custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
	//custom_button->setScale9Enabled(true);
	//custom_button->setTitleFontSize(_fontSize);
	//custom_button->setTitleText(UTEXT(sendName, 1));
	//custom_button->setSize(CCSizeMake(custom_button->getTitleContentSize().width, 20));
	//custom_button->setTitleAlignment(TextHAlignment::LEFT);
	////custom_button->setTitleColor(Color3B::YELLOW);
	//custom_button->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
	////custom_button->setPosition(ccp(400 - 30, 25 / 2));
	////custom_button->setTagbyKey("-1");//是父节点
	////custom_button->setUserData(pNode);
	////Layout *customitem = Layout::create();
	////customitem->setSize(CCSizeMake(custom_button->getTitleContentSize().width, 20));
	////customitem->addChild(custom_button);
	//RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, Color3B::WHITE, 255, custom_button);
	//chatRickText->pushBackElement(_custTomNode);


	std::string nTempContent = contentt;
	int  nLength = nTempContent.length();
	std::string nFirstContent = "";
	std::string nNxetContent  = "";
	std::string nPicPsth  = "";
	int n=0;
	size_t startpos=std::string::npos;
	int k=0;
	//111<img=222.spr>333<img=444.spr>123456
	do 
	{
		if (k>=nLength) break;
		startpos  = nTempContent.find("(:",k); //图片
		if  (startpos != std::string::npos) 
		{//找到了
				nFirstContent = nTempContent.substr(k, startpos-k);        //前面的内容
				
				if (!nFirstContent.empty())
				{//前面有内容
//-------------------------------------------------------------------------------------------前面部分判断开始	
					     char nPath[512];
						 int n=0,nLength_f = nFirstContent.length();
						 std::string nFirstContent_f = "",nNxetContent_f  = "",_strColor="";
						 //col
						 size_t startpos_f=std::string::npos;
						 do 
						 {
							 if (n>=nLength_f) break;
							 startpos_f  = nFirstContent.find("<c=",n);//<col=1>xxxxx<col>
							 if  (startpos_f != std::string::npos) 
							 {//如果存在
									 nFirstContent_f = nFirstContent.substr(n, startpos_f-n);        //前面的内容
									 if (!nFirstContent_f.empty())
									 {//前面有内容
											 t_sprintf(nPath,"%s",nFirstContent_f.c_str());
											 RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
											 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											 if (Msg)
												 chatRickText->pushBackElement(Msg);
									 }
									 size_t endpos_f    = nFirstContent.find(">",startpos_f);         //继续向前寻找 
									 std::string  _strColorContent = "";
									 if  (endpos_f != std::string::npos) 
									 {//找到了'>' 这个 颜色编号 
											 n = endpos_f+1; //下个循环重这个位置开始
											 _strColor      = nFirstContent.substr(startpos_f+3, endpos_f-startpos_f-3); //提取出来的物品的名称
											 unsigned int colorIndex = 7;

											 if  (!_strColor.empty())
											 {
												 int nColorIndex = -1;
												     nColorIndex  = getColorIndex(_strColor);
												 if  (nColorIndex>-1)
													 colorIndex = nColorIndex;
												 else
												 {//没有的就是数字标示
													 char nTenpChr[32];
													 t_sprintf(nTenpChr, "%s", _strColor.c_str());
													 colorIndex = g_Atoui(nTenpChr);
												 }	
											 }
																					 
											 if  (colorIndex>=s_nColorCount) colorIndex=7;
											 if  (colorIndex<0) colorIndex=7;

											 ccColor3B ccStrtColor =ccc3(s_ColorTable[colorIndex].Red,s_ColorTable[colorIndex].Green,s_ColorTable[colorIndex].Blue);

											 //还要继续前行 查找<col>
											 size_t endpos_f_f = nFirstContent.find("<c>",n);					 
											 if  (endpos_f_f != std::string::npos) 
											 {//找到了颜色结束符号 需要改变颜色的 字符串 
												  _strColorContent = nFirstContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本
											  
												  n = endpos_f_f+3; //下个循环重这个位置开始

												  if  (!_strColorContent.empty())
												  {
													  t_sprintf(nPath,"%s",_strColorContent.c_str());
												
													  if  (nItemDwidx>0)
													  {//如果有连接　就增加按钮
														  CCMenuItemFont *ttsItem = CCMenuItemFont::create(nPath,this, menu_selector(Kuiplayerfun::menuTtsCallback));
														  CCSize _ITenSize = ttsItem->getTextSize();
														  ttsItem->setTextColor(ccStrtColor);
														  ttsItem->setFontSizeObj(_fontSize);
                                                          ttsItem->setFontName(_language_FontPath);
														  /* ttsItem->setPositionX(_ITenSize.width/2);
														   ttsItem->setPositionY(_fontSize/2);*/

														  ttsItem->setCustomTag(nItemDwidx);
														  ttsItem->setTagbyKey(scrSendName);

														  if (typeName)
															  ttsItem->setTempString(sendName);

														  /* CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
														   selectionMenu->setAnchorPoint(ccp(0,0));
														   selectionMenu->setContentSize(_ITenSize);*/
														  RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2,Color3B::WHITE,255,ttsItem);
														  chatRickText->pushBackElement(_custTomNode);
													  }
													  else
													  {//否则增加文字
														  RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,_fontSize);
														  Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
														  if (Msg)
															  chatRickText->pushBackElement(Msg);
													  }
												  }
											 }
											 else
											 {//如果没有找到 '<c>'
												      _strColorContent = nFirstContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
													 t_sprintf(nPath,"%s",_strColorContent.c_str());
													 RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,_fontSize);
													 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
													 if (Msg)
														 chatRickText->pushBackElement(Msg);
													 break;
											 }
									   }
									   else
									   {//如果没有找到'>'  就 去掉<c=x
											_strColorContent = nFirstContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
											if(!_strColorContent.empty())
											{
												t_sprintf(nPath,"%s",_strColorContent.c_str());
												RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
												Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
												if (Msg)
													chatRickText->pushBackElement(Msg);
											}
											break;
									   }
							     }
								 else
								 {//没有找到
									 if (n)
									 {
										 nNxetContent_f = nFirstContent.substr(n, nLength_f);  //剩下的文本
										 if  (!nNxetContent_f.empty())
										 {
											// char nPath[128];
											 t_sprintf(nPath,"%s",nNxetContent_f.c_str());
											 RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
											 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											 if (Msg)
												 chatRickText->pushBackElement(Msg);
										 }
									 }
									 break;
								 }
						 } while (1);


						 if  (!n)
						 {//完全没有 颜色代码的 直接增加了
							 t_sprintf(nPath,"%s",nFirstContent.c_str());
							 RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
							 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							 if (Msg)
								 chatRickText->pushBackElement(Msg);
						 }
				}
//-------------------------------------------------------------------------------------------前面部分判断结束				
				size_t endpos    = nTempContent.find(")",startpos);         //继续向前寻找 
				if  (endpos != std::string::npos) 
				{
					k = endpos+1; //下个循环重这个位置开始
					
					nPicPsth = nTempContent.substr(startpos+2, endpos-startpos-2); //提取出来的pic路径
					char nPath[128];
					t_sprintf(nPath, "%s%s%s", "\\spr\\ui3\\表情\\", nPicPsth.c_str(), ".spr");
					if (strstr(nPath,".spr"))
					{
						//bgCur = _getinidata.findinidata_one(nPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
						bgCur = _getinidata.findinidata_new(nPath, 0, &m_nWidth, &m_nHeight, &nFrams);
						if (bgCur)
						{
							RichElementImage* Pic = RichElementImage::create(2, Color3B::WHITE, 255, bgCur);
							if (Pic)
							{
								char nySprFilePath[64] = { 0 };
								DWORD nFielpahtdwid = g_FileName2Id(nPath);

								Animation*animation = Animation::create();
								for (int i = 0; i < nFrams; i++)
								{//加入动画帧
									t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, i);
									animation->addSpriteFrameWithSprName(nySprFilePath);
								}
								animation->setDelayPerUnit(0.20f);
								animation->setLoops(-1);
								animation->setRestoreOriginalFrame(TRUE);
								Animate* animate = Animate::create(animation);
								Pic->setAnimate(animate);

								Pic->setTextureType(1);
								chatRickText->pushBackElement(Pic);
							}
						}
					}
				}
				else
				break;
		}else
		{//到了最后一个 没有找到了就跳出了
			if (k)
			{
				nNxetContent = nTempContent.substr(k, nLength);  //剩下的文本
				if  (!nNxetContent.empty())
				{
//-------------------------------------------------------------------------------------------后面部分判断开始
					char nPath[512];
					int n=0,nLength_f = nNxetContent.length();
					std::string nNxetContent_f = "",nNxetContent_f_f  = "",_strColor="";
					//col
					size_t startpos_f=std::string::npos;
					do 
					{
						if (n>=nLength_f) break;
						startpos_f  = nNxetContent.find("<c=",n);//<col=1>xxxxx<col>
						if  (startpos_f != std::string::npos) 
						{
							nNxetContent_f = nNxetContent.substr(n, startpos_f-n);        //前面的内容
							if (!nNxetContent_f.empty())
							{
								t_sprintf(nPath,"%s",nNxetContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
							size_t endpos_f    = nNxetContent.find(">",startpos_f);         //继续向前寻找 
							std::string  _strColorContent = "";
							if  (endpos_f != std::string::npos) 
							{//找到了'>' 这个 颜色编号 
								n = endpos_f+1; //下个循环重这个位置开始
								_strColor      = nNxetContent.substr(startpos_f+3, endpos_f-startpos_f-3); //提取出来的物品的名称
								unsigned int colorIndex = 7;

								if  (!_strColor.empty())
								{
									int nColorIndex = -1;
									nColorIndex  = getColorIndex(_strColor);
									if  (nColorIndex>-1)
										colorIndex = nColorIndex;
									else
									{//没有的就是数字标示
										char nTenpChr[32];
										t_sprintf(nTenpChr, "%s", _strColor.c_str());
										colorIndex = g_Atoui(nTenpChr);
									}	
								}

								if  (colorIndex>=s_nColorCount) colorIndex=7;
								if  (colorIndex<0) colorIndex=7;

								ccColor3B ccStrtColor =ccc3(s_ColorTable[colorIndex].Red,s_ColorTable[colorIndex].Green,s_ColorTable[colorIndex].Blue);

								//还要继续前行 查找<col>
								size_t endpos_f_f = nNxetContent.find("<c>",n);					 
								if  (endpos_f_f != std::string::npos) 
								{//找到了颜色结束符号 需要改变颜色的 字符串 
									_strColorContent = nNxetContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本

									n = endpos_f_f+3; //下个循环重这个位置开始
									if  (!_strColorContent.empty())
									{
										t_sprintf(nPath,"%s",_strColorContent.c_str());

										if  (nItemDwidx>0)
										{
											CCMenuItemFont *ttsItem = CCMenuItemFont::create(nPath,this, menu_selector(Kuiplayerfun::menuTtsCallback));
											CCSize _ITenSize = ttsItem->getTextSize();
											ttsItem->setTextColor(ccStrtColor);
											ttsItem->setFontSizeObj(_fontSize);
                                            ttsItem->setFontName(_language_FontPath);
											/*ttsItem->setPositionX(_ITenSize.width/2);
											ttsItem->setPositionY(_fontSize/2);*/

											ttsItem->setCustomTag(nItemDwidx);
											ttsItem->setTagbyKey(scrSendName);

											if (typeName)
												ttsItem->setTempString(sendName);

											/*CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
											selectionMenu->setAnchorPoint(ccp(0,0));
											selectionMenu->setContentSize(_ITenSize);*/
											RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2,Color3B::WHITE,255, ttsItem);
											chatRickText->pushBackElement(_custTomNode);
										}
										else
										{
											RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,_fontSize);
											Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											if (Msg)
												chatRickText->pushBackElement(Msg);
										}
									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,_fontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										chatRickText->pushBackElement(Msg);
									break;
								}
							}
							else
							{//如果没有找到'>'  就 去掉<c=x
								_strColorContent = nNxetContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
								if(!_strColorContent.empty())
								{
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										chatRickText->pushBackElement(Msg);
								}
								break;
							}
						}
						else
						{//没有找到
							if (n)
							{
								nNxetContent_f_f = nNxetContent.substr(n, nLength_f);  //剩下的文本
								if  (!nNxetContent_f_f.empty())
								{
									// char nPath[128];
									t_sprintf(nPath,"%s",nNxetContent_f_f.c_str());
									RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										chatRickText->pushBackElement(Msg);
								}
							}
							break;
						}
					} while (1);


					if  (!n)
					{//完全没有 颜色代码的 直接增加了
						t_sprintf(nPath,"%s",nNxetContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
//-------------------------------------------------------------------------------------------后面部分判断结束	
					/*char nPath[256];
					t_sprintf(nPath,"%s",nNxetContent.c_str());
					RichElementText* Msg = RichElementText::create(2,ccContColor,255,nPath,_language_FontPath,_fontSize); 
					if (Msg)
						chatRickText->pushBackElement(Msg);*/
				}
			}
			break;
		}

	} while (1);

	if  (!k)
	{//如果没有这个 就直接查找就可以了
//-------------------------------------------------------------------------------------------判断开始
		char nPath[512];
		int n=0,nLength_f = nLength;//nTempContent.length();
		std::string nNxetContent_f = "",nNxetContent_f_f  = "",_strColor="";
		//col
		size_t startpos_f=std::string::npos;
		do 
		{
			if (n>=nLength_f) break;
			startpos_f  = nTempContent.find("<c=",n);//<col=1>xxxxx<col>
			if  (startpos_f != std::string::npos) 
			{
				nNxetContent_f = nTempContent.substr(n, startpos_f-n);        //前面的内容
				if (!nNxetContent_f.empty())
				{
					t_sprintf(nPath,"%s",nNxetContent_f.c_str());
					RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
					if (Msg)
						chatRickText->pushBackElement(Msg);
				}
				size_t endpos_f    = nTempContent.find(">",startpos_f);         //继续向前寻找 
				std::string  _strColorContent = "";
				if  (endpos_f != std::string::npos) 
				{//找到了'>' 这个 颜色编号 
					n = endpos_f+1; //下个循环重这个位置开始
					_strColor      = nTempContent.substr(startpos_f+3, endpos_f-startpos_f-3); //提取出来的物品的名称
					unsigned int colorIndex = 7;

					if  (!_strColor.empty())
					{
						int nColorIndex = -1;
						nColorIndex  = getColorIndex(_strColor);
						if  (nColorIndex>-1)
							colorIndex = nColorIndex;
						else
						{//没有的就是数字标示
							char nTenpChr[32];
							t_sprintf(nTenpChr, "%s", _strColor.c_str());
							colorIndex = g_Atoui(nTenpChr);
						}	
					}

					if  (colorIndex>=s_nColorCount) colorIndex=7;
					if  (colorIndex<0) colorIndex=7;

					ccColor3B ccStrtColor =ccc3(s_ColorTable[colorIndex].Red,s_ColorTable[colorIndex].Green,s_ColorTable[colorIndex].Blue);


					//还要继续前行 查找<col>
					size_t endpos_f_f = nTempContent.find("<c>",n);					 
					if  (endpos_f_f != std::string::npos) 
					{//找到了颜色结束符号 需要改变颜色的 字符串 
						float nDis = endpos_f_f-n;
						_strColorContent = nTempContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本

						n = endpos_f_f+3; //下个循环重这个位置开始
						if  (!_strColorContent.empty())
						{
							t_sprintf(nPath,"%s",_strColorContent.c_str());

							if  (nItemDwidx>0)
							{
								CCMenuItemFont *ttsItem = CCMenuItemFont::create(nPath,this, menu_selector(Kuiplayerfun::menuTtsCallback));
								CCSize _ITenSize = ttsItem->getTextSize();
								ttsItem->setTextColor(ccStrtColor);
								ttsItem->setFontSizeObj(_fontSize);
                                ttsItem->setFontName(_language_FontPath);
								/*ttsItem->setPositionX(_ITenSize.width/2);
								ttsItem->setPositionY(_fontSize/2);*/

								ttsItem->setCustomTag(nItemDwidx);
								ttsItem->setTagbyKey(scrSendName);

								if (typeName)
									ttsItem->setTempString(sendName);

								/*CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
								selectionMenu->setAnchorPoint(ccp(0,0));
								selectionMenu->setContentSize(_ITenSize);*/
								RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2,Color3B::WHITE,255,ttsItem);
								chatRickText->pushBackElement(_custTomNode);
							}
							else
							{
								RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,_fontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath,"%s",_strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,_fontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							chatRickText->pushBackElement(Msg);
						break;
					}
				}
				else
				{//如果没有找到'>'  就 去掉<c=x
					_strColorContent = nTempContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
					if(!_strColorContent.empty())
					{
						t_sprintf(nPath,"%s",_strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
					break;
				}
			}
			else
			{//没有找到
				if (n)
				{
					nNxetContent_f_f = nTempContent.substr(n, nLength_f);  //剩下的文本
					if  (!nNxetContent_f_f.empty())
					{
						// char nPath[_fontSize8];
						t_sprintf(nPath,"%s",nNxetContent_f_f.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,_fontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
				}
				break;
			}
		} while (1);


		if  (!n)
		{//完全没有 颜色代码的 直接增加了
		    //t_sprintf(nPath,"%s",nNxetContent.c_str());
			RichElementText* Msg = RichElementText::create(2,ccContColor,255, contentt,_language_FontPath,_fontSize);
			Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
			if (Msg)
				chatRickText->pushBackElement(Msg);
		}
//-------------------------------------------------------------------------------------------判断结束
	}
	chatRickText->adaptRenderers();
	nRenderSize = chatRickText->getRenderSize();
	//chatRickText->setContentSize(nRenderSize);
	//Button* custom_button = Button::create();

	if (typeName)
	{
		chatRickText->setRichTag(1);
		chatRickText->setRichString(sendName);
	}
	else
	{
		chatRickText->setRichTag(0);
		chatRickText->setRichString("");
	}

	//custom_button->setName("TextButton");
	//custom_button->setItemDwidx(nItemDwidx);
	//custom_button->setItemName(scrSendName);
	//custom_button->loadTextures("ui/textbg.png", "ui/state/life_pk.png","");
	//custom_button->setOpacity(0); //255为完全不透明 0为完全透明
	//custom_button->setAnchorPoint(ccp(0,0));
	//custom_button->setScale9Enabled(true);

	//CCSize nBtnSize;
	//nBtnSize.width = nRenderSize.width - 50;
	//nBtnSize.height= nRenderSize.height;
	//custom_button->setSize(nBtnSize);
	//custom_button->setTitleFontSize(12);

	//custom_button->setTitleText(UTEXT(contentt,1));

	//Layout *custom_item = Layout::create();
	//custom_item->setAnchorPoint(ccp(0, 0));
	//custom_item->setSize(nRenderSize);
	//chatRickText->setPosition(ccp(0,0));//nRenderSize.height-16
	//custom_item->addChild(chatRickText,2,2);
	//一行的就对 多行出现问题 
	//int nRowS = chatRickText->getRenderRows();

	//float offsetY=0.0;

	//if (k)
	//	offsetY = 8;

	//if  (nRowS>1)
	//{
	//	float nh = nRenderSize.height/nRowS; //每行的高度
	//	custom_button->setPosition(ccp(0,chatRickText->getPosition().y-offsetY-(nRowS-1)*nh)); //-3
	//}
	//else
	//    custom_button->setPosition(ccp(0,chatRickText->getPosition().y-offsetY)); //-3

	//custom_item->addChild(custom_button,1,1);
    
	listView->pushBackCustomItem(chatRickText);

	listView->refreshView();
	listView->jumpToBottom();
}

void Kuiplayerfun::finish()
{

}

void Kuiplayerfun::closeShowPad(CCNode *pNode)
{

}


void Kuiplayerfun::menuNameCallback(CCObject* pSender)
{
	if (!pSender) return;

	//MessageBox("11111", "222222");

	CCMenuItem * nCurMenu= (CCMenuItem *)pSender;

	if  (nCurMenu->getTag())
	{
		char nTempName[64],nTempStr[64];
		ZeroMemory(nTempName,sizeof(nTempName));
		ZeroMemory(nTempStr,sizeof(nTempStr));
		std::string nSendNameStr=nCurMenu->getTempString();
		if (nSendNameStr.empty())
			return;
		t_sprintf(nTempStr,"%s",nSendNameStr.c_str());
		int nLen =strlen(nTempStr);
		if (nLen>0)
			nTempStr[nLen-1]='\0';

		//如果是客户端本人 就不输入
		if (g_StrCmp(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name,nTempStr))
			return;

		t_sprintf(nTempName,"%s%s%s","/",nTempStr," ");

		if (g_GameWorld)
			g_GameWorld->setchatInputText(translate(nTempName).c_str());

	}
}
// 合成菜单项回调
void Kuiplayerfun::menuTtsCallback(CCObject* pSender)
{

	if (!pSender) return;

	CCMenuItem * nCurMenu= (CCMenuItem *)pSender;

	int _itemDwIdx = nCurMenu->getCustomTag();
	std::string nPlayerName = nCurMenu->GetTagbyKey();

	if (_itemDwIdx>0)
	{
		UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

		Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = _itemDwIdx;
		KUiItemLian nLian;
		memset(&nLian, 0, sizeof(KUiItemLian)); 
		t_sprintf(nLian.nPlayerName,"%s",nPlayerName.c_str());
		nLian.nItemDWID=_itemDwIdx;
		g_pCoreShell->OperationRequest(GOI_ITEM_LIANJIE,(long)&nLian,false);
	}
	Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid =0;
}

void Kuiplayerfun::touchBtnEventBtn(CCObject *pSender, TouchEventType type)
{
	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			char str[128] = { 0 };
			t_sprintf(str, "%s", translate(strCoreInfo["SystemMessage_Check_Btn"].c_str()).c_str());
			ccMessageBox_new(str,"",true);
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
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}


void Kuiplayerfun::closeShowSpritePad(CCNode* pNode)
{

}
//--------------------------------------------------------------------------
//	功能：更新队伍信息
//--------------------------------------------------------------------------
//void Kuiplayerfun::UpdateData(KUiPlayerTeam* pInfo)
//{
//	if (!g_pCoreShell || !g_GameWorld) return;
//	Clear();
//	KUiPlayerLeaderShip	LeaderShip;
//	memset(&LeaderShip, 0, sizeof(KUiPlayerLeaderShip));
//	g_pCoreShell->GetGameData(GDI_PLAYER_LEADERSHIP,(unsigned long)&LeaderShip, 0);  //主角统帅能力相关的数据
//	//char msg[64];
//	//t_sprintf(msg,"%d",LeaderShip.nLeaderShipLevel);
//	//pMoneyLabel->setString(msg);//m_LeaderAbility.SetIntText(LeaderShip.nLeaderShipLevel);  //统帅
//
//	if (pInfo)
//	{
//		m_Info = *pInfo;
//	}
//	else if (!g_pCoreShell->TeamOperation(TEAM_OI_GD_INFO, (unsigned long)&m_Info, 0))//主角所在的队伍信息
//		memset(&m_Info,0,sizeof(m_Info));
//
//	if (m_Info.bTeamLeader)  //如果是队长
//	{//按钮设置
//		if  (checkBox && m_Info.bOpened)
//			checkBox->setSelectedState(true);
//
//	}
//	else
//	{
//		if  (checkBox)
//			checkBox->setSelectedState(false);
//	}
//
//	if (m_Info.cNumMember > 0)
//	{//如果有队伍
//		m_pPlayersList = (KUiPlayerItem*)malloc(sizeof(KUiPlayerItem) * (m_Info.cNumMember));
//		if (m_pPlayersList)
//		{
//			int nCount = g_pCoreShell->TeamOperation(TEAM_OI_GD_MEMBER_LIST,(unsigned long)m_pPlayersList, m_Info.cNumMember);
//			if (nCount == m_Info.cNumMember)
//			{//开始增加列表数据
//                __playerListCount =nCount;
//				for (int i = 0; i < nCount; ++i)
//				{
//					Button* custom_button = Button::create();
//					custom_button->setName("TextButton");
//					custom_button->setTouchEnabled(true);
//					custom_button->loadTextures("ui/textbg.png", "ui/state/life_pk.png","");
//					custom_button->setScale9Enabled(true);
//					custom_button->setSize(btnSize);
//					custom_button->setTitleFontSize(12);
//					char nTempstr[32];
//					t_sprintf(nTempstr,m_pPlayersList[i].Name);
//					custom_button->setTitleText(UTEXT(nTempstr,1));
//
//					Layout *custom_item = Layout::create();
//					custom_item->setSize(btnSize);
//					custom_button->setPosition(ccp(btnSize.width/2, btnSize.height/2));
//					custom_item->addChild(custom_button);
//					custom_item->setTag(m_pPlayersList[i].nIndex);//NpcIndex
//					pListView_all->pushBackCustomItem(custom_item);
//				}
//			}
//		}
//		else
//		{
//			m_Info.cNumMember = 0;
//			__playerListCount = 0;
//		}
//	}
//	OnRefresh();
//}

void Kuiplayerfun::Clear()
{
   //设置按钮状态
	//memset(&m_Info, 0, sizeof(KUiPlayerTeam));
	/*if (m_pPlayersList)
	{
		free(m_pPlayersList);
		m_pPlayersList = NULL;
	}*/

	/*if (m_pNearbyPlayersList)
	{
		free(m_pNearbyPlayersList);
		m_pNearbyPlayersList = NULL;
	}*/

	if (pListView_all)
	{
		pListView_all->removeAllItems();
		pListView_all->refreshView();
	}
	/*if (pNearbyPlayerslistView)
	{
	pNearbyPlayerslistView->removeAllItems();
	pNearbyPlayerslistView->refreshView();
	}*/
}
//聊天系统部分
//************************************
// Method:    PushChannelData
// FullName:  Kuiplayerfun::PushChannelData
// Access:    public 
// Returns:   int
// Qualifier:
// Parameter: DWORD dwID
// Parameter: const char * Buffer
// Parameter: int nLen
//************************************
int	Kuiplayerfun::PushChannelData(DWORD dwID, const char* Buffer, int nLen)
{
    CCLOG("PushChannelData 2945: %s", Buffer);
	if (!m_pActivateChannel)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = 0;
		return -1;
	}
	int nIndex  = GetChannelIndex(dwID);
	if (nIndex >= 0 && this && Buffer && nLen > 0)
	{
		int nRes = m_pActivateChannel[nIndex].ResourceIndex;
		if (nRes >= 0 &&
			m_pActivateChannel[nIndex].uLeftSendMsgNum < m_ChannelsResource[nRes].uSendMsgNum)
		{
			int nCur = IR_GetCurrentTime();
			int nLeft = (nCur - m_pActivateChannel[nIndex].uLastSendMsgTime) > m_ChannelsResource[nRes].uSendMsgInterval ? 0 : (nCur - m_pActivateChannel[nIndex].uLastSendMsgTime);
			nLeft += m_pActivateChannel[nIndex].uLeftSendMsgNum * m_ChannelsResource[nRes].uSendMsgInterval;

			int nOffset = m_pActivateChannel[nIndex].uBufferOffset; //原来的偏移

			unsigned int nSendTime = nCur + nLeft;
			memcpy(m_pActivateChannel[nIndex].Buffer + nOffset, &nSendTime, sizeof(nSendTime));
			nOffset += sizeof(nSendTime);

			unsigned int nItemDwidx = Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid;//g_pCoreShell->GetGameData(GDI_ITEM_LINKDATA,0, 0);
            CCLOG("nItemDwidx 2969: %d", nItemDwidx);
//            char nSprName[128] = { 0 };
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\world.spr");
//            g_StrLower(nSprName);
//            std::string message = std::string(nSprName) + std::string(Buffer);
//
//            int messageLen = message.length();
			memcpy(m_pActivateChannel[nIndex].Buffer + nOffset, &nItemDwidx, sizeof(nItemDwidx));
			nOffset += sizeof(nItemDwidx);

			memcpy(m_pActivateChannel[nIndex].Buffer + nOffset, &nLen, sizeof(nLen));
			nOffset += sizeof(nLen);

			memcpy(m_pActivateChannel[nIndex].Buffer + nOffset, Buffer, nLen);
			nOffset += nLen;
            //memcpy(m_pActivateChannel[nIndex].Buffer + nOffset, message.c_str(), messageLen);
            //nOffset += messageLen;

			m_pActivateChannel[nIndex].uLeftSendMsgNum++;
			m_pActivateChannel[nIndex].uBufferOffset = nOffset;
			Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = 0;
			return nLeft;
		}
	}
	Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = 0;
	return -1;
}

int	Kuiplayerfun::GetChannelData(DWORD& dwID, BYTE& cost, char*& Buffer, int& nLen,int& nIiemDwIdx)
{
	if (this)
	{
		if (!m_pActivateChannel) return 0;
		unsigned int nSendTime = IR_GetCurrentTime();
		for (int i = 0; i < m_nActivateChannels; ++i)
		{
			if (m_pActivateChannel[i].uLeftSendMsgNum > 0)
			{
				unsigned int* pST = (unsigned int*)(m_pActivateChannel[i].Buffer);
				if (*pST <= nSendTime)
				{
					dwID = m_pActivateChannel[i].nChannelID;
					cost = m_pActivateChannel[i].cost;
					nIiemDwIdx = *((unsigned int*)(m_pActivateChannel[i].Buffer + sizeof(unsigned int)));
					nLen = *((int *)(m_pActivateChannel[i].Buffer + sizeof(unsigned int)+ sizeof(unsigned int)));  //原数据的长度
					Buffer = m_pActivateChannel[i].Buffer + sizeof(unsigned int) + sizeof(unsigned int) + sizeof(int); //原数据
					return 1;
				}
			}
		}
	}

	return 0;
}
//出栈
int	Kuiplayerfun::PopChannelData(DWORD dwID)
{
	if (this)
	{
		if (!m_pActivateChannel) return 0;
		unsigned int nSendTime = IR_GetCurrentTime();
		for (int i = 0; i < m_nActivateChannels; ++i)
		{
			if (m_pActivateChannel[i].nChannelID == dwID &&
				m_pActivateChannel[i].uLeftSendMsgNum > 0)
			{
				int nLen = *((int *)(m_pActivateChannel[i].Buffer + sizeof(unsigned int) + sizeof(unsigned int)));
				int nMem = nLen + sizeof(unsigned int) + sizeof(unsigned int) + sizeof(int);
				memmove(m_pActivateChannel[i].Buffer,
					m_pActivateChannel[i].Buffer + nMem,
					m_pActivateChannel[i].uBufferOffset - nMem);
				m_pActivateChannel[i].uBufferOffset -= nMem;
				m_pActivateChannel[i].uLeftSendMsgNum--;
				m_pActivateChannel[i].uLastSendMsgTime = nSendTime; //赋值最后的发送时间

				return 1;
			}
		}
	}

	return 0;
}

void Kuiplayerfun::ReplaceChannelName(char* szDest, size_t nDestSize, char* szSrc) //替换频道中名字？
{
	if (this && szSrc[0] != 0)
	{
		for (int n = 0; n < m_nChannelsResource; n++)
		{
			for (int m = 0; m < MAX_CHANNELRESOURCE; m++)
			{
				if (m_ChannelsResource[n].cShortTitle[m][0] != 0)
				{
					//g_StrCmp
					if (g_StrCmp(m_ChannelsResource[n].cShortTitle[m],szSrc))
					//if (strcmp(szSrc, m_ChannelsResource[n].cShortTitle[m]) == 0)
					{
						strncpy(szDest, m_ChannelsResource[n].cTitle, nDestSize);  //频道的名称 赋值给 目标 Dest 变量
						return;
					}
				}
			}
		}
	}
	strncpy(szDest, szSrc, nDestSize);
}

int	Kuiplayerfun::ReleaseActivateChannelAll()
{
	if (this)
	{
		int nOld = m_nActivateChannels;
		if (m_pActivateChannel)
			delete [] m_pActivateChannel;  //释放内存空间
		m_pActivateChannel = NULL;
		m_nActivateChannels = 0;
		return nOld;
	}
	return 0;
}

//增加新的频道
void Kuiplayerfun::SendChannelSubscribe(int nChannelIndex, bool b)
{//向服务器订阅该频道
	if (nChannelIndex < 0 || nChannelIndex >= m_nActivateChannels)
		return;

	char ProtocolBuffer[sizeof(tagExtendProtoHeader) + sizeof(PLAYERCOMM_SUBSCRIBE)];
	int nProtocolOffset = 0;
	tagExtendProtoHeader* pHead = (tagExtendProtoHeader*)ProtocolBuffer;
	pHead->ProtocolType = c2s_extend;
	nProtocolOffset += sizeof(tagExtendProtoHeader);

	PLAYERCOMM_SUBSCRIBE* pdata = (PLAYERCOMM_SUBSCRIBE*)(ProtocolBuffer + nProtocolOffset);
	pdata->ProtocolFamily = pf_playercommunity;
	pdata->ProtocolID =	playercomm_c2s_subscribe;
	pdata->channelid = m_pActivateChannel[nChannelIndex].nChannelID;
	pdata->subscribe = b;

	nProtocolOffset += sizeof(PLAYERCOMM_SUBSCRIBE);

	pHead->wLength = nProtocolOffset - 1;

	if (g_pCoreShell)
	   g_pCoreShell->SendNewDataToServer(ProtocolBuffer, nProtocolOffset);
}
//创建频道
void Kuiplayerfun::SendQueryChannelID(int nChannelResourceIndex) //增加频道 改变 频道数量
{
	if (nChannelResourceIndex < 0 || nChannelResourceIndex >= m_nChannelsResource)
		return;

	if (FindActivateChannelResourceIndex(m_ChannelsResource[nChannelResourceIndex].cTitle) >= 0)	//已申请过了
		return;

	char ChannelName[__X_NAME_LEN_]={0};
	//ChannelName[0];
	if (m_ChannelsResource[nChannelResourceIndex].cFormatName[0] == 0)
		return;
	if (!ReplaceSpecialField(ChannelName, m_ChannelsResource[nChannelResourceIndex].cFormatName)) //能不能增加频道 要看这里了
	{
		//MessageBox(ChannelName,m_ChannelsResource[nChannelResourceIndex].cFormatName);
		return;
	}
	if (ChannelName[0] == 0)   //是双斜杠 字符
		return;
	//ccMessageBox_new(ChannelName,"TEST");
	/////以下是发协议给 S3Relay 创建频道
	char ProtocolBuffer[sizeof(tagExtendProtoHeader) + sizeof(PLAYERCOMM_QUERYCHANNELID)];
	int nProtocolOffset = 0;
	tagExtendProtoHeader* pHead = (tagExtendProtoHeader*)ProtocolBuffer;
	pHead->ProtocolType = c2s_extend;
	nProtocolOffset += sizeof(tagExtendProtoHeader);

	PLAYERCOMM_QUERYCHANNELID* pdata = (PLAYERCOMM_QUERYCHANNELID*)(ProtocolBuffer + nProtocolOffset);
	pdata->ProtocolFamily = pf_playercommunity;
	pdata->ProtocolID =	playercomm_c2s_querychannelid;
	strncpy(pdata->channel,ChannelName, __X_NAME_LEN_);  //把频道名字发送过去   channel 是含有 双斜杠的 字符

	nProtocolOffset += sizeof(PLAYERCOMM_QUERYCHANNELID);

	pHead->wLength = nProtocolOffset - 1;
	if (g_pCoreShell)
	   g_pCoreShell->SendNewDataToServer(ProtocolBuffer, nProtocolOffset); //通知服务器
}


void Kuiplayerfun::QueryAllChannel()
{
	if (this)
	{
		for (int n = 0; n < m_nChannelsResource; n++)
		{
			SendQueryChannelID(n);
		}
	}
}

BYTE Kuiplayerfun::FindActivateChannelCost(DWORD nChannelID)
{
	if  (!m_pActivateChannel) return -1;
	for (int n = 0; n < m_nActivateChannels; n++)
	{
		if (m_pActivateChannel[n].nChannelID == nChannelID)
			return m_pActivateChannel[n].cost;
	}
	return -1;
}

int	Kuiplayerfun::FindActivateChannelIndexByKey(char* cKey)
{
	if (cKey == NULL || cKey[0] == 0)
		return -1;
	if  (!m_pActivateChannel) return -1;
	for (int n = 0; n < m_nActivateChannels; n++)
	{
		if (m_pActivateChannel[n].ResourceIndex >= 0)
		{
			if (m_ChannelsResource[m_pActivateChannel[n].ResourceIndex].cFormatName[0] != 0)
			{
				char *pdest = strstr(m_ChannelsResource[m_pActivateChannel[n].ResourceIndex].cFormatName, cKey);
				if (pdest)
					return n;
			}
		}
	}
	return -1;
}

DWORD Kuiplayerfun::GetChannelID(int nChannelIndex)
{
	if (!m_pActivateChannel) return -1;
	if (this && nChannelIndex >= 0 && nChannelIndex < m_nActivateChannels)
	{
        for (int i = 0; i < m_nActivateChannels; i++)
        {
            //std::cout << "Channel " << i << " ID: " << m_pActivateChannel[i].nChannelID << std::endl;
            CCLOG("Channel: %d-iiii:%d", m_pActivateChannel[i].nChannelID, i);
        }
		return m_pActivateChannel[nChannelIndex].nChannelID;
	}
	return -1;
}

int Kuiplayerfun::GetChannelResourceIndex(int nChannelIndex)
{
	if (!m_pActivateChannel) return -1;
	if (this && nChannelIndex >= 0 && nChannelIndex < m_nActivateChannels)
	{
		return m_pActivateChannel[nChannelIndex].ResourceIndex;
	}
	return -1;
}

char* Kuiplayerfun::GetChannelTitle(int nChannelIndex)//取得某ID频道的 名字
{
	if (!m_pActivateChannel) return NULL;
	if (this && nChannelIndex >= 0 && nChannelIndex < m_nActivateChannels)
	{
        CCLOG("Kuiplayerfun GetChannelTitle 3216: %s", m_ChannelsResource[m_pActivateChannel[nChannelIndex].ResourceIndex].cTitle);
		if (m_pActivateChannel[nChannelIndex].ResourceIndex >= 0)
			return m_ChannelsResource[m_pActivateChannel[nChannelIndex].ResourceIndex].cTitle;
	}
	return NULL;
}

DWORD Kuiplayerfun::GetChannelCount() //取得频道 数量
{
	if (this)
		return m_nActivateChannels;
	return 0;
}

int Kuiplayerfun::GetChannelIndex(char* channelName)
{
	if (this)
		return FindActivateChannelIndex(channelName);
	return -1;
}

int Kuiplayerfun::GetChannelIndex(DWORD dwID)
{
	if (this)
		return  FindActivateChannelIndexById(dwID);
	return -1;
}
/*
//私聊显示(显示对方的信息)（密）
void Kuiplayerfun::ShowMSNMessage(char* szName, const char* pMsgBuff, unsigned short nMsgLength,DWORD nItemDwidx,bool isClient)
{//
    CCLOG("ShowMSNMessage szName 3313: %s-pMsgBuff: %s", szName, pMsgBuff);
	//CCTMXTiledMap
	char Buffer[560];
	char nTempSendName[64];
	char nTempSendLinkName[64];
	ZeroMemory(nTempSendName,sizeof(nTempSendName));
	ZeroMemory(nTempSendLinkName,sizeof(nTempSendLinkName));
	ZeroMemory(Buffer,sizeof(Buffer));
	int nOffset = 0;
/*	int nLen = 0;
	nLen = strlen(szName);
	memcpy(Buffer + nOffset,szName, nLen);
	nOffset += nLen;
	Buffer[nOffset++] = ':'; //
	memcpy(&Buffer[nOffset], pMsgBuff, nMsgLength);
	//nOffset += FilterTextColor(Buffer + nOffset, nMsgLength);
	Buffer[nMsgLength] = '\0';
	char nTempTypeName[NAME_LENGHT];
	ZeroMemory(nTempTypeName,sizeof(nTempTypeName));
	if (isClient)
	{
		t_sprintf(nTempSendLinkName, "%s", translate(Player[CLIENT_PLAYER_INDEX].m_PlayerName).c_str()); //fix by tuanln vh ten nhan vat
		t_sprintf(nTempTypeName, "");
		t_sprintf(nTempSendName,"%s",translate(szName).c_str());
	}
	else
	{
		t_sprintf(nTempSendLinkName, "%s", translate(szName).c_str()); //fix by tuanln vh ten nhan vat
		t_sprintf(nTempTypeName, "");
	    t_sprintf(nTempSendName,"%s",translate(szName).c_str());
	}
#ifdef WIN32
	addchatmsg(nTempTypeName,nTempSendName,Buffer,pListView_siliao,isClient,0,nItemDwidx,nTempSendLinkName);
#else
	//ccMessageBox_new(UTEXT(Buffer,1).c_str(),"私聊");//
	//if (!isClient)		//fix by tuanln VH ten nhan vat khi chat mat
	//    t_sprintf(nTempSendName, "%s", translate(nTempSendName).c_str());
	//t_sprintf(Buffer,UTEXT(Buffer,1).c_str());
	//add chat mat hien thi
	CCLOG("nTempTypeName: %s,nTempSendName: %s Buffer: %s isClient: %d",nTempTypeName,nTempSendName,Buffer,isClient);
    addchatmsg(nTempTypeName,nTempSendName,Buffer,pListView_all,13,isClient,nItemDwidx,nTempSendLinkName);//box thong bao
 //   addchatmsg(nTempTypeName,nTempSendName,Buffer,g_GameWorld->pListView_all_main,13,isClient,nItemDwidx,nTempSendLinkName); //kgameworld
	addchatmsg(nTempTypeName,nTempSendName,Buffer,pListView_siliao,13,isClient,nItemDwidx,nTempSendLinkName);
#endif
	m_uLastDelMsgTime = IR_GetCurrentTime();
}
*/
void Kuiplayerfun::ShowMSNMessage(char* szName, const char* pMsgBuff, unsigned short nMsgLength,DWORD nItemDwidx,bool isClient)
{//
    CCLOG("ShowMSNMessage szName 3313: %s-pMsgBuff: %s", szName, pMsgBuff);
	//CCTMXTiledMap
	char Buffer[560];
	char nTempSendName[64];
	char nTempSendLinkName[64];
	ZeroMemory(nTempSendName,sizeof(nTempSendName));
	ZeroMemory(nTempSendLinkName,sizeof(nTempSendLinkName));
	ZeroMemory(Buffer,sizeof(Buffer));
	int nOffset = 0;
/*	int nLen = 0;
	nLen = strlen(szName);
	memcpy(Buffer + nOffset, szName, nLen);
	nOffset += nLen;
	Buffer[nOffset++] = ':';*/
	memcpy(&Buffer[nOffset], pMsgBuff, nMsgLength);
	//nOffset += FilterTextColor(Buffer + nOffset, nMsgLength);
	Buffer[nMsgLength] = '\0';
	// Xóa ?o?n ": " ? ??u n?u có
	if (strncmp(Buffer, ": ", 2) == 0) {
		memmove(Buffer, Buffer + 2, strlen(Buffer) - 1); 
	}
	char nTempTypeName[NAME_LENGHT];
	ZeroMemory(nTempTypeName,sizeof(nTempTypeName));
	if (isClient)
	{
		t_sprintf(nTempSendLinkName, "%s", szName); //fix by tuanln vh ten nhan vat
		t_sprintf(nTempTypeName, "");
		t_sprintf(nTempSendName,"%s:", translate(szName).c_str());
	}
	else
	{
		t_sprintf(nTempSendLinkName, "%s", translate(szName).c_str()); //fix by tuanln vh ten nhan vat
		t_sprintf(nTempTypeName, "");
	    t_sprintf(nTempSendName,"%s:",translate(szName).c_str());
	}
#ifdef WIN32
	addchatmsg(nTempTypeName,nTempSendName,Buffer,pListView_siliao,isClient,0,nItemDwidx,nTempSendLinkName);
#else
	//ccMessageBox_new(UTEXT(Buffer,1).c_str(),"私聊");//
	//if (!isClient)		//fix by tuanln VH ten nhan vat khi chat mat
	//    t_sprintf(nTempSendName, "%s", translate(nTempSendName).c_str());
	//t_sprintf(Buffer,UTEXT(Buffer,1).c_str());
	//add chat mat hien thi
//	CCLOG("nTempTypeName: %s,nTempSendName: %s Buffer: %s nTempSendLinkName: %s isClient: %d, ",nTempTypeName,nTempSendName,Buffer,nTempSendLinkName,isClient);
    addchatmsg(nTempTypeName,nTempSendName,Buffer,pListView_all,13,isClient,nItemDwidx,nTempSendLinkName);//box thong bao
 //   addchatmsg(nTempTypeName,nTempSendName,Buffer,g_GameWorld->pListView_all_main,13,isClient,nItemDwidx,nTempSendLinkName); //kgameworld
	addchatmsg(nTempTypeName,nTempSendName,Buffer,pListView_siliao,13,isClient,nItemDwidx,nTempSendLinkName);
#endif
	m_uLastDelMsgTime = IR_GetCurrentTime();
}

//tin nhan den
//信息到达 开始分类信息
int Kuiplayerfun::NewChannelMessageArrival(DWORD nChannelID, char* szSendName,char* pMsgBuff, unsigned short nMsgLength,DWORD nItemDwidx,char *scrSendName,int nPackage)
{
	if  (!m_pActivateChannel) return false;
	int nChannelIndex =FindActivateChannelIndex(nChannelID);

	int nID = m_pActivateChannel[nChannelIndex].ResourceIndex;
	char nTempSendName[64];
	char nTempTypeName[64];
	ZeroMemory(nTempTypeName,sizeof(nTempTypeName));
	ZeroMemory(nTempSendName,sizeof(nTempSendName));
	if (nChannelIndex >= CH_NEARBY) //全部  加 附近频道
	{
		/*if  (strstr(szSendName,"公告"))
		    addmsg(szSendName,pMsgBuff,pListView_all,0);
		else */
		if (strstr(szSendName, translate(strCoreInfo["CHAT_CHANNEL_NOTIFY"].c_str()).c_str()))
		{
			//nMsgLength = FilterTextColor(pMsgBuff,nMsgLength);
			t_sprintf(nTempTypeName,"%s:", translate(strCoreInfo["CHAT_CHANNEL_NOTIFY"].c_str()).c_str());
			addchatmsg(nTempTypeName,szSendName,pMsgBuff,pListView_all,1,0,0,NULL,nPackage);
			addchatmsg(nTempTypeName, nTempSendName, pMsgBuff, pListView_tongzhi, -1, 0, nItemDwidx, scrSendName, nPackage);
            //addchatmsg(nTempTypeName, szSendName, pMsgBuff, g_GameWorld->pListView_all_main, 1, 0, 0, NULL, nPackage);
		}
	    else if (strstr(szSendName, translate(strCoreInfo["Chat_Channel_SongJin"].c_str()).c_str()))
		{
			t_sprintf(nTempTypeName, "%s:", translate(strCoreInfo["Chat_Channel_SongJin"].c_str()).c_str());
		    addchatmsg(nTempTypeName,szSendName,pMsgBuff,pListView_all,2,0,0,NULL,nPackage);
			addchatmsg(nTempTypeName, nTempSendName, pMsgBuff, pListView_tongzhi, -1, 0, nItemDwidx, scrSendName, nPackage);
            //addchatmsg(nTempTypeName,szSendName,pMsgBuff,g_GameWorld->pListView_all_main,2,0,0,NULL,nPackage);
		}
		else if (strstr(szSendName, translate(strCoreInfo["Chat_Channel_Declare_War"].c_str()).c_str()))
		{
			t_sprintf(nTempTypeName, "%s:", translate(strCoreInfo["Chat_Channel_Declare_War"].c_str()).c_str());
			addchatmsg(nTempTypeName,szSendName,pMsgBuff,pListView_all,3,0,0,NULL,nPackage);
			addchatmsg(nTempTypeName, nTempSendName, pMsgBuff, pListView_tongzhi, -1, 0, nItemDwidx, scrSendName, nPackage);
            //g_GameWorld->pListView_all_main
            //addchatmsg(nTempTypeName,szSendName,pMsgBuff,g_GameWorld->pListView_all_main,3,0,0,NULL,nPackage);
		}
	    else
		{   
			if (nID == CH_NEARBY)
			{//附近聊天
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["CHAT_CHANNEL_NEAR"].c_str()).c_str());
				t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str());//fix by tuanln VH player name
				addchatmsg(nTempTypeName, nTempSendName, pMsgBuff, pListView_all, 10, 0, nItemDwidx, scrSendName, nPackage);
				addchatmsg(nTempTypeName, nTempSendName, pMsgBuff, pListView_fujing, -1, 0, nItemDwidx, scrSendName, nPackage);
                //g_GameWorld->pListView_all_main
                //addchatmsg(nTempTypeName, nTempSendName, pMsgBuff, g_GameWorld->pListView_all_main, 10, 0, nItemDwidx, scrSendName, nPackage);
				
				//g_GameWorld->addmsgmain(nTempSendName, pMsgBuff, 10, 0, -1, 310);
				//g_GameWorld->updateListViewMain(nRenderSize.width, nRenderSize.height, chatRickText);
				
			}
			else if (nID == CH_WORLD) //世界
			{
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["CHAT_CHANNEL_WORLD"].c_str()).c_str());
                t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str());//fix by tuanln VH player name
			    addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_all,4,0,nItemDwidx,scrSendName,nPackage);
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_shijie,-1,0,nItemDwidx,scrSendName,nPackage);
                //g_GameWorld->pListView_all_main
                //addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,g_GameWorld->pListView_all_main,4,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_CITY)//城市
			{	
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["CHAT_CHANNEL_CITY"].c_str()).c_str());
                t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str());//fix by tuanln VH player name
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_all,5,0,nItemDwidx,scrSendName,nPackage);
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_chengshi,-1,0,nItemDwidx,scrSendName,nPackage);
                //g_GameWorld->pListView_all_main
               // addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,g_GameWorld->pListView_all_main,5,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_TONG) //帮派
			{
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["CHAT_CHANNEL_TONG"].c_str()).c_str());
                t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str());//fix by tuanln VH player name
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_all,6,0,nItemDwidx,scrSendName,nPackage);
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_bangpai,6,0,nItemDwidx,scrSendName,nPackage);//-1 chuyen thanh 6 de la he thong thong bao cho bang hoi
                //g_GameWorld->pListView_all_main
                //addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,g_GameWorld->pListView_all_main,6,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_TEAM)
			{
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["CHAT_CHANNEL_TEAM"].c_str()).c_str());
                t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str());//fix by tuanln VH player name
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_all,7,0,nItemDwidx,scrSendName,nPackage);
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_duiwu,-1,0,nItemDwidx,scrSendName,nPackage);
                //g_GameWorld->pListView_all_main
                //addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,g_GameWorld->pListView_all_main,7,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_FACTION)
			{
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["CHAT_CHANNEL_FACTION"].c_str()).c_str());
                t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str());//fix by tuanln VH player name
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_all,8,0,nItemDwidx,scrSendName,nPackage);
				addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,pListView_faction,8,0,nItemDwidx,scrSendName,nPackage);
                //g_GameWorld->pListView_all_main
                //addchatmsg(nTempTypeName,nTempSendName,pMsgBuff,g_GameWorld->pListView_all_main,8,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_SYSTEM)
			{
				t_sprintf(nTempSendName,"%s:", translate(szSendName).c_str());//fix by tuanln VH player name
				addchatmsg(NULL,nTempSendName,pMsgBuff,pListView_all,9,0,nItemDwidx,scrSendName,nPackage);
                //g_GameWorld->pListView_all_main
                //addchatmsg(NULL,nTempSendName,pMsgBuff,g_GameWorld->pListView_all_main,9,0,nItemDwidx,scrSendName,nPackage);
                
				if (strstr(nTempSendName, translate(strCoreInfo["CHAT_CHANNEL_NOTIFY"].c_str()).c_str()))
                {
                    addchatmsg(NULL, nTempSendName, pMsgBuff, pListView_tongzhi,12, 0, nItemDwidx, scrSendName, nPackage);
                    //g_GameWorld->pListView_all_main
                    //addchatmsg(NULL, nTempSendName, pMsgBuff, g_GameWorld->pListView_all_main,12, 0, nItemDwidx, scrSendName, nPackage);
                }
				   	
				if (strstr(nTempSendName, translate(strCoreInfo["Chat_Channel_SongJin"].c_str()).c_str()))
                {
                    addchatmsg(NULL, nTempSendName, pMsgBuff, pListView_tongzhi, 12, 0, nItemDwidx, scrSendName, nPackage);
                    //g_GameWorld->pListView_all_main
                    //addchatmsg(NULL, nTempSendName, pMsgBuff, g_GameWorld->pListView_all_main,12, 0, nItemDwidx, scrSendName, nPackage);
                }
					
				if (strstr(nTempSendName, translate(strCoreInfo["Chat_Channel_Declare_War"].c_str()).c_str()))
                {
                    addchatmsg(NULL, nTempSendName, pMsgBuff, pListView_tongzhi,12, 0, nItemDwidx, scrSendName, nPackage);
                    //g_GameWorld->pListView_all_main
                    //addchatmsg(NULL, nTempSendName, pMsgBuff, g_GameWorld->pListView_all_main,12, 0, nItemDwidx, scrSendName, nPackage);
                }
					
			}
			else 
			{
				//nMsgLength = FilterTextColor(pMsgBuff,nMsgLength);
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["Chat_Channel_Gazette"].c_str()).c_str());
				addchatmsg(nTempTypeName,szSendName,pMsgBuff,pListView_all,11,0,nItemDwidx,scrSendName,nPackage);
                //g_GameWorld->pListView_all_main
                //addchatmsg(nTempTypeName,szSendName,pMsgBuff,g_GameWorld->pListView_all_main,11,0,nItemDwidx,scrSendName,nPackage);
			}
			
	    }
	}  

	return true;
}

bool Kuiplayerfun::GetChannelSubscribe(int nChannelIndex) //取得 订阅频道
{
	if (!m_pActivateChannel) return false;
	if (this && nChannelIndex >= 0 && nChannelIndex < m_nActivateChannels)
	{
		return m_pActivateChannel[nChannelIndex].bSubscribe;
	}
	return false;
}


////关键词
static char s_keys [][__X_NAME_LEN_] =
{
	"Team#",
	"Faction#",
	"Tong#",//Tong#
	"\\S",
	"Msgr#",
	"GM",
	"TongUnion#",
	"",
	"",
	"",
	"",
};

bool Kuiplayerfun::ReplaceSpecialField(char* szDest, char* szSrc)  //替换文件？szSrc 为UI下的 formatname  能不能调出频道 就看这里了
{ 
	char s_keyDests [][__X_NAME_LEN_] =
	{
		"NULL", // 队伍0 
		"NULL", // 门派1
		"NULL", // 帮派2
		"NULL",//3 附近
		"NULL",//4 MS
		"NULL",//5 GM
		"NULL",//6  联盟
		"NULL",//7  攻
		"NULL",//8  守
		"NULL",//9  宋
		"NULL",//10 金
	};

	KUiPlayerTeam	Team;
	Team.nTeamServerID = -1; //没有组队
	g_pCoreShell->TeamOperation(TEAM_OI_GD_INFO, (unsigned long)&Team, 0);
	if (Team.nTeamServerID >= 0) //如果有队伍了
	{
		t_sprintf(s_keyDests[0], "%d", Team.nTeamServerID);
	}
	KUiPlayerBaseInfo self;
	self.nCurFaction = -1;//设置当前没有在门派中
	g_pCoreShell->GetGameData(GDI_PLAYER_BASE_INFO, (unsigned long)&self, 0); 
	if (self.nCurFaction >= 0) //如果有门派了   门派和 帮派不能并存！
	{
		t_sprintf(s_keyDests[1], "%d", self.nCurFaction);
	}

	if (self.nCurTong!=0) //如果入帮了
	{
		t_sprintf(s_keyDests[2], "%u", self.nCurTong);// 帮会名
	}

	if (self.nMissionGroup >= 0)
	{
		t_sprintf(s_keyDests[3], "%d", self.nMissionGroup);
	}

	if (self.nCurPinDao >= 0) //如果有临时频道
	{
		t_sprintf(s_keyDests[4], "%d", self.nCurPinDao);
	}


	
	int nKeySize = sizeof(s_keys) / __X_NAME_LEN_;
	char key[__X_NAME_LEN_];

	if (this)
	{
		int n = 0;
		int m = 0;
		int nKey = -1;
		while(szSrc[n] != 0)
		{
			if (szSrc[n] == '<')
			{
				nKey = 0;
				memset(key, 0, sizeof(key));  //初始化key的前N个字节 替换成为0
			}
			else if (szSrc[n] == '>')
			{
				for (int i = 0; i < nKeySize; ++i) //有5个关键字 
				{
					//if (strcmp(s_keys[i], key) == 0)	//strcmpi 支持的关键字  字节数相等？ 不分大写写
					if (g_StrCmp(key, s_keys[i]))
					{
						if (s_keyDests[i][0] == 0)  //没有数据返回否
							return false;
						strcpy(szDest + m, s_keyDests[i]);
						m += strlen(s_keyDests[i]);
						nKey = -1;
						break;
					}
				}

				if (nKey >= 0)	//不支持的关键字
				{
					strcpy(szDest + m, key);
					m += nKey;
					nKey = -1;
					return false;
				}
			}
			else
			{
				if (nKey >= 0)
				{
					key[nKey++] = szSrc[n];
				}
				else
				{
					szDest[m++] = szSrc[n];
				}
			}

			n++;
		}

		szDest[m] = 0;
	}

	return true;
}

bool Kuiplayerfun::IsChannelType(int nChannelIndex, SelfChannel type) //频道类型
{
    CCLOG("Kuiplayerfun nChannelIndex 3411: %d", nChannelIndex);
    CCLOG("Kuiplayerfun m_nActivateChannels 3411: %d", m_nActivateChannels);
    //CCLOG("Kuiplayerfun type 3412: %d", type);
    const int ARRAY_SIZE = sizeof(s_keys) / sizeof(s_keys[0]);
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        //std::cout << "Channel " << i << " ID: " << m_pActivateChannel[i].nChannelID << std::endl;
        CCLOG("IsChannelType 3418: %s-iiii:%d-type:%d", s_keys[i], i, type);
    }
	if (this && nChannelIndex >= 0 && nChannelIndex < m_nActivateChannels)
	{
		switch (type)
		{
		case ch_Team: //队伍
		case ch_Faction://门派
		case ch_Tong://帮派
		case ch_Screen://附近
		case ch_Msgr:
		case ch_GM://GM
			{
				return FindActivateChannelIndexByKey(s_keys[type]) == nChannelIndex;
			}
			break;
		default:
			return false;
		}
	}
	return false;
}


int	Kuiplayerfun::IsNeverCloseActivateChannel(int nChannelIndex)
{
	if (nChannelIndex < 0 || nChannelIndex >= m_nActivateChannels)
		return 0;
	if (!m_pActivateChannel) return 0;
	int n = m_pActivateChannel[nChannelIndex].ResourceIndex;
	if (n >= 0 && m_ChannelsResource[n].nNeverClose)	//不能关闭的频道
		return 1;
	return 0;
}
int Kuiplayerfun::CheckChannel(int nChannelIndex, bool b)
{
	if (this == NULL)
		return 0;

	if (nChannelIndex < 0 || nChannelIndex >= m_nActivateChannels)
		return 0;
	if (IsNeverCloseActivateChannel(nChannelIndex))	//不能关闭的频道不能改变状态
		return 0;
	if  (!m_pActivateChannel) return -1;
	if (m_pActivateChannel[nChannelIndex].bSubscribe == b)
		return 1;
	m_pActivateChannel[nChannelIndex].bSubscribe = b;
	SendChannelSubscribe(nChannelIndex, b);
	int n = m_pActivateChannel[nChannelIndex].ResourceIndex;
	/*if (n >= 0)
	{
		char Buffer[32];
		strncpy(Buffer, b ? m_ChannelsResource[n].cMenuText : m_ChannelsResource[n].cMenuDeactivateText, 32);
		strcat(Buffer, b ? "打开" : "关闭");
		SystemMessageArrival(Buffer, strlen(Buffer));
	}*/
	return 1;
}



int Kuiplayerfun::FindActivateChannelResourceIndex(char* cTitle)
{
	if (cTitle == NULL || cTitle[0] == 0)
		return -1;
	if  (!m_pActivateChannel) return -1;
	for (int n = 0; n < m_nActivateChannels; n++)
	{
		if (m_pActivateChannel[n].ResourceIndex < 0)
			continue;
	//	if (strcmp(cTitle, m_ChannelsResource[m_pActivateChannel[n].ResourceIndex].cTitle) == 0)
		if  (g_StrCmp(m_ChannelsResource[m_pActivateChannel[n].ResourceIndex].cTitle, cTitle))
			return m_pActivateChannel[n].ResourceIndex;
	}
	return -1;
}


int Kuiplayerfun::FindActivateChannelIndex(DWORD nChannelID) //查找已经激活的频道 用ID查找
{
	for (int n = 0; n < m_nActivateChannels; n++)
	{
		if (m_pActivateChannel[n].nChannelID == nChannelID)
			return n;
	}
	return -1;
}

int Kuiplayerfun::FindActivateChannelIndex(char* cTitle) //查找已经激活的频道 用名字查找
{
	if (cTitle == NULL || cTitle[0] == 0)
		return -1;
	if  (!m_pActivateChannel) return -1;
	for (int n = 0; n < m_nActivateChannels; n++)
	{
		if (m_pActivateChannel[n].ResourceIndex < 0)
			continue;
	//	if (strcmp(cTitle, m_ChannelsResource[m_pActivateChannel[n].ResourceIndex].cTitle) == 0)
		if (g_StrCmp(m_ChannelsResource[m_pActivateChannel[n].ResourceIndex].cTitle, cTitle))
			return n;
	}
	return -1;
}

int Kuiplayerfun::FindActivateChannelIndexById(DWORD nChannelID) //查找已经激活的频道 用ID查找
{
	if  (!m_pActivateChannel) return -1;
	for (int n = 0; n < m_nActivateChannels; n++)
	{
		if (m_pActivateChannel[n].nChannelID == nChannelID)
			return n;
	}
	return -1;
}

int Kuiplayerfun::FindChannelResourceIndex(char* cTitle)
{
	if (cTitle == NULL || cTitle[0] == 0)
		return -1;

	for (int n = 0; n < m_nChannelsResource; n++)
	{
		//if (strcmp(cTitle, m_ChannelsResource[n].cTitle) == 0)
		if (g_StrCmp(m_ChannelsResource[n].cTitle, cTitle))
			return n;
	}
	return -1;
}

int	Kuiplayerfun::AddActivateChannel(const KChannelActivateInfo& Item)  //增加频道
{
	int n = FindActivateChannelIndexById(Item.nChannelID);
	if (n >= 0)  //已经存在
	   return n;

	//新增频道
	KChannelActivateInfo* pChannels = new KChannelActivateInfo[m_nActivateChannels + 1];
	if (m_nActivateChannels > 0 && m_pActivateChannel)
	{
		memcpy(pChannels, m_pActivateChannel, m_nActivateChannels * sizeof(KChannelActivateInfo));
		m_nActivateChannels = ReleaseActivateChannelAll();
	}
	m_pActivateChannel = pChannels;
	pChannels = m_pActivateChannel + m_nActivateChannels;
	*pChannels = Item;
	pChannels->uLastSendMsgTime = IR_GetCurrentTime() - m_ChannelsResource[Item.ResourceIndex].uSendMsgInterval;	//确保第一条肯定能发
	pChannels->uLeftSendMsgNum = 0;
	pChannels->uBufferOffset   = 0;
	memset(pChannels->Buffer, 0, sizeof(pChannels->Buffer));
	m_nActivateChannels++;

	return m_nActivateChannels - 1;
}
// 打开频道
void Kuiplayerfun::OpenChannel(char* channelName, DWORD nChannelID, BYTE cost)  //最后一步打开频道
{
	if (nChannelID == -1)
		return;

	if (this)
	{
		char ChannelName[__X_NAME_LEN_];
		int nChannelIndex = -1;
		for (int n = 0; n < m_nChannelsResource; n++)
		{
			if (m_ChannelsResource[n].cFormatName[0] == 0)
				continue;
			if (!ReplaceSpecialField(ChannelName, m_ChannelsResource[n].cFormatName))
				continue;
			if (ChannelName[0] == 0)
				continue;

		//	if (strcmp(channelName, U2G(ChannelName).c_str()) == 0)
			if (g_StrCmp(ChannelName, channelName))
			{
				nChannelIndex = n;
				break;
			}
		}

		if (nChannelIndex >= 0)
		{
			KChannelActivateInfo Info;
			Info.nChannelID = nChannelID;
			Info.cost = cost;
			Info.ResourceIndex = nChannelIndex;
			Info.bSubscribe = true;
			SendChannelSubscribe(AddActivateChannel(Info), true);  //增加新的频道
			//ccMessageBox_new(channelName,ChannelName);
		}
	}
}

//    开始进入编辑
void Kuiplayerfun::editBoxEditingDidBegin(cocos2d::ui::EditBox*editBox)
{
	//ccMessageBox_new("editBoxEditingDidBegin","111",true);
}
//结束编辑
void Kuiplayerfun::editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox)
{
	//ccMessageBox_new("editBoxEditingDidEnd","111",true);
}
//编辑框文本改变
void Kuiplayerfun::editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text)
{
	//char nTemp[256];
	//t_sprintf(nTemp,text.c_str());
	//ccMessageBox_new(nTemp,"111",true);
	if (text.empty() || text.find_first_of("<")==std::string::npos)
	   nlinkItemData.clear();
}

void Kuiplayerfun::editBoxReturn(cocos2d::ui::EditBox* editBox)
{
	//ccMessageBox_new("editBoxReturn","111",true);
}

void Kuiplayerfun::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
	}
}

void Kuiplayerfun::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}
