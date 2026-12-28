#include "KuiTongInfoVN.h"

#include "gameui/KuigetStringInUI.h"

#include "gamecore/KPlayer.h"
#include "engine/Text.h"

#include <vn/gamecore/KCoreVN.h>
#include <vn/gameui/KuiTongChangeCamVN.h>
#include <vn/gameui/KuiTongDelegateVN.h>
#include <vn/gameui/KuiTongNameVN.h>
#include <vn/gameui/KuiTongMemberChangeVN.h>
#include <vn/gameui/KuiTongPositionVN.h>
#include <vn/gameui/KuiTongSearchVN.h>
#include <vn/gameui/KuiTongPowerVN.h>
#include <vn/gameui/KuiTongDiaryVN.h>
#include <vn/gameui/KuiTongListVN.h>

#include <gamecore/CoreShell.h>

#include <vn/gameui/KuigetStringVN.h>

extern iCoreShell* g_pCoreShell;

extern KuiTongListVN* g_TongList;

#define	POWERLAYERTAG 1001

KuiTongInfoVN* g_TongInfo;

KuiTongInfoVN::KuiTongInfoVN()
{
	isOpen = false;
	m_popupPadIsOpen = false;
	m_nCurMemberPage = 1;
	m_nIsMyTong = true;
	m_nCurSearchType = -1;
	curPos = -1;
	m_nCurMemberNum = 0;
	m_IndexData.Clear();
}

KuiTongInfoVN::~KuiTongInfoVN()
{
}

