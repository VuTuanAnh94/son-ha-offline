#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include <vn/gamecore/KCoreVN.h>
#include "gamecore/CoreShell.h"
#include "KuiAutoPlay.h"
//#include "engine/KPalette.h"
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
#include <gamecore/KNpc.h>
#include "gamecore/KNpcSet.h"
#include "gamecore/KPlayer.h"
#include "gamecore/KPlayerSet.h"
#include "gamecore/KSubWorldSet.h"
#include "gamecore/KSkillManager.h"
#include "gamecore/KItem.h"
#include "gamecore/KNpcAI.h"
#include <vn/gamescence/KScenePlaceCVN.h>
#include "gamecore/KObj.h"

#include <vn/gameui/UiglobaldataVN.h>
#include "../gamescene/AutoPathFinder.h"


#include <ctime>
static time_t m_LastResetTime = time(NULL); // Lưu thời gian reset lần đầu



#ifdef WIN32
#include <direct.h>
#else
#include <ctype.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#endif

/*#ifndef WIN32
#include<sys/stat.h>
#include<sys/types.h>
#include<dirent.h>
#endif*/
extern iCoreShell* g_pCoreShell;

#include <list>
USING_NS_CC;



/*#define  SCHEME_INI_AUTO_SETING "jx50ai/autoset/%u_set.ini"

#define  SCHEME_INI_AUTO_NEED_PICKUP  "jx50ai/itemName.txt"
#define  SCHEME_INI_AUTO_USE_ITEM_DOUBLE    "jx50ai/itemUseName.txt"
#define  SCHEME_INI_AUTO_SKILL  "\\update10\\settings\\Ai\\skill.txt"
#define  CONTROL_SCALE 0.5
#define	 LIFE_TIME_DISTANCE_DEFAULT		50
#define	 AUTO_TIME_SAY_DEFAULT          18
#define	 LIFE_TIME_USERITEM_DEFAULT		180
*/

//x1 Timers
#define MAX_NMBF_COUNT		30		// ~1.5s - 30
#define MAX_BUFF_COUNT		80		// ~4s - 80
#define MAX_SKILLBUFF_COUNT		300 // 6s ... update chay 1s 30 lan => 30*10 = 10s
#define MAX_SKILLAURA_COUNT		15 // 0.5s
#define MAX_WAIT_COUNT		150 // 5s
//x2 Timers
#define MAX_LAG_CHECK		500	// ~5s at 10 speed
#define ATT_LAG_CHECK		60		// ~6s at level 1
#define MAX_BOSS_WAIT		20		// ~2s

#define	NGAMY_BUFF_SKILLID		0x005D
#define NGAMY_BUFF_RADIUS		400

int m_nStatus, m_nLastSceneId;
unsigned int g_RunningTimer;

int m_nLastdZ, m_nLagCount, m_nTotalLagCount;

int m_nOrgX, m_nOrgY;
int m_nPreNode, m_nCurNode, m_nCurNodeStep;

bool m_bDoingBuff, m_bDoingBuffNM, m_bDoingQuest;
int m_nNMBuffCount, m_bDoingQuestStep;
int m_nCurSkillBuff, m_nCurSkillBuffCount;
int m_nCurSkillAura, m_nCurSkillAuraCount;
int m_nDefenceRange;

int m_nEnemyIdx;

void ResetAuto()
{
	m_nStatus = status_idle;
	m_nLastSceneId = 0;
	g_RunningTimer = 0;

	m_nLastdZ = 0x7FFFFF;
	m_nLagCount = m_nTotalLagCount = 0;

	m_nOrgX = m_nOrgY = 0;
	m_nPreNode = m_nCurNode = m_nCurNodeStep = -1;

	m_bDoingBuff = FALSE;
	m_bDoingBuffNM = FALSE;
	m_nNMBuffCount = MAX_NMBF_COUNT;			// Nga Mi Buff
	m_nCurSkillBuff = 0;
	m_nCurSkillBuffCount = 0;
	m_nCurSkillAura = 0;
	m_nCurSkillAuraCount = 0;
	m_nDefenceRange = 400;
	m_nEnemyIdx = 0;

}

KuiAutoPlay::KuiAutoPlay()
{
	m_bIsAutoInitDone = false;	
	isOpen = false;
	//memset(Skills,0,sizeof(KUiSkillData) * 50);
	//pMoneyLabel       = NULL;
	//pXuLabel          = NULL;
//	colorLayer        = NULL;
	m_bGetCNHK = false;
	m_nDropIndex = 0;
	curSelectedIndex = 0;
	nLastNumItem = 0;
	nLastInvited = 0;
	m_uLifeTime = 0;
	m_uManaTime = 0;
	m_PortalTime = 0;
	m_uPoisonTime = 0;
	m_uMoneyTime = 0;
	m_uTTLTime = 0;
	m_uLessTeamMem = 0;
	nUseItemLoopTime = 0;
	g_nServiceLoop = 0;
	oldSelPage = 0;


	int i;
	for (i = 0; i < MAX_TEAM_MEMBER; i++)
		nListKickTime[i] = 0;

	nTempSelItemIndex = -1;
	nTempSeltoolIndex = -1;
	nTempSeluseIndex = -1;

	memset(&m_KeepItemAttr, 0, sizeof(m_KeepItemAttr));
	memset(&m_RedItems, 0, sizeof(m_RedItems));
	memset(&m_szBlackItems, 0, sizeof(m_szBlackItems));
	memset(&m_NeedSell, 0, sizeof(m_NeedSell));
	memset(&m_UseItemDouble, 0, sizeof(m_UseItemDouble));
	memset(&m_AvoidTeam, 0, sizeof(m_AvoidTeam));

	memset(&nItemNameAttr, 0, sizeof(nItemNameAttr));
	
	memset(&m_nSelMagic, 0, sizeof(m_nSelMagic));
	memset(m_Skills,0,sizeof(KUiSkillData) * SKILLTREE_MAX_SKILL_COUNT);
	memset(m_nSupportSkills, 0, sizeof(m_nSupportSkills));
	ParentNode_ItemEx = NULL;
	int m_nSelMagicButton = 0;
	_sortCount_r  = NULL;
	ParentNode_ItemEx = NULL;
	
	
	ZeroMemory(nFilePath, sizeof(nFilePath));
	pPathListView = NULL;
	m_PathListView = NULL;
	m_sortlistMenu = NULL;
	m_selMask = NULL;

	
	findPathState = false;
	
	m_bOverTarget = 0;
	m_nCount_Attack_OverLook = 0;
	m_nLifeOverLook 		= 0;
	m_nCount_Run_OverLook 	= 0;	
	
	m_QuanhDiemMap 	= 0;
	m_QuanhDiemX 	= 0;
	m_QuanhDiemY 	= 0;
	
}

KuiAutoPlay::~KuiAutoPlay()
{
	isOpen = false;
	m_bIsAutoInitDone = false;
	nAutoNeiGua.Clear();
	nAutoSkill.Clear();
	nAutom_RedItems.Clear();
	nAutoUseItemDouble.Clear();
	nAutom_szBlackItems.Clear();
	nAutoNeedSell.Clear();
	nAutoAvoidTeam.Clear();
	mFileItemNameAttr.Clear();

}


KuiAutoPlay* KuiAutoPlay::create(char* title, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	if (!g_GameWorld)
		return NULL;

	KuiAutoPlay* popLayer = KuiAutoPlay::create();
	//popLayer->setScale(1.1f); 
	if (!popLayer)
		return NULL;

	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}


bool KuiAutoPlay::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	this->setTouchEnabled(true);
	this->scheduleUpdate();                   
	this->setTouchMode(kCCTouchesOneByOne);   
	winSize = CCDirector::sharedDirector()->getWinSize();

	float opacity = 120;
    // Tạo texture trắng 1x1 với alpha = opacity
    unsigned char whitePixel[4] = {255, 255, 255, static_cast<unsigned char>(opacity)};
    auto whiteTexture = new Texture2D();
    // Thêm tham số dataLen (sử dụng sizeof(whitePixel) để tự động xác định kích thước dữ liệu)
    whiteTexture->initWithData(whitePixel, sizeof(whitePixel), Texture2D::PixelFormat::RGBA8888, 1, 1, Size(1, 1));
    whiteTexture->autorelease();
	
    // Tao CCSprite voi texture trang va scale no bang kich thuoc cua man hinh
    CCSprite* spriteBox = CCSprite::createWithTexture(whiteTexture);
    spriteBox->setTextureRect(CCRectMake(0, 0, winSize.width, winSize.height));
    spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));

    // Gan cho ParentNode_Task
    ParentNode_Team = spriteBox;
	this->addChild(spriteBox);


	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;

	m_origin = spriteBox->getPosition();

	sprintf(nFilePath, SCHEME_INI_AUTO_SETING, g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));

	InitAuto(nFilePath);

	//nAutoNeiGua.Load(nFilePath, TRUE);
	//nAutoSkill.Load(SCHEME_INI_AUTO_SKILL);
	
	//if (!nAutoNeiGua.Load(nFilePath,TRUE))
	//{
	//	ccMessageBox_new("Missing the config file","Warning");
	//}
	
	nAutoNeiGua.Load(nFilePath, 0, TRUE);
	if (!nAutoNeiGua.Load(nFilePath))
	{
		ccMessageBox_new(nFilePath,"Warning");
	}
	
	nAutoSkill.Load(SCHEME_INI_AUTO_SKILL);
	if (!nAutoSkill.Load(SCHEME_INI_AUTO_SKILL))
	{
		ccMessageBox_new("Missing the config file of skill","Warning");
	}

	char nDestStr[64];
	int nTempInt = 0, nTempInt1 = 0;

	if (mFileItemNameAttr.Load(FILE_ITEM_ATTRIB_AND_NAME))
	{
		for (int i = 0; i < MAX_ITEM_NAME_AND_ATTRIB; ++i)
		{
			mFileItemNameAttr.GetInteger(i + 1, 1, 0, &nTempInt);
			mFileItemNameAttr.GetString(i + 1, 2, "", nDestStr, sizeof(nDestStr));

			if (strlen(nDestStr) == 0)
				break;

			nItemNameAttr[i].nAttribType = nTempInt;
			strcpy(nItemNameAttr[i].szAttribName, nDestStr);
			//CCLOG("DEBUG NHAT DO LOAD OTP: %s  OTP: %d",nItemNameAttr[i].szAttribName, nItemNameAttr[i].nAttribType);
		}
	}

	if (nAutom_RedItems.Load(SCHEME_INI_AUTO_NEED_PICKUP))
	{
		for (int i = 0; i < MAX_AUTO_LIST; ++i)
		{
			nAutom_RedItems.GetString(i + 1, 1, "", nDestStr, sizeof(nDestStr));
			nAutom_RedItems.GetInteger(i + 1, 2, 0, &nTempInt);

			if (strlen(nDestStr) == 0)
				break;

			strcpy(m_RedItems[i].szItemName, nDestStr);
			m_RedItems[i].nItemSeries = nTempInt;
		}
	}
	if (nAutom_szBlackItems.Load(SCHEME_INI_AUTO_DONT_NEED_PICKUP))
	{
		for (int i = 0; i < MAX_AUTO_LIST; ++i)
		{
			nAutom_szBlackItems.GetString(i + 1, 1, "", nDestStr, sizeof(nDestStr));

			if (strlen(nDestStr) == 0)
				break;

			strcpy(m_szBlackItems[i], nDestStr);
		}
	}
	if (nAutoUseItemDouble.Load(SCHEME_INI_AUTO_USE_ITEM_DOUBLE))
	{
		for (int i = 0; i < MAX_AUTO_LIST; ++i)
		{
			nAutoUseItemDouble.GetString(i + 1, 1, "", nDestStr, sizeof(nDestStr));

			if (strlen(nDestStr) == 0)
				break;

			strcpy(m_UseItemDouble[i], nDestStr);
		}
	}
	if (nAutoNeedSell.Load(SCHEME_INI_AUTO_NEED_SELL))
	{
		for (int i = 0; i < MAX_AUTO_LIST; ++i)
		{
			nAutoNeedSell.GetString(i + 1, 1, "", nDestStr, sizeof(nDestStr));

			if (strlen(nDestStr) == 0)
				break;

			strcpy(m_NeedSell[i], nDestStr);
		}
	} 
	if (nAutoAvoidTeam.Load(SCHEME_INI_AUTO_AVOID_TEAM))
	{
		for (int i = 0; i < MAX_AUTO_LIST; ++i)
		{
			nAutoAvoidTeam.GetString(i + 1, 1, "", nDestStr, sizeof(nDestStr));

			if (strlen(nDestStr) == 0)
				break;

			strcpy(m_AvoidTeam[i], nDestStr);
		}
	}

	comboBox_XaPhu_List.clear();
    comboBox_BuyItem_List.clear();
	comboBox_KeepNumAttribute_List.clear();
	comboBox_FullRespos_List.clear();

	char str[256] = { 0 };
	nTempInt = 0;
	do {
		t_sprintf(nDestStr, "ReturnCity%d", ++nTempInt);
		if (strCoreInfo.count(nDestStr) == 0)
			break;

		t_sprintf(str, "%s", translate(strCoreInfo[nDestStr].c_str()).c_str());
		comboBox_XaPhu_List.push_back(str);
	} while (true);

	nTempInt = 0;
	do {
		t_sprintf(nDestStr, "BuyItem%d", ++nTempInt);
		if (strCoreInfo.count(nDestStr) == 0)
			break;
		t_sprintf(str, "%s", translate(strCoreInfo[nDestStr].c_str()).c_str());
        comboBox_BuyItem_List.push_back(str);
	} while (true);


	nTempInt = 0;
	for (nTempInt = 1; nTempInt < 7; nTempInt++)
	{
		if (nTempInt == 7)
			continue;
		t_sprintf(nDestStr, "%d", nTempInt);
		comboBox_KeepNumAttribute_List.push_back(nDestStr);
	}

	nTempInt = 0;
	do {
		t_sprintf(nDestStr, "HorseAuto%d", ++nTempInt);
		if (strCoreInfo.count(nDestStr) == 0)
			break;
		t_sprintf(str, "%s", translate(strCoreInfo[nDestStr].c_str()).c_str());
		comboBox_Horse_List.push_back(str);
	} while (true);

	nTempInt = 0;
	do {
		t_sprintf(nDestStr, "SelfPK%d", ++nTempInt);
		if (strCoreInfo.count(nDestStr) == 0)
			break;
		t_sprintf(str, "%s", translate(strCoreInfo[nDestStr].c_str()).c_str());
		comboBox_SelfPK_List.push_back(str);
	} while (true);

	nTempInt = 0;
	do {
		t_sprintf(nDestStr, "AutoInvite%d", ++nTempInt);
		if (strCoreInfo.count(nDestStr) == 0)
			break; 
		t_sprintf(str, "%s", translate(strCoreInfo[nDestStr].c_str()).c_str());
		comboBox_Team_ListA.push_back(str);
	} while (true);
	
	nTempInt = 0;
	do {
		t_sprintf(nDestStr, "AutoAccept%d", ++nTempInt);
		if (strCoreInfo.count(nDestStr) == 0)
			break;
		t_sprintf(str, "%s", translate(strCoreInfo[nDestStr].c_str()).c_str());
		comboBox_Team_ListB.push_back(str);
	} while (true);
	
	nTempInt = 0;
	for (nTempInt = 1; nTempInt < 5; nTempInt++)
	{
		if (nTempInt == 5)
			continue;
		t_sprintf(nDestStr, "%d", nTempInt);
		comboBox_FullRespos_List.push_back(nDestStr);
	}

	return true;
}

void KuiAutoPlay::addDialogData()
{
	if (!g_pCoreShell)
		return;

	//hinh anh nut check box
	CCTexture2D* pNormal_Texture = NULL;
	CCTexture2D* pSelect_Texture = NULL;
	pNormal_Texture = CCTextureCache::sharedTextureCache()->addImage("ui/checkbox/001.png");
	pSelect_Texture = CCTextureCache::sharedTextureCache()->addImage("ui/checkbox/002.png");


	char nSprName[128] = { 0 };
	char str[256] = { 0 };
	int m_nWidth, m_nHeight, nFrams;

	t_sprintf(nSprName, "\\ui\\common\\switch.spr");
	g_StrLower(nSprName);
	CCTexture2D* pSwitchTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	CCTexture2D* pMaskTexture = NULL;
	CCTexture2D* pOnTexture = NULL;
	CCTexture2D* pOffTexture = NULL;
	CCTexture2D* pThumbTexture = NULL;
	if (pSwitchTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pMaskTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pOnTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		pOffTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 3);
		pThumbTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
	}

	btnSize.width = 130;
	btnSize.height = 20;
	g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO, 130, 0);

	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	ccColor4B color = ccc4(112, 128, 144, 150);
	CCSize nPageSize = CCSizeMake(m_size.width - 28, m_size.height - 48);
	CCPoint CCPointPage = CCPointMake(18, 22);
	int nisOpen = 0, nsaveMonye = 0;

	_PageLayer_1 = Layer::create();
	ParentNode_Team->addChild(_PageLayer_1);
	//_PageLayer_1->setPosition(ccp(0, 0));
	
	int page_1_fontSize = 15;
	int cb_fontSize = 15;


	int m_StartPosX = 100;
	int m_StartPosY = winSize.height - 80;//120
	

	//********************************************* MUC DUNG THUOC ***************************************
	Label* m_LifeGuide = Label::createWithTTF("Thiết lập hồi phục(Dưới mức 1 dùng 1 bình, dưới mức 2 dùng [số lượng bình] bình)", _language_FontPath, 15);
	m_LifeGuide->setAnchorPoint(ccp(0, 0));
	m_LifeGuide->setColor(Color3B::YELLOW);
	m_LifeGuide->enableOutline(Color4B::BLACK,1);
	m_LifeGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY));
	_PageLayer_1->addChild(m_LifeGuide);	
				
	m_LifeChecker = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "LifeCK", 1, &nisOpen);
	m_LifeChecker->CheckButton(nisOpen);
	m_LifeChecker->setPosition(ccp(m_StartPosX, m_StartPosY - 20));
	
	Label* m_LifeText1 = Label::createWithTTF("Sinh lực (%)", _language_FontPath, 15);
	m_LifeText1->setAnchorPoint(ccp(0, 0.5f));
	m_LifeText1->enableOutline(Color4B::BLACK,1);
	m_LifeText1->setPosition(ccp(40,m_LifeChecker->getContentSize().height/2));
	m_LifeChecker->addChild(m_LifeText1);


	m_ManaChecker = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "ManaCK", 1, &nisOpen);
	m_ManaChecker->CheckButton(nisOpen);
	m_ManaChecker->setPosition(ccp(m_StartPosX, m_StartPosY - 27 * 2));
	
	Label* m_ManaText1 = Label::createWithTTF("Nội lực (%)", _language_FontPath, 15);
	m_ManaText1->setAnchorPoint(ccp(0, 0.5f));
	m_ManaText1->enableOutline(Color4B::BLACK,1);
	m_ManaText1->setPosition(ccp(40,m_ManaChecker->getContentSize().height/2));
	m_ManaChecker->addChild(m_ManaText1);


	//sinh luc edit1
	Scale9Sprite* pBg = Scale9Sprite::create("ui/editbg.png");
	m_LifeEdit1 = EditBox::create(CCSize(61, 26), pBg);
	if (m_LifeEdit1)
	{
		m_LifeEdit1->setPlaceHolder("50");
		m_LifeEdit1->setFontName(UI_AUTO_FONT);
		m_LifeEdit1->setFontColor(Color3B::YELLOW);
		m_LifeEdit1->setFontSize(page_1_fontSize);
		m_LifeEdit1->setMaxLength(6);
		m_LifeEdit1->setPosition(ccp(m_StartPosX + 140, m_StartPosY - 20));
		m_LifeEdit1->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_LifeEdit1);
		nAutoNeiGua.GetString("AAAA", "Life1", "50", nSprName, sizeof(nSprName));
		m_LifeEdit1->setText(nSprName);
	}
	
	//noi luc edit1
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_ManaEdit1 = EditBox::create(CCSize(61, 26), pBg);
	if (m_ManaEdit1)
	{
		m_ManaEdit1->setPlaceHolder("20");
		m_ManaEdit1->setFontName(UI_AUTO_FONT);
		m_ManaEdit1->setFontColor(Color3B::YELLOW);
		m_ManaEdit1->setFontSize(page_1_fontSize);
		m_ManaEdit1->setMaxLength(3);
		m_ManaEdit1->setPosition(ccp(m_StartPosX + 140, m_StartPosY - 27 * 2));
		m_ManaEdit1->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_ManaEdit1);
		nAutoNeiGua.GetString("AAAA", "Mana1", "20", nSprName, sizeof(nSprName));
		m_ManaEdit1->setText(nSprName);
	}
	//**********************************Bom Muc 2 ********************
	//bơm sinh lực mức 2
	Label* m_LifeText2 = Label::createWithTTF("Mức 2 (%)", _language_FontPath, 15);
	m_LifeText2->setAnchorPoint(ccp(0, 0.5f));
	m_LifeText2->enableOutline(Color4B::BLACK,1);
	m_LifeText2->setPosition(ccp(210,m_LifeChecker->getContentSize().height/2));
	m_LifeChecker->addChild(m_LifeText2);
	
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_LifeEdit2 = EditBox::create(CCSize(61, 26), pBg);
	if (m_LifeEdit2)
	{
		m_LifeEdit2->setPlaceHolder("60");
		m_LifeEdit2->setFontName(UI_AUTO_FONT);
		m_LifeEdit2->setFontColor(Color3B::YELLOW);
		m_LifeEdit2->setFontSize(page_1_fontSize);
		m_LifeEdit2->setMaxLength(3);
		m_LifeEdit2->setPosition(ccp(m_StartPosX + 300, m_StartPosY - 20));
		m_LifeEdit2->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_LifeEdit2);
		nAutoNeiGua.GetString("AAAA", "Life2", "60", nSprName, sizeof(nSprName));
		m_LifeEdit2->setText(nSprName);
	}
	
	Label* m_ManaText2 = Label::createWithTTF("Mức 2 (%)", _language_FontPath, 15);
	m_ManaText2->setAnchorPoint(ccp(0, 0.5f));
	m_ManaText2->enableOutline(Color4B::BLACK,1);
	m_ManaText2->setPosition(ccp(210,m_ManaChecker->getContentSize().height/2));
	m_ManaChecker->addChild(m_ManaText2);
	
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_ManaEdit2 = EditBox::create(CCSize(61, 26), pBg);
	if (m_ManaEdit2)
	{
		m_ManaEdit2->setPlaceHolder("20");
		m_ManaEdit2->setFontName(UI_AUTO_FONT);
		m_ManaEdit2->setFontColor(Color3B::YELLOW);
		m_ManaEdit2->setFontSize(page_1_fontSize);
		m_ManaEdit2->setMaxLength(6);
		m_ManaEdit2->setPosition(ccp(m_StartPosX + 300, m_StartPosY - 27 * 2));
		m_ManaEdit2->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_ManaEdit2);
		nAutoNeiGua.GetString("AAAA", "Mana2", "20", nSprName, sizeof(nSprName));
		m_ManaEdit2->setText(nSprName);
	}
	//************************Bom sinh lực mức 3 mili giây**************************
	//Mức 3 tính mili giây
	Label* m_LifeText3 = Label::createWithTTF("Thời gian(ms)", _language_FontPath, 15);
	m_LifeText3->setAnchorPoint(ccp(0, 0.5f));
	m_LifeText3->enableOutline(Color4B::BLACK,1);
	m_LifeText3->setPosition(ccp(360,m_LifeChecker->getContentSize().height/2));
	m_LifeChecker->addChild(m_LifeText3);
	
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_LifeEdit3 = EditBox::create(CCSize(61, 26), pBg);
	if (m_LifeEdit3)
	{
		m_LifeEdit3->setPlaceHolder("1000");
		m_LifeEdit3->setFontName(UI_AUTO_FONT);
		m_LifeEdit3->setFontColor(Color3B::YELLOW);
		m_LifeEdit3->setFontSize(page_1_fontSize);
		m_LifeEdit3->setMaxLength(6);
		m_LifeEdit3->setPosition(ccp(m_StartPosX + 480, m_StartPosY - 20));
		m_LifeEdit3->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_LifeEdit3);
		nAutoNeiGua.GetString("AAAA", "Life3", "1000", nSprName, sizeof(nSprName));
		m_LifeEdit3->setText(nSprName);
	}
	
	Label* m_ManaText3 = Label::createWithTTF("Thời gian(ms)", _language_FontPath, 15);
	m_ManaText3->setAnchorPoint(ccp(0, 0.5f));
	m_ManaText3->enableOutline(Color4B::BLACK,1);
	m_ManaText3->setPosition(ccp(360,m_ManaChecker->getContentSize().height/2));
	m_ManaChecker->addChild(m_ManaText3);
	
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_ManaEdit3 = EditBox::create(CCSize(61, 26), pBg);
	if (m_ManaEdit3)
	{
		m_ManaEdit3->setPlaceHolder("1000");
		m_ManaEdit3->setFontName(UI_AUTO_FONT);
		m_ManaEdit3->setFontColor(Color3B::YELLOW);
		m_ManaEdit3->setFontSize(page_1_fontSize);
		m_ManaEdit3->setMaxLength(6);
		m_ManaEdit3->setPosition(ccp(m_StartPosX + 480, m_StartPosY - 27 * 2));
		m_ManaEdit3->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_ManaEdit3);
		nAutoNeiGua.GetString("AAAA", "Mana3", "1000", nSprName, sizeof(nSprName));
		m_ManaEdit3->setText(nSprName);
	}
	//************************END Bom sinh lực mức 3 mili giây**************************
	
	//************************Thiet lap tho dia phu**************************
	//ghi chú thổ địa phù
	Label* m_TownPortalGuide = Label::createWithTTF("Thiết lập thổ địa phù", _language_FontPath, 15);
	m_TownPortalGuide->setAnchorPoint(ccp(0, 0));
	m_TownPortalGuide->setColor(Color3B::YELLOW);
	m_TownPortalGuide->enableOutline(Color4B::BLACK,1);
	m_TownPortalGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 45 * 2));
	_PageLayer_1->addChild(m_TownPortalGuide);	
	
	m_TPLifeLessCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TPLifeLCK", 0, &nisOpen);
	m_TPLifeLessCK->CheckButton(nisOpen);
	m_TPLifeLessCK->setPosition(ccp(m_StartPosX, m_StartPosY - 27 * 4));
	
	Label* m_TPLifeLessTxt = Label::createWithTTF("Sinh lực < (%)", _language_FontPath, 15);
	m_TPLifeLessTxt->setAnchorPoint(ccp(0, 0.5f));
	m_TPLifeLessTxt->enableOutline(Color4B::BLACK,1);
	m_TPLifeLessTxt->setPosition(ccp(40,m_TPLifeLessCK->getContentSize().height/2));
	m_TPLifeLessCK->addChild(m_TPLifeLessTxt);
	
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_TPLifeEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_TPLifeEdit)
	{
		m_TPLifeEdit->setPlaceHolder("30");
		m_TPLifeEdit->setFontName(UI_AUTO_FONT);
		m_TPLifeEdit->setFontColor(Color3B::YELLOW);
		m_TPLifeEdit->setFontSize(page_1_fontSize);
		m_TPLifeEdit->setMaxLength(6);
		m_TPLifeEdit->setPosition(ccp(m_StartPosX + 155, m_StartPosY - 27 * 4));
		m_TPLifeEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_TPLifeEdit);
		nAutoNeiGua.GetString("AAAA", "TPLifeEdit", "30", nSprName, sizeof(nSprName));
		m_TPLifeEdit->setText(nSprName);
	}
	///////////////////////////////Het binh sinh luc////////////////////////
	m_TPLifeCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TPLifeCK", 0, &nisOpen);
	m_TPLifeCK->CheckButton(nisOpen);
	m_TPLifeCK->setPosition(ccp(m_StartPosX + 220, m_StartPosY - 27 * 4));
	
	Label* m_TPLifeCKTxt = Label::createWithTTF("Hết bình sinh lực", _language_FontPath, 15);
	m_TPLifeCKTxt->setAnchorPoint(ccp(0, 0.5f));
	m_TPLifeCKTxt->enableOutline(Color4B::BLACK,1);
	m_TPLifeCKTxt->setPosition(ccp(40,m_TPLifeCK->getContentSize().height/2));
	m_TPLifeCK->addChild(m_TPLifeCKTxt);
	
	m_TPManaCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TPManaCK", 0, &nisOpen);
	m_TPManaCK->CheckButton(nisOpen);
	m_TPManaCK->setPosition(ccp(m_StartPosX + 390, m_StartPosY - 27 * 4));
	
	Label* m_TPManaCKTxt = Label::createWithTTF("Hết bình nội lực", _language_FontPath, 15);
	m_TPManaCKTxt->setAnchorPoint(ccp(0, 0.5f));
	m_TPManaCKTxt->enableOutline(Color4B::BLACK,1);
	m_TPManaCKTxt->setPosition(ccp(40,m_TPManaCK->getContentSize().height/2));
	m_TPManaCK->addChild(m_TPManaCKTxt);
	/////////////////////////////// Do ben trang bi//////////////////////
	
	m_TPDmgEqCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TPDmgEqCK", 1, &nisOpen);
	m_TPDmgEqCK->CheckButton(nisOpen);
	m_TPDmgEqCK->setPosition(ccp(m_StartPosX, m_StartPosY - 28.5 * 5));
	
	Label* m_TPDmgEqCKTxt = Label::createWithTTF("Độ bền trang bị <", _language_FontPath2, 15);
	m_TPDmgEqCKTxt->setAnchorPoint(ccp(0, 0.5f));
	m_TPDmgEqCKTxt->enableOutline(Color4B::BLACK,1);
	m_TPDmgEqCKTxt->setPosition(ccp(40,m_TPDmgEqCK->getContentSize().height/2));
	m_TPDmgEqCK->addChild(m_TPDmgEqCKTxt);
	
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_TPDmgEqEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_TPDmgEqEdit)
	{
		m_TPDmgEqEdit->setPlaceHolder("5");
		m_TPDmgEqEdit->setFontName(UI_AUTO_FONT);
		m_TPDmgEqEdit->setFontColor(Color3B::YELLOW);
		m_TPDmgEqEdit->setFontSize(page_1_fontSize);
		m_TPDmgEqEdit->setMaxLength(4);
		m_TPDmgEqEdit->setPosition(ccp(m_StartPosX + 160, m_StartPosY - 28.5 * 5));
		m_TPDmgEqEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_TPDmgEqEdit);
		nAutoNeiGua.GetString("AAAA", "TPDmgEqEdit", "5", nSprName, sizeof(nSprName));
		m_TPDmgEqEdit->setText(nSprName);
	}
	
	m_TPFullResposCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TPFullResposCK", 0, &nisOpen);
	m_TPFullResposCK->CheckButton(nisOpen);
	m_TPFullResposCK->setPosition(ccp(m_StartPosX + 220, m_StartPosY - 28.5 * 5));
	
	Label* m_CBFullResposTxt = Label::createWithTTF("Hành trang hết chỗ <            Ô", _language_FontPath, 15);
	m_CBFullResposTxt->setAnchorPoint(ccp(0, 0.5f));
	m_CBFullResposTxt->enableOutline(Color4B::BLACK,1); 
	m_CBFullResposTxt->setPosition(ccp(40,m_TPFullResposCK->getContentSize().height/2));
	m_TPFullResposCK->addChild(m_CBFullResposTxt);
	
	//Hành trang hết chỗ
    nAutoNeiGua.GetString("AAAA", "TPFullResposEdit", "0", nSprName, sizeof(nSprName));
    std::string tittle_respos = "";
    if(comboBox_FullRespos_List.size() > 0) {
        tittle_respos = comboBox_FullRespos_List[0];
        selected_Respos = comboBox_FullRespos_List[0];
    }
    if(nSprName[0] != '\0') {
        tittle_respos = nSprName;
        selected_Respos = nSprName;
    }
    this->AddComboBox(_PageLayer_1, comboBox_FullRespos_List, 30, 26, m_StartPosX + 390, m_StartPosY - 28.5 * 5, tittle_respos, "respos");
	
	
	//************************Thiết lập dùng vật phẩm hỗ trợ**************************		
	Label* m_TDUseGuide = Label::createWithTTF("Thiết lập dùng vật phẩm hỗ trợ", _language_FontPath, 15);
	m_TDUseGuide->setAnchorPoint(ccp(0, 0));
	m_TDUseGuide->setColor(Color3B::YELLOW);
	m_TDUseGuide->enableOutline(Color4B::BLACK,1);
	m_TDUseGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 45 * 4));
	_PageLayer_1->addChild(m_TDUseGuide);
	
	m_TDUseTTLCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TDUseTTLCK", 0, &nisOpen);
	m_TDUseTTLCK->CheckButton(nisOpen);
	m_TDUseTTLCK->setPosition(ccp(m_StartPosX, m_StartPosY - 28.5 * 7));
	
	Label* m_TDUseTTLTxt = Label::createWithTTF("Tự dùng nhân đôi kinh nghiệm", _language_FontPath, 15);
	m_TDUseTTLTxt->setAnchorPoint(ccp(0, 0.5f));
	m_TDUseTTLTxt->enableOutline(Color4B::BLACK,1);
	m_TDUseTTLTxt->setPosition(ccp(40,m_TDUseTTLCK->getContentSize().height/2));
	m_TDUseTTLCK->addChild(m_TDUseTTLTxt);
	
	m_TDUseSkillsCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TDUseSkillsCK", 0, &nisOpen);
	m_TDUseSkillsCK->CheckButton(nisOpen);
	m_TDUseSkillsCK->setPosition(ccp(m_StartPosX + 250, m_StartPosY - 28.5 * 7));
	
	Label* m_TDUseSkillsTxt = Label::createWithTTF("Tự dùng nhân đôi kỹ năng", _language_FontPath, 15);
	m_TDUseSkillsTxt->setAnchorPoint(ccp(0, 0.5f));
	m_TDUseSkillsTxt->enableOutline(Color4B::BLACK,1);
	m_TDUseSkillsTxt->setPosition(ccp(40,m_TDUseSkillsCK->getContentSize().height/2));
	m_TDUseSkillsCK->addChild(m_TDUseSkillsTxt);
	
	m_TDUseGiaiDocCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "TDUseGiaiDocCK", 0, &nisOpen);
	m_TDUseGiaiDocCK->CheckButton(nisOpen);
	m_TDUseGiaiDocCK->setPosition(ccp(m_StartPosX + 480, m_StartPosY - 28.5 * 7));
	
	Label* m_TDUseGiaiDocTxt = Label::createWithTTF("Tự dùng giải độc", _language_FontPath, 15);
	m_TDUseGiaiDocTxt->setAnchorPoint(ccp(0, 0.5f));
	m_TDUseGiaiDocTxt->enableOutline(Color4B::BLACK,1);
	m_TDUseGiaiDocTxt->setPosition(ccp(40,m_TDUseGiaiDocCK->getContentSize().height/2));
	m_TDUseGiaiDocCK->addChild(m_TDUseGiaiDocTxt);

	//***************************************Thiết lập sử dụng Thần hành phù*************************///
	m_AIFullAutoCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIFullAutoCK", 0, &nisOpen);
	m_AIFullAutoCK->CheckButton(nisOpen);
	m_AIFullAutoCK->setPosition(ccp(m_StartPosX, m_StartPosY - 29.5 * 8));
	
	Label* m_AIFullAutoTxt = Label::createWithTTF("Thiết lập sử dụng thần hành phù(yêu cầu phải có thần hành phù để sử dụng các chức năng bên dưới)", _language_FontPath2, 14);
	m_AIFullAutoTxt->setColor(Color3B::YELLOW);
	m_AIFullAutoTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIFullAutoTxt->enableOutline(Color4B::BLACK,1);
	m_AIFullAutoTxt->setPosition(ccp(40,m_AIFullAutoCK->getContentSize().height/2));
	m_AIFullAutoCK->addChild(m_AIFullAutoTxt);
	
	//mua binh sinh luc
	m_AIBuyLifeCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIBuyLifeCK", 0, &nisOpen);
	m_AIBuyLifeCK->CheckButton(nisOpen);
	m_AIBuyLifeCK->setPosition(ccp(m_StartPosX, m_StartPosY - 30.3 * 9));
	Label* m_AIBuyLifeTxt = Label::createWithTTF("Mua bình sinh lực", _language_FontPath, 15);
	m_AIBuyLifeTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIBuyLifeTxt->enableOutline(Color4B::BLACK,1);
	m_AIBuyLifeTxt->setPosition(ccp(40,m_AIBuyLifeCK->getContentSize().height/2));
	m_AIBuyLifeCK->addChild(m_AIBuyLifeTxt);

	//Mua sinh luc edit
	pBg = Scale9Sprite::create("ui/editbg.png");
	pBuyBloodEditBox = EditBox::create(CCSize(60, 26), pBg);
	if (pBuyBloodEditBox)
	{
		pBuyBloodEditBox->setPlaceHolder("10");
		pBuyBloodEditBox->setFontName(UI_AUTO_FONT);
		pBuyBloodEditBox->setFontColor(Color3B::YELLOW);
		pBuyBloodEditBox->setFontSize(page_1_fontSize);
		pBuyBloodEditBox->setMaxLength(3);
		pBuyBloodEditBox->setPosition(ccp(m_StartPosX + 180, m_StartPosY - 30.3 * 9));
		pBuyBloodEditBox->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(pBuyBloodEditBox);
		nAutoNeiGua.GetString("FFFF", "AmountBlood", "10", nSprName, sizeof(nSprName));
		pBuyBloodEditBox->setText(nSprName);
	}
	
    nAutoNeiGua.GetString("FFFF", "KindBlood", str, nSprName, sizeof(nSprName));
    std::string tittle_blood = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_BUY_BLOOD");
    if(nSprName[0] != '\0') {
        tittle_blood = nSprName;
        selected_Blood = nSprName;
    }
    this->AddComboBox(_PageLayer_1, comboBox_BuyItem_List, 180, 32, m_StartPosX + 220, m_StartPosY - 30.3 * 9, tittle_blood, "blood");

	////////////////////////////////////Mua binh Mana////////////////////////////////
	m_AIBuyManaCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIBuyManaCK", 0, &nisOpen);
	m_AIBuyManaCK->CheckButton(nisOpen);
	m_AIBuyManaCK->setPosition(ccp(m_StartPosX + 430, m_StartPosY - 30.3 * 9));
	Label* m_AIBuyManaTxt = Label::createWithTTF("Mua bình nội lực", _language_FontPath, 15);
	m_AIBuyManaTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIBuyManaTxt->enableOutline(Color4B::BLACK,1);
	m_AIBuyManaTxt->setPosition(ccp(40,m_AIBuyManaCK->getContentSize().height/2));
	m_AIBuyManaCK->addChild(m_AIBuyManaTxt);
	
	//noi luc edit
	pBg = Scale9Sprite::create("ui/editbg.png");
	pBuyManaEditBox = EditBox::create(CCSize(60, 26), pBg);
	if (pBuyManaEditBox)
	{
		pBuyManaEditBox->setPlaceHolder("10");
		pBuyManaEditBox->setFontName(UI_AUTO_FONT);
		pBuyManaEditBox->setFontColor(Color3B::YELLOW);
		pBuyManaEditBox->setFontSize(page_1_fontSize);
		pBuyManaEditBox->setMaxLength(3);
		pBuyManaEditBox->setPosition(ccp(m_StartPosX + 605, m_StartPosY - 30.3 * 9));
		pBuyManaEditBox->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(pBuyManaEditBox);
		nAutoNeiGua.GetString("FFFF", "AmountMana", "10", nSprName, sizeof(nSprName));
		pBuyManaEditBox->setText(nSprName);
	}
    nAutoNeiGua.GetString("FFFF", "KindMana", str, nSprName, sizeof(nSprName));
    std::string tittle_mana = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_BUY_MANA");
    if(nSprName[0] != '\0') {
        tittle_mana = nSprName;
        selected_Mana = nSprName;
    }
    this->AddComboBox(_PageLayer_1, comboBox_BuyItem_List, 180, 32, m_StartPosX + 650, m_StartPosY - 30.3 * 9, tittle_mana, "mana");
	
	///////////////////////////////Mua bình mana ///////////////////////////////////
	m_AIBuyGiaiDocCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIBuyGiaiDocCK", 0, &nisOpen);
	m_AIBuyGiaiDocCK->CheckButton(nisOpen);
	m_AIBuyGiaiDocCK->setPosition(ccp(m_StartPosX + 430, m_StartPosY - 31 * 10));
	Label* m_AIBuyGiaiDocTxt = Label::createWithTTF("Mua bình giải độc", _language_FontPath, 15);
	m_AIBuyGiaiDocTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIBuyGiaiDocTxt->enableOutline(Color4B::BLACK,1);
	m_AIBuyGiaiDocTxt->setPosition(ccp(40,m_AIBuyGiaiDocCK->getContentSize().height/2));
	m_AIBuyGiaiDocCK->addChild(m_AIBuyGiaiDocTxt);
	
	//mua giai doc edit
	pBg = Scale9Sprite::create("ui/editbg.png");
	pBuyAntidoteEditBox = EditBox::create(CCSize(60, 26), pBg);
	if (pBuyAntidoteEditBox)
	{
		pBuyAntidoteEditBox->setPlaceHolder("10");
		pBuyAntidoteEditBox->setFontName(UI_AUTO_FONT);
		pBuyAntidoteEditBox->setFontColor(Color3B::YELLOW);
		pBuyAntidoteEditBox->setFontSize(page_1_fontSize);
		pBuyAntidoteEditBox->setMaxLength(3);
		pBuyAntidoteEditBox->setPosition(ccp(m_StartPosX + 605, m_StartPosY - 31 * 10));
		pBuyAntidoteEditBox->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(pBuyAntidoteEditBox);
		nAutoNeiGua.GetString("FFFF", "AmountAntidote", "10", nSprName, sizeof(nSprName));
		pBuyAntidoteEditBox->setText(nSprName);
	}
	
    nAutoNeiGua.GetString("FFFF", "KindAntidote", str, nSprName, sizeof(nSprName));
    std::string tittle_antidote = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_BUY_ANTIDOTE");
    if(nSprName[0] != '\0') {
        tittle_antidote = nSprName;
        selected_Antidote = nSprName;
    }
    this->AddComboBox(_PageLayer_1, comboBox_BuyItem_List, 180, 32, m_StartPosX + 650, m_StartPosY - 31 * 10, tittle_antidote, "antidote");
	
	//Ban Rac
	m_AIBanRacCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIBanRacCK", 0, &nisOpen);
	m_AIBanRacCK->CheckButton(nisOpen);
	m_AIBanRacCK->setPosition(ccp(m_StartPosX, m_StartPosY - 31 * 10));
	Label* m_AIBanRacTxt = Label::createWithTTF("Bán rác", _language_FontPath, 15);
	m_AIBanRacTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIBanRacTxt->enableOutline(Color4B::BLACK,1);
	m_AIBanRacTxt->setPosition(ccp(40,m_AIBanRacCK->getContentSize().height/2));
	m_AIBanRacCK->addChild(m_AIBanRacTxt);
	
	m_AISuaDoCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AISuaDoCK", 0, &nisOpen);
	m_AISuaDoCK->CheckButton(nisOpen);
	m_AISuaDoCK->setPosition(ccp(m_StartPosX + 110, m_StartPosY - 31 * 10));
	Label* m_AISuaDoTxt = Label::createWithTTF("Sửa đồ", _language_FontPath, 15);
	m_AISuaDoTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AISuaDoTxt->enableOutline(Color4B::BLACK,1);
	m_AISuaDoTxt->setPosition(ccp(40,m_AISuaDoCK->getContentSize().height/2));
	m_AISuaDoCK->addChild(m_AISuaDoTxt);
	
	m_AIMuaTDPCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIMuaTDPCK", 0, &nisOpen);
	m_AIMuaTDPCK->CheckButton(nisOpen);
	m_AIMuaTDPCK->setPosition(ccp(m_StartPosX + 210, m_StartPosY - 31 * 10));
	Label* m_AIMuaTDPTxt = Label::createWithTTF("Mua thổ địa phù", _language_FontPath, 15);
	m_AIMuaTDPTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIMuaTDPTxt->enableOutline(Color4B::BLACK,1);
	m_AIMuaTDPTxt->setPosition(ccp(40,m_AIMuaTDPCK->getContentSize().height/2));
	m_AIMuaTDPCK->addChild(m_AIMuaTDPTxt);
	

	//////////////////////////////////Xa phu //////////////////////////
	m_AIXaPhuCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIXaPhuCK", 1, &nisOpen);
	m_AIXaPhuCK->CheckButton(nisOpen);
	m_AIXaPhuCK->setPosition(ccp(m_StartPosX, m_StartPosY - 31.5 * 11));
	Label* m_AIXaPhuTxt = Label::createWithTTF("Đi đến", _language_FontPath, 15);
	m_AIXaPhuTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIXaPhuTxt->enableOutline(Color4B::BLACK,1);
	m_AIXaPhuTxt->setPosition(ccp(40,m_AIXaPhuCK->getContentSize().height/2));
	m_AIXaPhuCK->addChild(m_AIXaPhuTxt);
    nAutoNeiGua.GetString("FFFF", "XaPhu", str, nSprName, sizeof(nSprName));
    std::string tittle_xaphu = "";
    if(comboBox_XaPhu_List.size() > 0) {
        tittle_xaphu = comboBox_XaPhu_List[1];//tro lai diem cu
		selected_XaPhu= comboBox_XaPhu_List[1];
    }
    if(nSprName[0] != '\0') {
        tittle_xaphu = nSprName;
        selected_XaPhu = nSprName;
    }
    this->AddComboBox(_PageLayer_1, comboBox_XaPhu_List, 180, 32, m_StartPosX + 80, m_StartPosY - 31.5 * 11, tittle_xaphu, "xaphu");
 
	///////////////////////////////////Cat do truoc khi quay lai bai////////////////////////////////////
	m_AICatDoCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AICatDoCK", 0, &nisOpen);
	m_AICatDoCK->CheckButton(nisOpen);
	m_AICatDoCK->setPosition(ccp(m_StartPosX + 300, m_StartPosY - 31.5 * 11));
	Label* m_AICatDoTxt = Label::createWithTTF("Cất đồ", _language_FontPath, 15);
	m_AICatDoTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AICatDoTxt->enableOutline(Color4B::BLACK,1);
	m_AICatDoTxt->setPosition(ccp(40,m_AICatDoCK->getContentSize().height/2));
	m_AICatDoCK->addChild(m_AICatDoTxt);

	m_AIRutTienCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AIRutTienCK", 0, &nisOpen);
	m_AIRutTienCK->CheckButton(nisOpen);
	m_AIRutTienCK->setPosition(ccp(m_StartPosX + 400, m_StartPosY - 31.5 * 11));
	Label* m_AIRutTienTxt = Label::createWithTTF("Rút tiền(vạn)", _language_FontPath, 15);
	m_AIRutTienTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AIRutTienTxt->enableOutline(Color4B::BLACK,1);
	m_AIRutTienTxt->setPosition(ccp(40,m_AIRutTienCK->getContentSize().height/2));
	m_AIRutTienCK->addChild(m_AIRutTienTxt);

	pBg = Scale9Sprite::create("ui/editbg.png");
	m_AIRutTienEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_AIRutTienEdit)
	{
		m_AIRutTienEdit->setPlaceHolder("10");
		m_AIRutTienEdit->setFont(UI_AUTO_FONT, page_1_fontSize);
		m_AIRutTienEdit->setFontColor(Color3B::YELLOW);
		m_AIRutTienEdit->setMaxLength(12);
		m_AIRutTienEdit->setPosition(ccp(m_StartPosX + 550, m_StartPosY - 31.5 * 11));
		m_AIRutTienEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_AIRutTienEdit);
		nAutoNeiGua.GetString("AAAA", "AIRutTienEdit", "10", nSprName, sizeof(nSprName));
		m_AIRutTienEdit->setText(nSprName);
	}

	m_AICatTienCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AICatTienCK", 0, &nisOpen);
	m_AICatTienCK->CheckButton(nisOpen);
	m_AICatTienCK->setPosition(ccp(m_StartPosX + 620, m_StartPosY - 31.5 * 11));
	Label* m_AICatTienTxt = Label::createWithTTF("Giữ tiền(vạn)", _language_FontPath, 15);
	m_AICatTienTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AICatTienTxt->enableOutline(Color4B::BLACK,1);
	m_AICatTienTxt->setPosition(ccp(40,m_AICatTienCK->getContentSize().height/2));
	m_AICatTienCK->addChild(m_AICatTienTxt);

	pBg = Scale9Sprite::create("ui/editbg.png");
	m_AICatTienEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_AICatTienEdit)
	{
		m_AICatTienEdit->setPlaceHolder("1");
		m_AICatTienEdit->setFont(UI_AUTO_FONT, page_1_fontSize);
		m_AICatTienEdit->setFontColor(Color3B::YELLOW);
		m_AICatTienEdit->setMaxLength(12);
		m_AICatTienEdit->setPosition(ccp(m_StartPosX + 770, m_StartPosY - 31.5 * 11));
		m_AICatTienEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_1->addChild(m_AICatTienEdit);
		nAutoNeiGua.GetString("AAAA", "AICatTienEdit", "1", nSprName, sizeof(nSprName));
		m_AICatTienEdit->setText(nSprName);
	}

    //Pass ruong
	pBg = Scale9Sprite::create("ui/editbg.png");
	 m_AIPassRuongEdit = EditBox::create(CCSize(210, 26), pBg);
	if ( m_AIPassRuongEdit)
	{
		char pPassRuong[128] = { 0 };
		nAutoNeiGua.GetString("AAAA", "AIPassRuongEdit", "", pPassRuong, sizeof(pPassRuong));
		 m_AIPassRuongEdit->setPlaceHolder("Vui lòng nhập Pass Rương");
		 m_AIPassRuongEdit->setFont(UI_AUTO_FONT, 20);
		 m_AIPassRuongEdit->setFontColor(Color3B::YELLOW);
		 m_AIPassRuongEdit->setMaxLength(6);
		 m_AIPassRuongEdit->setText(pPassRuong);
		 m_AIPassRuongEdit->setPosition(ccp(m_StartPosX + 440, m_StartPosY - 32 * 12));
		 m_AIPassRuongEdit->setInputMode(EditBox::InputMode::NUMERIC);
		 m_AIPassRuongEdit->setInputFlag(EditBox::InputFlag::PASSWORD);
		_PageLayer_1->addChild(m_AIPassRuongEdit);
	}


	////////////////////////////Nhan Danh vong////////////////////////
	m_AINhanDVCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("AAAA", "AINhanDVCK", 0, &nisOpen);
	m_AINhanDVCK->CheckButton(nisOpen);
	m_AINhanDVCK->setPosition(ccp(m_StartPosX + 600, m_StartPosY - 32 * 12));
	Label* m_AINhanDVTxt = Label::createWithTTF("Nhận điểm Danh Vọng", _language_FontPath, 15);
	m_AINhanDVTxt->setAnchorPoint(ccp(0, 0.5f));
	m_AINhanDVTxt->enableOutline(Color4B::BLACK,1);
	m_AINhanDVTxt->setPosition(ccp(40,m_AINhanDVCK->getContentSize().height/2));
	m_AINhanDVCK->addChild(m_AINhanDVTxt);

	//menu Toggle
	CCMenu* Menu_Page_1 = CCMenu::create(m_LifeChecker,m_ManaChecker,m_TPLifeLessCK,
	m_TPLifeCK,m_TPManaCK,m_TPDmgEqCK,m_TDUseTTLCK,m_TDUseSkillsCK,m_TPFullResposCK,
	m_TDUseGiaiDocCK,m_AIFullAutoCK,m_AIBuyLifeCK,m_AIBuyManaCK,m_AIBanRacCK,m_AISuaDoCK,
	m_AIMuaTDPCK,m_AIBuyGiaiDocCK,m_AIXaPhuCK,m_AINhanDVCK,m_AICatDoCK,m_AIRutTienCK,m_AICatTienCK, NULL);
	Menu_Page_1->setPosition(CCPointZero);  // Vị trí của menu được đặt là (0,0) để vị trí của các item được tính chính xác
	_PageLayer_1->addChild(Menu_Page_1, 1);
	//menu Toggle

	//*****************************************************************************************************
	//*************************************************Trang 2*********************************************
	//*****************************************************************************************************
	_PageLayer_2 = Layer::create();
	ParentNode_Team->addChild(_PageLayer_2);
	//_PageLayer_2->setPosition(ccp(0, 0)); 

	int page_2_fontSize = 15;

	//********************************************* MUC DUNG THUOC ***************************************
	Label* m_FightGuide = Label::createWithTTF("Thiết lập tự đánh", _language_FontPath, 15);
	m_FightGuide->setAnchorPoint(ccp(0, 0));
	m_FightGuide->setColor(Color3B::YELLOW);
	m_FightGuide->enableOutline(Color4B::BLACK,1);
	m_FightGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY));
	_PageLayer_2->addChild(m_FightGuide);	

	Label* m_RadiusText = Label::createWithTTF("Phạm vi", _language_FontPath, 15);
	m_RadiusText->setAnchorPoint(ccp(0, 0));
	m_RadiusText->enableOutline(Color4B::BLACK,1);
	m_RadiusText->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 30));
	_PageLayer_2->addChild(m_RadiusText);	

	//pham vi quet
	Scale9Sprite* gBg = Scale9Sprite::create("ui/editbg.png");
	m_RadiusEdit = EditBox::create(CCSize(61, 26), gBg);
	if (m_RadiusEdit)
	{
		m_RadiusEdit->setPlaceHolder("800");
		m_RadiusEdit->setFontName(UI_AUTO_FONT);
		m_RadiusEdit->setFontColor(Color3B::YELLOW);
		m_RadiusEdit->setFontSize(page_2_fontSize);
		m_RadiusEdit->setMaxLength(4);
		m_RadiusEdit->setPosition(ccp(m_StartPosX + 90, m_StartPosY - 20));
		m_RadiusEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_2->addChild(m_RadiusEdit);
		nAutoNeiGua.GetString("BBBB", "RadiusEdit", "800", nSprName, sizeof(nSprName));
		m_RadiusEdit->setText(nSprName);//nSprName
	}
	
	//////////////////////Tiep can ///////////////////////////
	m_FightNearCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "FightNearCK", 1, &nisOpen);
	m_FightNearCK->CheckButton(nisOpen);
	m_FightNearCK->setPosition(ccp(m_StartPosX, m_StartPosY - 27 * 2));
	Label* m_FightNearText = Label::createWithTTF("Tiếp cận", _language_FontPath, 15);
	m_FightNearText->setAnchorPoint(ccp(0, 0.5f));
	m_FightNearText->enableOutline(Color4B::BLACK,1);
	m_FightNearText->setPosition(ccp(40,m_FightNearCK->getContentSize().height/2));
	m_FightNearCK->addChild(m_FightNearText);

	pBg = Scale9Sprite::create("ui/editbg.png");
	m_FightNearEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_FightNearEdit)
	{
		m_FightNearEdit->setPlaceHolder("75");
		m_FightNearEdit->setFontName(UI_AUTO_FONT);
		m_FightNearEdit->setFontColor(Color3B::YELLOW);
		m_FightNearEdit->setFontSize(page_2_fontSize);
		m_FightNearEdit->setMaxLength(4);
		m_FightNearEdit->setPosition(ccp(m_StartPosX + 130, m_StartPosY - 27 * 2));
		m_FightNearEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_2->addChild(m_FightNearEdit);
		nAutoNeiGua.GetString("BBBB", "FightNearEdit", "75", nSprName, sizeof(nSprName));
		m_FightNearEdit->setText(nSprName);
	}


	m_FollowTargetCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "FollowTargetCK", 0, &nisOpen);
	m_FollowTargetCK->CheckButton(nisOpen);
	m_FollowTargetCK->setPosition(ccp(m_StartPosX + 300, m_StartPosY - 20));
	Label* m_FollowTargetText = Label::createWithTTF("Đuổi theo", _language_FontPath, 15);
	m_FollowTargetText->setAnchorPoint(ccp(0, 0.5f));
	m_FollowTargetText->enableOutline(Color4B::BLACK,1);
	m_FollowTargetText->setPosition(ccp(40,m_FollowTargetCK->getContentSize().height/2));
	m_FollowTargetCK->addChild(m_FollowTargetText); 

	m_FightPlayerCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "FightPlayerCK", 0, &nisOpen);
	m_FightPlayerCK->CheckButton(nisOpen);
	m_FightPlayerCK->setPosition(ccp(m_StartPosX + 300, m_StartPosY - 27 * 2));
	Label* m_FightPlayerText = Label::createWithTTF("Chế độ đánh người", _language_FontPath, 15);
	m_FightPlayerText->setAnchorPoint(ccp(0, 0.5f));
	m_FightPlayerText->enableOutline(Color4B::BLACK,1);
	m_FightPlayerText->setPosition(ccp(40,m_FightPlayerCK->getContentSize().height/2));
	m_FightPlayerCK->addChild(m_FightPlayerText); 

    nAutoNeiGua.GetString("FFFF", "SelfPK", str, nSprName, sizeof(nSprName));
    std::string tittle_SelfPK = "";
    if(comboBox_SelfPK_List.size() > 0) 
	{
        tittle_SelfPK = comboBox_SelfPK_List[1];//danh tra
		selected_SelfPK = comboBox_SelfPK_List[1];
    }
    if(nSprName[0] != '\0') {
        tittle_SelfPK = nSprName;
        selected_SelfPK = nSprName;
    }
    this->AddComboBox(_PageLayer_2, comboBox_SelfPK_List, 100, 32, m_StartPosX + 460, m_StartPosY - 27 * 2, tittle_SelfPK, "selfpk");

	m_FightNpcCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "FightNpcCK", 1, &nisOpen);
	m_FightNpcCK->CheckButton(nisOpen);
	m_FightNpcCK->setTag(BOX_TAG_ART);
	m_FightNpcCK->setPosition(ccp(m_StartPosX + 300, m_StartPosY - 30 * 3));
	Label* m_FightNpcText = Label::createWithTTF("Đánh quái", _language_FontPath, 15);
	m_FightNpcText->setAnchorPoint(ccp(0, 0.5f));
	m_FightNpcText->enableOutline(Color4B::BLACK,1);
	m_FightNpcText->setPosition(ccp(40,m_FightNpcCK->getContentSize().height/2));
	m_FightNpcCK->addChild(m_FightNpcText);

	m_OverTargetCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "OverTargetCK", 0, &nisOpen);
	m_OverTargetCK->CheckButton(nisOpen); 
	m_OverTargetCK->setTag(BOX_TAG_MIAOSHA);
	m_OverTargetCK->setPosition(ccp(m_StartPosX, m_StartPosY - 30 * 3));
	Label* m_OverTargetText = Label::createWithTTF("Bỏ qua tất cả Boss", _language_FontPath, 15);
	m_OverTargetText->setAnchorPoint(ccp(0, 0.5f));
	m_OverTargetText->enableOutline(Color4B::BLACK,1);
	m_OverTargetText->setPosition(ccp(40,m_OverTargetCK->getContentSize().height/2));
	m_OverTargetCK->addChild(m_OverTargetText);

	Label* m_AutoNguaText = Label::createWithTTF("Khi di chuyển", _language_FontPath, 15);
	m_AutoNguaText->setAnchorPoint(ccp(0, 0));
	m_AutoNguaText->enableOutline(Color4B::BLACK,1);
	m_AutoNguaText->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 32 * 4));
	_PageLayer_2->addChild(m_AutoNguaText);	
    nAutoNeiGua.GetString("FFFF", "HorseAuto", str, nSprName, sizeof(nSprName));
    std::string tittle_horseauto1 = "";
    if(comboBox_Horse_List.size() > 0) {
        tittle_horseauto1 = comboBox_Horse_List[0];//tự dộng len xuống ngựa
		selected_HorseAuto1 = comboBox_Horse_List[0];
    }
    if(nSprName[0] != '\0') {
        tittle_horseauto1 = nSprName;
        selected_HorseAuto1 = nSprName;
    }
    this->AddComboBox(_PageLayer_2, comboBox_Horse_List, 150, 32, m_StartPosX + 95, m_StartPosY - 30 * 4, tittle_horseauto1, "horseauto1");



	//Thiet lap ky nag va ho tro
	Label* m_KyNangGuide = Label::createWithTTF("Thiết lập kỹ năng", _language_FontPath, 15);
	m_KyNangGuide->setAnchorPoint(ccp(0, 0.5));
	m_KyNangGuide->setColor(Color3B::YELLOW);
	m_KyNangGuide->enableOutline(Color4B::BLACK,1);
	m_KyNangGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 30 * 5));
	_PageLayer_2->addChild(m_KyNangGuide);

	m_NMBuffCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "NMBuffCK", 0, &nisOpen);
	m_NMBuffCK->CheckButton(nisOpen); 
	m_NMBuffCK->setPosition(ccp(m_StartPosX, m_StartPosY - 30 * 6));
	Label* m_NMBuffText = Label::createWithTTF("Nga My Buff khi sinh lực <          %", _language_FontPath, 15);
	m_NMBuffText->setAnchorPoint(ccp(0, 0.5f));
	m_NMBuffText->enableOutline(Color4B::BLACK,1);
	m_NMBuffText->setPosition(ccp(40,m_NMBuffCK->getContentSize().height/2));
	m_NMBuffCK->addChild(m_NMBuffText);

	pBg = Scale9Sprite::create("ui/editbg.png");
	m_NMBuffEdit = EditBox::create(CCSize(30, 26), pBg);
	if (m_NMBuffEdit)
	{
		m_NMBuffEdit->setPlaceHolder("00");
		m_NMBuffEdit->setFontName(UI_AUTO_FONT);
		m_NMBuffEdit->setFontColor(Color3B::YELLOW);
		m_NMBuffEdit->setFontSize(page_2_fontSize);
		m_NMBuffEdit->setMaxLength(2);
		m_NMBuffEdit->setPosition(ccp(m_NMBuffCK->getPositionX() + m_NMBuffText->getContentSize().width - 5, m_NMBuffCK->getPositionY()));
		m_NMBuffEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_2->addChild(m_NMBuffEdit);
		nAutoNeiGua.GetString("BBBB", "NMBuffEdit", "50", nSprName, sizeof(nSprName));
		m_NMBuffEdit->setText(nSprName);
	}
	//Kỹ năng nga my buff nhom
	m_NMBuffToDoiCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "NMBuffToDoiCK", 0, &nisOpen);
	m_NMBuffToDoiCK->CheckButton(nisOpen); 
	m_NMBuffToDoiCK->setPosition(ccp(m_NMBuffCK->getPositionX() + 300, m_NMBuffCK->getPositionY()));
	Label* m_NMBuffToDoiText = Label::createWithTTF("Buff tổ đội", _language_FontPath, 15);
	m_NMBuffToDoiText->setAnchorPoint(ccp(0, 0.5f));
	m_NMBuffToDoiText->enableOutline(Color4B::BLACK,1);
	m_NMBuffToDoiText->setPosition(ccp(40,m_NMBuffToDoiCK->getContentSize().height/2));
	m_NMBuffToDoiCK->addChild(m_NMBuffToDoiText);




	m_ChatTheGioiCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "ChatTheGioiCK", 0, &nisOpen);
	m_ChatTheGioiCK->CheckButton(nisOpen); 
	m_ChatTheGioiCK->setTag(BOX_TAG_CHAT_THEGIOI);
	m_ChatTheGioiCK->setPosition(ccp(m_StartPosX, m_StartPosY - 31.5 * 10));
	Label* m_ChatTheGioiText = Label::createWithTTF("Chát thế giới", _language_FontPath, 15);
	m_ChatTheGioiText->setAnchorPoint(ccp(0, 0.5f));
	m_ChatTheGioiText->enableOutline(Color4B::BLACK,1);
	m_ChatTheGioiText->setPosition(ccp(40,m_ChatTheGioiCK->getContentSize().height/2));
	m_ChatTheGioiCK->addChild(m_ChatTheGioiText);

	m_ChatPhuCanCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("BBBB", "ChatPhuCanCK", 0, &nisOpen);
	m_ChatPhuCanCK->CheckButton(nisOpen); 
	m_ChatPhuCanCK->setTag(BOX_TAG_CHAT_PHUCAN);
	m_ChatPhuCanCK->setPosition(ccp(m_ChatTheGioiCK->getPositionX() + 150, m_ChatTheGioiCK->getPositionY()));
	Label* m_ChatPhuCanText = Label::createWithTTF("Chát phụ cận", _language_FontPath, 15);
	m_ChatPhuCanText->setAnchorPoint(ccp(0, 0.5f));
	m_ChatPhuCanText->enableOutline(Color4B::BLACK,1);
	m_ChatPhuCanText->setPosition(ccp(40,m_ChatPhuCanCK->getContentSize().height/2));
	m_ChatPhuCanCK->addChild(m_ChatPhuCanText);


	Label* m_ChatNhamText = Label::createWithTTF("Chát nhảm          phút/lần", _language_FontPath, 15);
	m_ChatNhamText->setAnchorPoint(ccp(0, 0.5));
	m_ChatNhamText->setColor(Color3B::WHITE);
	m_ChatNhamText->enableOutline(Color4B::BLACK,1);
	m_ChatNhamText->setPosition(ccp(m_StartPosX, m_StartPosY - 31.5 * 11));
	_PageLayer_2->addChild(m_ChatNhamText);
	
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_ChatNhamSoPhutEdit = EditBox::create(CCSize(30, 26), pBg);
	if (m_ChatNhamSoPhutEdit)
	{
		m_ChatNhamSoPhutEdit->setPlaceHolder("3");
		m_ChatNhamSoPhutEdit->setFontName(UI_AUTO_FONT);
		m_ChatNhamSoPhutEdit->setFontColor(Color3B::YELLOW);
		m_ChatNhamSoPhutEdit->setFontSize(page_2_fontSize);
		m_ChatNhamSoPhutEdit->setMaxLength(2);
		m_ChatNhamSoPhutEdit->setPosition(ccp(m_ChatNhamText->getPositionX() + 90, m_ChatNhamText->getPositionY()));
		m_ChatNhamSoPhutEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_2->addChild(m_ChatNhamSoPhutEdit);
		nAutoNeiGua.GetString("BBBB", "ChatNhamSoPhutEdit", "3", nSprName, sizeof(nSprName));
		m_ChatNhamSoPhutEdit->setText(nSprName);
	}
	
    //loi rao ban
	gBg = Scale9Sprite::create("ui/editbg.png");
	m_ChatNhamEdit = EditBox::create(CCSize(400, 26), gBg);
	if (m_ChatNhamEdit)
	{
		char tempMess[512] = { 0 };
		nAutoNeiGua.GetString("EEEE", "ChatNhamEdit", "Chào mừng bạn đến với VLTK (:99)(:99)", tempMess, sizeof(tempMess));
		t_sprintf(tempMess, tempMess,  translateUTF8ToTCVN3(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name).c_str());
		m_ChatNhamEdit->setPlaceHolder("Vui lòng nhập lời rao");
		m_ChatNhamEdit->setFont(UI_AUTO_FONT, page_2_fontSize);
		m_ChatNhamEdit->setFontColor(Color3B::YELLOW);
		m_ChatNhamEdit->setMaxLength(128);
		m_ChatNhamEdit->setText(tempMess);
		m_ChatNhamEdit->setPosition(ccp(m_ChatNhamText->getPositionX() + 380, m_ChatNhamText->getPositionY()));
		m_ChatNhamEdit->setInputMode(EditBox::InputMode::ANY);
		_PageLayer_2->addChild(m_ChatNhamEdit);
	}

	Label* m_KyNangHoTroText = Label::createWithTTF("Thiết lập kỹ năng hỗ trợ", _language_FontPath, page_2_fontSize);
	m_KyNangHoTroText->setAnchorPoint(ccp(0, 0.5));
	m_KyNangHoTroText->setColor(Color3B::YELLOW);
	m_KyNangHoTroText->enableOutline(Color4B::BLACK,1);
	m_KyNangHoTroText->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 30 * 7));
	_PageLayer_2->addChild(m_KyNangHoTroText);


	
	//comboBox_SelMagic_List.clear();
//	char szKeyName[10];
//    sprintf(szKeyName, "SelMagic%d", 1);
//	nAutoNeiGua.GetInteger("BBBB", szKeyName, 0, &m_nSelMagic[1]);
	
	//int _nSkillId = Player[CLIENT_PLAYER_INDEX].GetLeftSkill()
	//int _nSkillId = g_pCoreShell->GetNextSkill(2,i);