//创建确定弹出框
KuiTongInfoVN* KuiTongInfoVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongInfoVN* popLayer = KuiTongInfoVN::create();

	if (!popLayer)
		return NULL;

	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiTongInfoVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();


	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\UI\\tong\\Bg.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (bgCur == NULL)
		return false;

	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Task = spriteBox;
	spriteBox->setPosition(ccp(winSize.width / 2 + 12, winSize.height / 2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	textColor = ccc3(254, 244, 157);

	g_TongInfo = this;

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	return true;
}

void KuiTongInfoVN::addDialogData()
{
	m_pMainUiLayer = Layer::create();
	ParentNode_Task->addChild(m_pMainUiLayer);

	char nSprName[128];
	SPRFRAMSINFO nSprInfo;
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur;

	pmainListView = ListView::create();
	// set list view direction
	pmainListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	pmainListView->setTouchEnabled(true);
	pmainListView->setBounceEnabled(true);
	pmainListView->setBackGroundImage("ui/btn_sel.png");
	pmainListView->setBackGroundImageScale9Enabled(true);
	pmainListView->setBackGroundImageOpacity(0);
	pmainListView->setSize(CCSizeMake(373, 386));
	pmainListView->setPosition(ccp(381, 134));
	pmainListView->addEventListenerListView(this, listvieweventselector(KuiTongInfoVN::selectedMainListItemEvent));
	pmainListView->addEventListenerScrollView(this, scrollvieweventselector(KuiTongInfoVN::selectedMainScrollEvent));
	m_pMainUiLayer->addChild(pmainListView);
	pmainListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

	CCSize lbSize = CCSize(164, 15);

	int fontSize = 14;

	Color3B temp = Color3B(163, 245, 255);

	searchTypeLB = LabelTTF::create(translate(strCoreInfo["TONG_ROLE"].c_str()).c_str(), _language_FontPath, 16, CCSize(164, 20), kCCTextAlignmentCenter);
	searchTypeLB->setAnchorPoint(ccp(0, 0));
	searchTypeLB->setPosition(ccp(575, 522));
	searchTypeLB->enableStroke(Color3B::BLACK, 2, true);
	searchTypeLB->setColor(temp);
	ParentNode_Task->addChild(searchTypeLB, 1);

	LabelTTF* lblGuild = LabelTTF::create(translate(strCoreInfo["TONG_NAME"].c_str()).c_str(), _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	lblGuild->setAnchorPoint(ccp(0, 0));
	lblGuild->setPosition(ccp(12, 501));
	lblGuild->setColor(textColor);
	ParentNode_Task->addChild(lblGuild, 1);

	guildNew = LabelTTF::create("0", _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	guildNew->setAnchorPoint(ccp(0, 0));
	guildNew->setPosition(ccp(203, 501));
	guildNew->setColor(textColor);
	ParentNode_Task->addChild(guildNew, 1);

	LabelTTF* lblMaster = LabelTTF::create(translate(strCoreInfo["TONG_FIGURE_MASTER"].c_str()).c_str(), _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	lblMaster->setAnchorPoint(ccp(0, 0));
	lblMaster->setPosition(ccp(12, 501 - 23 * 1));
	lblMaster->setColor(textColor);
	ParentNode_Task->addChild(lblMaster, 1);

	masterNew = LabelTTF::create("0", _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	masterNew->setAnchorPoint(ccp(0, 0));
	masterNew->setPosition(ccp(203, 501 - 23 * 1));
	masterNew->setColor(textColor);
	ParentNode_Task->addChild(masterNew, 1);

	LabelTTF* lblFaction = LabelTTF::create(translate(strCoreInfo["TONG_CAMP"].c_str()).c_str(), _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	lblFaction->setAnchorPoint(ccp(0, 0));
	lblFaction->setPosition(ccp(12, 501 - 23 * 2));
	lblFaction->setColor(textColor);
	ParentNode_Task->addChild(lblFaction, 1);

	factionNew = LabelTTF::create("0", _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	factionNew->setAnchorPoint(ccp(0, 0));
	factionNew->setPosition(ccp(203, 501 - 23 * 2));
	factionNew->setColor(textColor);
	ParentNode_Task->addChild(factionNew, 1);

	LabelTTF* lblLevel = LabelTTF::create(translate(strCoreInfo["Label_Level_1"].c_str()).c_str(), _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	lblLevel->setAnchorPoint(ccp(0, 0));
	lblLevel->setPosition(ccp(12, 501 - 23 * 3));
	lblLevel->setColor(textColor);
	ParentNode_Task->addChild(lblLevel, 1);

	levelNew = LabelTTF::create("0", _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	levelNew->setAnchorPoint(ccp(0, 0));
	levelNew->setPosition(ccp(203, 501 - 23 * 3));
	levelNew->setColor(textColor);
	ParentNode_Task->addChild(levelNew, 1);

	LabelTTF* lblPeople = LabelTTF::create(translate(strCoreInfo["Guild_Members"].c_str()).c_str(), _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	lblPeople->setAnchorPoint(ccp(0, 0));
	lblPeople->setPosition(ccp(12, 501 - 23 * 4));
	lblPeople->setColor(textColor);
	ParentNode_Task->addChild(lblPeople, 1);

	peopleNew = LabelTTF::create("0", _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	peopleNew->setAnchorPoint(ccp(0, 0));
	peopleNew->setPosition(ccp(203, 501 - 23 * 4));
	peopleNew->setColor(textColor);
	ParentNode_Task->addChild(peopleNew, 1);

	LabelTTF* lblMoney = LabelTTF::create(translate(strCoreInfo["Guild_Money_Credit"].c_str()).c_str(), _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	lblMoney->setAnchorPoint(ccp(0, 0));
	lblMoney->setPosition(ccp(12, 501 - 23 * 5));
	lblMoney->setColor(textColor);
	ParentNode_Task->addChild(lblMoney, 1);

	moneyCreditNew = LabelTTF::create("0", _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	moneyCreditNew->setAnchorPoint(ccp(0, 0));
	moneyCreditNew->setPosition(ccp(203, 501 - 23 * 5));
	moneyCreditNew->setColor(textColor);
	ParentNode_Task->addChild(moneyCreditNew, 1);

	LabelTTF* lblMoneyPrivate = LabelTTF::create(translate(strCoreInfo["Guild_Money_Reserve"].c_str()).c_str(), _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	lblMoneyPrivate->setAnchorPoint(ccp(0, 0));
	lblMoneyPrivate->setPosition(ccp(12, 501 - 23 * 6));
	lblMoneyPrivate->setColor(textColor);
	ParentNode_Task->addChild(lblMoneyPrivate, 1);

	moneyReserveNew = LabelTTF::create("0", _language_FontPath, fontSize, lbSize, kCCTextAlignmentCenter);
	moneyReserveNew->setAnchorPoint(ccp(0, 0));
	moneyReserveNew->setPosition(ccp(203, 501 - 23 * 6));
	moneyReserveNew->setColor(textColor);
	ParentNode_Task->addChild(moneyReserveNew, 1);

	m_announceLB = RichText::create();
	m_announceLB->ignoreContentAdaptWithSize(false);
	m_announceLB->setAnchorPoint(ccp(0, 0));
	m_announceLB->setSize(CCSize(360, 12));
	m_announceLB->setPosition(ccp(12, 290 - m_announceLB->getRenderSize().height / 2 - 12));
	ParentNode_Task->addChild(m_announceLB, 1);

	LabelTTF* lblmyMoneyNew = LabelTTF::create(translate(strCoreInfo["Guild_Self_Money"].c_str()).c_str(), _language_FontPath, fontSize);
	lblmyMoneyNew->setAnchorPoint(ccp(0, 0));
	lblmyMoneyNew->setPosition(ccp(20, 172));
	lblmyMoneyNew->setColor(textColor);
	ParentNode_Task->addChild(lblmyMoneyNew, 1);

	myMoneyReserveNew = LabelTTF::create("0", _language_FontPath, fontSize);
	myMoneyReserveNew->setAnchorPoint(ccp(0, 0));
	myMoneyReserveNew->setPosition(ccp(182, 172));
	myMoneyReserveNew->setColor(textColor);
	ParentNode_Task->addChild(myMoneyReserveNew, 1);

	LabelTTF* lblmyMoneyWeek = LabelTTF::create(translate(strCoreInfo["Guild_Self_Money_Week"].c_str()).c_str(), _language_FontPath, fontSize);
	lblmyMoneyWeek->setAnchorPoint(ccp(0, 0));
	lblmyMoneyWeek->setPosition(ccp(20, 144));
	lblmyMoneyWeek->setColor(textColor);
	ParentNode_Task->addChild(lblmyMoneyWeek, 1);

	myMoneyReserveWeekNew = LabelTTF::create("0", _language_FontPath, fontSize);
	myMoneyReserveWeekNew->setAnchorPoint(ccp(0, 0));
	myMoneyReserveWeekNew->setPosition(ccp(182, 144));
	myMoneyReserveWeekNew->setColor(textColor);
	ParentNode_Task->addChild(myMoneyReserveWeekNew, 1);

	if (Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag)
	{
		CCMenu* pLayer4Menu = CCMenu::create(NULL);
		pLayer4Menu->setPosition(0, 0);
		ParentNode_Task->addChild(pLayer4Menu);

		t_sprintf(nSprName, "\\ui\\tong\\button\\master.spr");
		g_StrLower(nSprName);
		CCTexture2D* pMasterTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pMasterTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnMaster = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseMasterCallback));

			m_btnMaster->setAnchorPoint(ccp(0, 0));
			m_btnMaster->setPosition(ccp(4, 102));
			pLayer4Menu->addChild(m_btnMaster);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\kick.spr");
		g_StrLower(nSprName);
		CCTexture2D* pKickTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pKickTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnKick = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseKickCallback));

			m_btnKick->setAnchorPoint(ccp(0, 0));
			m_btnKick->setPosition(ccp(4 + 125, 102));
			pLayer4Menu->addChild(m_btnKick);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\appoint.spr");
		g_StrLower(nSprName);
		CCTexture2D* pChangeTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pChangeTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnChange = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseChangeCallback));

			m_btnChange->setAnchorPoint(ccp(0, 0));
			m_btnChange->setPosition(ccp(4 + 125 * 2, 102));
			pLayer4Menu->addChild(m_btnChange);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\renboy.spr");
		g_StrLower(nSprName);
		CCTexture2D* pRenboyTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pRenboyTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnRenBoy = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseRenBoyCallback));

			m_btnRenBoy->setAnchorPoint(ccp(0, 0));
			m_btnRenBoy->setPosition(ccp(4 + 125 * 3, 102));
			pLayer4Menu->addChild(m_btnRenBoy);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\rengirl.spr");
		g_StrLower(nSprName);
		CCTexture2D* pRengirlTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pRengirlTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnRenGirl = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseRenGirlCallback));

			m_btnRenGirl->setAnchorPoint(ccp(0, 0));
			m_btnRenGirl->setPosition(ccp(4 + 125 * 4, 102));
			pLayer4Menu->addChild(m_btnRenGirl);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\renmy.spr");
		g_StrLower(nSprName);
		CCTexture2D* pRenmyTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pRenmyTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnRenMy = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseRenMyCallback));

			m_btnRenMy->setAnchorPoint(ccp(0, 0));
			m_btnRenMy->setPosition(ccp(4 + 125 * 5, 102));
			pLayer4Menu->addChild(m_btnRenMy);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\switchside.spr");
		g_StrLower(nSprName);
		CCTexture2D* pswitchsideTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pswitchsideTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
				CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnSwitchSide = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseChangeCamCallback));

			m_btnSwitchSide->setAnchorPoint(ccp(0, 0));
			m_btnSwitchSide->setPosition(ccp(4 + 125 * 0, 102 - 30 * 1));
			pLayer4Menu->addChild(m_btnSwitchSide);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\createmap.spr");
		g_StrLower(nSprName);
		CCTexture2D* pCreateMapTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pCreateMapTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnCreateMap = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseCreateMapCallback));

			m_btnCreateMap->setAnchorPoint(ccp(0, 0));
			m_btnCreateMap->setPosition(ccp(4 + 125 * 1, 102 - 30 * 1));
			pLayer4Menu->addChild(m_btnCreateMap);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\decwar.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDeclareWarTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pDeclareWarTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
				CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnDeclareWar = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::UseDecWarCallback));

			m_btnDeclareWar->setAnchorPoint(ccp(0, 0));
			m_btnDeclareWar->setPosition(ccp(4 + 125 * 2, 102 - 30 * 1));
			pLayer4Menu->addChild(m_btnDeclareWar);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\daithan.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDelegateTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pDelegateTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnDelegate = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::TongDelegateCallBack));

			m_btnDelegate->setAnchorPoint(ccp(0, 0));
			m_btnDelegate->setPosition(ccp(4 + 125 * 3, 102 - 30 * 1));
			pLayer4Menu->addChild(m_btnDelegate);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\dismiss.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDismissTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pDismissTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnDisMiss = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::DisMissCallback));

			m_btnDisMiss->setAnchorPoint(ccp(0, 0));
			m_btnDisMiss->setPosition(ccp(4 + 125 * 4, 102 - 30 * 1));
			pLayer4Menu->addChild(m_btnDisMiss);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\savemoney.spr"); // gui tien
		g_StrLower(nSprName);
		CCTexture2D* pMoneyCreditTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pMoneyCreditTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
				CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnMoneyCredit_Save = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::SaveMoneyCallback));

			m_btnMoneyCredit_Save->setAnchorPoint(ccp(0, 0));
			m_btnMoneyCredit_Save->setPosition(ccp(4 + 125 * 5, 102 - 30 * 1));
			m_btnMoneyCredit_Save->setTag(1);
			pLayer4Menu->addChild(m_btnMoneyCredit_Save);
		}
		t_sprintf(nSprName, "\\ui\\tong\\button\\getmoney.spr");
		g_StrLower(nSprName);
		CCTexture2D* ptakeoutTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (ptakeoutTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
				CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnMoneyCredit_TakeOut = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::SaveMoneyCallback));

			m_btnMoneyCredit_TakeOut->setAnchorPoint(ccp(0, 0));
			m_btnMoneyCredit_TakeOut->setPosition(ccp(4 + 125 * 0, 102 - 30 * 2));
			m_btnMoneyCredit_TakeOut->setTag(2);//so xu rut
			pLayer4Menu->addChild(m_btnMoneyCredit_TakeOut);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\betray.spr");
		g_StrLower(nSprName);
		CCTexture2D* pBetrayTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pBetrayTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
			CCTexture2D *pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnBetray = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::TongBetrayCallback));

			m_btnBetray->setAnchorPoint(ccp(0, 0));
			m_btnBetray->setPosition(ccp(4 + 125 * 1, 102 - 30 * 2));
			pLayer4Menu->addChild(m_btnBetray);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\giverole.spr");
		g_StrLower(nSprName);
		CCTexture2D* pGiveRoleTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pBetrayTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			m_btnGiveRole = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::DecentralizeCallback));

			m_btnGiveRole->setAnchorPoint(ccp(0, 0));
			m_btnGiveRole->setPosition(ccp(4 + 125 * 2, 102 - 30 * 2));
			pLayer4Menu->addChild(m_btnGiveRole);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\diary.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDiaryTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pBetrayTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			m_btnDiary = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::TongDiaryCallback));

			m_btnDiary->setAnchorPoint(ccp(0, 0));
			m_btnDiary->setPosition(ccp(4 + 125 * 3, 102 - 30 * 2));
			pLayer4Menu->addChild(m_btnDiary);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\search.spr");
		g_StrLower(nSprName);
		CCTexture2D* pSearchTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pBetrayTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			m_btnSearch = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::TongSearchCallback));

			m_btnSearch->setAnchorPoint(ccp(0, 0));
			m_btnSearch->setPosition(ccp(4 + 125 * 4, 102 - 30 * 2));
			pLayer4Menu->addChild(m_btnSearch);
		}

		t_sprintf(nSprName, "\\ui\\tong\\button\\onoff.spr");
		g_StrLower(nSprName);
		CCTexture2D* pOnOffTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pBetrayTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			/*t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
			CCTexture2D* pDisableTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

			m_btnOnOff = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,
				this, menu_selector(KuiTongInfoVN::OnOffCallback));

			m_btnOnOff->setAnchorPoint(ccp(0, 0));
			m_btnOnOff->setPosition(ccp(4 + 125 * 5, 102 - 30 * 2));
			pLayer4Menu->addChild(m_btnOnOff);
		}
	}

	RefeshTongInfo();
}

void KuiTongInfoVN::RefeshTongInfo()
{
	//Kiem tra co Bang hoi khong va yeu cau danh sach thanh vien bang
	if (Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag)
	{
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_TONG_HEAD, 0, 0, 0);
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_POWER, g_FileName2Id(Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName), 0, 0, 0, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name);
	}
	else
		ClearInfo();
}

void KuiTongInfoVN::ClearInfo()
{
	guildNew->setString("");
	masterNew->setString("");
	factionNew->setString("");

	levelNew->setString("");
	peopleNew->setString("");

	moneyCreditNew->setString("");
	moneyReserveNew->setString("");

	myMoneyReserveNew->setString("");
	myMoneyReserveWeekNew->setString("");
}

void KuiTongInfoVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	CCSize totalMenuItemSize = CCSize(554, 28);


	// button vao bang nay
	CCMenuItemSprite* itemVaoBangNay = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\BtnEnterMap.spr");
	g_StrLower(nSprName);

	CCTexture2D* pVaoBangNay = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pVaoBangNay)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemVaoBangNay = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongInfoVN::EnterMapCallback));
	}

	CCMenuItemSprite* itemTaoMoi = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\BtnRefresh.spr");
	g_StrLower(nSprName);

	CCTexture2D* pRefresh = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pRefresh)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemTaoMoi = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongInfoVN::RefeshListCallback));
		itemTaoMoi->setTag(7);
	}

	// button xem tin bang khac
	CCMenuItemSprite* itemXemTinBangKhac = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\BtnTongList.spr");
	g_StrLower(nSprName);

	CCTexture2D* pXemTinBangKhac = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pXemTinBangKhac)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemXemTinBangKhac = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongInfoVN::OpenListCallBackFunc));
	}

	// button dong
	CCMenuItemSprite* itemDong = NULL;
	t_sprintf(nSprName, "\\UI\\common\\btn_close_4_1.spr");
	g_StrLower(nSprName);

	CCTexture2D* pClose = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pClose)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemDong = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongInfoVN::buttonCallBackFunc));
		itemDong->setTag(10);
	}
	// bottom menu
	Vector<MenuItem*> botMenuItems;
	botMenuItems.pushBack(itemVaoBangNay);
	botMenuItems.pushBack(itemDong);
	botMenuItems.pushBack(itemXemTinBangKhac);

	CCMenu* botMenu = CCMenu::createWithArray(botMenuItems);
	botMenu->alignItemsHorizontallyWithPadding(130);
	botMenu->setPosition(totalMenuItemSize.width / 2 + 130, 19);

	ParentNode_Task->addChild(botMenu);
}
std::string GetFaction(int faction)
{
	switch (faction)
	{
	case camp_justice: return translate(strCoreInfo["Guild_Justice"].c_str());
	case camp_evil: return translate(strCoreInfo["Guild_Evil"].c_str());
	case camp_balance: return translate(strCoreInfo["Guild_Balance"].c_str());
	}
	return "";
}

std::string GetSearchType(int type)
{
	switch (type)
	{
	case enumTONG_SEARCH_POINT: return translate(strCoreInfo["Guild_Self_Money"].c_str());
	case enumTONG_SEARCH_LEVEL: return translate(strCoreInfo["Label_Level"].c_str());
	case enumTONG_SEARCH_ON_OFF: return "Online/Offline";
	default: return translate(strCoreInfo["TONG_ROLE"].c_str());
	}
	return "";
}

void KuiTongInfoVN::UpdateInfo(KClientTongInfo* sInfo)
{
	m_nCurMemberPage = 1;
	//curTongInfo.nApplyCount = sInfo->nApplyCount;
	curTongInfo.nDirectorCount = sInfo->nDirectorCount;
	//curTongInfo.nFaction = sInfo->nFaction;
	//curTongInfo.nFigure = sInfo->nFigure;
	//curTongInfo.nGongxian = sInfo->nGongxian;
	//curTongInfo.nHouYue = sInfo->nHouYue;
	//curTongInfo.nLevel = sInfo->nLevel;
	curTongInfo.nManagerCount = sInfo->nManagerCount;
	curTongInfo.nMemberCount = sInfo->nMemberCount;
	//curTongInfo.nMoney = sInfo->nMoney;
	//memccpy(curTongInfo.nReserve, sInfo->nReserve, 0, sizeof(curTongInfo.nReserve));
	//curTongInfo.nZhaoMuCount = sInfo->nZhaoMuCount;
	strcpy(curTongInfo.szMasterName, sInfo->szMasterName);
	strcpy(curTongInfo.szName, sInfo->szName);

	guildNew->setString(translate(U2V(sInfo->szName).c_str()));

	masterNew->setString(translate(U2V(sInfo->szMasterName).c_str()));

	factionNew->setString(GetFaction(sInfo->nFaction).c_str());

	char temp[64];

	t_sprintf(temp, "%d", sInfo->nLevel);
	levelNew->setString(temp);

	t_sprintf(temp, "%d", sInfo->nDirectorCount + sInfo->nManagerCount + sInfo->nMemberCount + 1);
	peopleNew->setString(temp);

	int m_nMoney = sInfo->nMoney;
	/*if (m_nMoney < 10000)
		t_sprintf(temp, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nMoney, translate(strCoreInfo["Label_Money_0"].c_str()).c_str());
	else
	{
		int vPrice = m_nMoney / 10000;
		int lPrice = m_nMoney % 10000;
		if (lPrice == 0)
			t_sprintf(temp, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, translate(strCoreInfo["Label_Money_0"].c_str()).c_str());
		else
			t_sprintf(temp, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, translate(strCoreInfo["Label_Money_0"].c_str()).c_str());
	}*/

	t_sprintf(temp, "%d", m_nMoney);

	moneyCreditNew->setString(temp);

	t_sprintf(temp, "%d", 0/*Diem cong hien*/);
	moneyReserveNew->setString(temp);

	//dwTongMap = sInfo->m_btMap; Map bang hoi

	if (Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag)
	{
		if (strcmp(sInfo->szName, Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName) == 0)
		{
			//Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyMoreInfo();

			//Lay thong tin thanh vien
			m_nIsMyTong = true;
			Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_MANAGER, g_FileName2Id(sInfo->szName), defTONG_ONE_PAGE_MAX_NUM * (m_nCurMemberPage - 1), m_nCurMemberPage * defTONG_ONE_PAGE_MAX_NUM);
			LoadTongFunc();
		}
		else
		{
			m_nIsMyTong = false;
			myMoneyReserveNew->setString("0");
			myMoneyReserveWeekNew->setString("0");
			UpdateTongAnnounce("");
			HideShowFunc(false);
			m_btnDeclareWar->setEnabled(true);
		}
	}


}
void KuiTongInfoVN::UpdateTongAnnounce(string annouce)
{
	int fontSize = 14;
	m_announceLB->removeAllElement();
	m_announceLB->cleanup();

	std::string nTempContent = annouce;
	int  nLength = nTempContent.length();
	std::string nFirstContent = "";
	std::string nNxetContent = "";
	std::string nPicPsth = "";
	Color3B ccContColor = Color3B::YELLOW;

	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	int n = 0;
	size_t startpos = std::string::npos;
	int k = 0;
	//111<img=222.spr>333<img=444.spr>123456
	do
	{
		if (k >= nLength) break;
		startpos = nTempContent.find("(:", k);
		if (startpos != std::string::npos)
		{
			nFirstContent = nTempContent.substr(k, startpos - k);        //前面的内容

			if (!nFirstContent.empty())
			{
				//-------------------------------------------------------------------------------------------前面部分判断开始	
				char nPath[256];
				int n = 0, nLength_f = nFirstContent.length();
				std::string nFirstContent_f = "", nNxetContent_f = "", _strColor = "";
				//col
				size_t startpos_f = std::string::npos;
				do
				{
					if (n >= nLength_f) break;
					startpos_f = nFirstContent.find("<c=", n);//<col=1>xxxxx<col>
					if (startpos_f != std::string::npos)
					{
						nFirstContent_f = nFirstContent.substr(n, startpos_f - n);        //前面的内容
						if (!nFirstContent_f.empty())
						{
							t_sprintf(nPath, "%s", nFirstContent_f.c_str());
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
							if (Msg)
								m_announceLB->pushBackElement(Msg);
						}
						size_t endpos_f = nFirstContent.find(">", startpos_f);         //继续向前寻找 
						std::string  _strColorContent = "";
						if (endpos_f != std::string::npos)
						{//找到了'>' 这个 颜色编号 
							n = endpos_f + 1; //下个循环重这个位置开始
							_strColor = nFirstContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称

							unsigned int colorIndex = 7;

							if (!_strColor.empty())
							{
								int nColorIndex = -1;
								nColorIndex = getColorIndex(_strColor);
								if (nColorIndex > -1)
									colorIndex = nColorIndex;
								else
								{//没有的就是数字标示
									char nTenpChr[32];
									t_sprintf(nTenpChr, "%s", _strColor.c_str());
									colorIndex = g_Atoui(nTenpChr);
								}
							}

							if (colorIndex >= s_nColorCount) colorIndex = 7;
							if (colorIndex < 0) colorIndex = 7;

							ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

							//还要继续前行 查找<col>
							size_t endpos_f_f = nFirstContent.find("<c>", n);
							if (endpos_f_f != std::string::npos)
							{//找到了颜色结束符号 需要改变颜色的 字符串 
								_strColorContent = nFirstContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

								n = endpos_f_f + 3; //下个循环重这个位置开始

								if (!_strColorContent.empty())
								{
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
								}
							}
							else
							{//如果没有找到 '<c>'
								_strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
								t_sprintf(nPath, "%s", _strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
								if (Msg)
									m_announceLB->pushBackElement(Msg);
								break;
							}
						}
						else
						{//如果没有找到'>'  就 去掉<c=x
							_strColorContent = nFirstContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
							if (!_strColorContent.empty())
							{
								t_sprintf(nPath, "%s", _strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
								if (Msg)
									m_announceLB->pushBackElement(Msg);
							}
							break;
						}
					}
					else
					{//没有找到
						if (n)
						{
							nNxetContent_f = nFirstContent.substr(n, nLength_f);  //剩下的文本
							if (!nNxetContent_f.empty())
							{
								// char nPath[128];
								t_sprintf(nPath, "%s", nNxetContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
								if (Msg)
									m_announceLB->pushBackElement(Msg);
							}
						}
						break;
					}
				} while (1);


				if (!n)
				{//完全没有 颜色代码的 直接增加了
					t_sprintf(nPath, "%s", nFirstContent.c_str());
					RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
					if (Msg)
						m_announceLB->pushBackElement(Msg);
				}
			}
			//-------------------------------------------------------------------------------------------前面部分判断结束				
			size_t endpos = nTempContent.find(")", startpos);         //继续向前寻找 
			if (endpos != std::string::npos)
			{
				k = endpos + 1; //下个循环重这个位置开始
				nPicPsth = nTempContent.substr(startpos + 2, endpos - startpos - 2); //提取出来的pic路径
				char nPath[128];
				t_sprintf(nPath, "%s", "\\spr\\ui3\\表情\\%s.spr", nPicPsth.c_str());
				if (strstr(nPath, ".spr"))
				{
					//g_StrLower(nPath);
					bgCur = _getinidata.findinidata_one(nPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur)
					{
						int nFrams = nSprInfo.mFrams - 1;
						bgCur = _getinidata.findinidata_one(nPath, nFrams, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);

						RichElementImage* Pic = RichElementImage::create(2, Color3B::WHITE, 255, bgCur);
						if (Pic)
						{
							Pic->setTextureType(1);
							m_announceLB->pushBackElement(Pic);
						}
					}
				}
			}
			else
			break;
		}
		else
		{//到了最后一个 没有找到了就跳出了
			if (k)
			{
				nNxetContent = nTempContent.substr(k, nLength);  //剩下的文本
				if (!nNxetContent.empty())
				{
					//-------------------------------------------------------------------------------------------后面部分判断开始
					char nPath[256];
					int n = 0, nLength_f = nNxetContent.length();
					std::string nNxetContent_f = "", nNxetContent_f_f = "", _strColor = "";
					//col
					size_t startpos_f = std::string::npos;
					do
					{
						if (n >= nLength_f) break;
						startpos_f = nNxetContent.find("<c=", n);//<col=1>xxxxx<col>
						if (startpos_f != std::string::npos)
						{
							nNxetContent_f = nNxetContent.substr(n, startpos_f - n);        //前面的内容
							if (!nNxetContent_f.empty())
							{
								t_sprintf(nPath, "%s", nNxetContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
								if (Msg)
									m_announceLB->pushBackElement(Msg);
							}
							size_t endpos_f = nNxetContent.find(">", startpos_f);         //继续向前寻找 
							std::string  _strColorContent = "";
							if (endpos_f != std::string::npos)
							{//找到了'>' 这个 颜色编号 
								n = endpos_f + 1; //下个循环重这个位置开始
								_strColor = nNxetContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称
								unsigned int colorIndex = 7;

								if (!_strColor.empty())
								{
									int nColorIndex = -1;
									nColorIndex = getColorIndex(_strColor);
									if (nColorIndex > -1)
										colorIndex = nColorIndex;
									else
									{//没有的就是数字标示
										char nTenpChr[32];
										t_sprintf(nTenpChr, "%s", _strColor.c_str());
										colorIndex = g_Atoui(nTenpChr);
									}
								}

								if (colorIndex >= s_nColorCount) colorIndex = 7;
								if (colorIndex < 0) colorIndex = 7;

								ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

								//还要继续前行 查找<col>
								size_t endpos_f_f = nNxetContent.find("<c>", n);
								if (endpos_f_f != std::string::npos)
								{//找到了颜色结束符号 需要改变颜色的 字符串 
									_strColorContent = nNxetContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

									n = endpos_f_f + 3; //下个循环重这个位置开始
									if (!_strColorContent.empty())
									{
										t_sprintf(nPath, "%s", _strColorContent.c_str());

										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
										if (Msg)
											m_announceLB->pushBackElement(Msg);


									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
									break;
								}
							}
							else
							{//如果没有找到'>'  就 去掉<c=x
								_strColorContent = nNxetContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
								if (!_strColorContent.empty())
								{
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
								}
								break;
							}
						}
						else
						{//没有找到
							if (n)
							{
								nNxetContent_f_f = nNxetContent.substr(n, nLength_f);  //剩下的文本
								if (!nNxetContent_f_f.empty())
								{
									// char nPath[128];
									t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
								}
							}
							break;
						}
					} while (1);


					if (!n)
					{//完全没有 颜色代码的 直接增加了
						t_sprintf(nPath, "%s", nNxetContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
						if (Msg)
							m_announceLB->pushBackElement(Msg);
					}
					//-------------------------------------------------------------------------------------------后面部分判断结束	
										/*char nPath[256];
										t_sprintf(nPath,"%s",nNxetContent.c_str());
										RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,fontSize);
										if (Msg)
											m_announceLB->pushBackElement(Msg);*/
				}
			}
			break;
		}

	} while (1);

	if (!k)
	{//如果没有这个 就直接查找就可以了
//-------------------------------------------------------------------------------------------判断开始
		char nPath[256];
		int n = 0, nLength_f = nLength;//nTempContent.length();
		std::string nNxetContent_f = "", nNxetContent_f_f = "", _strColor = "";
		//col
		size_t startpos_f = std::string::npos;
		do
		{
			if (n >= nLength_f) break;
			startpos_f = nTempContent.find("<c=", n);//<col=1>xxxxx<col>
			if (startpos_f != std::string::npos)
			{
				nNxetContent_f = nTempContent.substr(n, startpos_f - n);        //前面的内容
				if (!nNxetContent_f.empty())
				{
					t_sprintf(nPath, "%s", nNxetContent_f.c_str());
					RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
					if (Msg)
						m_announceLB->pushBackElement(Msg);
				}
				size_t endpos_f = nTempContent.find(">", startpos_f);         //继续向前寻找 
				std::string  _strColorContent = "";
				if (endpos_f != std::string::npos)
				{//找到了'>' 这个 颜色编号 
					n = endpos_f + 1; //下个循环重这个位置开始
					_strColor = nTempContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称
					unsigned int colorIndex = 7;

					if (!_strColor.empty())
					{
						int nColorIndex = -1;
						nColorIndex = getColorIndex(_strColor);
						if (nColorIndex > -1)
							colorIndex = nColorIndex;
						else
						{//没有的就是数字标示
							char nTenpChr[32];
							t_sprintf(nTenpChr, "%s", _strColor.c_str());
							colorIndex = g_Atoui(nTenpChr);
						}
					}

					if (colorIndex >= s_nColorCount) colorIndex = 7;
					if (colorIndex < 0) colorIndex = 7;

					ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);


					//还要继续前行 查找<col>
					size_t endpos_f_f = nTempContent.find("<c>", n);
					if (endpos_f_f != std::string::npos)
					{//找到了颜色结束符号 需要改变颜色的 字符串 
						float nDis = endpos_f_f - n;
						_strColorContent = nTempContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

						n = endpos_f_f + 3; //下个循环重这个位置开始
						if (!_strColorContent.empty())
						{
							t_sprintf(nPath, "%s", _strColorContent.c_str());

							RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
							if (Msg)
								m_announceLB->pushBackElement(Msg);
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath, "%s", _strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
						if (Msg)
							m_announceLB->pushBackElement(Msg);
						break;
					}
				}
				else
				{//如果没有找到'>'  就 去掉<c=x
					_strColorContent = nTempContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
					if (!_strColorContent.empty())
					{
						t_sprintf(nPath, "%s", _strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
						if (Msg)
							m_announceLB->pushBackElement(Msg);
					}
					break;
				}
			}
			else
			{//没有找到
				if (n)
				{
					nNxetContent_f_f = nTempContent.substr(n, nLength_f);  //剩下的文本
					if (!nNxetContent_f_f.empty())
					{
						// char nPath[128];
						t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, fontSize);
						if (Msg)
							m_announceLB->pushBackElement(Msg);
					}
				}
				break;
			}
		} while (1);


		if (!n)
		{//完全没有 颜色代码的 直接增加了
			//t_sprintf(nPath,"%s",nNxetContent.c_str());
			RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(annouce.c_str()).c_str(), _language_FontPath, fontSize);
			if (Msg)
				m_announceLB->pushBackElement(Msg);
		}
		//-------------------------------------------------------------------------------------------判断结束
	}
	m_announceLB->setPosition(ccp(12, 290 - m_announceLB->getRenderSize().height / 2 - 12));
}
void KuiTongInfoVN::UpdateMemberList(BYTE startNo, BYTE curNum, KTongMemberItem* sItem, BYTE idx, int type)
{
	if (m_nCurSearchType != type)
	{
		m_nCurSearchType = type;
		searchTypeLB->setString(GetSearchType(type));
	}

	if ((!startNo && type != -1) || idx == enumTONG_FIGURE_DIRECTOR)
	{
		t_sprintf(curName, "");
		pmainListView->removeAllItems();
		m_IndexData.Clear();
	}

	if (idx == enumTONG_FIGURE_MEMBER)
	{
		m_nCurMemberNum = curNum;
		m_nCurMemberPage++;
	}

	if(idx == enumTONG_FIGURE_MANAGER && m_nCurMemberPage == 1 && m_nIsMyTong)
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_MEMBER, g_FileName2Id(curTongInfo.szName), defTONG_ONE_PAGE_MAX_NUM * (m_nCurMemberPage - 1), m_nCurMemberPage * defTONG_ONE_PAGE_MAX_NUM);

	

	for (int i = 0; i < curNum; i++)
	{
		CCSize anchorParent = CCSize(360, 16);

		KMemberIndexNode SelNode;
		t_sprintf(SelNode.name, sItem[i].Name);
		SelNode.nPos = sItem[i].nApplyStartPos;
		SelNode.nFigure = sItem[i].nData;
		m_IndexData.AddItem(SelNode);

		KMemberIndexNode* temp = m_IndexData.GetItem(m_IndexData.GetCount() - 1);

		Button* custom_button = Button::create();
		custom_button->setName("TextButton");
		custom_button->setTouchEnabled(true);
		custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "ui/textbg_1.png");
		custom_button->setOpacity(20);
		custom_button->setScale9Enabled(true);
		custom_button->setSize(anchorParent);

		Layout* custom_item = Layout::create();
		custom_item->setSize(anchorParent);
		custom_button->setPosition(ccp(anchorParent.width / 2, anchorParent.height / 2));
		custom_item->addChild(custom_button);
		pmainListView->pushBackCustomItem(custom_item);
		custom_button->setTag(i + 1);
		custom_button->setTagbyKey("-1");
		custom_button->setUserData(temp);

		CCSize lbSize = CCSize(180, 16);
		LabelTTF* lblName = LabelTTF::create();
		lblName->setFontName(_language_FontPath);
		lblName->setFontSize(14);
		lblName->setContentSize(lbSize);
		lblName->setColor(textColor);
		lblName->setHorizontalAlignment(TextHAlignment::CENTER);
		lblName->setString(translate(U2V(sItem[i].Name).c_str()));
		lblName->setPosition(ccp(85, 7));
		custom_button->addChild(lblName);

		LabelTTF* lbl2e = LabelTTF::create();
		lbl2e->setFontName(_language_FontPath);
		lbl2e->setFontSize(14);
		lbl2e->setContentSize(lbSize);
		lbl2e->setHorizontalAlignment(TextHAlignment::CENTER);
		lbl2e->setColor(textColor);
		lbl2e->setString(translate(U2V(sItem[i].szAgname).c_str()));
		lbl2e->setPosition(ccp(270, 7));
		custom_button->addChild(lbl2e);
	};
}

void KuiTongInfoVN::UpdateMemberPower(bool m_btPower[defTONG_MAX_POWER])
{
	KuiTongPowerVN* itemPower = (KuiTongPowerVN*)this->getChildByTag(POWERLAYERTAG);
	if (itemPower)
		itemPower->UpdateMemberPower(m_btPower);
}

void KuiTongInfoVN::UpdatePlayerPower(bool m_btPower[defTONG_MAX_POWER])
{
	for (int i = 0; i < defTONG_MAX_POWER; i++)
		m_btPlayerPower[i] = m_btPower[i];

	if (strcmp(curTongInfo.szName, Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName) != 0)
		return;

	LoadTongFunc();
}

bool KuiTongInfoVN::onTouchBegan(CCTouch* touch, CCEvent* pevent)
{
	return true;
}
void KuiTongInfoVN::onTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{

}
void KuiTongInfoVN::onTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{

}
void KuiTongInfoVN::closeChangeCallback(CCNode* pNode)
{
	m_popupPadIsOpen = false;
}
void KuiTongInfoVN::HideShowFunc(bool flag)
{
	m_btnMaster->setEnabled(flag);
	m_btnKick->setEnabled(flag);
	m_btnChange->setEnabled(flag);
	m_btnRenBoy->setEnabled(flag);
	m_btnRenGirl->setEnabled(flag);
	m_btnRenMy->setEnabled(flag);
	m_btnDelegate->setEnabled(flag);
	m_btnSwitchSide->setEnabled(flag);
	m_btnCreateMap->setEnabled(flag);
	m_btnDeclareWar->setEnabled(flag);
	m_btnMoneyCredit_TakeOut->setEnabled(flag);
	m_btnDiary->setEnabled(flag);
	m_btnDisMiss->setEnabled(flag);
	m_btnGiveRole->setEnabled(flag);
	m_btnMoneyCredit_Save->setEnabled(flag);
	m_btnSearch->setEnabled(flag);
	m_btnOnOff->setEnabled(flag);
}
void KuiTongInfoVN::LoadTongFunc()
{
	HideShowFunc(false);

	switch (Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure())
	{
	case enumTONG_FIGURE_MASTER:
	case enumTONG_FIGURE_DIRECTOR:
	{
		m_btnMoneyCredit_TakeOut->setEnabled(false);

		//Kiem tra va update su dung tinh nang cua nguoi choi

		for (int i = 0; i < defTONG_MAX_POWER; i++)
			CheckRoleCanDo(i, -1, m_btPlayerPower[i]);

		if (Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure() == enumTONG_FIGURE_MASTER)
		{
			m_btnDelegate->setEnabled(true);
			m_btnCreateMap->setEnabled(true);
		}

		m_btnBetray->setEnabled(false);
	}

	break;
	case enumTONG_FIGURE_MANAGER:
	default:
		m_btnBetray->setEnabled(true);
		break;
	}
	m_btnMoneyCredit_Save->setEnabled(true);
	m_btnSearch->setEnabled(true);
	m_btnOnOff->setEnabled(true);
}
void KuiTongInfoVN::CheckRoleCanDo(int type, int figure, bool isHave)
{
	switch (type)
	{
	case enumTONG_ROLE_APPOINTDISMISS:
	{
		if (isHave)
		{
			bool isOpen = false;
			if (figure == enumTONG_FIGURE_DIRECTOR)
			{
				if (Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure() == enumTONG_FIGURE_MASTER)
					isOpen = true;
				else
					isOpen = false;
			}
			else if (figure != enumTONG_FIGURE_MASTER && figure != -1)
				isOpen = true;

			m_btnChange->setEnabled(isOpen);
		}
	}
	break;
	case enumTONG_ROLE_SWITCHSIDE:
	{
		if (isHave)
			m_btnSwitchSide->setEnabled(true);
	}
	break;
	case enumTONG_ROLE_RENMY:
	{
		if (isHave)
		{
			bool isOpen = false;
			m_btnRenBoy->setEnabled(true);
			m_btnRenGirl->setEnabled(true);

			if (figure == enumTONG_FIGURE_MASTER)
			{
				if (Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure() == enumTONG_FIGURE_MASTER)
					isOpen = true;
				else
					isOpen = false;
			}
			else if (figure != enumTONG_FIGURE_MEMBER && figure != -1)
				isOpen = true;
			else
				isOpen = false;
			m_btnRenMy->setEnabled(isOpen);
		}
	}
	break;
	case enumTONG_ROLE_KICK:
	{
		if (figure != enumTONG_FIGURE_DIRECTOR && figure != enumTONG_FIGURE_MASTER && isHave && figure != -1)
		{
			m_btnKick->setEnabled(true);
		}
		else if (figure == enumTONG_FIGURE_DIRECTOR && Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure() == enumTONG_FIGURE_MASTER)
		{
			m_btnKick->setEnabled(true);
		}

	}
	break;
	case enumTONG_ROLE_NOTE:
	{
		if (isHave)
			m_btnDiary->setEnabled(isHave);
	}
	break;
	case enumTONG_ROLE_CREDIT:
	{
		if (isHave)
		{
			m_btnMoneyCredit_TakeOut->setEnabled(true);
		}
	}
	break;
	}
}
void KuiTongInfoVN::selectedMainListItemEvent(CCObject* pSender, ListViewEventType type, Touch* pTouch)
{

	//Kiem tra xem co phai la player cung bang khong
	if (strcmp(curTongInfo.szName, Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName) != 0)
		return;

	char msg[64];
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
	{
		ListView* listViewEx = static_cast<ListView*>(pSender);
		if (listViewEx)
		{
			__nSelIndex = listViewEx->getCurSelectedIndex();

			Widget* item = listViewEx->getItem(__nSelIndex);
			if (item)
			{
				Button* button = static_cast<Button*>(item->getChildByName("TextButton"));
				if (button)
				{
					KMemberIndexNode* nCurData = (KMemberIndexNode*)button->getUserData();
					if (nCurData)
					{
						int index = button->getTag();
						t_sprintf(curName, nCurData->name);
						curFigure = nCurData->nFigure;
						curPos = nCurData->nPos;
						HideShowFunc(false);
						LoadTongFunc();
						//Kiem tra va update su dung tinh nang cua nguoi choi

						for (int i = 0; i < defTONG_MAX_POWER; i++)
						{
							CheckRoleCanDo(i, curFigure, m_btPlayerPower[i]);
						}

						if (Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure() == enumTONG_FIGURE_MASTER)
						{
							if (curFigure != enumTONG_FIGURE_MASTER)
							{
								m_btnMaster->setEnabled(true);
								m_btnDelegate->setEnabled(true);
								if (curFigure == enumTONG_FIGURE_DIRECTOR)
									m_btnGiveRole->setEnabled(true);
							}
						}
					}
				}
			}
		}
		break;
	}
	}
}
void KuiTongInfoVN::UseMasterCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen)
		return;

	if (!strlen(curName))
		return;

	//UI_TONG_CHANGE_MASTER = 0 -> chuyen vi
	//UI_TONG_CHANGE_KICK = 1 -> kick thanh vien

	KuiTongMemberChangeVN* pMemberChange = KuiTongMemberChangeVN::create(UI_TONG_CHANGE_MASTER, curFigure, curName, curPos, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));//node->getTag()
	this->addChild(pMemberChange, 3);
	m_popupPadIsOpen = true;
}
void KuiTongInfoVN::UseKickCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	if (!strlen(curName))
		return;

	//UI_TONG_CHANGE_MASTER = 0 -> chuyen vi
	//UI_TONG_CHANGE_KICK = 1 -> kick thanh vien

	KuiTongMemberChangeVN* pMemberChange = KuiTongMemberChangeVN::create(UI_TONG_CHANGE_KICK, curFigure, curName, curPos, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(pMemberChange, 3);
	m_popupPadIsOpen = true;
}
void KuiTongInfoVN::UseChangeCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	if (!strlen(curName))
		return;

	m_popupPadIsOpen = true;

	KuiTongPositionVN* posLayer = KuiTongPositionVN::create(curName, curFigure, curPos, curTongInfo, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::UseRenBoyCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	m_popupPadIsOpen = true;

	KuiTongNameVN* posLayer = KuiTongNameVN::create(UI_TONG_RENAME_BOY, enumTONG_FIGURE_MEMBER, curName, curPos, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::UseRenGirlCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	m_popupPadIsOpen = true;

	KuiTongNameVN* posLayer = KuiTongNameVN::create(UI_TONG_RENAME_GIRL, enumTONG_FIGURE_MEMBER, curName, curPos, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::UseRenMyCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	m_popupPadIsOpen = true;

	KuiTongNameVN* posLayer = KuiTongNameVN::create(UI_TONG_RENAME_CUSTOM, curFigure, curName, curPos, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::UseChangeCamCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	m_popupPadIsOpen = true;

	KuiTongChangeCamVN* posLayer = KuiTongChangeCamVN::create(this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::UseCreateMapCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;
}
void KuiTongInfoVN::UseDecWarCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	if (!strlen(curName))
		return;

	//Viet lenh request declear war
}
void KuiTongInfoVN::TongDelegateCallBack(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	if (!strlen(curName))
		return;

	m_popupPadIsOpen = true;

	KuiTongDelegateVN* posLayer = KuiTongDelegateVN::create(curName, 2/* thay doi theo data dai than cua player da chon*/, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::SaveMoneyCallback(CCObject* pSender)
{
	if (!pSender) return;

	CCNode* pTemp = (CCNode*)pSender;

	char str[256] = "";
	t_sprintf(str, "%s", translate(strCoreInfo["InputMoney"].c_str()).c_str());

	if (pTemp->getTag() == 1)
	{
		CCLayer* addPointLayer = KuigetStringVN::create(str, 1, 100, NULL, NULL, 1, this, callfuncN_selector(KuiTongInfoVN::DoSaveMoneyCallback), 1);
		m_popupPadIsOpen = true;
		this->addChild(addPointLayer, 8, 1005);
	}
	else
	{
		CCLayer* addPointLayer = KuigetStringVN::create(str, 1, 100, NULL, NULL, 1, this, callfuncN_selector(KuiTongInfoVN::DoGetMoneyCallback), 1);
		m_popupPadIsOpen = true;
		this->addChild(addPointLayer, 8, 1005);
	}
}


void KuiTongInfoVN::DoSaveMoneyCallback(CCNode* pNode)
{
	if (pNode)
	{
		char nTempStr[64];
		t_sprintf(nTempStr, pNode->GetTagbyKey().c_str());
		int nMoney = g_Atoui(nTempStr);

		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplySaveMoney(nMoney);
	}
	m_popupPadIsOpen = false;
}

void KuiTongInfoVN::DoGetMoneyCallback(CCNode* pNode)
{
	if (pNode)
	{
		char nTempStr[64];
		t_sprintf(nTempStr, pNode->GetTagbyKey().c_str());
		int nMoney = g_Atoui(nTempStr);

		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyGetMoney(nMoney);
	}
	m_popupPadIsOpen = false;
}

void KuiTongInfoVN::TongBetrayCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	KTongOperationParam Param;
	memset(&Param, 0, sizeof(KTongOperationParam));

	Param.eOper = TONG_ACTION_LEAVE;
	g_pCoreShell->TongOperation(GTOI_TONG_ACTION, (unsigned long)&Param, 0);
	//Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyLeave();
}
void KuiTongInfoVN::DecentralizeCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	m_popupPadIsOpen = true;

	KuiTongPowerVN* powerBox = KuiTongPowerVN::create(curName, curPos, this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(powerBox, 5, POWERLAYERTAG);
}
void KuiTongInfoVN::TongDiaryCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;
	m_popupPadIsOpen = true;

	KuiTongDiaryVN* posLayer = KuiTongDiaryVN::create(this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::TongSearchCallback(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	m_popupPadIsOpen = true;

	KuiTongSearchVN* posLayer = KuiTongSearchVN::create(this, callfuncN_selector(KuiTongInfoVN::closeChangeCallback));
	this->addChild(posLayer, 3);
}
void KuiTongInfoVN::DisMissCallback(CCObject* pSender)
{

}
void KuiTongInfoVN::OnOffCallback(CCObject* pSender)
{
	Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_SEARCH, g_FileName2Id(Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName), 0, defTONG_ONE_PAGE_MAX_NUM, enumTONG_SEARCH_ON_OFF);
}
void KuiTongInfoVN::EnterMapCallback(CCObject* pSender)
{

}
void KuiTongInfoVN::RefeshListCallback(CCObject* pSender)
{

}
void KuiTongInfoVN::OpenListCallBackFunc(CCObject* pSender)
{
	if (!pSender || m_popupPadIsOpen) return;

	if (g_TongList)
	{
		//if (g_TongList->getParent())
		//	g_TongList->buttonCallBackFunc(NULL);
		//else
		//	g_TongList = NULL;
	}
	else
	{
		KuiTongListVN* sTongList = KuiTongListVN::create(this, callfuncN_selector(KuiTongInfoVN::CloseListCallBackFunc));
		g_TongList = sTongList;
		this->addChild(sTongList, ORDER_UI_DIALOD, OBJ_NODE_TONG);
	}

}
void KuiTongInfoVN::CloseListCallBackFunc(CCNode* pNode)
{
    g_TongList = NULL;
}
//nut dong
void KuiTongInfoVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParentAndCleanup(true);
	
	if (g_TongList)
	{
		g_TongList = NULL;
	}	
	
}

void KuiTongInfoVN::selectedMainScrollEvent(CCObject* pSender, ScrollviewEventType type)
{
	switch (type)
	{
	case SCROLLVIEW_EVENT_BOUNCE_BOTTOM:
	{
		if (m_nIsMyTong && m_nCurMemberNum == defTONG_ONE_PAGE_MAX_NUM)
		{
			if (m_nCurSearchType == -1)
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_MEMBER, g_FileName2Id(curTongInfo.szName), defTONG_ONE_PAGE_MAX_NUM * (m_nCurMemberPage - 1), m_nCurMemberPage * defTONG_ONE_PAGE_MAX_NUM);
			else
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_SEARCH, g_FileName2Id(curTongInfo.szName), defTONG_ONE_PAGE_MAX_NUM * (m_nCurMemberPage - 1), m_nCurMemberPage * defTONG_ONE_PAGE_MAX_NUM, m_nCurSearchType);
		}
		break;
	}
	default:
		break;
	}
}
void KuiTongInfoVN::oktouchEvent(CCObject* pSender, TouchEventType type)
{

}