/*	
	memset(m_Skills,0,sizeof(KUiSkillData) * SKILLTREE_MAX_SKILL_COUNT);
	int _nSkillCount = g_pCoreShell->GetGameData(GDI_RIGHT_ENABLE_SKILLS, (unsigned int)m_Skills, 0); 
	comboBox_SelMagic_List.push_back("Không thiết lập");
	
	for (int i=0;i < _nSkillCount; i++)
	{
		if  (m_Skills[i].uId <= 0 || m_Skills[i].uId >= MAX_SKILL) continue;
		ISkill *pSkill = g_SkillManager.GetSkill(m_Skills[i].uId,1);
		if  (pSkill->GetSkillStyle() == SKILL_SS_Melee || pSkill->GetSkillStyle() == SKILL_SS_Missles || pSkill->IsAura()) continue;
			
		if (pSkill)
		{
			//CCLOG("AUTO PLAY: Name", translate(pSkill->GetSkillName()).c_str());
			m_nSelMagic[i].nIdSkill = m_Skills[i].uId;
			//m_nSupportSkills[1] = m_Skills[i].uId;
			
			char nIconName[128];
			ZeroMemory(nIconName,sizeof(nIconName));
		    t_sprintf(nIconName,pSkill->getIconPath().c_str());
			
			strcpy(m_nSelMagic[i].szSkillName, translate(pSkill->GetSkillName()).c_str());
		}
	}
*/




    // --- Ví dụ khởi tạo danh sách skill ---
    // Ở thực tế, _nSkillCount và m_Skills sẽ được gán theo logic game của bạn
    // ------------------------------------------------
	CCTexture2D* normal_text = NULL;
	CCTexture2D* select_text = NULL;
	normal_text = CCTextureCache::sharedTextureCache()->addImage("ui/at/icon_sk_ty_ap.png");
	select_text = CCTextureCache::sharedTextureCache()->addImage("ui/at/icon_sk_ty_ap.png");

	// Tạo MenuItemSprite với callback khi nhấn
	m_skillButton[0] = MenuItemSprite::create(CCSprite::createWithTexture(normal_text), CCSprite::createWithTexture(select_text), CC_CALLBACK_1(KuiAutoPlay::onButtonClicked, this));
	m_skillButton[0]->setPosition(Vec2(m_StartPosX + 50, m_StartPosY - 30 * 8));
	m_skillButton[0]->setTag(0);
	m_skillButton[1] = MenuItemSprite::create(CCSprite::createWithTexture(normal_text), CCSprite::createWithTexture(select_text), CC_CALLBACK_1(KuiAutoPlay::onButtonClicked, this));
	m_skillButton[1]->setPosition(Vec2(m_StartPosX + 200, m_StartPosY - 30 * 8));
	m_skillButton[1]->setTag(1);
	m_skillButton[2] = MenuItemSprite::create(CCSprite::createWithTexture(normal_text), CCSprite::createWithTexture(select_text), CC_CALLBACK_1(KuiAutoPlay::onButtonClicked, this));
	m_skillButton[2]->setPosition(Vec2(m_StartPosX + 350, m_StartPosY - 30 * 8));
	m_skillButton[2]->setTag(2);


	m_skillButtonText[0] = Label::createWithTTF("Không thiết lập", _language_FontPath, page_2_fontSize);
	m_skillButtonText[0]->setAnchorPoint(ccp(0.5, 1));
	m_skillButtonText[0]->setPosition(Vec2(m_skillButton[0]->getContentSize().width/2, m_skillButton[0]->getContentSize().width/2 - 20));
	m_skillButtonText[0]->setColor(Color3B::GREEN);
	m_skillButtonText[0]->enableOutline(Color4B::BLACK,1);
	m_skillButton[0]->addChild(m_skillButtonText[0]);
		
	m_skillButtonText[1] = Label::createWithTTF("Không thiết lập", _language_FontPath, page_2_fontSize);
	m_skillButtonText[1]->setAnchorPoint(ccp(0.5, 1));
	m_skillButtonText[1]->setPosition(Vec2(m_skillButton[1]->getContentSize().width/2, m_skillButton[1]->getContentSize().width/2 - 20));
	m_skillButtonText[1]->setColor(Color3B::GREEN);
	m_skillButtonText[1]->enableOutline(Color4B::BLACK,1);
	m_skillButton[1]->addChild(m_skillButtonText[1]);
		
	m_skillButtonText[2] = Label::createWithTTF("Không thiết lập", _language_FontPath, page_2_fontSize);
	m_skillButtonText[2]->setAnchorPoint(ccp(0.5, 1));
	m_skillButtonText[2]->setPosition(Vec2(m_skillButton[2]->getContentSize().width/2, m_skillButton[2]->getContentSize().width/2 - 20));
	m_skillButtonText[2]->setColor(Color3B::GREEN);
	m_skillButtonText[2]->enableOutline(Color4B::BLACK,1);
	m_skillButton[2]->addChild(m_skillButtonText[2]);
 

	// Tạo Menu chứa MenuItemSprite
	Menu* menu = Menu::create(m_skillButton[0], m_skillButton[1], m_skillButton[2], NULL);
	menu->setPosition(CCPointZero);
	_PageLayer_2->addChild(menu);


    // Giả sử ParentNode_ItemEx đã được tạo và thêm vào layer chính
    ParentNode_ItemEx = Node::create();
    ParentNode_ItemEx->setContentSize(Director::getInstance()->getVisibleSize());
	ParentNode_ItemEx->setPosition(CCPointZero);
    _PageLayer_2->addChild(ParentNode_ItemEx);



	char szKeyName[10];
	for (int i = 0; i < MAX_AUTO_STATESKILL; i++)
	{
		sprintf(szKeyName, "SelMagic%d", i);
		nAutoNeiGua.GetInteger("SelMagic", szKeyName, 0, &m_nSupportSkills[i]);
		if (i >= 0 && i <= 2)
		{
			ISkill* pSkill = g_SkillManager.GetSkill(m_nSupportSkills[i], 1);
			if (pSkill)
			{
				
                char nSprName[128] = {0};
                int textureWidth = 0, textureHeight = 0, nFrams = 0;
                Texture2D* bgCur = NULL;
                SPRFRAMSINFO nSprInfo;
                ZeroMemory(&nSprInfo, sizeof(nSprInfo));
                
                // Lấy tên icon từ đường dẫn của skill
                t_sprintf(nSprName, "%s", pSkill->getIconPath().c_str());
                g_StrLower(nSprName);
                
                // Tìm ảnh icon từ hệ thống inidata
				if (m_nSupportSkills[i] == 1 || m_nSupportSkills[i] == 2 || m_nSupportSkills[i] == 3 || m_nSupportSkills[i] == 53)
					bgCur = CCTextureCache::sharedTextureCache()->addImage("ui/at/icon_sk_ty_ap.png");
				else
					bgCur = _getinidata.findinidata_one(nSprName, 0, &textureWidth, &textureHeight, &nFrams, &nSprInfo);
               
                // Nếu tìm thấy texture, tạo SpriteFrame và cập nhật lại hình ảnh cho targetButton
                if (bgCur)
                {
                    Rect rect = Rect(0, 0, bgCur->getContentSize().width, bgCur->getContentSize().height);
                    auto frame = SpriteFrame::createWithTexture(bgCur, rect);
                    
                    // Cập nhật renderer cho trạng thái normal
                    auto normalImage = m_skillButton[i]->getNormalImage();
                    if (normalImage)
                    {
                        auto spriteNormal = dynamic_cast<Sprite*>(normalImage);
                        if (spriteNormal)
                            spriteNormal->setSpriteFrame(frame);
                    }
				}
                   
				if (m_nSupportSkills[i] == 1 || m_nSupportSkills[i] == 2 || m_nSupportSkills[i] == 3 || m_nSupportSkills[i] == 53)
				{
					m_skillButtonText[i]->setString("Không thiết lập");
				}
				else
				{
					t_sprintf(nSprName, "%s", translate(pSkill->GetSkillName()).c_str());
					m_skillButtonText[i]->setString(nSprName);
				//CCLOG("AUTO PLAY: i: %d ID: %d",i, m_nSupportSkills[i]);
				}
			}
		}
	}



 	//menu Toggle
	CCMenu* Menu_Page_2 = CCMenu::create(m_FightNearCK, m_FollowTargetCK, m_FightPlayerCK, m_FightNpcCK, m_OverTargetCK, m_NMBuffCK, m_NMBuffToDoiCK, m_ChatTheGioiCK, m_ChatPhuCanCK, NULL);
	Menu_Page_2->setPosition(CCPointZero);  // Vị trí của menu được đặt là (0,0) để vị trí của các item được tính chính xác
	_PageLayer_2->addChild(Menu_Page_2, 2);
	//menu Toggle
 

	_PageLayer_2->setVisible(false);


	//*****************************************************************************************************
	//*************************************************Trang 3*********************************************
	//*****************************************************************************************************
	_PageLayer_3 = Layer::create();
	_PageLayer_3->setVisible(false);
	ParentNode_Team->addChild(_PageLayer_3);

	int page_3_fontSize = 15;
	//int page_3_lineRange = 33;
    //tab buff nhat do

	//********************************************* MUC DUNG THUOC ***************************************
	Label* m_PickGuide = Label::createWithTTF("Thiết lập tương tác vật thể", _language_FontPath, 15);
	m_PickGuide->setAnchorPoint(ccp(0, 0));
	m_PickGuide->setColor(Color3B::YELLOW);
	m_PickGuide->enableOutline(Color4B::BLACK,1);
	m_PickGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY));
	_PageLayer_3->addChild(m_PickGuide);	

	m_AutoPickUpCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "AutoPickUpCK", 0, &nisOpen);
	m_AutoPickUpCK->CheckButton(nisOpen);
	m_AutoPickUpCK->setPosition(ccp(m_StartPosX, m_StartPosY - 20));
	Label* m_AutoPickUpText = Label::createWithTTF("Tự nhặt đồ", _language_FontPath, 15);
	m_AutoPickUpText->setAnchorPoint(ccp(0, 0.5f));
	m_AutoPickUpText->enableOutline(Color4B::BLACK,1);
	m_AutoPickUpText->setPosition(ccp(40,m_AutoPickUpCK->getContentSize().height/2));
	m_AutoPickUpCK->addChild(m_AutoPickUpText);

	m_KhongNhatTBCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "KhongNhatTBCK", 0, &nisOpen);
	m_KhongNhatTBCK->CheckButton(nisOpen);
	m_KhongNhatTBCK->setPosition(ccp(m_StartPosX + 140, m_StartPosY - 20));
	Label* m_KhongNhatTBText = Label::createWithTTF("Không nhặt trang bị", _language_FontPath, 15);
	m_KhongNhatTBText->setAnchorPoint(ccp(0, 0.5f));
	m_KhongNhatTBText->enableOutline(Color4B::BLACK,1);
	m_KhongNhatTBText->setPosition(ccp(40,m_KhongNhatTBCK->getContentSize().height/2));
	m_KhongNhatTBCK->addChild(m_KhongNhatTBText);

	Label* m_PhamViNhatText = Label::createWithTTF("Phạm vi", _language_FontPath, 15);
	m_PhamViNhatText->setAnchorPoint(ccp(0, 0.5f));
	m_PhamViNhatText->enableOutline(Color4B::BLACK,1);
	m_PhamViNhatText->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 27 * 2));
	_PageLayer_3->addChild(m_PhamViNhatText);

	pBg = Scale9Sprite::create("ui/editbg.png");
	m_PickUpRangeEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_PickUpRangeEdit)
	{
		m_PickUpRangeEdit->setPlaceHolder("800");
		m_PickUpRangeEdit->setFontName(UI_AUTO_FONT);
		m_PickUpRangeEdit->setFontColor(Color3B::YELLOW);
		m_PickUpRangeEdit->setFontSize(page_3_fontSize);
		m_PickUpRangeEdit->setMaxLength(3);
		m_PickUpRangeEdit->setPosition(ccp(m_StartPosX + 85, m_StartPosY - 27 * 2));
		m_PickUpRangeEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_3->addChild(m_PickUpRangeEdit);
		nAutoNeiGua.GetString("CCCC", "PickUpRange", "800", nSprName, sizeof(nSprName));
		m_PickUpRangeEdit->setText(nSprName);
	}

	m_KhongBoSotCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "KhongBoSotCK", 0, &nisOpen);
	m_KhongBoSotCK->CheckButton(nisOpen);
	m_KhongBoSotCK->setPosition(ccp(m_StartPosX + 150, m_StartPosY - 27 * 2));
	Label* m_KhongBoSotText = Label::createWithTTF("Không bỏ sót", _language_FontPath, 15);
	m_KhongBoSotText->setAnchorPoint(ccp(0, 0.5f));
	m_KhongBoSotText->enableOutline(Color4B::BLACK,1);
	m_KhongBoSotText->setPosition(ccp(40,m_KhongBoSotCK->getContentSize().height/2));
	m_KhongBoSotCK->addChild(m_KhongBoSotText);

	//thiet lap nhat do guide
	Label* m_NhatOtherGuide = Label::createWithTTF("Thiết lập nhặt khác", _language_FontPath, 15);
	m_NhatOtherGuide->setAnchorPoint(ccp(0, 0.5f));
	m_NhatOtherGuide->setColor(Color3B::YELLOW);
	m_NhatOtherGuide->enableOutline(Color4B::BLACK,1);
	m_NhatOtherGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 26 * 3));
	_PageLayer_3->addChild(m_NhatOtherGuide);

	m_TrongThanhCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "TrongThanhCK", 0, &nisOpen);
	m_TrongThanhCK->CheckButton(nisOpen);
	m_TrongThanhCK->setPosition(ccp(m_StartPosX, m_StartPosY - 27 * 4));
	Label* m_TrongThanhText = Label::createWithTTF("Nhặt trong thành", _language_FontPath, 15);
	m_TrongThanhText->setAnchorPoint(ccp(0, 0.5f));
	m_TrongThanhText->enableOutline(Color4B::BLACK,1);
	m_TrongThanhText->setPosition(ccp(40,m_TrongThanhCK->getContentSize().height/2));
	m_TrongThanhCK->addChild(m_TrongThanhText);

	m_TienDacPhamCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "TienDacPhamCK", 1, &nisOpen);
	m_TienDacPhamCK->CheckButton(nisOpen);
	m_TienDacPhamCK->setPosition(ccp(m_StartPosX + 170, m_StartPosY - 27 * 4));
	Label* m_TienDacPhamText = Label::createWithTTF("Tiền & Nhiệm vụ", _language_FontPath, 15);
	m_TienDacPhamText->setAnchorPoint(ccp(0, 0.5f));
	m_TienDacPhamText->enableOutline(Color4B::BLACK,1);
	m_TienDacPhamText->setPosition(ccp(40,m_TienDacPhamCK->getContentSize().height/2));
	m_TienDacPhamCK->addChild(m_TienDacPhamText);

	//thiet lap nhat do guide
	Label* m_ThietLapLocGuide = Label::createWithTTF("Thiết lập lọc đồ", _language_FontPath, 15);
	m_ThietLapLocGuide->setAnchorPoint(ccp(0, 0.5f));
	m_ThietLapLocGuide->setColor(Color3B::YELLOW);
	m_ThietLapLocGuide->enableOutline(Color4B::BLACK,1);
	m_ThietLapLocGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 27 * 5));
	_PageLayer_3->addChild(m_ThietLapLocGuide);

	m_LocTrangBiCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "LocTrangBiCK", 0, &nisOpen);
	m_LocTrangBiCK->CheckButton(nisOpen);
	m_LocTrangBiCK->setPosition(ccp(m_StartPosX, m_StartPosY - 27 * 6));
	Label* m_LocTrangBiText = Label::createWithTTF("Lọc trang bị(Theo thuộc tính theo bảng bên phải)", _language_FontPath2, 15);
	m_LocTrangBiText->setAnchorPoint(ccp(0, 0.5f));
	m_LocTrangBiText->enableOutline(Color4B::BLACK,1);
	m_LocTrangBiText->setPosition(ccp(40,m_LocTrangBiCK->getContentSize().height/2));
	m_LocTrangBiCK->addChild(m_LocTrangBiText);

	m_GiuTBGiaCaoCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "GiuTBGiaCaoCK", 0, &nisOpen);
	m_GiuTBGiaCaoCK->CheckButton(nisOpen);
	m_GiuTBGiaCaoCK->setPosition(ccp(m_StartPosX, m_StartPosY - 28 * 7));
	Label* m_GiuTBGiaCaoText = Label::createWithTTF("Giữ trang bị giá cao(lượng)> ", _language_FontPath2, 15);
	m_GiuTBGiaCaoText->setAnchorPoint(ccp(0, 0.5f));
	m_GiuTBGiaCaoText->enableOutline(Color4B::BLACK,1);
	m_GiuTBGiaCaoText->setPosition(ccp(40,m_GiuTBGiaCaoCK->getContentSize().height/2));
	m_GiuTBGiaCaoCK->addChild(m_GiuTBGiaCaoText);

	pBg = Scale9Sprite::create("ui/editbg.png");
	m_GiuTBGiaCaoEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_GiuTBGiaCaoEdit)
	{
		m_GiuTBGiaCaoEdit->setPlaceHolder("00");
		m_GiuTBGiaCaoEdit->setFontName(UI_AUTO_FONT);
		m_GiuTBGiaCaoEdit->setFontColor(Color3B::YELLOW);
		m_GiuTBGiaCaoEdit->setFontSize(page_3_fontSize);
		m_GiuTBGiaCaoEdit->setMaxLength(5);
		m_GiuTBGiaCaoEdit->setPosition(ccp(m_StartPosX + 230, m_StartPosY - 28 * 7));
		m_GiuTBGiaCaoEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_3->addChild(m_GiuTBGiaCaoEdit);
		nAutoNeiGua.GetString("CCCC", "GiuTBGiaCaoEdit", "0", nSprName, sizeof(nSprName));
		m_GiuTBGiaCaoEdit->setText(nSprName);
	}

	m_GiuDayChuyenNgocBoiCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "GiuDayChuyenNgocBoiCK", 0, &nisOpen);
	m_GiuDayChuyenNgocBoiCK->CheckButton(nisOpen);
	m_GiuDayChuyenNgocBoiCK->setPosition(ccp(m_StartPosX, m_StartPosY - 29 * 8));
	Label* m_GiuDayChuyenNgocBoiText = Label::createWithTTF("Giữ nhẫn dây chuyền,ngọc bội >=               Dòng", _language_FontPath2, 15);
	m_GiuDayChuyenNgocBoiText->setAnchorPoint(ccp(0, 0.5f));
	m_GiuDayChuyenNgocBoiText->enableOutline(Color4B::BLACK,1);
	m_GiuDayChuyenNgocBoiText->setPosition(ccp(40,m_GiuDayChuyenNgocBoiCK->getContentSize().height/2));
	m_GiuDayChuyenNgocBoiCK->addChild(m_GiuDayChuyenNgocBoiText);

	//day chuyen ngoc boi so dong 
    nAutoNeiGua.GetString("CCCC", "NumAttribute", "1", nSprName, sizeof(nSprName));
    std::string tittle_NumAttribute = "";
    if(comboBox_KeepNumAttribute_List.size() > 0) {
        tittle_NumAttribute = comboBox_KeepNumAttribute_List[0];
        selected_NumAttribute = comboBox_KeepNumAttribute_List[0];
    }
    if(nSprName[0] != '\0') {
        tittle_NumAttribute = nSprName;
        selected_NumAttribute = nSprName;
    }
    this->AddComboBox(_PageLayer_3, comboBox_KeepNumAttribute_List, 30, 30, m_StartPosX + 220, m_StartPosY - 29 * 8, tittle_NumAttribute, "NumAttribute");

	m_SapXepHanhTrangCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::touchValueToggle), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("CCCC", "SapXepHanhTrangCK", 1, &nisOpen);
	m_SapXepHanhTrangCK->CheckButton(nisOpen);
	m_SapXepHanhTrangCK->setPosition(ccp(m_StartPosX, m_StartPosY - 30 * 9));
	Label* m_SapXepHanhTrangText = Label::createWithTTF("Sắp sếp hành trang", _language_FontPath2, 15);
	m_SapXepHanhTrangText->setAnchorPoint(ccp(0, 0.5f));
	m_SapXepHanhTrangText->enableOutline(Color4B::BLACK,1);
	m_SapXepHanhTrangText->setPosition(ccp(40,m_SapXepHanhTrangCK->getContentSize().height/2));
	m_SapXepHanhTrangCK->addChild(m_SapXepHanhTrangText);

 	//menu Toggle
	CCMenu* Menu_Page_3 = CCMenu::create(m_AutoPickUpCK, m_KhongNhatTBCK, m_TrongThanhCK, m_KhongBoSotCK,
	m_TienDacPhamCK, m_LocTrangBiCK, m_GiuTBGiaCaoCK, m_GiuDayChuyenNgocBoiCK, m_SapXepHanhTrangCK, NULL);
	Menu_Page_3->setPosition(CCPointZero);  // Vị trí của menu được đặt là (0,0) để vị trí của các item được tính chính xác
	_PageLayer_3->addChild(Menu_Page_3, 1);
	//menu Toggle

        /*listView = ListView::create();
        listView->setDirection(ui::ScrollView::Direction::VERTICAL);
        listView->setBounceEnabled(true);
		
		listView->setBackGroundImage("ui/editbg.png");
		listView->setBackGroundImageScale9Enabled(true);
		listView->setBackGroundColorOpacity(0);
		listView->setBackGroundImageOpacity(50);
	
        listView->setContentSize(Size(400, 300));
        listView->setAnchorPoint(Vec2(0.5, 0.5));
        listView->setPosition(Vec2(m_StartPosX + 500, visibleSize.height / 2));
        listView->setScrollBarEnabled(false);
        this->addChild(listView);
*/



	
		
		listView = ListView::create();
		listView->setDirection(SCROLLVIEW_DIR_VERTICAL);
		listView->setTouchEnabled(true);
		listView->setBounceEnabled(true);
		listView->setBackGroundImage("ui/selects/list_item.png");
		listView->setBackGroundImageScale9Enabled(true);
		//listView->setBackGroundColorOpacity(0);
		listView->setSize(CCSizeMake(300, 360));
		//listView->setInnerContainerSize(CCSizeMake(110, 110));
        listView->setPosition(Vec2(m_StartPosX + 320, m_AutoPickUpCK->getPositionY() - listView ->getContentSize().height));
		//listView->addEventListenerListView(this, listvieweventselector(KuiAutoPlay::selectedMainListItemEvent));
		listView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);
		//listView->jumpToBottom();
		_PageLayer_3->addChild(listView);

        auto setTitle_listView = ListView::create();
		setTitle_listView->setSize(CCSizeMake(300, 30));
		setTitle_listView->setBackGroundImage("ui/selects/list_item.png");
		setTitle_listView->setBackGroundImageScale9Enabled(true);
        setTitle_listView->setPosition(Vec2(listView->getPositionX(), listView->getPositionY() + listView ->getContentSize().height));  // Căn chỉnh trái
		setTitle_listView->setTouchEnabled(false);
        _PageLayer_3->addChild(setTitle_listView);

        auto setTitle_listView_Layout = Layout::create();
        setTitle_listView_Layout->setContentSize(Size(300, 30));
        setTitle_listView->pushBackCustomItem(setTitle_listView_Layout);
		
        auto label_listView = Text::create("Loại thuộc tính cần lọc", _language_FontPath, 15);
        label_listView->setPosition(Vec2(setTitle_listView->getContentSize().width/2 + 20, setTitle_listView->getContentSize().height/2));  // Căn chỉnh trái
		label_listView->setAnchorPoint(Vec2(1.0, 0.5));
        label_listView->setColor(Color3B::YELLOW);
		label_listView->enableOutline(Color4B::BLACK,1);
        setTitle_listView_Layout->addChild(label_listView);

        auto label_listView2 = Text::create("Giá trị >=", _language_FontPath, 15);
        label_listView2->setPosition(Vec2(setTitle_listView->getContentSize().width/2 + 70, setTitle_listView->getContentSize().height/2));  // Căn chỉnh trái
		label_listView2->setAnchorPoint(Vec2(0, 0.5));
        label_listView2->setColor(Color3B::YELLOW);
		label_listView2->enableOutline(Color4B::BLACK,1);
        setTitle_listView_Layout->addChild(label_listView2);
		

        // Danh sách vật phẩm
        //std::vector<std::string> itemNames = { "Kiếm", "Giáp", "Thuốc", "Cung", "Găng tay" };
 
		for (int i = 0; i < MAX_ITEM_NAME_AND_ATTRIB; i++)
		{
            // Tạo một Layout làm item
            auto item = Layout::create();
            item->setContentSize(Size(300, 30));
            
            // Hiển thị tên vật phẩm
            auto label = Text::create(nItemNameAttr[i].szAttribName, _language_FontPath, 15);
            label->setPosition(Vec2(20, 15));  // Căn chỉnh trái
			label->setAnchorPoint(Vec2(0, 0.5));
            label->setColor(Color3B::WHITE);
			label->enableOutline(Color4B::BLACK,1);
            item->addChild(label);

            // Tạo EditBox để nhập số lượng
            auto editBox = EditBox::create(Size(60, 26), Scale9Sprite::create("ui/editbg.png"));
            editBox->setPosition(Vec2(250, 15));  // Đặt bên phải
            editBox->setFontColor(Color3B::YELLOW);
			editBox->setAnchorPoint(Vec2(0.5, 0.5));
            editBox->setInputMode(EditBox::InputMode::NUMERIC);
            editBox->setPlaceHolder("0");
            editBox->setMaxLength(5);
			
			
			char szKeyName[10];
			sprintf(szKeyName, "Value%d", nItemNameAttr[i].nAttribType);  // Tạo key theo dạng "Value0", "Value1", ...
			int nValue = 0;                   // Biến tạm để lưu giá trị đọc được
			nAutoNeiGua.GetInteger("FilterMagic", szKeyName, 0, &nValue); // Đọc giá trị từ file .ini

			// Chuyển số nguyên nValue thành chuỗi để hiển thị lên EditBox
			char szValue[20];
			sprintf(szValue, "%d", nValue);
			editBox->setText(szValue);
			editBox->setTag(nItemNameAttr[i].nAttribType);  // Gán tag theo chỉ số mục
			
			//CCLOG("DEBUG NHAT DO LOAD OTP: %s  OTP: %d, szKeyName: %s, nValue: %d",nItemNameAttr[i].szAttribName, nItemNameAttr[i].nAttribType , szKeyName, nValue);
			
            item->addChild(editBox);
			
            // Lưu EditBox vào danh sách
            m_AttribValue.push_back(editBox);
			
            // Thêm item vào ListView
            listView->pushBackCustomItem(item);
        }

        /*// Nút lấy dữ liệu từ EditBox
        auto getDataButton = Button::create("ui/selects/btn_sel.png");
        getDataButton->setTitleText("Lấy dữ liệu");
        getDataButton->setPosition(Vec2(m_StartPosX + 500, 50));
        this->addChild(getDataButton);

        // Xử lý sự kiện khi bấm nút
        getDataButton->addClickEventListener([=](Ref* sender) {
			for (auto editBox : m_AttribValue) 
			{  // Duyệt danh sách EditBox
				std::string text = editBox->getText();
				int quantity = text.empty() ? 0 : std::atoi(text.c_str()); // Chuyển chuỗi sang số
				int attribTag = editBox->getTag(); // Lấy tag đã gán
				CCLOG("DEBUG NHAT DO LOAD OTP: Mục có tag %d - Số lượng: %d", attribTag, quantity);
            }
        });  */

 /*       // Tạo nút để thêm item vào ListView
        auto addButton = Button::create("ui/selects/btn_sel.png");
        addButton->setTitleText("Thêm");
        //addButton->setPosition(Vec2(m_StartPosX + 500, m_StartPosY - 29));
        listView->addChild(addButton);

        // Sự kiện nhấn nút "Thêm"
        /*addButton->addClickEventListener([=](Ref* sender) 
		{
            std::string text = editBox->getText();
            if (!text.empty()) {
                // Tạo item mới
                auto item = Layout::create();
                item->setContentSize(Size(300, 50));

                auto label = Text::create(text, "Arial", 24);
                label->setPosition(Vec2(150, 25));
                label->setColor(Color3B::BLACK);
                item->addChild(label);

                // Thêm item vào ListView
                listView->pushBackCustomItem(item);

                // Xóa nội dung EditBox
                editBox->setText("");
            }
        });
		*/





	//*****************************************************************************************************
	//*************************************************Trang 4*********************************************
	//*****************************************************************************************************
	_PageLayer_44 = Layer::create();
	_PageLayer_44->setVisible(false);
	ParentNode_Team->addChild(_PageLayer_44);

	int page_44_fontSize = 15;

	//********************************************* THIET LAP DI CHUYEN ***************************************
	Label* m_DCTanCongGuide = Label::createWithTTF("Thiết lập di chuyển tấn công", _language_FontPath, page_44_fontSize);
	m_DCTanCongGuide->setAnchorPoint(ccp(0, 0));
	m_DCTanCongGuide->setColor(Color3B::YELLOW);
	m_DCTanCongGuide->enableOutline(Color4B::BLACK,1);
	m_DCTanCongGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY));
	_PageLayer_44->addChild(m_DCTanCongGuide);
	
	
	m_DCNgauNhienCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "DCNgauNhienCK", 1, &nisOpen);
	m_DCNgauNhienCK->CheckButton(nisOpen);
	m_DCNgauNhienCK->setTag(BOX_TAG_DC_RANDOM);
	m_DCNgauNhienCK->setPosition(ccp(m_StartPosX, m_StartPosY - 20));
	Label* m_DCNgauNhienText = Label::createWithTTF("Đánh ngẫu nhiên(khi nào pk tay thì nên bật)", _language_FontPath, page_44_fontSize);
	m_DCNgauNhienText->setAnchorPoint(ccp(0, 0.5f));
	m_DCNgauNhienText->enableOutline(Color4B::BLACK,1);
	m_DCNgauNhienText->setPosition(ccp(40,m_DCNgauNhienCK->getContentSize().height/2));
	m_DCNgauNhienCK->addChild(m_DCNgauNhienText);

	m_DanhBanDoCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "DanhBanDoCK", 0, &nisOpen);
	m_DanhBanDoCK->CheckButton(nisOpen);
	m_DanhBanDoCK->setTag(BOX_TAG_DANHTHEO_BANDO);
	m_DanhBanDoCK->setPosition(ccp(m_StartPosX + 400, m_StartPosY - 20));
	Label* m_DanhBanDoText = Label::createWithTTF("Đánh theo bản đồ", _language_FontPath, page_44_fontSize);
	m_DanhBanDoText->setAnchorPoint(ccp(0, 0.5f));
	m_DanhBanDoText->enableOutline(Color4B::BLACK,1);
	m_DanhBanDoText->setPosition(ccp(40,m_DanhBanDoCK->getContentSize().height/2));
	m_DanhBanDoCK->addChild(m_DanhBanDoText);
	m_DanhBanDoCK->setVisible(false);

	m_QuanhDiemCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "QuanhDiemCK", 0, &nisOpen);
	m_QuanhDiemCK->CheckButton(nisOpen);
	m_QuanhDiemCK->setTag(BOX_TAG_QUANH_DIEM);
	m_QuanhDiemCK->setPosition(ccp(m_StartPosX, m_StartPosY - 27 * 2));
	Label* m_QuanhDiemText = Label::createWithTTF("Đánh quanh điểm", _language_FontPath, page_44_fontSize);
	m_QuanhDiemText->setAnchorPoint(ccp(0, 0.5f));
	m_QuanhDiemText->enableOutline(Color4B::BLACK,1);
	m_QuanhDiemText->setPosition(ccp(40,m_QuanhDiemCK->getContentSize().height/2));
	m_QuanhDiemCK->addChild(m_QuanhDiemText);

	pBg = Scale9Sprite::create("ui/textbg_1.png");
	m_QuanhDiemToaDoEdit = EditBox::create(CCSize(300, 25), pBg);
	if (m_QuanhDiemToaDoEdit)
	{
		m_QuanhDiemToaDoEdit->setPlaceHolder("X/Y - Tên Map");
		m_QuanhDiemToaDoEdit->setFontName(UI_AUTO_FONT);
		m_QuanhDiemToaDoEdit->setFontColor(Color3B::WHITE);
		m_QuanhDiemToaDoEdit->setFontSize(page_3_fontSize);
		m_QuanhDiemToaDoEdit->setMaxLength(2);
		m_QuanhDiemToaDoEdit->setPosition(ccp(m_StartPosX + 350, m_StartPosY - 27 * 2));
		m_QuanhDiemToaDoEdit->setInputMode(EditBox::InputMode::ANY);
		// Căn giữa chữ trong EditBox
		m_QuanhDiemToaDoEdit->setTextHorizontalAlignment(cocos2d::TextHAlignment::CENTER);
		m_QuanhDiemToaDoEdit->setTouchEnabled(false);
		_PageLayer_44->addChild(m_QuanhDiemToaDoEdit);
		nAutoNeiGua.GetString("Other", "QuanhDiemToaDoEdit", "X/Y - Tên Map", nSprName, sizeof(nSprName));
		
		char nNameMap[128] = {0};
		nAutoNeiGua.GetInteger("Other", "QuanhDiemMap", 0, &nisOpen);
		if (nisOpen > 0)
		{
			nAutoNeiGua.GetInteger("Other", "QuanhDiemMap", 0, &m_QuanhDiemMap);
			nAutoNeiGua.GetInteger("Other", "QuanhDiemX", 0, &m_QuanhDiemX);
			nAutoNeiGua.GetInteger("Other", "QuanhDiemY", 0, &m_QuanhDiemY);
			nAutoNeiGua.GetString("Other",  "QuanhDiemName", "NameMap", nNameMap, sizeof(nNameMap));
			
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginMap=m_QuanhDiemMap;
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginX=m_QuanhDiemX;	
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginY=m_QuanhDiemY;
			m_QuanhDiemName = nNameMap;
			t_sprintf(nSprName, "%d/%d  [%s]", m_QuanhDiemX / 256, m_QuanhDiemY / 512, translate(nNameMap).c_str());
			CCLOG("DEBUG AUTOPLAY: CREATE %d %d %d ",m_QuanhDiemMap,m_QuanhDiemX,m_QuanhDiemY);
		}

		m_QuanhDiemToaDoEdit->setText(nSprName);
	}

	


	//phan pham vi
	Label* m_PhamViMapText = Label::createWithTTF("Phạm vi", _language_FontPath, page_44_fontSize);
	m_PhamViMapText->setAnchorPoint(ccp(0, 0.5f));
	m_PhamViMapText->enableOutline(Color4B::BLACK,1);
	m_PhamViMapText->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 29 * 3));
	_PageLayer_44->addChild(m_PhamViMapText);
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_PhamViMapEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_PhamViMapEdit)
	{
		m_PhamViMapEdit->setPlaceHolder("800");
		m_PhamViMapEdit->setFontName(UI_AUTO_FONT);
		m_PhamViMapEdit->setFontColor(Color3B::YELLOW);
		m_PhamViMapEdit->setFontSize(page_2_fontSize);
		m_PhamViMapEdit->setMaxLength(6);
		m_PhamViMapEdit->setPosition(ccp(m_StartPosX + 100, m_StartPosY - 29 * 3));
		m_PhamViMapEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_44->addChild(m_PhamViMapEdit);
		nAutoNeiGua.GetString("Other", "PhamViMapEdit", "800", nSprName, sizeof(nSprName));
		m_PhamViMapEdit->setText(nSprName);
	}

	m_DanhQuaiTrenDuongCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "DanhQuaiTrenDuongCK", 0, &nisOpen);
	m_DanhQuaiTrenDuongCK->CheckButton(nisOpen);
	m_DanhQuaiTrenDuongCK->setPosition(ccp(m_StartPosX, m_StartPosY - 30 * 4));
	Label* m_DanhQuaiTrenDuongText = Label::createWithTTF("Đánh Quái trên đường đi", _language_FontPath, page_44_fontSize);
	m_DanhQuaiTrenDuongText->setAnchorPoint(ccp(0, 0.5f));
	m_DanhQuaiTrenDuongText->enableOutline(Color4B::BLACK,1);
	m_DanhQuaiTrenDuongText->setPosition(ccp(40,m_DanhQuaiTrenDuongCK->getContentSize().height/2));
	m_DanhQuaiTrenDuongCK->addChild(m_DanhQuaiTrenDuongText);
	m_DanhQuaiTrenDuongCK->setVisible(false);	
	
	m_QuayQuaiCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "QuayQuaiCK", 0, &nisOpen);
	m_QuayQuaiCK->CheckButton(nisOpen);
	m_QuayQuaiCK->setPosition(ccp(m_StartPosX, m_StartPosY - 31 * 5));
	Label* m_QuayQuaiText = Label::createWithTTF("Quây quái", _language_FontPath, page_44_fontSize);
	m_QuayQuaiText->setAnchorPoint(ccp(0, 0.5f));
	m_QuayQuaiText->enableOutline(Color4B::BLACK,1);
	m_QuayQuaiText->setPosition(ccp(40,m_QuayQuaiCK->getContentSize().height/2));
	m_QuayQuaiCK->addChild(m_QuayQuaiText);
	m_QuayQuaiCK->setVisible(false);
	
	m_DanhTheoToaDoCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "DanhTheoToaDoCK", 0, &nisOpen);
	m_DanhTheoToaDoCK->CheckButton(nisOpen);
	m_DanhTheoToaDoCK->setTag(BOX_TAG_DANHTHEO_TOADO);
	m_DanhTheoToaDoCK->setPosition(ccp(m_StartPosX + 210, m_StartPosY - 29 * 3));
	Label* m_DanhTheoToaDoText = Label::createWithTTF("Đánh theo danh sách tọa độ", _language_FontPath, page_44_fontSize);
	m_DanhTheoToaDoText->setAnchorPoint(ccp(0, 0.5f));
	m_DanhTheoToaDoText->enableOutline(Color4B::BLACK,1);
	m_DanhTheoToaDoText->setPosition(ccp(40,m_DanhTheoToaDoCK->getContentSize().height/2));
	m_DanhTheoToaDoCK->addChild(m_DanhTheoToaDoText);
	m_DanhTheoToaDoCK->setVisible(false);	
	
/*	
	//Patch toa do
	m_PathListView = ListView::create();
	m_PathListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	m_PathListView->setTouchEnabled(true);
	m_PathListView->setBounceEnabled(true);
	m_PathListView->setBackGroundImage("ui/selects/list_item.png");
	m_PathListView->setBackGroundImageScale9Enabled(true);
	m_PathListView->setSize(CCSizeMake(300, 100));
    m_PathListView->setPosition(Vec2(m_StartPosX + 200, m_DanhTheoToaDoCK->getPositionY() - m_PathListView ->getContentSize().height - 15));
	m_PathListView->addEventListenerListView(this, listvieweventselector(KuiAutoPlay::selectedMainListItemEvent));
	m_PathListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);
	_PageLayer_44->addChild(m_PathListView);

	
	btn_AddPatchMap = Button::create("ui/selects/btn_sel.png");
    btn_AddPatchMap->setTitleText("Thêm tọa độ");
	btn_AddPatchMap->setTouchEnabled(true);
	btn_AddPatchMap->setScale9Enabled(true);
	btn_AddPatchMap->setSize(CCSize(147, 25));
	//btn_AddPatchMap->setPosition(ccp(m_StartPosX + 40, m_StartPosY - 32 * 6));
	btn_AddPatchMap->setPosition(ccp(m_PathListView->getPositionX()+74, m_PathListView->getPositionY()-14));
	btn_AddPatchMap->setTag(10);
	btn_AddPatchMap->setTagbyKey("10");
	btn_AddPatchMap->addTouchEventListener(this, toucheventselector(KuiAutoPlay::oktouchEvent));
	_PageLayer_44->addChild(btn_AddPatchMap);

	
	btn_DelPatchMap = Button::create("ui/selects/btn_sel.png");
    btn_DelPatchMap->setTitleText("Xóa toàn bộ");
	btn_DelPatchMap->setTouchEnabled(true);
	btn_DelPatchMap->setScale9Enabled(true);
	btn_DelPatchMap->setSize(CCSize(147, 25));
	//btn_DelPatchMap->setPosition(ccp(btn_AddPatchMap->getPositionX()+105, btn_AddPatchMap->getPositionY()));
	btn_DelPatchMap->setPosition(ccp(btn_AddPatchMap->getPositionX()+150, btn_AddPatchMap->getPositionY()));
	btn_DelPatchMap->setTag(11);
	btn_DelPatchMap->setTagbyKey("11");
	btn_DelPatchMap->addTouchEventListener(this, toucheventselector(KuiAutoPlay::oktouchEvent));
	_PageLayer_44->addChild(btn_DelPatchMap);
*/
	
	Label* m_TheoSauGuide = Label::createWithTTF("Thiết lập theo sau", _language_FontPath, page_44_fontSize);
	m_TheoSauGuide->setAnchorPoint(ccp(0, 0));
	m_TheoSauGuide->setColor(Color3B::YELLOW);
	m_TheoSauGuide->enableOutline(Color4B::BLACK,1);
	m_TheoSauGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 33 * 7));
	_PageLayer_44->addChild(m_TheoSauGuide);

/*
	Label* m_TheoSauText = Label::createWithTTF("Theo Sau", _language_FontPath, page_44_fontSize);
	m_TheoSauText->setAnchorPoint(ccp(0, 0.5));
	m_TheoSauText->enableOutline(Color4B::BLACK,1);
	m_TheoSauText->setPosition(ccp(m_StartPosX, m_StartPosY - 31 * 8));
	_PageLayer_44->addChild(m_TheoSauText);

	comboBox_Follow_List.clear();
	nAutoNeiGua.GetString("Other", "TheoSauName", "Không thiết lập", nSprName, sizeof(nSprName));
	comboBox_Follow_List.push_back(nSprName);

	if (strcmp(nSprName, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_FOLLOW")) != 0)
		comboBox_Follow_List.push_back("Không thiết lập");

	for (int i = 0; i < MAX_NPC; i++)
	{
		if (Npc[i].m_Index <= 0)
			continue;
		if (i == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			continue;
		if (Npc[i].m_Kind != kind_player)
			continue;
		comboBox_Follow_List.push_back(Npc[i].Name);
	}
    nAutoNeiGua.GetString("Other", "TheoSauName", "Không thiết lập", nSprName, sizeof(nSprName));
    std::string tittle_Follow = "Không thiết lập";
    if(nSprName[0] != '\0') {
        tittle_Follow = nSprName; 
        selected_Follow = nSprName;
    }
    this->AddComboBox(_PageLayer_44, comboBox_Follow_List, 150, 26, m_StartPosX + 80, m_StartPosY - 31 * 8, tittle_Follow, "follow");
*/

	m_TheoSauDTCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "TheoSauDTCK", 0, &nisOpen);
	m_TheoSauDTCK->CheckButton(nisOpen);
	m_TheoSauDTCK->setPosition(ccp(m_StartPosX, m_StartPosY - 31 * 8));
	Label* m_TheoSauDTText = Label::createWithTTF("Theo sau đội trưởng", _language_FontPath, page_44_fontSize);
	m_TheoSauDTText->setAnchorPoint(ccp(0, 0.5f));
	m_TheoSauDTText->enableOutline(Color4B::BLACK,1);
	m_TheoSauDTText->setPosition(ccp(40,m_TheoSauDTCK->getContentSize().height/2));
	m_TheoSauDTCK->addChild(m_TheoSauDTText);


	pBg = Scale9Sprite::create("ui/editbg.png");
	m_KhoangCachTheoSauEdit = EditBox::create(CCSize(61, 26), pBg);
	if (m_KhoangCachTheoSauEdit)
	{
		m_KhoangCachTheoSauEdit->setPlaceHolder("180");
		m_KhoangCachTheoSauEdit->setFontName(UI_AUTO_FONT);
		m_KhoangCachTheoSauEdit->setFontColor(Color3B::YELLOW);
		m_KhoangCachTheoSauEdit->setFontSize(page_2_fontSize);
		m_KhoangCachTheoSauEdit->setMaxLength(5);
		m_KhoangCachTheoSauEdit->setPosition(ccp(m_StartPosX + 280, m_StartPosY - 31 * 8));
		m_KhoangCachTheoSauEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_44->addChild(m_KhoangCachTheoSauEdit);
		nAutoNeiGua.GetString("Other", "KhoangCachTheoSauEdit", "180", nSprName, sizeof(nSprName));
		m_KhoangCachTheoSauEdit->setText(nSprName);
	}

	Label* m_TheoSauKhoangCachText = Label::createWithTTF("Phạm vi", _language_FontPath, page_44_fontSize);
	m_TheoSauKhoangCachText->setAnchorPoint(ccp(0.5, 0.5));
	m_TheoSauKhoangCachText->enableOutline(Color4B::BLACK,1);
	m_TheoSauKhoangCachText->setPosition(ccp(m_KhoangCachTheoSauEdit->getPositionX() - m_KhoangCachTheoSauEdit->getContentSize().width, m_KhoangCachTheoSauEdit->getPositionY()));
	_PageLayer_44->addChild(m_TheoSauKhoangCachText);


	Label* m_ToDoiGuide = Label::createWithTTF("Thiết lập tổ đội", _language_FontPath, page_44_fontSize);
	m_ToDoiGuide->setAnchorPoint(ccp(0, 0));
	m_ToDoiGuide->setColor(Color3B::YELLOW);
	m_ToDoiGuide->enableOutline(Color4B::BLACK,1);
	m_ToDoiGuide->setPosition(ccp(m_StartPosX - 10, m_StartPosY - 32 * 9));
	_PageLayer_44->addChild(m_ToDoiGuide);

	/////////////////////////////TO DOI/////////////////////
	
	m_TuDongMoiCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "TuDongMoiCK", 0, &nisOpen);
	m_TuDongMoiCK->CheckButton(nisOpen);
	m_TuDongMoiCK->setPosition(ccp(m_StartPosX, m_StartPosY - 31 * 10));
	Label* m_TuDongMoiText = Label::createWithTTF("Mời tổ đội", _language_FontPath, page_44_fontSize);
	m_TuDongMoiText->setAnchorPoint(ccp(0, 0.5));
	m_TuDongMoiText->enableOutline(Color4B::BLACK,1);
	m_TuDongMoiText->setPosition(ccp(40,m_TuDongMoiCK->getContentSize().height/2));
	m_TuDongMoiCK->addChild(m_TuDongMoiText);
    nAutoNeiGua.GetString("Other", "AutoInvite", str, nSprName, sizeof(nSprName));
    std::string tittle_AutoInvite = "";
    if(comboBox_Team_ListA.size() > 0) {
        tittle_AutoInvite = comboBox_Team_ListA[1];
        selected_AutoInvite = comboBox_Team_ListA[1];
    }
    if(nSprName[0] != '\0') {
        tittle_AutoInvite = nSprName;
        selected_AutoInvite = nSprName;
    }
    this->AddComboBox(_PageLayer_44, comboBox_Team_ListA, 200, 30, m_TuDongMoiCK->getPositionX() + 100 , m_TuDongMoiCK->getPositionY(), tittle_AutoInvite, "AutoInvite");
	
	//loi moi
	m_LoiMoiCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "LoiMoiCK", 0, &nisOpen);
	m_LoiMoiCK->CheckButton(nisOpen);
	m_LoiMoiCK->setPosition(ccp(m_StartPosX + 350, m_StartPosY - 31 * 10));
	Label* m_LoiMoiText = Label::createWithTTF("Lời mời", _language_FontPath, page_44_fontSize);
	m_LoiMoiText->setAnchorPoint(ccp(0, 0.5));
	m_LoiMoiText->enableOutline(Color4B::BLACK,1);
	m_LoiMoiText->setPosition(ccp(40,m_LoiMoiCK->getContentSize().height/2));
	m_LoiMoiCK->addChild(m_LoiMoiText);
    nAutoNeiGua.GetString("Other", "AutoAccept", str, nSprName, sizeof(nSprName));
    std::string tittle_AutoAccept = "";
    if(comboBox_Team_ListB.size() > 0) {
        tittle_AutoAccept = comboBox_Team_ListB[0];
		selected_AutoAccept = comboBox_Team_ListB[0];
    }
    if(nSprName[0] != '\0') {
        tittle_AutoAccept = nSprName;
        selected_AutoAccept = nSprName;
    }
    this->AddComboBox(_PageLayer_44, comboBox_Team_ListB, 200, 30, m_LoiMoiCK->getPositionX() + 100, m_LoiMoiCK->getPositionY(), tittle_AutoAccept, "AutoAccept");




	m_TuKichMemCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "TuKichMemCK", 0, &nisOpen);
	m_TuKichMemCK->CheckButton(nisOpen);
	m_TuKichMemCK->setPosition(ccp(m_StartPosX, m_StartPosY - 31.5 * 11));
	Label* m_TuKichMemText = Label::createWithTTF("Tự kích thành viên vắng mặt >            phút", _language_FontPath, page_44_fontSize);
	m_TuKichMemText->setAnchorPoint(ccp(0, 0.5f));
	m_TuKichMemText->enableOutline(Color4B::BLACK,1);
	m_TuKichMemText->setPosition(ccp(40,m_TuKichMemCK->getContentSize().height/2));
	m_TuKichMemCK->addChild(m_TuKichMemText);
	
	//Tu kick men so phut
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_KichMemSoPhutEdit = EditBox::create(CCSize(36, 26), pBg);
	if (m_KichMemSoPhutEdit)
	{
		m_KichMemSoPhutEdit->setPlaceHolder("0");
		m_KichMemSoPhutEdit->setFontColor(Color3B::YELLOW);
		m_KichMemSoPhutEdit->setFontName(UI_AUTO_FONT);
		m_KichMemSoPhutEdit->setFontSize(page_3_fontSize);
		m_KichMemSoPhutEdit->setMaxLength(2);
		m_KichMemSoPhutEdit->setPosition(ccp(m_TuKichMemText->getPositionX() + m_TuKichMemText->getContentSize().width + 30, m_TuKichMemCK->getPositionY()));
		m_KichMemSoPhutEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_44->addChild(m_KichMemSoPhutEdit);
		nAutoNeiGua.GetString("Other", "KichMemSoPhutEdit", "3", nSprName, sizeof(nSprName));
		m_KichMemSoPhutEdit->setText(nSprName);
	} 

	
	
	m_TuRoiNhomCK = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiAutoPlay::valueChangedOther), pNormal_Texture, pSelect_Texture);
	nAutoNeiGua.GetInteger("Other", "TuRoiNhomCK", 0, &nisOpen);
	m_TuRoiNhomCK->CheckButton(nisOpen);
	m_TuRoiNhomCK->setPosition(ccp(m_StartPosX + 350, m_StartPosY - 31.5 * 11));
	Label* m_TuRoiNhomText = Label::createWithTTF("Tự rời nhóm khi <           thành viên            phút", _language_FontPath, page_44_fontSize);
	m_TuRoiNhomText->setAnchorPoint(ccp(0, 0.5f));
	m_TuRoiNhomText->enableOutline(Color4B::BLACK,1);
	m_TuRoiNhomText->setPosition(ccp(40,m_TuRoiNhomCK->getContentSize().height/2));
	m_TuRoiNhomCK->addChild(m_TuRoiNhomText);
	//So thanh thanh vien duoi 5
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_RoiNhomSoMemEdit = EditBox::create(CCSize(36, 26), pBg);
	if (m_RoiNhomSoMemEdit)
	{
		m_RoiNhomSoMemEdit->setPlaceHolder("0");
		m_RoiNhomSoMemEdit->setFontName(UI_AUTO_FONT);
		m_RoiNhomSoMemEdit->setFontColor(Color3B::YELLOW);
		m_RoiNhomSoMemEdit->setFontSize(page_3_fontSize);
		m_RoiNhomSoMemEdit->setMaxLength(2);
		m_RoiNhomSoMemEdit->setPosition(ccp(m_TuRoiNhomCK->getPositionX() + m_TuKichMemText->getContentSize().width - 110, m_TuRoiNhomCK->getPositionY()));
		m_RoiNhomSoMemEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_44->addChild(m_RoiNhomSoMemEdit);
		nAutoNeiGua.GetString("Other", "RoiNhomSoMemEdit", "3", nSprName, sizeof(nSprName));
		m_RoiNhomSoMemEdit->setText(nSprName);
	}
	
	//So phut
	pBg = Scale9Sprite::create("ui/editbg.png");
	m_RoiNhomSoPhutEdit = EditBox::create(CCSize(36, 26), pBg);
	if (m_RoiNhomSoPhutEdit)
	{
		m_RoiNhomSoPhutEdit->setPlaceHolder("0");
		m_RoiNhomSoPhutEdit->setFontName(UI_AUTO_FONT);
		m_RoiNhomSoPhutEdit->setFontColor(Color3B::YELLOW);
		m_RoiNhomSoPhutEdit->setFontSize(page_3_fontSize);
		m_RoiNhomSoPhutEdit->setMaxLength(2);
		m_RoiNhomSoPhutEdit->setPosition(ccp(m_TuRoiNhomCK->getPositionX() + m_TuKichMemText->getContentSize().width, m_TuRoiNhomCK->getPositionY()));
		m_RoiNhomSoPhutEdit->setInputMode(EditBox::InputMode::NUMERIC);
		_PageLayer_44->addChild(m_RoiNhomSoPhutEdit);
		nAutoNeiGua.GetString("Other", "RoiNhomSoPhutEdit", "3", nSprName, sizeof(nSprName));
		m_RoiNhomSoPhutEdit->setText(nSprName);
	}


 	//menu Toggle
	CCMenu* Menu_Page_44 = CCMenu::create(m_DCNgauNhienCK, m_DanhBanDoCK, m_QuanhDiemCK, m_DanhTheoToaDoCK, m_DanhQuaiTrenDuongCK, m_QuayQuaiCK, m_TheoSauDTCK,
	m_TuDongMoiCK, m_LoiMoiCK, m_TuKichMemCK, m_TuRoiNhomCK, NULL);
	Menu_Page_44->setPosition(CCPointZero);  // Vị trí của menu được đặt là (0,0) để vị trí của các item được tính chính xác
	_PageLayer_44->addChild(Menu_Page_44, 1);
	//menu Toggle*/



	//*****************************************************************************************************
	//*************************************************Trang 5*********************************************
	//*****************************************************************************************************
	_PageLayer_5 = Layer::create();
	_PageLayer_5->setVisible(false);
	_PageLayer_5->setPosition(ccp(330, 100));

	int page_5_fontSize = 15;
	//	int page_5_lineRange = 33;

	ParentNode_Team->addChild(_PageLayer_5);

	
	_PageLayer_1->setVisible(true);
	_PageLayer_2->setVisible(false);
	_PageLayer_3->setVisible(false);
	_PageLayer_44->setVisible(false);
	_PageLayer_5->setVisible(false);

	setBtnTouchEnble(1, true);
	setBtnTouchEnble(2, false);
	setBtnTouchEnble(3, false);
	setBtnTouchEnble(44, false);
	setBtnTouchEnble(5, false);
	
	m_bIsAutoInitDone = true;	
	
}

void KuiAutoPlay::selectedMainListItemEvent(CCObject* pSender, ListViewEventType type, Touch* pTouch)
{

}
//toa do boxlist 
void KuiAutoPlay::AddComboBox(Layer* _PageLayer, ComboBoxDataList comboBox_List, float width, float height, float positionX, float positionY, std::string title, std::string type) 
{
	
	int m_StartPosX = 20;
	int m_StartPosY = winSize.height - 80;//120

   // Main ComboBox Button
    auto comboBoxButton = ui::Button::create("ui/selects/btn_sel.png", "ui/selects/btn_sel.png");
    comboBoxButton->setTitleText(title);
    comboBoxButton->setScale9Enabled(true);
    comboBoxButton->setContentSize(Size(width, height)); // Size of the button
//    comboBoxButton->setScaleX(width / comboBoxButton->getContentSize().width);
//    comboBoxButton->setScaleY(height / comboBoxButton->getContentSize().height);
    comboBoxButton->setAnchorPoint(Vec2(0, 0.5));
    comboBoxButton->setPosition(Vec2(positionX, positionY));
    _PageLayer->addChild(comboBoxButton); 

    int dropdownHeight = (comboBox_List.size() < 13 ? comboBox_List.size() : 13) * 32;
    auto dropdownList = ui::ListView::create();
    dropdownList->setDirection(ui::ScrollView::Direction::VERTICAL);
    dropdownList->setColor(Color3B::WHITE);
	//dropdownList->setContentSize(Size(250, dropdownHeight)); // Size of the dropdown
	//new
    dropdownList->setContentSize(Size(1000, dropdownHeight)); // Size of the dropdown
    dropdownList->setPadding(0.0f, 2.0f, 0.0f, 2.0f);
    dropdownList->setAnchorPoint(Vec2(0, 0.5));
    //dropdownList->setPosition(Vec2((visibleSize.width - m_size.width) / 2 + 50, (visibleSize.height - m_size.height)/2 + 100));
    //dropdownList->setPosition(Vec2((visibleSize.width - m_size.width) / 2 + positionX, (visibleSize.height - m_size.height) / 2 + positionY + 64 - dropdownHeight));
	//new
	dropdownList->setPosition(Vec2(m_StartPosX, m_StartPosY - 200));
    dropdownList->setVisible(false);            // Initially hidden
    this->addChild(dropdownList); 

    // Add items to the dropdown list
    for (int i = 0; i < comboBox_List.size(); i++) {
        auto item = ui::Button::create("ui/selects/list_item.png", "ui/selects/item_sel.png");
        std::string value = std::to_string(i + 1);  // The value for this item
        //item->setTitleText(comboBox_BuyItem_List[i]);
//        item->setTitleColor(Color3B::BLACK);
        auto label = Text::create(comboBox_List[i], "Arial Bold", 15);
        label->setTag(i); // Tag for the label, to identify later
        label->setTextColor(Color4B::WHITE);
        item->addChild(label); // Add label as child to the button
        label->setPosition(item->getContentSize() / 2);
        //item->setContentSize(Size(250, 28));
		//new
		item->setContentSize(Size(1000, 28));
        item->addClickEventListener([=](Ref* sender) {
           // CCLOG("selected_Blood: Option %s", comboBox_List[i].c_str());
            comboBoxButton->setTitleText(comboBox_List[i]); // Update button text

            if(type == "blood") {
                selected_Blood = comboBox_List[i];
            }
            else if(type == "mana") {
                selected_Mana = comboBox_List[i];
            }
            else if(type == "antidote") {
                selected_Antidote = comboBox_List[i];
            }
            else if(type == "xaphu") {
                selected_XaPhu = comboBox_List[i];
            }
            else if(type == "respos") {
                selected_Respos = comboBox_List[i];
            }
            else if(type == "horseauto1") {
                selected_HorseAuto1 = comboBox_List[i];
            }
            else if(type == "selfpk") {
                selected_SelfPK = comboBox_List[i];
            }
/*            else if(type == "follow") {
                selected_Follow = comboBox_List[i];
            }
*/			
            else if(type == "AutoInvite") {
                selected_AutoInvite = comboBox_List[i];
            }
            else if(type == "AutoAccept") {
                selected_AutoAccept = comboBox_List[i];
            }
            else if(type == "NumAttribute") {
                selected_NumAttribute = comboBox_List[i];
            }
            dropdownList->setVisible(false); // Hide dropdown
        });
        dropdownList->pushBackCustomItem(item);
    }

    // Toggle Dropdown
    comboBoxButton->addClickEventListener([=](Ref* sender) {
        dropdownList->setVisible(!dropdownList->isVisible());
        dropdownList->setLocalZOrder(1000);
    });

    // Add touch event listener
    dropdownList->addEventListener([=](Ref* sender, ListView::EventType type) {
        if (type == ListView::EventType::ON_SELECTED_ITEM_START) {
            auto listView = static_cast<ListView*>(sender);
            int selectedIndex = listView->getCurSelectedIndex();
            //CCLOG("Item %d clicked", selectedIndex);

            // Get the clicked item
            auto clickedItem = listView->getItem(selectedIndex);
            if (clickedItem) {
                // Get the label and change its color
                auto label = dynamic_cast<Text*>(clickedItem->getChildByTag(selectedIndex));
                if (label) {
                    label->setTextColor(Color4B::WHITE);
                }
            }
        }
    });
}
//lay toa do di chuyen
void KuiAutoPlay::ShowNodes(bool isAdd, int PlayerX , int PlayerY)
{
/*	
	if (!isAdd)
	{
		char nSprName[1024];
		nAutoNeiGua.GetString("BBBB", "PathEditBox", "", nSprName, sizeof(nSprName));
		g_ScenePlaceVN.LoadNode(nSprName);
	}

	if (m_PathListView)
		m_PathListView->removeAllItems();

	int i = 0;
	//KScenePlaceCVN* scence = ((KScenePlaceCVN*)&g_ScenePlace);
	while (g_ScenePlaceVN.m_Nodes[i].x && g_ScenePlaceVN.m_Nodes[i].y)
	{
		Button* custom_button = Button::create();
		custom_button->setName("TextButton");
		custom_button->setTouchEnabled(false);
		custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
		custom_button->setScale9Enabled(true);
		custom_button->setSize(CCSize(280, 25));
		custom_button->setAnchorPoint(ccp(0, 1));
		char nTempInfo[128];
		t_sprintf(nTempInfo, "(%d,%d)", g_ScenePlaceVN.m_Nodes[i].x / (8 * 32), g_ScenePlaceVN.m_Nodes[i].y / (8 * 64));
		custom_button->setTitleText(nTempInfo);
		custom_button->setTitleColor(Color3B::WHITE);
		custom_button->setPosition(ccp(0, 25));

		Layout* custom_item = Layout::create();
		custom_item->setSize(CCSize(280, 25));
		custom_item->addChild(custom_button);
		custom_item->setAnchorPoint(ccp(0, 1));
		m_PathListView->pushBackCustomItem(custom_item);

		i++;
	}
	m_PathListView->refreshView();
*/	
}



void KuiAutoPlay::valueChangedOther(CCObject* pSender)
{
	if (!pSender || !g_pCoreShell)
		return;

	CCMenuItemToggle* pSwitch = (CCMenuItemToggle*)pSender;

	switch (pSwitch->getTag())
	{
		case  BOX_TAG_DC_RANDOM:
		{
			if (pSwitch->IsButtonChecked())
			{
				ResetAuto();
				
				m_DCNgauNhienCK->CheckButton(true);
				m_QuanhDiemCK->CheckButton(false);
				m_DanhTheoToaDoCK->CheckButton(false);
				m_DanhBanDoCK->CheckButton(false);
			}
			else
			{
				m_DCNgauNhienCK->CheckButton(true);
			}
		}
		break;
		case BOX_TAG_QUANH_DIEM://fix
		{
			if (pSwitch->IsButtonChecked())
			{
				ResetAuto();
				m_DCNgauNhienCK->CheckButton(false);
				//m_QuanhDiemCK->CheckButton(true);
				m_DanhTheoToaDoCK->CheckButton(false);
				m_DanhBanDoCK->CheckButton(false);
/*				int nIDMap,nPlayerX,nPlayerY;
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nPlayerX, &nPlayerY, &nIDMap);
				char pInfoMap[128]={0}, nMapName[64]={0}, nType[32]={0};
				
				int nMapID, nX, nY;
				g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapID, nX, nY, nType);
				
				t_sprintf(pInfoMap,"%d/%d  [%s]",nPlayerX/256, nPlayerY/512, translate(nMapName).c_str());
				//char nTempInfo[128];
				//t_sprintf(nTempInfo, "(%d,%d)", g_ScenePlaceVN.m_Nodes[i].x / (8 * 32), g_ScenePlaceVN.m_Nodes[i].y / (8 * 64));
				
				m_QuanhDiemToaDoEdit->setText(pInfoMap);
				//g_pCoreShell->Setpos(nPlayerX, nPlayerX);  
*/				
				char nMapName[64] = {0};
				GetMapInfo(&m_QuanhDiemMap, &m_QuanhDiemX, &m_QuanhDiemY, nMapName);
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginMap=m_QuanhDiemMap;
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginX=m_QuanhDiemX;	
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginY=m_QuanhDiemY;
				
				m_QuanhDiemName = nMapName;
				char pInfoMap[128]={0};
				t_sprintf(pInfoMap,"%d/%d  [%s]",m_QuanhDiemX/256, m_QuanhDiemY/512, translate(nMapName).c_str());
				m_QuanhDiemToaDoEdit->setText(pInfoMap);
				CCLOG("DEBUG AUTOPLAY: QUANH DIEM %d %d %d %s ",m_QuanhDiemMap, m_QuanhDiemX, m_QuanhDiemY, nMapName);
				//CCLOG("DEBUG AUTO PLAY:ÂA nPosXY: %d/%d nPlayerXY:  %d/%d nXY: (%d/%d)",m_QuanhDiemX/256, nPlayerY/512, nPlayerX/256,nPlayerY/512, nPlayerX, nPlayerY);
			}
			else
			{
				//m_QuanhDiemCK->CheckButton(true);
			}
		}
		break;
		case BOX_TAG_DANHTHEO_TOADO://routine
		{
			if (pSwitch->IsButtonChecked())
			{
				ResetAuto();
				m_DCNgauNhienCK->CheckButton(false);
				m_QuanhDiemCK->CheckButton(false);
				m_DanhTheoToaDoCK->CheckButton(true);
				m_DanhBanDoCK->CheckButton(false);
			}
			else
			{
				m_DanhTheoToaDoCK->CheckButton(true);
			}
		}
		break;
		case BOX_TAG_DANHTHEO_BANDO://routine
		{
			if (pSwitch->IsButtonChecked())
			{
				ResetAuto();
				m_DCNgauNhienCK->CheckButton(false);
				m_QuanhDiemCK->CheckButton(false);
				m_DanhTheoToaDoCK->CheckButton(false);
				m_DanhBanDoCK->CheckButton(true);
			}
			else
			{
				m_DanhBanDoCK->CheckButton(true);
			}
		}
		break;
		case BOX_TAG_CHAT_THEGIOI:
		{
			if (pSwitch->IsButtonChecked())
			{
				m_ChatPhuCanCK->CheckButton(false);
			}
		}
		break;
		case BOX_TAG_CHAT_PHUCAN:
		{
			if (pSwitch->IsButtonChecked())
			{
				m_ChatTheGioiCK->CheckButton(false);
			}
		}
		break;
	default:
		break;
	}
}

void KuiAutoPlay::valueChanged(CCObject* sender, Control::EventType controlEvent)
{
	if (!sender || !g_pCoreShell)
		return;

	ControlSwitch* pSwitch = (ControlSwitch*)sender;

	int tag = pSwitch->getTag();
	switch (tag)
	{

	}
}

void KuiAutoPlay::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	CCTexture2D* normal_text = NULL;
	CCTexture2D* select_text = NULL;
	normal_text = CCTextureCache::sharedTextureCache()->addImage("ui/gameworld/btn_sel_1.png");
	select_text = CCTextureCache::sharedTextureCache()->addImage("ui/gameworld/btn_sel_2.png");

	CCMenuItemSprite* colseConfirm = CCMenuItemSprite::create(CCSprite::createWithTexture(normal_text), CCSprite::createWithTexture(select_text), this, menu_selector(KuiAutoPlay::buttonCallBackFunc));
	colseConfirm->setPosition(ccp(m_size.width - 100, 60));
	Label* colseConfirm_Label = Label::createWithTTF("Đóng lại", _language_FontPath, 15);
	colseConfirm_Label->setAnchorPoint(ccp(0.5f, 0.5f));
	colseConfirm_Label->enableOutline(Color4B::BLACK,1);
	colseConfirm_Label->setPosition(ccp(colseConfirm->getContentSize().width/2,colseConfirm->getContentSize().height/2));
	colseConfirm->addChild(colseConfirm_Label,1);

	
	CCMenu* menu = CCMenu::create(colseConfirm, NULL);
	menu->setAnchorPoint(ccp(0, 0));
	menu->setPosition(ccp(0, 0));            
	menu->setTag(1001);
	ParentNode_Team->addChild(menu);

/*	//cac tab trang 1 2 3 4
	float nOffsetY = 14;
	for (int i = 0; i < 5; i++)
	{
		if(i == 3) { // KONIS - temp remove page 4
			continue;
		}

		ZeroMemory(nSprName, sizeof(nSprName));
		t_sprintf(nSprName, "ui\\auto\\page_%d.spr", i + AUTOBTN_PAGE_BASE);
		g_StrLower(nSprName);

		bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur)
			btn_normal_sprite = CCSprite::createWithTexture(bgCur);
		bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur)
			btn_select_sprite = CCSprite::createWithTexture(bgCur);

		CCMenuItemSprite* btnPageBox = CCMenuItemSprite::create(btn_normal_sprite, btn_select_sprite, NULL, this, menu_selector(KuiAutoPlay::touchPageBtnEvent));
		btnPageBox->setPosition(ccp(49 + (!i ? 2 : 0) + 97 * i, m_size.height - nOffsetY));
		btnPageBox->setTag(i + AUTOBTN_PAGE_BASE);

		if (i == 0)
			touchPageBtnEvent(btnPageBox);
		
		menu->addChild(btnPageBox);
	}
*/

		Tab_Page1 = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiAutoPlay::touchPageBtnEvent), normal_text, select_text);
		Label* Tab_Page1_Label = Label::createWithTTF("Cơ bản", _language_FontPath, 15);
		Tab_Page1_Label->setAnchorPoint(ccp(0.5f, 0.5f));
		Tab_Page1_Label->enableOutline(Color4B::BLACK,1);
		Tab_Page1_Label->setPosition(ccp(Tab_Page1->getContentSize().width/2,Tab_Page1->getContentSize().height/2));
		Tab_Page1->setTag(1);
		Tab_Page1->CheckButton(1);
		Tab_Page1->addChild(Tab_Page1_Label,1);

		Tab_Page2 = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiAutoPlay::touchPageBtnEvent), normal_text, select_text);
		Label* Tab_Page2_Label = Label::createWithTTF("Chiến đấu", _language_FontPath, 15);
		Tab_Page2_Label->setAnchorPoint(ccp(0.5f, 0.5f));
		Tab_Page2_Label->enableOutline(Color4B::BLACK,1);
		Tab_Page2_Label->setPosition(ccp(Tab_Page2->getContentSize().width/2,Tab_Page2->getContentSize().height/2));
		Tab_Page2->setTag(2);
		Tab_Page2->CheckButton(0);
		Tab_Page2->addChild(Tab_Page2_Label,1);
		
		Tab_Page3 = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiAutoPlay::touchPageBtnEvent), normal_text, select_text);
		Label* Tab_Page3_Label = Label::createWithTTF("Nhặt đồ", _language_FontPath, 15);
		Tab_Page3_Label->setAnchorPoint(ccp(0.5f, 0.5f));
		Tab_Page3_Label->enableOutline(Color4B::BLACK,1);
		Tab_Page3_Label->setPosition(ccp(Tab_Page3->getContentSize().width/2,Tab_Page3->getContentSize().height/2));
		Tab_Page3->setTag(3);
		Tab_Page3->CheckButton(0);
		Tab_Page3->addChild(Tab_Page3_Label,1);
		
		Tab_Page4 = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiAutoPlay::touchPageBtnEvent), normal_text, select_text);
		Label* Tab_Page4_Label = Label::createWithTTF("Khác", _language_FontPath, 15);
		Tab_Page4_Label->setAnchorPoint(ccp(0.5f, 0.5f));
		Tab_Page4_Label->enableOutline(Color4B::BLACK,1);
		Tab_Page4_Label->setPosition(ccp(Tab_Page4->getContentSize().width/2,Tab_Page4->getContentSize().height/2));
		Tab_Page4->setTag(4);
		Tab_Page4->CheckButton(0);
		Tab_Page4->addChild(Tab_Page4_Label,1);
		
		Tab_Page5 = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiAutoPlay::touchPageBtnEvent), normal_text, select_text);
		Label* Tab_Page5_Label = Label::createWithTTF("Kịch bản", _language_FontPath, 15);
		Tab_Page5_Label->setAnchorPoint(ccp(0.5f, 0.5f));
		Tab_Page5_Label->enableOutline(Color4B::BLACK,1);
		Tab_Page5_Label->setPosition(ccp(Tab_Page5->getContentSize().width/2,Tab_Page5->getContentSize().height/2));
		Tab_Page5->setTag(5);
		Tab_Page5->CheckButton(0);
		Tab_Page5->addChild(Tab_Page5_Label,1);
		
		
		CCMenu * menu2 = CCMenu::create(Tab_Page1,Tab_Page2,Tab_Page3,Tab_Page4,Tab_Page5,NULL);
		menu2->alignItemsHorizontally();             //横排排列 默认间隔是kDefaultPadding=5
		menu2->alignItemsHorizontallyWithPadding(0);//指定横间隔
		menu2->setPosition(ccp(m_size.width / 2 - 300, 60));
		ParentNode_Team->addChild(menu2,1000);


	//save auto
	CCMenuItemSprite* btnSaveBox = CCMenuItemSprite::create(CCSprite::createWithTexture(normal_text), CCSprite::createWithTexture(select_text), NULL, this, menu_selector(KuiAutoPlay::buttonSaveCallBackFunc));
	btnSaveBox->setPosition(ccp(m_size.width - 100, winSize.height - 80)); 
	Label* btnSaveBox_Label = Label::createWithTTF("Mặc định", _language_FontPath, 15);
	btnSaveBox_Label->setAnchorPoint(ccp(0.5f, 0.5f));
	btnSaveBox_Label->enableOutline(Color4B::BLACK,1);
	btnSaveBox_Label->setPosition(ccp(btnSaveBox->getContentSize().width/2,btnSaveBox->getContentSize().height/2));
	btnSaveBox->addChild(btnSaveBox_Label,1);
	
	
	menu->addChild(btnSaveBox);
}

//close giao dien
void KuiAutoPlay::buttonCallBackFunc(CCObject* pSender)
{
	//if (!g_pCoreShell->GetAutoplayid())
	//{
		SaveConfig();
	//}
	
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	
	//if (g_GameWorld->getUseSkillModel())
	if (g_pCoreShell->GetAutoplayid())
	{
		_removeDelegate(false);
		this->setVisible(false);
		return;
	}
	((KgameWorldVN*)g_GameWorld)->m_AutoAttack = false;
	
	if (m_callfun && m_callbackListener)
	{
		(m_callbackListener->*m_callfun)(node);
	
		_removeDelegate(false);
		this->setVisible(false);
		return;
	}

	//don dep KplayerAuto
	//this->removeFromParentAndCleanup(true);
}
//luu ConfigAuto
void KuiAutoPlay::buttonSaveCallBackFunc(CCObject* pSender)
{
	if (g_pCoreShell->GetAutoplayid())
	{
		ccMessageBox_new("Auto Play đang bật không thể khôi phục về mặc định vui lòng tắt Auto và thử lại!","");
		return;
	}
	sprintf(nFilePath, SCHEME_INI_AUTO_SETING, g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
	DelFile(nFilePath);
	ccMessageBox_new("Đã xóa khôi phục về trang thái ban đầu thành công!","");
	DelFile(FILE_ITEM_ATTRIB_AND_NAME);
	
	SaveConfig();
    closePopLayer(pSender);
}
void KuiAutoPlay::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}

void KuiAutoPlay::clearTempSelindex()
{
	nTempSelItemIndex = -1;
	nTempSeltoolIndex = -1;
	nTempSeluseIndex = -1;
}
CCRect KuiAutoPlay::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition(); //��������ͼ��ƫ��
	//visibleSize
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //��������
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //���ϱ�    //- rc.origin.y

	return rc;
}


void KuiAutoPlay::SaveConfig()
{ 
	sprintf(nFilePath, SCHEME_INI_AUTO_SETING, g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
	nAutoNeiGua.Load(nFilePath, TRUE);

	nAutoNeiGua.WriteInteger("AAAA", "LifeCK", m_LifeChecker->IsButtonChecked());		//
	nAutoNeiGua.WriteString("AAAA", "Life1", m_LifeEdit1->getText());  					//
	nAutoNeiGua.WriteString("AAAA", "Life2", m_LifeEdit2->getText());  					//
	nAutoNeiGua.WriteString("AAAA", "Life3", m_LifeEdit3->getText());  					//
	nAutoNeiGua.WriteInteger("AAAA", "ManaCK", m_ManaChecker->IsButtonChecked());		//
	nAutoNeiGua.WriteString("AAAA", "Mana1", m_ManaEdit1->getText()); 					//
	nAutoNeiGua.WriteString("AAAA", "Mana2", m_ManaEdit2->getText()); 					//
	nAutoNeiGua.WriteString("AAAA", "Mana3", m_ManaEdit3->getText()); 					//
	
	nAutoNeiGua.WriteInteger("AAAA", "TPLifeLCK", m_TPLifeLessCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("AAAA",  "TPLifeEdit", m_TPLifeEdit->getText()); 		
	nAutoNeiGua.WriteInteger("AAAA", "TPLifeCK", m_TPLifeCK->IsButtonChecked());		//
	nAutoNeiGua.WriteInteger("AAAA", "TPManaCK", m_TPManaCK->IsButtonChecked());		//
	
	nAutoNeiGua.WriteInteger("AAAA", "TPDmgEqCK", m_TPDmgEqCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("AAAA",  "TPDmgEqEdit", m_TPDmgEqEdit->getText()); 		
	nAutoNeiGua.WriteInteger("AAAA", "TPFullResposCK", m_TPFullResposCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("AAAA",  "TPFullResposEdit", selected_Respos.c_str());			//
	//thiet lap dung vat pham ho tro
	nAutoNeiGua.WriteInteger("AAAA", "TDUseTTLCK", m_TDUseTTLCK->IsButtonChecked());		//
	nAutoNeiGua.WriteInteger("AAAA", "TDUseSkillsCK", m_TDUseSkillsCK->IsButtonChecked());		//
	nAutoNeiGua.WriteInteger("AAAA", "TDUseGiaiDocCK", m_TDUseGiaiDocCK->IsButtonChecked());		//
	
	//thiết lập Auto Thông minh
	nAutoNeiGua.WriteInteger("AAAA", "AIFullAutoCK", m_AIFullAutoCK->IsButtonChecked());		//
	nAutoNeiGua.WriteInteger("AAAA", "AIBuyLifeCK", m_AIBuyLifeCK->IsButtonChecked());	
	nAutoNeiGua.WriteInteger("AAAA", "AIBuyManaCK", m_AIBuyManaCK->IsButtonChecked());	
	nAutoNeiGua.WriteInteger("AAAA", "AIBuyGiaiDocCK", m_AIBuyGiaiDocCK->IsButtonChecked());	
	
	nAutoNeiGua.WriteString("FFFF", "KindBlood", selected_Blood.c_str());				//
	nAutoNeiGua.WriteString("FFFF", "AmountBlood", pBuyBloodEditBox->getText());		//
	nAutoNeiGua.WriteString("FFFF", "KindMana", selected_Mana.c_str());					//
	nAutoNeiGua.WriteString("FFFF", "AmountMana", pBuyManaEditBox->getText());			//
	nAutoNeiGua.WriteString("FFFF", "KindAntidote", selected_Antidote.c_str());			//
	nAutoNeiGua.WriteString("FFFF", "AmountAntidote", pBuyAntidoteEditBox->getText());	//
	
	nAutoNeiGua.WriteInteger("AAAA", "AIBanRacCK", m_AIBanRacCK->IsButtonChecked());	
	nAutoNeiGua.WriteInteger("AAAA", "AISuaDoCK", m_AISuaDoCK->IsButtonChecked());	
	nAutoNeiGua.WriteInteger("AAAA", "AIMuaTDPCK", m_AIMuaTDPCK->IsButtonChecked());	

	nAutoNeiGua.WriteInteger("AAAA", "AIXaPhuCK", m_AIXaPhuCK->IsButtonChecked());	
	nAutoNeiGua.WriteString("FFFF", "XaPhu", selected_XaPhu.c_str());

	nAutoNeiGua.WriteInteger("AAAA", "AICatDoCK",   m_AICatDoCK->IsButtonChecked());	
	nAutoNeiGua.WriteInteger("AAAA", "AIRutTienCK", m_AIRutTienCK->IsButtonChecked());	
	nAutoNeiGua.WriteInteger("AAAA", "AICatTienCK", m_AICatTienCK->IsButtonChecked());	
	
	nAutoNeiGua.WriteString("AAAA", "AIRutTienEdit", m_AIRutTienEdit->getText());				//
	nAutoNeiGua.WriteString("AAAA", "AICatTienEdit", m_AICatTienEdit->getText());				//
	
	nAutoNeiGua.WriteInteger("AAAA", "AINhanDVCK", m_AINhanDVCK->IsButtonChecked());	

	nAutoNeiGua.WriteString("AAAA", "AIPassRuongEdit", m_AIPassRuongEdit->getText());				//

	//Chien dau
	nAutoNeiGua.WriteString("BBBB", "RadiusEdit", m_RadiusEdit->getText());			//
	nAutoNeiGua.WriteInteger("BBBB", "FightNearCK", m_FightNearCK->IsButtonChecked());
	nAutoNeiGua.WriteString("BBBB", "FightNearEdit", m_FightNearEdit->getText());		//
	nAutoNeiGua.WriteInteger("BBBB", "OverTargetCK", m_OverTargetCK->IsButtonChecked());
	
	nAutoNeiGua.WriteInteger("BBBB", "FollowTargetCK", m_FollowTargetCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("BBBB", "FightPlayerCK", m_FightPlayerCK->IsButtonChecked());
	nAutoNeiGua.WriteString("FFFF", "SelfPK", selected_SelfPK.c_str());					//
	nAutoNeiGua.WriteInteger("BBBB", "FightNpcCK", m_FightNpcCK->IsButtonChecked());
	
	nAutoNeiGua.WriteString("FFFF", "HorseAuto", selected_HorseAuto1.c_str());			//
	
	nAutoNeiGua.WriteInteger("BBBB", "NMBuffCK", m_NMBuffCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("BBBB", "NMBuffToDoiCK", m_NMBuffToDoiCK->IsButtonChecked());
	nAutoNeiGua.WriteString("BBBB", "NMBuffEdit", m_NMBuffEdit->getText());				//
	
	nAutoNeiGua.WriteString("BBBB", "ChatNhamSoPhutEdit", m_ChatNhamSoPhutEdit->getText());				//
	nAutoNeiGua.WriteInteger("BBBB", "ChatTheGioiCK", m_ChatTheGioiCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("BBBB", "ChatPhuCanCK", m_ChatPhuCanCK->IsButtonChecked());
	nAutoNeiGua.WriteString("BBBB", "ChatNhamEdit",  translateUTF8ToTCVN3(m_ChatNhamEdit->getText()).c_str());				//
	
	char szKeyName[10];
	for (int i = 0; i < MAX_AUTO_STATESKILL; i ++)
	{
		sprintf(szKeyName, "SelMagic%d", i);
		nAutoNeiGua.WriteInteger("SelMagic", szKeyName, m_nSupportSkills[i]);	
		//CCLOG("AUTO PLAY: nValue2: %d ID: %d",m_nSelMagicButton, m_nSupportSkills[i]);
	}
	
	
	
	//di chuyen toa do
	string temp = "";
	int j = 0;
	while (g_ScenePlaceVN.m_Nodes[j].x && g_ScenePlaceVN.m_Nodes[j].y)
	{
		char item[64];
		t_sprintf(item, "%d,%d ", g_ScenePlaceVN.m_Nodes[j].x, g_ScenePlaceVN.m_Nodes[j].y);
		//CCLOG("g_ScenePlaceVN: [%d] %s",j,item);
		temp += item;
		j++;
	};

	nAutoNeiGua.WriteString("BBBB", "PathEditBox", temp.c_str());						//


	//Nhat do
	nAutoNeiGua.WriteInteger("CCCC", "AutoPickUpCK", m_AutoPickUpCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("CCCC", "KhongNhatTBCK", m_KhongNhatTBCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("CCCC", "TrongThanhCK", m_TrongThanhCK->IsButtonChecked());
	nAutoNeiGua.WriteString("CCCC", "PickUpRange", m_PickUpRangeEdit->getText());		//
	
	nAutoNeiGua.WriteInteger("CCCC", "KhongBoSotCK", m_KhongBoSotCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("CCCC", "TienDacPhamCK", m_TienDacPhamCK->IsButtonChecked());
	
	nAutoNeiGua.WriteInteger("CCCC", "LocTrangBiCK", m_LocTrangBiCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("CCCC", "GiuTBGiaCaoCK", m_GiuTBGiaCaoCK->IsButtonChecked());
	nAutoNeiGua.WriteInteger("CCCC", "GiuDayChuyenNgocBoiCK", m_GiuDayChuyenNgocBoiCK->IsButtonChecked());
	nAutoNeiGua.WriteString("CCCC", "GiuTBGiaCaoEdit", m_GiuTBGiaCaoEdit->getText());			//
	
	nAutoNeiGua.WriteInteger("CCCC", "SapXepHanhTrang", m_SapXepHanhTrangCK->IsButtonChecked());			//sap xep
	nAutoNeiGua.WriteString("CCCC", "NumAttribute", selected_NumAttribute.c_str());			//
	
/*
	// Duyệt qua từng EditBox trong danh sách m_AttribValue
	for (auto editBox : m_AttribValue)
	{
		// Lấy chuỗi nhập từ EditBox
		std::string text = editBox->getText();
		// Chuyển chuỗi sang số nguyên (nếu chuỗi rỗng thì quantity = 0)
		int quantity = text.empty() ? 0 : std::atoi(text.c_str());
		// Nếu không có giá trị (quantity bằng 0), bỏ qua phần ghi
		if (quantity == 0)
			continue;
		// Lấy tag của EditBox (được gán bằng nAttribType)
		int attribType = editBox->getTag();
		// Tạo key dựa trên nAttribType, ví dụ: nếu attribType là 85, key là "Value85"
		char szKeyName[10];
		sprintf(szKeyName, "Value%d", attribType);
		// Ghi giá trị (quantity) vào file .ini ở phần [FilterMagic] với key vừa tạo
		nAutoNeiGua.WriteInteger("FilterMagic", szKeyName, quantity);
		
		CCLOG("DEBUG NHAT DO SAVE: szKeyName: %s, nValue: %d", szKeyName, quantity);
		
	}
*/

	for (auto editBox : m_AttribValue)
	{
		std::string text = editBox->getText();
		int quantity = text.empty() ? 0 : std::atoi(text.c_str());

		int attribType = editBox->getTag();
		char szKeyName[16];
		sprintf(szKeyName, "Value%d", attribType);

		// Luôn ghi, kể cả quantity = 0
		nAutoNeiGua.WriteInteger("FilterMagic", szKeyName, quantity);

		//CCLOG("DEBUG NHAT DO SAVE: szKeyName: %s, nValue: %d", szKeyName, quantity);
	}	
	
	
	
	//Muc Khac
	nAutoNeiGua.WriteInteger("Other", "DCNgauNhienCK", m_DCNgauNhienCK->IsButtonChecked());		//
	nAutoNeiGua.WriteInteger("Other", "DanhBanDoCK", m_DanhBanDoCK->IsButtonChecked());		//
	nAutoNeiGua.WriteInteger("Other", "QuanhDiemCK", m_QuanhDiemCK->IsButtonChecked());			//
	nAutoNeiGua.WriteInteger("Other", "DanhTheoToaDoCK", m_DanhTheoToaDoCK->IsButtonChecked());	//
	
	
	nAutoNeiGua.WriteString("Other", "QuanhDiemToaDoEdit", m_QuanhDiemToaDoEdit->getText());
	
	nAutoNeiGua.WriteInteger("Other", "QuanhDiemMap", m_QuanhDiemMap);
	nAutoNeiGua.WriteInteger("Other", "QuanhDiemX", m_QuanhDiemX);
	nAutoNeiGua.WriteInteger("Other", "QuanhDiemY", m_QuanhDiemY);
	nAutoNeiGua.WriteString("Other", "QuanhDiemName", m_QuanhDiemName.c_str());	
	CCLOG("DEBUG AUTOPLAY: SAVE %d %d %d %s ",m_QuanhDiemMap,m_QuanhDiemX,m_QuanhDiemY,m_QuanhDiemName.c_str());
	
	nAutoNeiGua.WriteString("Other", "PhamViMapEdit", m_PhamViMapEdit->getText());			//
	nAutoNeiGua.WriteInteger("Other", "DanhQuaiTrenDuongCK", m_DanhQuaiTrenDuongCK->IsButtonChecked());	//
	nAutoNeiGua.WriteInteger("Other", "QuayQuaiCK", m_QuayQuaiCK->IsButtonChecked());	//
	
//	nAutoNeiGua.WriteString("Other", "TheoSauName", selected_Follow.c_str());					//
	nAutoNeiGua.WriteInteger("Other", "TheoSauDTCK", m_TheoSauDTCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("Other", "KhoangCachTheoSauEdit", m_KhoangCachTheoSauEdit->getText());			//

	nAutoNeiGua.WriteInteger("Other", "TuDongMoiCK", m_TuDongMoiCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("Other", "AutoInvite", selected_AutoInvite.c_str());			//
	nAutoNeiGua.WriteInteger("Other", "LoiMoiCK", m_LoiMoiCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("Other", "AutoAccept", selected_AutoAccept.c_str());			//
	
	nAutoNeiGua.WriteInteger("Other", "TuRoiNhomCK", m_TuRoiNhomCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("Other",  "RoiNhomSoMemEdit", m_RoiNhomSoMemEdit->getText()); 	//
	nAutoNeiGua.WriteString("Other",  "RoiNhomSoPhutEdit", m_RoiNhomSoPhutEdit->getText());	//
	
	nAutoNeiGua.WriteInteger("Other", "TuKichMemCK", 		m_TuKichMemCK->IsButtonChecked());		//
	nAutoNeiGua.WriteString("Other",  "KichMemSoPhutEdit",	m_KichMemSoPhutEdit->getText());	//

	
	nAutoNeiGua.Save(nFilePath);
	nAutoNeiGua.Clear();

	char str[256] = { 0 };
	t_sprintf(str, "%s", translate(strCoreInfo["SaveSuccess"].c_str()).c_str());
	Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(str);
}


void KuiAutoPlay::oktouchEvent(CCObject* pSender, TouchEventType type)
{
	if (!g_pCoreShell || !g_GameWorld)
		return;
	CCSize itemListSize = CCSize(320, 20);
	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
	{
		if (pSender)
		{
				
			
/*			
		
			Button* nTbtn = (Button*)pSender;
			nTbtn->setTitleColor(Color3B::YELLOW);

			if (nTbtn->getTag() == 10)
			{//di chuyen toa do
				int nMapidx, nRoleMpsX, nRoleMpsY;
				//g_ScenePlace.GetFocusPosition(nPlayerX, nPlayerY, nPlayerZ);
				g_ScenePlace.GetSceneFocus(nMapidx, nRoleMpsX, nRoleMpsY);
                //CCLOG("g_ScenePlace.GetFocusPosition(%d-%d-%d", nMapidx, nRoleMpsX, nRoleMpsY);
				g_ScenePlaceVN.PharseNode(nRoleMpsX, nRoleMpsY);
				ShowNodes(true);
			}
			else if (nTbtn->getTag() == 11)
			{
//				if (m_PathListView)
//				{
//
//					int i = 0;
//					while (i < 64)
//					{
//						if (!g_ScenePlaceVN.m_Nodes[i].x && !g_ScenePlaceVN.m_Nodes[i].y)
//						{
//							if (i > 0)
//							{
//								g_ScenePlaceVN.m_Nodes[i - 1].x = 0;
//								g_ScenePlaceVN.m_Nodes[i - 1].y = 0;
//							}
//						}
//						i++;
//					}
//				}
//                ShowNodes(true);
				g_ScenePlaceVN.PharseNode(1, 0);
                if (m_PathListView)
		            m_PathListView->removeAllItems();
				
			}*/	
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

			//if  (nTbtn->getTag()==1)
			//{

			//}
		}
	}
	break;
	case TOUCH_EVENT_CANCELED:
		break;

	default:
		break;
	}
}

void KuiAutoPlay::touchValueToggle(CCObject* pSender)
{
	if (!pSender || !g_pCoreShell)
		return;

	CCMenuItemToggle* pSwitch = (CCMenuItemToggle*)pSender;

	int tag = pSwitch->getTag();
	switch (tag)
	{
		case BOX_TAG_MIAOSHA:
		{
			if (m_OverTargetCK->IsButtonChecked())
				g_pCoreShell->OperationRequest(GOI_AUTO_COMMAND, 28, TRUE);
			else
				g_pCoreShell->OperationRequest(GOI_AUTO_COMMAND, 28, FALSE);
		}
		break;
		case BOX_TAG_ART:
		{
			if (m_FightNpcCK->IsButtonChecked())
				((KgameWorldVN*)g_GameWorld)->m_AutoAttack = true;
			else
				((KgameWorldVN*)g_GameWorld)->m_AutoAttack = false;
		}
		
		break;
	default:
		break;
	}
}

void KuiAutoPlay::touchPageBtnEvent(CCObject* pSender)
{
	if (!g_pCoreShell || !g_GameWorld)
		return;
	if (pSender)
	{
		CCMenuItemSprite* nTbtn = (CCMenuItemSprite*)pSender;
		switch (nTbtn->getTag())
		{
		case AUTOBTN_PAGE_BASE:
		{//��������
			clearTempSelindex();
			
			_PageLayer_1->setVisible(true);
			_PageLayer_2->setVisible(false);
			_PageLayer_3->setVisible(false);
			_PageLayer_44->setVisible(false);
			_PageLayer_5->setVisible(false);
			setBtnTouchEnble(1, true);
			setBtnTouchEnble(2, false);
			setBtnTouchEnble(3, false);
			setBtnTouchEnble(44, false);
			setBtnTouchEnble(5, false);

		}
		break;
		case AUTOBTN_PAGE_ART:
		{
			clearTempSelindex();
			
			_PageLayer_1->setVisible(false);
			_PageLayer_2->setVisible(true);
			_PageLayer_3->setVisible(false);
			_PageLayer_44->setVisible(false);
			_PageLayer_5->setVisible(false);
			setBtnTouchEnble(1, false);
			setBtnTouchEnble(2, true);
			setBtnTouchEnble(3, false);
			setBtnTouchEnble(44, false);
			setBtnTouchEnble(5, false);

		}
		break;
		case AUTOBTN_PAGE_ITEM_1:
		{
			clearTempSelindex();
			
			_PageLayer_1->setVisible(false);
			_PageLayer_2->setVisible(false);
			_PageLayer_3->setVisible(true);
			_PageLayer_44->setVisible(false);
			_PageLayer_5->setVisible(false);

			setBtnTouchEnble(1, false);
			setBtnTouchEnble(2, false);
			setBtnTouchEnble(3, true);
			setBtnTouchEnble(44, false);
			setBtnTouchEnble(5, false);
		}
		break;
		case AUTOBTN_PAGE_ITEM_2:
		{//��Ʒ2����
			clearTempSelindex();

			_PageLayer_1->setVisible(false);
			_PageLayer_2->setVisible(false);
			_PageLayer_3->setVisible(false);
			_PageLayer_44->setVisible(true);
			_PageLayer_5->setVisible(false);
			setBtnTouchEnble(1, false);
			setBtnTouchEnble(2, false);
			setBtnTouchEnble(3, false);
			setBtnTouchEnble(44, true);
			setBtnTouchEnble(5, false);
		}
		break;
		case AUTOBTN_PAGE_OTHER:
		{//��������
			clearTempSelindex();
			
			_PageLayer_1->setVisible(false);
			_PageLayer_2->setVisible(false);
			_PageLayer_3->setVisible(false);
			_PageLayer_44->setVisible(false);
			_PageLayer_5->setVisible(true);

			setBtnTouchEnble(1, false);
			setBtnTouchEnble(2, false);
			setBtnTouchEnble(3, false);
			setBtnTouchEnble(44, false);
			setBtnTouchEnble(5, true);
		}
			break;
		default:
			break;
		}
		
		CCMenuItemToggle* pSwitchToggle = (CCMenuItemToggle*)pSender;
		if (pSwitchToggle)
		{
			// Đặt lại tất cả các nút về trạng thái mặc định
			Tab_Page1->CheckButton(0);
			Tab_Page2->CheckButton(0);
			Tab_Page3->CheckButton(0);
			Tab_Page4->CheckButton(0);
			Tab_Page5->CheckButton(0);

			switch (pSwitchToggle->getTag())
			{
				case 1:
					Tab_Page1->CheckButton(1);
					break;
				case 2:
					Tab_Page2->CheckButton(1);
					break;
				case 3:
					Tab_Page3->CheckButton(1);
					break;
				case 4: 
					Tab_Page4->CheckButton(1);
					break;
				case 5: 
					Tab_Page5->CheckButton(1);
					break;
				default:
					break;
			}
		}
				
	}
}

//��������ccTouchBegan������true
bool KuiAutoPlay::onTouchBegan(Touch* pTouch, Event* pEvent)
{
	//CCSetIterator it = pTouch->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	//containsPoint(convertTouchToNodeSpaceAR(touch))
	Point location = pTouch->getLocation();//Ŀ�ĵ�����?��Ļ�����

	Rect rDialog;
	rDialog.origin = ParentNode_Team->getPosition(); //��������ͼ��ƫ��
	//visibleSize
	rDialog.size = ParentNode_Team->getContentSize();

	rDialog.origin.x -= rDialog.size.width / 2;
	rDialog.origin.y -= rDialog.size.height / 2;



	if (rDialog.containsPoint(location)) {
		return true;
	}

	return false;

	/*CCSprite* SkillNode = NULL;
	for (int i = 0; i < FIGHT_SKILL_COUNT_PER_PAGE; ++i)
	{
		SkillNode = (CCSprite *)ParentNode_Team->getChildByTag(i+1);
		if  (SkillNode)
		{
			if (getRect(SkillNode,i+1).containsPoint(location))
			{//������
				SkillNode->runAction(red);
			}
			else
			{
				SkillNode->setColor(ccWHITE);           //Ĭ����ɫ
			}
		}
	}
	return true;*/
}

void KuiAutoPlay::setBtnTouchEnble(int index, bool enble)
{
	switch (index)
	{
	case 1:
		break;
	case 2:
		break;
	case 3:
		break;
	case 4:
		break;
	case 5:
		break;
	case 44:
/*		if (m_PathListView)
			m_PathListView->setVisible(enble);
		if (btn_AddPatchMap)
			btn_AddPatchMap->setVisible(enble);
		if (btn_DelPatchMap)
			btn_DelPatchMap->setVisible(enble);
*/
	break;	
	}
}
//�����ļ���
void KuiAutoPlay::_removeDelegate(bool isThis)
{
	this->setTouchEnabled(isThis);
	//this->setBounceEnabled(isThis);
	//this->setTouchEnabled(isThis);
	//ParentNode_Team= spriteBox;
	if (isThis)
		ParentNode_Team->setPosition(ccp(winSize.width / 2, winSize.height / 2));
	else
		ParentNode_Team->setPosition(ccp(winSize.width * 2, winSize.height / 2));
	//CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this);//ɾ��ί��
}


void KuiAutoPlay::DoSkillBuff()
{
	if (m_nCurSkillBuffCount)
		m_nCurSkillBuffCount--;

	if (m_nCurSkillAuraCount)
		m_nCurSkillAuraCount--;

	auxiliarySkillData* auxiliaryData =  ((KgameWorldVN*)g_GameWorld)->GetAuxiliaryData();

	if (m_nCurSkillBuffCount <= 0 && Player[CLIENT_PLAYER_INDEX].m_cFaction.m_nCurFaction != 4)
	{
		if (g_GameWorld)
		{
			for (m_nCurSkillBuff; m_nCurSkillBuff < 5; m_nCurSkillBuff++)
			{
				for (int i = 1; i <= 4; i++)
				{
					int temp;
					char nKillKey[64];
					t_sprintf(nKillKey, "skill_%d", i);
					nAutoSkill.GetInteger(Player[CLIENT_PLAYER_INDEX].m_cFaction.m_nCurFaction + 2, nKillKey, 0, &temp);

					if (!temp)
						continue;


					KStateNode* pNode = (KStateNode*)Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_StateSkillList.GetHead();
					while (pNode)
					{
						if (pNode->m_SkillID == auxiliaryData[m_nCurSkillBuff].m_skillidx)
						{
							m_nCurSkillBuffCount = 10;
							m_nCurSkillBuff++;
							return;
						}
						pNode = (KStateNode*)pNode->GetNext();
					}

					if (auxiliaryData[m_nCurSkillBuff].m_skillidx == temp)
					{
						m_bDoingBuff = true;
						//g_GameWorld->auxiliaryskillCallback(auxiliaryData[m_nCurSkillBuff].auxiliaryskillSpr);
						g_pCoreShell->UseSkill(visibleSize.width / 2, visibleSize.height / 2, temp, 1);
						m_nCurSkillBuffCount = 45;
						m_nCurSkillBuff++;
						return;
					}
				}

			}
			m_bDoingBuff = false;
			m_nCurSkillBuff = 0;
			m_nCurSkillBuffCount = MAX_SKILLBUFF_COUNT;
		}
	}
	if (m_nCurSkillAuraCount <= 0)
	{
		if (g_GameWorld)
		{
			int numSkill = 0;
			for (int i = 0; i < 5; i++)
			{
				/*KStateNode * pNode = (KStateNode*)Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_StateSkillList.GetHead();
				while(pNode)
				{
				if (pNode->m_SkillID == g_GameWorld->auxiliaryskill[m_nCurSkillBuff].m_skillidx)
				{
				m_nCurSkillBuffCount = 10;
				m_nCurSkillBuff++;
				return;
				}
				pNode = (KStateNode*)pNode->GetNext();
				}*/

				if (g_SkillManager.GetSkill(auxiliaryData[i].m_skillidx, 1))
					numSkill++;

				if (i == m_nCurSkillAura)
				{
					ISkill* pOrdinSkill = g_SkillManager.GetSkill(auxiliaryData[m_nCurSkillAura].m_skillidx, 1);
					if (pOrdinSkill)
					{
						if (pOrdinSkill->IsAura())
						{
							numSkill++;
							g_GameWorld->auxiliaryskillCallback(auxiliaryData[m_nCurSkillAura].auxiliaryskillSpr);
							m_nCurSkillAuraCount = MAX_SKILLAURA_COUNT;
							m_nCurSkillAura++;
							return;
						}
					}
					m_nCurSkillAura++;
				}
			}
			m_nCurSkillAura = 0;
			if (!numSkill)
				m_nCurSkillAuraCount = MAX_SKILLAURA_COUNT;
		}
	}
}

void KuiAutoPlay::DoNgaMiBuff()
{
	//Chech if Player is Nga Mi here...
	if (m_nNMBuffCount >= MAX_NMBF_COUNT)						// NM Stop Buffing
	{
		m_bDoingBuffNM = false;
	}

	int nCurHP = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLife;
	int nMaxHP = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLifeMax;

	int buffPercent = g_Atoui((char*)m_NMBuffEdit->getText());
	if (buffPercent && m_nNMBuffCount >= MAX_NMBF_COUNT)
	{
		// Nga Mi Bufff
		if (nMaxHP == 0)
			nMaxHP = 100;
		if (nCurHP * 100 / nMaxHP < buffPercent)
		{	//Self Buff
			if (NGAMY_BUFF_SKILLID > 0 && NGAMY_BUFF_SKILLID < MAX_SKILL)
			{
				ISkill* pOrdinSkill = g_SkillManager.GetSkill(NGAMY_BUFF_SKILLID, 1);
				if (pOrdinSkill && !pOrdinSkill->IsAura())
				{
					if (g_pCoreShell)
					{
						Player[CLIENT_PLAYER_INDEX].SetRightSkill(NGAMY_BUFF_SKILLID);
						g_pCoreShell->UseSkill(0, 0, NGAMY_BUFF_SKILLID, 1);
					}
				}
			}

			//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_skill, NGAMY_BUFF_SKILLID, -1, Player[CLIENT_PLAYER_INDEX].m_nIndex);
			//SendClientCmdSkill(NGAMY_BUFF_SKILLID, -1, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_dwID);

			m_bDoingBuffNM = TRUE;
			m_nNMBuffCount = 0;
		}
		else if (m_NMBuffToDoiCK->IsButtonChecked() || m_NMBuffCK->IsButtonChecked())
		{
			//Team Buff
			int i, j, nNpcX, nNpcY, nPlayerX, nPlayerY, dZ;
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nPlayerX, &nPlayerY, &dZ);

			for (i = 2; i < MAX_NPC; i++)
			{
				// Search for the target Npc
				if (Npc[i].m_Index <= 0)
					continue;
				
				if (!Npc[i].Name || Npc[i].Name[0] == '\0')//cpu x86 không tìm đc npc
					continue;
					
				if (Npc[i].m_Kind != kind_player)
					continue;

				Npc[i].GetMpsPos(&nNpcX, &nNpcY, &dZ);
				dZ = g_ScenePlaceVN.__distance(nPlayerX, nPlayerY, nNpcX, nNpcY);
				if (dZ > NGAMY_BUFF_RADIUS)
					continue;

				nCurHP = Npc[i].m_CurrentLife;
				nMaxHP = Npc[i].m_CurrentLifeMax;
				if (nMaxHP == 0)
					nMaxHP = 100;

				if (nCurHP * 100 / nMaxHP < buffPercent)
				{
					if (m_NMBuffToDoiCK->IsButtonChecked())
					{
						for (j = 0; j <= g_Team[0].m_nMemNum; j++)
						{
							if (g_Team[0].m_nMember[j] == Npc[i].m_dwID)
							{
							again:
								//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_skill, NGAMY_BUFF_SKILLID, -1, Npc[i].m_Index);
								//SendClientCmdSkill(NGAMY_BUFF_SKILLID, -1, Npc[i].m_dwID);
								if (NGAMY_BUFF_SKILLID > 0 && NGAMY_BUFF_SKILLID < MAX_SKILL)
								{
									ISkill* pOrdinSkill = g_SkillManager.GetSkill(NGAMY_BUFF_SKILLID, 1);
									if (pOrdinSkill && !pOrdinSkill->IsAura())
									{
										if (g_pCoreShell)
										{
											Player[CLIENT_PLAYER_INDEX].SetRightSkill(NGAMY_BUFF_SKILLID);
											g_pCoreShell->UseSkill(0, 0, NGAMY_BUFF_SKILLID, 1);
											Npc[i].m_CurrentLife = Npc[i].m_CurrentLifeMax;
										}
									}
								}
								m_bDoingBuffNM = TRUE;
								m_nNMBuffCount = 0;
								break; //for j
							}
						} // end of for j
					}
					else
					{
						if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentCamp != Npc[i].m_CurrentCamp)
							continue;
						else
							goto again;
					}
				}

				if (m_nNMBuffCount == 0)
					break; //for i
			} // end of for i
		}
	}
}

bool KuiAutoPlay::UseTDP(bool enable)
{
	if (!enable)
	{
		Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
		return false;
	}

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode == 0)
		return false;

	ItemPos    Pos;
	PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();

	while (pItem)
	{
		if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
			(Item[pItem->nIdx].GetGenre() == item_townportal ||
			Item[pItem->nIdx].GetParticular() == 162 && Item[pItem->nIdx].GetGenre() == item_mine ||
			Item[pItem->nIdx].GetParticular() == 163 && Item[pItem->nIdx].GetGenre() == item_mine ||
			Item[pItem->nIdx].GetParticular() == 164 && Item[pItem->nIdx].GetGenre() == item_mine
			))
		{
			g_BadObjs.Reset();//phu ve se riset bien
			
			Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
			Pos.nPlace = pItem->nPlace;
			Pos.nX = pItem->nX;
			Pos.nY = pItem->nY;
			Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
			m_PortalTime = MAX_WAIT_COUNT;
			return true;
		}
		pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();

	}
	Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = FALSE;
	return false;
}

void KuiAutoPlay::VLRecover()
{
	KUiPlayerRuntimeInfo	Info;
	memset(&Info, 0, sizeof(KUiPlayerRuntimeInfo));
	g_pCoreShell->GetGameData(GDI_PLAYER_RT_INFO, (long)&Info, 0);
	int sl;
	
	//auto tu bat f9 
/*	int nPk = g_pCoreShell->GetGameData(GDI_PK_SETTING, 0, 0);
	if (nPk != 1 && m_FightPlayerCK->IsButtonChecked())
		g_pCoreShell->OperationRequest(GOI_PK_SETTING, 0, 1);
*/

	if (m_PortalTime)
		m_PortalTime--;

	if (m_PortalTime < 0)
		m_PortalTime = 0;
	
	//Tu su dung tien thao lo
	if (m_TDUseTTLCK->IsButtonChecked())
	{
		int nRet = 0;
		if (m_uTTLTime)
			m_uTTLTime--;

		if (m_uTTLTime <= 0)
		{
			KStateNode* pNode = (KStateNode*)Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_StateSkillList.GetHead();
			while (pNode)
			{
				if (pNode->m_SkillID == 440)
				{
					m_uTTLTime = 30 * 60;
					return;
				}
				pNode = (KStateNode*)pNode->GetNext();
			}
			m_uTTLTime = 0;
		}
		if (!m_uTTLTime)
		{
			ItemPos    Pos;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			while (pItem)
			{
				if (pItem && (Item[pItem->nIdx].GetParticular() == 64 || Item[pItem->nIdx].GetParticular() == 253 || Item[pItem->nIdx].GetParticular() == 254))
				{
					Pos.nPlace = pItem->nPlace;
					Pos.nX = pItem->nX;
					Pos.nY = pItem->nY;
					Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
					nRet = 1;
					break;

				}
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
			}
			if (nRet)
				m_uTTLTime = MAX_USE_TTL;
		}
	}
	
/*	//mua sinh luc edit checkbox
	if (atoi(pBuyBloodEditBox->getText()) > 0 && m_AIBuyLifeCK->IsButtonChecked())
	{
		sl = NeedNum(1);

		if (!m_PortalTime)
		{
			int nRet = 0;

			if (sl >= atoi(pBuyBloodEditBox->getText()))
			{
				char buffer[128];
				t_sprintf(buffer, "Auto: Mua binh sinh luc dang bat: %d/%s tu phu", sl,pBuyBloodEditBox->getText());
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
				nRet = UseTDP(true);
			}
			if (nRet)
				m_PortalTime = MAX_WAIT_COUNT;
		}
	}
*/

	//Tự phù sinh lực %
	if(m_TPLifeLessCK->IsButtonChecked())
	{
		int TPLifeEdit = g_Atoui((char*)m_TPLifeEdit->getText());

		if ((TPLifeEdit && (Info.nLife * MAX_PERCENT / Info.nLifeFull) < TPLifeEdit))
		{ 
			if (m_PortalTime <= 0) 
			{
				int nRet = 0;
				char buffer[128];
				t_sprintf(buffer, "Auto: Sinh lực dưới phần trăm máu %d/%d tự phù !", Info.nLife * MAX_PERCENT / Info.nLifeFull, TPLifeEdit);
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
				nRet = UseTDP(true);

				if (nRet)
					m_PortalTime = MAX_WAIT_COUNT;
			}
		}
	}
	//tự phù hết bình sinh lực
	if(m_TPLifeCK->IsButtonChecked())
	{
			int curNum = 0;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			while (pItem != NULL)
			{
				if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
					(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_blood || 
					Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both)))
					{
						curNum += Item[pItem->nIdx].GetStackNum();
					}
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
			};
			
			if (m_PortalTime <= 0) 
			{
				int nRet = 0;
				if (curNum <= 0)
				{
					char buffer[128];
					t_sprintf(buffer, "Auto: Hết bình sinh lực còn %d bình tự phù !", curNum);
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
					nRet = UseTDP(true);
				}
				if (nRet)
					m_PortalTime = MAX_WAIT_COUNT;
			}
	}
	//Tự phù hết bình nội lựuc
	if(m_TPManaCK->IsButtonChecked())
	{
			int curNum = 0;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			while (pItem != NULL)
			{
				if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
					(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_mana
						|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both)))
					{
						curNum += Item[pItem->nIdx].GetStackNum();
					}
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
			};
			
			if (m_PortalTime <= 0) 
			{
				int nRet = 0;
				if (curNum <= 0)
				{
					char buffer[128];
					t_sprintf(buffer, "Auto: Hết bình nội lực còn %d bình tự phù !", curNum);
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
					nRet = UseTDP(true);
				}
				if (nRet)
					m_PortalTime = MAX_WAIT_COUNT;
			}
	}


	//bom sinh luc
	if(m_LifeChecker->IsButtonChecked())
	{
		int LifeEdit1 = g_Atoui((char*)m_LifeEdit1->getText());
		int LifeEdit2 = g_Atoui((char*)m_LifeEdit2->getText());
		int LifeEdit3 = g_Atoui((char*)m_LifeEdit3->getText());
		
		if ((LifeEdit1 && (Info.nLife * MAX_PERCENT / Info.nLifeFull) < LifeEdit1) || 
			(LifeEdit2 && (Info.nLife * MAX_PERCENT / Info.nLifeFull) < LifeEdit2)) 
		{  													
			if (m_uLifeTime > 0)
				m_uLifeTime--;

			if (m_uLifeTime <= 0) 
			{
					ItemPos    Pos;
					PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
					while (pItem)
					{
						if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
							(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_blood
								|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both)))
						{
							Pos.nPlace = pItem->nPlace;
							Pos.nX = pItem->nX;
							Pos.nY = pItem->nY;
							Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
							break;
						}
						pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
					}
				// Chuyển LifeEdit3 từ mili-giây sang số frame (60 FPS)
				m_uLifeTime = (LifeEdit3 * 60) / 1000;  
				if (m_uLifeTime < 1) m_uLifeTime = 1; // Đảm bảo không bị 0
			}
		}
	}
/*
	//mua mana edit ve checkbox
	if (atoi(pBuyManaEditBox->getText()) > 0 && m_AIBuyManaCK->IsButtonChecked())
	{
		sl = NeedNum(2);

		if (!m_PortalTime)
		{
			int nRet = 0;

			if (sl >= atoi(pBuyManaEditBox->getText()))
			{
				char buffer[128];
				t_sprintf(buffer, "Auto: Mua Binh Mana het %d/%s tu phu", sl,pBuyManaEditBox->getText());
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
				nRet = UseTDP(true); //
			}
			if (nRet)
				m_PortalTime = MAX_WAIT_COUNT;
		}
	}
*/	
	//bom mana
	if(m_ManaChecker->IsButtonChecked())
	{
		int ManaEdit1 = g_Atoui((char*)m_ManaEdit1->getText());
		int ManaEdit2 = g_Atoui((char*)m_ManaEdit2->getText());
		int ManaEdit3 = g_Atoui((char*)m_ManaEdit3->getText());
		
		if ((ManaEdit1 && (Info.nMana * MAX_PERCENT / Info.nManaFull) < ManaEdit1) || 
			(ManaEdit2 && (Info.nMana * MAX_PERCENT / Info.nManaFull) < ManaEdit2)) 
		{  													
			if (m_uManaTime > 0)
				m_uManaTime--;

			if (m_uManaTime <= 0) 
			{
				
				ItemPos    Pos;
				PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
				while (pItem)
				{
					if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
						(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_mana
							|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both)))
						{
							Pos.nPlace = pItem->nPlace;
							Pos.nX = pItem->nX;
							Pos.nY = pItem->nY;
							Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
			
							break;
						}
						pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();

				}
				// Chuyển ManaEdit3 từ mili-giây sang số frame (60 FPS)
				m_uManaTime = (ManaEdit3 * 60) / 1000;  
				if (m_uManaTime < 1) m_uManaTime = 1; // Đảm bảo không bị 0
			}									
																	
		}
		
	}
	

	if (atoi(pBuyAntidoteEditBox->getText()) > 0 && m_TDUseGiaiDocCK->IsButtonChecked())
	{
		sl = NeedNum(3);
		if (!m_PortalTime)
		{
			int nRet = 0;
			if (sl >= atoi(pBuyAntidoteEditBox->getText()))
			{
				char buffer[128];
				t_sprintf(buffer, "Auto: Mua Binh Giai doc dang bat: %d/%s tu phu", sl,pBuyAntidoteEditBox->getText());
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
				nRet = UseTDP(true);
			}
			if (nRet)
				m_PortalTime = MAX_WAIT_COUNT;
		}
	}
	
	//tự dùng giải độc
	if(m_TDUseGiaiDocCK->IsButtonChecked())
	{
		if (m_uPoisonTime)
			m_uPoisonTime--;

		if (m_uPoisonTime < 0)
			m_uPoisonTime = 0;

		if (!m_uPoisonTime)
		{
			int nRet = 0;
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_PoisonState.nTime > 0)
			{
				ItemPos    Pos;
				PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
				while (pItem)
				{
					if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
						(Item[pItem->nIdx].GetGenre() == item_medicine && Item[pItem->nIdx].GetDetailType() == medicine_antipoison))
					{
						Pos.nPlace = pItem->nPlace;
						Pos.nX = pItem->nX;
						Pos.nY = pItem->nY;
						Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
						nRet = 1;
						break;
					}
					pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();

				}

			}//nRet = g_pCoreShell->OperationRequest(GOI_AUTO_COMMAND,32,false); // Dung giai doc
			else
				nRet = 0;

			if (nRet)
				m_uPoisonTime = LIFE_TIME_DISTANCE_DEFAULT;
		}
	}
	//do hu tu phu
	if(m_TPDmgEqCK->IsButtonChecked())
	{
			int TPDmgEqEdit = g_Atoui((char*)m_TPDmgEqEdit->getText());
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
				while (pItem != NULL)
				{
					if (pItem && (pItem->nPlace == pos_equip))
					{
						if (Item[pItem->nIdx].GetDurability() != -1)
						{
							if (Item[pItem->nIdx].GetDurability() <= TPDmgEqEdit) //vi du < 5
							{
								
								if (!m_PortalTime)
								{
									int nRet;

									if (Item[pItem->nIdx].GetDurability() <= TPDmgEqEdit)
									{
										char buffer[128];
										t_sprintf(buffer, "Auto: Trang bị độ bền dưới %d/%d tự phù!", Item[pItem->nIdx].GetDurability(), TPDmgEqEdit);
										Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
										nRet = UseTDP(true);
									}
									else
									{
										nRet = 0;
									}
									if (nRet)
										m_PortalTime = MAX_WAIT_COUNT;
								}
								
								
							}
						}
					}
					pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				};
		}
	
	
	CheckInventory();
	//Nga Mi Buff
	if (Player[CLIENT_PLAYER_INDEX].m_cFaction.m_nCurFaction == 4)
		DoNgaMiBuff();

		DoSkillBuff();

	m_nNMBuffCount++;

}
void KuiAutoPlay::CheckInventory()
{
	if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode)
		return;
	
	static int nTimerCount = 0;
	nTimerCount++;// 1/30s cong 1 lan
	if (nTimerCount % (30 * 60 * 5) == 0) 
		return; // 5p check 1 lan

	//sprintf(nFilePath, SCHEME_INI_AUTO_SETING, g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
	//nAutoNeiGua.Load(nFilePath, TRUE);
	//char nSprName[128] = { 0 };
	//nAutoNeiGua.GetInteger("AAAA", "FullMoney", "50", nSprName, sizeof(nSprName));
	//int m_Money;
	//nAutoNeiGua.GetInteger("AAAA", "FullMoney", 0, &m_Money);
	//char buffer[128];
	//t_sprintf(buffer, "Auto2: > %s van tu tho dia phu", FullMoney->getText());
	//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
	//nAutoNeiGua.Save(nFilePath);
	//nAutoNeiGua.Clear();
	
	//Check Money
/*	if (atoi(FullMoney->getText()) > 0 && Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_equipment) > atoi(FullMoney->getText()) * 10000 && !m_PortalTime)
	{
		char buffer[128];
		t_sprintf(buffer, "Auto: > %s van tu tho dia phu", FullMoney->getText());
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
		UseTDP(true);
		m_PortalTime = MAX_WAIT_COUNT;
		return;
	}
*/
	//Check Full Room
	if(m_TPFullResposCK->IsButtonChecked())
	{
		if (atoi(selected_Respos.c_str()))
		{
			POINT itmPos;
			BOOL bHaveRoom = 0;
			switch (atoi(selected_Respos.c_str()))
			{
			case 1:
				bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(1, 1, &itmPos);
				break;
			case 2: // Do 2 o
				bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(2, 1, &itmPos);
				if (bHaveRoom) bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(1, 2, &itmPos);;
				break;
			case 3: // Do 3 o
				bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(1, 3, &itmPos);
				break;
			case 4: // Do 4 o
				bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(2, 2, &itmPos);
				break;
			case 6: // Do 6 o
				bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(2, 3, &itmPos);
				break;
			}
			bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(1, 1, &itmPos);
			if (!bHaveRoom && !m_PortalTime)
			{
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Auto: Hành trang hết chỗ tu phu");
				UseTDP(true);
				m_PortalTime = MAX_WAIT_COUNT;
			}
		}
	}

}

//Nhat do tim
void KuiAutoPlay::SearchObj(int nRange)
{
	static int curTime = 0;
	int nIndexMin = 0;
	BOOL bPicked = FALSE;
	int dZ, dMin = nRange;
	int nPlayerX, nPlayerY, Mmap;

	//g_ScenePlace.GetMapPos(&nPlayerX, &nPlayerY);
	 // Lấy vị trí hiện tại của người chơi
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nPlayerX, &nPlayerY, &Mmap);
	static int nTimeCount = 0;

	nTimeCount++;
	// Nếu đang nhặt hoặc đã qua 150 lần quét, chuyển về trạng thái idle
	if (m_nStatus == status_pickup || (m_nStatus == status_dontmiss && nTimeCount % 150 == 0))
	{
		m_nStatus = status_idle;
	}

	// Duyệt qua toàn bộ danh sách Object
	for (int i = 1; i < MAX_OBJECT; i++)
	//int SeachObject = GetNearObjectArray();
	//for (int i = 1; i < SeachObject; i++)
	{
		
		if (i <= 0 || !Object_[i].m_szName || Object_[i].m_szName[0] == '\0') 
		continue;

	    //CCLOG("DEBUG NHAT DO: Name: %s [id %d]  ", Object_[i].m_szName, i);
		
		dZ = CheckObj(Object_[i], nPlayerX, nPlayerY);
		if (dZ <= 0) 
		{
          //  CCLOG("DEBUG NHAT DO: BỎ QUA OBJECT [%d] - dZ: %d", i, dZ);
			continue;	// Obj is NOTFOUND or INVALID
		}

		if (dZ < PLAYER_PICKUP_DISTANCE)
		{
			
			curTime = 0;
			g_BadObjs.Push(Object_[i].m_nItemDataID, Object_[i].m_nID); //luu id vat pham da nhat khong nhat lai
			Player[CLIENT_PLAYER_INDEX].PickUpObj(i);
			m_nStatus = status_idle; //nhat xong tra ve trang thai mac dinh danh
			bPicked = FALSE;
            //CCLOG("DEBUG NHAT DO: NHẶT ĐỒ: Name: %s ID %d, DataID %d, dZ: %d", translate(Object_[i].m_szName).c_str(), Object_[i].m_nID, Object_[i].m_nItemDataID, dZ);
			if (m_KhongBoSotCK->IsButtonChecked() && (nTimeCount % 80 > 10))
			{
                //CCLOG("DEBUG NHAT DO: CHUYỂN TRẠNG THÁI -> status_pickup");
				m_nStatus = status_pickup;
				return;
			}
		}
		if (dZ < dMin) 
		{
			dMin = dZ;
			nIndexMin = i;
		}
		
		if (!bPicked && nIndexMin) // FOUND an Object but TOO FAR
		{
			if (dMin >= PLAYER_PICKUP_DISTANCE && (m_KhongBoSotCK->IsButtonChecked() || Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_stand))
			{
				curTime++;
				if (curTime > MAX_WAIT_COUNT)
				{
					//CCLOG("DEBUG NHAT DO: QUÁ THỜI GIAN CHỜ -> BỎ OBJECT ID %d, dZ: %d", Object_[nIndexMin].m_nID, dMin);
					g_BadObjs.Push(Object_[nIndexMin].m_nItemDataID, Object_[nIndexMin].m_nID);
					curTime = 0;
					m_nStatus = status_idle;
					BOOL bPicked = TRUE;
					return;
				}

				int nObjX, nObjY;
				Object_[nIndexMin].GetMpsPos(&nObjX, &nObjY);
				g_ScenePlaceVN.MoveTo(nObjX, nObjY);
				m_nStatus = status_dontmiss;
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
				//CCLOG("DEBUG NHAT DO: DI CHUYỂN ĐẾN OBJECT [%d] tại (%d, %d) - dZ: %d", nIndexMin, nObjX, nObjY, dMin);
			}
		}
	}
}

//Nhat do check
int KuiAutoPlay::CheckObj(KObj pObj, int nPlayerX, int nPlayerY)
{
	//CCLOG("KuiAutoPlay::CheckObj: Name: %s m_nItemDataID: %d nPlayerX: %d,nPlayerY: %d", pObj.m_szName, pObj.m_nItemDataID, nPlayerX, nPlayerY);
	POINT ptItem;
	int nObjX, nObjY, dZ;
	int nWidth, nHeight, nSize;

	if (pObj.m_nID == -1) return 0;
	if (pObj.m_nKind != Obj_Kind_Money && pObj.m_nKind != Obj_Kind_Item) return 0;
	if (pObj.m_nKind == Obj_Kind_Money && !m_TienDacPhamCK->IsButtonChecked()) return 0; // Ko nhat tien
	if (pObj.m_nKind == Obj_Kind_Item)
	{
		if (pObj.m_nDataID == 18 || pObj.m_nDataID == 20) return 0; // Mau, mana rom
		if ((pObj.m_nDataID > 37 || pObj.m_nDataID == 19) && !m_TienDacPhamCK->IsButtonChecked()) return 0; // Ko nhat dac pham
		nWidth = pObj.m_nItemWidth;
		nHeight = pObj.m_nItemHeight;
		nSize = nWidth * nHeight;

		if (pObj.m_nDataID < 38 && pObj.m_nDataID != 19) // Vu khi, trang bi 
		{
			char str[256] = { 0 };

			//t_sprintf(str, "%s", translate(strCoreInfo["PickUpEquip1"].c_str()).c_str());
			//if (strcmp(selected_PickUpEquip.c_str(), str) == 0) return 0; // Ko nhat VK & TB
			if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode || m_KhongNhatTBCK->IsButtonChecked()) return 0;

			//if (!pObj.m_nColorID) return 0; // Ko nhat trang bi trang

			/*t_sprintf(str, "%s", translate(strCoreInfo["PickUpEquip5"].c_str()).c_str());
			if (strcmp(selected_PickUpEquip.c_str(), str) != 0 && !pObj.m_nColorID) return 0; // Ko nhat trang bi trang

			t_sprintf(str, "%s", translate(strCoreInfo["NumAttribute7"].c_str()).c_str());
			if (strcmp(selected_NumAttribute.c_str(), str) == 0 && pObj.m_nColorID == 4) return 0; // Ko nhat trang bi tim

			t_sprintf(str, "%s", translate(strCoreInfo["PickUpEquip2"].c_str()).c_str());
			if (strcmp(selected_PickUpEquip.c_str(), str) == 0 && nSize > 2 && nWidth > 1) return 0; // Ko nhat do > 2,3,4 o*/
		}
		if (!m_bGetCNHK && strstr(pObj.m_szName, "Cẩm nang hoàng kim")) return 0;
		if (IsInBlackList(pObj.m_szName)) return 0; // Ko nhat trong BlackList
		if (m_bNeedFilter && g_BadObjs.IsBadObj(pObj.m_nItemDataID, pObj.m_nID))
		{
			// Kiểm tra thời gian đã qua 10 phút chưa
			time_t now = time(NULL);
			
			char timeNowStr[20], lastResetTimeStr[20];

			// Chuyển đổi thời gian thành chuỗi để dễ debug
			//strftime(timeNowStr, sizeof(timeNowStr), "%Y-%m-%d %H:%M:%S", localtime(&now));
			//strftime(lastResetTimeStr, sizeof(lastResetTimeStr), "%Y-%m-%d %H:%M:%S", localtime(&m_LastResetTime));
 
			//CCLOG("AUTO PLAY NHAT DO: Thoi gian hien tai: %s", timeNowStr);
			//CCLOG("AUTO PLAY NHAT DO: Thoi gian lan reset truoc: %s", lastResetTimeStr);
			
			if (difftime(now, m_LastResetTime) >= 3 * 60) // phút
			{
				//CCLOG("AUTO PLAY NHAT DO: Da reset m_LastResetTime: %d ", m_LastResetTime);
				g_BadObjs.Reset();
				m_LastResetTime = now; // Cập nhật lại mốc thời gian mới
			}
			
			return 0; // Ko nhat lai vat pham cu
		}
		if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(nWidth, nHeight, &ptItem)) return 0;
	}
	pObj.GetMpsPos(&nObjX, &nObjY);
	dZ = g_ScenePlaceVN.__distance(nPlayerX, nPlayerY, nObjX, nObjY);
	return dZ;
}
//loc do
bool KuiAutoPlay::FilterItems()
{
	//CCLOG("KuiAutoPlay::FilterItems: ");
	PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();

	while (pItem != NULL)
	{
		if (pItem->nPlace == pos_equiproom)
		{
			BOOL bMatch = TRUE; //fix item lock vvv
			if(Item[pItem->nIdx].GetDetailType() < equip_horse)
			{
				if (Item[pItem->nIdx].GetLockItem()->IsLockItem() || Item[pItem->nIdx].GetIsDrop() || m_AIBanRacCK->IsButtonChecked() || //kich hoat ban rac se k vut do
					Item[pItem->nIdx].IsGold() || Item[pItem->nIdx].IsPlatina()) 
				{
					bMatch = FALSE;
				}
			}
	
			if (bMatch && KeepTheItem(pItem->nIdx) == keep_nothing)
			{
				ThrowItem(pItem->nIdx);
				return TRUE;
			}
		}
		pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
	}
	return false;
}
int KuiAutoPlay::KeepTheItem(int nItemIdx, BOOL bForSelling)
{
	//CCLOG("KuiAutoPlay::KeepTheItem: nItemIdx: %d ,bForSelling: %d", nItemIdx, bForSelling);
	//Item[nItemIdx]
	int nItemSize;
	if (Item[nItemIdx].GetGenre() != item_equip) return keep_not_equip;
	if (Item[nItemIdx].GetIsDrop()) return keep_locked_equip;
	if (Item[nItemIdx].IsGold() || Item[nItemIdx].IsPlatina()) return keep_locked_equip;
	if (Item[nItemIdx].IsPurple())
	{
		if (!bForSelling) return keep_violet_equip;
		{
			//if(Item[nItemIdx].GetPoint() > comboBox_KeepNumAttribute->GetCurSelectedIndex())return keep_violet_equip; -- this is correct code
			/*int nMagicLine = 0;
			while (nMagicLine < 6)
			{
				if (pItem->m_MagicLevel[nMagicLine] == 0)
					break;
				if (pItem->m_MagicLevel[nMagicLine] != 0xFFFF)
					return keep_violet_equip;
				nMagicLine++;
			}
			if (nMagicLine > m_nVioletLine) return keep_violet_equip;*/
		}
	}
	//if (ComAttr.nSpecialType > 2) return keep_special_equip;

	//Trang suc dong 1 2 3 4
	/*if (atoi(pRingNumAttrEditBox->getText()) > 0 || atoi(pJewryNumAttrEditBox->getText()) > 0)
	{
		int nMagicLine = 0;
		while (nMagicLine < 6 && Item[nItemIdx].getaryMagicAttrib(nMagicLine).nAttribType > magic_item_begin)
			nMagicLine++;
		if (Item[nItemIdx].GetObjIdx() == 37 && nMagicLine >= atoi(pRingNumAttrEditBox->getText())) return keep_save_ring;
		if (Item[nItemIdx].GetObjIdx() == 36 && nMagicLine >= atoi(pJewryNumAttrEditBox->getText())) return keep_save_lace;
	}*/
	//giu lai trang suc
	/*if (atoi(pRingNumAttrEditBox->getText()) > 0 || atoi(pJewryNumAttrEditBox->getText()) > 0)
	{
		int nMagicLine = 0;
		while (nMagicLine < 6 && Item[nItemIdx].getaryMagicAttrib(nMagicLine).nAttribType > magic_item_begin)
			nMagicLine++;
		if (Item[nItemIdx].GetObjIdx() == 37 && nMagicLine >= atoi(pRingNumAttrEditBox->getText())) return keep_save_ring;
		if (Item[nItemIdx].GetObjIdx() == 36 && nMagicLine >= atoi(pJewryNumAttrEditBox->getText())) return keep_save_lace;
	}*/
	if (m_GiuDayChuyenNgocBoiCK->IsButtonChecked() && atoi(selected_NumAttribute.c_str()))
	{
		int nMagicLine = 0;
		while (nMagicLine < 6 && Item[nItemIdx].getaryMagicAttrib(nMagicLine).nAttribType > magic_item_begin)
			nMagicLine++;
		if (Item[nItemIdx].GetObjIdx() == 37 && nMagicLine >= atoi(selected_NumAttribute.c_str())) return keep_save_ring;
		if (Item[nItemIdx].GetObjIdx() == 36 && nMagicLine >= atoi(selected_NumAttribute.c_str())) return keep_save_lace;
	}
	
	if (Item[nItemIdx].GetDetailType() == equip_mask) return keep_mask_equip;
	if (Item[nItemIdx].GetDetailType() == equip_horse && Item[nItemIdx].GetParticular() >= 5) return keep_good_horse;
	if (IsInRedList(Item[nItemIdx].GetName(), Item[nItemIdx].GetSeries())) return keep_red_item;
	

	//CCLOG("KuiAutoPlay::CheckItemAttrib: bForSelling: %d Price: %s keep_high_price: %d", bForSelling, m_GiuTBGiaCaoEdit->getText(), keep_high_price);
	//nItemSize = Item[nItemIdx].GetWidth() * Item[nItemIdx].GetHeight();
	//level item va gia item
	if (m_GiuTBGiaCaoCK->IsButtonChecked())
	{
		if (atoi(m_GiuTBGiaCaoEdit->getText()) && Item[nItemIdx].GetPrice() > atoi(m_GiuTBGiaCaoEdit->getText()))return keep_high_price;// * nItemSize * 4) return keep_high_price;
	}
	
	//loc level
	//if (atoi(selected_KeepLevel.c_str()) && Item[nItemIdx].GetLevel() > atoi(selected_KeepLevel.c_str())) return keep_high_level;


	//char str[256] = { 0 };					//v.khi & T.bi theo thuoc tinh
	//t_sprintf(str, "%s", translate(strCoreInfo["PickUpEquip3"].c_str()).c_str());
	//if (strcmp(selected_PickUpEquip.c_str(), str) == 0 || bForSelling)
	if (m_LocTrangBiCK->IsButtonChecked() || bForSelling)
		return CheckItemAttrib(&Item[nItemIdx]);
	return keep_nothing;

}
//Loc trang bi theo otp
int KuiAutoPlay::CheckItemAttrib(KItem* pItem)
{ 
	//CCLOG("KuiAutoPlay::CheckItemAttrib: nHandIdx: %s ", pItem->GetName());
	if (pItem->GetGenre() != item_equip) return keep_nothing;
	for (int j = 0; j < 6; j++)
	{
		//if (pItem->getaryMagicAttrib(j).nAttribType <= magic_item_begin) continue;
		//if (pItem->getaryMagicAttrib(j).nAttribType == magic_indestructible_b || pItem->getaryMagicAttrib(j).nAttribType == magic_ignoredefense_p)
		//	return keep_good_attrib1; // Do khong the pha huy, bo qua ne tranh
		//if (pItem->getaryMagicAttrib(j).nAttribType >= magic_steallifeenhance_p && pItem->getaryMagicAttrib(j).nAttribType <= magic_earthskill_v)
		//	return keep_good_attrib2; // Do hut NL/SL, do + ky nang
		
		/*for (int k = 0; k < MAX_ITEM_NAME_AND_ATTRIB && m_KeepItemAttr[k].nAttribValue; k++)
		{	// Check with user options
			if (pItem->getaryMagicAttrib(j).nAttribType == nItemNameAttr[m_KeepItemAttr[k].nIndex].nAttribType && pItem->getaryMagicAttrib(j).nValue[0] > m_KeepItemAttr[k].nAttribValue)
				return keep_good_attrib; // Thuoc tinh do
		}*/
		//CCLOG("DEBUG NHAT DO:%d %d nValue: %d ",j, pItem->getaryMagicAttrib(j).nAttribType, pItem->getaryMagicAttrib(j).nValue[0]);	
		for (int k = 0; k < MAX_ITEM_NAME_AND_ATTRIB; k++) 
		{	
			for (auto editBox : m_AttribValue) 
			{  
				std::string m_nAttribValue = editBox->getText();
				int nAttribValue = m_nAttribValue.empty() ? 0 : std::atoi(m_nAttribValue.c_str()); // Chuyển chuỗi sang số
				int attribTag = editBox->getTag(); // Lấy tag đã gán
				
				if (nAttribValue == 0) 
					continue; // Bỏ qua nếu giá trị nhập vào là 0
				 
				//CCLOG("DEBUG NHAT DO:%d %d nValue: %d ",j, pItem->getaryMagicAttrib(j).nAttribType, pItem->getaryMagicAttrib(j).nValue[0]);
				//CCLOG("DEBUG NHAT DO Nhat: %d nValue: %d", attribTag, quantity);
				
				// Kiểm tra điều kiện
				if (pItem->getaryMagicAttrib(j).nAttribType == attribTag && pItem->getaryMagicAttrib(j).nValue[0] >= nAttribValue)
					return keep_good_attrib; // Thuộc tính tốt, giữ lại
			}
		}
		
	}
	return keep_nothing;
}

bool KuiAutoPlay::ThrowItem(int nHandIdx)
{
	//CCLOG("KuiAutoPlay::ThrowItem: nHandIdx: %d ", nHandIdx);
	if (!nHandIdx) return 0;
	// Check Drop Items
	if (m_bNeedFilter)
	{
		Player[CLIENT_PLAYER_INDEX].AutoAwayItem(Item[nHandIdx].GetID(), false);
		return TRUE;
	}
	return FALSE;
}

//Nhat do va ban do
void KuiAutoPlay::VLCollect()
{
	static int nTimerCount = 0;
	if (!m_AutoPickUpCK->IsButtonChecked())
		return;

	if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode && !m_TrongThanhCK->IsButtonChecked())
		return;
	
	SearchObj(atoi(m_PickUpRangeEdit->getText()));

	char str[256] = { 0 };
	//khong nhat vu khi va trang bi
	//t_sprintf(str, "%s", translate(strCoreInfo["PickUpEquip1"].c_str()).c_str());
	//if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode || strcmp(selected_PickUpEquip.c_str(), str) == 0)
	if (/*!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode ||*/ m_KhongNhatTBCK->IsButtonChecked())
		return;
	//v.khi & T.bi theo thuoc tinh
	//t_sprintf(str, "%s", translate(strCoreInfo["PickUpEquip3"].c_str()).c_str());
	//m_bNeedFilter = strcmp(selected_PickUpEquip.c_str(), str) == 0 || atoi(m_GiuTBGiaCaoEdit->getText()) || atoi(selected_KeepLevel.c_str());
	m_bNeedFilter = m_LocTrangBiCK->IsButtonChecked() || m_GiuTBGiaCaoCK->IsButtonChecked() || m_GiuDayChuyenNgocBoiCK->IsButtonChecked();
	if (!m_bNeedFilter && !m_SapXepHanhTrangCK->IsButtonChecked())
		return; // Ko co nhu cau sap xep, hoac chon loc
	nTimerCount++;

	if (nTimerCount % 15 == 0)
		return; // Check & Arrange Item each 0.5s


	if (nLastNumItem != Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemCount())
	{
		if (m_bNeedFilter)
			if (FilterItems()) //loc do va vut do
				return;

		nLastNumItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemCount();

/*		if (m_SapXepHanhTrangCK->IsButtonChecked())
		{
			PLAYER_SELL_ITEM_COMMAND PlayerSell;
			PlayerSell.ProtocolType = c2s_removeplayer;
			PlayerSell.m_ID = 0;
			PlayerSell.m_ClinetKind = pos_equiproom;
			if (g_pClient)
				g_pClient->SendPackToServer((BYTE*)&PlayerSell, sizeof(PLAYER_SELL_ITEM_COMMAND));
			////ArrangeItems();
		}*/
	}

}

void KuiAutoPlay::ChatNham()
{
	//static short channel = 0;
	//static short nTimeCount = 0;
	//if (nTimeCount++ != 100) return; //% 30 != 15 make it at 3s
	static int m_uLessChat = 0;
	if (strlen(m_ChatNhamEdit->getText()) && (m_ChatTheGioiCK->IsButtonChecked() || m_ChatPhuCanCK->IsButtonChecked()))
	{
		bool AutoChat = false;
		DWORD id = -1; int cost;
		if (m_ChatTheGioiCK->IsButtonChecked())
		{
			AutoChat = true;
			id = 1; cost = 2;
		}
		else if (m_ChatPhuCanCK->IsButtonChecked())
		{
			AutoChat = true;
			id = 2; cost = 0;
		}
		if (AutoChat && atoi(m_ChatNhamSoPhutEdit->getText()) > 0)
		{													
			m_uLessChat++;						 
			//CCLOG("AUTO PLAY CHAT: m_uLessChat: %d id: %d cost: %d", m_uLessChat, id, cost);
			if (m_uLessChat > atoi(m_ChatNhamSoPhutEdit->getText()) * 60 / 0.35f)
			{
				//CCLOG("AUTO PLAY CHAT: Da chat m_uLessChat: %d id: %d cost: %d", m_uLessChat, id, cost);
				char pChatNhamText[512] = {0}; 
				t_sprintf(pChatNhamText, "%s", translateUTF8ToTCVN3(m_ChatNhamEdit->getText()).c_str());
				((KgameWorldVN*)g_GameWorld)->PostGameMessage(id, cost, (char*)pChatNhamText, strlen(pChatNhamText), 0);
				id = 0;
				m_uLessChat = 0;
				AutoChat = false;
			}
		}
		else
		{
			m_uLessChat = 0;
		}
	}
}

void KuiAutoPlay::VLUtil()
{
	ChatNham();
	if (CastStateSkill())//buff chieu ho tro
		return;
}

int DefenceMode(string cbbData)
{
	char str[256] = { 0 };

	t_sprintf(str, "%s", translate(strCoreInfo["SelfPK2"].c_str()).c_str());
	if (strcmp(cbbData.c_str(), str) == 0)
	{
		return 1;
	}

	t_sprintf(str, "%s", translate(strCoreInfo["SelfPK3"].c_str()).c_str());
	if (strcmp(cbbData.c_str(), str) == 0)
	{
		return 2;
	}

	return 0;
}
int GetConquerVal(int nSeries1, int nSeries2)
{
	if (g_nConquerSeries[nSeries1] == nSeries2)
		return 1;
	if (g_nConquerSeries[nSeries2] == nSeries1)
		return 0;
	return 0;
}
//tu ve
void KuiAutoPlay::AutoDefence()
{
	static int nTimerCount = 0;

	nTimerCount++;
	if (nTimerCount % 3 != 1) return;
	//if (!m_bAlwaysF9)
	//{
	//	static int nPKTimeCount = 0;
	//	if (P_PLAYER->m_nPKFlag)
	//		nPKTimeCount++;
	//	else
	//		nPKTimeCount = 0;
	//	if (nPKTimeCount > 600 && nPKTimeCount % 50 == 1 && !m_nEnemyIdx)
	//	{	// 600 ~ 3 minutes
	//		ExecuteScript("Switch('PK',0)");
	//		return;
	//	}
	//}

	int nDefenceMode = DefenceMode(selected_SelfPK.c_str());
	/*if (theQuest.m_bAutoDoQuest &&
		theQuest.m_bGoTrainGetPK &&
		theQuest.m_TongPKOpt.m_bKillOther)
		nDefenceMode = 5;*/

	if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode || !nDefenceMode) return;
	
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentCamp == camp_begin) return;
	
	//Search for Enemies
	int nEnemyIdx[3] = { 0, 0, 0 };
	int nEnemyIndex = 0;
	int nMaxConquer = -1;

	int nNpcX, nNpcY, nPlayerX, nPlayerY, dZ, nRelation, MapID;
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nPlayerX, &nPlayerY, &MapID);

	for (int i = 1; i < MAX_NPC; i++)
	{ 
		//if (!Npc[i].i) continue;
		if (Npc[i].m_CurrentLife <= 0 || Npc[i].m_Kind != kind_player || i == Player[CLIENT_PLAYER_INDEX].m_nIndex) continue;
		if (Npc[i].m_CurrentCamp == camp_begin) continue;
		if (!Npc[i].Name || Npc[i].Name[0] == '\0')//cpu x86 không tìm đc npc
			continue;
		/*if (nDefenceMode == 5 && !strcmp(g_pNpcArray[i]->Name, theQuest.m_TongPKOpt.m_szVictimName))
		{
		if (theQuest.m_nDoQuestStep < 15)
		{
		g_pNpcArray[i]->GetMapPos(&nNpcX, &nNpcY);
		dZ = __distance(nPlayerX, nPlayerY, nNpcX, nNpcY);
		if (dZ > m_nDefenceRange) continue;
		if (g_pNpcArray[i]->m_CurrentCamp == P_PLAYER->m_CurrentCamp)
		{
		KUiPlayerItem thePlayer;
		memset(&thePlayer, 0, sizeof(KUiPlayerItem));
		strcpy(thePlayer.Name, g_pNpcArray[i]->Name);
		thePlayer.uId = g_pNpcArray[i]->m_dwID;
		thePlayer.nIndex = i;
		thePlayer.nData = 1;
		ProcessPeople(&thePlayer, ACTION_REVENGE);
		}
		else
		ExecuteScript("Switch('PK',2)");
		theQuest.m_nDoQuestStep = 15;
		break;
		}
		}*/
		
		nRelation = NpcSet.GetRelation(Player[CLIENT_PLAYER_INDEX].m_nIndex, i);
		if (nRelation == relation_ally) continue;
		if (nRelation == relation_none)
		{
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentCamp == Npc[i].m_CurrentCamp && Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentCamp < camp_free) continue;
			if (Npc[i].m_nPKFlag != 2) continue;
		}
		
		Npc[i].GetMpsPos(&nNpcX, &nNpcY, &MapID);
		dZ = g_ScenePlaceVN.__distance(nPlayerX, nPlayerY, nNpcX, nNpcY);
		if (dZ < m_nDefenceRange)
		{
			if (nDefenceMode == 2 && !m_PortalTime)
			{
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Auto: nDefenceMode == 2 tu phu");
				UseTDP(true);
				m_PortalTime = MAX_WAIT_COUNT;
				return;
			}
			int nConquer = GetConquerVal(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Series, Npc[i].m_Series);
			if (!nEnemyIdx[0])
			{
				nEnemyIdx[0] = i;
				if (nConquer >= nMaxConquer)
				{
					nMaxConquer = nConquer;
					nEnemyIndex = i;
				}
			}
			else if (!nEnemyIdx[1])
			{
				nEnemyIdx[1] = i;
				if (nConquer >= nMaxConquer)
				{
					nMaxConquer = nConquer;
					nEnemyIndex = i;
				}
			}
			else if (!nEnemyIdx[2])
			{
				nEnemyIdx[2] = i;
				if (nConquer >= nMaxConquer)
				{
					nMaxConquer = nConquer;
					nEnemyIndex = i;
				}
				break;
			}
		}
	}

	if (nEnemyIndex)
	{
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = nEnemyIndex;
		m_nLifeOverLook == Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_CurrentLife;//set mau npc 
		m_nEnemyIdx = nEnemyIndex;
		m_nStatus = status_attack;
		
		
		/*int nSkillId = g_pCurPlayer->m_nLeftSkillID;
		if (m_SettingSkills[skill_defence])
			nSkillId = m_SettingSkills[skill_defence];*/
		SetActiveSkill();

		//if (m_bDefHorseMode)
		//{
			//KSkill* pActSkill = (KSkill*)(SKL_BASE_ADD + (nSkillId - 1) * SKL_DATA_SIZE);
			//m_bDownHorse = (BOOL)pActSkill->m_nHorseLimited;
			//if (m_bDownHorse && P_PLAYER->m_bRideHorse)
			//	ExecuteScript(SCK_SHORTCUT_HORSE);
		//}
		int nIsHorse = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse;

		char str[256] = { 0 };

		t_sprintf(str, "%s", translate(strCoreInfo["HorseAuto1"].c_str()).c_str());
		if (strcmp(selected_HorseAuto1.c_str(), str) == 0)
		{
			KSkill* pCurSkill = (KSkill*)g_SkillManager.GetSkill(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, 1);
			if (pCurSkill)
			{
				int nHorse = pCurSkill->GetHorseLimited();
				if (nHorse)
				{
					if (nHorse == 1)
					{
						if (nIsHorse)
							SendClientCmdRide();
					}
					if (nHorse == 2)
					{
						if (!nIsHorse)
							SendClientCmdRide();
					}
				}
			}
		}

		if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPKFlag && nRelation == relation_none)
			g_pCoreShell->OperationRequest(GOI_PK_SETTING, 0, 1);

		//int nX = nEnemyX; //- nPlayerX + 400;
		//int nY =nEnemyY ;//(nEnemyY - nPlayerY) / 2 + 280;
		//int a = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID;
		//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_skill,Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, -1, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx);
		//SendClientCmdSkill(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, -1, Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_dwID);
	}
	else if (m_nEnemyIdx)
	{
		//tu tat pk
		//int nPk = g_pCoreShell->GetGameData(GDI_PK_SETTING, 0, 0);
		//if (nPk)
		//	g_pCoreShell->OperationRequest(GOI_PK_SETTING, 0, 0);
	
		//SetDefSkills(m_SettingSkills[skill_left], 0);
		m_nEnemyIdx = 0;
	}
}

//Tiep can
void KuiAutoPlay::SetActiveSkill()
{
/*	int nSkillMagic = Player[CLIENT_PLAYER_INDEX].GetLeftSkillListidx();
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SetActiveSkill(nSkillMagic);

	int nSkillRange = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius;

	int m_nSkillRange = 0;

	if (m_FightNearCK->IsButtonChecked())
	{
		m_nSkillRange = g_Atoui((char*)m_FightNearEdit->getText());
	}
	else
	{
		m_nSkillRange = 400;//
	}
	
	if (m_nSkillRange > 0) nSkillRange = m_nSkillRange;

	if (nSkillRange < 75)
		nSkillRange = 400;

	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius = nSkillRange;
*/

	int nSkillMagic = Player[CLIENT_PLAYER_INDEX].GetLeftSkillListidx();
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SetActiveSkill(nSkillMagic);

	int nSkillRange = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius;

	int m_nSkillRange = 0;

	if (m_FightNearCK->IsButtonChecked())
	{
		m_nSkillRange = g_Atoui((char*)m_FightNearEdit->getText());
		if (m_nSkillRange > nSkillRange)
			m_nSkillRange = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius;
	}
	else
	{
		m_nSkillRange = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius;//
	}
	
	if (m_nSkillRange > 0) 
	{
		nSkillRange = m_nSkillRange;
		if (nSkillRange < 75)
			nSkillRange = 75;
	}

	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius = nSkillRange;
	
	//CCLOG("Radius: %d",Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius);
	
}

//Qua trinh tan cong
void KuiAutoPlay::ProcessAttack()
{
    int m_nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
    int m_nPeopleIdx = Npc[m_nIndex].m_nPeopleIdx;
	
	//CCLOG("DEBUG AUTO: m_nPeopleIdx: %d nEnemyIdx: %d", m_nPeopleIdx, nEnemyIdx);

	if (m_nPeopleIdx == 0)
	{	
		if (m_nStatus == status_attack && m_QuanhDiemCK->IsButtonChecked())
		{	//dang code
			char szMessage[256] = { 0 };
			t_sprintf(szMessage, "Auto Quanh điểm %d/%d - %s ", m_QuanhDiemX/256, m_QuanhDiemY/512, translate(m_QuanhDiemName.c_str()).c_str());
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SetChatInfo("", szMessage, strlen(szMessage));
			m_nStatus = status_move;	
		}
		return;
	}

	KNpc pEnemy = Npc[m_nPeopleIdx];
	if (!pEnemy.m_Index || pEnemy.m_Doing == do_death || pEnemy.m_Doing == do_revive)
	{
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
		return;
	}

	int nRelation = NpcSet.GetRelation(Player[CLIENT_PLAYER_INDEX].m_nIndex, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx);
	if (nRelation != relation_enemy)
	{
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
		return;
	}
	
	//Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].SetSelected();
	
	if (m_nCount_Attack_OverLook >= MAX_TIME_OVERLOOK && Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_Kind == kind_normal ||
		   m_nCount_Run_OverLook >= MAX_TIME_OVERLOOK && Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_Kind == kind_normal)
	{
		int nX, nY, nRange;
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nX, &nY, &nRange);
		int nIdx = SearchNearestNpc(nX, nY, nRange);
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = nIdx;
		m_nCount_Attack_OverLook = 0;
		m_nCount_Run_OverLook = 0;
		//CCLOG("DEBUG AUTOPLAY:  DOI MUC TIEU");
		return;
	}

	
	int nEnemyX, nEnemyY, nPlayerX, nPlayerY, MapId;

	pEnemy.GetMpsPos(&nEnemyX, &nEnemyY, &MapId);
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nPlayerX, &nPlayerY, &MapId);
	int nDistance = g_ScenePlaceVN.__distance(nEnemyX, nEnemyY, nPlayerX, nPlayerY);
	
	int nWeaponRange = 0;
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetCurActiveWeaponSkill() == 1)
		nWeaponRange = 50;

	if (nDistance + nWeaponRange > Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius)
	{
		int attRadius = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius * 80 / 100;
		int nDestX = nEnemyX - ((attRadius - nWeaponRange - 10) * (nEnemyX - nPlayerX) / nDistance);
		int nDestY = nEnemyY - ((attRadius - nWeaponRange - 10) * (nEnemyY - nPlayerY) / nDistance);
		g_ScenePlaceVN.MoveTo(nDestX, nDestY);
		
		if (Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_Kind == kind_normal)
		{
			m_nCount_Run_OverLook++;
			//CCLOG("DEBUG AUTOPLAY:  CHAY TOI TIM MUC TIEU: ");
		}
	}
	else
	{
		int nIdx = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(Player[CLIENT_PLAYER_INDEX].GetLeftSkill());
		if (nIdx)
		{
			if(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID == nIdx)
			{
			}
			else
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SetActiveSkill(nIdx);
		}

		int distance = NpcSet.GetDistance(Player[CLIENT_PLAYER_INDEX].m_nIndex, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx);	
		int distanceskill = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius;
		
		int m_nDistanceAuto = g_Atoui((char*)m_FightNearEdit->getText());
		int m_nRadiusAuto = g_Atoui((char*)m_RadiusEdit->getText());
		
		if (m_FightNearCK->IsButtonChecked())
		{
			distanceskill = m_nDistanceAuto;
			if (distanceskill > Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius)
				distanceskill = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius;
		}

		if (distance <= distanceskill && distance <= m_nRadiusAuto)
		{
			
			/*		
			int nX = nEnemyX; //- nPlayerX + 400;
			int nY = nEnemyY;//(nEnemyY - nPlayerY) / 2 + 280;
			int nIsHorse = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse;

			char str[256] = { 0 };
			t_sprintf(str, "%s", translate(strCoreInfo["HorseAuto1"].c_str()).c_str());
			KSkill* pCurSkill = (KSkill*)g_SkillManager.GetSkill(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, 1);
			if (pCurSkill)
			{
				int nHorse = pCurSkill->GetHorseLimited();
				if (nHorse)
				{
					if (nHorse == 1)
					{
						if (nIsHorse)
							SendClientCmdRide(); 
					}
					if (nHorse == 2)
					{
						if (!nIsHorse)
							SendClientCmdRide(); 
					}
				}
			}
			*/		
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_skill, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, -1, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx);
			SendClientCmdSkill(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, -1, Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_dwID);

			if (m_nLifeOverLook == Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_CurrentLife)
			{
				if (!m_bOverTarget && Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_Kind == kind_normal)
					m_nCount_Attack_OverLook++;
			}
			else
				m_nCount_Attack_OverLook = 0;
				//CCLOG("DEBUG AUTOPLAY:  m_nLifeOverLook: %d",Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_CurrentLife);
				m_nLifeOverLook = Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_CurrentLife;
		}

	}
}

bool KuiAutoPlay::IsLagTarget(int nIndex)
{
	static DWORD dwLastNpcID = 0;
	static int nLagCount = 0;
	static int nFollowCount = 0;

	for (int i = 0; i < 3; i++)
	{
		if (m_BadNpc[i].m_LifeTime)
			m_BadNpc[i].m_LifeTime--;
		else
			m_BadNpc[i] = 0;
	}

	if (!nIndex)
		return TRUE;

	KNpc* pNpc = &Npc[nIndex];

/*	if (!strcmp(selected_Follow.c_str(), CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_FOLLOW")) && pNpc->m_Kind == kind_player)
	{	//Follow a Player in 800ms only
		if (nFollowCount < 8)
		{
			nFollowCount++;
			return FALSE;
		}
		else
		{
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
			nFollowCount = 0;
			return TRUE;
		}
	}
*/	


	if (m_TheoSauDTCK->IsButtonChecked() && pNpc->m_Kind == kind_player)
	{	
		// Follow a Player in 800ms only
		if (nFollowCount < 8)
		{
			nFollowCount++;
			return FALSE;
		}
		else
		{
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
			nFollowCount = 0;
			return TRUE;
		}
	}

	if (!pNpc->m_Index || pNpc->m_Kind != kind_normal)
	{
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
		return TRUE;
	}
	if (m_OverTargetCK->IsButtonChecked() && pNpc->m_cGold.GetGoldType() > 0)// >= 5 boss gold, < 5 boss xanh
	{
		for (int i = 0; i < 3; i++)
		{
			if (m_BadNpc[i].IsNull())
			{
				m_BadNpc[i].SetValue(pNpc->m_dwID, pNpc->m_CurrentLife);
			}
		}
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
		return TRUE;
	}
	//	if (pNpc->m_cGold.GetIsGold() || pNpc->m_cGold.GetIsGolding())
	//	{
	//		//m_bBossAttacking = TRUE;	//Attacking a BOSS
	////		m_nBossWait = 0;
	//	}
	if (pNpc->m_dwID != dwLastNpcID)
	{
		nLagCount = 0; // new Npc, count from 0
		dwLastNpcID = pNpc->m_dwID;
	}
	if (pNpc->m_CurrentLife >= 0)
	{
		if (pNpc->m_CurrentLife < m_LastNpcLife - 1)
		{	// OK, Npc is dying
			m_LastNpcLife = pNpc->m_CurrentLife;
			nLagCount = 0;
			m_nStatus = status_attack;
			return FALSE;
		}
		else
		{	// Oh, Npc is not hurt
			m_LastNpcLife = pNpc->m_CurrentLife;
			int nLagRunCheck;
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentRunSpeed)
				nLagRunCheck = MAX_LAG_CHECK / Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentRunSpeed;
			else
				nLagRunCheck = MAX_LAG_CHECK / 10;

			int nLagAttCheck = nLagRunCheck;
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Level < 150)
				nLagAttCheck += (ATT_LAG_CHECK - Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Level / 5);
			else
				nLagAttCheck += ATT_LAG_CHECK - 30;
			nLagCount++;

			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_attack && nLagCount < nLagRunCheck && nLagCount > 2)
				nLagCount = nLagRunCheck; //attacking then increase check lag
			if (nLagCount < nLagAttCheck) return 0;
			for (int i = 0; i < 3; i++)
			{
				if (m_BadNpc[i].IsNull())
				{
					m_BadNpc[i].SetValue(pNpc->m_dwID, pNpc->m_CurrentLife);
					break;
				}
			}
		}
	}
	return TRUE;
}

#if defined(__arm__) || defined(__ARM_NEON__)
    // Đây là kiến trúc ARM (có thể là armev7 nếu có ARM_NEON)
#elif defined(__aarch64__)
    // Kiến trúc ARM 64-bit
#elif defined(__i386__)
    // Kiến trúc x86 32-bit
#elif defined(__x86_64__)
    // Kiến trúc x86 64-bit
#endif

#define MAX_MAPLAG_NPC 1 
struct __MapLagNpc
{
	int nMapID;
	int nX, nY;
} 

MapLagNpc[MAX_MAPLAG_NPC] = { {124,51808,104064} };

//Làm mới NPCs
void KuiAutoPlay::RefreshNpcs()
{
	int nNpcX, nNpcY, dZ, MapId;
	memset(m_AliveNpc, 0, sizeof(m_AliveNpc));

	for (int i = 1; i < MAX_NPC; i++)
	{
		if (Npc[i].m_Index <= 0)
			continue;
		
		if (!Npc[i].Name || Npc[i].Name[0] == '\0') //cpu x86 không tìm đc npc 
			continue;
		
		// //CCLOG("DEBUG AUTO: Npc[i].Name: %s i%d-%d",Npc[i].Name, i, Npc[i].m_Index);

		if (Npc[i].m_CurrentLife <= 0 || Npc[i].m_Kind != kind_normal)
			continue;

		KLagNpc lagNpc(Npc[i].m_dwID, Npc[i].m_CurrentLife);
		if (lagNpc == m_BadNpc[0] || lagNpc == m_BadNpc[1] || lagNpc == m_BadNpc[2])
			continue;

		Npc[i].GetMpsPos(&nNpcX, &nNpcY, &MapId);
/*
		if (strcmp(selected_Follow.c_str(), CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_FOLLOW")) || !m_nLeaderIdx) // Dang ko theo sau ai.
		{
			if (!IsNpcInRange(nNpcX, nNpcY))
				continue;
		}
*/		
		if (m_TheoSauDTCK->IsButtonChecked() && m_nLeaderIdx > 0)
		{
			if (!IsNpcInRange(nNpcX, nNpcY))
				continue;
		}
		
		bool bIgnore = 0;
		for (int j = 0; j < MAX_MAPLAG_NPC; j++)
		{
			if (MapLagNpc[j].nMapID == g_ScenePlaceVN.GetSceneID())
			{
				dZ = g_ScenePlaceVN.__distance(nNpcX, nNpcY, MapLagNpc[j].nX, MapLagNpc[j].nY);
				if (dZ < 64)
				{
					bIgnore = TRUE;
					break;
				}
			}
		}
		if (bIgnore) continue;

		m_AliveNpc[i].m_dwID = Npc[i].m_dwID;
		m_AliveNpc[i].m_bIsGold = Npc[i].m_cGold.GetGoldType() > 0;
		m_AliveNpc[i].m_nGoldType = Npc[i].m_cGold.GetGoldType();
		m_AliveNpc[i].m_CurLife = Npc[i].m_CurrentLife;
		m_AliveNpc[i].m_nPosX = nNpcX;
		m_AliveNpc[i].m_nPosY = nNpcY;
		m_AliveNpc[i].m_nNpcSIdx = Npc[i].m_NpcSettingIdx;
	}
}

//Có Npc Trong Phạm Vi Không
bool KuiAutoPlay::IsNpcInRange(int nNpcX, int nNpcY)
{
	int m_nPointRange = g_Atoui((char*)m_PhamViMapEdit->getText());
 
	int dZ;
	POINT ptNpc = { nNpcX, nNpcY };

	if (m_DanhBanDoCK->IsButtonChecked())
	{
		if (g_ScenePlaceVN.m_nMapPoints <= 0)
			return TRUE;

		if (m_nCurNode < 0) return 0;
		dZ = g_ScenePlaceVN.__distance(g_ScenePlaceVN.MapPoints[m_nCurNode].x, g_ScenePlaceVN.MapPoints[m_nCurNode].y, nNpcX, nNpcY);
		if (dZ <= g_ScenePlaceVN.m_nMaxSide / 4) return TRUE;
		//m_bAttackWhenMove is always TRUE
		if (m_nPreNode < 0) return TRUE;
		dZ = g_ScenePlaceVN.__getheight(g_ScenePlaceVN.MapPoints[m_nPreNode], g_ScenePlaceVN.MapPoints[m_nCurNode], ptNpc);
		if (dZ <= g_ScenePlaceVN.MapSides[m_nPreNode][m_nCurNode] / 4) return TRUE;
	}
	else
		if (m_QuanhDiemCK->IsButtonChecked())
		{
			dZ = g_ScenePlaceVN.__distance(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginX, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginY, nNpcX, nNpcY);
			if (dZ <= m_nPointRange)
				return TRUE;
		}
		else
			if (m_DanhTheoToaDoCK->IsButtonChecked())
			{
				if (m_nCurNode < 0) return 0;
				dZ = g_ScenePlaceVN.__distance(g_ScenePlaceVN.m_Nodes[m_nCurNode].x, g_ScenePlaceVN.m_Nodes[m_nCurNode].y, nNpcX, nNpcY);
				if (dZ <= m_nPointRange) return TRUE;
				if (m_DanhQuaiTrenDuongCK->IsButtonChecked())
				{
					if (m_nPreNode < 0) return TRUE;
					dZ = g_ScenePlaceVN.__getheight(g_ScenePlaceVN.m_Nodes[m_nPreNode], g_ScenePlaceVN.m_Nodes[m_nCurNode], ptNpc);
					/*
								if (g_ScenePlace.m_nMaxSide > 0)
								{
									if (dZ <= g_ScenePlace.m_nMaxSide / 4)
										return TRUE;
								}
								else
					*/
					if (dZ <= m_nPointRange) return TRUE;
				}
			}
			else
				return TRUE;

	return FALSE;
}
int KuiAutoPlay::SearchNearestNpc(int nX, int nY, int nRange)
{
	int dZ, dMax = 0;
	int nMinIndex = 0, dMin = nRange;
	int nMinQIndex = 0, dMinQ = nRange;

	BOOL bNoFullLag = (m_BadNpc[0].IsNull() || m_BadNpc[1].IsNull() || m_BadNpc[2].IsNull());

	for (int i = 1; i < MAX_NPC; i++)
	{ 
		if (!m_AliveNpc[i].m_dwID) continue;
		
		if (!Npc[i].Name || Npc[i].Name[0] == '\0')//cpu x86 không tìm đc npc
			continue;
		
		//CCLOG("DEBUG AUTO: Npc[i].Name: %s i%d-%d",Npc[i].Name, i, Npc[i].m_Index);
		
		if (m_AliveNpc[i].m_dwID == m_LastNpcID)
		{
			m_LastNpcID = 0;
			continue;
		}
		dZ = g_ScenePlaceVN.__distance(m_AliveNpc[i].m_nPosX, m_AliveNpc[i].m_nPosY, nX, nY);
		if (dZ >= nRange) continue;

		if (m_OverTargetCK->IsButtonChecked() && m_AliveNpc[i].m_nGoldType == 16 && dZ <= 800)
			return 0;

		if (bNoFullLag)
		{
			/*
			if (theMain.m_bAttackBossFirst && m_AliveNpc[i].m_bIsGold) // Hey, BOSS
			{
				nMinIndex = i;
				break;
			}
			*/
			if (dZ < dMin)
			{
				dMin = dZ;
				nMinIndex = i;
			}
			/*
				if (m_AliveNpc[i].m_nNpcSIdx == theQuest.m_nNpcSIndex)
				{
					if (dZ < dMinQ)
					{
						dMinQ = dZ;
						nMinQIndex = i;
					}
				}
			*/
		}
		else if (dZ > dMax)
		{	//More than 3 lagged mobs
			dMax = dZ;
			nMinIndex = i;
			if (dZ > 128)
				break;
		}
	}
	if (nMinQIndex) nMinIndex = nMinQIndex;
	if (nMinIndex)
	{
		if (m_OverTargetCK->IsButtonChecked() && m_AliveNpc[nMinIndex].m_nGoldType == 16)
			return 0;

		m_LastNpcID = m_AliveNpc[nMinIndex].m_dwID; // Save Last Npc ID
		m_LastNpcLife = m_AliveNpc[nMinIndex].m_CurLife; // Save Last Npc Life
		int nDestX = m_AliveNpc[nMinIndex].m_nPosX;
		int nDestY = m_AliveNpc[nMinIndex].m_nPosY;
		g_ScenePlaceVN.MoveTo(nDestX, nDestY);
	}
	return nMinIndex;
}


//Chien Dau
void KuiAutoPlay::VLAttack()
{
	
	if (CLIENT_PLAYER_INDEX < 0 || CLIENT_PLAYER_INDEX >= MAX_PLAYER) return;
    int nPlayerIdx = Player[CLIENT_PLAYER_INDEX].m_nIndex;
    if (nPlayerIdx < 0 || nPlayerIdx >= MAX_NPC) return;
    if (Npc[nPlayerIdx].m_Index <= 0) return;
	
    if (!m_FightNpcCK || !m_RadiusEdit || !m_TheoSauDTCK ||
        !m_KhoangCachTheoSauEdit || !m_DanhQuaiTrenDuongCK || !m_PhamViMapEdit || !m_DCNgauNhienCK)
        return;

	//nut di chuyen vo hieu hoa k move
	if (((KgameWorldVN*)g_GameWorld)->GetIsRun())
		return;
	
	if (m_bDoingBuff)
		return;
	if (m_bDoingBuffNM)
		return;
	
	// ActiveSkill Adjustment
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius < 75)
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentAttackRadius = 1000;
	
	//Tu ve
	AutoDefence();

	/*if (m_nEnemyIdx)
		return;*/

    bool konisIsFightMode = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode;

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode && m_FightNpcCK->IsButtonChecked())
	{
		if (m_nStatus == status_movefirst || m_nStatus == status_dontmiss)
			return;
		if (m_nStatus == status_move && !m_DanhQuaiTrenDuongCK->IsButtonChecked())
			return;
		//Qua trinh tan cong
		ProcessAttack();

		if (!IsLagTarget(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx))
			return;
		
		RefreshNpcs();

		int nX, nY, nRange;
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nX, &nY, &nRange);

		if (m_QuanhDiemCK->IsButtonChecked())
		{
			int m_nPointRange = g_Atoui((char*)m_PhamViMapEdit->getText());
			if (g_ScenePlaceVN.__distance(nX, nY, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginX, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginY) > m_nPointRange)
				return;
		}

		nRange = g_Atoui((char*)m_RadiusEdit->getText());
		//if (nRange<90)
		//{
		//	nRange = 90;
		//	pXunguaiEditBox->setText("90");
		//}
		//if (nRange>800)
		//{
		//	nRange=800;
		//	pXunguaiEditBox->setText("800");
		//}
		//g_pCoreShell->OperationRequest(GOI_AUTO_COMMAND, 31, nNpcDis);
/*
		if (strcmp(selected_Follow.c_str(), CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_FOLLOW")) != 0)
		{
			if (m_nLeaderIdx == 0)
			{
			}
			else
				if (Npc[m_nLeaderIdx].m_Index > 0)
				{
					Npc[m_nLeaderIdx].GetMpsPos(&nX, &nY, &nRange);
					nRange = g_Atoui((char*)m_KhoangCachTheoSauEdit->getText()) + 75;
				}
		}
*/


		if (m_TheoSauDTCK->IsButtonChecked()) // Nếu đang bật "Theo sau đội trưởng"
		{
			if (m_nLeaderIdx == 0)
			{
				// Có thể để trống hoặc xử lý gì đó nếu cần
			}
			else if (Npc[m_nLeaderIdx].m_Index > 0)
			{
				Npc[m_nLeaderIdx].GetMpsPos(&nX, &nY, &nRange);
				nRange = g_Atoui((char*)m_KhoangCachTheoSauEdit->getText()) + 75;
			}
		}

		if (m_nStatus == status_pickup && nRange > PLAYER_PICKUP_DISTANCE)
			nRange = PLAYER_PICKUP_DISTANCE;

		int nIdx = SearchNearestNpc(nX, nY, nRange);//NpcAI.GetNearestCharacter(relation_enemy,Player[CLIENT_PLAYER_INDEX].m_nIndex,0,nRange);

		int nIsHorse = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse;
		if (nIdx > 0)
		{
			SetActiveSkill();
			char str[256] = { 0 };

			t_sprintf(str, "%s", translate(strCoreInfo["HorseAuto1"].c_str()).c_str());
			if (strcmp(selected_HorseAuto1.c_str(), str) == 0)
			{
				KSkill* pCurSkill = (KSkill*)g_SkillManager.GetSkill(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, 1);
				if (pCurSkill)
				{
					int nHorse = pCurSkill->GetHorseLimited();
					if (nHorse)
					{
						if (nHorse == 1)
						{
							if (nIsHorse)
								SendClientCmdRide();
						}
						if (nHorse == 2)
						{
							if (!nIsHorse)
								SendClientCmdRide();
						}
					}
				}
			}
			else
			{
				t_sprintf(str, "%s", translate(strCoreInfo["HorseAuto2"].c_str()).c_str());
				if (strcmp(selected_HorseAuto1.c_str(), str) == 0)// always down
				{
					if (nIsHorse)
						SendClientCmdRide(); 
				}
				else// always up
				{
					if (!nIsHorse)
						SendClientCmdRide();
				}
			}
			m_nStatus = status_attack;
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = nIdx;

			//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_skill,Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, nX, nY);
			//SendClientCmdSkill(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID, nX, nY);
		}
		else
		{	
			if (!m_DCNgauNhienCK->IsButtonChecked())
				m_nStatus = status_idle;
			else
				if (!nIsHorse && Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_stand)
				{
					Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_sit);
					SendClientCmdSit(TRUE);
				}
		}
	}
}
void KuiAutoPlay::VLMove()
{	
	//nut di chuyen vo hieu hoa k move
	if (((KgameWorldVN*)g_GameWorld)->GetIsRun())
		return;
	
	if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode || m_nStatus == status_dontmiss || m_nEnemyIdx)
		return;
		
	int nPlayerX, nPlayerY, Mmap;
	int nDestX, nDestY, dZ;

	//g_ScenePlace.GetMapPos(&nPlayerX, &nPlayerY);
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nPlayerX, &nPlayerY, &Mmap);
/*
	const char* szLeader = selected_Follow.c_str();
	if (strcmp(szLeader, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_FOLLOW")) == 0)
	{
		m_nLeaderIdx = 0;
	}
	else
	{*/

	if (!m_TheoSauDTCK->IsButtonChecked()) // Nếu KHÔNG check "Theo sau đội trưởng"
	{
		m_nLeaderIdx = 0;
	}
	else
	{	
		int nNpcIdx = NpcSet.SearchID((DWORD)g_Team[0].m_nCaptain);
		const char* szLeader = Npc[nNpcIdx].Name; // tên đội trưởng
		//CCLOG("szLeader: %s", szLeader);
		if (m_nLeaderIdx && (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx == m_nLeaderIdx))
		{
			if (Npc[m_nLeaderIdx].m_Index >= 0)
			{
				Npc[m_nLeaderIdx].GetMpsPos(&nDestX, &nDestY, &Mmap);
				if (g_ScenePlaceVN.__distance(nPlayerX, nPlayerY, nDestX, nDestY) < 1200)
					goto leader;
			}
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
		}
	leader:
		m_nLeaderIdx = 0;

		for (int i = 2; i < MAX_NPC; i++)
		{
			if (Npc[i].m_Index <= 0)
				continue;
			
			if (!Npc[i].Name || Npc[i].Name[0] == '\0')//cpu x86 không tìm đc npc
				continue;
			//CCLOG("DEBUG AUTO: Npc[i].Name: %s i%d-%d",Npc[i].Name, i, Npc[i].m_Index);

			if (strcmp(Npc[i].Name, szLeader))
				continue;

			Npc[i].GetMpsPos(&nDestX, &nDestY, &Mmap);
			dZ = g_ScenePlaceVN.__distance(nPlayerX, nPlayerY, nDestX, nDestY);
			if (dZ < 1200)
			{
				m_nStatus = status_idle;
				m_nLeaderIdx = i;

				if (dZ > g_Atoui((char*)m_KhoangCachTheoSauEdit->getText()))
				{
					Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = i;
					if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse)
						SendClientCmdRide();
					m_nStatus = status_movefirst;
					int nY, nX, nRange;

					Npc[m_nLeaderIdx].GetMpsPos(&nX, &nY, &nRange);
					g_ScenePlaceVN.MoveTo(nX, nY);
					return;
				}
				else
				{
					m_nStatus = status_idle;
				}
			}
		}
	}

	if (m_DCNgauNhienCK->IsButtonChecked())//random
	{
		m_nStatus = status_idle;
		return;
	}

again:


	if (m_QuanhDiemCK->IsButtonChecked())//fix
	{
		nDestX = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginX;
		nDestY = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginY;
	} 
	else
		if (m_DanhTheoToaDoCK->IsButtonChecked())//user's router
		{
			if (m_nCurNode < 0) { g_ScenePlaceVN.GetCurNode(false); m_nStatus = status_movefirst; }
			if (m_nCurNode < 0) return;
			if (!g_ScenePlaceVN.m_Nodes[m_nCurNode].x || !g_ScenePlaceVN.m_Nodes[m_nCurNode].y)
				return;
			nDestX = g_ScenePlaceVN.m_Nodes[m_nCurNode].x;
			nDestY = g_ScenePlaceVN.m_Nodes[m_nCurNode].y;
		}
		else//user's map
		{
			if (g_ScenePlaceVN.m_nMapPoints <= 0) return;
			if (m_nCurNode < 0) { g_ScenePlaceVN.GetCurNode(true); m_nStatus = status_movefirst; }
			if (m_nCurNode < 0) return;
			nDestX = g_ScenePlaceVN.MapPoints[m_nCurNode].x;
			nDestY = g_ScenePlaceVN.MapPoints[m_nCurNode].y;
		}

	if (m_QuanhDiemCK->IsButtonChecked() && m_QuayQuaiCK->IsButtonChecked())
	{
		switch (m_nCurNodeStep)
		{
		case -1:
			m_nCurNodeStep = 0;
		case 0:
			nDestX -= 128 + 32;
			break;
		case 1:
			nDestY -= 128 + 32;
			break;
		case 2:
			nDestX += 128 + 32;
			break;
		case 3:
			nDestY += 128 + 32;
			break;
		case 4:
			nDestX -= 92;
			break;
		case 5:
			nDestY -= 92;
			break;
		case 6:
			nDestX += 92;
			break;
		case 7:
			nDestY += 92;
			break;
		}
	}
	m_nOrgX = nDestX, m_nOrgY = nDestY;
	dZ = g_ScenePlaceVN.__distance(nPlayerX, nPlayerY, nDestX, nDestY);
	if (dZ < 64)
	{
		if (m_QuanhDiemCK->IsButtonChecked() && m_QuayQuaiCK->IsButtonChecked() && ((0 <= m_nCurNodeStep) && m_nCurNodeStep <= 7))
		{
			++m_nCurNodeStep;
			goto again;
		}

		m_nLagCount = 0;
		m_nTotalLagCount = 0;
		switch (m_nStatus)
		{
		case status_movefirst:
		case status_move:
			m_nStatus = status_stand;
			break;

		case status_idle:
			if (m_QuanhDiemCK->IsButtonChecked())//MoveFix
			{
				if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse && Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_stand)
				{
					Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_sit);
					SendClientCmdSit(TRUE);
				}
			}
			else //MoveRoute
				if (m_DanhTheoToaDoCK->IsButtonChecked())//MoveRouter
				{
					if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse && Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_horse))
						SendClientCmdRide(); // Len ngua

					g_ScenePlaceVN.GetNextNode(false);
					m_nStatus = status_move;
				}
				else
				{
					if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse && Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_horse))
						SendClientCmdRide(); // Len ngua

					g_ScenePlaceVN.GetNextNode(true);
					m_nStatus = status_move;
				}
			break;
		}
	}
	else
		if (m_nStatus < status_stand)
		{
			static int nTimeCount = 0;
			nTimeCount++;
			if (nTimeCount % 3 == 1)
			{
				if (g_ScenePlaceVN.IsLagMoving(nPlayerX, nPlayerY, dZ))
				{
					return;
				}
				else
					g_ScenePlaceVN.MoveTo(nDestX, nDestY);
				
				//CCLOG("DEBUG AUTOPLAY: nTimeCount %d",nTimeCount);
				if (nTimeCount > 20)//mac ket 20s se chay
				{
					CCLOG("DEBUG AUTOPLAY: nTimeCount %d",nTimeCount);
					char nMapName[64] = {0};
					int m_Map,m_MapX,m_MapY;
					GetMapInfo(&m_Map, &m_MapX, &m_MapY, nMapName);
					if (m_QuanhDiemMap == m_Map)
					{
						nTimeCount = 0;
						char str[128] = { 0 };
						//自动走向这个坐标
						path.clear();
						int _curNpcIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
						int _mpsX, _mpsY, _mapID;
						Npc[_curNpcIndex].GetMpsPos(&_mpsX, &_mpsY, &_mapID);
						POINT rolePosIndex = { 0,0 };
						POINT destPosIndex = {-1,-1};
						rolePosIndex = g_ScenePlace.checkPos(_mpsX, _mpsY);
						destPosIndex = g_ScenePlace.checkPos(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginX, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginY);
						char szMessage[256] = { 0 };
						t_sprintf(szMessage, "Auto tự động tìm đường về vị trí cũ %d/%d-%s",Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginX/256,Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_OriginY/512,translate( m_QuanhDiemName.c_str()).c_str());
						Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SetChatInfo("", szMessage, strlen(szMessage));
						if (destPosIndex.x == -1 && destPosIndex.y == -1)
						{
							//MessageBox("not find dest pos", "pos");
							t_sprintf(str, "%s", translate(strCoreInfo["MaxMap_Dest_Invalid"].c_str()).c_str());
							ccMessageBox_new(str);
							return;
						}
						g_fp.reSet();
						int k = 0;
						path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));
						if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_isGm == 1)
						{//GM 可以穿越障碍物
							if (path.size())              //如果找到了路径
							{
								findPathState = true;//开始寻路
								g_fp.setFaceBookState(true, true);
								g_fp.setFaceBookStep(0);
								g_fp.setFaceBooktime(0);
							}
						}
						else
						{
							if (path.size() > 1)              //如果找到了路径
							{
								findPathState = true;//开始寻路
								g_fp.setFaceBookState(true, true);
								g_fp.setFaceBookStep(0);
								g_fp.setFaceBooktime(0);
							}
						}
					}
				}
			}
			//g_ScenePlaceVN.MoveTo(nDestX, nDestY);
		}
		else
		{
			m_nLagCount = 0;
			m_nTotalLagCount = 0;
		}
}
//ban item
bool KuiAutoPlay::SellItems()
{
	//CCLOG("KuiAutoPlay::SellItems");	
	PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
	while (pItem != NULL)
	{
		if (pItem->nPlace == pos_equiproom)
		{
			if (IsInSellList(Item[pItem->nIdx].GetName()))
			{
				SendClientCmdSell(Item[pItem->nIdx].GetID());
				return TRUE;
			}

			if (Item[pItem->nIdx].GetGenre() == item_equip)
			{
				if (Item[pItem->nIdx].IsPlatina() || Item[pItem->nIdx].IsGold() || Item[pItem->nIdx].IsPurple())
				{
					//do dac biet
				}
				else
				{
					switch (Item[pItem->nIdx].GetDetailType())
					{
					case equip_mask:
					case equip_horse:
						break;

					default:
						if (KeepTheItem(pItem->nIdx, TRUE) == keep_nothing)
						{
							SendClientCmdSell(Item[pItem->nIdx].GetID());
							return TRUE;
						}
						break;
					}
				}
			}
		}
		pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
	};
	return false;
}
bool KuiAutoPlay::IsInSellList(const char* szItemName)
{
	char szName[64] = "";
	strcpy(szName, szItemName);

	g_StrLower(szName);

	int i = 0;
	while (strlen(m_NeedSell[i]) && i < MAX_AUTO_LIST)
	{
		if (strcmp(szName, m_NeedSell[i]) == 0)
			return TRUE;
		i++;
	}
	return 0;
}
bool KuiAutoPlay::IsInBlackList(const char* szObjName)
{
	char szName[64] = "";
	strcpy(szName, szObjName);

	g_StrLower(szName);

	int i = 0;
	while (strlen(m_szBlackItems[i]) && i < MAX_AUTO_LIST)
	{
		if (strcmp(szName, m_szBlackItems[i]) == 0)
			return TRUE;
		i++;
	}
	return 0;
}
bool KuiAutoPlay::IsInRedList(const char* szItemName, int nSeries)
{
	int i = 0;
	while (strlen(m_RedItems[i].szItemName) && i < MAX_AUTO_LIST)
	{
		if (strcmp(szItemName, m_RedItems[i].szItemName) == 0)
		{
			if (m_RedItems[i].nItemSeries == 5) return TRUE; // ALL Series
			if (m_RedItems[i].nItemSeries == nSeries) return TRUE;
		}
		i++;
	}
	return false;
}
//gui do vao ruong va gui tien
void KuiAutoPlay::GetSaveItems()
{
	//rut tien
	if(m_AIRutTienCK->IsButtonChecked())
	{
		if (atoi(m_AIRutTienEdit->getText()))
		{
			char buff[128];
			t_sprintf(buff,"Auto: Rút tiền: %d vạn !", atoi(m_AIRutTienEdit->getText()));
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buff);
			if (g_pCoreShell)
				g_pCoreShell->OperationRequest(GOI_MONEY_INOUT_STORE_BOX, false, atoi(m_AIRutTienEdit->getText()) * 10000);
		}
	}
	//cat do
	if(m_AICatDoCK->IsButtonChecked())
	{
		PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
		while (pItem != NULL)
		{
			if (pItem->nPlace == pos_equiproom)
			{
				if (Item[pItem->nIdx].GetGenre() == item_equip)
				{
					ItemPos	sItemPos;
					sItemPos.nPlace = pos_equiproom;
					sItemPos.nX = pItem->nX;
					sItemPos.nY = pItem->nY;

					Player[CLIENT_PLAYER_INDEX].ApplyAutoMoveItem(pItem->nIdx, sItemPos, room_repository);
					
					std::string translatedName = translate(Item[pItem->nIdx].GetName());
					char buff[128];
					t_sprintf(buff,"Auto: Đã chuyển %s vào rương chứa!", translatedName.c_str());
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buff);
					/*POINT itmPos; 
					BOOL bHaveRoom = 0;*/
					//bHaveRoom = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_equipment].FindRoom(2, 1, &itmPos);
					return;
				}
			}
			pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
		};
	}

	m_bDoShoping = 0;
	m_bNeedSaveItems = false;
}
//gui tien 
void KuiAutoPlay::GetSaveMoney()
{
	if(atoi(m_AICatTienEdit->getText()) > 0 && m_AICatTienCK->IsButtonChecked())
	{
		int nMoney = 0;
		int nCurMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_equipment);

		if (nCurMoney > atoi(m_AICatTienEdit->getText()))
			nMoney = nCurMoney - atoi(m_AICatTienEdit->getText()) * 10000;
		
		char buff[128];
		t_sprintf(buff,"Auto: Gửi tiền: %d lượng",nMoney);
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buff);
		if (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_MONEY_INOUT_STORE_BOX, true, nMoney);
	}
	
	m_bDoShoping = 0;
	m_bNeedSaveMoney = false;

}
//mua vat pham
void KuiAutoPlay::GetGroceries()
{
	if (m_bDoShoping == 1)
	{
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCDIALOG))
		{
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCDIALOG);
			g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 0);  //ִ�нű�����

			m_bDoShoping = 2;
			return;
		}
		g_ScenePlaceVN.ClickToNpc(npc_Groceries);
	}
	else
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCSHOP))
		{
			if (m_AISuaDoCK->IsButtonChecked())
			{
				PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
				while (pItem != NULL)
				{
					if (pItem && (pItem->nPlace == pos_equip))
					{
						if (Item[pItem->nIdx].GetDurability() != -1)
						{
							if (Item[pItem->nIdx].GetDurability() < Item[pItem->nIdx].GetMaxDurability())
							{
								if (Item[pItem->nIdx].GetRepairPrice() > Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentMoney())
								{
									//khong du tien sua do
									Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Auto: không đủ tiền sửa đồ vui lòng kiểm tra lại");
								}
								else
								{
									SendClientCmdRepair(Item[pItem->nIdx].GetID());
									return;
								}
							}
						}
					}
					pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				};
			}
			//mua TDP
			if (m_AIMuaTDPCK->IsButtonChecked())
			{
				if (NeedNum(4) == 0)
				{
					SendClientCmdBuy(16, pos_equiproom, 0, 0, 0, 0, g_ScenePlaceVN.GetSceneID(), 1); 
				}
			}
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCSHOP);

			m_bNeedGroceries = false;
			m_bDoShoping = 0;
		}
}
//mua thuoc
void KuiAutoPlay::GetPharmacy()
{
	if (m_bDoShoping == 1)
	{
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCDIALOG))
		{
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCDIALOG);
			g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 0); 

			m_bDoShoping = 2;
			return;
		}
		g_ScenePlaceVN.ClickToNpc(npc_Pharmacy);
	}
	else
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCSHOP))
		{
			if (m_bDoShoping == 2)// mua mau
			{
				m_bDoShoping = 3;
				int n = NeedNum(1);
				if (n > 0)
				{
					int nIDNeed = IDNeed(selected_Blood.c_str());
					if (nIDNeed > -1)
					{
						SendClientCmdBuy(nIDNeed, pos_equiproom, 0, 0, 0, 0, g_ScenePlaceVN.GetSceneID(), n); //������������Ϣ��������
						return;
					}
				}
			}
			if (m_bDoShoping == 3)// mua mana
			{
				m_bDoShoping = 4;
				int n = NeedNum(2);
				if (n > 0)
				{
					int nIDNeed = IDNeed(selected_Mana.c_str());
					//CCLOG("KuiAutoPlay::GetPharmacy: NeedNum: %d nIDNeed: %d",NeedNum(2),nIDNeed);
					if (nIDNeed > -1)
					{
						SendClientCmdBuy(nIDNeed, pos_equiproom, 0, 0, 0, 0, g_ScenePlaceVN.GetSceneID(), n); //������������Ϣ��������
						return;
					}
				}
			}
			if (m_bDoShoping == 4)// mua thuoc giai
			{
				m_bDoShoping = 5;
				int n = NeedNum(3);
				if (n > 0)
				{
					int nIDNeed = IDNeed(selected_Antidote.c_str());
					if (nIDNeed > -1)
					{
						SendClientCmdBuy(nIDNeed, pos_equiproom, 0, 0, 0, 0, g_ScenePlaceVN.GetSceneID(), n); //������������Ϣ��������
						return;
					}
				}
			}
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCSHOP);
			
			m_bNeedPharmacy = false;
			m_bDoShoping = 0;
		}
}
int KuiAutoPlay::IDNeed(const char* label)
{
	int nTempInt = 0;
	char nSprName[64];

	do {
		sprintf(nSprName, "BuyItem%d", ++nTempInt);
		if (strCoreInfo.count(nSprName) == 0)
			break;

		char str[256] = { 0 };

		t_sprintf(str, "%s", translate(strCoreInfo[nSprName].c_str()).c_str());

		if (strcmp(label, str) == 0)
		{
			if (!g_ScenePlaceVN.IsCity())
			{
				if (nTempInt <= 2)
					return nTempInt - 1;

				switch (nTempInt)
				{
				case 5:
					nTempInt = 3;
					break;
				case 6:
					nTempInt = 4;
					break;
				case 11:
					nTempInt = 5;
					break;
				case 12:
					nTempInt = 7;
					break;
				default:
					nTempInt = -1;
					break;
				}
			}
			return nTempInt - 1;
		}
	} while (true);

	return -1;
}
int KuiAutoPlay::NeedNum(int Kind)
{
	int curNum = 0;

	switch (Kind)
	{
	case 1:// Mau
	{
		int needNum = atoi(pBuyBloodEditBox->getText());
		if (needNum > 0)
		{
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			while (pItem != NULL)
			{
				/*if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
					(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_blood
						|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both)))*/
				std::string translatedName = translate(Item[pItem->nIdx].GetName());
				//if (strcmp(selected_Blood.c_str(), Item[pItem->nIdx].GetName()) == 0)
				if (selected_Blood == translatedName)
				{
					curNum += Item[pItem->nIdx].GetStackNum();
				}
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();

			};
			if (curNum < needNum)
			{
				needNum -= curNum;
				return needNum;
			}
		}
	}
	break;
	case 2:// Mana
	{

		int needNum = atoi(pBuyManaEditBox->getText());
		if (needNum > 0)
		{
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			while (pItem != NULL)
			{
				/*if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
					(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_mana
						|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both)))*/
				//if (strcmp(selected_Mana.c_str(), Item[pItem->nIdx].GetName()) == 0)
				//{
				//	CCLOG("MMMana:ten trung da chay qua [%s]-[%s]",selected_Mana.c_str(), translate(Item[pItem->nIdx].GetName()).c_str());
				//	curNum += Item[pItem->nIdx].GetStackNum();
				//}
				
				std::string translatedName = translate(Item[pItem->nIdx].GetName());
				//CCLOG("AAMana:ten trung da chay qua [%s]-[%s]",selected_Mana.c_str(), translatedName.c_str());
				if (selected_Mana == translatedName)
				{
					//CCLOG("MMMana: Ten trung da chay qua [%s]-[%s]", selected_Mana.c_str(), translatedName.c_str());
					curNum += Item[pItem->nIdx].GetStackNum();
				} 
				
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
			};
			if (curNum < needNum)
			{
				needNum -= curNum;
				return needNum;
			}
		}
	}
	break;
	case 3:// Thuoc Giai
	{
		int needNum = atoi(pBuyAntidoteEditBox->getText());
		if (needNum > 0)
		{
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			while (pItem != NULL)
			{
				/*if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
					(Item[pItem->nIdx].GetGenre() == item_medicine && Item[pItem->nIdx].GetDetailType() == medicine_antipoison))*/
				std::string translatedName = translate(Item[pItem->nIdx].GetName());
				//if (strcmp(selected_Antidote.c_str(), Item[pItem->nIdx].GetName()) == 0)
				if (selected_Antidote == translatedName)
				{
					curNum += Item[pItem->nIdx].GetStackNum();
				}
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
			};
			if (curNum < needNum)
			{
				needNum -= curNum;
				return needNum;
			}
		}
	}
	break;
	case 4://
	{
		PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
		while (pItem != NULL)
		{
			if (pItem && (pItem->nPlace == pos_equiproom) && (Item[pItem->nIdx].GetGenre() == item_townportal))
				return 1;
			pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
		};
	}
	break;
	}
	return 0;
}

void KuiAutoPlay::GetReputation()
{
	if (m_bDoShoping <= 2)
	{
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCDIALOG))
		{
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCDIALOG);
			g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, m_bDoShoping++);
			return;
		}
		g_ScenePlaceVN.ClickToNpc(npc_Reputation);
		return;
	}
	m_bDoShoping = 0;
	m_bNeedMingWang = false;
}
bool KuiAutoPlay::CheckReady()
{

	return true;
}

void KuiAutoPlay::GetDriver()
{
	char str[256] = { 0 };

	if (m_bDoShoping == 1)
	{
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCDIALOG))
		{
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCDIALOG);

			t_sprintf(str, "%s", translate(strCoreInfo["ReturnCity2"].c_str()).c_str());
			if (strcmp(selected_XaPhu.c_str(), str) == 0)
			{
				g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 2); 

				m_bNeedDriver = false;
				m_bDoShoping = 0;
			}
			else
			{
				g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 0);  

				m_bDoShoping = 2;
			}
			return;
		}
		g_ScenePlaceVN.ClickToDriver();
	}
	else
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCDIALOG))
		{
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCDIALOG);

			t_sprintf(str, "%s", translate(strCoreInfo["ReturnCity3"].c_str()).c_str());
			if (strcmp(selected_XaPhu.c_str(), str) == 0)
				g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 0);  
			else
			{ 
				t_sprintf(str, "%s", translate(strCoreInfo["ReturnCity4"].c_str()).c_str());
				if (strcmp(selected_XaPhu.c_str(), str) == 0)
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 1);  
				else
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 2);  
			}

			m_bNeedDriver = false;
			m_bDoShoping = 0;
		}
}

bool KuiAutoPlay::CheckThanHanhPhu(bool enable)
{
	if (!enable)
	{
		Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
		return false;
	}

	ItemPos    Pos;
	PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();

	while (pItem)
	{
		if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) &&
			(Item[pItem->nIdx].GetParticular() == 165 && Item[pItem->nIdx].GetGenre() == item_mine
			))
		{
			Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
			m_PortalTime = MAX_WAIT_COUNT;
			return true;
		}
		pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();

	}
	Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = FALSE;
	return false;
}

bool KuiAutoPlay::UseTHP(bool enable)
{
	if (!enable)
	{
		Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
		return false;
	}

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode == 1)
		return false;

	ItemPos    Pos;
	PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();

	while (pItem)
	{
		if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && (Item[pItem->nIdx].GetGenre() == item_mine && Item[pItem->nIdx].GetParticular() == 165))
		{
			g_BadObjs.Reset();//phu ve se riset bien
			
			Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
			Pos.nPlace = pItem->nPlace;
			Pos.nX = pItem->nX;
			Pos.nY = pItem->nY;
			Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
			m_PortalTime = MAX_WAIT_COUNT;
			return true;
		}
		pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();

	}
	Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = FALSE;
	return false;
}



void KuiAutoPlay::VLMap()
{
/*	if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode && m_AIFullAutoCK->IsButtonChecked() && CheckThanHanhPhu(true) == 0)
	{	
		char szMessage[256] = { 0 };
		t_sprintf(szMessage, "Bạn không có Thần hành phù vui lòng kiểm tra lại!");
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SetChatInfo("", szMessage, strlen(szMessage));
	}
*/	
	if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode && m_AIFullAutoCK->IsButtonChecked() /*&& CheckThanHanhPhu(true) == 1*/)// ngoai bai THP
	{
		if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx)
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;

		char str[256] = { 0 };

		t_sprintf(str, "%s", translate(strCoreInfo["ReturnCity1"].c_str()).c_str());

		if (strcmp(selected_XaPhu.c_str(), str) == 0)
			return;

		if (g_ScenePlaceVN.GetSceneID() != m_nLastSceneId)
		{
			m_nLastSceneId = g_ScenePlaceVN.GetSceneID();

			m_bDoShoping = 0;
			m_bNeedSaveItems = true;
			m_bNeedSaveMoney = m_AICatTienCK->IsButtonChecked(); //gui tien
			m_bNeedSellItems = m_AIBanRacCK->IsButtonChecked();
			m_bNeedGroceries = m_AISuaDoCK->IsButtonChecked() || m_AIMuaTDPCK->IsButtonChecked(); //mua tdp va sua do
			m_bNeedPharmacy = m_AIBuyLifeCK->IsButtonChecked() || m_AIBuyManaCK->IsButtonChecked() || m_AIBuyGiaiDocCK->IsButtonChecked();

			m_bNeedMingWang = m_AINhanDVCK->IsButtonChecked() && g_ScenePlaceVN.IsCity();// nhan diem danh vong vo lam truyen nhan
			m_bIsReady = false;
			//m_bNeedDriver = true;
			m_bNeedDriver = m_AIXaPhuCK->IsButtonChecked();
		}
		//ban item
		if (m_bNeedSellItems)
		{
			if (SellItems()) 
				return;
			m_bNeedSellItems = 0;
		}
		//cat do va rut tien
		if (m_bNeedSaveItems)
		{
			if (!m_bDoShoping && g_ScenePlaceVN.RunningToPos(npc_Repository))
				return;
			
			if (!m_bDoShoping) m_bDoShoping = 1;
			GetSaveItems();
			return;
			
		}

		if (m_bNeedGroceries)
		{
			if (!m_bDoShoping && g_ScenePlaceVN.RunningToPos(npc_Groceries))
				return;
			if (!m_bDoShoping) m_bDoShoping = 1;
			GetGroceries();
			return;
		}
		//mua thuoc
		if (m_bNeedPharmacy)
		{
			if (!m_bDoShoping && g_ScenePlaceVN.RunningToPos(npc_Pharmacy))
				return;
			if (!m_bDoShoping) m_bDoShoping = 1;
			GetPharmacy();
			return;
		}

		if (m_bNeedMingWang)
		{
			if (!m_bDoShoping && g_ScenePlaceVN.RunningToPos(npc_Reputation))
				return;
			if (!m_bDoShoping) m_bDoShoping = 1;
			GetReputation();
			return;
		}
		//rut tien
		if (m_bNeedSaveMoney)
		{
			if (!m_bDoShoping && g_ScenePlaceVN.RunningToPos(npc_Repository))
				return;
			if (!m_bDoShoping) m_bDoShoping = 1;
			GetSaveMoney();
			return;
		}

		if (!m_bIsReady)
		{
			m_bIsReady = CheckReady();
			if (!m_bIsReady) return;
			g_ScenePlaceVN.NearestDriver();
		}
		//xa phu quay lai bai
		if (m_bNeedDriver)
		{
			if (!m_bDoShoping && g_ScenePlaceVN.RunningToDriver())
				return;
			if (!m_bDoShoping) m_bDoShoping = 1;
			GetDriver();
		}
	}
}
void KuiAutoPlay::VLBasic()
{
	static int nReviveTime = 2;
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_revive || Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_death) // online, but role died
	{
		if (nReviveTime && Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode) { nReviveTime--; return; } // wait for AM

		int pTalkDialog1_Kind = ((KgameWorldVN*)g_GameWorld)->GetKind_TalkDialog1();

		if (pTalkDialog1_Kind == -1)
		{
			if (pTalkDialog1_Kind == SMCT_UI_RENASCENCE)
			{
				//g_pCoreShell->OperationRequest(GOI_PLAYER_RENASCENCE, 0, true);
				SendClientCmdRevive(true);
				((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_TALKDIALOG_NEW);
				return;
			}
		}
	}
	nReviveTime = 2;

}
void KuiAutoPlay::InviteAll()
{
	if (g_Team[0].m_nMemNum >= MAX_TEAM_MEMBER)
		return;

	int nCount = g_pCoreShell->GetGameData(GDI_NEARBY_IDLE_PLAYER_LIST, 0, 0);
	KUiPlayerItem* m_pNearbyPlayersListCanInvite = (KUiPlayerItem*)malloc(sizeof(KUiPlayerItem) * nCount);

	//NpcSet.GetAroundPlayerForTeamInvite((unsigned int)m_pNearbyPlayersList,nCount);

	if (m_pNearbyPlayersListCanInvite)
	{
		g_pCoreShell->GetGameData(GDI_NEARBY_IDLE_PLAYER_LIST, (unsigned long)m_pNearbyPlayersListCanInvite, nCount);

		if (nLastInvited < 0 || nLastInvited > nCount)
			nLastInvited = 0;

		for (int i = nLastInvited; i < nCount; ++i)
		{
			g_pCoreShell->TeamOperation(TEAM_OI_INVITE, (unsigned long)(&m_pNearbyPlayersListCanInvite[i]), 0);
			nLastInvited = i++;
			return;
			//Player[CLIENT_PLAYER_INDEX].TeamInviteAdd(m_pNearbyPlayersList[i].uId);
		}
		free(m_pNearbyPlayersListCanInvite);
	}
}

void KuiAutoPlay::ReplyInvite(int reply)
{

	if (((KgameWorldVN*)g_GameWorld)->m_messageQueue.size())
	{
		list<NotifyMessage>::iterator iter_name = ((KgameWorldVN*)g_GameWorld)->m_messageQueue.begin();
		while (iter_name != ((KgameWorldVN*)g_GameWorld)->m_messageQueue.end())
		{
			if (iter_name->nKind == SMCT_UI_TEAM_INVITE)
			{
				Player[CLIENT_PLAYER_INDEX].m_cTeam.ReplyInvite(iter_name->nParam, reply);
				((KgameWorldVN*)g_GameWorld)->m_messageQueue.erase(iter_name);
				if (!((KgameWorldVN*)g_GameWorld)->m_messageQueue.size())
					((KgameWorldVN*)g_GameWorld)->mMessageCallback(NULL);
				break;
			}
			iter_name++;
		}
	}
	/*if(g_TalkDialog1)
	{
		if(g_TalkDialog1->getDialogKind() == SMCT_UI_TEAM_INVITE)
		{
			if (g_TalkDialog1->getParam())
			{
				Player[CLIENT_PLAYER_INDEX].m_cTeam.ReplyInvite(g_TalkDialog1->getParam(), reply);
				g_TalkDialog1->buttonCallBackFunc(false);
			}
		}
	}*/
}
//Auto to doi
void KuiAutoPlay::VLParty()
{
	char str[256] = { 0 };

	if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode)
		return;

	if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag)//neu co' pt
	{
		if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFigure == TEAM_CAPTAIN)//leader
		{
			if (m_TuKichMemCK->IsButtonChecked())
			{
				if (m_KichMemSoPhutEdit->getText() != NULL && atoi(m_KichMemSoPhutEdit->getText()) > 0)
				{
					KUiPlayerItem* m_pNearbyPlayersList = NULL;
					int nCount = g_pCoreShell->GetGameData(GDI_NEARBY_PLAYER_LIST, 0, 0);
					m_pNearbyPlayersList = (KUiPlayerItem*)malloc(sizeof(KUiPlayerItem) * nCount);
					if (m_pNearbyPlayersList)
					{
						int nMemNum = g_Team[0].m_nMemNum;
						g_pCoreShell->GetGameData(GDI_NEARBY_PLAYER_LIST, (unsigned long)m_pNearbyPlayersList, nCount);
						bool AutoTuKick = false;
						for (int i = 0; i < nMemNum; i++)
						{
							for (int j = 0; j < nCount; j++)
							{
								if (g_Team[0].m_nMember[i] == m_pNearbyPlayersList[j].uId)
								{
									AutoTuKick = true;
									break;
								}
							}
							if (!AutoTuKick)
							{													
								nListKickTime[i]++;								 
								//CCLOG("AUTO Play PT: nListKickTime: %d",nListKickTime[i]);
								if (nListKickTime[i] > atoi(m_KichMemSoPhutEdit->getText()) * 60 / 2.0f)
								{
									//CCLOG("AUTO Play PT: da kich nListKickTime: %d",nListKickTime[i]);
									nListKickTime[i] = 0;
									Player[CLIENT_PLAYER_INDEX].TeamKickMember(g_Team[0].m_nMember[i]);
								}
							}
							else
							{
								nListKickTime[i] = 0;
								AutoTuKick = false;
							}
						}
					}
				}
			}



			if (g_Team[0].m_nMemNum >= MAX_TEAM_MEMBER)
			{// Full thanh vien return //ko su dung
				/*if(g_GameWorld->m_messageQueue.size())
				{
					list<NotifyMessage>::iterator iter_name = g_GameWorld->m_messageQueue.begin();
					while (iter_name != g_GameWorld->m_messageQueue.end())
					{
						if(iter_name->nKind == SMCT_UI_TEAM_APPLY)
						{
							Player[CLIENT_PLAYER_INDEX].m_cTeam.DeleteOneFromApplyList(iter_name->nParam);
							g_GameWorld->m_messageQueue.erase(iter_name);
							break;
						}
						iter_name++;
					}
				}*/
				return;
			}

			if (((KgameWorldVN*)g_GameWorld)->m_messageQueue.size())
			{ //Can su dung
				list<NotifyMessage>::iterator iter_name = ((KgameWorldVN*)g_GameWorld)->m_messageQueue.begin();
				while (iter_name != ((KgameWorldVN*)g_GameWorld)->m_messageQueue.end())
				{
					if (iter_name->nKind == SMCT_UI_TEAM_APPLY)
					{
						Player[CLIENT_PLAYER_INDEX].AcceptTeamMember(iter_name->nParam);
						((KgameWorldVN*)g_GameWorld)->m_messageQueue.erase(iter_name);
						return;
					}
					iter_name++;
				}
			}

			int pTalkDialog1_Kind = ((KgameWorldVN*)g_GameWorld)->GetKind_TalkDialog1();

			if (pTalkDialog1_Kind == -1)
			{
				if (pTalkDialog1_Kind == SMCT_UI_TEAM_APPLY)
				{
					Player[CLIENT_PLAYER_INDEX].AcceptTeamMember(((KgameWorldVN*)g_GameWorld)->GetParam_TalkDialog1());
					((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_TALKDIALOG_NEW);
					//Player[CLIENT_PLAYER_INDEX].AcceptTeamMember(m_pNearbyPlayersList[i].nIndex);
				}

			}

			if (m_TuDongMoiCK->IsButtonChecked())
			{
				t_sprintf(str, "%s", translate(strCoreInfo["AutoInvite1"].c_str()).c_str());
				if (strcmp(selected_AutoInvite.c_str(), str) == 0)//khong moi tat ca
					return;

				t_sprintf(str, "%s", translate(strCoreInfo["AutoInvite2"].c_str()).c_str());
				if (strcmp(selected_AutoInvite.c_str(), str) == 0)// Moi tat ca
				{
					InviteAll();
				}

				t_sprintf(str, "%s", translate(strCoreInfo["AutoInvite3"].c_str()).c_str());
				if (strcmp(selected_AutoInvite.c_str(), str) == 0)//moi khi lam nhiem vu
				{
					if (!m_bDoingQuest) return;
					InviteAll();
				}
			}
		}
		else//member neu co pt
		{
			if (m_TuRoiNhomCK->IsButtonChecked())
			{
				if (m_RoiNhomSoMemEdit->getText() != NULL && atoi(m_RoiNhomSoMemEdit->getText()) > 0)
				{
					bool AutoRoiNhom = false;
					if (g_Team[0].m_nMemNum < atoi(m_RoiNhomSoMemEdit->getText()))
					{
						if (m_RoiNhomSoPhutEdit->getText() != NULL && atoi(m_RoiNhomSoPhutEdit->getText()) > 0)
						{
							AutoRoiNhom = true;
							//CCLOG("AUTO Play PT: AutoRoiNhom: %d", AutoRoiNhom);
						}
					}
					if (AutoRoiNhom)
					{													
						m_uLessTeamMem++;						 
						//CCLOG("AUTO Play PT: m_uLessTeamMem: %d",m_uLessTeamMem);
						if (m_uLessTeamMem > atoi(m_RoiNhomSoPhutEdit->getText()) * 60 / 2.0f)
						{
							//CCLOG("AUTO Play PT: da kich m_uLessTeamMem: %d",m_uLessTeamMem);
							Player[CLIENT_PLAYER_INDEX].LeaveTeam();
							m_uLessTeamMem = 0;
							AutoRoiNhom = false;
						}
					}
					else
					{
						// Nếu điều kiện chưa thỏa mãn, reset biến đếm tick
						m_uLessTeamMem = 0;
					}
				}
			}
		}
	}
	else//neu khong co pt
	{		
			t_sprintf(str, "%s", translate(strCoreInfo["AutoInvite2"].c_str()).c_str());
			if (m_TuDongMoiCK->IsButtonChecked() && strcmp(selected_AutoInvite.c_str(), str) == 0)// Moi tat ca
			{
				if (g_pCoreShell)
					g_pCoreShell->TeamOperation(TEAM_OI_CREATE, 0, 0);
			}
			if (m_LoiMoiCK->IsButtonChecked())
			{
				t_sprintf(str, "%s", translate(strCoreInfo["AutoAccept1"].c_str()).c_str());
				if (strcmp(selected_AutoAccept.c_str(), str) == 0)//khong chap nhan tat ca
				{
					ReplyInvite(false);
				}
				t_sprintf(str, "%s", translate(strCoreInfo["AutoAccept2"].c_str()).c_str());
				if (strcmp(selected_AutoAccept.c_str(), str) == 0)//chap nhan tat ca
				{
					ReplyInvite(true);
					return;
				}
				t_sprintf(str, "%s", translate(strCoreInfo["AutoAccept3"].c_str()).c_str());
				if (strcmp(selected_AutoAccept.c_str(), str) == 0)//nhan khi lam nhiem vu
				{
					if (!m_bDoingQuest)
					{
						ReplyInvite(false);
						return;
					}
					ReplyInvite(true);
				}
			}
	}
}

BOOL KuiAutoPlay::CastStateSkill()//buff skill ho tro
{
	if(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_skill || 
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_magic || 
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_attack)
		return TRUE;
		
	for (int i = 0; i < MAX_AUTO_STATESKILL; i ++)
	{
        if (m_nSupportSkills[i] == 1 || m_nSupportSkills[i] == 2 || m_nSupportSkills[i] == 3 || m_nSupportSkills[i] == 53)
            continue;
		
		if (m_nSupportSkills[i])
		{
			ISkill * pSkill = g_SkillManager.GetSkill(m_nSupportSkills[i], 1);

			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.CanCast(m_nSupportSkills[i], SubWorld[0].m_dwCurrentTime) && 
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Cost(pSkill->GetSkillCostType(), pSkill->GetSkillCost(this), TRUE) && 
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].IsNpcStateExist(m_nSupportSkills[i]) == FALSE && 
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].IsNpcSkillExist(m_nSupportSkills[i]))
			{
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_skill, m_nSupportSkills[i], -1, Player[CLIENT_PLAYER_INDEX].m_nIndex);
				SendClientCmdSkill(m_nSupportSkills[i], -1, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_dwID);
				//CCLOG("AUTO PLAY DA CHAY QUA DA BUFF");
				return TRUE;
			}
		}
	}

	return FALSE;
}

void KuiAutoPlay::onButtonClicked(Ref* sender)
{
	if(!g_pCoreShell || !sender) return;
	
   // CCLOG("AUTO PLAY Button clicked. Toggle layer chọn skill...");
    auto itemButton = dynamic_cast<MenuItemSprite*>(sender);
	if (!itemButton) 
	{
		ccMessageBox_new("Có lỗi, thử lại sau giây lát!");
		return;
	}
	m_nSelMagicButton = itemButton->getTag();
    // Nếu menu đã tồn tại, ẩn nó đi (tắt)
    if (m_sortlistMenu && m_sortlistMenu->getParent() != NULL)
    {
        m_sortlistMenu->removeFromParentAndCleanup(true);
        m_sortlistMenu = NULL;
        if (m_selMask)
            m_selMask->setVisible(false);
        return;
    }

    // Nếu chưa tồn tại, tạo mới menu chọn skill
    m_sortlistMenu = Menu::create();
    m_sortlistMenu->setAnchorPoint(ccp(0, 0));
    m_sortlistMenu->setPosition(ccp(itemButton->getPositionX(), itemButton->getPositionY() + 40));
    ParentNode_ItemEx->addChild(m_sortlistMenu, 1);

    // Lấy dữ liệu skill từ g_pCoreShell (giả sử hàm GetGameData trả về số lượng skill)
    memset(m_Skills, 0, sizeof(KUiSkillData) * SKILLTREE_MAX_SKILL_COUNT);
	
	KSkill * pSkill = NULL;
    if (g_pCoreShell)
       _sortCount_r = GetNextSkill(0,0) + 1;

    if (_sortCount_r)
    {
        char nSprName[128] = {0};
        int m_nWidth = 0, m_nHeight = 0, nFrams = 0;
        // Sử dụng Texture2D cho ảnh nền icon 
        Texture2D* bgCur = NULL;
        SPRFRAMSINFO nSprInfo;
        ZeroMemory(&nSprInfo, sizeof(nSprInfo));
        float offsetSizeH = 0;
        Size nTempSize;
        nTempSize.width = 0;
        int nColl = 0;
        float nstartPosX = 0;
		
        // Duyệt qua từng skill
        for (int i = 0; i < _sortCount_r; i++)
        {
            // Lọc các skill không hợp lệ
			int _nSkillId = GetNextSkill(0,i);
            ISkill* pSkill = g_SkillManager.GetSkill(_nSkillId, 1);
			
			if (!pSkill)
				continue;
			
            if (pSkill)
            {
				//CCLOG("AUTO PLAY Skill skill id: %d Name: %s", m_Skills[i].uId, translate(pSkill->GetSkillName()).c_str());
                // Lấy tên sprite icon từ hàm getIconPath
                t_sprintf(nSprName, "%s", pSkill->getIconPath().c_str());
                g_StrLower(nSprName);
                Sprite* btn_sprite_n = NULL;
                Sprite* btn_sprite_s = NULL;
                // Tìm ảnh icon từ hệ thống inidata
				if (_nSkillId == 1 || _nSkillId == 2 || _nSkillId == 3 || _nSkillId == 53)
					bgCur = CCTextureCache::sharedTextureCache()->addImage("ui/at/icon_sk_ty_ap.png");
				else
					bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				
				
				if (!bgCur)
				{
					//CCLOG("AUTO PLAY Không tìm thấy texture cho: %s", nSprName);
					continue;
				}

                // Nếu chưa xác định chiều rộng của container, đặt giá trị mặc định (3 ảnh trên 1 dòng)
                if (nTempSize.width <= 0)
                    nTempSize.width = bgCur->getContentSize().width * 3;

                // Mỗi hàng hiển thị 3 ảnh
                if (nColl == 3)
                {
                    nColl = 0;
                    offsetSizeH += bgCur->getContentSize().height; // tăng chiều cao theo hàng
                    nstartPosX = 0; // reset vị trí x cho hàng mới
                }
                // Tạo sprite bình thường và sprite khi chọn
                btn_sprite_n = Sprite::createWithTexture(bgCur);
                btn_sprite_s = Sprite::createWithTexture(bgCur);

                // Tạo MenuItemSprite với callback khi chọn skill (skillCallback)
                MenuItemSprite* tempSpr = MenuItemSprite::create(btn_sprite_n, btn_sprite_s, CC_CALLBACK_1(KuiAutoPlay::skillCallback, this));
                tempSpr->setPosition(Vec2(nstartPosX, offsetSizeH));
                nstartPosX += bgCur->getContentSize().width;
                m_sortlistMenu->addChild(tempSpr, 0, i + 1);
				tempSpr->setTag(_nSkillId);  // Gán tag theo chỉ số mục
                nColl++;
            }
        } 
        nTempSize.height = offsetSizeH; // tổng chiều cao của container
        ParentNode_ItemEx->setContentSize(nTempSize);

        // Tạo sprite mask (để đánh dấu skill được chọn) và ẩn nó đi mặc định
        m_selMask = Sprite::create("sel_mask.png");
        m_selMask->setPosition(Vec2::ZERO);
        if (bgCur)
            m_selMask->setContentSize(bgCur->getContentSize());
        m_selMask->setVisible(false);
        ParentNode_ItemEx->addChild(m_selMask, 100);
    }
}
 

void KuiAutoPlay::skillCallback(Ref* sender)
{
    // Xử lý khi chọn 1 skill từ menu
    auto selectedItem = dynamic_cast<MenuItemSprite*>(sender);
    if (selectedItem)
    {
        int skillId = selectedItem->getTag();
        int buttonIndex = m_nSelMagicButton;
        //CCLOG("AUTO PLAY Skill được chọn, skill id: %d từ nút index: %d", skillId, buttonIndex);
        
        // Lưu uId của skill đã chọn vào mảng m_nSupportSkills
        m_nSupportSkills[buttonIndex] = skillId;
        m_selMask->setPosition(selectedItem->getPosition());
        m_selMask->setVisible(true);
        
        // Lấy đối tượng skill từ SkillManager theo uId
        ISkill* pSkill = g_SkillManager.GetSkill(skillId, 1);
        if (pSkill)
        {
            // Xác định nút (MenuItemSprite) cần cập nhật dựa trên chỉ số nút đã mở menu
			MenuItemSprite* targetButton = NULL;
			if (buttonIndex >= 0 && buttonIndex < 3)
				targetButton = m_skillButton[buttonIndex];
            
            if (targetButton)
            {
                char nSprName[128] = {0};
                int textureWidth = 0, textureHeight = 0, nFrams = 0;
                Texture2D* bgCur = NULL;
                SPRFRAMSINFO nSprInfo;
                ZeroMemory(&nSprInfo, sizeof(nSprInfo));
                
                // Lấy tên icon từ đường dẫn của skill
                t_sprintf(nSprName, "%s", pSkill->getIconPath().c_str());
                g_StrLower(nSprName);
                
                // Tìm ảnh icon từ hệ thống inidata
				if (m_nSupportSkills[buttonIndex] == 1 || m_nSupportSkills[buttonIndex] == 2 || m_nSupportSkills[buttonIndex] == 3 || m_nSupportSkills[buttonIndex] == 53)
					bgCur = CCTextureCache::sharedTextureCache()->addImage("ui/at/icon_sk_ty_ap.png");
				else
					bgCur = _getinidata.findinidata_one(nSprName, 0, &textureWidth, &textureHeight, &nFrams, &nSprInfo);
               
				
                // Nếu tìm thấy texture, tạo SpriteFrame và cập nhật lại hình ảnh cho targetButton
                if (bgCur)
                {
                    Rect rect = Rect(0, 0, bgCur->getContentSize().width, bgCur->getContentSize().height);
                    auto frame = SpriteFrame::createWithTexture(bgCur, rect);
                    
                    // Cập nhật renderer cho trạng thái normal
                    auto normalImage = targetButton->getNormalImage();
                    if (normalImage)
                    {
                        auto spriteNormal = dynamic_cast<Sprite*>(normalImage);
                        if (spriteNormal)
                            spriteNormal->setSpriteFrame(frame);
                    }
                    
					
					if (buttonIndex >= 0 && buttonIndex < 3 && m_skillButtonText[buttonIndex])
					{
						if (m_nSupportSkills[buttonIndex] == 1 || m_nSupportSkills[buttonIndex] == 2 || m_nSupportSkills[buttonIndex] == 3 || m_nSupportSkills[buttonIndex] == 53)
						{
							m_skillButtonText[buttonIndex]->setString("Không thiết lập");
						}
						else
						{
							char nSprName[128] = {0};
							t_sprintf(nSprName, "%s", translate(pSkill->GetSkillName()).c_str());
							m_skillButtonText[buttonIndex]->setString(nSprName);
						}
					}
                }
            }
        }
        
        // Nếu menu chọn skill đang mở, tắt nó đi sau khi chọn
        if (m_sortlistMenu && m_sortlistMenu->getParent() != NULL)
        {
            m_sortlistMenu->removeFromParentAndCleanup(true);
            m_sortlistMenu = NULL;
            if (m_selMask)
                m_selMask->setVisible(false);
        }
    }
}

int KuiAutoPlay::GetNextSkill(int nType, int nIndex)
{
	if(nType == 0)
		return Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetNextSkillState(nIndex);
	else if(nType == 1)
		return Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetNextSkillFight(nIndex);
	else if(nType == 2)
		return Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetNextSkillAura(nIndex);
	return 0;
}

void KuiAutoPlay::GetMapInfo(int* pIDMap, int* pPlayerX, int* pPlayerY, char* pMapName, size_t bufSize /*=64*/)
{
    // 1. Lấy tọa độ nếu con trỏ hợp lệ
	int pIDMap0;
    Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(pPlayerX, pPlayerY,&pIDMap0);

    // 2. Lấy thông tin bản đồ
    int nMapID;
    int dummyX, dummyY;
    char dummyType[64] = {0};

    g_ScenePlace.GetSceneNameAndFocus(
            pMapName,    // buffer tên map
            nMapID,
            dummyX,
            dummyY,
            dummyType);
			
		*pIDMap = nMapID;
        // Đảm bảo kết thúc chuỗi
        pMapName[bufSize - 1] = '\0';
 
}



void KuiAutoPlay::closeSkilldescPadCallback(Ref* sender)
{
}

void KuiAutoPlay::VLQuest()
{
}

void  KuiAutoPlay::setAutoPlay(int colse)
{
	if (colse)	//获坖挂机的状思
    {
        g_pCoreShell->OperationRequest(GOI_AUTOPALYOPEN, 0, -1, 100); //tat auto //关闭挂机 
    }
	else
	{
//		SaveConfig();
		//g_pCoreShell->Setpos(nPosX / 8, nPosY / 8);                                        //设定挂机起点
		g_pCoreShell->OperationRequest(GOI_AUTOPALYOPEN, 1, -1, 101);
	}
}

void  KuiAutoPlay::OpenAutoPlay()
{
	if (!g_pCoreShell->GetAutoplayid())	//获取挂机的状态
	{
		//SaveConfig();
		//g_pCoreShell->Setpos(nPosX / 8, nPosY / 8);                                        //设定挂机起点
        //Bat auto khi nhan vat vua vao game (Turn on auto when login game)
		//g_pCoreShell->OperationRequest(GOI_AUTOPALYOPEN, 1, -1, 101);
	}
}

void KuiAutoPlay::update(float delta)
{
	if (!g_GameWorld) return;
	if (isOpen && g_pCoreShell)
	{
		if (!m_bIsAutoInitDone) return;
		
		if (g_pCoreShell->GetAutoplayid())
		//if (g_GameWorld->getUseSkillModel())
		{
			
			if (g_fp.getFaceBookState() || Player[CLIENT_PLAYER_INDEX].CheckTrading())
			{
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
				//Npc[m_Index].m_nObjectIdx = 0;
				return;
			}
			
			if (g_RunningTimer++ < 1) return;
			
			VLRecover();
			VLCollect();

			float a = g_RunningTimer;
			if (g_RunningTimer % 6 == 0) // Chu ky 100ms
				VLUtil();

			if (g_RunningTimer % 6 == 1)		// Chu ky 100ms
				VLAttack();

			if (g_RunningTimer % 8 == 0)		// Chu ky 100ms
				VLMap();

			if (g_RunningTimer % 12 == 0)		// Chu ky 200ms
				VLMove();

			//if (g_RunningTimer % 18 == 0)		// Chu ky 600ms
			//	VLMap();

			if (g_RunningTimer % 30 == 0)		// Chu ky 1s
				VLBasic();

			if (g_RunningTimer % 45 == 0)		// Chu ky 1.5s
				VLParty();

			if (g_RunningTimer % 150 == 0)		// Chu ky 5s
				VLQuest();

			if (g_RunningTimer % 20 == 12)		// Chu ky 5s
			{
				/*comboBox_Follow_List.clear();
				for (int i = 0; i < MAX_NPC; i++)
				{
					if (Npc[i].m_Index <= 0)
						continue;
					if (i == Player[CLIENT_PLAYER_INDEX].m_nIndex)
						continue;
					if (Npc[i].m_Kind != kind_player)
						continue;
					comboBox_Follow_List.push_back(Npc[i].Name);
					char buffer[128];
					t_sprintf(buffer, "Auto: comboBox_Follow_List: [%s]", Npc[i].Name);
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(buffer);
				}
				comboBox_Follow_List.push_back(CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_AUTO_FOLLOW"));*/
			}
		}
	}
}

void KuiAutoPlay::draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags)
{
}
