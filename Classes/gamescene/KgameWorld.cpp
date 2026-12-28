#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/Text.h"
#include "KgameWorld.h"
#include "../engine/CXmlStream.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KItemSet.h"
#include "../gamecore/ImgRef.h"
//#include "../gameui/PopupLayer.h"
#include "../gameui/uiSkill.h"
#include "../gameui/KuiSkill.h"

#include "../gameui/KuiItem.h"
#include "../gameui/KuiItem_New.h"
#include "../gameui/KuiItemEx.h"
#include "../gameui/KuiItemEx_old.h"
#include "../gameui/KuistoreBox.h"
#include "../gameui/KuistoreBox_old.h"

#include "../gameui/KuiTeam.h"
#include "../gameui/Klogin.h"
#include "../gameui/Klogin_f.h"
#include "../gameui/KuiRoleState.h"
#include "../gameui/KuiDialog.h"
#include "../gameui/KuiTalkDialog.h" 
#include "../gameui/KuiTalkDialog1.h"
#include "../gameui/KuiShop.h"
#include "../gameui/KuigetStringInUI.h"
#include "../gameui/KuiProgressbar.h" 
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
#include "../gamescene/KScenePlaceC.h"
#include "../gameui/KuiCometoMap.h"
#include "../gameui/KuiSortSkill_r.h"
#include "../gameui/KuiSortSkill_l.h"
#include "../gameui/Kuigive.h"
#include "../gameui/KuiGive_New.h"
#include "../gameui/Kuilaotou.h"
#include "../gameui/KuiAutoPlay.h"
//#include "../gameui/KuiAutoPlay_vn.h"
#include "../gameui/Kuiplayerfun.h"
#include "../gameui/KuiViewRoleState.h"
#include "../gameui/KuiPlayerShop.h"
//#include "../gameui/KuiPaimaishop.h"
#include "../gameui/KuiSellItem.h"
#include "../gameui/KuiPlayerTrade.h"
#include "../gameui/KuiDynamicShop.h"
#include "../gameui/KuiMaxMap.h"

#include "../gameui/KuiMoveToMap.h"
#include "../gameui/KuiItemdesc.h"
#include "../gameui/KuiShowSprite.h"
#include "../gameui/KuiTaskInfo.h"
#include "../gameui/KuiTongInfo.h"
#include "../gameui/KuiEscInfo.h"
#include "../gameui/KuiTongCreateSheet.h"
#include "../gameui/KuiTopControl.h"
#include "../gameui/KuiFlyDialog.h"
#include "../gameui/KuiCompoundItem.h"
#include "../gameui/KuiWenGamgItem.h"
#include "../gameui/KuiPlayerSelFun.h"
#include "../gameui/KuiWarnInfo.h"
#include "../gameui/KuiTeamInfo.h"
#include "../gameui/KuiStateSkillControl.h"
#include "../gameui/Kuiduan.h"
#include "../gameui/KuiAttackSkillsMenu.h"
#include "../gameui/KuiSkillSpecial.h"
#include "../gameui/KuiTopchat.h"
#include "../gameui/Kuitasktrace.h"
#include "../engine/KStrBase.h" //add by khanh
#include "../gameui/Kuiplayerfun.h" //add by khanh
#include "cocos/network/HttpClient.h"
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"

#include <math.h>
//#include <ctype.h>
#ifndef WIN32
//#include <xtype.h>
#endif

using namespace cocos2d::network;
using namespace rapidjson;
extern iCoreShell* g_pCoreShell;

extern KgameWorld* g_GameWorld = NULL;

#include <list>
USING_NS_CC;

#define	MINIMAP_INI_SMALL	"\\ui\\ui3\\小地图_小.ini" 
#define	MINIMAP_INI_BIG		"\\ui\\ui3\\小地图_浏览版.ini"
#define	BTNSCAE 2.0  //1.3
#define	BTNOFFSETX 25
#define	BTNOFFSETY 200 //150
#define	DRAW_COUNT 2

#define	CHAT_SYNSERVER_TIME 90

#define	 SKILL_M_OFFSET_X -20
#define	 SKILL_M_OFFSET_Y  20

#define SPR_PATH_KIND 1

#if SPR_PATH_KIND==0
#define SPR_PATH_SHUXING "\\spr\\UI3\\主界面\\人物属性按钮_0.spr"
#define SPR_PATH_BEIBAO "\\spr\\UI3\\主界面\\背包按钮.spr"
#define SPR_PATH_ZIMUDAI "\\spr\\UI3\\主界面\\子母袋按钮.spr"
#define SPR_PATH_JINENG "\\spr\\UI3\\主界面\\技能按钮.spr"
#define SPR_PATH_TEAM "\\spr\\UI3\\主界面\\队伍按钮.spr"
#define SPR_PATH_TONG "\\spr\\UI3\\主界面\\帮会按钮.spr"
#define SPR_PATH_SYSTEM "\\spr\\UI3\\主界面\\系统按钮.spr"
#define SPR_PATH_TASK "\\spr\\UI3\\主界面\\任务按钮.spr"

#define SPR_PATH_HORSE  "\\spr\\UI3\\主界面\\骑马按钮.spr"
#define SPR_PATH_SIT  "\\spr\\UI3\\主界面\\打坐按钮.spr"
#define SPR_PATH_RUN  "\\spr\\UI3\\主界面\\跑步按钮.spr"
#define SPR_PATH_PK  "\\spr\\UI3\\主界面\\PK按钮.spr"
#define SPR_PATH_JIAOYI  "\\spr\\UI3\\主界面\\交易按钮.spr"

#define SPR_PATH_CHAT  "\\spr\\UI3\\主界面\\聊天室按钮.spr"
#elif SPR_PATH_KIND==1
#define SPR_PATH_SHUXING "\\spr\\ui3\\主界面\\newui\\人物.spr"	//tuanln
#define SPR_PATH_BEIBAO "\\spr\\ui3\\主界面\\newui\\包裹.spr"
#define SPR_PATH_ZIMUDAI "\\spr\\ui3\\主界面\\newui\\子母袋.spr"
#define SPR_PATH_JINENG "\\spr\\ui3\\主界面\\newui\\技能.spr"
#define SPR_PATH_TEAM "\\spr\\ui3\\主界面\\newui\\队伍.spr"
#define SPR_PATH_TONG "\\spr\\ui3\\主界面\\newui\\帮派.spr"
#define SPR_PATH_SYSTEM "\\spr\\ui3\\÷˜ΩÁ√Ê\\newui\\œµÕ≥∞¥≈•.spr"
//"\\spr\\ui3\\主界面\\newui\\系统按钮.spr"
#define SPR_PATH_TASK "\\spr\\ui3\\主界面\\newui\\任务.spr"

#define SPR_PATH_HORSE "\\spr\\ui3\\主界面\\按钮条按钮\\骑马.spr"
#define SPR_PATH_SIT "\\spr\\ui3\\主界面\\按钮条按钮\\打坐.spr"
#define SPR_PATH_RUN "\\spr\\ui3\\主界面\\按钮条按钮\\跑步.spr"
#define SPR_PATH_PK "\\spr\\ui3\\主界面\\按钮条按钮\\pk.spr"
#define SPR_PATH_JIAOYI "\\spr\\ui3\\主界面\\按钮条按钮\\交易.spr"
#define SPR_PATH_CHAT "\\spr\\ui3\\主界面\\newui\\聊天室.spr"
#elif SPR_PATH_KIND==2
#define SPR_PATH_SHUXING "\\ui\\btn01\\人物.png"
#define SPR_PATH_BEIBAO "\\ui\\btn01\\背包.png"
#define SPR_PATH_ZIMUDAI "\\ui\\btn01\\子背包.png"
#define SPR_PATH_JINENG "\\ui\\btn01\\技能.png"
#define SPR_PATH_TEAM "\\ui\\btn01\\组队.png"
#define SPR_PATH_TONG "\\spr\\ui3\\主界面\\newui\\帮派.spr"
#define SPR_PATH_SYSTEM "\\spr\\ui3\\主界面\\newui\\系统按钮.spr"
#define SPR_PATH_TASK "\\ui\\btn01\\任务.png"

#define SPR_PATH_HORSE "\\ui\\btn01\\骑乘.png"
#define SPR_PATH_SIT "\\ui\\btn01\\打坐.png"
#define SPR_PATH_RUN "\\spr\\ui3\\主界面\\按钮条按钮\\跑步.spr"
#define SPR_PATH_PK "\\spr\\ui3\\主界面\\按钮条按钮\\pk.spr"
#define SPR_PATH_JIAOYI "\\spr\\ui3\\主界面\\按钮条按钮\\交易.spr"
#define SPR_PATH_CHAT "\\spr\\ui3\\主界面\\newui\\聊天室.spr"

#endif
//#ifdef _NONE
//#define SPR_PATH_KIND 0
//#define SPR_PATH_SHUXING "\\spr\\UI3\\主界面\\人物属性按钮_0.spr"
//#define SPR_PATH_BEIBAO "\\spr\\UI3\\主界面\\背包按钮.spr"
//#define SPR_PATH_ZIMUDAI "\\spr\\UI3\\主界面\\子母袋按钮.spr"
//#define SPR_PATH_JINENG "\\spr\\UI3\\主界面\\技能按钮.spr"
//#define SPR_PATH_TEAM "\\spr\\UI3\\主界面\\队伍按钮.spr"
//#define SPR_PATH_TONG "\\spr\\UI3\\主界面\\帮会按钮.spr"
//#define SPR_PATH_SYSTEM "\\spr\\UI3\\主界面\\系统按钮.spr"
//#define SPR_PATH_TASK "\\spr\\UI3\\主界面\\任务按钮.spr"
//
//#define SPR_PATH_HORSE  "\\spr\\UI3\\主界面\\骑马按钮.spr"
//#define SPR_PATH_SIT  "\\spr\\UI3\\主界面\\打坐按钮.spr"
//#define SPR_PATH_RUN  "\\spr\\UI3\\主界面\\跑步按钮.spr"
//#define SPR_PATH_PK  "\\spr\\UI3\\主界面\\PK按钮.spr"
//#define SPR_PATH_JIAOYI  "\\spr\\UI3\\主界面\\交易按钮.spr"
//
//#define SPR_PATH_CHAT  "\\spr\\UI3\\主界面\\聊天室按钮.spr"
//#else
//#define SPR_PATH_KIND 1
//#define SPR_PATH_SHUXING "\\spr\\ui3\\主界面\\newui\\人物.spr"
//#define SPR_PATH_BEIBAO "\\spr\\ui3\\主界面\\newui\\包裹.spr"
//#define SPR_PATH_ZIMUDAI "\\spr\\ui3\\主界面\\newui\\子母袋.spr"
//#define SPR_PATH_JINENG "\\spr\\ui3\\主界面\\newui\\技能.spr"
//#define SPR_PATH_TEAM "\\spr\\ui3\\主界面\\newui\\队伍.spr"
//#define SPR_PATH_TONG "\\spr\\ui3\\主界面\\newui\\帮派.spr"
//#define SPR_PATH_SYSTEM "\\spr\\ui3\\主界面\\newui\\系统按钮.spr"
//#define SPR_PATH_TASK "\\spr\\ui3\\主界面\\newui\\任务.spr"
//
//#define SPR_PATH_HORSE "\\spr\\ui3\\主界面\\按钮条按钮\\骑马.spr"
//#define SPR_PATH_SIT "\\spr\\ui3\\主界面\\按钮条按钮\\打坐.spr"
//#define SPR_PATH_RUN "\\spr\\ui3\\主界面\\按钮条按钮\\跑步.spr"
//#define SPR_PATH_PK "\\spr\\ui3\\主界面\\按钮条按钮\\pk.spr"
//#define SPR_PATH_JIAOYI "\\spr\\ui3\\主界面\\按钮条按钮\\交易.spr"
//#define SPR_PATH_CHAT "\\spr\\ui3\\主界面\\newui\\聊天室.spr"
//
//#endif


#define		TEXT_CTRL_CMD_PREFIX	'?'

#define		TEXT_CTRL_CHAT_PREFIX	'/'

#define		TEXT_CTRL_CHANNEL_PREFIX	'&'

#define		TEXT_CTRL_EMOTE_PREFIX	'.'
#define     RECONTNET_TIME 180

int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE = 40;

//void ccMessageBox_new(char* pMsg,char* warnText)
//{
//	if  (g_GameWorld)
//		g_GameWorld->ccMessageBox_new(pMsg,warnText);
//}

KgameWorld::KgameWorld()
{
	mBatchLable = NULL;
	taskTraceNode = NULL;
	lifeBatchNode = NULL;
	IsChangeTong = CHAT_SYNSERVER_TIME;
	_openAutoPlyer = CHAT_SYNSERVER_TIME * 2;
	teamInfo = NULL;
	IsHideControlBtn = true;
	nTopControlNode = NULL;
	nSkillStateControlNode = NULL;
	nHeadNode = NULL;
	//backGroundJpg=NULL;
	m_NpcIndex = 0;
	__pingTime = 0;
	m_useSkillModel = 0; //?????? 0 ??? 1 ???
	m_recontnetTime = RECONTNET_TIME;
	sminMapLayer = NULL;
	_ItemImmediaBoxLayer = NULL;
	sFlyMsgLayer_a = NULL;
	sFlyMsgLayer_b = NULL;
	//int i;
	isHave = false;
	ZeroMemory(_strPing, sizeof(_strPing));
	KskillMenu = NULL;
	pFixedMenu = NULL;
	pcontrolMenu = NULL;
	sortskillMenu = NULL;
	inputEditBox = NULL;
	sfunLayer = NULL;
	animation_attack = NULL;
	//Attackanimate = NULL;
	actionManager = NULL;
	_Maniattack_State = NULL;
	m_skilPadIsOpen = false;
	m_itemsPadIsOpen = false;
	m_playerSellPadIsOpen = false;
	m_teamPadIsOpen = false;
	m_RoleStatePadIsOpen = false;
	m_itemExPadIsOpen = false;
	m_NpcDialogPadIsOpen = false;
	m_talkDialogPadIsOpen = false;
	m_shopDialogPadIsOpen = false;
	m_storeboxPadIsOpen = false;
	m_npcshopPadIsOpen = false;
	m_getstringPadIsOpen = false;
	m_talkDialogPadIsOpen_1 = false;
	m_itemLinkPadIsOpen = false;
	m_ProgressPadIsOpen = false;
	m_movemapPadIsOpen = false;
	m_sortskilPadIsOpen_r = false;
	m_sortskilPadIsOpen_l = false;
	m_laotouPadIsOpen = false;
	m_givePadIsOpen = false;
	m_autoPadIsOpen = false;
	m_cavePadIsOpen = false;
	m_playerfunPadIsOpen = false;
	m_viewPadIsOpen = false;
	m_tanweoPadIsOpen = false;
	m_tradePadIsOpen = false;
	m_maxMapPadIsOpen = false;
	m_taskPadIsOpen = false;
	m_tongPadIsOpen = false;
	m_escPadIsOpen = false;
	m_tongCreatPadIsOpen = false;
	m_minMapPadIsOpen = false;
	m_comItemPadIsOpen = false;
	m_gamgItemPadIsOpen = false;
	m_npcSelPadIsOpen = false;
	m_warnPadIsOpen = false;
	m_duanPadIsOpen = false;
	pMainSkillItem = NULL;//????????
	attackSpr_dir = NULL;
	chatLayer = NULL;
	psortSkillItem_l = NULL;
	nCurChannelMsgCount = 0;
	m_nCurChannel = -1;
    mCurChannelSpr[128] = {0};
    mCurChannelName[32] = {0};
    mCurServerName[128] = {0};
    mPlayerShopName[64] = {0};
    mItemName[80] = {0};
    mPlayerShopIndex = 0;
    m_nPlayerShopObjCount = 0;
    mViewPlayerShop = false;
	memset(auxiliaryskill, 0, sizeof(auxiliarySkillData) * MAX_FUZHUSKILL_COUNT);
	memset(m_msgChannelData, 0, sizeof(msgListData) * MAX_FUZHUSKILL_COUNT);
	//memset(skillstick,0,sizeof(skillstickData) * MAX_FUZHUSKILL_COUNT);

	memset(m_szSelfName, 0, sizeof(m_szSelfName));

	m_uLastSwitchTime = IR_GetCurrentTime();

	mainBackGround = NULL;
	ParentNode_main = NULL;
	timeLabel = NULL;
	_npcTimeLabel = NULL;
    _npcExpLabel = NULL;
    _npcExpLabel1 = NULL;
    _npcExpLabel2 = NULL;
    _npcExpLabel3 = NULL;
    _npcExpLabel4 = NULL;
    _mCurExpLabel = 0;
    _mViewSellItem = 0;
	pFixedMenu_Ui = NULL;

	animation_life_a = NULL;
	animation_life_b = NULL;
	animation_lan_a = NULL;
	animation_lan_b = NULL;
    
    m_pLayer_main = NULL;

    pListView_fujing_main = NULL;
    pListView_shijie_main = NULL;
    pListView_chengshi_main = NULL;
    pListView_duiwu_main = NULL;
    pListView_siliao_main = NULL;
    pListView_bangpai_main = NULL;
    pListView_faction_main = NULL;
}

KgameWorld::~KgameWorld()
{
	if (g_GameWorld)
	{
		//delete g_GameWorld;
		g_GameWorld = NULL;

		/*if (RegData)
		{
		delete [] RegData;
		RegData = NULL;
		}*/
	}
	m_bIsPlayerInGame = false;
	m_bIsGameSevConnecting = false;
	m_skilPadIsOpen = false;
	m_itemsPadIsOpen = false;
	m_teamPadIsOpen = false;
	m_RoleStatePadIsOpen = false;
	m_itemExPadIsOpen = false;
	m_NpcDialogPadIsOpen = false;
	m_talkDialogPadIsOpen = false;
	m_shopDialogPadIsOpen = false;
	m_storeboxPadIsOpen = false;
	m_npcshopPadIsOpen = false;
	m_ProgressPadIsOpen = false;
	mainattackSkill = 0;
	chatoffsetY = 0;
	memset(auxiliaryskill, 0, sizeof(auxiliarySkillData) * MAX_FUZHUSKILL_COUNT);
	//memset(skillstick,0,sizeof(skillstickData) * MAX_FUZHUSKILL_COUNT);
	memset(m_msgChannelData, 0, sizeof(msgListData) * MAX_FUZHUSKILL_COUNT);
	ChannelSpr = NULL;
	if (animation_attack)
		animation_attack->release();
}

CCScene* KgameWorld::scene()
{
	// 'scene' is an autorelease object
	CCScene* scene = CCScene::create();
    winsize = Director::getInstance()->getWinSize();
    if(winsize.height < 500) {
        KONIS_OFFSET_TOP_FOR_WIDE_DEVICE = 40;
    }
    else {
        KONIS_OFFSET_TOP_FOR_WIDE_DEVICE = 0;
    }

	// 'layer' is an autorelease object
	KgameWorld* layer = KgameWorld::create();

    //if(winsize.height < 500) {
    //    layer->setScale(0.85);
    //}

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

// on "init" you need to initialize your instance
bool KgameWorld::init()
{
	//////////////////////////////
	// 1. super init first
	if (!CCLayer::init())
	{
		return false;
	}
	//cocos2d::Director::getInstance()->setAnimationInterval(1.0f / 120);
	//Director::getInstance()->setDisplayStats(true);   



	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();
	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;

	/*t_sprintf(nSprName, "%s","\\spr\\Ui3\\主界面\\mainbackground.spr");
	g_StrLower(nSprName);
	CCTexture2D *mainBackImg= _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);

	if (mainBackImg)
	{
		mainBackGround = Sprite::createWithTexture(mainBackImg);
		mainBackGround->setAnchorPoint(Vec2(0, 0));
		float _selX = visibleSize.width / mainBackGround->getContentSize().width;
		mainBackGround->setScaleX(_selX);
		mainBackGround->setPosition(origin);
		this->addChild(mainBackGround);
	}*/

	this->setTouchEnabled(true);
    this->setTouchMode(kCCTouchesAllAtOnce);
	this->scheduleUpdate();
	//this->setTouchMode(kCCTouchesOneByOne);
	nLoopCount = 0;
	timerStart.Passed(1);

	ParentNode_chat = NULL;
	ParentNode_map = NULL;
	ParentNode_npc = NULL;
	ParentNode_player = NULL;
	ParentNode_miss = NULL;
	ParentNode_miss_Special = NULL;
	//ParentNode_item=NULL;
	ParentNode_obj = NULL;
	//ParentNode_LeftSkill=NULL;
	ParentNode_ShortSkill = NULL;
	ParentNode_minmap = NULL;
	ParentNode_Bigmap = NULL;
	ParentNode_rolestate = NULL;
	ParentNode_npc_state = NULL;
	ParentNode_npcother = NULL;
	ParentNode_npcblood = NULL;
	ParentNode_objabove = NULL;

	nGameShader_NpcBlur = NULL;
	m_nUniformColor_NpcBlur = -1;

	/* nGameShader_Ice = NULL;
	 m_nUniformColor_Ice= - 1;

	 nGameShader_Green = NULL;
	 m_nUniformColor_Green= - 1;

	 nGameShader_Black = NULL;
	 m_nUniformColor_Black = -1;*/

	 //CCGLProgram * nGameShader = NULL;
	 //GLint m_nUniformColor = -1;
	 /*nGameShader_Green = CCShaderCache::sharedShaderCache()->programForKey(GLProgram::kCCShader_PositionTexture_uColor_green);
	 if (nGameShader_Green)
	 {
		 glUseProgram(nGameShader_Green->getProgram());
		 m_nUniformColor_Green = glGetUniformLocation(nGameShader_Green->getProgram(), "u_color");
		 GLfloat colors[4] = { 50.0f / 255.0f,128.0f / 255.0f,200.0f / 255.0f, 200.0f / 255.0f };
		 nGameShader_Green->setUniformLocationWith4fv(m_nUniformColor_Green, colors, 1);
	 }*/

	 /*nGameShader_Black = CCShaderCache::sharedShaderCache()->programForKey(GLProgram::kCCShader_PositionTexture_uColor_black);
	 if (nGameShader_Black)
	 {
		 glUseProgram(nGameShader_Black->getProgram());
		 m_nUniformColor_Black = glGetUniformLocation(nGameShader_Black->getProgram(), "u_color");
		 GLfloat colors[4] = { 50.0f / 255.0f,30.0f / 255.0f,40.0f / 255.0f, 200.0f / 255.0f };
		 nGameShader_Black->setUniformLocationWith4fv(m_nUniformColor_Black, colors, 1);
	 }*/
	 //nGameShader_Ice = NULL;
	 /*nGameShader_Ice = CCShaderCache::sharedShaderCache()->programForKey(GLProgram::kCCShader_PositionTexture_uColor_ice);
	 if (nGameShader_Ice)
	 {
		 glUseProgram(nGameShader_Ice->getProgram());
		 m_nUniformColor_Ice = glGetUniformLocation(nGameShader_Ice->getProgram(), "u_color");
		 GLfloat colors[4] = { 255.0f / 255.0f,127.0f / 255.0f,0 / 255.0f, 200.0f / 255.0f };
		 nGameShader_Ice->setUniformLocationWith4fv(m_nUniformColor_Ice, colors, 1);
	 }*/

	 /*CCGLProgram *	nGameShader = NULL;
	 GLint m_nUniformColor = -1;
	 nGameShader = CCShaderCache::sharedShaderCache()->programForKey(GLProgram::kCCShader_PositionTexture_uColor_red);
	 if (nGameShader)
	 {
		 glUseProgram(nGameShader->getProgram());
		 GLfloat colors[4] = { 200.0f / 255.0f,52.0f / 255.0f,21.0f / 255.0f, 200.0f / 255.0f };
		 nGameShader->setUniformLocationWith4fv(m_nUniformColor, colors, 1);
	 }*/
	 //nGameShader = NULL;
	 //nGameShader = CCShaderCache::sharedShaderCache()->programForKey(GLProgram::kCCShader_PositionTexture_uColor_gray); 
	 //if (nGameShader)
	 //{
	 //	glUseProgram(nGameShader->getProgram());
	 //	m_nUniformColor = glGetUniformLocation(nGameShader->getProgram(), "u_color"); 
	 //	GLfloat colors[4] = { 140.0f / 255.0f,140.0f / 255.0f,140.0f / 255.0f, 200.0f / 255.0f };
	 //	nGameShader->setUniformLocationWith4fv(m_nUniformColor, colors, 1); 
	 //}

	nGameShader_NpcBlur = CCShaderCache::sharedShaderCache()->programForKey(GLProgram::KCCShader_ClearBlackColor);
	if (nGameShader_NpcBlur)
	{
		glUseProgram(nGameShader_NpcBlur->getProgram());
		m_nUniformColor_NpcBlur = glGetUniformLocation(nGameShader_NpcBlur->getProgram(), "u_color");
	}

	ParentNode_objabove = CCNode::create();
	ParentNode_objabove->setAnchorPoint(ccp(0, 0));
	ParentNode_objabove->setPosition(ccp(0, 0));
	ParentNode_objabove->unscheduleAllCallbacks();
	ParentNode_objabove->unscheduleAllSelectors();
	this->addChild(ParentNode_objabove, ORDER_OBJ_ABOVE, OBJ_NODE_COUNT);

	if (__ui_model == UI_MODEL_CHUANQI)
	{//传奇ui模式
		ParentNode_main = CCNode::create();
		ParentNode_main->setAnchorPoint(ccp(0, 0));
		ParentNode_main->setPosition(ccp(origin.x, origin.y));
		ParentNode_main->unscheduleAllCallbacks();
		ParentNode_main->unscheduleAllSelectors();
		this->addChild(ParentNode_main, ORDER_UI_DIALOD);
	}

	ParentNode_ShortSkill = CCNode::create();
	ParentNode_ShortSkill->setAnchorPoint(ccp(0, 0));
	ParentNode_ShortSkill->setPosition(ccp(origin.x, origin.y));
	ParentNode_ShortSkill->unscheduleAllCallbacks();
	ParentNode_ShortSkill->unscheduleAllSelectors();

	this->addChild(ParentNode_ShortSkill, ORDER_UI_DIALOD, OBJ_NODE_SHORTKILL);

	ParentNode_chat = CCNode::create();
	ParentNode_chat->setAnchorPoint(ccp(0, 0));
	ParentNode_chat->setPosition(ccp(origin.x, origin.y));
	ParentNode_chat->unscheduleAllCallbacks();
	ParentNode_chat->unscheduleAllSelectors();
	this->addChild(ParentNode_chat, ORDER_UI_DIALOD, OBJ_NODE_CHAT);

	ParentNode_rolestate = CCNode::create();
	ParentNode_rolestate->setAnchorPoint(ccp(0, 0));
	ParentNode_rolestate->setPosition(ccp(0, 0));
	ParentNode_rolestate->unscheduleAllCallbacks();
	ParentNode_rolestate->unscheduleAllSelectors();
	this->addChild(ParentNode_rolestate, ORDER_UI_DIALOD, OBJ_NODE_ROLESTATE);

	ParentNode_minmap = CCNode::create();
	ParentNode_minmap->setAnchorPoint(ccp(0, 0));
	ParentNode_minmap->setPosition(ccp(0, 0));
	ParentNode_minmap->unscheduleAllCallbacks();
	ParentNode_minmap->unscheduleAllSelectors();
	this->addChild(ParentNode_minmap, ORDER_UI_DIALOD, OBJ_NODE_MINMAP); //ORDER_UI_DIALOD

	ParentNode_Bigmap = CCNode::create();
	ParentNode_Bigmap->setAnchorPoint(ccp(0, 0));
	ParentNode_Bigmap->setPosition(ccp(0, 0));
	ParentNode_Bigmap->unscheduleAllCallbacks();
	ParentNode_Bigmap->unscheduleAllSelectors();
	this->addChild(ParentNode_Bigmap, ORDER_TREE_HOUSE, OBJ_NODE_BIGMAP);

	ParentNode_map = CCNode::create();
	ParentNode_map->setAnchorPoint(ccp(0, 0));
	ParentNode_map->setPosition(ccp(origin.x, origin.y));
	ParentNode_map->unscheduleAllCallbacks();
	ParentNode_map->unscheduleAllSelectors();
	this->addChild(ParentNode_map, -1, OBJ_NODE_MAP);

	ParentNode_miss_Special = CCNode::create();
	ParentNode_miss_Special->setAnchorPoint(ccp(0, 0));
	ParentNode_miss_Special->setPosition(ccp(0, 0));
	ParentNode_miss_Special->unscheduleAllCallbacks();
	ParentNode_miss_Special->unscheduleAllSelectors();
	this->addChild(ParentNode_miss_Special, ORDER_NPC_PLAYER, OBJ_NODE_MISS_SPECIAL);

	ParentNode_miss = CCNode::create();
	ParentNode_miss->setAnchorPoint(ccp(0, 0));
	ParentNode_miss->setPosition(ccp(0, 0));
	ParentNode_miss->unscheduleAllCallbacks();
	ParentNode_miss->unscheduleAllSelectors();
	this->addChild(ParentNode_miss, ORDER_NPC_PLAYER, OBJ_NODE_MISS);
	//NPC
	ParentNode_npc = CCNode::create();
	ParentNode_npc->setAnchorPoint(ccp(0, 0));
	ParentNode_npc->setPosition(ccp(0, 0));
	ParentNode_npc->unscheduleAllCallbacks();
	ParentNode_npc->unscheduleAllSelectors();
	this->addChild(ParentNode_npc, ORDER_NPC_PLAYER, OBJ_NODE_NPC);

	ParentNode_npcother = CCNode::create();
	ParentNode_npcother->setAnchorPoint(ccp(0, 0));
	ParentNode_npcother->setPosition(ccp(origin.x, origin.y));
	ParentNode_npcother->unscheduleAllCallbacks();
	ParentNode_npcother->unscheduleAllSelectors();
	this->addChild(ParentNode_npcother, ORDER_MAP_UNDER, OBJ_NODE_NPC_OTHER);

	ParentNode_npcblood = CCNode::create();
	ParentNode_npcblood->setAnchorPoint(ccp(0, 0));
	ParentNode_npcblood->setPosition(ccp(origin.x, origin.y));
	ParentNode_npcblood->unscheduleAllCallbacks();
	ParentNode_npcblood->unscheduleAllSelectors();
	this->addChild(ParentNode_npcblood, ORDER_NPC_PLAYER, OBJ_NODE_NPC_BLOOD);


	ParentNode_npc_state = CCNode::create();
	ParentNode_npc_state->setAnchorPoint(ccp(0, 0));
	ParentNode_npc_state->setPosition(ccp(0, 0));
	ParentNode_npc_state->unscheduleAllCallbacks();
	ParentNode_npc_state->unscheduleAllSelectors();
	this->addChild(ParentNode_npc_state, ORDER_NPC_PLAYER, OBJ_NODE_SKILL_STATE);


	ParentNode_obj = CCNode::create();
	ParentNode_obj->setAnchorPoint(ccp(0, 0));
	ParentNode_obj->setPosition(ccp(origin.x, origin.y));
	ParentNode_obj->setPosition(ccp(origin.x, origin.y));
	ParentNode_obj->unscheduleAllCallbacks();
	ParentNode_obj->unscheduleAllSelectors();
	this->addChild(ParentNode_obj, ORDER_OBJ_MIDDLE, OBJ_NODE_OBJSET);


	lifeBatchNode = SpriteBatchNode::create("ui/state/normal.png"/*, 300*/);
	this->addChild(lifeBatchNode);

	if (!_ItemImmediaBoxLayer)
	{
		_ItemImmediaBoxLayer = KuiItemImmediaBox::create(this, callfuncN_selector(KgameWorld::closeImmediaPadCallback));
		this->addChild(_ItemImmediaBoxLayer, ORDER_UI_DIALOD, OBJ_NODE_IMMEDIA);
	}

	if (!taskTraceNode)
	{//任务追踪
		taskTraceNode = Kuitasktrace::create(this, callfuncN_selector(KgameWorld::closetasktracePadCallback));
		((Kuitasktrace*)taskTraceNode)->setCurPosition(Vec2(origin.x + 10 - 40, origin.y + visibleSize.height / 2 + 30));
		//((Kuitasktrace *)taskTraceNode)->setCurVisible(false);
		this->addChild(taskTraceNode, ORDER_UI_DIALOD, OBJ_NODE_TASKTRACE);
	}

    CCSprite* pMainSkillItem_BT = CCSprite::create("ui/at/mr-1.png");
    CCSprite* pMainSkillItem_Select = CCSprite::create("ui/at/mr-2.png");

	//主攻击技能按钮
	pMainSkillItem = RunScaleItem::create(
		pMainSkillItem_BT,
		pMainSkillItem_Select,
		this,
		menu_selector(KgameWorld::mianSkillCallback), 1.2f);
		//pMainSkillItem->setScale(1.2);
		pMainSkillItem->setPosition(ccp(visibleSize.width - pMainSkillItem->getContentSize().width / 2 - 45 + SKILL_M_OFFSET_X, //20
		pMainSkillItem->getContentSize().height / 2 + 30 + SKILL_M_OFFSET_Y));//10
	//底层控制条
	if (__ui_model == UI_MODEL_CHUANQI)
	{//传奇ui模式
		Texture2D* nPicTexture = _getinidata.getpicPath("\\ui\\main\\bg2.png");
		mainBackGround = Sprite::createWithTexture(nPicTexture);
		mainBackGround->setAnchorPoint(ccp(0, 0));
		mainBackGround->setPosition(ccp(0, 0));
		ParentNode_main->addChild(mainBackGround);

		timeLabel = Label::createWithTTF("00:00:00", _language_FontPath, __FontSize + 2);
		timeLabel->enableOutline(ccColor4B::BLACK, 1);
		timeLabel->setPosition(ccp(50, 13));
		mainBackGround->addChild(timeLabel);

		/*Sprite *runSpr = Sprite::create("ui/main/qiehuan001.png");
		runSpr->setAnchorPoint(ccp(0, 0));
		runSpr->setPosition(ccp(0, mainBackGround->getContentSize().height));
		ParentNode_main->addChild(runSpr);*/

		nPicTexture = _getinidata.getpicPath("\\ui\\main\\roleInfo.png");
		Sprite* roleInfo = Sprite::createWithTexture(nPicTexture);
		//	roleInfo = Sprite::create("ui/main/roleInfo.png");
		//Sprite *roleInfo = Sprite::create("ui/main/roleInfo.png");

		roleInfo->setAnchorPoint(ccp(0, 0));
		roleInfo->setTagbyKey("roleInfo");
		roleInfo->setPosition(ccp(roleInfo->getContentSize().width / 2 + 10, 5));
		//roleInfo->setScale(0.8);
		mainBackGround->addChild(roleInfo);

		//addGray(roleInfo); //设置灰色

		/*Texture2D* nPicTexture_1 = _getinidata.getpicPath("\\ui\\main\\hp1.png");
		Texture2D* nPicTexture_2 = _getinidata.getpicPath("\\ui\\main\\hp2.png");*/

		Texture2D* nPicTexture_1 = _getinidata.getpicPath("\\ui\\main\\life\\hongbanqiu_01_0.png");
		Texture2D* nPicTexture_2 = _getinidata.getpicPath("\\ui\\main\\life\\lanbanqiu_01.png");
		//眼睛
		Texture2D* nPicTexture_3 = _getinidata.getpicPath("\\ui\\main\\life\\longyan_01.png");
		/*m_xuetiao = cocos2d::ui::LoadingBar::create(nPicTexture_1, 100);
		m_xuetiao->setAnchorPoint(ccp(0, 0));
		m_lantiao = cocos2d::ui::LoadingBar::create(nPicTexture_2, 100);
		m_lantiao->setAnchorPoint(ccp(0, 0));*/

		m_xuetiao = Sprite::createWithTexture(nPicTexture_1);
		//m_xuetiao->setFlippedX(true);
		_bakLifeTextureSize_a = m_xuetiao->getContentSize();
		m_xuetiao->setAnchorPoint(ccp(0, 0.5));
		m_lantiao = Sprite::createWithTexture(nPicTexture_2);
		//m_lantiao->setFlippedX(true);
		_bakLanTextureSize_a = m_lantiao->getContentSize();
		m_lantiao->setAnchorPoint(ccp(0, 0.5));

		m_xuetiao->setScale(0.8);
		m_lantiao->setScale(0.82);

		m_xuetiao->setRotation(-90);
		m_lantiao->setRotation(-90);

		/*m_xuetiao->setPosition(ccp(roleInfo->getContentSize().width - m_xuetiao->getContentSize().height + 3, 35));
		m_lantiao->setPosition(ccp(roleInfo->getContentSize().width / 2 - 2 + m_lantiao->getContentSize().height / 2, 35));*/

		m_xuetiao->setPosition(ccp(roleInfo->getContentSize().width / 2 - m_xuetiao->getContentSize().height / 2 + 5, 35));
		m_lantiao->setPosition(ccp(roleInfo->getContentSize().width / 2 - 11 + m_lantiao->getContentSize().height / 2, 34));

		roleInfo->addChild(m_xuetiao);
		roleInfo->addChild(m_lantiao);


		Sprite* m_eyes = Sprite::createWithTexture(nPicTexture_3);

		m_eyes->setPosition(ccp(50, roleInfo->getContentSize().height - 20));
		m_eyes->setScale(0.8);
		m_eyes->setRotation(-90);
		roleInfo->addChild(m_eyes);
		//nPicTexture_1 = _getinidata.getpicPath("\\ui\\main\\life\\hongyemian_01.png");
		//nPicTexture_2 = _getinidata.getpicPath("\\ui\\main\\life\\lanyemian_01.png");
		//m_xuetiao_top = Sprite::createWithTexture(nPicTexture_1);
		//_bakLifeTextureSize_top = m_xuetiao_top->getContentSize();
		//m_xuetiao_top->setAnchorPoint(ccp(0, 0.5));
		//m_lantiao_top = Sprite::createWithTexture(nPicTexture_2);
		//_bakLanTextureSize_top = m_lantiao_top->getContentSize();
		//m_lantiao_top->setAnchorPoint(ccp(0, 0.5));


		///*m_xuetiao_top->setScale(0.8);
		//m_lantiao_top->setScale(0.82);*/
		//m_xuetiao_top->setRotation(90);
		//m_lantiao_top->setRotation(90);

		//m_xuetiao_top->setPosition(ccp(100, 0));
		//m_lantiao_top->setPosition(ccp(150, m_lantiao->getContentSize().height));

		//m_xuetiao->addChild(m_xuetiao_top);
		//m_lantiao->addChild(m_lantiao_top);

		//NodeGrid *_target1 = NodeGrid::create();
		//NodeGrid *_target2 = NodeGrid::create();

		//_target1->addChild(m_xuetiao);
		//_target2->addChild(m_lantiao);
		//roleInfo->addChild(_target1);
		//roleInfo->addChild(_target2);

		//auto waves = Waves::create(5, Size(10, 10), 5, 5, true, false);
		//auto shaky = Shaky3D::create(5, Size(15, 10), 2, false);

		//auto shaky3d = Shaky3D::create(3, Size(15, 10), 2, false); // ShakyTiles3D::create(3, Size(16, 12), 2, false);
		//Waves::create(时间, 晃动网格大小, 波动速度, 振幅, 是否水平波动, 是否垂直波动);
		//_target1->runAction(RepeatForever::create(waves));
		//_target2->runAction(RepeatForever::create(waves));

		ParentNode_chat->setPosition(ccp(origin.x, origin.y + mainBackGround->getContentSize().height + 20));
		//ParentNode_ShortSkill->setPositionX(origin.x+mainBackGround->getContentSize().width/2);
		//菜单
		Texture2D* norTexture_1 = _getinidata.getpicPath("\\ui\\main\\qiehuan001.png");
		Texture2D* selTexture_2 = _getinidata.getpicPath("\\ui\\main\\qiehuan002.png");

		CCMenuItemImage* pRunItem = CCMenuItemImage::createWithTexture(
			norTexture_1,//"ui/main/qiehuan001.png",
			selTexture_2,//"ui/main/qiehuan002.png",
			selTexture_2,
			this,
			menu_selector(KgameWorld::mRunModelCallback));
		pRunItem->setAnchorPoint(Vec2(0, 0));
		pRunItem->setPosition(Vec2(0, mainBackGround->getContentSize().height - 2));


		norTexture_1 = _getinidata.getpicPath("\\ui\\main\\cmd.png");
		selTexture_2 = _getinidata.getpicPath("\\ui\\main\\cmd2.png");
		CCMenuItemImage* pMenuItem = CCMenuItemImage::createWithTexture(
			norTexture_1,//"ui/main/cmd.png",
			selTexture_2,//"ui/main/cmd2.png",
			selTexture_2,
			this,
			menu_selector(KgameWorld::menuCallback));
		pMenuItem->setAnchorPoint(Vec2(0, 0));
		pMenuItem->setPosition(Vec2(roleInfo->getPosition().x + 30, roleInfo->getPosition().y + 20));

		norTexture_1 = _getinidata.getpicPath("\\ui\\main\\liao001.png");
		selTexture_2 = _getinidata.getpicPath("\\ui\\main\\liao001.png");
		CCMenuItemImage* pchaItem = CCMenuItemImage::createWithTexture(
			norTexture_1,//"ui/main/liao001.png",
			selTexture_2,//"ui/main/liao001.png",
			selTexture_2,
			this,
			menu_selector(KgameWorld::playerfunCallback));
		pchaItem->setAnchorPoint(Vec2(0, 0));
		pchaItem->setPosition(Vec2(roleInfo->getPosition().x + roleInfo->getContentSize().width - 65, roleInfo->getPosition().y + 20));

		norTexture_1 = _getinidata.getpicPath("\\ui\\main\\fan1.png");
		selTexture_2 = _getinidata.getpicPath("\\ui\\main\\fan2.png");
		CCMenuItemImage* phideMenuItem = CCMenuItemImage::createWithTexture(
			norTexture_1,//"ui/main/fan1.png",
			selTexture_2,//"ui/main/fan2.png",
			selTexture_2,
			this,
			menu_selector(KgameWorld::hideMenuCallback));
		phideMenuItem->setAnchorPoint(Vec2(0, 0));
		Vec2 Pos = _ItemImmediaBoxLayer->getcurPosition();
		//	phideMenuItem->setPosition(Vec2(origin.x + visibleSize.width - 46 * 4-10 - phideMenuItem->getContentSize().width, Pos.y));
		phideMenuItem->setPosition(Vec2(origin.x + visibleSize.width - phideMenuItem->getContentSize().width, Pos.y));

		Point nTemPos = pMainSkillItem->getPosition();
		Size  nTemSize = pMainSkillItem->getContentSize();
		norTexture_1 = _getinidata.getpicPath("\\ui\\main\\renwu1.png");//("\\ui\\main\\wanjia.png");// 
		selTexture_2 = _getinidata.getpicPath("\\ui\\main\\renwu2.png");//("\\ui\\main\\wanjia-on.png");// 
		CCMenuItemImage* renwuItem = CCMenuItemImage::createWithTexture(
			norTexture_1,//"ui/main/fan1.png",
			selTexture_2,//"ui/main/fan2.png",
			selTexture_2,
			this,
			menu_selector(KgameWorld::fixedattackCallback));
		renwuItem->setAnchorPoint(Vec2(0, 0));
		renwuItem->setTagbyKey("renwu");
		renwuItem->setPosition(Vec2(nTemPos.x, nTemPos.y + nTemSize.height - 20));
		//renwuItem->setPosition(Vec2(nTemPos.x+20, nTemPos.y));
		//renwuItem->setScale(0.7);

		norTexture_1 = _getinidata.getpicPath("\\ui\\main\\guaiwu1.png");//("\\ui\\main\\gauiwu.png");// 
		selTexture_2 = _getinidata.getpicPath("\\ui\\main\\guaiwu2.png");//("\\ui\\main\\guaiwu-on.png");// 
		CCMenuItemImage* guaiwuItem = CCMenuItemImage::createWithTexture(
			norTexture_1,//"ui/main/fan1.png",
			selTexture_2,//"ui/main/fan2.png",
			selTexture_2,
			this,
			menu_selector(KgameWorld::fixedattackCallback));
		guaiwuItem->setAnchorPoint(Vec2(0, 0));
		guaiwuItem->setTagbyKey("guaiwu");
		guaiwuItem->setPosition(Vec2(nTemPos.x, nTemPos.y + nTemSize.height - 120));
		//guaiwuItem->setPosition(Vec2(nTemPos.x- nTemSize.width/2-30, nTemPos.y + nTemSize.height - 140));
		//guaiwuItem->setScale(0.7);


		renwuItem->setRotation(45);
		guaiwuItem->setRotation(-135);


		//隐藏/显示 任务追踪
		norTexture_1 = _getinidata.getpicPath("\\ui\\main\\task02.png");
		selTexture_2 = _getinidata.getpicPath("\\ui\\main\\task01.png");
		CCMenuItemImage* phideTaskItem = CCMenuItemImage::createWithTexture(
			norTexture_1,//"ui/main/fan1.png",
			selTexture_2,//"ui/main/fan2.png",
			selTexture_2,
			this,
			menu_selector(KgameWorld::hideTaskCallback));
		phideTaskItem->setAnchorPoint(Vec2(0, 0));
		Vec2 _pos = ((Kuitasktrace*)taskTraceNode)->getcurPosition();
		//	phideMenuItem->setPosition(Vec2(origin.x + visibleSize.width - 46 * 4-10 - phideMenuItem->getContentSize().width, Pos.y));
		phideTaskItem->setPosition(Vec2(origin.x/*+((Kuitasktrace*)taskTraceNode)->getcurSize().width*/ - 20, _pos.y + ((Kuitasktrace*)taskTraceNode)->getcurSize().height / 2));


		pFixedMenu_Ui = CCMenu::create(pRunItem, pMenuItem, pchaItem, phideMenuItem, renwuItem, guaiwuItem, phideTaskItem, NULL);
		pFixedMenu_Ui->setPosition(Vec2(0, 0));
		ParentNode_main->addChild(pFixedMenu_Ui);

		//ParticleGalaxy  ParticleMeteor
		/*auto _emitter = ParticleMeteor::create();
		roleInfo->addChild(_emitter);
		_emitter->setTexture(Director::getInstance()->getTextureCache()->addImage("ui/main/fire.png"));
		_emitter->setScale(0.08);
		_emitter->setPosition(57, roleInfo->getContentSize().height -16);
		_emitter->setRotation(-60);*/


		Rect rect = Rect::ZERO;
		animation_life_a = CCAnimation::create();
		int j;
		char nTempPath[128];
		for (j = 1; j < 9; j++)
		{
			t_sprintf(nTempPath, "\\ui\\main\\life\\hongbanqiu_%02d.png", j);

			norTexture_1 = _getinidata.getpicPath(nTempPath);
			if (norTexture_1)
			{
				rect.size = norTexture_1->getContentSize();

				animation_life_a->addSpriteFrameWithTexture(norTexture_1, rect);
			}
		}
		animation_life_a->setDelayPerUnit(0.05f);
		animation_life_a->setLoops(-1);
		animation_life_a->setRestoreOriginalFrame(TRUE);


		animation_lan_a = CCAnimation::create();
		for (j = 1; j < 9; j++)
		{
			t_sprintf(nTempPath, "\\ui\\main\\life\\lanbanqiu_%02d.png", j);

			norTexture_1 = _getinidata.getpicPath(nTempPath);
			if (norTexture_1)
			{
				rect.size = norTexture_1->getContentSize();
				//norTexture_1->setFlippedX(true);
				animation_lan_a->addSpriteFrameWithTexture(norTexture_1, rect);
			}
		}
		animation_lan_a->setDelayPerUnit(0.05f);
		animation_lan_a->setLoops(-1);
		animation_lan_a->setRestoreOriginalFrame(TRUE);

		//m_xuetiao->setFlippedX(true);
		//m_lantiao->setFlippedX(true);
		//m_lantiao->setFlippedY(true);

		m_xuetiao->runAction(Sequence::create(Animate::create(animation_life_a), NULL/*CCCallFunc::create(this, callfunc_selector(KgameWorld::lifeFinish))*/, NULL));
		m_lantiao->runAction(Sequence::create(Animate::create(animation_lan_a), NULL/*CCCallFunc::create(this, callfunc_selector(KgameWorld::lifeFinish))*/, NULL));

		//眼睛
		CCAnimation* animation_eye = CCAnimation::create();
		for (j = 1; j < 11; j++)
		{
			t_sprintf(nTempPath, "\\ui\\main\\life\\longyan_%02d.png", j);

			norTexture_1 = _getinidata.getpicPath(nTempPath);
			if (norTexture_1)
			{
				rect.size = norTexture_1->getContentSize();
				animation_eye->addSpriteFrameWithTexture(norTexture_1, rect);
			}
		}
		animation_eye->setDelayPerUnit(0.05f);
		animation_eye->setLoops(-1);
		animation_eye->setRestoreOriginalFrame(TRUE);

		m_eyes->runAction(Sequence::create(Animate::create(animation_eye), NULL, NULL));

		//animation_life_top = CCAnimation::create();
		//for (j = 1; j < 9; j++)
		//{
		//	t_sprintf(nTempPath, "\\ui\\main\\life\\hongyemian_%02d.png", j);

		//	norTexture_1 = _getinidata.getpicPath(nTempPath);
		//	if (norTexture_1)
		//	{
		//		rect.size = norTexture_1->getContentSize();
		//		//norTexture_1->setFlippedX(true);
		//		animation_life_top->addSpriteFrameWithTexture(norTexture_1, rect);
		//	}
		//}
		//animation_life_top->setDelayPerUnit(0.05f);
		//animation_life_top->setLoops(-1);
		//animation_life_top->setRestoreOriginalFrame(TRUE);


		//animation_lan_top = CCAnimation::create();
		//for (j = 1; j < 9; j++)
		//{
		//	t_sprintf(nTempPath, "\\ui\\main\\life\\lanyemian_%02d.png", j);

		//	norTexture_1 = _getinidata.getpicPath(nTempPath);
		//	if (norTexture_1)
		//	{
		//		rect.size = norTexture_1->getContentSize();
		//		//norTexture_1->setFlippedX(true);
		//		animation_lan_top->addSpriteFrameWithTexture(norTexture_1, rect);
		//	}
		//}
		//animation_lan_top->setDelayPerUnit(0.05f);
		//animation_lan_top->setLoops(-1);
		//animation_lan_top->setRestoreOriginalFrame(TRUE);


		//m_xuetiao_top->runAction(Sequence::create(Animate::create(animation_life_top), NULL,NULL));
		//m_lantiao_top->runAction(Sequence::create(Animate::create(animation_lan_top), NULL, NULL));


	}

	attackSpr_dir = CCSprite::create("selpic/pkno1tong-012.png");
	//attackSpr_dir->setAnchorPoint(ccp(0,0));
	attackSpr_dir->setVisible(false);
	this->addChild(attackSpr_dir, ORDER_TREE_HOUSE, OBJ_NODE_COUNT + 1);

	CCMenuItemImage* pRoleeqItem = NULL;
	CCMenuItemImage* ppItemsItem = NULL;
	//char nSprName[128] = { 0 };
	//int m_nWidth, m_nHeight, nFrams;
	t_sprintf(nSprName, "%s", SPR_PATH_SHUXING); //"\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);

	float nScale = 1.5;

	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
		nScale = 2.0;//2.0

	if (SPR_PATH_KIND == 2)
		nScale = 0.31;//0.31

	CCTexture2D* pRole = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pRole)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = pRole;
			pSelectedTexture = pRole;
			pDisabledTexture = pRole;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}

		pRoleeqItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mRoleStatusCallback));
		//pRoleeqItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y+280));//??????
		//if (SPR_PATH_KIND == 1)
		pRoleeqItem->setScale(nScale, nScale);
	}

	t_sprintf(nSprName, "%s", SPR_PATH_BEIBAO); //"\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pItems = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pItems)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = pItems;
			pSelectedTexture = pItems;
			pDisabledTexture = pItems;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}

		ppItemsItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mItemsCallback));
		//ppItemsItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y+280));//??????
		//if (SPR_PATH_KIND == 1)
		ppItemsItem->setScale(nScale, nScale);
	}

	CCMenuItemImage* pItemExItem = NULL;
	t_sprintf(nSprName, "%s", SPR_PATH_ZIMUDAI); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);

	CCTexture2D* pItemEx = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pItemEx)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = pItemEx;
			pSelectedTexture = pItemEx;
			pDisabledTexture = pItemEx;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}

		pItemExItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mItemExCallback));
		//if (SPR_PATH_KIND == 1)
		pItemExItem->setScale(nScale, nScale);
	}


	CCMenuItemImage* pSkillsItem = NULL;
	t_sprintf(nSprName, "%s", SPR_PATH_JINENG); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pSkills = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pSkills)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = pSkills;
			pSelectedTexture = pSkills;
			pDisabledTexture = pSkills;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}


		pSkillsItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mSkillsCallback));
		//if (SPR_PATH_KIND == 1)
		pSkillsItem->setScale(nScale, nScale);
	}

	CCMenuItemImage* pTeamItem = NULL;
	t_sprintf(nSprName, "%s", SPR_PATH_TEAM); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pTeam = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTeam)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = pTeam;
			pSelectedTexture = pTeam;
			pDisabledTexture = pTeam;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}


		pTeamItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mTeamCallback));
		//pTeamItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y+280));//??????
		//if (SPR_PATH_KIND == 1)
		pTeamItem->setScale(nScale, nScale);
	}

	CCMenuItemImage* ptaskItem = NULL;
	t_sprintf(nSprName, "%s", SPR_PATH_TASK); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* ptask = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (ptask)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = ptask;
			pSelectedTexture = ptask;
			pDisabledTexture = ptask;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}


		ptaskItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mTaskCallback));
		//pFactionItem->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y+280));//??????
		//if (SPR_PATH_KIND == 1)
		ptaskItem->setScale(nScale, nScale);
	}
	//打坐
	CCMenuItemImage* pSitItem;
	t_sprintf(nSprName, "%s", SPR_PATH_SIT);
	g_StrLower(nSprName);
	CCTexture2D* pSit = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pSit)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = pSit;
			pDisabledTexture = pSit;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}


		pSitItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::mianSitCallback));

		if (SPR_PATH_KIND == 1)
			pSitItem->setScale(nScale + 0.2, nScale + 0.2);
		else
			pSitItem->setScale(nScale, nScale);
	}
	//骑马
	CCMenuItemImage* pHorseItem;
	t_sprintf(nSprName, "%s", SPR_PATH_HORSE);
	g_StrLower(nSprName);
	CCTexture2D* pHorse = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pHorse)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		if (SPR_PATH_KIND == 2)
		{
			pNormalTexture = pHorse;
			pDisabledTexture = pHorse;
		}
		else
		{
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		}


		pHorseItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::mianHorseCallback));

		if (SPR_PATH_KIND == 1)
			pHorseItem->setScale(nScale + 0.2, nScale + 0.2);
		else
			pHorseItem->setScale(nScale, nScale);
	}


	pTopControlMenu = NULL;
	pTopControlMenu = CCMenu::create(pRoleeqItem, ppItemsItem, pItemExItem, pSkillsItem, ptaskItem, pTeamItem, pSitItem, pHorseItem, NULL); //,pPaiItem,pQizItem,
	//pControlMenu->alignItemsVertically();     //?????????????
		//pControlMenu->alignItemsHorizontally();    //???????kDefaultPadding=5??
	pTopControlMenu->alignItemsHorizontally();             //???????? ???????kDefaultPadding=5??
	pTopControlMenu->alignItemsHorizontallyWithPadding(2);//?????????
	//pControlMenu->alignItemsInRows(3,2,1,NULL);       -pControlMenu->getContentSize().width/2 ?
	//pControlMenu->alignItemsVertica;llyWithPadding(20);//??????
	pTopControlMenu->setTouchEnabled(false);
	pTopControlMenu->setVisible(false);
	pTopControlMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height + origin.y + 100));//30
	this->addChild(pTopControlMenu, ORDER_UI_DIALOD);

	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
	{
		pTopControlMenu->setTouchEnabled(true);
		pTopControlMenu->setVisible(true);
		pTopControlMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, mainBackGround->getContentSize().height));//30
	}

	float ui_offset = 0.0;

	CCMenuItemImage* pExchangeItem;
	t_sprintf(nSprName, "%s", SPR_PATH_JIAOYI);
	g_StrLower(nSprName);
	CCTexture2D* pExc = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pExc)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pExchangeItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::mianExcCallback));

		if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
			pExchangeItem->setScale(BTNSCAE + ui_offset, BTNSCAE + ui_offset);
		else
			pExchangeItem->setScale(BTNSCAE, BTNSCAE);

		pExchangeItem->setPosition(ccp(origin.x + BTNOFFSETX,
			pExchangeItem->getContentSize().height / 2 + 180 + BTNOFFSETY));
	}
	CCMenuItemImage* pPkItem;
	t_sprintf(nSprName, "%s", SPR_PATH_PK);
	g_StrLower(nSprName);
	CCTexture2D* pPk = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPk)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pPkItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::mianPkCallback));

		if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
			pPkItem->setScale(BTNSCAE + ui_offset, BTNSCAE + ui_offset);
		else
			pPkItem->setScale(BTNSCAE, BTNSCAE);

		pPkItem->setPosition(ccp(origin.x + BTNOFFSETX,
			pPkItem->getContentSize().height / 2 + 140 + BTNOFFSETY));
	}

	CCMenuItemImage* pRunItem;
	t_sprintf(nSprName, "%s", SPR_PATH_RUN);
	g_StrLower(nSprName);
	CCTexture2D* pRun = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pRun)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pRunItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::mianRunCallback));
		pRunItem->setScale(BTNSCAE, BTNSCAE);
		if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
			pRunItem->setScale(BTNSCAE + ui_offset, BTNSCAE + ui_offset);
		else
			pRunItem->setScale(BTNSCAE, BTNSCAE);

		pRunItem->setPosition(ccp(origin.x + BTNOFFSETX,
			pRunItem->getContentSize().height / 2 + 100 + BTNOFFSETY));
	}


	//帮派
	CCMenuItemImage* pFactionItem = NULL;
	t_sprintf(nSprName, "%s", SPR_PATH_TONG); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pFaction = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pFaction)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pFactionItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mFactionCallback));
		//if (SPR_PATH_KIND == 1)
		//	pFactionItem->setScale(nScale, nScale);
		if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
			pFactionItem->setScale(BTNSCAE - 0.3 + ui_offset, BTNSCAE - 0.3 + ui_offset);
		else
			pFactionItem->setScale(BTNSCAE - 0.3, BTNSCAE - 0.3);

		pFactionItem->setPosition(ccp(origin.x + BTNOFFSETX,
			pFactionItem->getContentSize().height / 2 + 60 + BTNOFFSETY));
	}
    CCLOG("Kgame 1397");
	//设置
	CCMenuItemImage* pOptionsItem = NULL;
	t_sprintf(nSprName, "%s", SPR_PATH_SYSTEM); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pOptions = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pOptions)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pOptionsItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mOptionsCallback));

		//if (SPR_PATH_KIND == 1)
		//		pOptionsItem->setScale(nScale, nScale);
		if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
			pOptionsItem->setScale(BTNSCAE - 0.3 + ui_offset, BTNSCAE - 0.3 + ui_offset);
		else
			pOptionsItem->setScale(BTNSCAE - 0.3, BTNSCAE - 0.3);

		pOptionsItem->setPosition(ccp(origin.x + BTNOFFSETX,
			pOptionsItem->getContentSize().height / 2 + 20 + BTNOFFSETY));
	}



	pcontrolMenu = CCMenu::create( pOptionsItem, NULL);//pExchangeItem, pPkItem, pRunItem, pFactionItem,
    CCLOG("Kgame 1432");
	//pControlMenu->alignItemsVertically();     //?????????????
	//pControlMenu->alignItemsHorizontally();    //???????kDefaultPadding=5??
	pcontrolMenu->alignItemsHorizontally();             //???????? ???????kDefaultPadding=5??
	pcontrolMenu->alignItemsHorizontallyWithPadding(1);//?????????
	 //pControlMenu->alignItemsInRows(3,2,1,NULL);       -pControlMenu->getContentSize().width/2 ?
	 //pControlMenu->alignItemsVerticallyWithPadding(20);//??????
	pcontrolMenu->setTouchEnabled(false);
	pcontrolMenu->setVisible(false);
	pcontrolMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height + origin.y + 100));//CCPointMake(0,0)
   //pcontrolMenu->setPosition(CCPointMake(0,0));
	this->addChild(pcontrolMenu, ORDER_UI_DIALOD);

	if (__ui_model == UI_MODEL_CHUANQI)
	{//传奇ui模式
		//pcontrolMenu->setTouchEnabled(true);
		//pcontrolMenu->setVisible(true);
		Vec2 Pos = _ItemImmediaBoxLayer->getcurPosition();
		pcontrolMenu->setPosition(Vec2(origin.x + visibleSize.width - pExchangeItem->getContentSize().width * 5 - 5, Pos.y + 30));
		//pcontrolMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height/2 + origin.y + 100));
	}


	actionManager = CCDirector::sharedDirector()->getActionManager();

	animation_attack = CCAnimation::create();//???????????
	_Maniattack_State = CCSprite::create();
	_Maniattack_State->setPosition(ccp(pMainSkillItem->getPosition().x + origin.x, pMainSkillItem->getPosition().y + origin.y));
	//_Maniattack_State->setVisible(false);
	this->addChild(_Maniattack_State, ORDER_COUNT);//?????

	int j;
	char nTempPath[128];
	for (j = 0; j < 6; j++)
	{
		t_sprintf(nTempPath, "attack/attack_%d.png", j);
		animation_attack->addSpriteFrameWithFileName(nTempPath);//??????????????????
	}
	animation_attack->setDelayPerUnit(0.05f);
	animation_attack->setLoops(1);
	animation_attack->setRestoreOriginalFrame(TRUE);
	animation_attack->retain();
	//Attackanimate = CCAnimate::create(animation_attack);
	//CCAnimationCache::sharedAnimationCache()->addAnimation(animation_attack,"main_attack");

	CCSprite* controlSprite = CCSprite::create("yaoganx.png");
	controlSprite->setScale(1.3);

	CCSprite* ygSprite = CCSprite::create("yaoganz.png");//"yaoganz.png"
	ygSprite->setOpacity(100);

	joystick = HRocker::HRockerWithCenter(ccp(100.0f, 100.0f), 120.0f, controlSprite, ygSprite, true);
	this->addChild(joystick, ORDER_UI_DIALOD);
	if (joystick)
	{
		joystick->setCoreShell(g_pCoreShell);
	}

	KskillMenu = KuiMyMenu::menuWithItem(NULL, KONIS_OFFSET_TOP_FOR_WIDE_DEVICE);

	KskillMenu->setDialogPosition(Vec2(SKILL_M_OFFSET_X, SKILL_M_OFFSET_Y/*visibleSize.width / 2, - visibleSize.height / 2*/));

	this->addChild(KskillMenu, ORDER_UI_DIALOD + 1);

	CCRect CCRectZero;
    CCLOG("Kgame 1497");
	CCSize nchatsize;
	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
		nchatsize = Size(350, 6);
	else
	{
		CCSprite* tiliSprite = CCSprite::create("ui/tili.png");
		tiliSprite->setAnchorPoint(ccp(0, 0));
		nchatsize = tiliSprite->getContentSize();
		tiliSprite->setScaleY(1.5);
		tiliSprite->setPosition(ccp(visibleSize.width / 2 - nchatsize.width / 2 - 60, 1));
		ParentNode_chat->addChild(tiliSprite, 1, CHAT_NODE_TILI);
	}

	float nChatTempH = 20;

	ccColor3B nChatbgColor = { 0,0,0 }; //255,255,0 ??
	ccColor4B color_4 = ccc4(0, 0, 0, 150);
	CCLayerColor* MainChatSprite = CCLayerColor::create(color_4);//?????
	MainChatSprite->setAnchorPoint(ccp(0, 0));
	CCRectZero = CCRectMake(0, 0, nchatsize.width, 30);
	MainChatSprite->setContentSize(CCRectZero.size);

	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
		MainChatSprite->setPosition(ccp(visibleSize.width / 2 - nchatsize.width / 2 - origin.x, 1));
	else
		MainChatSprite->setPosition(ccp(visibleSize.width / 2 - nchatsize.width / 2 - 60, 1));

	ParentNode_chat->addChild(MainChatSprite, 0, CHAT_NODE_BGSPR);

	//chatLayer = KuiChatList::create(Size(nchatsize.width, 50), this, callfuncN_selector(KgameWorld::closeChatlistPad));
	//if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
	//	chatLayer->_setPosition(ccp(visibleSize.width / 2 - nchatsize.width / 2 - origin.x, 32));
	//ParentNode_chat->addChild(chatLayer, ORDER_UI_DIALOD, CHAT_NODE_CHATLIST);
	
    CCLOG("Kgame 1533");
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\主界面按钮-附近频道选择.spr");
	g_StrLower(nSprName);
	//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
	CCSprite* btn_normal_sprite = NULL;
	CCSprite* btn_select_sprite = NULL;
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
	if (bgCur)
		btn_normal_sprite = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
	if (bgCur)
		btn_select_sprite = CCSprite::createWithTexture(bgCur);
	ChannelSpr = CCMenuItemSprite::create(btn_normal_sprite, btn_select_sprite, NULL, this, menu_selector(KgameWorld::hidechatCallback));
	ChannelSpr->setPosition(ccp(5, -4));
	//ChannelSpr->setNormalImage();  ??????????
	t_sprintf(nSprName, "%s", "\\Spr\\UI3\\主界面\\聊天输入条.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur)
	{
		CCSprite* inputSpr = CCSprite::createWithTexture(bgCur);
		inputSpr->setAnchorPoint(ccp(0, 0));
		inputSpr->setPosition(ccp(2, 0 /*nChatTempH*/));
		float nTempScaleX = MainChatSprite->getContentSize().width / inputSpr->getContentSize().width;
		inputSpr->setScaleX(nTempScaleX);
		MainChatSprite->addChild(inputSpr, 1);
	}
	//???????
	ui::Scale9Sprite* pBg = ui::Scale9Sprite::create();
	inputEditBox = ui::EditBox::create(CCSize(265, 24), pBg);
	const ccColor3B nfcolor = { 255,255,255 };
	if (inputEditBox)
	{
		inputEditBox->setPlaceHolder(translate(strCoreInfo["G_TEXT_INPUT_MSG"].c_str()).c_str());
		inputEditBox->setFontColor(nfcolor);
		inputEditBox->setFontName(_language_FontPath.c_str());
		inputEditBox->setFontSize(16);
		inputEditBox->setMaxLength(256);
		inputEditBox->setPosition(ccp(ChannelSpr->getContentSize().width + 145, nChatTempH - 3));
		inputEditBox->setInputMode(ui::EditBox::InputMode::ANY);
		inputEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		MainChatSprite->addChild(inputEditBox, 2);
		inputEditBox->setDelegate(this);
	}
	//???鰴?
	/*t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\表情\\01.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur)
	{
		CCSprite *picSpr = CCSprite::createWithTexture(bgCur);
		picSpr->setPosition(ccp(MainChatSprite->getContentSize().width - picSpr->getContentSize().width - 15, nChatTempH + 1));
		MainChatSprite->addChild(picSpr, 2);
	}*/
    CCLOG("Kgame 1591");
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\主界面按钮-聊天发送.spr");
    t_sprintf(nSprName, "%s", "\\ui\\chatlist\\chatbox.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur)
		btn_normal_sprite = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur)
		btn_select_sprite = CCSprite::createWithTexture(bgCur);

	CCMenuItemSprite* chatsendSpr = CCMenuItemSprite::create(btn_normal_sprite, btn_select_sprite, NULL, this, menu_selector(KgameWorld::onsendCallback));
	chatsendSpr->setScaleX(3.0);
	chatsendSpr->setPosition(ccp(MainChatSprite->getContentSize().width - btn_normal_sprite->getContentSize().width * 2, -4));

	CCMenu* pchatMenu = CCMenu::create(ChannelSpr, chatsendSpr, NULL);
	pchatMenu->setPosition(ccp(10, nChatTempH));
	MainChatSprite->addChild(pchatMenu, 2);

    CCLOG("Kgame 1609");
	CCMenuItemImage* pPaiItem = NULL;
	t_sprintf(nSprName, "%s", "\\spr\\ui3\\主界面\\newui\\拍卖行按钮.spr");
	g_StrLower(nSprName);
	CCTexture2D* pPai = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPai)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pPaiItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mPaimaiCallback));
		pPaiItem->setScale(0.8, 0.8);
		pPaiItem->setPosition(ccp(-50, -30));
	}
    CCLOG("Kgame 1631");
	CCMenuItemImage* pQizItem = NULL;
	t_sprintf(nSprName, "%s", "\\spr\\UI3\\主界面\\newui\\奇珍阁按钮.spr");
	g_StrLower(nSprName);
	CCTexture2D* pQiz = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pQiz)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pQizItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KgameWorld::mQizCallback));
		pQizItem->setScale(0.8, 0.8);

		/*if (nDisPlayMoDel == UI_SDISPLAY_MODEL_800)
			pQizItem->setPosition(ccp(-50, -60));
		else*/
		pQizItem->setPosition(ccp(-50, -60));
	}
	////?????
	//CCSprite *nRoleStateMainNode = CCSprite::create("ui/rolestate.png");
	//nRoleStateMainNode->setAnchorPoint(ccp(0,0));
	//CCSize nbgsize = nRoleStateMainNode->getContentSize(); //????
	//?????
	//	pRoleNameLabel=NULL;
	//pRoleNameLabel = LabelTTF::create("",_language_FontPath, 12);
	//ccColor3B nNameColor={255,255,0}; //255,255,0 ??
	//pRoleNameLabel->setColor(Color3B::YELLOW);
	//pRoleNameLabel->setAnchorPoint(ccp(0,0));
	//pRoleNameLabel->setPosition(ccp(70,40));
	//nRoleStateMainNode->addChild(pRoleNameLabel,1,ROLESTATE_NODE_NAME);
	//??????
	/*CCSprite *nRoleStateLifeNode = CCSprite::create("ui/statelife.png");
	nRoleStateLifeNode->setAnchorPoint(ccp(0,0));
	nRoleStateLifeNode->setPosition(ccp(67,26));
	nRoleStateMainNode->addChild(nRoleStateLifeNode,1,ROLESTATE_NODE_LIFE);*/
	////????
	//CCSprite *nRoleStateLanNode = CCSprite::create("ui/statelan.png");
	//nRoleStateLanNode->setAnchorPoint(ccp(0,0));
	//nRoleStateLanNode->setPosition(ccp(59,10));
	//nRoleStateMainNode->addChild(nRoleStateLanNode,1,ROLESTATE_NODE_LAN);
	//??????

	//    pmanaLabel=NULL;
	plifeLabel = NULL;

	//plifeLabel = LabelTTF::create("0/0",_language_FontPath,12,nRoleStateLifeNode->getContentSize(),kCCTextAlignmentCenter);//Arial
	//plifeLabel->setColor(Color3B::YELLOW);
	//pmanaLabel = LabelTTF::create("0/0",_language_FontPath,12,nRoleStateLanNode->getContentSize(),kCCTextAlignmentCenter);//Arial
	//pmanaLabel->setColor(Color3B::YELLOW);
	CCPoint nTempPos;
	//nTempPos.x = nRoleStateLifeNode->getPosition().x+nRoleStateLifeNode->getContentSize().width/2;
	//nTempPos.y = nRoleStateLifeNode->getPosition().y+7;
	//plifeLabel->setPosition(nTempPos);
	//nTempPos.x = nRoleStateLanNode->getPosition().x+nRoleStateLanNode->getContentSize().width/2;
	//nTempPos.y = nRoleStateLanNode->getPosition().y+7;
	//pmanaLabel->setPosition(nTempPos);
	//nRoleStateMainNode->addChild(plifeLabel,2);
	//nRoleStateMainNode->addChild(pmanaLabel,2);

	CCSprite* nRoleStateMainNode = CCSprite::create("ui/state/roleheadpic.png");
	nRoleStateMainNode->setAnchorPoint(ccp(0, 0));
	CCSize nbgsize = nRoleStateMainNode->getContentSize(); //????
    CCLOG("Kgame 1707");
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\生命条.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);

	if (bgCur)
	{
		CCSprite* nRoleStateLifeNode = CCSprite::createWithTexture(bgCur);
		//float n = nbgsize.width/bgCur->getContentSize().width;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		CCRectZero.size.width = nbgsize.width - 4;
		CCRectZero.size.height = bgCur->getContentSize().height;
		nRoleStateLifeNode->setTextureRect(CCRectZero, false, CCRectZero.size);
		//nRoleStateLifeNode->setContentSize();
		//nRoleStateLifeNode->setScaleX(n);
		nRoleStateLifeNode->setAnchorPoint(ccp(0, 0));
		nRoleStateLifeNode->setPosition(ccp(2, 2));
		nRoleStateMainNode->addChild(nRoleStateLifeNode, 1, ROLESTATE_NODE_LIFE);

		//plifeLabel = LabelTTF::create("0",_language_FontPath,12,nRoleStateLifeNode->getContentSize(),kCCTextAlignmentCenter);//Arial
		plifeLabel = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER);
		nTempPos.x = nRoleStateLifeNode->getPosition().x + nRoleStateLifeNode->getContentSize().width / 2;
		nTempPos.y = nRoleStateLifeNode->getPosition().y + 7;
		plifeLabel->setPosition(nTempPos);
		plifeLabel->setScale(14.00 / 16.00);
		nRoleStateMainNode->addChild(plifeLabel, 2);
	}

	//添加 限时NPC的时间  m_GameliveTime
    _npcTimeLabel = Label::createWithBMFont("fonts/font_16.fnt","00:00:00");
   // _npcTimeLabel->enableOutline(ccColor4B::BLACK, 1);
	_npcTimeLabel->setPosition(ccp(nTempPos.x, nTempPos.y + 16));
	//_npcTimeLabel->setVisible(false);
	nRoleStateMainNode->addChild(_npcTimeLabel, 2);
 

	nHeadNode = CCSprite::create("ui/selnpc/0-0.png");
	nHeadNode->setScale(0.7);
	nHeadNode->setPosition(ccp(nbgsize.width / 2, nbgsize.height / 2));
	nRoleStateMainNode->addChild(nHeadNode);

	ParentNode_rolestate->addChild(nRoleStateMainNode, 0, ROLESTATE_NODE_BGSPR);
	ParentNode_rolestate->setPosition(ccp(origin.x + 10, visibleSize.height + origin.y - nbgsize.height - 10));  //visibleSize.height+origin.y

	nTopControlNode = KuiTopControl::create_();
	this->addChild(nTopControlNode, ORDER_UI_DIALOD, OBJ_NODE_COUNT);
	nSkillStateControlNode = KuiStateSkillControl::create_();
	((KuiStateSkillControl*)nSkillStateControlNode)->setLayerVisible(false);
	this->addChild(nSkillStateControlNode, ORDER_UI_DIALOD, OBJ_NODE_COUNT);

	KIniFile pIni;
    CCLOG("Kgame 1756");
	if (pIni.Load(MINIMAP_INI_SMALL))
	{
		pIni.GetInteger("MapRect", "Left", 0, (int*)&m_MapPos.x);
		pIni.GetInteger("MapRect", "Top", 0, (int*)&m_MapPos.y);
		pIni.GetInteger("MapRect", "Width", 0, (int*)&m_MapSize.cx);
		pIni.GetInteger("MapRect", "Height", 0, (int*)&m_MapSize.cy);
		int inOpen = false;
		pIni.GetInteger("shop", "shop_1", 0, &inOpen);

		if (inOpen <= 0 && pPaiItem)
			pPaiItem->setVisible(false);
		else
			pPaiItem->setVisible(true);

		pIni.GetInteger("shop", "shop_2", 0, &inOpen);

		if (inOpen <= 0 && pQizItem)
			pQizItem->setVisible(false);
		else
			pQizItem->setVisible(true);

		pIni.Clear();
		//  ccMessageBox_new("????","????");
	}
	//CCSprite *nMineMapNode = CCSprite::create();
	CCSize nMapSize;//= ((float)m_MapSize.cx,(float)m_MapSize.cy);
	nMapSize.width = (float)m_MapSize.cx;
	nMapSize.height = (float)m_MapSize.cy;

	nMapStartLeft = (int)(visibleSize.width - nMapSize.width);
	nMapStartTop = 0;

	/*ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	t_sprintf(nSprName,"\\Spr\\Ui3\\С???\\С??????л????0.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	CCSprite * sprite_max_normal = NULL;
	CCSprite * sprite_max_select = NULL;
	if (bgCur)
	{
	sprite_max_normal = CCSprite::createWithTexture(bgCur);
	sprite_max_normal->setAnchorPoint(ccp(0,0));
	}
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur)
	{
	sprite_max_select = CCSprite::createWithTexture(bgCur);
	sprite_max_select->setAnchorPoint(ccp(0,0));
	}
	CCMenuItemSprite * maxMapConfirm = CCMenuItemSprite::create(sprite_max_normal, sprite_max_select, this, menu_selector(KgameWorld::maxmapCallBackFunc));
	maxMapConfirm->setPosition(ccp(250,5));
	maxMapConfirm->setScale(2.0);*/
    CCLOG("Kgame 1809");
	//?????????	
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\guidebutton.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pHuo_1 = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	CCSprite* btn_normal_huo_1;
	if (pHuo_1)
		btn_normal_huo_1 = CCSprite::createWithTexture(pHuo_1);
	pHuo_1 = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	CCSprite* btn_select_huo_1;
	if (pHuo_1)
		btn_select_huo_1 = CCSprite::createWithTexture(pHuo_1);
	CCMenuItemSprite* pHuoDongSpr = CCMenuItemSprite::create(btn_normal_huo_1, btn_select_huo_1, NULL, this, menu_selector(KgameWorld::huodongCallback));
	pHuoDongSpr->setScale(1.2);

	//if (nDisPlayMoDel == UI_SDISPLAY_MODEL_800)
	//	pHuoDongSpr->setPosition(ccp(0, -30));
	//else
	pHuoDongSpr->setPosition(ccp(0, -30));  //pQizItem->setPosition(ccp(200,-60));

											//	pHuoDongSpr->_setZOrder(100);
											//??????
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\arena\\ico.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pAuto_1 = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	CCSprite* btn_normal_Auto_1;
	if (pAuto_1)
		btn_normal_Auto_1 = CCSprite::createWithTexture(pAuto_1);
	pAuto_1 = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	CCSprite* btn_select_Auto_1;
	if (pAuto_1)
		btn_select_Auto_1 = CCSprite::createWithTexture(pAuto_1);

	CCMenuItemSprite* pAutoSpr = CCMenuItemSprite::create(btn_normal_Auto_1, btn_select_Auto_1, NULL, this, menu_selector(KgameWorld::autoCallback_));
	pAutoSpr->setScale(1.3);

	/*if (nDisPlayMoDel == UI_SDISPLAY_MODEL_800)
		pAutoSpr->setPosition(ccp(0, -65));
	else*/
	pAutoSpr->setPosition(ccp(0, -65));
    CCLOG("Kgame 1847");
	//	pAutoSpr->_setZOrder(101);
	//??????
    t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\–°µÿÕº\\–°µÿÕº£≠∂¥øﬂ.spr");
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\小地图\\小地图－洞窟.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
//	CCTexture2D* pCave_1 = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//	CCSprite* btn_normal_Cave_1;
//	if (pCave_1)
//		btn_normal_Cave_1 = CCSprite::createWithTexture(pCave_1);
//	pCave_1 = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
//	CCSprite* btn_select_Cave_1;
//	if (pCave_1)
//		btn_select_Cave_1 = CCSprite::createWithTexture(pCave_1);
//
//	CCMenuItemSprite* pCaveSpr = CCMenuItemSprite::create(btn_normal_Cave_1, btn_select_Cave_1, NULL, this, menu_selector(KgameWorld::caveCallback));
//	pCaveSpr->setScale(2.0);
//
//	/*if (nDisPlayMoDel == UI_SDISPLAY_MODEL_800)
//		pCaveSpr->setPosition(ccp(0, -100));
//	else*/
//	pCaveSpr->setPosition(ccp(0, -100));


	pminMapMenu = CCMenu::create(pHuoDongSpr, pAutoSpr, pPaiItem, pQizItem, NULL); //maxMapConfirm, , pCaveSpr
	pminMapMenu->setPosition(ccp(visibleSize.width - 150 + origin.x, visibleSize.height + origin.y));//50
	pminMapMenu->setAnchorPoint(CCPointMake(0, 0));
	ParentNode_minmap->addChild(pminMapMenu, 0, MINIMAP_NODE_MAXMAP);
	//????????λ?? ?????????°??λ?òο?
	CCPoint nChatTempPos = MainChatSprite->getPosition();

    CCLOG("Kgame 1879");
	//快捷节能背景
	CCSprite* sortskillbg = CCSprite::create("ui/sortskill_r_1.png");
	sortskillbg->setAnchorPoint(ccp(0, 0));

	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
		sortskillbg->setPosition(mainBackGround->getContentSize().width - 78, -3); // -25, -3
	else
		sortskillbg->setPosition(ccp(nChatTempPos.x + nchatsize.width + 8, 1));

	ParentNode_ShortSkill->addChild(sortskillbg, 1, 1);

	CCTexture2D* pSortskill_rn_Texture = CCTextureCache::sharedTextureCache()->addImage("ui/sortskill_r_1.png");
	CCTexture2D* pSortskill_s_Texture = CCTextureCache::sharedTextureCache()->addImage("ui/sortskill_r_2.png");

	t_sprintf(nSprName, "%s", "\\spr\\Ui\\技能图标\\icon_sk_ty_ap.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* pSortskill_n_Texture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	CCMenuItemImage* psortSkillItem_r = NULL;

	if (pSortskill_n_Texture)
	{
		psortSkillItem_l = CCMenuItemImage::createWithTexture(
			pSortskill_n_Texture,
			pSortskill_n_Texture,
			pSortskill_n_Texture, this, menu_selector(KgameWorld::mianSortSillCallback));
		psortSkillItem_l->setTag(1);
		psortSkillItem_l->setPosition(ccp(0, 48));
		psortSkillItem_l->setEnabled(true);

		psortSkillItem_r = CCMenuItemImage::createWithTexture(
			pSortskill_rn_Texture,
			pSortskill_s_Texture,
			pSortskill_s_Texture, this, menu_selector(KgameWorld::mianSortSillCallback));
		psortSkillItem_r->setTag(2);
		psortSkillItem_r->setScale(0.8);
		psortSkillItem_r->setPosition(ccp(35, 48));
		psortSkillItem_r->setEnabled(true);
	}
	sortskillMenu = CCMenu::create(psortSkillItem_l, psortSkillItem_r, NULL);

	//if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
	//	sortskillMenu->setPosition(mainBackGround->getContentSize().width, 1);
	//else
	sortskillMenu->setPosition(23/*nChatTempPos.x + nchatsize.width + 30*/, 0);
    
	sortskillbg->addChild(sortskillMenu, ORDER_UI_DIALOD, 2);

	//强化
	CCMenuItemImage* qianghItem = NULL;
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\剑侠助手\\open.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* qiang = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (qiang)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		qianghItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::qiangItemCallback));
		qianghItem->setPosition(ccp(45 + qiang->getContentSize().width / 2, visibleSize.height - nbgsize.height - 23));
	}
	//摆摊
	CCMenuItemImage* playersellItem;
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\levelupaward\\nextlevelawardbtn.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* playersell = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (playersell)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		playersellItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::playerSellCallback));
		//pDelmapItem->setScale(BTNSCAE,BTNSCAE);
		//origin.x + visibleSize.width - pExchangeItem->getContentSize().width/2-110
		playersellItem->setPosition(ccp(12 + playersell->getContentSize().width / 2, visibleSize.height - nbgsize.height - 24));
	}

	//隐藏菜单
	CCMenuItemImage* pHideItem;
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\任务指南资源\\opentracebtn.spr"); //\\spr\\UI3\\??????\\???\\??.spr
	g_StrLower(nSprName);
	CCTexture2D* pdelm = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pdelm)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pHideItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::hideItemCallback));

		//if (SPR_PATH_KIND == 1)
		pHideItem->setScale(1.4, 1.4);

		pHideItem->setPosition(ccp(nChatTempPos.x - 30, 60));

		if (__ui_model == UI_MODEL_CHUANQI)
		{//传奇ui模式
			pHideItem->setEnabled(false);
			pHideItem->setVisible(false);
		}
	}
	//聊天按钮
	CCMenuItemImage* playerfunItem;
	t_sprintf(nSprName, "%s", SPR_PATH_CHAT); //\\spr\\Ui3\\treasurechest\\icon.spr
	g_StrLower(nSprName);
	CCTexture2D* playef = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (playef)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		playerfunItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture, this, menu_selector(KgameWorld::playerfunCallback));

		//if (SPR_PATH_KIND == 1)
		playerfunItem->setScale(1.5, 1.5);

		playerfunItem->setPosition(ccp(nChatTempPos.x - 30, 25));

		if (__ui_model == UI_MODEL_CHUANQI)
		{//传奇ui模式
			playerfunItem->setEnabled(false);
			playerfunItem->setVisible(false);
		}

	}

	//使用模式
	CCMenuItemImage* pUseModelItem = CCMenuItemImage::create(
		"attack/model/kind_z.png",
		"attack/model/kind_z.png",
		this,
		menu_selector(KgameWorld::useModelCallback)); //???????
	pUseModelItem->setScale(0.6);

	/*if (nDisPlayMoDel == UI_SDISPLAY_MODEL_800)
	pUseModelItem->setPosition(sortskillbg->getPosition().x + sortskillbg->getContentSize().width + 5,30);
	else*/
	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
		pUseModelItem->setPosition(sortskillbg->getPosition().x + sortskillbg->getContentSize().width + pUseModelItem->getContentSize().width / 2 - 10, 30);
	else
		pUseModelItem->setPosition(sortskillbg->getPosition().x + sortskillbg->getContentSize().width + 40, 40);


	CCMenuItemImage* pPickItem;
	pPickItem = CCMenuItemImage::create(
		"ui/btn/pick_01.png",
		"ui/btn/pick_02.png",
		"ui/btn/pick_02.png", this, menu_selector(KgameWorld::pickCallback));
	pPickItem->setScale(2, 2);

	/*if (nDisPlayMoDel == UI_SDISPLAY_MODEL_800)
	pPickItem->setPosition(visibleSize.width / 2 + 185, 80);
	else*/

	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
		//pPickItem->setPosition(sortskillbg->getPosition().x- pPickItem->getContentSize().width, 90);
		pPickItem->setPosition(visibleSize.width + origin.x - pPickItem->getContentSize().width - 10, 40);
	else
		pPickItem->setPosition(sortskillbg->getPosition().x + sortskillbg->getContentSize().width + 40, 90);


	pFixedMenu = CCMenu::create(pUseModelItem, pHideItem, playerfunItem, playersellItem, pPickItem, qianghItem, pMainSkillItem, NULL); //maxMapConfirm,
	pFixedMenu->setPosition(ccp(origin.x, origin.y));
	this->addChild(pFixedMenu, ORDER_UI_DIALOD);


	g_ScenePlace.SetMapParam(SCENE_PLACE_MAP_ELEM_PIC | SCENE_PLACE_MAP_ELEM_CHARACTER | SCENE_PLACE_MAP_ELEM_PARTNER, (m_MapSize.cx | (m_MapSize.cy << 16)));

	IR_UpdateTime();
	g_GameWorld = this;

	sfunLayer = Kuiplayerfun::create(this, callfuncN_selector(KgameWorld::closeplayerfunPadCallback));
	m_playerfunPadIsOpen = true;

	if (sfunLayer)
	{
		this->addChild(sfunLayer, ORDER_COUNT, OBJ_NODE_PLAYFUN);
		((Kuiplayerfun*)sfunLayer)->_removeDelegate(false);
		sfunLayer->setVisible(false);
	}

	setchatCurChannel("CH_NEARBY");
	if (chatLayer)
		chatLayer->_setPlayerFun((Kuiplayerfun*)sfunLayer);



	//挂机按钮
	CCSprite* _normal_sprite = NULL;// CCSprite::create("CloseNormal.png");
	CCSprite* _select_sprite = NULL;// CCSprite::create("CloseSelected.png");
	CCTexture2D* picCur = _getinidata.getpicPath("\\ui\\btn01\\zidong1.png", TYPE_CONVER_ALL);  //把纹理加载到内存
	if (picCur)
		_normal_sprite = CCSprite::createWithTexture(picCur);

	picCur = _getinidata.getpicPath("\\ui\\btn01\\zidong2.png", TYPE_CONVER_ALL);
	if (picCur)
		_select_sprite = CCSprite::createWithTexture(picCur);

	CCMenuItemSprite* auxiliaryskillSpr = CCMenuItemSprite::create(_normal_sprite, _select_sprite, NULL, this, menu_selector(KgameWorld::startOpenAuto));
	KautoMenu = KuiEffectMenu::menuWithItem(NULL);
	if (KautoMenu)
	{
		KautoMenu->addChild_(auxiliaryskillSpr, 0);
		KautoMenu->setEffect("\\ui\\btn01\\effect\\effect", 12, UI_EffectPic_Pak_Png);
		KautoMenu->setUseModel(UI_EffectUse_Auto);
		KautoMenu->_setEffectSize(auxiliaryskillSpr->getContentSize());
		KautoMenu->setDialogPosition(Vec2(visibleSize.width / 2, auxiliaryskillSpr->getContentSize().height / 2 + 1 + chatLayer->_getPosition().y + chatLayer->_getSize().height * 2));
		//KskillMenu->setisCheckBox(true);
		this->addChild(KautoMenu, ORDER_UI_DIALOD);
	}

	//mBatchLable = BatchLable::GetInstance()->InitializeWithTTF(_language_FontPath, __FontSize);
	//this->addChild(mBatchLable);
	//mBatchLable->setAnchorPoint(Vec2(0, 0));//-0.5,0
	//mBatchLable->setPosition(origin.x /*+ visibleSize.width / 2*/, origin.y /*+ visibleSize.height / 2*/);
    CCLOG("Kgame 2122");
    
	return true;
}

void KgameWorld::selchatlistItemEvent(CCObject* pSender, ui::ListViewEventType type)
{
	/*if (type ==ui::LISTVIEW_ONSELECTEDITEM_START)
	ccMessageBox_new("??????item","???item");
	else if (type ==ui::LISTVIEW_ONSELECTEDITEM_END)
	ccMessageBox_new("???item????","???item");

	ccMessageBox_new("???item????","???item");*/
}


void KgameWorld::startOpenAuto(CCObject* pSender)
{
	//ccMessageBox_new("1111", "22222", true);

	if (!pSender || !g_pCoreShell) return;

	int autoVer = g_pCoreShell->GetAutoplayid();

	if (autoVer > 0)
		autoVer = 1;
	else
		autoVer = 0;

	CCLayer* autoLayer = NULL;
	autoLayer = (CCLayer*)this->getChildByTag(OBJ_NODE_AUTOPLAY);

	if (!autoLayer)
	{
		autoLayer = autoCallback(NULL);
		if (!autoLayer) return;
	}

	if (autoVer <= 0) //开启挂机
		((KuiAutoPlay*)autoLayer)->setAutoPlay(false);
	else//关闭关机
		((KuiAutoPlay*)autoLayer)->setAutoPlay(true);

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	CCMenuItemImage* nCurMenu = (CCMenuItemImage*)pSender;
    CCLOG("Kgame 2163");
	if (nCurMenu)
	{
		//ccMessageBox_new("1111", "11111", true);
		switch (autoVer)
		{
		case 0:
		{//开启挂机
			CCTexture2D* picCur = _getinidata.getpicPath("\\ui\\btn01\\zidong2.png", TYPE_CONVER_ALL);  //把纹理加载到内存
			if (picCur)
			{
				CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(picCur);
				nCurMenu->setNormalSpriteFrame(nTempFrame);
				nCurMenu->setSelectedSpriteFrame(nTempFrame);
			}
		}
		break;
		default:
		{//关机挂机
			CCTexture2D* picCur = _getinidata.getpicPath("\\ui\\btn01\\zidong1.png", TYPE_CONVER_ALL);  //把纹理加载到内存
			if (picCur)
			{
				CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(picCur);
				nCurMenu->setNormalSpriteFrame(nTempFrame);
				nCurMenu->setSelectedSpriteFrame(nTempFrame);
			}
		}
		break;
		}
	}
}


void KgameWorld::mQizCallback(CCObject* pSender)
{
	if (!g_pCoreShell) return;

	if (g_pCoreShell->GetAutoplayid(true) || Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode)
	{
		if (m_dyshopPadIsOpen)
			this->removeChildByTag(OBJ_NODE_DYSHOP, true);

		m_dyshopPadIsOpen = false;
		//ccMessageBox_new("挂机/战斗 状态,不能买卖", nullptr, true);
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["G_DYN_SHOP_SELL _AUTO_ERROR"].c_str()).c_str());
		ccMessageBox_new(str, nullptr, true);
		return;
	}


	if (m_laotouPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_LAOTOU, true);
		m_laotouPadIsOpen = false;
	}
	if (m_npcshopPadIsOpen)
	{
		m_npcshopPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
	}

	if (m_givePadIsOpen)
	{
		m_givePadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_GIVE, true);
	}

	if (m_dyshopPadIsOpen)
		this->removeChildByTag(OBJ_NODE_DYSHOP, true);

	if (m_itemsPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_ITEM, true);
		m_itemsPadIsOpen = false;
	}

	BuySellInfo nShopInfo;
	nShopInfo.Clear();
	nShopInfo.m_nPriceType = 0;
	nShopInfo.m_SubWorldID = 0;


	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	nOpenUiState = BTN_ITME_SHOP;

	CCLayer* dyshopLayer = KuiDynamicShop::create(&nShopInfo, this, callfuncN_selector(KgameWorld::closeDyshopPadCallback));
	this->addChild(dyshopLayer, ORDER_UI_DIALOD, OBJ_NODE_DYSHOP);
	m_dyshopPadIsOpen = true;

	//CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
	//((KuiItem_New*)sItemsLayer)->setTouchModel(false);

	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemsLayer = KuiItem::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem*)sItemsLayer)->setTouchModel(false);
		break;
	default:
		sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		break;
	}

	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);

}


void KgameWorld::closeDyshopPadCallback(CCNode* pNode)
{
	m_dyshopPadIsOpen = false;
	nOpenUiState = BTN_ITME_NONE;
}
//??????
void KgameWorld::mPaimaiCallback(CCObject* pSender)
{

}

void KgameWorld::mTaskCallback(CCObject* pSender)
{
	if (m_taskPadIsOpen)
	{
		m_taskPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_TASK, true);
	}
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	CCLayer* sTaskExLayer = KuiTaskInfo::create("", this, callfuncN_selector(KgameWorld::closetaskPadCallback));
	m_taskPadIsOpen = true;
	this->addChild(sTaskExLayer, ORDER_UI_DIALOD, OBJ_NODE_TASK);
}

void KgameWorld::closetaskPadCallback(CCNode* pNode)
{
	m_taskPadIsOpen = false;
}


void KgameWorld::ccMessageBox_new(char* title, char* warmtext, bool isClear, int nShowKind, int nType, int ver)
{

	if (nShowKind == 2)
	{//掉线重新链接 对话框
		KuiWarnInfo* nTempNode = (KuiWarnInfo*)this->getChildByTag(OBJ_NODE_WARNING);
		if (nTempNode && nTempNode->getShowKind() == nShowKind) //已经打开了  就返回
		{
			if (!m_bIsClientConnecting)  //如果还没有链接 就启动链接
				nTempNode->sendAccInfoToRelink();

			return;
		}
		//开始清理资源 只清理一次
		closeDialog(true);

		if (_ItemImmediaBoxLayer)
			_ItemImmediaBoxLayer->clearItemData();
		_quitGame(true); //关闭了 g_pClient线程 需要从新开启
	}

	if (isClear)
		this->removeChildByTag(OBJ_NODE_WARNING, true);

	this->addChild(KuiWarnInfo::ccMessageBox_new(title, warmtext, nShowKind, nType, ver), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
}

void KgameWorld::_quitGame(bool offOnline)
{
	//KAutoCriticalSection AutoLock(m_OutGameLock);
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
	CCMessageBox("You pressed the close button. Windows Store Apps do not implement a close button.", "Alert");
#else
	{
		if (nAcclient)
		{
			m_bIsClientConnecting = false;
			nAcclient->setBufferEmpty();
			/*nAcclient->Shutdown();
			nAcclient->Cleanup();*/
		}

		if (g_pClient)
		{
			g_pClient->setKeyModel(1); //设置不能发包给服务器了
			g_pClient->setBreakTheead(true);

			if (!offOnline)
				m_bIsPlayerInGame = false;

			m_bIsGameSevConnecting = false;
			g_pClient->setBufferEmpty();
			g_pClient->Cleanup();
		}
		setIsPaint(false);
		nPlaceId = -1;
		nNativePlaceId = -1;
		_clientOperation = false;//设置客户端无操作
		g_ReleaseCore();
		//ccMessageBox_new("Fix giai phong bo nho");
		CCTextureCache::sharedTextureCache()->removeUnusedTextures();
		//CCAnimationCache::sharedAnimationCache()->removeAllAnimation();
		CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();

		if (!offOnline)
			CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
	}

#endif
}


void KgameWorld::mOptionsCallback(CCObject* pSender)
{
	if (m_escPadIsOpen)
	{
		m_escPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_ESC, true);
	}
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	CCLayer* sEscLayer = KuiEscInfo::create("", this, callfuncN_selector(KgameWorld::closeescPadCallback));
	m_escPadIsOpen = true;
	this->addChild(sEscLayer, ORDER_UI_DIALOD, OBJ_NODE_ESC);
	//if(g_pClient)
	//    g_pClient->Shutdown();
	return;
}

void KgameWorld::closeescPadCallback(CCNode* pNode)
{
	m_escPadIsOpen = false;
}
//???
void KgameWorld::mFactionCallback(CCObject* pSender)
{
	if (m_laotouPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_LAOTOU, true);
		m_laotouPadIsOpen = false;
	}

	if (m_givePadIsOpen)
	{
		m_givePadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_GIVE, true);
	}

	if (m_tongPadIsOpen)
	{
		m_tongPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_TONG, true);
		return;
	}
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	CCLayer* sTongLayer = KuiTongInfo::create("", this, callfuncN_selector(KgameWorld::closeTongPadCallback));
	//CCLayer * sTongLayer = KuiCompoundItem::create("11111111111","22222222",24,"callback","error",this,callfuncN_selector(KgameWorld::closeTongPadCallback));
	//((KuiCompoundItem*)sTongLayer)->setRegisterWithTouchDispatcher(128);
	//this->setTouchEnabled(false);

	//CCLayer * sTongLayer = KuiAttackSkillsMenu::create("", this, callfuncN_selector(KgameWorld::closeTongPadCallback));
	//CCLayer * sTongLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeTongPadCallback));

	m_tongPadIsOpen = true;
	this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_TONG);

}

void KgameWorld::closeTongPadCallback(CCNode* pNode)
{
	m_tongPadIsOpen = false;
	//this->setTouchEnabled(true);
}

void KgameWorld::closetradePadCallback(CCNode* pNode)
{
	m_tradePadIsOpen = false;
	setDialogEnble(true);
}

void KgameWorld::closeChatlistPad(CCNode* pNode)
{

}

void KgameWorld::closegivePadCallback(CCNode* pNode)
{
	nOpenUiState = BTN_ITME_NONE;
	m_givePadIsOpen = false;
}

void KgameWorld::closeLaoPadCallback(CCNode* pNode)
{
	m_laotouPadIsOpen = false;
}
//????
void KgameWorld::mTeamCallback(CCObject* pSender)
{
	if (m_teamPadIsOpen)
		return;
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	CCLayer* sTeamLayer = KuiTeam::create("", this, callfuncN_selector(KgameWorld::closeTeamPadCallback));
	m_teamPadIsOpen = true;
	this->addChild(sTeamLayer, ORDER_UI_DIALOD, OBJ_NODE_TEAM);
}

void KgameWorld::closeTeamPadCallback(CCNode* pNode)
{
	m_teamPadIsOpen = false;
}
//????
void KgameWorld::mSkillsCallback(CCObject* pSender)
{//OBJ_NODE_SKILL

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (m_skilPadIsOpen)
		return;

	CCLayer* skillLayer = Kuiskill::create(0, this, callfuncN_selector(KgameWorld::closeSkillPadCallback));
	m_skilPadIsOpen = true;
	this->addChild(skillLayer, ORDER_UI_DIALOD, OBJ_NODE_SKILL);
}


void KgameWorld::closeDuanPadCallback(CCNode* pNode)
{
	m_duanPadIsOpen = false;
}

void KgameWorld::closeItemPadCallback(CCNode* pNode)
{//????????б?????????????????
	m_itemsPadIsOpen = false;
}

void KgameWorld::closeSkillPadCallback(CCNode* pNode)
{//????????б?????????????????
	m_skilPadIsOpen = false;
}
//?????
void KgameWorld::mItemExCallback(CCObject* pSender)
{
	if (m_itemExPadIsOpen)
		return;

	if (m_itemsPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_ITEM, true);
		m_itemsPadIsOpen = false;
	}

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	nOpenUiState = BTN_ITME_ZIMUDAI;

	//CCLayer * sItemExLayer = KuiItemEx::create("", this, callfuncN_selector(KgameWorld::closeItemExPadCallback));

	CCLayer* sItemExLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemExLayer = KuiItemEx_old::create("", this, callfuncN_selector(KgameWorld::closeItemExPadCallback));
		break;
	default:
		sItemExLayer = KuiItemEx::create("", this, callfuncN_selector(KgameWorld::closeItemExPadCallback));
		break;
	}

	m_itemExPadIsOpen = true;
	this->addChild(sItemExLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEMBOX_EX);
}

void KgameWorld::closeItemExPadCallback(CCNode* pNode)
{
	m_itemExPadIsOpen = false;
	nOpenUiState = BTN_ITME_NONE;
}

//?????????
void KgameWorld::OpenWindow_DuanZhao(int nType)
{
	closeDialog();

	if (nType < 0) return;

	CCLayer* sDuanLayer = Kuiduan::create(nType, this, callfuncN_selector(KgameWorld::closeDuanPadCallback));
	m_duanPadIsOpen = true;
	this->addChild(sDuanLayer, ORDER_UI_DIALOD, OBJ_NODE_DUANZHAO);
}

void KgameWorld::open2CloseItemPad(bool __open)
{
	if (__open)
	{
		this->removeChildByTag(OBJ_NODE_ITEM, true);
		m_itemsPadIsOpen = false;

		CCLayer* sItemsLayer;
		switch (_ui_store_model)
		{
		case UI_STORE_TYPE_OLD:
			sItemsLayer = KuiItem::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
			break;
		default:
			sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
			break;
		}

		//CCLayer * sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		if (nOpenUiState != BTN_ITME_NONE)
		{
			if (_ui_store_model == UI_STORE_TYPE_OLD)
				((KuiItem*)sItemsLayer)->setTouchModel(false);
			else
				((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		}

		m_itemsPadIsOpen = true;
		this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
	}
	else
	{
		this->removeChildByTag(OBJ_NODE_ITEM, true);
		m_itemsPadIsOpen = false;
	}
}

void KgameWorld::mItemsCallback(CCObject* pSender)
{
	if (m_playerSellPadIsOpen || m_givePadIsOpen)
	{
		if (m_itemsPadIsOpen)
		{
			this->removeChildByTag(OBJ_NODE_ITEM, true);
			m_itemsPadIsOpen = false;
		}
		return;
	}

	if (m_itemsPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_ITEM, true);
		m_itemsPadIsOpen = false;
	}

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	/*if  (__pSound)
	__pSound->playEffect("Sound/sound_i001.wav",false);*/

	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemsLayer = KuiItem::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem*)sItemsLayer)->setTouchModel(false);
		break;
	default:
		sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		break;
	}

	//CCLayer * sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));

	if (nOpenUiState != BTN_ITME_NONE)
	{
		if (_ui_store_model == UI_STORE_TYPE_OLD)
			((KuiItem*)sItemsLayer)->setTouchModel(false);
		else
			((KuiItem_New*)sItemsLayer)->setTouchModel(false);
	}

	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}
//?????
void KgameWorld::mRoleStatusCallback(CCObject* pSender)
{
	if (m_RoleStatePadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_STATE, true);
		//return;
	}

	if (chatLayer)
	{
		CCNode* nTempNode = (CCNode*)chatLayer;
		if (nTempNode->isVisible())
		{
			chatLayer->_removeDelegate(false);
			//nTempNode->setVisible(false);
		}
	}
	if (pcontrolMenu)
		pcontrolMenu->setTouchEnabled(false);
	if (sortskillMenu)
		sortskillMenu->setTouchEnabled(false);
	if (KskillMenu)
		KskillMenu->setTouchEnabled(false);

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	nOpenUiState = BTN_ITME_ZHUANGBEI;

	CCLayer* sRoleStateLayer = KuiRoleState::create("", this, callfuncN_selector(KgameWorld::closeRolePadCallback));
	m_RoleStatePadIsOpen = true;
	this->addChild(sRoleStateLayer, ORDER_UI_DIALOD, OBJ_NODE_STATE);
}

void KgameWorld::closeRolePadCallback(CCNode* pNode)
{
	nOpenUiState = BTN_ITME_NONE;

	m_RoleStatePadIsOpen = false;
	if (pcontrolMenu)
		pcontrolMenu->setTouchEnabled(true);
	if (sortskillMenu)
		sortskillMenu->setTouchEnabled(true);
	if (KskillMenu)
		KskillMenu->setTouchEnabled(true);

	if (chatLayer)
	{
		CCNode* nTempNode = (CCNode*)chatLayer;
		if (nTempNode->isVisible())
		{
			chatLayer->_removeDelegate(true);
			//nTempNode->setVisible(true);
		}
	}
}


void KgameWorld::menuCallback(CCObject* pSender)
{
	if (ParentNode_chat)
	{
		if (ParentNode_chat->isVisible())
		{//隐藏
			ParentNode_chat->setVisible(false);
			if (pTopControlMenu && mainBackGround)
				pTopControlMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, mainBackGround->getContentSize().height + 20));//30

			if (KautoMenu)
			{
				Size temS = KautoMenu->_getEffectSize();
				KautoMenu->setDialogPosition(ccp(visibleSize.width / 2 + origin.x, temS.height + mainBackGround->getContentSize().height + 20));
			}

		}
		else
		{//显示
			ParentNode_chat->setVisible(true);
			if (pTopControlMenu && mainBackGround)
				pTopControlMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, mainBackGround->getContentSize().height));//30

			if (KautoMenu && chatLayer)
			{
				Size temS = KautoMenu->_getEffectSize();
				KautoMenu->setDialogPosition(Vec2(visibleSize.width / 2, temS.height / 2 + 1 + chatLayer->_getPosition().y + chatLayer->_getSize().height * 2));
			}
		}
	}

	/*if (mainBackGround)
	{
		Sprite *TenmpSpr =(Sprite*) mainBackGround->getChildByTagKey("roleInfo");
		if (TenmpSpr)
		{
			if (TenmpSpr->isVisible())
				TenmpSpr->setVisible(false);
			else
				TenmpSpr->setVisible(true);
		}
	}*/
}

void KgameWorld::fixedattackCallback(CCObject* pSender)
{
	if (!pSender) return;
	CCMenuItemImage* nCurMenu = (CCMenuItemImage*)pSender;
	if (nCurMenu->GetTagbyKey() == "renwu")
	{//只攻击人物

	}
	else
	{//否则就是怪物

	}

}


void KgameWorld::hideTaskCallback(CCObject* pSender)
{
	if (!pSender || taskTraceNode) return;

	CCMenuItemImage* nCurMenu = (CCMenuItemImage*)pSender;
	int mTempState = 0;
	if (((Kuitasktrace*)taskTraceNode)->getCurVisible()) //可见的
	{//
		mTempState = 0;
		((Kuitasktrace*)taskTraceNode)->setCurVisible(false); //设置隐藏
		((Kuitasktrace*)taskTraceNode)->setCurPosition(Vec2(-300, origin.y + visibleSize.height / 2 + 30));
	}
	else
	{
		mTempState = 1;
		((Kuitasktrace*)taskTraceNode)->setCurVisible(true); //设置可见
		((Kuitasktrace*)taskTraceNode)->setCurPosition(Vec2(origin.x + 10, origin.y + visibleSize.height / 2 + 30));
	}

	Vec2 Pos = ((Kuitasktrace*)taskTraceNode)->getcurPosition();

	if (nCurMenu)
	{
		switch (mTempState)
		{
		case 0:
		{
			//CCSprite *tempSpr = CCSprite::create("ui/main/fan1.png");
			Texture2D* norTexture_1 = _getinidata.getpicPath("\\ui\\main\\task01.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(norTexture_1);
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
			nCurMenu->setPosition(Vec2(origin.x - 20, Pos.y + ((Kuitasktrace*)taskTraceNode)->getcurSize().height / 2));
		}
		break;
		default:
		{//显示
			//CCSprite *tempSpr = CCSprite::create("ui/main/fan2.png");
			Texture2D* norTexture_1 = _getinidata.getpicPath("\\ui\\main\\task02.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(norTexture_1);
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
			nCurMenu->setPosition(Vec2(origin.x - 20 + ((Kuitasktrace*)taskTraceNode)->getcurSize().width, Pos.y + ((Kuitasktrace*)taskTraceNode)->getcurSize().height / 2));
		}
		break;
		}
	}
}

void KgameWorld::hideMenuCallback(CCObject* pSender)
{
	if (!pSender || !pcontrolMenu) return;

	CCMenuItemImage* nCurMenu = (CCMenuItemImage*)pSender;
	int mTempState = 0;
	if (pcontrolMenu->isVisible()) //可见的
	{//
		mTempState = 0;
		pcontrolMenu->setVisible(false); //设置隐藏
		pcontrolMenu->setTouchEnabled(false);
	}
	else
	{
		mTempState = 1;
		pcontrolMenu->setVisible(true); //设置可见
		pcontrolMenu->setTouchEnabled(true);
	}

	Vec2 Pos = _ItemImmediaBoxLayer->getcurPosition();

	if (nCurMenu)
	{
		switch (mTempState)
		{
		case 0:
		{
			//CCSprite *tempSpr = CCSprite::create("ui/main/fan1.png");
			Texture2D* norTexture_1 = _getinidata.getpicPath("\\ui\\main\\fan1.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(norTexture_1);
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
			nCurMenu->setPosition(Vec2(origin.x + visibleSize.width - nCurMenu->getContentSize().width, Pos.y));
		}
		break;
		default:
		{
			//CCSprite *tempSpr = CCSprite::create("ui/main/fan2.png");
			Texture2D* norTexture_1 = _getinidata.getpicPath("\\ui\\main\\fan2.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(norTexture_1);
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
			nCurMenu->setPosition(Vec2(origin.x + visibleSize.width - 46 * 4 - 10 - nCurMenu->getContentSize().width, Pos.y));
		}
		break;
		}
	}
}

void KgameWorld::mRunModelCallback(CCObject* pSender)
{
	if (!pSender) return;

	Player[CLIENT_PLAYER_INDEX].m_RunStatus = !Player[CLIENT_PLAYER_INDEX].m_RunStatus;

	int  mTempState = Player[CLIENT_PLAYER_INDEX].m_RunStatus;

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	//CCMenuItem * nCurMenu= (CCMenuItem *)pSender;
	CCMenuItemImage* nCurMenu = (CCMenuItemImage*)pSender;

	if (nCurMenu)
	{
		switch (mTempState)
		{
		case 0:
		{
			//CCSprite *tempSpr = CCSprite::create("ui/main/qiehuan002.png");
			Texture2D* norTexture_1 = _getinidata.getpicPath("\\ui\\main\\qiehuan002.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(norTexture_1);
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
		}
		break;
		default:
		{
			//CCSprite *tempSpr = CCSprite::create("ui/main/qiehuan001.png");
			Texture2D* norTexture_1 = _getinidata.getpicPath("\\ui\\main\\qiehuan001.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(norTexture_1);
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
		}
		break;
		}
	}
}


void KgameWorld::useModelCallback(CCObject* pSender)
{
	if (!pSender) return;

	if (m_useSkillModel <= 0)
		m_useSkillModel = 1;
	else
		m_useSkillModel = 0;

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	//CCMenuItem * nCurMenu= (CCMenuItem *)pSender;
	CCMenuItemImage* nCurMenu = (CCMenuItemImage*)pSender;

	if (nCurMenu)
	{
		switch (m_useSkillModel)
		{
		case 0://???
		{
			CCSprite* tempSpr = CCSprite::create("attack/model/kind_z.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(tempSpr->getTexture());
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
		}
		break;
		case 1://???
		{
			CCSprite* tempSpr = CCSprite::create("attack/model/kind_s.png");
			CCSpriteFrame* nTempFrame = CCSpriteFrame::createWithTexture(tempSpr->getTexture());
			nCurMenu->setNormalSpriteFrame(nTempFrame);
			nCurMenu->setSelectedSpriteFrame(nTempFrame);
		}
		break;
		default:
			break;
		}
	}
}

//phim chinh
void KgameWorld::mianSkillCallback(CCObject* pSender)
{
    if (!pSender) return;

    // Hiệu ứng scale phóng to rồi thu nhỏ giống auxiliaryskillCallback
    CCMenuItem* nCurMenu = (CCMenuItem*)pSender;
    nCurMenu->stopAllActions(); // tránh bị chồng hiệu ứng

    auto scaleUp = CCScaleTo::create(0.1f, 1.5f);   // phóng to nhanh
    auto scaleDown = CCScaleTo::create(0.1f, 1.2f); // thu về kích thước chuẩn
    auto sequence = CCSequence::create(scaleUp, scaleDown, nullptr);
    nCurMenu->runAction(sequence);
	
	if (!g_pCoreShell) return;
	g_pCoreShell->MainAttack(0);
	if (_Maniattack_State && animation_attack)
		_Maniattack_State->runAction(CCSequence::create(CCAnimate::create(animation_attack), CCCallFunc::create(this, callfunc_selector(KgameWorld::attackFinish)), NULL));
}

void KgameWorld::attackFinish()
{
	if (actionManager && _Maniattack_State)
		actionManager->removeAllActionsFromTarget(_Maniattack_State);
}

void KgameWorld::lifeFinish()
{

}

void KgameWorld::OnDirectSendChannelMessage(DWORD nChannelID, BYTE cost, const char* Buffer, int nLen, int nItemDwIdx)				//?????????????????
{
	if (g_pCoreShell && nChannelID != -1 && Buffer && nLen > 0)
	{
		size_t chatsize = sizeof(CHAT_CHANNELCHAT_CMD) + nLen;
		size_t pckgsize = sizeof(tagExtendProtoHeader) + chatsize;

		tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)alloca(pckgsize); //_alloca
		pExHeader->ProtocolType = c2s_extendchat;
		pExHeader->wLength = pckgsize - 1;

		CHAT_CHANNELCHAT_CMD* pCccCmd = (CHAT_CHANNELCHAT_CMD*)(pExHeader + 1);
		pCccCmd->ProtocolType = chat_channelchat;
		pCccCmd->wSize = chatsize - 1;
		pCccCmd->packageID = -1;
		pCccCmd->filter = 1;

		pCccCmd->channelid = nChannelID;
		if (nChannelID == -1)
			pCccCmd->nItemDwid = 0;
		else
		{
			//DWORD m_ItemLinkDwid=0;

			//m_ItemLinkDwid=g_pCoreShell->GetGameData(GDI_ITEM_LINKDATA,0, 0);//????????????GDI_ITEM_LINKDATA
			pCccCmd->nItemDwid = nItemDwIdx;//g_pCoreShell->GetGameData(GDI_ITEM_LINKDATA,0, 0);

											//char szWarning[64];
											//sprintf(szWarning, "???dwid:[%d]!",m_ItemLinkDwid);
											//KUiMsgCentrePad::SystemMessageArrival(szWarning, strlen(szWarning) + 1);
		}

		pCccCmd->cost = cost;
		pCccCmd->sentlen = nLen;
		memcpy(pCccCmd + 1, Buffer, nLen);
        CCLOG("Auto Send Chat Buffer 3007: %s", Buffer);
        
		//char szWarning[64];
		//sprintf(szWarning, "????????????!");
		//KUiMsgCentrePad::SystemMessageArrival(szWarning, strlen(szWarning) + 1);
		if (g_pCoreShell)
			g_pCoreShell->SendNewDataToServer(pExHeader, pckgsize);


	}
}

//??????? ???????
void KgameWorld::OnSendSomeoneMessage(const char* Name, const char* Buffer, int nLen, BOOL nIsItemLink)	//????someone??????????
{
    CCLOG("OnSendSomeoneMessage 3002");
	if (g_pCoreShell && Name && Name[0] != 0 && Buffer && nLen > 0)
	{
		size_t chatsize = sizeof(CHAT_SOMEONECHAT_CMD) + nLen;
		size_t pckgsize = sizeof(tagExtendProtoHeader) + chatsize;

		tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)alloca(pckgsize); //_alloca
		pExHeader->ProtocolType = c2s_extendchat;
		pExHeader->wLength = pckgsize - 1;

		CHAT_SOMEONECHAT_CMD* pCscCmd = (CHAT_SOMEONECHAT_CMD*)(pExHeader + 1);
		pCscCmd->ProtocolType = chat_someonechat;
		pCscCmd->wSize = chatsize - 1;
		pCscCmd->packageID = -1;

		if (nIsItemLink)
		{
			if (g_pCoreShell)
				pCscCmd->nItemDwid = Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid;//g_pCoreShell->GetGameData(GDI_ITEM_LINKDATA,0, 0);
			else
				pCscCmd->nItemDwid = 0;
		}
		else
			pCscCmd->nItemDwid = 0;

		char nTempName[NAME_LENGHT];
		ZeroMemory(nTempName, sizeof(nTempName));
		int fkNameLengt = strlen(Name);
		if(Name[fkNameLengt-1] == ' ')
			//t_sprintf(nTempName, "%s", Name);
			strncpy(nTempName, Name, fkNameLengt-1);
		else
			t_sprintf(nTempName, "%s", Name);
		//ccMessageBox_new(U2G(nTempName).c_str(),"???");
		t_sprintf(pCscCmd->someone, "%s", U2V(nTempName).c_str()); //fix by tuanln vh ten nhan vat khi chat mat
		//strcpy(pCscCmd->someone, Name);
		pCscCmd->sentlen = nLen;
		memcpy(pCscCmd + 1, Buffer, nLen);
		//----------------------------------------------------------------------
		//char szWarning[256],szWarninga[256],szWarningb[256],szWarningc[256];
		//char szName[32]={0};
		//int  nMsgLength;
		//t_sprintf(szName,Name);
		//TEncodeText(Buffer, nMsgLength);
		/*_snprintf(szWarning,sizeof(szWarning)+1,"??(%s)???(<color=yellow>%s<color>)??????!",Name,szWarningc);
		nMsgLength = KUiFaceSelector::ConvertFaceText(szWarninga, szWarning,strlen(szWarning));  //??????????
		nMsgLength = KUiItem::ConvertItemColor(szWarningb, szWarninga, nMsgLength);
		nMsgLength = TEncodeText(szWarningb, nMsgLength);//????????????
		//int nMsgLen = TEncodeText(szWarning, strlen(szWarning));
		KUiMsgCentrePad::SystemMessageArrival(szWarningb, nMsgLength);*/
		//if (sfunLayer)
		//	((Kuiplayerfun *)sfunLayer)->ShowMSNMessage(pCscCmd->someone,Buffer, nLen,0,true);
		MSNMessageArrival(nTempName, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name, Buffer, nLen, true, 0, true); //fix by tuanln
		//-----------------------------------------------------------------------
		//int nLen = strlen(Buffer);
		//char nBuffer[1536];
		//nLen = KUiFaceSelector::ConvertFaceText(nBuffer, Buffer, nLen);
		//nLen = TEncodeText(nBuffer, nLen);
		//KUiMsgCentrePad::ShowSomeoneMessage(szName, nBuffer, nLen);
		//KUiMsgCentrePad::NewMSNMessageArrival(m_pSelf->m_szSelfName,szName,Buffer,nLen,pCscCmd->nItemDwid); //??????
		//-----------------------------------------------------------------------
		if (g_pCoreShell)
			g_pCoreShell->SendNewDataToServer(pExHeader, pckgsize);
	}
}

//??????
void KgameWorld::OnSendChannelMessage(DWORD nChannelID, const char* Buffer, int nLen)	//?????????????????
{
    CCLOG("OnSendChannelMessage 3071: %d", nChannelID);
	if (nChannelID != -1 && Buffer && nLen > 0)
	{
		int nLeft = -1;//

		char str[128] = { 0 };

		if (sfunLayer)
            nLeft = ((Kuiplayerfun*)sfunLayer)->PushChannelData(nChannelID, Buffer, nLen);  //??????????? ?ж???????ж?
//        if (strstr(name, "CH_NEARBY")) {//
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\nearby.spr");
//        } else if (strstr(name, "CH_TEAM")) {//
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\team.spr");
//        } else if (strstr(name, "CH_WORLD")) {//
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\world.spr");
//        } else if (strstr(name, "CH_CITY")) {//
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\city.spr");
//        } else if (strstr(name, "CH_TONG")) {//
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\tong.spr");
//        } else if (strstr(name, "CH_FACTION")) {//
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\faction.spr");
//        } else if (strstr(name, "CH_JABBER")) {
//            t_sprintf(nSprName, "%s", "\\ui\\chat\\private.spr");
//        }
        CCLOG("OnSendChannelMessage 3080: %d", nLeft);
		if (nLeft < 0)
		{
			//char szWarning[] = "千里传音无法连续使用";
			t_sprintf(str, "%s", translate(strCoreInfo["CHAT_ERROR_MULTI_TIME"].c_str()).c_str());
			//KUiMsgCentrePad::SystemMessageArrival(szWarning, sizeof(szWarning));
			ccMessageBox_new(str, "info");
		}
		else if (nLeft > 0)
		{
			//	char szWarning[64] = { 0 };
			//	t_sprintf(szWarning, "消息将在[%d]秒后发出!", (nLeft + 999) / 1000);
			t_sprintf(str, translate(strCoreInfo["CHAT_SENDING"].c_str()).c_str(), (nLeft + 999) / 1000); //fix by tuanln tin se gui di sau %d giay
			//KUiMsgCentrePad::SystemMessageArrival(szWarning, strlen(szWarning) + 1);
			ccMessageBox_new(str, "info");
		}
	}
	Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = 0;
}

int KgameWorld::GetChannelIndex(const char* pTitle)
{
	if (pTitle)
	{
		int nChannelDataCount = 0;//KUiMsgCentrePad::GetChannelCount();

		if (sfunLayer)
			nChannelDataCount = ((Kuiplayerfun*)sfunLayer)->GetChannelCount();

		int n = 0;//
		if (sfunLayer)
			n = ((Kuiplayerfun*)sfunLayer)->GetChannelIndex((char*)pTitle);

		if (n >= 0 && n < nChannelDataCount)
			return n;

		n = nChannelDataCount;
        CCLOG("pTitle: %s n 3117 %d", pTitle, n);
        CCLOG("nChannelDataCount 3117 %d", nChannelDataCount);
        CCLOG("m_nRecentPlayerName 3117 %d", m_nRecentPlayerName);
        CCLOG("m_nRecentPlayerName 3118 %d", m_RecentPlayerName[n - nChannelDataCount][0]);
		

/*	CH_NEARBY		= 0
	CH_TEAM			= 1
	CH_WORLD		= 2
	CH_FACTION		= 3
	CH_TONG			= 4
	CH_SYSTEM		= 5
	CH_CITY			= 6
	CH_MSGR			= 7
	CH_CHATROOM		= 8
*/		
        /*
        Channel0=CH_NEARBY
        Channel1=CH_TEAM
        Channel2=CH_WORLD
        Channel3=CH_FACTION
        Channel4=CH_TONG
        Channel5=CH_SYSTEM
        Channel6=CH_CITY
        Channel7=CH_MSGR
        Channel8=CH_MAIMAI
        ;Channel8=CH_CHATROOM
        Channel9=CH_ATTACK
        Channel10=CH_DEFEND
        ;Channel11=CH_JABBER
        Channel11=CH_SONG
        Channel12=CH_JIN
        ;Channel14=CH_CUSTOM
        DefaultChannel=CH_SYSTEM
        */
        //1 la kenh tg -> chat_groupman
        //2 la kenh gan day -> chat_relegate
        //3 la kenh mon phai -> chat_groupman
        //4 la kenh he thong -> chat_groupman
		

		
/*        if(pTitle == "CH_NEARBY")//phu can
        {
            n = 0;
            return n;
        }
        else if (pTitle == "CH_WORLD") //the gioi
        {
            n = 1;
            return n;
        }
        else if (pTitle == "CH_FACTION")//mon phai
        {
            n = 2;
            return n;
        }
        else if (pTitle == "CH_SYSTEM")//gm
        {
            n = 3;
            return n;
        }
        else if (pTitle == "CH_CITY")//thanh thi -> kenh bang
        {
            n = 4;
            return n;
        }
        else if (pTitle == "CH_TONG")//bang hoi -> khac
        {
            n = 5;
			return n;
        }
        else if (pTitle == "CH_TEAM")//nhom chat va speal
        {
            n = 6;
            return n;
        }
        else if (pTitle == "CH_JABBER")//chat nat
        {
            n = 7;
            return n;
        }*/
        //
		
		
		//n = 3; chat thanh thi
		KUiPlayerTeam	Team;
		Team.nTeamServerID = -1; //没有组队
		g_pCoreShell->TeamOperation(TEAM_OI_GD_INFO, (unsigned long)&Team, 0);
		
		KUiPlayerBaseInfo self;
		self.nCurFaction = -1;//设置当前没有在门派中
		g_pCoreShell->GetGameData(GDI_PLAYER_BASE_INFO, (unsigned long)&self, 0); 
		
		if(pTitle == "CH_NEARBY")//phu can
        {
            //n = 0;
            //return n;
        }
        else if (pTitle == "CH_FACTION")//mon phai
        {
			if (Team.nTeamServerID >= 0 && self.nCurFaction >= 0) //如果有队伍了
			{
				n = 2;
				return n;
			}
			else if (Team.nTeamServerID >= 0) //如果有队伍了
			{
				n = 3;
				return n;
			}
			else if (self.nCurTong!=0)
			{
				n = 2;
				return n;
			}
			else
			{
				n = 2;
				return n;
			}
        }
        else if (pTitle == "CH_WORLD") //the gioi
        {
			if (Team.nTeamServerID >= 0 && self.nCurFaction >= 0) //如果有队伍了
			{
				n = 1;
				return n;
			}
			else if (Team.nTeamServerID >= 0) //如果有队伍了
			{
				n = 2;
				return n;
			}
			else
			{
				n = 1;
				return n;
			}
        }
        else if (pTitle == "CH_TEAM")//nhom chat va speal
        {
			if (Team.nTeamServerID != 0) //如果有队伍了
			{
				n = 0;
				return n;
			}
			else if (Team.nTeamServerID >= 0 && self.nCurFaction >= 0) //如果有队伍了
			{
				n = 2;
				return n;
			}
			else
			{
				n = 1;
				return n;
			}
        }
        else if (pTitle == "CH_CITY")//thanh thi -> kenh bang
        {
			if (Team.nTeamServerID >= 0 && self.nCurFaction >= 0) //如果有队伍了
			{
				n = 5;
				return n;
			}
			else if (Team.nTeamServerID >= 0) //如果有队伍了
			{
				n = 5;
				return n;
			}
			else if (self.nCurFaction >= 0) //如果有门派了   门派和 帮派不能并存！
			{
			}
			else
			{
				n = 4;
				return n;
			}
        }
		
		for (; n < nChannelDataCount + m_nRecentPlayerName; ++n)
		{
            
			if (m_RecentPlayerName[n - nChannelDataCount][0] == 0)
				break;
			//if (strcmp(m_RecentPlayerName[n - nChannelDataCount], pTitle) == 0)
			if (g_StrCmp(pTitle, m_RecentPlayerName[n - nChannelDataCount]))
				return n;
		}
	}
	return -1;
}




void KgameWorld::InputCurrentChannel(int nIndex, bool bFocus)
{
	if (nIndex < 0)
		return;
	int nChannelDataCount = -1;//
	if (sfunLayer)
		nChannelDataCount = ((Kuiplayerfun*)sfunLayer)->GetChannelCount();
	if (nChannelDataCount < 0)
		return;
	if (nIndex < nChannelDataCount)
	{
		//InputNameMsg(true, KUiMsgCentrePad::GetChannelTitle(nIndex), bFocus);
		//SetCurrentChannel(nIndex);
	}
	else if (nIndex < nChannelDataCount + m_nRecentPlayerName)
	{
		//InputNameMsg(false, m_RecentPlayerName[nIndex - nChannelDataCount], bFocus);
		//SetCurrentChannel(nIndex);
	}
}


int KgameWorld::AddRecentPlayer(const char* szName)
{
	if (!this)
		return -1;
	if (szName == NULL || szName[0] == 0)
		return -1;
	//if (strcmp(m_szSelfName, szName) == 0) 
	if (g_StrCmp(m_szSelfName, szName))
		return -1;
	int n = GetChannelIndex(szName);
	if (n >= 0)
		return n;
	n = 0;
	int nChannelDataCount = 0;//
	if (sfunLayer)
		nChannelDataCount = ((Kuiplayerfun*)sfunLayer)->GetChannelCount();
	for (; n < MAX_RECENTPLAYER_COUNT; ++n)
	{
		if (m_RecentPlayerName[n][0] == 0)
		{
			strncpy(m_RecentPlayerName[n], szName, 32);
			m_nRecentPlayerName++;
			return n + nChannelDataCount;
		}
	}

	if (n >= MAX_RECENTPLAYER_COUNT)
	{
		memmove(m_RecentPlayerName[0], m_RecentPlayerName[1], sizeof(m_RecentPlayerName) - 32);
		n = MAX_RECENTPLAYER_COUNT - 1;
		strncpy(m_RecentPlayerName[n], szName, 32);
		return n + nChannelDataCount;
	}

	return -1;
}

void KgameWorld::ReplaceSpecialName(char* szDest, size_t nDestSize, char* szSrc)
{
	if (sfunLayer)
		((Kuiplayerfun*)sfunLayer)->ReplaceChannelName(szDest, nDestSize, szSrc); //?????????????? ????????
}

//????????
void KgameWorld::onsendCallback_(char* nMsgInfo)
{
    //CCLOG("KgameWorld nMsgInfo 3198: %s", nMsgInfo);
	if (g_pCoreShell == NULL || nMsgInfo == NULL)
	{
		nlinkItemData.clear();
		return;
	}
	char Buffer[512] = { 0 };
	ZeroMemory(Buffer, sizeof(Buffer));

	std::string nTempBuffer = nMsgInfo;
	t_sprintf(Buffer, "%s", nMsgInfo);//U2G(nTenmpstr).c_str()
    //CCLOG("KgameWorld nMsgInfo 3208: %s", nMsgInfo);
	int	nMsgLength = strlen(Buffer);
	//ccMessageBox_new("????????","????????");
	int bChannel = false;
	int nDestChannel = -1;
	char Name[NAME_LENGHT] = { 0 };
	ZeroMemory(Name, sizeof(Name));
	int  nName = 0;
	Name[0] = 0;
    CCLOG("KgameWorld bChannel 3218: %s", Buffer);
    //CCLOG("KgameWorld bChannel 3219: %s", TEXT_CTRL_CHAT_PREFIX);
    //CCLOG("KgameWorld bChannel 3220: %s", TEXT_CTRL_CHANNEL_PREFIX);
	if (Buffer[nName] == TEXT_CTRL_CHAT_PREFIX || Buffer[nName] == TEXT_CTRL_CHANNEL_PREFIX)
	{//???
		bChannel = (Buffer[nName] == TEXT_CTRL_CHANNEL_PREFIX);
		while (nName < nMsgLength)
		{
			if(Buffer[nName] == ':')
				if (Buffer[nName + 1] == ' ')
				{
					Buffer[nName] = 0;
					Buffer[nName + 1] = 0;
					nName += 2;
					break;
				}
			nName++;
		}
        CCLOG("KgameWorld bChannel 3232: %d", bChannel);
        CCLOG("KgameWorld Name 3232: %s", Name);
		if (bChannel)
		{
			ReplaceSpecialName(Name, NAME_LENGHT, Buffer + 1);  //?????????????? ?????????
			nDestChannel = GetChannelIndex(Name);
            CCLOG("KgameWorld nDestChannel 3238: %s", nDestChannel);
		}
		else
		{
			strncpy(Name, Buffer + 1, NAME_LENGHT);
		}
		Name[NAME_LENGHT - 1] = 0;
	}
    CCLOG("KgameWorld nMsgInfo 3247: %s", nMsgInfo);
    CCLOG("KgameWorld Name[0] 3248: %d", Name[0]);
	if (Name[0] == 0)	//?????????
	{//???????
		bChannel = true;
		int nChannelDataCount = 0;//
		if (sfunLayer)
			nChannelDataCount = ((Kuiplayerfun*)sfunLayer)->GetChannelCount();//KUiMsgCentrePad::GetChannelCount();
        CCLOG("KgameWorld m_nCurChannel 3254: %d", m_nCurChannel);
        CCLOG("KgameWorld nChannelDataCount 3255: %d", nChannelDataCount);
		if (m_nCurChannel >= 0 && m_nCurChannel < nChannelDataCount)
		{
			nDestChannel = m_nCurChannel;
            CCLOG("KgameWorld nDestChannel 3256: %d", nDestChannel);
		}
		else
		{
            CCLOG("KgameWorld 3263 %d", nChannelDataCount);
            
			for (int n = 0; n < nChannelDataCount; n++)
			{
				//if (KUiMsgCentrePad::IsChannelType(n, KUiMsgCentrePad::ch_Screen)) //??????
                CCLOG("KgameWorld 3267: %d", ch_Screen);
				if (sfunLayer && ((Kuiplayerfun*)sfunLayer)->IsChannelType(n, ch_Screen))
				{
					//ccMessageBox_new("??????","suue");
                    CCLOG("KgameWorld nDestChannel 3268");
					nDestChannel = n;
                    
					break;
				}
                else
                {
                    CCLOG("KgameWorld nDestChannel 3277: %d", nDestChannel);
                }
                CCLOG("KgameWorld nDestChannel 3280");
			}
            CCLOG("KgameWorld nDestChannel 3286: %d", nDestChannel);
		}

		if (nDestChannel >= 0)
		{
			if (sfunLayer)
            {
                CCLOG("KgameWorld nDestChannel >= 0 3288: %d", nDestChannel);
                strncpy(Name, ((Kuiplayerfun*)sfunLayer)->GetChannelTitle(nDestChannel), NAME_LENGHT);  //????????????
            }
		}

		Name[NAME_LENGHT - 1] = 0; //by tuanln fix loi khong rao duoc kenh chat hoac la khong chat mat duoc mat ky tu dau tien ngay  14 thang 03 nam 2022
	}
	else	//??????????Buffer????
	{
		Buffer[nName - 1] = ' ';
	}

	nMsgLength -= nName;

	if (bChannel && sfunLayer && ((Kuiplayerfun*)sfunLayer)->IsChannelType(nDestChannel, ch_GM))	//???GM?????????GM???,????????,????й??
	{
		return;	//GM??? ?????
	}

	if (bChannel && sfunLayer && ((Kuiplayerfun*)sfunLayer)->IsChannelType(nDestChannel, ch_GM))	//???GM?????????GM???,????????,????й??
	{
		if (nMsgLength > 3 &&
			Buffer[nName] == '?' &&
			(Buffer[nName + 1] == 'g' || Buffer[nName + 1] == 'G') &&
			(Buffer[nName + 2] == 'm' || Buffer[nName + 2] == 'M'))  //??溬??GM??????? ???? 
			return;
	}

	nMsgLength = TEncodeText(Buffer, nMsgLength);

	std::string nTempBufer = Buffer;
	float nstrLenth = nTempBufer.length();
	size_t startpos = std::string::npos;
	size_t endpos = std::string::npos;
	std::string strFirstContent = "", strLastContent = "\0";
	char strItemColorName[128];

	startpos = nTempBufer.find("<", 0);
	if (startpos != std::string::npos)
	{
		strFirstContent = nTempBufer.substr(0, startpos);//???????
		endpos = nTempBufer.find(">", startpos + 1);
		if (endpos != std::string::npos)
		{
			t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
			Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
			//ccMessageBox_new(strItemColorName,"test");
			//??μ????
			if (nstrLenth > endpos + 1)
				strLastContent = nTempBufer.substr(endpos + 1, nstrLenth - endpos - 1);
		}
		else
		{//????????? >
			t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
			Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
			if (nstrLenth > startpos + 1)
				strLastContent = nTempBufer.substr(startpos + 1, nstrLenth - startpos - 1);
		}
		ZeroMemory(Buffer, sizeof(Buffer));
		t_sprintf(Buffer, "%s%s%s", strFirstContent.c_str(), strItemColorName, strLastContent.c_str());
		nMsgLength = strlen(Buffer);
	}
    CCLOG("KgameWorld nDestChannel 3334: %d", nDestChannel);
    CCLOG("KgameWorld bChannel 3335: %d", bChannel);
	if (bChannel)
	{//???????
		DWORD nChannelID = -1;
        //nDestChannel = 1;
		if (sfunLayer)
			nChannelID = ((Kuiplayerfun*)sfunLayer)->GetChannelID(nDestChannel);
        CCLOG("KgameWorld nChannelID 3340: %d", nChannelID);
		if (nChannelID != -1)
		{
			if (sfunLayer)
				((Kuiplayerfun*)sfunLayer)->CheckChannel(nDestChannel, true);

			if(nMsgLength>0) {
				t_sprintf(Buffer, "%s[U]", Buffer);
                //nChannelID = 1;
                //1 la kenh tg -> chat_groupman
                //2 la kenh gan day -> chat_relegate
                //3 la kenh mat -> chat_groupman
                //4 la kenh he thon phong -> chat_groupman
                CCLOG("KgameWorld OnSendChannelMessage 3345: %d", nChannelID);//NUT SEND ben trong
                CCLOG("Buffer: %s", Buffer);//m_nCurChannel
                CCLOG("m_nCurChannel: %d", m_nCurChannel);
				OnSendChannelMessage(nChannelID, Buffer, nMsgLength + 3); //fix by tuanln nChannelID
			}

			setchatInputText("");
            
			InputCurrentChannel(nDestChannel, true);
		}
	}
	else if (!IsSelfName(Name)) //????
	{
		std::string::size_type pos = nTempBuffer.find(" "); //??????????? ???Χ

		if (pos == std::string::npos)
		{
			nlinkItemData.clear();
			setchatInputText("");
			return;
		}

		std::string _Buffer_ = nTempBuffer.substr(pos, nTempBuffer.length());
		ZeroMemory(Buffer, sizeof(Buffer));
		t_sprintf(Buffer, "%s", _Buffer_.c_str());
		t_sprintf(Buffer, "%s", U2G(Buffer).c_str());
		nMsgLength = strlen(Buffer);
		nMsgLength = TEncodeText(Buffer, nMsgLength);//????????????

		nTempBufer = Buffer;
		nstrLenth = nTempBufer.length();
		startpos = nTempBufer.find("<", 0);
		if (startpos != std::string::npos)
		{
			strFirstContent = nTempBufer.substr(0, startpos);//???????
			endpos = nTempBufer.find(">", startpos + 1);
			if (endpos != std::string::npos)
			{
				t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
				Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
				//ccMessageBox_new(strItemColorName,"test");
				//??μ????
				if (nstrLenth > endpos + 1)
					strLastContent = nTempBufer.substr(endpos + 1, nstrLenth - endpos - 1);
			}
			else
			{//????????? >
				t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
				Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
				if (nstrLenth > startpos + 1)
					strLastContent = nTempBufer.substr(startpos + 1, nstrLenth - startpos - 1);
			}

			ZeroMemory(Buffer, sizeof(Buffer));
			t_sprintf(Buffer, "%s%s%s", strFirstContent.c_str(), strItemColorName, strLastContent.c_str());
			nMsgLength = strlen(Buffer);
		}

		OnSendSomeoneMessage(Name, Buffer, nMsgLength, TRUE);//????????

		int nAdd = AddRecentPlayer(Name);
		if (nAdd >= 0)
		{
			char nTempName[64];
			ZeroMemory(nTempName, sizeof(nTempName));
			t_sprintf(nTempName, "%s%s%s", "/", Name, ": ");//fix by tuanln tan gau

			//inputEditBox->setText(nTempName);
			InputCurrentChannel(nAdd, true);
		}
	}
    
	nlinkItemData.clear();
}
//????????
void KgameWorld::onsendCallback(CCObject* pSender)
{

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (g_pCoreShell == NULL)
		return;
	//int  nChannelDataCount = 0;
	//if (sfunLayer)
	//	nChannelDataCount =((Kuiplayerfun*)sfunLayer)->GetChannelCount();
	//char pin[64];
	//t_sprintf(pin,"%d",nChannelDataCount);
	//ccMessageBox_new(pin,"???");

	char Buffer[512] = { 0 };
	ZeroMemory(Buffer, sizeof(Buffer));
	//char nTenmpstr[512];
	//ZeroMemory(nTenmpstr,sizeof(nTenmpstr));
	//int nMsgLength = inputEditBox.getText();  // h??????????
	if (!inputEditBox || !inputEditBox->getText())
	{
		nlinkItemData.clear();
		return;
	}
	//t_sprintf(nTenmpstr,inputEditBox->getText());
	std::string nTempBuffer = inputEditBox->getText();
	t_sprintf(Buffer, "%s", inputEditBox->getText());//U2G(nTenmpstr).c_str()
	int	nMsgLength = strlen(Buffer);
	//ccMessageBox_new("????????","????????");
	int bChannel = false;
	int nDestChannel = -1;
	char Name[NAME_LENGHT] = { 0 };
	ZeroMemory(Name, sizeof(Name));
	int  nName = 0;
	Name[0] = 0;
	if (Buffer[nName] == TEXT_CTRL_CHAT_PREFIX || Buffer[nName] == TEXT_CTRL_CHANNEL_PREFIX)
	{//???
		bChannel = (Buffer[nName] == TEXT_CTRL_CHANNEL_PREFIX);
		while (nName < nMsgLength)
		{
			if(Buffer[nName] == ':')
				if (Buffer[nName + 1] == ' ')
				{
					Buffer[nName] = 0;
					Buffer[nName + 1] = 0;
					nName += 2;
					break;
				}
			nName++;
		}

		if (bChannel)
		{
			ReplaceSpecialName(Name, NAME_LENGHT, Buffer + 1);  //?????????????? ?????????
			nDestChannel = GetChannelIndex(Name);
		}
		else
		{
			strncpy(Name, Buffer + 1, NAME_LENGHT);
		}
		Name[NAME_LENGHT - 1] = 0;
	}

	if (Name[0] == 0)	//?????????
	{//???????
		bChannel = true;
		int nChannelDataCount = 0;//
		if (sfunLayer)
			nChannelDataCount = ((Kuiplayerfun*)sfunLayer)->GetChannelCount();//KUiMsgCentrePad::GetChannelCount();
		if (m_nCurChannel >= 0 && m_nCurChannel < nChannelDataCount)
		{
			nDestChannel = m_nCurChannel;
		}
		else
		{
			//????????
			for (int n = 0; n < nChannelDataCount; ++n)
			{
				if (sfunLayer && ((Kuiplayerfun*)sfunLayer)->IsChannelType(n, ch_Screen))
				{
					//ccMessageBox_new("??????","suue");
					nDestChannel = n;
					break;
				}
			}
		}

		if (nDestChannel >= 0)
		{
			if (sfunLayer)
				strncpy(Name, ((Kuiplayerfun*)sfunLayer)->GetChannelTitle(nDestChannel), NAME_LENGHT);  //????????????
		}

		Name[NAME_LENGHT] = 0;
	}
	else	//??????????Buffer????
	{
		Buffer[nName - 1] = ' ';
	}

	nMsgLength -= nName;

	if (bChannel && sfunLayer && ((Kuiplayerfun*)sfunLayer)->IsChannelType(nDestChannel, ch_GM))	//???GM?????????GM???,????????,????й??
	{
		return;	//GM??? ?????
	}

	if (bChannel && sfunLayer && ((Kuiplayerfun*)sfunLayer)->IsChannelType(nDestChannel, ch_GM))	//???GM?????????GM???,????????,????й??
	{
		if (nMsgLength > 3 &&
			Buffer[nName] == '?' &&
			(Buffer[nName + 1] == 'g' || Buffer[nName + 1] == 'G') &&
			(Buffer[nName + 2] == 'm' || Buffer[nName + 2] == 'M'))  //??溬??GM??????? ???? 
			return;
	}

	nMsgLength = TEncodeText(Buffer, nMsgLength);//????????????
												 //??????
	std::string nTempBufer = Buffer;
	float nstrLenth = nTempBufer.length();
	size_t startpos = std::string::npos;
	size_t endpos = std::string::npos;
	std::string strFirstContent = "", strLastContent = "\0";
	char strItemColorName[128];

	startpos = nTempBufer.find("<", 0);
	if (startpos != std::string::npos)
	{
		strFirstContent = nTempBufer.substr(0, startpos);//???????
		endpos = nTempBufer.find(">", startpos + 1);
		if (endpos != std::string::npos)
		{
			t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
			Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
			//ccMessageBox_new(strItemColorName,"test");
			//??μ????
			if (nstrLenth > endpos + 1)
				strLastContent = nTempBufer.substr(endpos + 1, nstrLenth - endpos - 1);
		}
		else
		{//????????? >
			t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
			Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
			if (nstrLenth > startpos + 1)
				strLastContent = nTempBufer.substr(startpos + 1, nstrLenth - startpos - 1);
		}
		ZeroMemory(Buffer, sizeof(Buffer));
		t_sprintf(Buffer, "%s%s%s", strFirstContent.c_str(), strItemColorName, strLastContent.c_str());
		nMsgLength = strlen(Buffer);
	}

	if (bChannel)
	{//???????
		DWORD nChannelID = -1;
		if (sfunLayer)
			nChannelID = ((Kuiplayerfun*)sfunLayer)->GetChannelID(nDestChannel);
		if (nChannelID != -1)
		{
			if (sfunLayer)
				((Kuiplayerfun*)sfunLayer)->CheckChannel(nDestChannel, true);

            CCLOG("OnSendChannelMessage 3581");
			OnSendChannelMessage(nChannelID, Buffer, nMsgLength); //???????????? ?????

			//inputEditBox->setText("");
			setchatInputText("");

			//if (nIsAutoSay)
			//	InputCurrentChannel(nDestChannel,false);
			//else
			InputCurrentChannel(nDestChannel, true);;
		}
	}
	else if (!IsSelfName(Name)) //????
	{
		std::string::size_type pos = nTempBuffer.find(" "); //??????????? ???Χ

		if (pos == std::string::npos)
		{
			nlinkItemData.clear();
			inputEditBox->setText("");
			return;
		}

		std::string _Buffer_ = nTempBuffer.substr(pos, nTempBuffer.length());
		ZeroMemory(Buffer, sizeof(Buffer));
		t_sprintf(Buffer, "%s", _Buffer_.c_str());
		t_sprintf(Buffer, "%s", U2G(Buffer).c_str());
		nMsgLength = strlen(Buffer);
		nMsgLength = TEncodeText(Buffer, nMsgLength);//????????????


		nTempBufer = Buffer;
		nstrLenth = nTempBufer.length();
		startpos = nTempBufer.find("<", 0);
		if (startpos != std::string::npos)
		{
			strFirstContent = nTempBufer.substr(0, startpos);//???????
			endpos = nTempBufer.find(">", startpos + 1);
			if (endpos != std::string::npos)
			{
				t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
				Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
				//ccMessageBox_new(strItemColorName,"test");
				//??μ????
				if (nstrLenth > endpos + 1)
					strLastContent = nTempBufer.substr(endpos + 1, nstrLenth - endpos - 1);
			}
			else
			{//????????? >
				t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor, nlinkItemData.strName.c_str());
				Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
				if (nstrLenth > startpos + 1)
					strLastContent = nTempBufer.substr(startpos + 1, nstrLenth - startpos - 1);
			}

			ZeroMemory(Buffer, sizeof(Buffer));
			t_sprintf(Buffer, "%s%s%s", strFirstContent.c_str(), strItemColorName, strLastContent.c_str());
			nMsgLength = strlen(Buffer);
		}

		OnSendSomeoneMessage(Name, Buffer, nMsgLength, TRUE);           //私聊

		int nAdd = AddRecentPlayer(Name);
		if (nAdd >= 0)
		{
			char nTempName[64];
			ZeroMemory(nTempName, sizeof(nTempName));
			t_sprintf(nTempName, "%s%s%s", "/", Name, ": ");//fix by tuanln tan gau
			inputEditBox->setText(nTempName);
			//m_InputEdit.ClearText();
			//if (nIsAutoSay)
			//	InputCurrentChannel(nAdd, false);
			//else
			InputCurrentChannel(nAdd, true);
		}
	}
	nlinkItemData.clear();
}
//skill nut phu
/*
void KgameWorld::auxiliaryskillCallback(CCObject* pSender)
{
	if (!pSender) return;
	
	CCLOG("KgameWorld::auxiliaryskillCallback da chay qua");

	CCMenuItem* nCurMenu = (CCMenuItem*)pSender;
	int nSkillID = nCurMenu->getTag();
	if (nSkillID > 0 && nSkillID < MAX_SKILL)
	{
		ISkill* pOrdinSkill = g_SkillManager.GetSkill(nSkillID, 1);
		if (pOrdinSkill && !pOrdinSkill->IsAura())
		{//?????????????
			int ms_MouseX = 0, ms_MouseY = 0;
			bool nIsRun = false;
			nIsRun = joystick->getIsRun();
			if (nIsRun)
			{//??????????????j???????????
				CCPoint nTempPos;
				nTempPos = joystick->getMoveEndPos();
				ms_MouseX = nTempPos.x;
				ms_MouseY = nTempPos.y;
			}
			else
			{
				ms_MouseX = screenPoint.x;
				ms_MouseY = screenPoint.y;
			}
			if (g_pCoreShell)//???????
			{
				Player[CLIENT_PLAYER_INDEX].SetRightSkill(nSkillID);
				g_pCoreShell->UseSkill(ms_MouseX, ms_MouseY, nSkillID, 1);
			}
		}
		else
		{
			if (pOrdinSkill && pOrdinSkill->IsAura())
			{
				Npc[m_NpcIndex].SetAuraSkill(0);
				Npc[m_NpcIndex].SetAuraSkill(nSkillID);
			}
		}
	}
}
*/
//phim phu
void KgameWorld::auxiliaryskillCallback(CCObject* pSender)
{
    if (!pSender) return;
	CCMenuItem* nCurMenu = (CCMenuItem*)pSender;
	
    int nSkillID = nCurMenu->getTag();
    if (nSkillID > 0 && nSkillID < MAX_SKILL)
    {
        ISkill* pOrdinSkill = g_SkillManager.GetSkill(nSkillID, 1);
        if (pOrdinSkill && !pOrdinSkill->IsAura())
        {
            int ms_MouseX = 0, ms_MouseY = 0;
            bool nIsRun = joystick->getIsRun();
            if (nIsRun)
            {
                CCPoint nTempPos = joystick->getMoveEndPos();
                ms_MouseX = nTempPos.x;
                ms_MouseY = nTempPos.y;
            }
            else
            {
                ms_MouseX = screenPoint.x;
                ms_MouseY = screenPoint.y;
            }

            if (g_pCoreShell)
            {
                Player[CLIENT_PLAYER_INDEX].SetRightSkill(nSkillID);
                g_pCoreShell->UseSkill(ms_MouseX, ms_MouseY, nSkillID, 1);
            }
/*
			nCurMenu->stopAllActions();
			int tag = nCurMenu->getTempTag() - 1; // index: 0 → 7 vì bạn đã gán `setTempTag(i + 1);`

			float scaleGoc = 1.0f;
			float scaleUp = 1.2f;

			// Phân loại từng case để biết scale gốc (giống trong setauxiliaryskillInfo)
			switch (tag)
			{
			case 0: scaleGoc = 1.5f; scaleUp = 1.8f; break;
			case 1: scaleGoc = 1.5f; scaleUp = 1.8f; break;
			case 2: scaleGoc = 1.5f; scaleUp = 1.8f; break;
			case 3: scaleGoc = 1.5f; scaleUp = 1.8f; break;
			case 4: scaleGoc = 1.5f; scaleUp = 1.8f; break;
			case 5: scaleGoc = 1.2f; scaleUp = 1.5f; break;
			case 6: scaleGoc = 1.2f; scaleUp = 1.5f; break;
			case 7: scaleGoc = 1.2f; scaleUp = 1.5f; break;
			default: scaleGoc = nCurMenu->getScale(); scaleUp = scaleGoc * 1.2f; break;
			}

			auto actionScaleUp = CCScaleTo::create(0.08f, scaleUp);
			auto actionScaleDown = CCScaleTo::create(0.08f, scaleGoc);
			auto actionSeq = CCSequence::create(actionScaleUp, actionScaleDown, nullptr);
			nCurMenu->runAction(actionSeq);
*/
        }
        else if (pOrdinSkill && pOrdinSkill->IsAura())
        {	
			//day giup toi them hieu ung co vong quay quanh skill nay //day la duong dan spite png \ui\skill_selected.png
            Npc[m_NpcIndex].SetAuraSkill(0);
            Npc[m_NpcIndex].SetAuraSkill(nSkillID);
			/*
			// === THÊM HIỆU ỨNG VÒNG QUAY QUANH ICON SKILL === //
			int tag = nCurMenu->getTempTag() - 1;
			if (tag >= 0 && tag < MAX_FUZHUSKILL_COUNT)
			{
				// Xóa hiệu ứng cũ nếu có
				if (auxiliaryskill[tag].auxiliaryskillSpr->getChildByTag(9988))
				{
					auxiliaryskill[tag].auxiliaryskillSpr->removeChildByTag(9988, true);
				}

				CCLOG("m_ActiveAuraID: %d", Npc[m_NpcIndex].m_ActiveAuraID);

				CCSprite* effectSprite = CCSprite::create("ui/skill_selected.png");
				if (effectSprite)
				{
					effectSprite->setAnchorPoint(ccp(0.5f, 0.5f));
					effectSprite->setPosition(ccp(
						auxiliaryskill[tag].auxiliaryskillSpr->getContentSize().width / 2,
						auxiliaryskill[tag].auxiliaryskillSpr->getContentSize().height / 2
					));
					effectSprite->setScale(0.6f); // điều chỉnh cho vừa vòng
					effectSprite->setTag(9988);

					// Xoay liên tục
					CCRotateBy* rotate = CCRotateBy::create(2.0f, 360);
					CCRepeatForever* repeat = CCRepeatForever::create(rotate);
					effectSprite->runAction(repeat);

					auxiliaryskill[tag].auxiliaryskillSpr->addChild(effectSprite, 10);
				}
			}*/
			
        }
    }
}

//
void KgameWorld::customSkillAttack(int nSkillid, float xPos, float yPos)
{
	CCLOG("KgameWorld::customSkillAttack da chay qua");
	 
	if (g_fp.getFaceBookState()) return;

	if (nSkillid > 0 && nSkillid < MAX_SKILL)
	{
		ISkill* pOrdinSkill = g_SkillManager.GetSkill(nSkillid, 1);
		if (pOrdinSkill && !pOrdinSkill->IsAura())
		{
			if (g_pCoreShell)
			{
				Player[CLIENT_PLAYER_INDEX].SetRightSkill(nSkillid);
				g_pCoreShell->UseSkill((int)xPos, (int)yPos, nSkillid, -1);
			}
		}
		else
		{
			if (pOrdinSkill && pOrdinSkill->IsAura())
			{
				Npc[m_NpcIndex].SetAuraSkill(0);
				Npc[m_NpcIndex].SetAuraSkill(nSkillid);
			}
		}
	}
}

void KgameWorld::playerSellCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (nOpenUiState == BTN_ITME_SHOP) return;

	if (m_itemsPadIsOpen || m_playerSellPadIsOpen)
		return;

	nOpenUiState = BTN_ITME_BAITAN;

	CCLayer* sItemsLayer = KuiSellItem::create(this, callfuncN_selector(KgameWorld::closesellItemPadCallback));
	m_playerSellPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM_SELL);
}

void  KgameWorld::closesellItemPadCallback(CCNode* pNode)
{
	nOpenUiState = BTN_ITME_NONE;
	m_playerSellPadIsOpen = false;
}

//??????
void KgameWorld::playerfunCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (m_playerfunPadIsOpen && sfunLayer)
	{
		if (sfunLayer->isVisible())
		{
			nOpenUiState = BTN_ITME_NONE;
			((Kuiplayerfun*)sfunLayer)->_removeDelegate(false);
			sfunLayer->setVisible(false);
		}
		else
		{
			nOpenUiState = BTN_ITME_CHAT;
			((Kuiplayerfun*)sfunLayer)->_removeDelegate(true);
			sfunLayer->setVisible(true);
		}

		//if (ParentNode_chat)
		//{
		//	if (ParentNode_chat->isVisible())
		//	{
		//		ParentNode_chat->setVisible(false);
		//		if (pTopControlMenu &&mainBackGround)
		//			pTopControlMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, mainBackGround->getContentSize().height + 20));//30
		//	}
		//	else
		//	{
		//		ParentNode_chat->setVisible(true);
		//		if (pTopControlMenu &&mainBackGround)
		//			pTopControlMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, mainBackGround->getContentSize().height));//30
		//	}
		//}

		return;
	}

	if (!sfunLayer)
	{
		sfunLayer = Kuiplayerfun::create(this, callfuncN_selector(KgameWorld::closeplayerfunPadCallback));
		m_playerfunPadIsOpen = true;
		this->addChild(sfunLayer, ORDER_UI_DIALOD, OBJ_NODE_PLAYFUN);
		nOpenUiState = BTN_ITME_CHAT;
	}

	((Kuiplayerfun*)sfunLayer)->QueryAllChannel();
}

void  KgameWorld::closeplayerfunPadCallback(CCNode* pNode)
{//??????????????
 //m_playerfunPadIsOpen =false;
	nOpenUiState = BTN_ITME_NONE;

	if (m_playerfunPadIsOpen && sfunLayer)
	{
		((Kuiplayerfun*)sfunLayer)->_removeDelegate(false);
		((Kuiplayerfun*)sfunLayer)->setVisible(false);
	}
}

void KgameWorld::hideItemCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (g_ScenePlace.GetClearMap())
		g_ScenePlace.SetClearMap(false);
	else
		g_ScenePlace.SetClearMap(true);

	/*CCTextureCache::sharedTextureCache()->removeUnusedTextures();
	CCAnimationCache::sharedAnimationCache()->removeAllAnimation();*/

	if (chatLayer)
	{
		//static_cast<CCNode*>chatLayer->
		CCNode* nTempNode = (CCNode*)chatLayer;
		if (nTempNode->isVisible())
		{//隐藏
			chatLayer->_removeDelegate(false);
			nTempNode->setVisible(false);

			if (pTopControlMenu && pcontrolMenu)
			{

				pTopControlMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, origin.y + 55));
				pcontrolMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, pTopControlMenu->getPosition().y + 40));

				pTopControlMenu->setVisible(true);
				pcontrolMenu->setVisible(true);

				pTopControlMenu->setTouchEnabled(true);
				pcontrolMenu->setTouchEnabled(true);
			}
		}
		else
		{//显示
			chatLayer->_removeDelegate(true);
			nTempNode->setVisible(true);

			if (pTopControlMenu && pcontrolMenu)
			{
				pTopControlMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, -150));
				pcontrolMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, pTopControlMenu->getPosition().y + 40));

				pTopControlMenu->setVisible(false);
				pcontrolMenu->setVisible(false);

				pTopControlMenu->setTouchEnabled(false);
				pcontrolMenu->setTouchEnabled(false);
			}
		}
	}

}


//??????????
void KgameWorld::caveCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLOG("caveCallback");
	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return;
	CCLayer* caveLayer = NULL;
	if (m_cavePadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_MOVECAVE, true);
		m_cavePadIsOpen = false;
		return;
		//caveLayer = (CCLayer *)this->getChildByTag(OBJ_NODE_MOVECAVE);
	}
	caveLayer = KuiMoveToMap::create("MovetoMap", this, callfuncN_selector(KgameWorld::cavePadCallback));
	this->addChild(caveLayer, ORDER_UI_DIALOD, OBJ_NODE_MOVECAVE);
	m_cavePadIsOpen = true;
}

void KgameWorld::cavePadCallback(CCNode* pNode)
{
	m_cavePadIsOpen = false;
}

//打开助手面板
void KgameWorld::autoCallback_(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_isGm)
	{
		Director* director = Director::getInstance();
		if (director)
		{
			if (director->isDisplayStats())
				director->setDisplayStats(false);
			else
				director->setDisplayStats(true);
		}
	}


	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return;

	CCLayer* autoLayer = NULL;
	//if (m_autoPadIsOpen)	
	autoLayer = (CCLayer*)this->getChildByTag(OBJ_NODE_AUTOPLAY);
	if (autoLayer)
	{
		if (!pSender) return;

		if (autoLayer->isVisible())
		{//隐藏
			((KuiAutoPlay*)autoLayer)->_removeDelegate(false);
			autoLayer->setVisible(false);
		}
		else
		{//显示
			((KuiAutoPlay*)autoLayer)->_removeDelegate(true);
			autoLayer->setVisible(true);
		}
		return;
	}

	autoLayer = KuiAutoPlay::create("", this, callfuncN_selector(KgameWorld::autoPadCallback));
	this->addChild(autoLayer, ORDER_UI_DIALOD, OBJ_NODE_AUTOPLAY);
	m_autoPadIsOpen = true;
	//用于重连 打开隐藏助手
	if (!pSender && autoLayer)
	{
		if (autoLayer->isVisible())
		{//隐藏
			((KuiAutoPlay*)autoLayer)->_removeDelegate(false);
			autoLayer->setVisible(false);
		}
		else
		{//显示
			((KuiAutoPlay*)autoLayer)->_removeDelegate(true);
			autoLayer->setVisible(true);
		}
		//启动挂机
		((KuiAutoPlay*)autoLayer)->OpenAutoPlay();
	}
	return;
}

//打开助手面板
CCLayer* KgameWorld::autoCallback(CCObject* pSender, bool open)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return NULL;

	CCLayer* autoLayer = NULL;
	//if (m_autoPadIsOpen)	
	autoLayer = (CCLayer*)this->getChildByTag(OBJ_NODE_AUTOPLAY);
	if (autoLayer)
	{
		if (!pSender) return autoLayer;

		if (autoLayer->isVisible())
		{//隐藏
			((KuiAutoPlay*)autoLayer)->_removeDelegate(false);
			autoLayer->setVisible(false);
		}
		else
		{//显示
			((KuiAutoPlay*)autoLayer)->_removeDelegate(true);
			autoLayer->setVisible(true);
		}
		return autoLayer;
	}

	autoLayer = KuiAutoPlay::create("", this, callfuncN_selector(KgameWorld::autoPadCallback));
	this->addChild(autoLayer, ORDER_UI_DIALOD, OBJ_NODE_AUTOPLAY);
	m_autoPadIsOpen = true;
	//用于重连 打开隐藏助手
	if (!pSender && autoLayer)
	{
		if (autoLayer->isVisible())
		{//隐藏
			((KuiAutoPlay*)autoLayer)->_removeDelegate(false);
			autoLayer->setVisible(false);
		}
		else
		{//显示
			((KuiAutoPlay*)autoLayer)->_removeDelegate(true);
			autoLayer->setVisible(true);
		}
		//启动挂机
		if (open)
			((KuiAutoPlay*)autoLayer)->OpenAutoPlay();
	}
	return autoLayer;
}

void KgameWorld::autoPadCallback(CCNode* pNode)
{
	m_autoPadIsOpen = false;
}


void KgameWorld::huodongCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (m_NpcDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
		m_NpcDialogPadIsOpen = false;
	}
	if (m_talkDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
		m_talkDialogPadIsOpen = false;
	}

	if (m_storeboxPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_STORE, true);
		m_storeboxPadIsOpen = false;
	}

	if (m_movemapPadIsOpen)
		this->removeChildByTag(OBJ_NODE_MOVEMAP, true);

	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return;

	if (chatLayer)
	{
		CCNode* nTempNode = (CCNode*)chatLayer;
		if (nTempNode->isVisible())
		{
			chatLayer->_removeDelegate(false);
			//nTempNode->setVisible(false);
		}
	}

	if (pcontrolMenu)
		pcontrolMenu->setTouchEnabled(false);

	if (sortskillMenu)
		sortskillMenu->setTouchEnabled(false);

	if (KskillMenu)
		KskillMenu->setTouchEnabled(false);

	CCLayer* moveDialogLayer = KuiCometoMap::create(this, callfuncN_selector(KgameWorld::closemapPadCallback));
	this->addChild(moveDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_MOVEMAP);
	m_movemapPadIsOpen = true;
}

void KgameWorld::closemapPadCallback(CCNode* pNode)
{
	m_movemapPadIsOpen = false;

	if (pcontrolMenu)
		pcontrolMenu->setTouchEnabled(true);
	if (sortskillMenu)
		sortskillMenu->setTouchEnabled(true);
	if (KskillMenu)
		KskillMenu->setTouchEnabled(true);

	if (chatLayer)
	{
		CCNode* nTempNode = (CCNode*)chatLayer;
		if (nTempNode->isVisible())
		{
			chatLayer->_removeDelegate(true);
			//nTempNode->setVisible(true);
		}
	}
}

//?????????
void KgameWorld::mianSortSillCallback(CCObject* pSender)
{
	if (!pSender) return;

	if (m_sortskilPadIsOpen_l)
		this->removeChildByTag(OBJ_NODE_SHORTKILL_L, true);

	if (m_sortskilPadIsOpen_r)
		this->removeChildByTag(OBJ_NODE_SHORTKILL_R, true);

	int  nKey = ((CCMenuItemImage*)pSender)->getTag();
	CCLayer* sortLayer;
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	if (nKey == 1)
	{//???
	 //ccMessageBox_new("????","test");
		sortLayer = KuiSortSkill_l::create(1, this, callfuncN_selector(KgameWorld::closesortskillPad_l));
		m_sortskilPadIsOpen_l = true;

		if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
			((KuiSortSkill_l*)sortLayer)->setCurPosition(Vec2(mainBackGround->getContentSize().width - 60, origin.y + 100));

		this->addChild(sortLayer, ORDER_UI_DIALOD, OBJ_NODE_SHORTKILL_L);
		return;
	}

	sortLayer = KuiSortSkill_r::create(1, this, callfuncN_selector(KgameWorld::closesortskillPad_r));
	m_sortskilPadIsOpen_r = true;

	if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
		((KuiSortSkill_r*)sortLayer)->setCurPosition(Vec2(mainBackGround->getContentSize().width - 60, origin.y + 100));

	this->addChild(sortLayer, ORDER_UI_DIALOD, OBJ_NODE_SHORTKILL_R);
}


void KgameWorld::closesortskillPad_l(CCNode* pNode)
{
	m_sortskilPadIsOpen_l = false;
}
void KgameWorld::closesortskillPad_r(CCNode* pNode)
{
	m_sortskilPadIsOpen_r = false;
}

//????
void KgameWorld::mianExcCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	if (g_pCoreShell)
	{
		g_pCoreShell->OperationRequest(GOI_TRADE_WILLING, 0, true);
	}
}
//PK
void KgameWorld::mianPkCallback(CCObject* pSender)
{
	int nPk = g_pCoreShell->GetGameData(GDI_PK_SETTING, 0, 0);
	if (!nPk)
		nPk = 1; //?д???
	else if (nPk == 1)
		nPk = 2; //?????
	else
		nPk = 0; //??????

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	g_pCoreShell->OperationRequest(GOI_PK_SETTING, 0, nPk);
}

bool KgameWorld::setInputMsg(char* strInfo)
{
	bool nRet = false;
	if (!strInfo || !inputEditBox) return nRet;

	std::string nTempStr = inputEditBox->getText();

	if (nTempStr.find_first_of("<") != std::string::npos)
		return nRet; //?????????????

	char nTempSerInfo[256];
	ZeroMemory(nTempSerInfo, sizeof(nTempSerInfo));
	t_sprintf(nTempSerInfo, "%s%s", inputEditBox->getText(), translate(strInfo).c_str());
	inputEditBox->setText(nTempSerInfo);
	nRet = true;

	return nRet;
}

void KgameWorld::setchatInputText(const char* text)
{
	if (inputEditBox)
		inputEditBox->setText(text);
}

const char* KgameWorld::getchatInputText()
{
    if (inputEditBox)
    {
        return inputEditBox->getText(); // Trả về nội dung đã nhập
    }
    return ""; // Trả về chuỗi rỗng nếu không có nội dung
}


void KgameWorld::setPadCanMove(int _PadIndex, bool ver)
{
	switch (_PadIndex)
	{
	case PAD_KIND_ITEM:
	{
		if (m_itemsPadIsOpen)
		{
			/*KuiItem_New *ItemPad = NULL;
			ItemPad = (KuiItem_New *)this->getChildByTag(OBJ_NODE_ITEM);
			if (ItemPad)
				ItemPad->setCanMove(ver);*/
		}

		if (m_RoleStatePadIsOpen)
		{
			KuiRoleState* ItemPad = NULL;
			ItemPad = (KuiRoleState*)this->getChildByTag(OBJ_NODE_STATE);
			if (ItemPad)
				ItemPad->setCanMove(ver);
		}

		if (m_itemExPadIsOpen)
		{
			Node* ItemPad = NULL;
			ItemPad = this->getChildByTag(OBJ_NODE_ITEMBOX_EX);

			switch (_ui_store_model)
			{
			case UI_STORE_TYPE_OLD:
				if (ItemPad)
					((KuiItemEx_old*)ItemPad)->setCanMove(ver);
				break;
			default:
				if (ItemPad)
					((KuiItemEx*)ItemPad)->setCanMove(ver);
				break;
			}
		}

		if (m_teamPadIsOpen)
		{
			KuiTeam* ItemPad = NULL;
			ItemPad = (KuiTeam*)this->getChildByTag(OBJ_NODE_TEAM);
			if (ItemPad)
				ItemPad->setCanMove(ver);
		}
		if (m_playerfunPadIsOpen)
		{
			Kuiplayerfun* ItemPad = NULL;
			ItemPad = (Kuiplayerfun*)this->getChildByTag(OBJ_NODE_PLAYFUN);
			if (ItemPad)
				ItemPad->setCanMove(ver);
		}

		if (m_playerSellPadIsOpen)
		{
			KuiSellItem* ItemPad = NULL;
			ItemPad = (KuiSellItem*)this->getChildByTag(OBJ_NODE_ITEM_SELL);
			if (ItemPad)
				ItemPad->setCanMove(ver);
		}

	}
	break;
	default:
		break;
	}
}

void KgameWorld::setchatCurChannel(char* name)
{
	if (!name) return;
	/*
	Channel0=CH_NEARBY
	Channel1=CH_TEAM
	Channel2=CH_WORLD
	Channel3=CH_FACTION
	Channel4=CH_TONG
	Channel5=CH_SYSTEM
	Channel6=CH_CITY
	Channel7=CH_MSGR
	Channel8=CH_MAIMAI
	;Channel8=CH_CHATROOM
	Channel9=CH_ATTACK
	Channel10=CH_DEFEND
	;Channel11=CH_JABBER
	Channel11=CH_SONG
	Channel12=CH_JIN
	;Channel14=CH_CUSTOM
	DefaultChannel=CH_SYSTEM
	*/
	m_nCurChannel = GetChannelIndex(name);

	if (ChannelSpr)
	{//开始变更纹理
		CCTexture2D* bgCur = NULL;
		CCSprite* btn_normal_sprite = NULL;
		CCSprite* btn_select_sprite = NULL;
		char nSprName[128] = { 0 };
		int m_nWidth, m_nHeight, nFrams;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo, sizeof(nSprInfo));
		if (strstr(name, "CH_NEARBY"))
		{//附近
			t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\主界面按钮-附近频道选择.spr");
		}
		else if (strstr(name, "CH_TEAM"))
		{//队伍
			t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\主界面按钮-队伍频道选择.spr");
		}
		else if (strstr(name, "CH_WORLD"))
		{//世界
			t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\主界面按钮-世界频道选择.spr");
		}
		else if (strstr(name, "CH_CITY"))
		{//城市
			t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\主界面按钮-城市频道选择.spr");
		}
		else if (strstr(name, "CH_TONG"))
		{//
			t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\帮会聊天频道选择.spr");
		}
		else if (strstr(name, "CH_FACTION"))
		{//
			t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\主界面按钮-门派频道选择.spr");
		}
		else if (strstr(name, "CH_JABBER"))
		{
			t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\聊天频道选择按键.spr");
		}
		g_StrLower(nSprName);
		bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (!bgCur) return;
		btn_normal_sprite = CCSprite::createWithTexture(bgCur);
		ChannelSpr->setNormalImage(btn_normal_sprite);
		bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (!bgCur) return;
		btn_select_sprite = CCSprite::createWithTexture(bgCur);
		ChannelSpr->setSelectedImage(btn_select_sprite);
	}
}

void KgameWorld::setchatDelegate(bool isYes)
{
	if (chatLayer)
	{
		CCNode* nTempNode = (CCNode*)chatLayer;
		chatLayer->_removeDelegate(isYes);
	}
}

void KgameWorld::openMaxMap()
{
	maxmapCallBackFunc(NULL);
}

void KgameWorld::closeMaxMap()
{
	KuiMaxMap* cur_ = (KuiMaxMap*)this->getChildByTag(OBJ_NODE_MAXMAP);
	if (cur_)
		cur_->buttonCallBackFunc(NULL);
}

void KgameWorld::maxmapCallBackFunc(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (m_maxMapPadIsOpen)
	{
		/*KuiMaxMap *cur_ = (KuiMaxMap*)this->getChildByTag(OBJ_NODE_MAXMAP);
		if (cur_)
		{
			if (cur_->getFindPathState())
			{
				cur_->setCurPos();
				return;
			}
			if (cur_->getIsHide())
			{
				cur_->setCurPos();
				return;
			}
		}*/
		m_maxMapPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_MAXMAP, true);
		hidechatCallback(NULL);
		//if (sminMapLayer)
		//	((KuiMinMap*)sminMapLayer)->setMaxNode(NULL);
		return;
	}

	hidechatCallback(NULL);
	//???????????
	CCLayer* maxmapLayer = KuiMaxMap::create("", this, callfuncN_selector(KgameWorld::closeMaxMapPadFunc));
	this->addChild(maxmapLayer, ORDER_UI_DIALOD, OBJ_NODE_MAXMAP);

	//	if (sminMapLayer)
	//	( (KuiMinMap*) sminMapLayer)->setMaxNode(this->getChildByTag(OBJ_NODE_MAXMAP));

	m_maxMapPadIsOpen = true;
}

void KgameWorld::closeMaxMapPadFunc(CCNode* pNode)
{
	m_maxMapPadIsOpen = false;
	//if (sminMapLayer)
	//	((KuiMinMap*)sminMapLayer)->setMaxNode(NULL);
	hidechatCallback(NULL);

    //KONIS -- reenable the layer that has been disabled when open map
    if (pcontrolMenu)
        pcontrolMenu->setTouchEnabled(true);

    if (sortskillMenu)
        sortskillMenu->setTouchEnabled(true);

    if (KskillMenu)
        KskillMenu->setTouchEnabled(true);
}

void KgameWorld::hideListBoxMenu(CCObject *pSender) 
{
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	
	if (LayerChatBoxMenu)
	{
        CCNode *nTempNode = (CCNode *) LayerChatBoxMenu;
        if (nTempNode->isVisible()) 
            nTempNode->setVisible(false);
		else 
            nTempNode->setVisible(true);
	}
	else
	{
		LayerChatBoxMenu = KuiChatList::Chat_ListBoxMenu(this,callfuncN_selector(KgameWorld::closeChatlistPad));
		LayerChatBoxMenu->setPosition(ccp(chatLayer->getPositionX(), chatLayer->getPositionY() + 50));
		ParentNode_chat->addChild(LayerChatBoxMenu, ORDER_UI_DIALOD, CHAT_NODE_CHATLIST);
	}
} 

void KgameWorld::hidechatCallback(CCObject* pSender)
{

	if (__ui_model == UI_MODEL_CHUANQI) return;

	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	//return;

	if (chatLayer)
	{
		//static_cast<CCNode*>chatLayer->
		CCNode* nTempNode = (CCNode*)chatLayer;
		if (nTempNode->isVisible())
		{//影藏
			chatLayer->_removeDelegate(false);
			nTempNode->setVisible(false);

			if (pTopControlMenu && pcontrolMenu)
			{

				pTopControlMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, origin.y + 55));
				pcontrolMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, pTopControlMenu->getPosition().y + 40));

				pTopControlMenu->setVisible(true);
				pcontrolMenu->setVisible(true);

				pTopControlMenu->setTouchEnabled(true);
				pcontrolMenu->setTouchEnabled(true);
			}

		}
		else
		{//显示
			chatLayer->_removeDelegate(true);
			nTempNode->setVisible(true);

			if (pTopControlMenu && pcontrolMenu)
			{
				pTopControlMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, -150));
				pcontrolMenu->setPosition(ccp(origin.x + visibleSize.width / 2 - 72, pTopControlMenu->getPosition().y + 40));

				pTopControlMenu->setVisible(false);
				pcontrolMenu->setVisible(false);

				pTopControlMenu->setTouchEnabled(false);
				pcontrolMenu->setTouchEnabled(false);
			}
		}
	}
	else
	{
		chatLayer = KuiChatList::create(Size(284, 50), this, callfuncN_selector(KgameWorld::closeChatlistPad));
		ParentNode_chat->addChild(chatLayer, ORDER_UI_DIALOD, CHAT_NODE_CHATLIST);
		if (chatLayer)
			chatLayer->_setPlayerFun((Kuiplayerfun*)sfunLayer);
	}
}

void KgameWorld::pickCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan == 1)
	{
		ccMessageBox_new("Ban khong the nhat do khi dang bay ban!");
		return;
	}

	if (g_pCoreShell)
		g_pCoreShell->clientPickItem();
}

//??/??
void KgameWorld::mianRunCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, PA_RUN, 0);
}
//????/???
void KgameWorld::mianSitCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, PA_SIT, 0);
}
//??????
void KgameWorld::mianHorseCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, PA_RIDE, 0);

	;

	//char nSprPath[128];
	//char nSprFilePathKey[64]={0};
	//t_sprintf(nSprPath,SPR_PATH_HORSE); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	//g_StrLower(nSprPath);
	//DWORD nFielpahtdwid = g_FileName2Id(nSprPath);//???????????????? ????????????

	//CCMenuItemImage * nCurMenu= (CCMenuItemImage *)pSender;

	//if  (nCurMenu)
	//{
	//	switch(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse)
	//	{
	//	case 0://???
	//		{
	//			t_sprintf(nSprFilePathKey,"%u-%d",nFielpahtdwid,0); 
	//			CCTexture2D *pTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePathKey);
	//			if (pTexture)
	//			{
	//				CCSpriteFrame * nTempFrame=CCSpriteFrame::createWithTexture(pTexture);
	//				nCurMenu->setNormalSpriteFrame(nTempFrame);
	//				nCurMenu->setSelectedSpriteFrame(nTempFrame);
	//			}
	//		}
	//		break;
	//	case 1:
	//		{
	//			t_sprintf(nSprFilePathKey,"%u-%d",nFielpahtdwid,1); 
	//			CCTexture2D *pTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePathKey);
	//			if (pTexture)
	//			{
	//				CCSpriteFrame * nTempFrame=CCSpriteFrame::createWithTexture(pTexture);
	//				nCurMenu->setNormalSpriteFrame(nTempFrame);
	//				nCurMenu->setSelectedSpriteFrame(nTempFrame);
	//			}
	//		}
	//		break;
	//	default:
	//		break;
	//	}
	//}
}


//?????????????????????????
bool KgameWorld::ProcessSwitchGameSvrMsg(void* pMsgData)
{
	tagNotifyPlayerExchange* pInfo = (tagNotifyPlayerExchange*)pMsgData;

	if (pInfo == NULL || pInfo->cProtocol != s2c_notifyplayerexchange)
		return false;

	DWORD dwIp = pInfo->nIPAddr;
	int nPort = pInfo->nPort;
	GUID guid;
	guid = pInfo->guid;

	char str[128] = { 0 };

	if (dwIp && nPort)
	{
		if (NULL == g_pClient)
		{
			const size_t bufferSize = 1024;   //Scoket???????????С ????????(m_bufferSize > 0) ? m_bufferSize : (1024*64);
			const size_t bufferSize_Cache = 1024 * 512; //???????? ???? ?????????С
			const size_t maxFreeBuffers = 2;        //Scoket?????????? 2
			const size_t maxFreeBuffers_Cache = 2;        //???? ???????? ?????????? 2
			g_pClient = new CGameClient(maxFreeBuffers, maxFreeBuffers_Cache, bufferSize_Cache, bufferSize, 1); //2,2   8
		}

		if (g_pClient)
		{
			setIsPaint(false);
			m_bIsGameSevConnecting = false;
			g_pClient->Shutdown();
			//g_pClient->setBufferEmpty();
			m_bIsPlayerInGame = false;

			nPlaceId = -1;
			nNativePlaceId = -1;

			//g_SubWorldSet.Close();
			g_ScenePlace.ClosePlace();
			//???????
			/*CCTextureCache::sharedTextureCache()->removeUnusedTextures();
			CCAnimationCache::sharedAnimationCache()->removeAllAnimation();
			CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();*/

			const unsigned char* pIpAddress = (const unsigned char*)&dwIp;//(pInfo->nIPAddr);
			char Address[128] = { 0 }; //IP???
			t_sprintf(Address, "%d.%d.%d.%d", pIpAddress[0], pIpAddress[1], pIpAddress[2], pIpAddress[3]);
			if (g_pClient->FsGameServerConnectTo(Address, nPort))
				//g_pClient->FsGameServerConnectTo(Address,nPort);
			{
				//g_pClient->Startup();
				g_pClient->setSocketStates(true);            //???????????
				tagLogicLogin ll;
				ll.cProtocol = (BYTE)c2s__loginfs_kfjghtueodnchsf; //??GS????????????	  ???????????????
				GUID* pGuid = &guid;//????????Ψ?????
				memcpy(&ll.guid, pGuid, sizeof(GUID));
				//ll.model = 1; //???????????
				if (!g_pClient->SendPackToServer(&ll, sizeof(tagLogicLogin)))
				{
					//	ccMessageBox_new("连接服务器失败.............", "提示:");
					t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());
					ccMessageBox_new(str);
					return false;
				}
				setIsPaint(true);
				m_bIsGameSevConnecting = true;	             //?????????????
				setUpChatChannel();
			}
			else
			{
				//ccMessageBox_new("连接服务器失败....", Address);
				t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());
				ccMessageBox_new(str, Address);
				return false;
			}

		}
		return true;
	}
	else
	{
		ccMessageBox_new("Map này chưa mở vui lòng quay lại sau!", "");
	}

	//g_bDisconnect = true;
	//g_NetConnectAgent.TobeDisconnect();
	return false;
}

void KgameWorld::update(float delta)
{
	if (!nisgetinfo)
	{
		_quitGame();
		return;
	}

	/*if (g_GameWorld)
	{
		if (g_pCoreShell)
		{
			if (nLoopCount > 2000000)
			{
				nLoopCount = 0;
				timerStart.Passed(1);
			}
			if (nLoopCount * 1000 <= timerStart.GetElapse() * 18)
			{
				g_pCoreShell->Breathe();
				++nLoopCount;
			}


			if (nLoopCount * 1000 > timerStart.GetElapse() * 18)
			{
#ifdef WIN32
				Sleep(1);
#else
				sleep(0.001);
#endif
			}
			else if ((nLoopCount >> 3))
			{
#ifdef WIN32
				Sleep(1);
#else
				sleep(0.001);
#endif
			}
		}
	}

*/

	size_t nSize = 0;
	const char* pBuffer = NULL;
	char str[128] = { 0 };

	if (/*m_bIsGameSevConnecting && */g_pClient)
	{
		nSize = 0;
		pBuffer = NULL;
		while (true)
		{
			if (!g_pClient)
				break;
			nSize = 0;
			pBuffer = NULL;

			pBuffer = (const char*)g_pClient->GetPackFromServer(nSize);

			if (!(pBuffer && nSize))
				break;

			PROTOCOL_MSG_TYPE* pMsg = (PROTOCOL_MSG_TYPE*)pBuffer; //?????

			while (pMsg < (PROTOCOL_MSG_TYPE*)(pBuffer + nSize))
			{
				PROTOCOL_MSG_TYPE Msg = *pMsg;
				if (Msg == s2c_notifyplayerexchange)
				{
					ProcessSwitchGameSvrMsg(pMsg);
					break;
				}
				else if (g_pCoreShell && m_bIsGameSevConnecting)
				{
					if (Msg <= s2c_clientbegin || Msg >= s2c_end || g_pCoreShell->GetProtocolSize(Msg) == 0)
						break;
					//#ifndef WIN32
					//#endif
					g_pCoreShell->NetMsgCallbackFunc(pMsg);

					if (g_pCoreShell->GetProtocolSize(Msg) > 0)
						pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + g_pCoreShell->GetProtocolSize(Msg));
					else
						pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + PROTOCOL_MSG_SIZE + (*(unsigned short*)(((char*)pMsg) + PROTOCOL_MSG_SIZE)));

				}
			}
		}
	}	//end 

	if (!g_pClient) {
		return;
	}


	if (g_ScenePlace.blackLoop >= RECONTNET_TIME)
	{//黑屏 大于 10秒 就判定 掉线
		g_ScenePlace.blackLoop = 0;
		_clientOperation = false;
		_openAutoPlyer = CHAT_SYNSERVER_TIME * 2;
		//	ccMessageBox_new("您掉线了,正在为您重连.....", "warning", true, 2);
		t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_DISCONNECTING"].c_str()).c_str());
		ccMessageBox_new(str, "warning", true, 2);
	}

	if (g_GameWorld && m_bIsPlayerInGame)
	{

		m_NpcIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

		if (m_NpcIndex > 0 && m_NpcIndex < MAX_NPC)
		{
			//if (g_pCoreShell)
			//	g_pCoreShell->Activate_Ai(m_NpcIndex);

			if (joystick)
				joystick->setRoleIndex(m_NpcIndex);

			if (KskillMenu)
				KskillMenu->setRoleIndex(m_NpcIndex);

			if (nTopControlNode)
				((KuiTopControl*)nTopControlNode)->setNpcIndex(m_NpcIndex);

			if (nSkillStateControlNode)
				((KuiStateSkillControl*)nSkillStateControlNode)->setNpcIndex(m_NpcIndex);
			//if (!pRoleNameLabel->getString())
			char msg[64], tempName[64];
			/*t_sprintf(tempName,Npc[m_NpcIndex].Name);*/
			t_sprintf(m_szSelfName, "%s", Npc[m_NpcIndex].Name);

			/*t_sprintf(msg,"%s %d%s",UTEXT(tempName,1).c_str(),Npc[m_NpcIndex].m_Level,UTEXT("??",1).c_str());
			if  (pRoleNameLabel)
			pRoleNameLabel->setString(msg);*/
			float nTempScalX = 0.0;
			CCSprite* nTempSprite = NULL;
			float nCurLife = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLife;
			float nCurMaxLife = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLifeMax;
			float nCurmana = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentMana;
			float nCurMaxmana = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentManaMax;
			float nCurExp = Player[CLIENT_PLAYER_INDEX].m_nExp;
			float nCurMaxExp = Player[CLIENT_PLAYER_INDEX].m_nNextLevelExp;

			float nCurTiLi = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentStamina;
			float nCurMaxTiLi = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentStaminaMax;
			char nkey[32];

			int nTempNpcIndex = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx;

			if (plifeLabel)
			{
				if (nTempNpcIndex > 0 && nTempNpcIndex < MAX_NPC)
					t_sprintf(nkey, "%d", Npc[nTempNpcIndex].m_CurrentLife);
				else
					t_sprintf(nkey, "%s", "null");

				plifeLabel->setString(nkey);
			}

			if (_npcTimeLabel)
			{
				int nTempTime = 0;

				if (nTempNpcIndex > 0 && nTempNpcIndex < MAX_NPC)//怪物
					nTempTime = Npc[nTempNpcIndex].m_GameliveTime;
				else//显示自己 
					nTempTime = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_GameliveTime;

				if (nTempTime > 0)
				{
					if (!_npcTimeLabel->isVisible())
						_npcTimeLabel->setVisible(true);

					int nHour = 0, nMin = 0, nSec = 0;
					nHour = nTempTime / 3600;
					nMin = (nTempTime - nHour * 3600) / 60;//剩余的秒大于60秒，就计算分
					if (nMin > 0)
						nSec = (nTempTime - nHour * 3600 - nMin * 60);  //秒
					else
						nSec = nTempTime - nHour * 3600;
					t_sprintf(nkey, "%02d:%02d:%02d", nHour, nMin, nSec);
				}
				else
				{
					t_sprintf(nkey, "%s", "00:00:00");
					if (_npcTimeLabel->isVisible())
						_npcTimeLabel->setVisible(false);
				}

				_npcTimeLabel->setString(nkey);
			}

			/*if (pmanaLabel)
			{
			t_sprintf(nkey,"%d/%d",Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentMana,Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentManaMax);
			pmanaLabel->setString(nkey);
			}*/

			if (__ui_model == UI_MODEL_CHUANQI)//传奇ui模式
			{
				nTempScalX = nCurLife / nCurMaxLife;
				if (nTempScalX > 1)
					nTempScalX = 1;
				if (nTempScalX < 0)
					nTempScalX = 0;

				/*float res = _percent / 100.0f;
				Rect rect = _barRenderer->getTextureRect();
				rect.size.width = _barRendererTextureSize.width * res;
				_barRenderer->setTextureRect(rect, _barRenderer->isTextureRectRotated(), rect.size);*/


				if (m_xuetiao)
				{
					//m_xuetiao->setPercent(100.0f*nTempScalX);
					Rect rect = m_xuetiao->getTextureRect();
					rect.size.width = _bakLifeTextureSize_a.width * nTempScalX;
					m_xuetiao->setTextureRect(rect, m_xuetiao->isTextureRectRotated(), rect.size);

					/*Rect rect_top = m_xuetiao_top->getTextureRect();
					rect_top.size.width = _bakLifeTextureSize_top.width * nTempScalX;
					m_xuetiao_top->setTextureRect(rect_top, m_xuetiao_top->isTextureRectRotated(), rect_top.size);*/
					//float nOffsetX = 1;// _bakLifeTextureSize_a.width / _bakLifeTextureSize_top.width;

					//if (nCurLife <= 20 || nTempScalX >= 1 || nTempScalX <= 0)
					//	m_xuetiao_top->setVisible(false);
					//else
					//{
					//	if (!m_xuetiao_top->isVisible())
					//		m_xuetiao_top->setVisible(true);
					//}

					//float offsetY = 0, offScalx=0;
					//if (nTempScalX <= 1 && nTempScalX >= 0.5)
					//{
					//	offScalx = (1.0f - nTempScalX/nOffsetX)*2;
					//	m_xuetiao_top->setScale(offScalx);//0--1			
					//}
					//else
					//{
					//	offScalx = (nTempScalX/nOffsetX) * 2;
					//	m_xuetiao_top->setScale(offScalx);
					//}

					//offsetY = _bakLifeTextureSize_top.width*(1 - offScalx);//缩短的长度
					//m_xuetiao_top->setPosition(ccp(rect.size.width+2, _bakLifeTextureSize_a.height- offsetY+2));
				}



				nTempScalX = nCurmana / nCurMaxmana;

				if (nTempScalX > 1)
					nTempScalX = 1;
				if (nTempScalX < 0)
					nTempScalX = 0;

				if (m_lantiao)
				{
					//m_lantiao->setPercent(100.0f*nTempScalX);
					Rect rect = m_lantiao->getTextureRect();
					rect.size.width = _bakLanTextureSize_a.width * nTempScalX;
					m_lantiao->setTextureRect(rect, m_lantiao->isTextureRectRotated(), rect.size);

					//float nOffsetX = 1;// _bakLanTextureSize_a.width / _bakLanTextureSize_top.width;

					//if (nCurLife <= 20 || nTempScalX >= 1 || nTempScalX <= 0)
					//	m_lantiao_top->setVisible(false);
					//else
					//{
					//	if (!m_lantiao_top->isVisible())
					//		m_lantiao_top->setVisible(true);
					//}

					//float offsetY = 0, offScalx = 0;
					//if (nTempScalX <= 1 && nTempScalX >= 0.5)
					//{
					//	offScalx = (1.0f - nTempScalX / nOffsetX) * 2;
					//	m_lantiao_top->setScale(offScalx);//0--1			
					//}
					//else
					//{
					//	offScalx = (nTempScalX / nOffsetX) * 2;
					//	m_lantiao_top->setScale(offScalx);
					//}

					//offsetY = _bakLanTextureSize_top.width*(1 - offScalx);//缩短的长度
					//m_lantiao_top->setPosition(ccp(rect.size.width + 2, _bakLanTextureSize_a.height-3 /*+offsetY + 2*/));
				}

			}



			if (nTopControlNode)
			{
				((KuiTopControl*)nTopControlNode)->upRoleInfo(nCurLife, nCurMaxLife, 0);
				((KuiTopControl*)nTopControlNode)->upRoleInfo(nCurmana, nCurMaxmana, 1);
				((KuiTopControl*)nTopControlNode)->upRoleInfo(nCurTiLi, nCurMaxTiLi, 2);
				((KuiTopControl*)nTopControlNode)->upRoleInfo(nCurExp, nCurMaxExp, 3);
				((KuiTopControl*)nTopControlNode)->upRoleInfo(Npc[m_NpcIndex].m_Level, 0, 4);
				((KuiTopControl*)nTopControlNode)->upRoleInfo(Player[CLIENT_PLAYER_INDEX].m_nWorldStat, 0, 5);
			}

			nTempSprite = (CCSprite*)ParentNode_rolestate->getChildByTag(ROLESTATE_NODE_BGSPR);
			if (nTempSprite)
			{
				CCSprite* nTempSprite_1 = (CCSprite*)nTempSprite->getChildByTag(ROLESTATE_NODE_LIFE);
				if (nTempSprite_1)
				{
					if (nTempNpcIndex > 0 && nTempNpcIndex < MAX_NPC)
					{
						nCurLife = Npc[nTempNpcIndex].m_CurrentLife;
						nCurMaxLife = Npc[nTempNpcIndex].m_CurrentLifeMax;
						nTempScalX = nCurLife / nCurMaxLife;
						if (nTempScalX > 1)
							nTempScalX = 1;
						if (nTempScalX < 0)
							nTempScalX = 0;
						nTempSprite_1->setColor(Color3B::WHITE);

						if (nHeadNode)
							nHeadNode->setColor(Color3B::WHITE);
						//(nTempSprite_1->getTexture())->changeShaderProgram(kCCShader_PositionTexture);
					}
					else
					{
						//(nTempSprite_1->getTexture())->changeShaderProgram(kCCShader_PositionTexture_uColor_black);
						nTempSprite_1->setColor(ccc3(140, 140, 140));
						if (nHeadNode)
							nHeadNode->setColor(ccc3(140, 140, 140));

						nTempScalX = 1;
					}


					nTempSprite_1->setScaleX(nTempScalX);
				}
			}

			/*nTempSprite = (CCSprite *)ParentNode_rolestate->getChildByTag(ROLESTATE_NODE_BGSPR);
			if (nTempSprite)
			{
			CCSprite *nTempSprite_1 =(CCSprite *)nTempSprite->getChildByTag(ROLESTATE_NODE_LAN);
			if (nTempSprite_1)
			{
			nTempScalX = nCurmana/nCurMaxmana;
			nTempSprite_1->setScaleX(nTempScalX);
			}
			}*/
			if (__ui_model == UI_MODEL_NOR)//传奇ui模式
			{
				nTempSprite = (CCSprite*)ParentNode_chat->getChildByTag(CHAT_NODE_TILI);
				if (nTempSprite)
				{
					bool isFu = false;
					if (nCurExp < 0)
					{
						isFu = true;
						nCurExp = -nCurExp;
					}

					nTempScalX = nCurExp / nCurMaxExp;

					if (nTempScalX > 1)
						nTempScalX = 1;
					nTempSprite->setScaleX(nTempScalX);

					if (isFu)
						nTempSprite->setColor(Color3B::MAGENTA);
					else
						nTempSprite->setColor(Color3B::WHITE);

					/*if (pExpLabel)
					{
					char nTempStr[64];
					t_sprintf(nTempStr,"%d/%d %d%s",(int)nCurExp,(int)nCurMaxExp,100*nTempScalX,"%%");
					pExpLabel->setString(nTempStr);
					}*/
				}
			}
			//if (Npc[m_NpcIndex].m_SubWorldIndex>=0 && Npc[m_NpcIndex].m_RegionIndex>=0)
			//  g_ScenePlace.Paint();
		}

		if (sminMapLayer)
		{
			g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapidx, nPosX, nPosY, nMapKind);
			char nPoinInfo[32];
			t_sprintf(nPoinInfo, "%d/%d", nPosX / 8, nPosY / 8);
			sminMapLayer->setMapNameAndPoint(nMapName, nPoinInfo);
			//sminMapLayer->upDataMap(nPosX*32,nPosY*64,nMapidx);
		}

	}


	if (!sfunLayer) return;
	int nUseMana = 0, nUseMoney = 0, nUseLevel = 0;
	int nItemDwIdx = 0, nMoney = 10, nLevel = 10, nMana = 100, nFullMana = 100, nForBitChat = 0;
	//UpdateXXXNumber(nMana, nFullMana);
	if (g_pCoreShell)
	{
		KUiPlayerRuntimeInfo	Info;
		memset(&Info, 0, sizeof(KUiPlayerRuntimeInfo));
		g_pCoreShell->GetGameData(GDI_PLAYER_RT_INFO, (long)&Info, 0);
		nMana = max(Info.nMana, 0);
		nFullMana = max(Info.nManaFull, 0);

		//UpdateRuntimeAttribute(nMoney, nLevel,nForBitChat);
		KUiPlayerAttribute	_Info;
		memset(&_Info, 0, sizeof(KUiPlayerAttribute));
		g_pCoreShell->GetGameData(GDI_PLAYER_RT_ATTRIBUTE, (unsigned long)&_Info, 0);
		nMoney = _Info.nMoney;
		nLevel = _Info.nLevel;
		nForBitChat = _Info.nForBitChat;
	}
	DWORD dwID;
	int nLen;
	BYTE cost;
	char* Buffer;
	while (((Kuiplayerfun*)sfunLayer)->GetChannelData(dwID, cost, Buffer, nLen, nItemDwIdx))  //???????
	{
		int nRet = IsHasCost(cost, nMoney, nLevel, nMana, nFullMana, nUseMoney, nUseLevel, nUseMana);
		bool bSend = !nRet;
		char szSystem[256] = { 0 };
		szSystem[0] = 0;
		if (!bSend)
		{
			if (nRet == 2 && nUseLevel > 0)
				//	t_sprintf(szSystem, "%s%d%s", "您的等级不足",nUseLevel,"级,无法使用千里传音发送消息。");
				t_sprintf(szSystem, "%s", translate(strCoreInfo["CHAT_ERROR_REQUIRE_LEVEL"].c_str()).c_str(), nUseLevel);

			if (nRet == 1 && nUseMoney > 0)
				//	t_sprintf(szSystem, "%s%d%s", "您的银两不足",nUseMoney,"两,无法使用千里传音发送消息。");
				t_sprintf(szSystem, "%s", translate(strCoreInfo["CHAT_ERROR_REQUIRE_MONEY"].c_str()).c_str(), nUseMoney);

			if (nRet == 3 && nUseMana > 0)
				//t_sprintf(szSystem, "%s%d%s","您的内力不足", nUseMana,"点,无法使用千里传音发送消息。");
				t_sprintf(szSystem, "%s", translate(strCoreInfo["CHAT_ERROR_REQUIRE_MANA"].c_str()).c_str(), nUseMana);
		}
		else
		{
			if (nUseMoney > 0)
				//	t_sprintf(szSystem, "%s%d%s", "您使用千里传音,花费银两",nUseMoney,"两。");
				t_sprintf(szSystem, "%s", translate(strCoreInfo["CHAT_REQUIRE_MONEY"].c_str()).c_str(), nUseMoney);
			if (nUseMana > 0)
				//	t_sprintf(szSystem, "%s%d%s","您使用千里传音,消耗内力", nUseMana,"点。");
				t_sprintf(szSystem, translate(strCoreInfo["CHAT_REQUIRE_MANA"].c_str()).c_str(), nUseMana); //fix by tuanln
		}

        
		if (bSend)
			OnDirectSendChannelMessage(dwID, cost, Buffer, nLen, nItemDwIdx);

		((Kuiplayerfun*)sfunLayer)->PopChannelData(dwID);

		if (szSystem[0])
		{
			if (chatLayer)
				//chatLayer->addmsg("提示:", szSystem);
				chatLayer->addmsg((char*)strCoreInfo["MESSAGE_SYSTEM_TONGZHI_HEAD"].c_str(), szSystem);
		}
	}
	//开始技能遮层的循环 CD层
	for (int s = 0; s < MAX_FUZHUSKILL_COUNT; s++)
	{
		if (auxiliaryskill[s].m_skillidx > 0 && auxiliaryskill[s]._nextUseTime > 0 && auxiliaryskill[s].timeLoopLayer)
		{
			int n = auxiliaryskill[s]._nextUseTime - SubWorld[0].m_dwCurrentTime;
			if (n > 0)
				auxiliaryskill[s].timeLoopLayer->setScaleY(n * auxiliaryskill[s].nPer); //递减
			else
			{
				auxiliaryskill[s].timeLoopLayer->setScaleY(0); //递减
				auxiliaryskill[s]._nextUseTime = 0;
			}
		}//end if
	}//end for 

}

void KgameWorld::setSkillNextUseTime(unsigned int ntime, int skillIDx)
{
	for (int s = 0; s < MAX_FUZHUSKILL_COUNT; s++)
	{
		if (auxiliaryskill[s].m_skillidx > 0 && auxiliaryskill[s].m_skillidx == skillIDx)
		{
			auxiliaryskill[s]._nextUseTime = ntime;

			ISkill* pSkill = g_SkillManager.GetSkill(auxiliaryskill[s].m_skillidx, 1);
			int loopTimel = 0;
			if (pSkill)
			{
				if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_HorseType)
					loopTimel = pSkill->GetHorsePerCast();
				else
					loopTimel = pSkill->GetDelayPerCast();
			}
			auxiliaryskill[s].nPer = 1.0 / loopTimel;

			break;
		}//end if 
	}//end for
}


void KgameWorld::draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags)
{

	if (!g_GameWorld || !g_pClient /*|| !m_bIsPlayerInGame*/)
		return;


	//size_t nSize = 0;
	//const char* pBuffer = NULL;

	//if (g_pClient)
	//{
	//	nSize = 0;
	//	pBuffer = NULL;
	//	while (true)
	//	{
	//		if (!g_pClient)
	//			break;
	//		nSize = 0;
	//		pBuffer = NULL;

	//		pBuffer = (const char*)g_pClient->GetPackFromServer(nSize);

	//		if (!(pBuffer && nSize))
	//			break;

	//		PROTOCOL_MSG_TYPE*	pMsg = (PROTOCOL_MSG_TYPE*)pBuffer;

	//		while (pMsg < (PROTOCOL_MSG_TYPE*)(pBuffer + nSize))
	//		{
	//			PROTOCOL_MSG_TYPE Msg = *pMsg;
	//			if (Msg == s2c_notifyplayerexchange)
	//			{
	//				ProcessSwitchGameSvrMsg(pMsg);
	//				break;
	//			}
	//			else if (g_pCoreShell && m_bIsGameSevConnecting)
	//			{
	//				if (Msg <= s2c_clientbegin || Msg >= s2c_end || g_pCoreShell->GetProtocolSize(Msg) == 0)
	//					break;

	//				g_pCoreShell->NetMsgCallbackFunc(pMsg);

	//				if (g_pCoreShell->GetProtocolSize(Msg) > 0)
	//					pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + g_pCoreShell->GetProtocolSize(Msg));
	//				else
	//					pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + PROTOCOL_MSG_SIZE + (*(unsigned short*)(((char*)pMsg) + PROTOCOL_MSG_SIZE)));

	//			}
	//		}
	//	}
	//}	//end 



	if (g_GameWorld)
	{
		if (g_pCoreShell)
		{
			if (nLoopCount > 2000000)
			{
				nLoopCount = 0;
				timerStart.Passed(1);
			}
			if (nLoopCount * 1000 <= timerStart.GetElapse() * 18)
			{
				g_pCoreShell->Breathe();
				++nLoopCount;
			}

			if (nLoopCount * 1000 > timerStart.GetElapse() * 18)
			{
#ifdef WIN32
				Sleep(1);
#else
				sleep(0.001);
#endif
			}
			else if ((nLoopCount >> 3))
			{
#ifdef WIN32
				Sleep(1);
#else
				sleep(0.001);
#endif
			}
		}
	}

	////???????????
	//if (!g_ScenePlace.getIsPaint())
	//{//
	//	pNetStateLabel->setVisible(true);
	//	// 0--500 500-2000 2000>
	//	t_sprintf(_strPing,"???????:%u %d",g_SubWorldSet.GetPing(),g_pClient->getSocketStates());
	//	pNetStateLabel->setString(UTEXT(_strPing,1).c_str());
	//}
	//else
	//{
	//	t_sprintf(_strPing,"ping:%u %d",g_SubWorldSet.GetPing(),g_pClient->getSocketStates());
	//	pNetStateLabel->setString(_strPing);
	//}

	//if (g_GameWorld && m_bIsPlayerInGame)
	//{
	//	if (!g_pClient->getSocketStates())
	//	{//???????????
	//		if (m_recontnetTime>0)
	//			m_recontnetTime--;

	//		if (m_recontnetTime<=0)
	//		{
	//			m_recontnetTime=RECONTNET_TIME;
	//			ccMessageBox_new("????????,???????????.....","warning",true);
	//		}
	//	}
	//	else
	//		m_recontnetTime=RECONTNET_TIME;


	//	m_NpcIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
	//	if (m_NpcIndex>0 && m_NpcIndex<MAX_NPC)
	//	{//????????????????
	//		
	//		if  (joystick)
	//			joystick->setRoleIndex(m_NpcIndex);

	//		if  (KskillMenu)
	//			 KskillMenu->setRoleIndex(m_NpcIndex);
	//		//if (!pRoleNameLabel->getString())
	//		char msg[64],tempName[64];
	//		t_sprintf(tempName,Npc[m_NpcIndex].Name);
	//		t_sprintf(m_szSelfName,Npc[m_NpcIndex].Name);
	//		
	//		t_sprintf(msg,"%s %d%s",UTEXT(tempName,1).c_str(),Npc[m_NpcIndex].m_Level,UTEXT("??",1).c_str());
	//		pRoleNameLabel->setString(msg);
	//		float nTempScalX =0.0;
	//		CCSprite *nTempSprite = NULL;
	//		float nCurLife    = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLife;
	//		float nCurMaxLife = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLifeMax; 
	//		float nCurmana    = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentMana;
	//		float nCurMaxmana = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentManaMax;
	//		float nCurExp     = Player[CLIENT_PLAYER_INDEX].m_nExp;
	//		float nCurMaxExp  = Player[CLIENT_PLAYER_INDEX].m_nNextLevelExp;
	//		char nkey[32];
	//		if (plifeLabel)
	//		{
	//			t_sprintf(nkey,"%d/%d",Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLife,Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLifeMax);
	//			plifeLabel->setString(nkey);
	//		}

	//		if (pmanaLabel)
	//		{
	//			t_sprintf(nkey,"%d/%d",Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentMana,Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentManaMax);
	//			pmanaLabel->setString(nkey);
	//		}

	//		nTempSprite = (CCSprite *)ParentNode_rolestate->getChildByTag(ROLESTATE_NODE_BGSPR);
	//		if (nTempSprite)
	//		{
	//			CCSprite *nTempSprite_1 =(CCSprite *)nTempSprite->getChildByTag(ROLESTATE_NODE_LIFE);
	//			if (nTempSprite_1)
	//			{
	//				nTempScalX =nCurLife/nCurMaxLife;
	//				nTempSprite_1->setScaleX(nTempScalX);
	//			}
	//		}

	//		nTempSprite = (CCSprite *)ParentNode_rolestate->getChildByTag(ROLESTATE_NODE_BGSPR);
	//		if (nTempSprite)
	//		{
	//			CCSprite *nTempSprite_1 =(CCSprite *)nTempSprite->getChildByTag(ROLESTATE_NODE_LAN);
	//			if (nTempSprite_1)
	//			{
	//				nTempScalX = nCurmana/nCurMaxmana;
	//				nTempSprite_1->setScaleX(nTempScalX);
	//			}
	//		}

	//		nTempSprite = (CCSprite *)ParentNode_chat->getChildByTag(CHAT_NODE_TILI);
	//		if (nTempSprite)
	//		{
	//			bool isFu =false;
	//			if (nCurExp<0)
	//			{
	//				isFu = true;
	//				nCurExp=-nCurExp;
	//			}

	//			nTempScalX = nCurExp/nCurMaxExp;

	//			if  (nTempScalX>1)
	//				nTempScalX = 1;
	//			nTempSprite->setScaleX(nTempScalX);

	//			if (isFu)
	//				nTempSprite->setColor(Color3B::MAGENTA);
	//			else
	//				nTempSprite->setColor(Color3B::WHITE);
	//			/*if (pExpLabel)
	//			{
	//				char nTempStr[64];
	//				t_sprintf(nTempStr,"%d/%d %d%s",(int)nCurExp,(int)nCurMaxExp,100*nTempScalX,"%%");
	//				pExpLabel->setString(nTempStr);
	//			}*/
	//		}
	//		//if (Npc[m_NpcIndex].m_SubWorldIndex>=0 && Npc[m_NpcIndex].m_RegionIndex>=0)
	//		  //  g_ScenePlace.Paint();
	//	}

	//	if  (sminMapLayer)
	//	{
	//		g_ScenePlace.GetSceneNameAndFocus(nMapName,nMapidx,nPosX,nPosY,nMapKind);
	//		char nPoinInfo[32];
	//		t_sprintf(nPoinInfo,"%d/%d",nPosX/8,nPosY/8);
	//		sminMapLayer->setMapNameAndPoint(nMapName,nPoinInfo);
	//		//sminMapLayer->upDataMap(nPosX*32,nPosY*64,nMapidx);
	//	}

	//}
	BatchLable::GetInstance()->ClearAllSubLable();

	if (lifeBatchNode)
		lifeBatchNode->removeAllChildrenWithCleanup(true);

	//if (sminMapLayer)
	//{
	//	SpriteBatchNode *tempNode = sminMapLayer->getBatchNode();
	//	if (tempNode)
	//		tempNode->removeAllChildrenWithCleanup(true);
	//}

	g_ScenePlace.Paint();
	g_ScenePlace.PaintMap(nMapStartLeft, nMapStartTop);
	g_fp.Activate();

	/*if (ParentNode_npc && ParentNode_npc->getChildrenCount())
	{
	CCObject *temp=NULL;
	CCArray *nodeArray_Npc = ParentNode_npc->getChildren();
	//CCARRAY_FOREACH(nodeArray_Npc,temp)
	CCARRAY_FOREACH_REVERSE(nodeArray_Npc,temp)
	{
	if(temp)
	{
	int nNpcIndex = ((CCNode*)temp)->getTag();
	if  (nNpcIndex>0 && nNpcIndex<MAX_NPC)
	{
	Npc[nNpcIndex].PaintBlood(0);	  //????e?
	Npc[nNpcIndex].PaintOther();
	//Npc[nNpcIndex].Paint();
	}
	}
	}
	}//end ParentNode_npc
	*/

	/*if (ParentNode_miss->getChildrenCount())
	{// ParentNode_miss
	CCObject *temp=NULL;
	CCArray *nodeArray_Miss = ParentNode_miss->getChildren();//?????????μ? ?????????????
	//CCARRAY_FOREACH(nodeArray_Miss,temp)
	CCARRAY_FOREACH_REVERSE(nodeArray_Miss,temp)//????
	{
	if(temp)
	{
	int nMissindex = ((CCNode*)temp)->getTag();
	if  (nMissindex>0 && nMissindex<MAX_MISSLE)
	{
	Missle[nMissindex].Paint();

	}
	}
	}
	}//end ParentNode_miss

	if (ParentNode_obj->getChildrenCount())
	{//end ParentNode_obj
	CCObject *temp=NULL;
	CCArray *nodeArray_Obj = ParentNode_obj->getChildren();//?????????μ? ?????????????
	//CCARRAY_FOREACH(nodeArray_Obj,temp)//????
	CCARRAY_FOREACH_REVERSE(nodeArray_Obj,temp)//????
	{
	if(temp)
	{
	int Objindex = ((CCNode*)temp)->getTag();
	if  (Objindex>0 && Objindex<MAX_OBJECT)
	Object[Objindex].Draw();
	}
	}
	}//end ParentNode_obj
	*/
	//	//????????
	//	if (!sfunLayer) return;
	//	int nUseMana = 0;
	//	int nUseMoney = 0;
	//	int nUseLevel = 0;
	//	int nItemDwIdx=0,nMoney=10,nLevel=10,nMana=100,nFullMana=100;
	//	int nForBitChat=0;
	//	//UpdateXXXNumber(nMana, nFullMana);  //? ?? ?????????
	//if (g_pCoreShell)
	//{
	//	KUiPlayerRuntimeInfo	Info;
	//	memset(&Info, 0, sizeof(KUiPlayerRuntimeInfo));
	//	g_pCoreShell->GetGameData(GDI_PLAYER_RT_INFO, (long)&Info, 0);
	//	nMana     = max(Info.nMana, 0);
	//	nFullMana = max(Info.nManaFull, 0);
	//	
	//	//UpdateRuntimeAttribute(nMoney, nLevel,nForBitChat);//? ????? ???  ????????
	//	KUiPlayerAttribute	_Info;
	//	memset(&_Info, 0, sizeof(KUiPlayerAttribute));
	//	g_pCoreShell->GetGameData(GDI_PLAYER_RT_ATTRIBUTE, (unsigned long)&_Info, 0);
	//	nMoney = _Info.nMoney;  //?????
	//	nLevel = _Info.nLevel;  //???μ??
	//	nForBitChat = _Info.nForBitChat;
	//}
	//	DWORD dwID;
	//	int nLen;
	//	BYTE cost;
	//	char* Buffer;
	//	while(((Kuiplayerfun*)sfunLayer)->GetChannelData(dwID, cost, Buffer, nLen,nItemDwIdx))  //???????
	//	{//???????????
	//		int nRet = IsHasCost(cost, nMoney, nLevel, nMana, nFullMana,nUseMoney, nUseLevel, nUseMana);
	//		bool bSend =!nRet;
	//		char szSystem[256]={0};
	//		szSystem[0] = 0;
	//		if (!bSend)
	//		{ 
	//			if (nRet == 2 && nUseLevel > 0)
	//				t_sprintf(szSystem, "??????????%d??,????????????????????", nUseLevel);
	//
	//			if (nRet == 1 && nUseMoney > 0)
	//				t_sprintf(szSystem, "????????????%d??,????????????????????", nUseMoney);
	//
	//			if (nRet == 3 && nUseMana > 0)
	//				t_sprintf(szSystem, "????????????%d??,????????????????????", nUseMana);
	//		}
	//		else
	//		{ 
	//			if (nUseMoney > 0)
	//				t_sprintf(szSystem, "??????????,????????%d????", nUseMoney);
	//			if (nUseMana > 0)
	//				t_sprintf(szSystem, "??????????,????????%d??", nUseMana);
	//		} 
	//		//??????????
	//		if (bSend)
	//			OnDirectSendChannelMessage(dwID, cost, Buffer, nLen,nItemDwIdx);    ///??????????Э?鵽??????
	//
	//		((Kuiplayerfun*)sfunLayer)->PopChannelData(dwID);                       //?????????????????????????
	//
	//		if (szSystem[0]) //??????????
	//		{	
	//			//int nMsgLength;
	//			//nMsgLength = TEncodeText(szSystem, strlen(szSystem));//????????????
	//			//KUiMsgCentrePad::SystemMessageArrival(szSystem, nMsgLength);
	//			if  (chatLayer)
	//				chatLayer->addmsg("[???]:",szSystem);
	//		}
	//	}

	char szTime[64];
	time_t curtm = ::time(NULL);
	struct tm* ptm = localtime(&curtm);
	GetFormatedTimeString(ptm, szTime);
	if (timeLabel)
		timeLabel->setString(szTime);
}

//0 ???, ???????????????????
//1 ???nUseMoney,?????
//2 ???nUseLevel,???????
//3 ???nUseMana,????????
int KgameWorld::IsHasCost(BYTE cost, int nMoney, int nLevel, int nMana, int nFullMana, int& nUseMoney, int& nUseLevel, int& nUseMana)
{
	if (cost == 0)//???
	{
		nUseMoney = 0;
		nUseLevel = 0;
		nUseMana = 0;
	}
	else if (cost == 1)//10????
	{
		if (nMoney < 10)
		{
			nUseMoney = 10;
			return 1;
		}
		nUseMoney = 10;
		nUseLevel = 0;
		nUseMana = 0;
	}
	else if (cost == 2)//2: <10Lv ? ????? : MaxMana/2/??
	{
		if (nLevel < 10)
		{
			nUseLevel = 10;
			return 2;
		}

		if (nMana < nFullMana / 2)
		{
			nUseMana = nFullMana / 2;
			return 3;
		}
		nUseMoney = 0;
		nUseLevel = 0;
		nUseMana = nFullMana / 2;
	}
	else if (cost == 3)//3: MaxMana/10/??
	{
		if (nMana < nFullMana / 10)
		{
			nUseMana = nFullMana / 10;
			return 3;
		}
		nUseMoney = 0;
		nUseLevel = 0;
		nUseMana = nFullMana / 10;
	}
	else if (cost == 4)//4: <20Lv ? ????? : MaxMana*4/5/??
	{
		if (nLevel < 20)
		{
			nUseLevel = 20;
			return 2;
		}

		if (nMana < nFullMana * 4 / 5)
		{
			nUseMana = nFullMana * 4 / 5;
			return 3;
		}
		nUseMoney = 0;
		nUseLevel = 0;
		nUseMana = nFullMana * 4 / 5;
	}
	else
	{
		nUseMoney = 0;
		nUseLevel = 0;
		nUseMana = 0;
	}
	return 0;
}

void KgameWorld::DrawSpecial_miss(int nMissIndex, int eStatus, int nNpcIndex, unsigned int nNpcDwidx, int nPos, KRUImage* pPrimitives, bool isClear, unsigned int uGenre, int nOrDer, int bSinglePlaneCoord, int m_converType)
{
    CCLOG("DrawSpecial_miss 5597");
	if (!g_GameWorld || !ParentNode_miss_Special || nMissIndex <= 0 || nMissIndex >= MAX_MISSLE)
		return;
	CCNode* nPartCurNode = NULL;
	char nTempKey[32];
	t_sprintf(nTempKey, "special_%d_%d", nMissIndex, nNpcIndex);
	std::string nCurKey = nTempKey;
	if (isClear)
	{
		ParentNode_miss_Special->removeChildByTagKey(nCurKey, true);
		return;
	}

	if (pPrimitives && pPrimitives->szImage[0])
	{
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0;
		CCTexture2D* bgCur = NULL;
		float x = 0, y = 0;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		nPartCurNode = ParentNode_miss_Special->getChildByTagKey(nCurKey);
		bgCur = ccgetTxtData_g(pPrimitives->szImage, pPrimitives->nFrame, pPrimitives->oPosition.nX, pPrimitives->oPosition.nY, pPrimitives->oPosition.nZ, &NewscrX, &NewscrY, pPrimitives->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, m_converType);

		if (!bgCur)
		{
			if (nPartCurNode)
				ParentNode_miss_Special->removeChild(nPartCurNode, true);
			return;
		}

		if (nPartCurNode == NULL)
		{//
			nPartCurNode = CCNode::create();
			if (!nPartCurNode)
				return;

			nPartCurNode->setTagbyKey(nCurKey);
			nPartCurNode->setAnchorPoint(ccp(0, 0));
			int _scrX = pPrimitives->oPosition.nX, _scrY = pPrimitives->oPosition.nY;
			SubWorld[0].GetLocalPositionByMps(_scrX, _scrY, pPrimitives->oPosition.nZ);      //?????????????????????
			nPartCurNode->setPosition(ccp(_scrY, visibleSize.height - _scrY));
			ParentNode_miss_Special->addChild(nPartCurNode, 1);
		}
		int _scrX = pPrimitives->oPosition.nX, _scrY = pPrimitives->oPosition.nY;
		SubWorld[0].GetLocalPositionByMps(_scrX, _scrY, pPrimitives->oPosition.nZ);      //?????????????????????
		nPartCurNode->setPosition(ccp(_scrY, visibleSize.height - _scrY));

		CCRectZero.size = bgCur->getContentSize();
		(nPartCurNode)->getPosition(&x, &y);             //???????
		CCSprite* nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(1));
		if (!nPartSpr)
		{
			nPartSpr = CCSprite::createWithTexture(bgCur);
			nPartSpr->setAnchorPoint(ccp(0, 0));
			nPartCurNode->addChild(nPartSpr, 2, 1);
			NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
			nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
																 //nPartSpr->setZOrder(nOrDer);
			nPartSpr->unscheduleAllCallbacks();
			nPartSpr->setGlobalZOrder(_globalZOrder);
			return;
		}
		nPartSpr->setTexture(bgCur);
		nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);
		NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
		nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
															 //nPartSpr->setZOrder(nOrDer);
		nPartSpr->setGlobalZOrder(_globalZOrder);
	}
}

//ve ky nang
void KgameWorld::DrawPrimitives_miss(int nMissIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, int m_converType)
{
    CCLOG("DrawPrimitives_miss 5669");
	if (!g_GameWorld || !ParentNode_miss || pPrimitives == NULL || nMissIndex <= 0 || nMissIndex >= MAX_MISSLE)
		return;

	CCNode* nPartCurNode = NULL;
	nPartCurNode = ParentNode_miss->getChildByTag(nMissIndex);

	if (nPartCurNode == NULL)
		return;

	if (pPrimitives->szImage[0])
	{
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		CCTexture2D* bgCur = NULL;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		bgCur = ccgetTxtData(pPrimitives->szImage, pPrimitives->nFrame, pPrimitives->oPosition.nX, pPrimitives->oPosition.nY, pPrimitives->oPosition.nZ, &NewscrX, &NewscrY, pPrimitives->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
		if (bgCur)
		{//???????????
			char msg[128] = { 0 };
			float x, y;
			CCRectZero.size = bgCur->getContentSize();
			(nPartCurNode)->getPosition(&x, &y);             //???????
			CCSprite* nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(1));
			if (!nPartSpr)
			{//f
				nPartSpr = CCSprite::createWithTexture(bgCur);
				nPartSpr->setAnchorPoint(ccp(0, 0));
				nPartCurNode->addChild(nPartSpr, 2, 1);
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x + origin.x, NewscrY - y + origin.y));//??????
																						   //nPartSpr->setZOrder(nOrDer);
				nPartSpr->unscheduleAllCallbacks();
				nPartSpr->setGlobalZOrder(_globalZOrder);
				return;
			}
			nPartSpr->setTexture(bgCur);
			nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);
			NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
			nPartSpr->setPosition(ccp(NewscrX - x + origin.x, NewscrY - y + origin.y));//??????
																					   //nPartSpr->setZOrder(nOrDer);
			nPartSpr->setGlobalZOrder(_globalZOrder);
		}
	}
}

void KgameWorld::DrawPrimitives_minmap(int nposX, int nposY, RECT pRc, std::string nJpaPath, int  nbPicMapType)
{
	if (!m_bIsPlayerInGame/* || !ParentNode_minmap */ /*|| m_NpcIndex <= 0 */ || !g_GameWorld)
		return;


	maxMapRc = pRc;
	_nbPicMapType = nbPicMapType;

	char nSprFileKey[64] = { 0 }, mjpgPath[256];
	t_sprintf(mjpgPath, "%s", nJpaPath.c_str());
	DWORD nFielpahtdwid = g_FileName2Id(mjpgPath);
	t_sprintf(nSprFileKey, "%u-%d", nFielpahtdwid, 0);

	if (maxMapPicPath != nJpaPath) //值加载一次就好
	{
		maxMapPicPath = nJpaPath; //大地图显示的 路径
		CCTexture2D* nPicTexture = NULL;
		nPicTexture = _getinidata.getpicPath(mjpgPath, TYPE_CONVER_ALL);  //把纹理加载到内存
	}

	int nMapidx = -1, nRoleMpsX = 0, nRoleMpsY = 0;
	g_ScenePlace.GetSceneFocus(nMapidx, nRoleMpsX, nRoleMpsY);
	if (!sminMapLayer)
	{
		sminMapLayer = KuiMinMap::create(nFielpahtdwid, this, callfuncN_selector(KgameWorld::closeMinMapPadCallback));
		m_minMapPadIsOpen = true;
		this->addChild(sminMapLayer, ORDER_UI_DIALOD, OBJ_NODE_NEW_MINMAP);
		return;
	}

	sminMapLayer->upDataMap(nRoleMpsX, nRoleMpsY, nMapidx, nFielpahtdwid);
}

void KgameWorld::closeMinMapPadCallback(CCNode* pNode)
{
	sminMapLayer = NULL;
	m_minMapPadIsOpen = false;
}

void KgameWorld::DrawPrimitives_RolePoint(int nRegIndex, int nPos, KRepresentUnit* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord)
{
	if (!ParentNode_minmap || pPrimitives == NULL || !g_GameWorld)
		return;

	CCSprite* nPartNode = (CCSprite*)ParentNode_minmap->getChildByTag(MINIMAP_NODE_ROLE);

	if (!nPartNode)
	{
		nPartNode = CCSprite::create();
		nPartNode->setAnchorPoint(ccp(0, 0));
		//nPartNode->setOpacity(100);//255;//??????????????????????Χ0??255??
		ParentNode_minmap->addChild(nPartNode, 2, MINIMAP_NODE_ROLE);
	}

	KRUShadow* pTemp = (KRUShadow*)pPrimitives;
	for (int i = 0; i < nPos; ++i, ++pTemp)
	{
		int nX1 = pTemp->oPosition.nX ;
		int nY1 = pTemp->oPosition.nY ;
		int nX2 = pTemp->oEndPos.nX ;
		int	nY2 = pTemp->oEndPos.nY ;
		if (!bSinglePlaneCoord)
		{
			SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
			SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
		}
		//?滭?????
		if (nPartNode)
		{
			const CCRect CCRectZero = CCRectMake(0, 0, 5, 5);
			nPartNode->setTextureRect(CCRectZero, false, CCRectZero.size);
			nPartNode->setColor(Color3B::YELLOW);
			nPartNode->setPosition(ccp(nX1, visibleSize.height - nY1));
		}
	}
}


void KgameWorld::DrawPrimitives_BigMap(int nRegIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, POINT nRegPiont)
{//?滭???
    CCLOG("DrawPrimitives_BigMap 5793");
	if (!ParentNode_Bigmap || pPrimitives == NULL || !g_GameWorld)
		return;

	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d-%d", nRegPiont.x, nRegPiont.y); //????????
	std::string nCurRegKey = nRegKey;
	CCNode* nRegNode = ParentNode_Bigmap->getChildByTagKey(nCurRegKey);//????????????
	if (!nRegNode)
	{//?????????? ????
		nRegNode = CCNode::create();
		nRegNode->setTagbyKey(nCurRegKey);
		ParentNode_Bigmap->addChild(nRegNode, 1);
		nRegNode->setPosition(ccp(0, 0));
		nRegNode->setAnchorPoint(ccp(0, 0));
	}
	//ccMessageBox_new("?滭??","?滭??");
	CCTexture2D* bgCur = NULL;
	int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
	CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
	char nKey[32];
	switch (bpartNo)
	{
	case MAP_NODE_TREES:
	{//????????ж??????
	 //???????????part???
		CCNode* nPartNode = nRegNode->getChildByTag(MAP_NODE_TREES);
		if (!nPartNode)
		{
			nPartNode = CCNode::create();
			nRegNode->addChild(nPartNode, 2, MAP_NODE_TREES);
			nPartNode->setPosition(ccp(0, 0));
			nPartNode->setAnchorPoint(ccp(0, 0));
		}
		if (nPartNode)
		{//????????????
			KRUImage4* pTemp = (KRUImage4*)pPrimitives;

			for (int i = 0; i < nPos; ++i, ++pTemp)
			{
				CCSprite* sprNode = NULL;
				t_sprintf(nKey, "tree-%d", i + 1);
				std::string nCurKey = nKey;
				sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
				if (sprNode)
				{//?????????????spr
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					if (bgCur)
					{//???????????
						CCRectZero.size = bgCur->getContentSize();
						sprNode->setTexture(bgCur);
						sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);
						float x, y;
						nPartNode->getPosition(&x, &y);             //???????
						NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
						sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
																			//sprNode->setContentSize(CCRectZero.size);
						sprNode->setZOrder(pTemp->nOrder);
					}
					continue;
				}

				if (!sprNode)
				{
					/*sprNode = CCSprite::create();
					nPartNode->addChild(sprNode,1);
					sprNode->setTagbyKey(nCurKey);
					sprNode->setPosition(ccp(0,0));
					sprNode->setAnchorPoint(ccp(0,0));*/
					//}
					//if (sprNode)
					//{//?????????????spr
					//sprNode->setVisible(true);
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					if (bgCur)
					{//???????????
						CCRectZero.size = bgCur->getContentSize();
						sprNode = CCSprite::createWithTexture(bgCur, CCRectZero);
						nPartNode->addChild(sprNode, 1);
						sprNode->setTagbyKey(nCurKey);
						//sprNode->setPosition(ccp(0,0));
						sprNode->setAnchorPoint(ccp(0, 0));
						//sprNode->setTextureRect(CCRectZero,false,CCRectZero.size);
						float x, y;
						nPartNode->getPosition(&x, &y);             //???????
						NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
						sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
						sprNode->setZOrder(pTemp->nOrder);
						//sprNode->setZOrder(nOrDer);
					}
				}
			}
		}
	}
	break;
	case MAP_NODE_HOUSE:
	{//????????ж??????
	 //???????????part???
		CCNode* nPartNode = nRegNode->getChildByTag(MAP_NODE_HOUSE);

		if (!nPartNode)
		{
			nPartNode = CCNode::create();
			nRegNode->addChild(nPartNode, 2, MAP_NODE_HOUSE);
			nPartNode->setPosition(ccp(0, 0));
			nPartNode->setAnchorPoint(ccp(0, 0));
		}
		if (nPartNode)
		{//????????????
			KRUImage4* pTemp = (KRUImage4*)pPrimitives;

			for (int i = 0; i < nPos; ++i, ++pTemp)
			{
				CCSprite* sprNode = NULL;
				t_sprintf(nKey, "house-%d", i + 1);
				std::string nCurKey = nKey;
				sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);

				if (sprNode)
				{
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					if (bgCur)
					{//???????????
						CCRectZero.size = bgCur->getContentSize();
						RECT	rc;
						rc.left = 0;             //?????λ??
						rc.top = 0;             //?????λ??
						rc.right = pTemp->oImgRBPos.nX; //??????е???
						rc.bottom = pTemp->oImgRBPos.nY; //??????е???

						if (rc.left < CCRectZero.origin.x)
							rc.left = CCRectZero.origin.x;
						if (rc.top < CCRectZero.origin.y)
							rc.top = CCRectZero.origin.y;

						if (rc.right > CCRectZero.size.width)
							rc.right = CCRectZero.size.width;
						if (rc.bottom > CCRectZero.size.height)
							rc.bottom = CCRectZero.size.height;

						CCRectZero = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);
						sprNode->setTexture(bgCur);
						sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);//,false,CCRectZero.size
						float x, y;
						nPartNode->getPosition(&x, &y);                 //???????
						NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height; //g_Int2Round(NewscrX)
						sprNode->setZOrder(pTemp->nOrder);
						sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
					}
					continue;
				}

				if (!sprNode)
				{
					/*sprNode = CCSprite::create();
					nPartNode->addChild(sprNode,1);
					sprNode->setTagbyKey(nCurKey);
					sprNode->setPosition(ccp(0,0));
					sprNode->setAnchorPoint(ccp(0,0));*/
					//}
					//
					//if (sprNode)
					//{//?????????????spr
					//sprNode->setVisible(true);
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					if (bgCur)
					{//???????????
						CCRectZero.size = bgCur->getContentSize();
						RECT	rc;
						rc.left = 0;             //?????λ??
						rc.top = 0;             //?????λ??
						rc.right = pTemp->oImgRBPos.nX; //??????е???
						rc.bottom = pTemp->oImgRBPos.nY; //??????е???

						if (rc.left < CCRectZero.origin.x)
							rc.left = CCRectZero.origin.x;
						if (rc.top < CCRectZero.origin.y)
							rc.top = CCRectZero.origin.y;

						if (rc.right > CCRectZero.size.width)
							rc.right = CCRectZero.size.width;
						if (rc.bottom > CCRectZero.size.height)
							rc.bottom = CCRectZero.size.height;

						CCRectZero = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);
						sprNode = CCSprite::createWithTexture(bgCur, CCRectZero);
						nPartNode->addChild(sprNode, 1);
						sprNode->setTagbyKey(nCurKey);
						//sprNode->setPosition(ccp(0,0));
						sprNode->setAnchorPoint(ccp(0, 0));

						//sprNode->setTextureRect(CCRectZero,false,CCRectZero.size);//,false,CCRectZero.size
						float x, y;
						nPartNode->getPosition(&x, &y);                 //???????
						NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height; //g_Int2Round(NewscrX)
						sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
						sprNode->setZOrder(pTemp->nOrder);
						//sprNode->setZOrder(nOrDer);
					}
				}
			}
		}
	}
	break;
	case MAP_NODE_ABOVE:
		break;
	default:
		break;
	}
}

//void KgameWorld::drawLittleMap(int nTmpIdx)
//{
//	if (sminMapLayer)
//		sminMapLayer->draw_(nTmpIdx);
//}

//????????? ?????
void KgameWorld::DrawAboveHead(int index, POINT nRegionIndex, int nCount, KRUImage* pPrimitives, int nKind, int bSinglePlaneCoord)
{
	CCLOG("KgameWorld::DrawAboveHead");
	if (!g_GameWorld || !ParentNode_objabove || pPrimitives == NULL)
		return;
	char nRegKey[32] = { 0 };//????9???????????
	t_sprintf(nRegKey, "above-0");
	std::string nCurRegKey = nRegKey;
	CCNode* nRegNode = ParentNode_objabove->getChildByTagKey(nCurRegKey);//????????????

	if (!nRegNode)
	{//?????????? ????
		nRegNode = CCNode::create();
		nRegNode->setTagbyKey(nCurRegKey);
		ParentNode_objabove->addChild(nRegNode, 1);
		nRegNode->setPosition(ccp(0, 0));
		nRegNode->setAnchorPoint(ccp(0, 0));
	}
	int  NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
	CCTexture2D* bgCur = NULL;
	CCRect CCpicRect = CCRectMake(0, 0, 0, 0);
	switch (nKind)
	{
	case BAOVE_NODE_PART:
	{
		CCNode* nPartNode = nRegNode->getChildByTag(BAOVE_NODE_PART);
		if (!nPartNode)
		{
			nPartNode = CCNode::create();
			nRegNode->addChild(nPartNode, 4, BAOVE_NODE_PART);
			nPartNode->setPosition(ccp(0, 0));
			nPartNode->setAnchorPoint(ccp(0, 0));
		}
		if (nPartNode)
		{//????????????
			KRUImage4* pTemp = (KRUImage4*)pPrimitives;
			for (int i = 0; i < nCount; ++i, ++pTemp)
			{
				CCSprite* sprNode = NULL;
				//t_sprintf(nKey,"part-%d-%d",index+1,i);
				//std::string nCurKey = nKey;
				char nSprFilePath[64] = { 0 };//???spr?????????????????
				DWORD nFielpahtdwid = g_FileName2Id(pTemp->szImage);
				t_sprintf(nSprFilePath, "%u-%d_%d", nFielpahtdwid, pTemp->nFrame, BAOVE_NODE_PART);
				std::string nCurKey = nSprFilePath;
				sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
				if (sprNode)
				{//???????
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					//SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
					if (!bgCur) break;
					CCpicRect.size = bgCur->getContentSize();
					RECT	rc;
					rc.left = 0;             //?????λ?? oImgRBPos
					rc.top = 0;             //?????λ??
					rc.right = pTemp->oImgRBPos.nX; //??????е???
					rc.bottom = pTemp->oImgRBPos.nY; //??????е???
					if (rc.left < CCpicRect.origin.x)
						rc.left = CCpicRect.origin.x;
					if (rc.top < CCpicRect.origin.y)
						rc.top = CCpicRect.origin.y;

					if (rc.right > CCpicRect.size.width)
						rc.right = CCpicRect.size.width;
					if (rc.bottom > CCpicRect.size.height)
						rc.bottom = CCpicRect.size.height;

					CCpicRect = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);
					//sprNode->setTextureRect(CCpicRect,false,CCpicRect.size);//,false,CCRectZero.size
					float x, y;
					nPartNode->getPosition(&x, &y);             //???????
					NewscrY = visibleSize.height - NewscrY - CCpicRect.size.height;
					sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
					continue;
				}

				if (!sprNode)
				{
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					//SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
					if (!bgCur) break;
					CCpicRect.size = bgCur->getContentSize();
					RECT	rc;
					rc.left = 0;             //?????λ?? oImgRBPos
					rc.top = 0;             //?????λ??
					rc.right = pTemp->oImgRBPos.nX; //??????е???
					rc.bottom = pTemp->oImgRBPos.nY; //??????е???
					if (rc.left < CCpicRect.origin.x)
						rc.left = CCpicRect.origin.x;
					if (rc.top < CCpicRect.origin.y)
						rc.top = CCpicRect.origin.y;

					if (rc.right > CCpicRect.size.width)
						rc.right = CCpicRect.size.width;
					if (rc.bottom > CCpicRect.size.height)
						rc.bottom = CCpicRect.size.height;

					CCpicRect = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);
					sprNode = CCSprite::createWithTexture(bgCur, CCpicRect);
					//sprNode->setTextureRect(CCpicRect,false,CCpicRect.size);//,false,CCRectZero.size
					nPartNode->addChild(sprNode, 1);//?????????
					sprNode->setTagbyKey(nCurKey);
					//sprNode->setOpacity(0);
					sprNode->setPosition(ccp(0, 0));
					sprNode->setAnchorPoint(ccp(0, 0));
					float x, y;
					nPartNode->getPosition(&x, &y);
					NewscrY = visibleSize.height - NewscrY - CCpicRect.size.height;
					sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));
					//sprNode->setOpacity(255);
					break;
				}

				/*if (sprNode)
				{//?????????????spr
				//sprNode->setVisible(true);
				bgCur = ccgetTxtData(pTemp->szImage,pTemp->nFrame,pTemp->oPosition.nX,pTemp->oPosition.nY,pTemp->oPosition.nZ,&NewscrX,&NewscrY,pTemp->bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{
				CCpicRect.size = bgCur->getContentSize();

				CCRenderTexture *npicCanvas = CCRenderTexture::create(CCpicRect.size.width,CCpicRect.size.height,kTexture2DPixelFormat_RGBA4444,0x88F0);
				npicCanvas->setAnchorPoint(ccp(0,0));
				ParentNode_objabove->addChild(npicCanvas,-1);

				if  (npicCanvas)
				{
				npicCanvas->clear(255,255,255,0);
				//SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
				RECT	rc;
				rc.left  = 0;
				rc.top   = 0;
				rc.right = pTemp->oImgRBPos.nX;
				rc.bottom= pTemp->oImgRBPos.nY;
				if (rc.left < CCpicRect.origin.x)
				rc.left = CCpicRect.origin.x;
				if (rc.top < CCpicRect.origin.y)
				rc.top = CCpicRect.origin.y;

				if (rc.right > CCpicRect.size.width)
				rc.right = CCpicRect.size.width;
				if (rc.bottom > CCpicRect.size.height)
				rc.bottom = CCpicRect.size.height;

				CCpicRect = CCRectMake(pTemp->oImgLTPos.nX,pTemp->oImgLTPos.nY,rc.right,rc.bottom);
				//nBgtestSpr->setTextureRect(CCpicRect,false,CCpicRect.size);//,false,CCRectZero.size
				float x,y;
				nPartNode->getPosition(&x,&y);
				NewscrY = visibleSize.height-NewscrY-CCpicRect.size.height;
				npicCanvas->setPosition(ccp(NewscrX-x,NewscrY-y));
				//npicCanvas->setPosition(ccp(nStartPointX+256,visibleSize.height-nStartPointY-256));

				CCSprite *nBgtestSpr =  (CCSprite *)this->getChildByTagKey("spr_house_1");
				if (!nBgtestSpr)
				{
				nBgtestSpr = CCSprite::create();
				nBgtestSpr->setAnchorPoint(ccp(0,0));
				nBgtestSpr->setPosition(ccp(0,0));
				nBgtestSpr->setTagbyKey("spr_house_1");
				}
				CCRect CCRectZero= CCRectMake(0,0,0,0);
				npicCanvas->begin();
				//SubWorld[0].GetMpsByLocalPosition(NewscrX,NewscrY,0);
				for (int j = 0;j<2;j++)
				{
				CCpicRect.size = bgCur->getContentSize();
				RECT	rc;
				rc.left  = 0;
				rc.top   = 0;
				rc.right = pTemp->oImgRBPos.nX;
				rc.bottom= pTemp->oImgRBPos.nY;
				if (rc.left < CCpicRect.origin.x)
				rc.left = CCpicRect.origin.x;
				if (rc.top < CCpicRect.origin.y)
				rc.top = CCpicRect.origin.y;

				if (rc.right > CCpicRect.size.width)
				rc.right = CCpicRect.size.width;
				if (rc.bottom > CCpicRect.size.height)
				rc.bottom = CCpicRect.size.height;

				CCpicRect = CCRectMake(pTemp->oImgLTPos.nX,pTemp->oImgLTPos.nY,rc.right,rc.bottom);
				nBgtestSpr->setTextureRect(CCpicRect,false,CCpicRect.size);//,false,CCRectZero.size
				float x,y;
				nPartNode->getPosition(&x,&y);
				NewscrY = visibleSize.height-NewscrY-CCpicRect.size.height;
				nBgtestSpr->setPosition(ccp(0,0));
				nBgtestSpr->setTexture(bgCur);
				nBgtestSpr->visit();
				}
				npicCanvas->end();

				CCTexture2D* ncurSpr =NULL;
				ncurSpr = npicCanvas->getSprite()->getTexture();
				if (ncurSpr)
				{
				CCpicRect.size = ncurSpr->getContentSize();
				RECT	rc;
				rc.left  = 0;
				rc.top   = 0;
				rc.right = pTemp->oImgRBPos.nX;
				rc.bottom= pTemp->oImgRBPos.nY;
				if (rc.left < CCpicRect.origin.x)
				rc.left = CCpicRect.origin.x;
				if (rc.top < CCpicRect.origin.y)
				rc.top = CCpicRect.origin.y;

				if (rc.right > CCpicRect.size.width)
				rc.right = CCpicRect.size.width;
				if (rc.bottom > CCpicRect.size.height)
				rc.bottom = CCpicRect.size.height;

				CCpicRect = CCRectMake(pTemp->oImgLTPos.nX,pTemp->oImgLTPos.nY,rc.right,rc.bottom);
				sprNode->setTextureRect(CCpicRect,false,CCpicRect.size);//,false,CCRectZero.size
				float x,y;
				nPartNode->getPosition(&x,&y);
				NewscrY = visibleSize.height-NewscrY-CCpicRect.size.height;
				sprNode->setPosition(ccp(NewscrX-x,NewscrY-y));
				sprNode->setTexture(ncurSpr);
				sprNode->setFlipY(true);
				}
				ParentNode_objabove->removeChild(npicCanvas,true);
				}
				}
				}*/
			}
		}
	}
	break;
	case BAOVE_NODE_FULL:
	{
		CCNode* nPartNode = nRegNode->getChildByTag(BAOVE_NODE_FULL);
		if (!nPartNode)
		{
			nPartNode = CCNode::create();
			nRegNode->addChild(nPartNode, 4, BAOVE_NODE_FULL);
			nPartNode->setPosition(ccp(0, 0));
			nPartNode->setAnchorPoint(ccp(0, 0));
		}
		if (nPartNode)
		{
			KRUImage* pTemp = (KRUImage*)pPrimitives;

			for (int i = 0; i < nCount; ++i, ++pTemp)
			{
				CCSprite* sprNode = NULL;
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(pTemp->szImage);
				t_sprintf(nSprFilePath, "%u-%d_%d", nFielpahtdwid, pTemp->nFrame, BAOVE_NODE_FULL);
				std::string nCurKey = nSprFilePath;
				sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
				if (sprNode)
				{
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					//SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
					if (!bgCur) break;
					CCpicRect.size = bgCur->getContentSize();
					//sprNode->setTextureRect(CCpicRect,false,CCpicRect.size);//,false,CCRectZero.size
					float x, y;
					nPartNode->getPosition(&x, &y);
					NewscrY = visibleSize.height - NewscrY - CCpicRect.size.height;
					sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));
					continue;
				}

				if (!sprNode)
				{
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					//SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
					if (!bgCur) break;
					CCpicRect.size = bgCur->getContentSize();
					sprNode = CCSprite::createWithTexture(bgCur, CCpicRect);
					//sprNode->setTextureRect(CCpicRect,false,CCpicRect.size);//,false,CCRectZero.size
					nPartNode->addChild(sprNode, 1);
					sprNode->setTagbyKey(nCurKey);
					//sprNode->setOpacity(0);
					sprNode->setPosition(ccp(0, 0));
					sprNode->setAnchorPoint(ccp(0, 0));
					float x, y;
					nPartNode->getPosition(&x, &y);
					NewscrY = visibleSize.height - NewscrY - CCpicRect.size.height;
					sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));
					//sprNode->setOpacity(255);
					break;
				}
			}//end for
		}//end part
	}
	break;
	default:
		break;
	}

}

void KgameWorld::_DrawPrimitives_BigMap(int nRegIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, POINT nRegPiont)
{
	if (!ParentNode_Bigmap || pPrimitives == NULL || !g_GameWorld)
		return;
    CCLOG("_DrawPrimitives_BigMap 6309");
	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d-%d", nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	//CCSpriteBatchNode::create("TextureAtlas/default.png"); //???????????
	CCNode* nRegNode = ParentNode_Bigmap->getChildByTagKey(nCurRegKey);//????????????

	if (!nRegNode)
	{//?????????? ????
		nRegNode = CCNode::create();
		nRegNode->setTagbyKey(nCurRegKey);
		ParentNode_Bigmap->addChild(nRegNode, 1);
		nRegNode->setPosition(ccp(0, 0));
		nRegNode->setAnchorPoint(ccp(0, 0));
	}
	//ccMessageBox_new("?滭??","?滭??");
	CCTexture2D* bgCur = NULL;
	int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
	CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
	char nKey[32];
	switch (bpartNo)
	{
	case MAP_NODE_TREES:
	{
		//???????????part???
		//CCSpriteBatchNode::create("TextureAtlas/default.png",nPos);//?????
		CCSpriteBatchNode* nPartNode = (CCSpriteBatchNode*)nRegNode->getChildByTag(MAP_NODE_TREES);

		if (!nPartNode)
		{
			//nPartNode = CCNode::create();
			nPartNode = CCSpriteBatchNode::create("TextureAtlas/default.png", nPos);
			nRegNode->addChild(nPartNode, 2, MAP_NODE_TREES);
			nPartNode->setPosition(ccp(0, 0));
			nPartNode->setAnchorPoint(ccp(0, 0));
		}
		if (nPartNode)
		{//????????????
			KRUImage4* pTemp = (KRUImage4*)pPrimitives;

			for (int i = 0; i < nPos; ++i, ++pTemp)
				//for(int i = 0 ;i<nPos;i++)
			{
				//int nidx =  FindTreeFree();//??С??1???
				CCSprite* sprNode = NULL;
				//???????
				//if (nidx>0)
				{
					//AddTreeIndex(nidx);
					t_sprintf(nKey, "tree-%d", i + 1);
					std::string nCurKey = nKey;
					sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
				}

				if (!sprNode)
				{
					t_sprintf(nKey, "tree-%d", i + 1);
					std::string nCurKey = nKey;
					CCSprite* sprNode = CCSprite::create();
					nPartNode->addChild(sprNode, 1);//?????????
					sprNode->setTagbyKey(nCurKey);
					sprNode->setPosition(ccp(0, 0));
					sprNode->setAnchorPoint(ccp(0, 0));
				}

				if (sprNode)
				{//?????????????spr
				 //sprNode->setVisible(true);
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					if (bgCur)
					{//???????????
						CCRectZero.size = bgCur->getContentSize();
						sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);
						float x, y;
						nPartNode->getPosition(&x, &y);             //???????
						NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
						sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
						sprNode->setTexture(bgCur);
						//sprNode->setZOrder(nOrDer);
					}
				}
			}
		}
	}
	break;
	case MAP_NODE_HOUSE:
	{
		//???????????part???
		//CCNode *nPartNode = nRegNode->getChildByTag(MAP_NODE_HOUSE);
		CCSpriteBatchNode* nPartNode = (CCSpriteBatchNode*)nRegNode->getChildByTag(MAP_NODE_HOUSE);
		if (!nPartNode)
		{
			// nPartNode = CCNode::create();
			nPartNode = CCSpriteBatchNode::create("TextureAtlas/default.png", nPos);
			nRegNode->addChild(nPartNode, 2, MAP_NODE_HOUSE);
			nPartNode->setPosition(ccp(0, 0));
			nPartNode->setAnchorPoint(ccp(0, 0));
		}
		if (nPartNode)
		{//????????????
			KRUImage4* pTemp = (KRUImage4*)pPrimitives;

			for (int i = 0; i < nPos; ++i, ++pTemp)
			{
				//int nidx =  FindHouseFree();//??С??1???
				CCSprite* sprNode = NULL;
				//???????
				//if (nidx>0)
				{
					//AddHouseIndex(nidx);
					t_sprintf(nKey, "house-%d", i + 1);
					std::string nCurKey = nKey;
					sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
				}

				if (!sprNode)
				{
					t_sprintf(nKey, "house-%d", i + 1);
					std::string nCurKey = nKey;
					CCSprite* sprNode = CCSprite::create();
					nPartNode->addChild(sprNode, 1);
					sprNode->setTagbyKey(nCurKey);
					sprNode->setPosition(ccp(0, 0));
					sprNode->setAnchorPoint(ccp(0, 0));
				}

				if (sprNode)
				{//?????????????spr
				 //sprNode->setVisible(true);
					bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
					if (bgCur)
					{//???????????
						CCRectZero.size = bgCur->getContentSize();
						RECT	rc;
						rc.left = 0;             //?????λ??
						rc.top = 0;             //?????λ??
						rc.right = pTemp->oImgRBPos.nX; //??????е???
						rc.bottom = pTemp->oImgRBPos.nY; //??????е???

						if (rc.left < CCRectZero.origin.x)
							rc.left = CCRectZero.origin.x;
						if (rc.top < CCRectZero.origin.y)
							rc.top = CCRectZero.origin.y;

						if (rc.right > CCRectZero.size.width)
							rc.right = CCRectZero.size.width;
						if (rc.bottom > CCRectZero.size.height)
							rc.bottom = CCRectZero.size.height;

						CCRectZero = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);
						sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);//,false,CCRectZero.size
						float x, y;
						nPartNode->getPosition(&x, &y);                 //???????
						NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height; //g_Int2Round(NewscrX)
						sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
						sprNode->setTexture(bgCur);
						//sprNode->setZOrder(nOrDer);
					}
				}
			}
		}
	}
	break;
	case MAP_NODE_ABOVE:
	{
		//???????????part???
		CCNode* nPartNode = ParentNode_Bigmap->getChildByTag(MAP_NODE_ABOVE);

		if (!nPartNode)
		{
			nPartNode = CCNode::create();
			ParentNode_Bigmap->addChild(nPartNode, 2, MAP_NODE_ABOVE);
			nPartNode->setPosition(ccp(0, 0));
			nPartNode->setAnchorPoint(ccp(0, 0));
		}
		if (nPartNode)
		{//????????????
			for (int i = 0; i < nPos; i++)
			{

			}
		}
	}
	break;
	default:
		break;
	}
}


void KgameWorld::DrawPrimitives_map(int nRegIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, POINT nRegPiont, POINT nRegRbMpsPoint)
{//?滭???
 //ccMessageBox_new("rawPrimitives_map","DrawPrimitives_map");
    CCLOG("DrawPrimitives_map 6504");
	if (!g_GameWorld || !ParentNode_map || pPrimitives == NULL)
		return;

	//if  (bpartNo != MAP_NODE_PART && nPos<=0)
	//  return;

	//char msg[128];
	//t_sprintf(msg,"index:%d,uGenre:%d,bpartNo:%d,nPos:%d",nRegIndex,uGenre,bpartNo,nPos);
	//ccMessageBox_new(msg,"DrawPrimitives_map");
	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d-%d", nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	CCNode* nRegNode = ParentNode_map->getChildByTagKey(nCurRegKey);//????????????

	if (!nRegNode)
	{//?????????? ????
		nRegNode = CCNode::create();
		nRegNode->setTagbyKey(nCurRegKey);
		ParentNode_map->addChild(nRegNode, 1);
		nRegNode->setPosition(ccp(0, 0));
		nRegNode->setAnchorPoint(ccp(0, 0));
	}

	if (nRegNode)
	{//???? ???????

		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		switch (bpartNo)
		{
		case MAP_NODE_LUMIAN_A:
		{//?Щ?????·?? ???
			CCNode* nPartNode = nRegNode->getChildByTag(MAP_NODE_LUMIAN_A);
			if (!nPartNode)
			{
				nPartNode = CCNode::create();
				nRegNode->addChild(nPartNode, 1, MAP_NODE_LUMIAN_A);
				nPartNode->setPosition(ccp(0, 0));
				nPartNode->setAnchorPoint(ccp(0, 0));
			}
			if (nPartNode)
			{//????????????
				char nKey[32] = { 0 };

				for (int i = 0; i < nPos; i++)
				{
					// int nidx =  FindFree(nRegIndex-1);//??С??1???
					CCSprite* sprNode = NULL;
					//???????
					//if (nidx>0)
					{
						//AddIndex(nRegIndex-1,nidx);
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
					}

					if (!sprNode)
					{
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						CCSprite* sprNode = CCSprite::create();
						nPartNode->addChild(sprNode, 1);
						sprNode->setTagbyKey(nCurKey);
						sprNode->setPosition(ccp(0, 0));
						sprNode->setAnchorPoint(ccp(0, 0));
					}
					//char msg[128];
					//t_sprintf(msg,"%d/%d,%s\n%s",i,nPos,nKey,pPrimitives[i].szImage);
					//ccMessageBox_new(msg,"MAP_NODE_LUMIAN_A");
					if (sprNode)
					{//?????????????spr
					 //sprNode->setVisible(true);
						bgCur = ccgetTxtData(pPrimitives[i].szImage, pPrimitives[i].nFrame, pPrimitives[i].oPosition.nX, pPrimitives[i].oPosition.nY, pPrimitives[i].oPosition.nZ, &NewscrX, &NewscrY, pPrimitives[i].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
						if (bgCur)
						{//???????????
							CCRectZero.size = bgCur->getContentSize();
							sprNode->setTexture(bgCur);
							sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);
							float x, y;
							nPartNode->getPosition(&x, &y);             //???????
							NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
							sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
																				//sprNode->setZOrder(nOrDer);
						}
					}
				}
			}
		}
		break;
		case MAP_NODE_LUMIAN:
		{//????? 64????????????
		}
		break;
		case MAP_NODE_PART:
		{//???????滭 ???·??
		 //???????????part???
			CCNode* nPartNode = nRegNode->getChildByTag(MAP_NODE_PART);

			if (!nPartNode)
			{
				nPartNode = CCNode::create();
				nRegNode->addChild(nPartNode, 2, MAP_NODE_PART);
				nPartNode->setPosition(ccp(0, 0));
				nPartNode->setAnchorPoint(ccp(0, 0));
			}

			if (nPartNode)
			{//????????????
				char nKey[32] = { 0 };
				KRUImagePart* pTemp = (KRUImagePart*)pPrimitives;

				for (int i = 0; i < nPos; ++i, ++pTemp)
				{
					//int nidx =  FindPartFree(nRegIndex-1);//??С??1???
					CCSprite* sprNode = NULL;
					//???????
					//if (nidx>0)
					{
						//AddPartIndex(nRegIndex-1,nidx);
						//t_sprintf(nKey,"%d-%d",nRegIndex,i+1);
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
					}
					if (!sprNode)
					{
						// t_sprintf(nKey,"%d-%d",nRegIndex,i+1);
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						CCSprite* sprNode = CCSprite::create();
						nPartNode->addChild(sprNode, 1);
						sprNode->setTagbyKey(nCurKey);
						sprNode->setPosition(ccp(0, 0));
						sprNode->setAnchorPoint(ccp(0, 0));
					}

					if (sprNode)
					{//?????????????spr
						sprNode->setVisible(true);
						bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
						if (bgCur)
						{//???????????
							CCRectZero.size = bgCur->getContentSize();
							RECT	rc;
							rc.left = 0;             //?????λ??
							rc.top = 0;             //?????λ??
							rc.right = pTemp->oImgRBPos.nX; //??????е???
							rc.bottom = pTemp->oImgRBPos.nY; //??????е???

							if (rc.left < CCRectZero.origin.x)
								rc.left = CCRectZero.origin.x;
							if (rc.top < CCRectZero.origin.y)
								rc.top = CCRectZero.origin.y;

							if (rc.right > CCRectZero.size.width)
								rc.right = CCRectZero.size.width;
							if (rc.bottom > CCRectZero.size.height)
								rc.bottom = CCRectZero.size.height;

							CCRectZero = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);
							sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);//,false,CCRectZero.size
							float x, y;
							nPartNode->getPosition(&x, &y);             //???????
							NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
							sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
							sprNode->setTexture(bgCur);
							//sprNode->setZOrder(nOrDer);
						}
					}
				}

				/*int  nSprCount =  GetPartSprCount(nRegIndex-1);
				if (nPos>0 && nSprCount>0 && nSprCount>nPos)
				{
				for(int k = nPos+1 ;k<nSprCount+1;k++)
				{//????????spr
				t_sprintf(nKey,"%d-%d",nRegIndex,k);
				std::string nCurKey = nKey;
				CCSprite *sprNode = (CCSprite *)nPartNode->getChildByTagKey(nCurKey);
				if (sprNode)
				sprNode->setVisible(false); //???????
				nPartNode->removeChild(sprNode,true);
				}
				}
				SetPartSprCount(nRegIndex-1,nPos);*/
			}
		}
		break;
		case MAP_NODE_OTHER:
		{
			//???????????part???
			CCNode* nPartNode = nRegNode->getChildByTag(MAP_NODE_OTHER);
			if (!nPartNode)
			{
				nPartNode = CCNode::create();
				nRegNode->addChild(nPartNode, 1, MAP_NODE_OTHER);
				nPartNode->setPosition(ccp(0, 0));
				nPartNode->setAnchorPoint(ccp(0, 0));
			}

			if (nPartNode)
			{//????????????
				for (int i = 0; i < nPos; i++)
				{
					char nKey[32] = { 0 };
					//t_sprintf(nKey,"%d-%d-%d",nRegIndex,uGenre,i+1);
					t_sprintf(nKey, "%d-%d", nRegIndex, i + 1);
					std::string nCurKey = nKey;
					CCSprite* sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);

					if (!sprNode)
					{
						CCSprite* sprNode = CCSprite::create();
						nPartNode->addChild(sprNode, 1);
						sprNode->setTagbyKey(nCurKey);
						sprNode->setPosition(ccp(0, 0));
						sprNode->setAnchorPoint(ccp(0, 0));
					}

					if (sprNode)
					{//?????????????spr
						bgCur = ccgetTxtData(pPrimitives[i].szImage, pPrimitives[i].nFrame, pPrimitives[i].oPosition.nX, pPrimitives[i].oPosition.nY, pPrimitives[i].oPosition.nZ, &NewscrX, &NewscrY, pPrimitives[i].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
						if (bgCur)
						{//???????????
							CCRectZero.size = bgCur->getContentSize();
							sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);
							// char msg[128]={0};
							float x, y;
							nPartNode->getPosition(&x, &y);             //???????
							NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
							sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
							sprNode->setTexture(bgCur);
							sprNode->setZOrder(nOrDer);
						}
					}
				}
			}
		}
		break;
		default:
			break;
		}
	}
	/* else
	{//????и???? ---??????
	CCNode *nCurRegNode = CCNode::create();
	ParentNode_map->addChild(nCurRegNode,1,nRegIndex+1);
	nCurRegNode->setPosition(ccp(0,0));
	nCurRegNode->setAnchorPoint(ccp(0,0));
	}*/
}

void KgameWorld::DrawPrimitives_BigMap_house(int nRegIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, POINT nRegPiont)
{
	if (!ParentNode_Bigmap || pPrimitives == NULL || !g_GameWorld)
		return;

	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d-%d-house", nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	int nStartPointX, nStartPointY;
	nStartPointX = nRegPiont.x * 512;  //???x
	nStartPointY = nRegPiont.y * 1024; //???y
	CCSprite* nBgRegSpr = (CCSprite*)ParentNode_Bigmap->getChildByTagKey(nCurRegKey);//????????????

	if (nBgRegSpr)
	{
		//??????????
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		nBgRegSpr->setPosition(ccp(nStartPointX, visibleSize.height - nStartPointY - 512));//????????λ??;
		return;
	}

	CCRenderTexture* nRegCanvas = CCRenderTexture::create(512, 512, Texture2D::PixelFormat::RGBA8888, 0x88F0);
	nRegCanvas->setAnchorPoint(ccp(0, 0));
	ParentNode_Bigmap->addChild(nRegCanvas, -1);

	if (nRegCanvas)
	{//?????????
		nRegCanvas->clear(255, 255, 255, 0);//????????????????
											//nRegCanvas->clear(CCRANDOM_0_1(), CCRANDOM_0_1(), CCRANDOM_0_1(), CCRANDOM_0_1());
											//??????????
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		//????????λ??
		nRegCanvas->setPosition(ccp(nStartPointX + 256, visibleSize.height - nStartPointY - 256));
		CCSprite* nBgtestSpr = (CCSprite*)this->getChildByTagKey("spr_tree");

		if (!nBgtestSpr)
		{
			nBgtestSpr = CCSprite::create();
			nBgtestSpr->setAnchorPoint(ccp(0, 0));
			nBgtestSpr->setPosition(ccp(0, 0));
			nBgtestSpr->setTagbyKey("spr_tree");
		}
		CCRect ccRectPos = CCRectMake(0, 0, 64, 64);
		//nBgtestSpr->setTextureRect(ccRectPos,false,ccRectPos.size);
		//nRegCanvas->beginWithClear(255,255,255,100);//????begin()?????????????????
		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		// bgCur = CCTextureCache::sharedTextureCache()->addImage("TextureAtlas/default.png"); //
		KRUImage4* pTemp = (KRUImage4*)pPrimitives;
		nRegCanvas->begin();
		for (int i = 0; i < nPos; ++i, ++pTemp)
		{
			bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
			if (bgCur)
			{
				SubWorld[0].GetMpsByLocalPosition(NewscrX, NewscrY, 0);//?????????μ?????????

				CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
				CCRectZero.size = bgCur->getContentSize();

				for (int j = 0; j < 2; j++)//nPos
				{//???????????
					RECT	rc;
					rc.left = 0;             //?????λ??
					rc.top = 0;             //?????λ??
					rc.right = pTemp->oImgRBPos.nX; //??????е???
					rc.bottom = pTemp->oImgRBPos.nY; //??????е???

					if (rc.left < CCRectZero.origin.x)
						rc.left = CCRectZero.origin.x;
					if (rc.top < CCRectZero.origin.y)
						rc.top = CCRectZero.origin.y;

					if (rc.right > CCRectZero.size.width)
						rc.right = CCRectZero.size.width;
					if (rc.bottom > CCRectZero.size.height)
						rc.bottom = CCRectZero.size.height;
					CCRectZero = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);

					nBgtestSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

					int  OffsetX = (NewscrX - nRegPiont.x * 512);
					int  OffsetY = 512 - (NewscrY - nRegPiont.y * 1024) / 2 - CCRectZero.size.height;
					nBgtestSpr->setPosition(ccp(OffsetX, OffsetY));
					nBgtestSpr->setTexture(bgCur);

					nBgtestSpr->visit();
				}
			}
		}
		nRegCanvas->end();

		if (!nBgRegSpr)
		{
			nBgRegSpr = CCSprite::create();
			//nBgRegSpr->setVisible(false);//????
			nBgRegSpr->setPosition(ccp(0, 0));
			nBgRegSpr->setAnchorPoint(ccp(0, 0));
			nBgRegSpr->setTagbyKey(nCurRegKey);
			ParentNode_Bigmap->addChild(nBgRegSpr, 1);
		}
		CCTexture2D* ncurSpr = NULL;
		ncurSpr = nRegCanvas->getSprite()->getTexture();
		if (ncurSpr)
		{//?????????? 
			nBgRegSpr->setTexture(ncurSpr);
			nBgRegSpr->setFlipY(true);
			ccRectPos = CCRectMake(0, 0, 512, 512);
			nBgRegSpr->setTextureRect(ccRectPos, false, ccRectPos.size);
			nBgRegSpr->setPosition(ccp(nStartPointX, visibleSize.height - nStartPointY - 512));//????spr??λ??
		}
		ParentNode_Bigmap->removeChild(nRegCanvas, true);
		return;
	}
}
void KgameWorld::DrawPrimitives_BigMap_Tree(int nRegIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, POINT nRegPiont)
{
	if (!ParentNode_Bigmap || pPrimitives == NULL || !g_GameWorld)
		return;

	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d-%d-tree", nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	int nStartPointX, nStartPointY;
	nStartPointX = nRegPiont.x * 512;  //???x
	nStartPointY = nRegPiont.y * 1024; //???y
	CCSprite* nBgRegSpr = (CCSprite*)ParentNode_Bigmap->getChildByTagKey(nCurRegKey);//????????????

	if (nBgRegSpr)
	{
		//??????????
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		nBgRegSpr->setPosition(ccp(nStartPointX, visibleSize.height - nStartPointY - 512));//????????λ??;
		return;
	}

	CCRenderTexture* nRegCanvas = CCRenderTexture::create(512, 512, Texture2D::PixelFormat::RGBA8888, 0x88F0);
	nRegCanvas->setAnchorPoint(ccp(0, 0));
	ParentNode_Bigmap->addChild(nRegCanvas, -1);

	if (nRegCanvas)
	{//?????????
		nRegCanvas->clear(255, 255, 255, 0);//????????????????
											//nRegCanvas->clear(CCRANDOM_0_1(), CCRANDOM_0_1(), CCRANDOM_0_1(), CCRANDOM_0_1());
											//??????????
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		//????????λ??
		nRegCanvas->setPosition(ccp(nStartPointX + 256, visibleSize.height - nStartPointY - 256));
		CCSprite* nBgtestSpr = (CCSprite*)this->getChildByTagKey("spr_tree");

		if (!nBgtestSpr)
		{
			nBgtestSpr = CCSprite::create();
			nBgtestSpr->setAnchorPoint(ccp(0, 0));
			nBgtestSpr->setPosition(ccp(0, 0));
			nBgtestSpr->setTagbyKey("spr_tree");
		}
		CCRect ccRectPos = CCRectMake(0, 0, 64, 64);
		//nBgtestSpr->setTextureRect(ccRectPos,false,ccRectPos.size);
		//nRegCanvas->beginWithClear(255,255,255,100);//????begin()?????????????????
		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		//bgCur = CCTextureCache::sharedTextureCache()->addImage("TextureAtlas/default.png"); //
		KRUImage4* pTemp = (KRUImage4*)pPrimitives;
		nRegCanvas->begin();
		for (int i = 0; i < nPos; ++i, ++pTemp)
		{
			bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
			if (bgCur)
			{
				SubWorld[0].GetMpsByLocalPosition(NewscrX, NewscrY, 0);//?????????μ?????????

				CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
				CCRectZero.size = bgCur->getContentSize();

				for (int j = 0; j < 2; j++)//nPos
				{//???????????

					nBgtestSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

					int  OffsetX = (NewscrX - nRegPiont.x * 512);
					int  OffsetY = 512 - (NewscrY - nRegPiont.y * 1024) / 2 - CCRectZero.size.height;
					nBgtestSpr->setPosition(ccp(OffsetX, OffsetY));     //???????????????
					nBgtestSpr->setTexture(bgCur);
					nBgtestSpr->visit();
				}
			}
		}
		nRegCanvas->end();

		if (!nBgRegSpr)
		{
			nBgRegSpr = CCSprite::create();
			//nBgRegSpr->setVisible(false);//????
			nBgRegSpr->setPosition(ccp(0, 0));
			nBgRegSpr->setAnchorPoint(ccp(0, 0));
			nBgRegSpr->setTagbyKey(nCurRegKey);
			ParentNode_Bigmap->addChild(nBgRegSpr, 1);
		}
		CCTexture2D* ncurSpr = NULL;
		ncurSpr = nRegCanvas->getSprite()->getTexture();
		if (ncurSpr)
		{//?????????? 
			nBgRegSpr->setTexture(ncurSpr);
			nBgRegSpr->setFlipY(true);
			ccRectPos = CCRectMake(0, 0, 512, 512);
			nBgRegSpr->setTextureRect(ccRectPos, false, ccRectPos.size);
			nBgRegSpr->setPosition(ccp(nStartPointX, visibleSize.height - nStartPointY - 512));//????spr??λ??
		}
		ParentNode_Bigmap->removeChild(nRegCanvas, true);
		return;
	}
}



bool KgameWorld::checkAndPaint_part(POINT nRegPiont, int nSceneId)
{
    CCLOG("checkAndPaint_part 6974");
	if (!ParentNode_map || !g_GameWorld)
		return false;
	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d_%d-%d-part", nSceneId, nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	int nStartPointX, nStartPointY;
	nStartPointX = nRegPiont.x * 512;  //???x
	nStartPointY = nRegPiont.y * 1024; //???y
	CCTexture2D* _curText2d = NULL;
	CCSprite* nBgRegSpr = NULL;
	nBgRegSpr = (CCSprite*)ParentNode_map->getChildByTagKey(nCurRegKey);//????????????

	/*if (nBgRegSpr)
	{
	nBgRegSpr->setVisible(true);
	//??????????
	SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
	nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????????λ??
	return true;
	}*/

	if (nBgRegSpr)
		_curText2d = nBgRegSpr->getTexture();
	//CCTexture2D*_curText2d = CCTextureCache::sharedTextureCache()->isFileExist(nCurRegKey.c_str());

	if (_curText2d)
	{
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		CCRect ccRectPos = CCRectMake(nStartPointX + origin.x, origin.y + visibleSize.height - nStartPointY - 512, 512, 512);
		setInRect_temp(_curText2d, false, true, ccRectPos);
		return true;
	}

	return false;
}
void KgameWorld::Draw_Part_map(int nRegIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, POINT nRegPiont, POINT nRegRbMpsPoint, int m_converType)
{
    CCLOG("Draw_Part_map 7012");
	if (nPos <= 0 || !ParentNode_map || pPrimitives == NULL || !g_GameWorld)
		return;
	int nMapId = -1, nXpos = 0, nYpos = 0;
	g_ScenePlace.GetSceneFocus(nMapId, nXpos, nYpos);
	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d_%d-%d-part", nMapId, nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	int nStartPointX, nStartPointY;
	nStartPointX = nRegPiont.x * 512;  //???x
	nStartPointY = nRegPiont.y * 1024; //???y
	CCSprite* nBgRegSpr = NULL;

	/*	nBgRegSpr = (CCSprite *)ParentNode_map->getChildByTagKey(nCurRegKey);//????????????
	if (nBgRegSpr)
	{
	//??????????
	nBgRegSpr->setVisible(true);
	SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
	nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????????λ??
	//nRegCanvas->setPosition(ccp(nStartPointX+256,visibleSize.height-nStartPointY-256));//????????λ??
	//nRegCanvas->setPosition(ccp(0+256,256));
	return;
	}*/
	//CCRenderTexture *nRegCanvas = CCRenderTexture::create(512,512); //?????????????
	CCRenderTexture* nRegCanvas = CCRenderTexture::create(512, 512, Texture2D::PixelFormat::RGBA8888, 0);// kCCTexture2DPixelFormat_RGBA8888
	nRegCanvas->setAnchorPoint(ccp(0, 0));
	nRegCanvas->setTagbyKey("canvas_part");
	//nRegCanvas->retain();
	ParentNode_map->addChild(nRegCanvas, -1);

	if (nRegCanvas)
	{//?????????
		nRegCanvas->clear(0, 0, 0, 0);//????????????????
									  //??????????
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		//????????λ??
		nRegCanvas->setPosition(ccp(nStartPointX + 256 + origin.x, origin.y + visibleSize.height - nStartPointY - 256));
		CCSprite* nBgtestSpr = NULL;//(CCSprite *)this->getChildByTagKey("spr_part");
		CCRect ccRectPos = CCRectMake(0, 0, 64, 64);
		//nBgtestSpr->setTextureRect(ccRectPos,false,ccRectPos.size);
		//nRegCanvas->beginWithClear(255,255,255,100);//????begin()?????????????????
		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		//bgCur = CCTextureCache::sharedTextureCache()->addImage("TextureAtlas/default.png"); //
		KRUImagePart* pTemp = (KRUImagePart*)pPrimitives;
		nRegCanvas->begin();
		for (int i = 0; i < nPos; ++i/*,++pTemp*/)  //
		{
			bgCur = ccgetTxtData_p(pTemp[i].szImage, pTemp[i].nFrame, pTemp[i].oPosition.nX, pTemp[i].oPosition.nY, pTemp[i].oPosition.nZ, &NewscrX, &NewscrY, pTemp[i].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
			CCRect CCRectZero = CCRectMake(0, 0, 64, 64);
			//SubWorld[0].GetMpsByLocalPosition(NewscrX, NewscrY, pTemp->oPosition.nZ);//?????????μ?????????

			if (bgCur)
			{
				CCRectZero.size = bgCur->getContentSize();

				/*float ver = 2.0f-Director::getInstance()->getContentScaleFactor();
				CCRectZero.size.width = CCRectZero.size.width*ver;
				CCRectZero.size.height = CCRectZero.size.height*ver;*/

				if (pTemp[i].oImgRBPos.nX > CCRectZero.size.width)
					pTemp[i].oImgRBPos.nX = CCRectZero.size.width;
				if (pTemp[i].oImgRBPos.nY > CCRectZero.size.height)
					pTemp[i].oImgRBPos.nY = CCRectZero.size.height;

				CCRectZero = CCRectMake(pTemp[i].oImgLTPos.nX, pTemp[i].oImgLTPos.nY, CCRectZero.size.width, CCRectZero.size.height);//pTemp[i].oImgRBPos.nX,pTemp[i].oImgRBPos.nY);
				nBgtestSpr = CCSprite::createWithTexture(bgCur);//,CCRectZero
				nBgtestSpr->setAnchorPoint(ccp(0, 0));
				nBgtestSpr->setTagbyKey("spr_part");
				float  OffsetX = pTemp[i].oPosition.nX/*NewscrX*/ - nRegPiont.x * 512 - pTemp[i].oImgLTPos.nX;
				float  OffsetY = 512 - (pTemp[i].oPosition.nY/*NewscrY*/ - nRegPiont.y * 1024) / 2 - CCRectZero.size.height + pTemp[i].oImgLTPos.nY;
				nBgtestSpr->setPosition(ccp(OffsetX, OffsetY));

				/*RECT	rc;
				rc.left  = NewscrX;//???????
				rc.top   = NewscrY;
				//NewscrX -= pTemp->oImgLTPos.nX;
				//NewscrY -= pTemp->oImgLTPos.nY;

				rc.right = NewscrX + pTemp->oImgRBPos.nX;
				rc.bottom= NewscrY + pTemp->oImgRBPos.nY;

				if (rc.left < origin.x)
				rc.left = origin.x;
				if (rc.top < origin.y)
				rc.top  = origin.y;

				if (rc.right > visibleSize.width)
				rc.right = visibleSize.width;
				if (rc.bottom > visibleSize.height)
				rc.bottom = visibleSize.height;

				//ccRectTexture2D = CCRectMake(NewscrX,visibleSize.height-NewscrY-ccRectTexture2D.size.height,ccRectTexture2D.size.width,ccRectTexture2D.size.height);
				CCPoint nStartPos = nRegCanvas->getPosition();  //???????????? ???????

				nBgtestSpr = CCSprite::createWithTexture(bgCur);//,CCRectZero
				nBgtestSpr->setAnchorPoint(ccp(0,0));
				nBgtestSpr->setTagbyKey("spr_part");
				float  OffsetX = NewscrX-nStartPos.x+256;
				float  OffsetY = 512-(nStartPos.y-NewscrY);//-CCRectZero.size.height;
				nBgtestSpr->setPosition(ccp(OffsetX,OffsetY));
				*/
				nBgtestSpr->visit();
			}
			/*else
			{//?????????? ?????????
			nBgtestSpr = CCSprite::create();
			nBgtestSpr->setColor(Color3B::YELLOW);
			nBgtestSpr->setOpacity(125);
			nBgtestSpr->setContentSize(CCRectZero.size);
			nBgtestSpr->setAnchorPoint(ccp(0,0));
			nBgtestSpr->setTagbyKey("spr_part");
			CCRectZero.size = nBgtestSpr->getContentSize();
			if (pTemp[i].oImgRBPos.nX > CCRectZero.size.width)
			pTemp[i].oImgRBPos.nX = CCRectZero.size.width;
			if (pTemp[i].oImgRBPos.nY > CCRectZero.size.height)
			pTemp[i].oImgRBPos.nY = CCRectZero.size.height;
			CCRectZero = CCRectMake(pTemp[i].oImgLTPos.nX,pTemp[i].oImgLTPos.nY,pTemp->oImgRBPos.nX,pTemp->oImgRBPos.nY);

			nBgtestSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
			int  OffsetX = (NewscrX-nRegPiont.x*512);
			int  OffsetY = 512-(NewscrY-nRegPiont.y*1024)/2 - CCRectZero.size.height; //512-
			nBgtestSpr->setPosition(ccp(OffsetX,OffsetY));     //???????????????
			nBgtestSpr->visit();
			}*/
		}
		nRegCanvas->end();
		CCTexture2D* ncurSpr = nRegCanvas->getSprite()->getTexture();
		if (ncurSpr)
		{//?????????? 
			ccRectPos = CCRectMake(0, 0, 512, 512);
			if (nBgRegSpr)
			{
				ParentNode_map->removeChild(nBgRegSpr, true);
				nBgRegSpr = NULL;
			}
			nBgRegSpr = CCSprite::createWithTexture(ncurSpr, ccRectPos);
			nBgRegSpr->setAnchorPoint(ccp(0, 0));
			nBgRegSpr->setTagbyKey(nCurRegKey);
			//nBgRegSpr->setFlipY(true);
			nBgRegSpr->setVisible(false);
			ParentNode_map->addChild(nBgRegSpr, 1);

			//????????￡????CCRenderTexture????????????????????????????·??
			//nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????spr??λ??
			//CCTextureCache::sharedTextureCache()->addImageWihtTexture2D(nCurRegKey.c_str(),nBgRegSpr->getTexture());
			//ccRectPos = CCRectMake(nStartPointX,visibleSize.height-nStartPointY-512,512,512);
			//drawInRect_temp(nBgRegSpr->getTexture(), false, true, ccRectPos);
		}
		ParentNode_map->removeChildByTagKey("canvas_part", true);
		//CC_SAFE_DELETE(nRegCanvas);
		return;
	}
}

bool KgameWorld::checkAndPaint_full(POINT nRegPiont, int nSceneId)
{
    CCLOG("checkAndPaint_full 7168");
	if (!ParentNode_map || !g_GameWorld)
		return false;
	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d_%d-%d-dimian", nSceneId, nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	int nStartPointX, nStartPointY;
	nStartPointX = nRegPiont.x * 512;  //???x
	nStartPointY = nRegPiont.y * 1024; //???y

	CCTexture2D* _curText2d = NULL;

	CCSprite* nBgRegSpr = NULL;
	nBgRegSpr = (CCSprite*)ParentNode_map->getChildByTagKey(nCurRegKey);//????????????

	/*if (nBgRegSpr)
	{
	nBgRegSpr->setVisible(true);
	//??????????
	SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
	nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????????λ??
	return true;
	}*/

	if (nBgRegSpr)
		_curText2d = nBgRegSpr->getTexture();

	if (_curText2d)
	{
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		CCRect ccRectPos = CCRectMake(nStartPointX + origin.x, visibleSize.height - nStartPointY - 512 + origin.y, 512, 512);
		setInRect_temp(_curText2d, false, true, ccRectPos);
		return true;
	}
	return false;
}

void KgameWorld::Draw_Full_map(int nRegIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, POINT nRegPiont, POINT nRegRbMpsPoint, int m_converType)
{//?滭???
    CCLOG("Draw_Full_map 7207");
	if (nPos <= 0 || !ParentNode_map || pPrimitives == NULL || !g_GameWorld)
		return;

	/*char	str[64];
	t_sprintf(str,"Count:%d",nPos);
	ccMessageBox_new(str,"");*/

	int nMapId = -1, nXpos = 0, nYpos = 0;
	g_ScenePlace.GetSceneFocus(nMapId, nXpos, nYpos);
	char nRegKey[32] = { 0 };
	t_sprintf(nRegKey, "%d_%d-%d-dimian", nMapId, nRegPiont.x, nRegPiont.y);
	std::string nCurRegKey = nRegKey;
	int nStartPointX, nStartPointY;
	nStartPointX = nRegPiont.x * 512;  //???x
	nStartPointY = nRegPiont.y * 1024; //???y
	CCSprite* nBgRegSpr = NULL;

	/* nBgRegSpr = (CCSprite *)ParentNode_map->getChildByTagKey(nCurRegKey);//????????????

	if (nBgRegSpr)
	{
	nBgRegSpr->setVisible(true);
	//??????????
	SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
	nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????????λ??
	//nRegCanvas->setPosition(ccp(nStartPointX+256,visibleSize.height-nStartPointY-256));//????????λ??
	//nRegCanvas->setPosition(ccp(0+256,256));
	return;
	}
	*/

	CCRenderTexture* nRegCanvas = CCRenderTexture::create(512, 512, Texture2D::PixelFormat::RGBA8888, 0);//0x88F0kCCTexture2DPixelFormat_RGBA8888
																										 // nRegCanvas->setClearColor()
	nRegCanvas->setAnchorPoint(ccp(0, 0));
	nRegCanvas->setTagbyKey("canvas_full");
	//ParentNode_map->addChild(nRegCanvas,-2);
	nRegCanvas->retain();

	if (nRegCanvas)
	{//?????????
		nRegCanvas->clear(0, 0, 0, 0);//????????????????
		//nRegCanvas->clear(CCRANDOM_0_1(), CCRANDOM_0_1(), CCRANDOM_0_1(), CCRANDOM_0_1());
		 //??????????
		SubWorld[0].GetLocalPositionByMps(nStartPointX, nStartPointY, 0);
		//????????λ??
		//nRegCanvas->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY));
		nRegCanvas->setPosition(ccp(nStartPointX + 256 + origin.x, origin.y + visibleSize.height - nStartPointY - 256));
		CCSprite* nBgtestSpr = NULL;// (CCSprite *)this->getChildByTagKey("spr_draw");
		CCRect ccRectPos = CCRectMake(0, 0, 64, 64);
		//nBgtestSpr->setTextureRect(ccRectPos,false,ccRectPos.size);
		//nRegCanvas->beginWithClear(255,255,255,100);//????begin()?????????????????
		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		// bgCur = CCTextureCache::sharedTextureCache()->addImage("TextureAtlas/default.png"); //
		nRegCanvas->begin();
		for (int i = 0; i < nPos; i++)//nPos
		{
			//MessageBox(UTEXT(pPrimitives[i].szImage, 1).c_str(),"111111");// 最后不带斜杠的路径
			bgCur = ccgetTxtData(pPrimitives[i].szImage, pPrimitives[i].nFrame, pPrimitives[i].oPosition.nX, pPrimitives[i].oPosition.nY, pPrimitives[i].oPosition.nZ, &NewscrX, &NewscrY, pPrimitives[i].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
			if (bgCur)
			{
				//MessageBox(UTEXT(pPrimitives[i].szImage, 1).c_str(), "22222");// 最后不带斜杠的路径
				//SubWorld[0].GetMpsByLocalPosition(NewscrX, NewscrY, 0);
				CCRect CCRectTemp = CCRectMake(0, 0, 0, 0);
				CCRectTemp.size = bgCur->getContentSize();
				nBgtestSpr = CCSprite::createWithTexture(bgCur, CCRectTemp);
				nBgtestSpr->setAnchorPoint(ccp(0, 0));
				nBgtestSpr->setTagbyKey("spr_draw");
				float  OffsetX = pPrimitives[i].oPosition.nX/*NewscrX*/ - nRegPiont.x * 512;
				float  OffsetY = 512 - (pPrimitives[i].oPosition.nY/*NewscrY*/ - nRegPiont.y * 1024) / 2 - CCRectTemp.size.height;  //
				nBgtestSpr->setPosition(Vec2(OffsetX, OffsetY));     //???????????????
				nBgtestSpr->visit();
			}
		}
		nRegCanvas->end();

		CCTexture2D* nregSpr = nRegCanvas->getSprite()->getTexture();

		if (nregSpr)
		{//?????????? 
			ccRectPos = CCRectMake(0, 0, 512, 512);
			if (nBgRegSpr)
			{
				ParentNode_map->removeChild(nBgRegSpr, true);
				nBgRegSpr = NULL;
			}

			//nBgRegSpr=CCSprite::create();
			//nBgRegSpr->setDisplayFrame(nRegCanvas.getSprite()->getSpriteFrame());//??????????′??????飬???????

			nBgRegSpr = CCSprite::createWithTexture(nregSpr, ccRectPos);
			nBgRegSpr->setAnchorPoint(ccp(0, 0));
			nBgRegSpr->setTagbyKey(nCurRegKey);
			nBgRegSpr->setVisible(false);
			//nBgRegSpr->setFlipY(true);
			ParentNode_map->addChild(nBgRegSpr, -2);
			//nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????spr??λ??
			//CCTextureCache::sharedTextureCache()->addImageWihtTexture2D(nCurRegKey.c_str(),nBgRegSpr->getTexture());
			//ccRectPos = CCRectMake(nStartPointX,visibleSize.height-nStartPointY-512,512,512);  
			//drawInRect_temp(nBgRegSpr->getTexture(), false, true, ccRectPos);
		}
		CC_SAFE_RELEASE(nRegCanvas);
		//ParentNode_map->removeChildByTagKey("canvas_full",true);
		return;
	}

	bool iscolse = true;
	if (iscolse)
		return;
	//////////////////////////////////////////////////////////??????μ?
	CCNode* nRegNode = ParentNode_map->getChildByTagKey(nCurRegKey);//????????????

	if (!nRegNode)
	{//?????????? ????
		nRegNode = CCNode::create();
		nRegNode->setTagbyKey(nCurRegKey);
		ParentNode_map->addChild(nRegNode, 1);
		nRegNode->setPosition(ccp(0, 0));
		nRegNode->setAnchorPoint(ccp(0, 0));
	}

	if (nRegNode)
	{//???? ???????

		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		/*if (RegData)
		{//????  MAP_NODE_LUMIAN ??? MAP_NODE_LUMIAN_A ??????????
		RegData[nRegIndex-1].nDrawKind = bpartNo;
		}*/
		switch (bpartNo)
		{
		case MAP_NODE_LUMIAN_A:
		{//?Щ?????·?? ???
			CCNode* nPartNode = nRegNode->getChildByTag(MAP_NODE_LUMIAN_A);
			if (!nPartNode)
			{
				nPartNode = CCNode::create();
				nRegNode->addChild(nPartNode, 1, MAP_NODE_LUMIAN_A);
				nPartNode->setPosition(ccp(0, 0));
				nPartNode->setAnchorPoint(ccp(0, 0));
			}
			if (nPartNode)
			{//????????????
				char nKey[32] = { 0 };

				for (int i = 0; i < nPos; i++)
				{
					// int nidx =  FindFree(nRegIndex-1);//??С??1???
					CCSprite* sprNode = NULL;
					//???????
					//if (nidx>0)
					{
						//AddIndex(nRegIndex-1,nidx);
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
					}

					if (!sprNode)
					{
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						CCSprite* sprNode = CCSprite::create();
						nPartNode->addChild(sprNode, 1);
						sprNode->setTagbyKey(nCurKey);
						sprNode->setPosition(ccp(0, 0));
						sprNode->setAnchorPoint(ccp(0, 0));
					}
					//char msg[128];
					//t_sprintf(msg,"%d/%d,%s\n%s",i,nPos,nKey,pPrimitives[i].szImage);
					//ccMessageBox_new(msg,"MAP_NODE_LUMIAN_A");
					if (sprNode)
					{//?????????????spr
					 //sprNode->setVisible(true);
						bgCur = ccgetTxtData(pPrimitives[i].szImage, pPrimitives[i].nFrame, pPrimitives[i].oPosition.nX, pPrimitives[i].oPosition.nY, pPrimitives[i].oPosition.nZ, &NewscrX, &NewscrY, pPrimitives[i].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
						if (bgCur)
						{//???????????
							CCRectZero.size = bgCur->getContentSize();
							sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);
							float x, y;
							nPartNode->getPosition(&x, &y);             //???????
							NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
							sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
							sprNode->setTexture(bgCur);
							//sprNode->setZOrder(nOrDer);
						}
					}
				}
			}
		}
		break;
		case MAP_NODE_PART:
		{//???????滭 ???·??
		 //???????????part???
			CCNode* nPartNode = nRegNode->getChildByTag(MAP_NODE_PART);

			if (!nPartNode)
			{
				nPartNode = CCNode::create();
				nRegNode->addChild(nPartNode, 2, MAP_NODE_PART);
				nPartNode->setPosition(ccp(0, 0));
				nPartNode->setAnchorPoint(ccp(0, 0));
			}

			if (nPartNode)
			{//????????????
				char nKey[32] = { 0 };
				KRUImagePart* pTemp = (KRUImagePart*)pPrimitives;

				for (int i = 0; i < nPos; ++i, ++pTemp)
				{
					//int nidx =  FindPartFree(nRegIndex-1);//??С??1???
					CCSprite* sprNode = NULL;
					//???????
					//if (nidx>0)
					{
						//AddPartIndex(nRegIndex-1,nidx);
						//t_sprintf(nKey,"%d-%d",nRegIndex,i+1);
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						sprNode = (CCSprite*)nPartNode->getChildByTagKey(nCurKey);
					}
					if (!sprNode)
					{
						// t_sprintf(nKey,"%d-%d",nRegIndex,i+1);
						t_sprintf(nKey, "%s-%d", nCurRegKey.c_str(), i + 1);
						std::string nCurKey = nKey;
						CCSprite* sprNode = CCSprite::create();
						nPartNode->addChild(sprNode, 1);
						sprNode->setTagbyKey(nCurKey);
						sprNode->setPosition(ccp(0, 0));
						sprNode->setAnchorPoint(ccp(0, 0));
					}

					if (sprNode)
					{//?????????????spr
						sprNode->setVisible(true);
						bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
						if (bgCur)
						{//???????????
							CCRectZero.size = bgCur->getContentSize();
							RECT	rc;
							rc.left = 0;             //?????λ??
							rc.top = 0;             //?????λ??
							rc.right = pTemp->oImgRBPos.nX; //??????е???
							rc.bottom = pTemp->oImgRBPos.nY; //??????е???

							if (rc.left < CCRectZero.origin.x)
								rc.left = CCRectZero.origin.x;
							if (rc.top < CCRectZero.origin.y)
								rc.top = CCRectZero.origin.y;

							if (rc.right > CCRectZero.size.width)
								rc.right = CCRectZero.size.width;
							if (rc.bottom > CCRectZero.size.height)
								rc.bottom = CCRectZero.size.height;

							CCRectZero = CCRectMake(pTemp->oImgLTPos.nX, pTemp->oImgLTPos.nY, rc.right, rc.bottom);
							sprNode->setTextureRect(CCRectZero, false, CCRectZero.size);//,false,CCRectZero.size
							float x, y;
							nPartNode->getPosition(&x, &y);             //???????
							NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
							sprNode->setPosition(ccp(NewscrX - x, NewscrY - y));//??????
							sprNode->setTexture(bgCur);
							//sprNode->setZOrder(nOrDer);
						}
					}
				}
			}
		}
		break;
		default:
			break;
		}
	}
}
//ve obj duoi dat
void KgameWorld::DrawPrimitives_obj(int nObjIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord, ccColor3B nObjColor, char* nObjName, char* _clientObjName)
{//????????
    //CCLOG("DrawPrimitives_obj 7492 nObjIndex: ");//fix tien x64
	if (!g_GameWorld || !ParentNode_obj || pPrimitives==NULL || nObjIndex <= 0 || nObjIndex >= MAX_OBJECT)
		return;
	
    //CCLOG("DrawPrimitives_obj 7492 nObjIndex: %d", nObjIndex);
    
	int NewscrX = pPrimitives->oPosition.nX, NewscrY = pPrimitives->oPosition.nY;
	SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, 0);
	NewscrY = visibleSize.height - NewscrY;

	//BatchLable::GetInstance()->DrawSubLable(NewscrX+origin.x, origin.y+NewscrY+50, nObjColor, 0, G2U(nObjTempNane));
	//return;

	CCNode* nPartCurNode = NULL;
	nPartCurNode = ParentNode_obj->getChildByTag(nObjIndex);

	if (!nPartCurNode)
	{
		nPartCurNode = CCNode::create();
		if (!nPartCurNode)
			return;
		nPartCurNode->setGlobalZOrder(0);
		ParentNode_obj->addChild(nPartCurNode, 0, nObjIndex);
	}

	nPartCurNode->setPosition(ccp(NewscrX, NewscrY));

	//if (pPrimitives->szImage[0])
	{

		if (nObjName)
		{
			Label* nPartlabel = (Label*)(nPartCurNode->getChildByTag(2));
			if (!nPartlabel)
			{
				CCSize nTempSize;
				nTempSize.width = 128;
				if (_clientlanguage != LANGUAGE_KIND_CN)
					nTempSize.height = 28;
				else
					nTempSize.height = 14;

				ccFontDefinition strokeTextDef;
				strokeTextDef._fontSize = 12;
				strokeTextDef._dimensions = nTempSize;
				strokeTextDef._fontName = std::string(_language_FontPath);//_language_FontPath
				strokeTextDef._stroke._strokeEnabled = true;
				strokeTextDef._stroke._strokeColor = Color3B::BLACK;
				strokeTextDef._stroke._strokeSize = 2;
				strokeTextDef._fontFillColor = Color3B::WHITE;
				strokeTextDef._alignment = kCCTextAlignmentCenter;
				//nPartlabel = Label::createWithTTF("", _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
				//nPartlabel->enableOutline(Color4B::BLACK, 1);
				
				nPartlabel = Label::createWithBMFont("fonts/font_14.fnt", "", TextHAlignment::CENTER);

				
				nPartlabel->setPosition(ccp(0, 30));
				nPartlabel->setGlobalZOrder(0);
				nPartCurNode->addChild(nPartlabel, 1, 2);
			}
			nPartlabel->setColor(nObjColor);
			if (nPartlabel && !nPartlabel->getString().empty())
				return;

			CCLOG("DrawPrimitives_obj 7492 KObj::DrawInfo() da chay qua return nObjName: %s", nObjName);

			char nObjTempNane[128];
			t_sprintf(nObjTempNane, "%s", nObjName);
			
			nPartlabel->setString(translate(nObjTempNane).c_str());
			
			//CCLOG("DrawPrimitives_obj 7492 nObjName: %s", nObjTempNane);
			//switch (_clientlanguage)
			//{
			//case LANGUAGE_KIND_CN:
			//	nPartlabel->setString(G2U(nObjTempNane).c_str());
			//	break;
			//default:
			//	nPartlabel->setString(translate(nObjTempNane).c_str());
			//	break;
			//}*/

		}
	}
}

CCTexture2D* KgameWorld::ccgetTxtData_g(char* sprPath, int nFramIndex, int nMpsX, int nMpsY, int nMpsZ, int* mScreeX, int* mScreeY, int bRenderFlag, int bSinglePlaneCoord, int* mHeadw, int* mHeadh, int m_converType)
{
	if (sprPath == NULL)
		return NULL;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", sprPath);
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
	bgCur = _getinidata.findinidata_one(nSprName, nFramIndex, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, m_converType);

	if (bgCur == NULL)
		return NULL;

	*mHeadw = nSprInfo.pHwidth;
	*mHeadh = nSprInfo.pHheight;

#define CENTERX		160
#define	CENTERY		192
	//?????????????
	//SubWorld[0].GetMpsByLocalPosition(nMpsX,nMpsY,0);

	int nX = nMpsX;  //λ??
	int nY = nMpsY;  //λ??

	if (bSinglePlaneCoord == false)//???????????? 
		SubWorld[0].GetLocalPositionByMps(nX, nY, nMpsZ);

	if (bRenderFlag & RUIMAGE_RENDER_FLAG_REF_SPOT)
	{//?????
	 //****to be modify****
		int nCenterX = nSprInfo.pHCenterX; //???????λ??
		int nCenterY = nSprInfo.pHCenterY; //???????λ??

		if (nCenterX || nCenterY)
		{
			nX -= nCenterX;
			nY -= nCenterY;
		}
		else if (nSprInfo.pHwidth > CENTERX)
		{
			nX -= CENTERX;
			nY -= CENTERY;
		}
	}

	if ((bRenderFlag & RUIMAGE_RENDER_FLAG_FRAME_DRAW) == 0)
	{//?????????
		nX += nSprInfo.pFoffsetX;
		nY += nSprInfo.pFoffsetY;
	}
	//????ü?

	*mScreeX = nX;
	*mScreeY = nY;

	return bgCur;
}

CCTexture2D* KgameWorld::ccgetTxtData_p(char* sprPath, int nFramIndex, int nMpsX, int nMpsY, int nMpsZ, int* mScreeX, int* mScreeY, int bRenderFlag, int bSinglePlaneCoord, int* mHeadw, int* mHeadh, int* nIsClear, int m_converType)
{
	if (sprPath == NULL)
		return NULL;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", sprPath);
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
	bgCur = _getinidata.findinidata_one(nSprName, nFramIndex, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, m_converType);

	if (bgCur == NULL)
		return NULL;

	*nIsClear = nSprInfo.nIsClear;
	*mHeadw = nSprInfo.pHwidth;
	*mHeadh = nSprInfo.pHheight;

	int nX = nMpsX;  //λ??
	int nY = nMpsY;  //λ??

	if (bSinglePlaneCoord == false)//???????????? 
		SubWorld[0].GetLocalPositionByMps(nX, nY, nMpsZ);

	if (bRenderFlag & RUIMAGE_RENDER_FLAG_REF_SPOT)
	{//?????
		nX -= nSprInfo.pHCenterX;
		nY -= nSprInfo.pHCenterY;
	}

	if ((bRenderFlag & RUIMAGE_RENDER_FLAG_FRAME_DRAW) == 0)
	{//?????????
		nX += nSprInfo.pFoffsetX;
		nY += nSprInfo.pFoffsetY;
	}
	//????ü?

	*mScreeX = nX;
	*mScreeY = nY;

	return bgCur;
}


CCTexture2D* KgameWorld::ccgetTxtData(char* sprPath, int nFramIndex, int nMpsX, int nMpsY, int nMpsZ, int* mScreeX, int* mScreeY, int bRenderFlag, int bSinglePlaneCoord, int* mHeadw, int* mHeadh, int* nIsClear, int m_converType)
{
	if (sprPath == NULL)
		return NULL;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", sprPath);
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
	//if (strstr(nSprName,"游戏资源"))
	//    MessageBox(nSprName, "22222");// 最后不带斜杠的路径

	bgCur = _getinidata.findinidata_one(nSprName, nFramIndex, &m_nWidth, &m_nHeight, &nFrams,
		&nSprInfo, m_converType);

	if (bgCur == NULL)
		return NULL;

	*nIsClear = nSprInfo.nIsClear;
	*mHeadw = nSprInfo.pHwidth;
	*mHeadh = nSprInfo.pHheight;


	/*if (__scaleFactor != 0)
		nSprInfo.pHwidth = nSprInfo.pHwidth / __scaleFactor;*/

#define CENTERX		160
#define	CENTERY		192

	int nX = nMpsX;
	int nY = nMpsY;

	if (bSinglePlaneCoord == false)
		SubWorld[0].GetLocalPositionByMps(nX, nY, nMpsZ);

	if (bRenderFlag & RUIMAGE_RENDER_FLAG_REF_SPOT)
	{
		//****to be modify****
		int nCenterX = nSprInfo.pHCenterX;
		int nCenterY = nSprInfo.pHCenterY;

		if (nCenterX || nCenterY)
		{
			nX -= nCenterX;
			nY -= nCenterY;
		}
		else if (nSprInfo.pHwidth > CENTERX)
		{
			nX -= CENTERX;
			nY -= CENTERY;
		}
	}

	if ((bRenderFlag & RUIMAGE_RENDER_FLAG_FRAME_DRAW) == 0)
	{
		nX += nSprInfo.pFoffsetX;
		nY += nSprInfo.pFoffsetY;
	}

	*mScreeX = nX;
	*mScreeY = nY;

	return bgCur;
}

void KgameWorld::setadjustColor(int nIndex, CCSprite* nResSpr)
{
	if (nResSpr == NULL) return;
	//freeze={255,127,0};//{250,255,0};
	//stun={50,30,40};
	//poison={50,128,200};
	//njustColor ={250,255,0};
	switch (Npc[nIndex].m_AdjustColorKind)
	{
	case kind_color_freeze: //??
	{
		ccColor3B njustColor = { 255,127,0 };
		nResSpr->setColor(njustColor);
	}
	break;
	case kind_color_stun:   //??
	{
		ccColor3B njustColor = { 50,30,40 };
		nResSpr->setColor(njustColor);
	}
	break;
	case kind_color_poison: //??
	{
		ccColor3B njustColor = { 50,128,200 };
		nResSpr->setColor(njustColor);
	}
	break;
	default:
	{
		//ccColor3B njustColor ={255,255,255};//{250,255,0};
		nResSpr->setColor(Color3B::WHITE);
	}
	break;
	}
}

//??????滭
void KgameWorld::DrawPrimitives_MenuState(int nNpcIndex, int nstateIdx, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord)
{
	if (!g_GameWorld || !ParentNode_npc || pPrimitives == NULL || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;

	CCNode* nPartNpcNode = NULL;
	char nTempKey[64];
	t_sprintf(nTempKey, "npc_%d", nNpcIndex);
	std::string _npcKey = nTempKey;
	nPartNpcNode = ParentNode_npc->getChildByTagKey(_npcKey); //???NPC?????? ?????к??λ
	if (nPartNpcNode == NULL)
		return;

	if (pPrimitives[nPos].szImage[0])
	{
		//KAutoCriticalSection AutoLock(m_GameProcessLock);
		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		char nKey[32];
		t_sprintf(nKey, "state_%d_menu", nstateIdx);
		std::string m_stateKey = nKey;
		bgCur = ccgetTxtData(pPrimitives[nPos].szImage, pPrimitives[nPos].nFrame, pPrimitives[nPos].oPosition.nX, pPrimitives[nPos].oPosition.nY, pPrimitives[nPos].oPosition.nZ, &NewscrX, &NewscrY, pPrimitives[nPos].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
		if (bgCur)
		{//???????????
			CCSprite* nPartSpr = (CCSprite*)(nPartNpcNode->getChildByTagKey(m_stateKey));
			if (!nPartSpr)
			{//?????????? 
				nPartSpr = CCSprite::createWithTexture(bgCur);
				nPartSpr->setAnchorPoint(ccp(0, 0));
				nPartSpr->setTagbyKey(m_stateKey);
				//nPartSpr->setContentSize(nsprSize);
				nPartSpr->setGlobalZOrder(-1);
				nPartNpcNode->addChild(nPartSpr, 50);
			}
			CCRectZero.size = bgCur->getContentSize();
			nPartSpr->setTexture(bgCur);
			nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);
			float x, y;
			nPartNpcNode->getPosition(&x, &y);//???????

			NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;//;
			nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
		}
	}
}

//void  KgameWorld::onDraw(int nPrimitiveCount, KRepresentUnit* pPrimitives, unsigned int uGenre, int bSinglePlaneCoord, long xReg, long yReg, int m_converType, int m_AdjustColorKind)
//{
//
//	CCTexture2D *bgCur = NULL;
//	int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
//	CCRect ccRectTexture2D = CCRectMake(0, 0, 0, 0);
//	int i;
//	switch (uGenre)
//	{
//	case RU_T_SHADOW:
//	{
//		bgCur = ccgetTxtData(PIONT_YELLOW_SPR, 0, 0, 0, 0, &NewscrX, &NewscrY, 0, true, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
//		if (!bgCur) break;
//
//		KRUShadow* pTemp = (KRUShadow *)pPrimitives;
//		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
//		{
//			int nX1 = pTemp->oPosition.nX;
//			int nY1 = pTemp->oPosition.nY;
//			int nX2 = pTemp->oEndPos.nX;
//			int	nY2 = pTemp->oEndPos.nY;
//			if (!bSinglePlaneCoord)
//			{
//				SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
//				SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
//			}
//
//			//bgCur->drawInRect();
//			//CCPoint nDestPos;
//			//nDestPos.x = visibleSize.width/2;
//			//nDestPos.y = visibleSize.height/2;
//			//bgCur->drawAtPoint(ccp(nX1,visibleSize.height-nY1));//?????????????
//			//ccMessageBox_new("?滭С???","?滭С???");
//			//??????????
//			//m_Canvas.ClearAlpha(nX1, nY1, nX2 - nX1, nY2 - nY1, g_RGB(pTemp->Color.Color_b.r,
//			//	pTemp->Color.Color_b.g, pTemp->Color.Color_b.b), pTemp->Color.Color_b.a);
//		}
//	}
//	break;
//	case RU_T_RECT:
//	{//?????
//		KRURect* pTemp = (KRURect *)pPrimitives;
//		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
//		{
//			int	nX1 = pTemp->oPosition.nX;
//			int nY1 = pTemp->oPosition.nY;
//
//			int nX2 = pTemp->oEndPos.nX;
//			int nY2 = pTemp->oEndPos.nY;
//			if (!bSinglePlaneCoord)
//			{
//				SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
//				SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
//			}
//			glLineWidth(1);
//			ccDrawColor4B(0, 255, 255, 130);
//			ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY1));
//			ccDrawLine(ccp(nX1, visibleSize.height - nY2), ccp(nX2, visibleSize.height - nY2));
//			ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX1, visibleSize.height - nY2));
//			ccDrawLine(ccp(nX2, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY2));
//			/*int	Color = g_RGB(pTemp->Color.Color_b.r,
//			pTemp->Color.Color_b.g, pTemp->Color.Color_b.b);
//			m_Canvas.DrawLine(nX1, nY1, nX2, nY1, Color);	//???   //????
//			m_Canvas.DrawLine(nX1, nY2, nX2, nY2, Color);	//?±?
//			m_Canvas.DrawLine(nX1, nY1, nX1, nY2, Color);	//???
//			m_Canvas.DrawLine(nX2, nY1, nX2, nY2, Color);	//???
//			*/
//		}
//	}
//	case RU_T_LINE:
//	{//??????
//		KRULine* pTemp = (KRULine *)pPrimitives;
//		//void drawAtPoint(const CCPoint& point);//?????????????
//		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
//		{
//			int	nX1 = pTemp->oPosition.nX;
//			int nY1 = pTemp->oPosition.nY;
//
//			int nX2 = pTemp->oEndPos.nX;
//			int nY2 = pTemp->oEndPos.nY;
//			if (!bSinglePlaneCoord)
//			{
//				SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
//				SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
//			}
//
//			glLineWidth(1);
//			ccDrawColor4B(0, 255, 255, 130);
//			/*ccDrawLine(ccp(m_origin.x-m_size.width/2+20,m_origin.y+m_size.height/2-115),ccp(m_origin.x+m_size.width/2-20,m_origin.y+m_size.height/2-115));
//			ccDrawLine(ccp(m_origin.x-m_size.width/2+20,m_origin.y-25),ccp(m_origin.x+m_size.width/2-20,m_origin.y-25));
//			*/
//			if (pTemp->Color.Color_b.a >= 248)
//			{//?????
//			 //m_Canvas.DrawLine(nX1, nY1, nX2, nY2, g_RGB(pTemp->Color.Color_b.r,
//			 //	pTemp->Color.Color_b.g, pTemp->Color.Color_b.b));
//				ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY2));
//			}
//			else if (pTemp->Color.Color_b.a >= 8)
//			{//???
//			 //m_Canvas.DrawLineAlpha(nX1, nY1, nX2, nY2,
//			 //	g_RGB(pTemp->Color.Color_b.r, pTemp->Color.Color_b.g, pTemp->Color.Color_b.b),
//			 //	31 - pTemp->Color.Color_b.a / 8);
//				ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY2));
//			}
//		}
//	}
//	break;
//	case RU_T_POINT:
//	{//??
//		ccPointSize(4);
//		ccDrawColor4B(0, 255, 255, 130);
//		KRUPoint* pTemp = (KRUPoint *)pPrimitives;
//		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
//		{
//			int nX = pTemp->oPosition.nX;
//			int nY = pTemp->oPosition.nY;
//			if (!bSinglePlaneCoord)
//				SubWorld[0].GetLocalPositionByMps(nX, nY, pTemp->oPosition.nZ);
//			/*m_Canvas.DrawPixel(nX, nY, g_RGB(pTemp->Color.Color_b.r,
//			pTemp->Color.Color_b.g, pTemp->Color.Color_b.b));*/
//			ccDrawPoint(ccp(nX, visibleSize.height - nY));
//		}
//	}
//	break;
//	case RU_T_IMAGE_4:
//	{
//		KRUImage4* pTemp = (KRUImage4*)pPrimitives;
//		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
//		{
//			bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
//			if (!bgCur) continue;
//
//			ccRectTexture2D.size = bgCur->getContentSize();
//
//			RECT	rc;
//			rc.left = 0;             //?????λ?? oImgRBPos
//			rc.top = 0;             //?????λ??
//			rc.right = pTemp->oImgRBPos.nX; //??????е???
//			rc.bottom = pTemp->oImgRBPos.nY; //??????е???
//			if (rc.left < ccRectTexture2D.origin.x)
//				rc.left = ccRectTexture2D.origin.x;
//			if (rc.top < ccRectTexture2D.origin.y)
//				rc.top = ccRectTexture2D.origin.y;
//
//			if (rc.right > ccRectTexture2D.size.width)
//				rc.right = ccRectTexture2D.size.width;
//			if (rc.bottom > ccRectTexture2D.size.height)
//				rc.bottom = ccRectTexture2D.size.height;
//
//			//ccRectTexture2D = CCRectMake(pTemp->oImgLTPos.nX,pTemp->oImgLTPos.nY,rc.right,rc.bottom);
//			ccRectTexture2D = CCRectMake(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY - ccRectTexture2D.size.height, rc.right, rc.bottom);
//			//pTemp->Color.Color_dw
//			switch (m_AdjustColorKind)
//			{
//			case kind_color_freeze: //??
//				bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
//				break;
//			case kind_color_stun:   //??
//				bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
//				break;
//			case kind_color_poison: //??
//				bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
//				break;
//			default:
//				bgCur->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);//GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR
//				break;
//			}
//
//			drawInRect_temp(bgCur, 0, 0, ccRectTexture2D);
//			//bgCur->getTexName(ccRectTexture2D); 
//
//		}
//	}
//	break;
//	case RU_T_IMAGE:
//	{
//		KRUImage* pTemp = (KRUImage*)pPrimitives;
//		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
//		{
//			switch (pTemp->nType)
//			{
//			case ISI_T_SPR:
//			{
//				if (!pTemp->szImage[0])
//					break;
//				bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
//				if (!bgCur)
//				{
//					//MessageBox(pTemp->szImage, pTemp->szImage);
//					break;
//				}
//				ccRectTexture2D.size = bgCur->getContentSize();
//				ccRectTexture2D.origin.x = NewscrX + origin.x;  //visibleSize.width-
//				ccRectTexture2D.origin.y = origin.y + visibleSize.height - NewscrY - ccRectTexture2D.size.height;  //visibleSize.height-
//																												   //pTemp->Color.Color_dw
//				switch (m_AdjustColorKind)
//				{
//				case kind_color_freeze: //??
//					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
//					break;
//				case kind_color_stun:   //??
//					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
//					break;
//				case kind_color_poison: //??
//					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
//					break;
//				default:
//					bgCur->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);
//					break;
//				}
//
//				drawInRect_temp(bgCur, 0, 0, ccRectTexture2D);
//			}
//			break;
//			case ISI_T_BITMAP16:
//			{//
//			 //char mjpgPath[256];
//				char nSprFileKey[64] = { 0 };
//				CCTexture2D*nPicTexture = NULL;
//				if (strstr(pTemp->szImage, ".jpg"))
//				{
//					DWORD nFielpahtdwid = g_FileName2Id(pTemp->szImage);
//					t_sprintf(nSprFileKey, "%u-%d", nFielpahtdwid, 0);
//					nPicTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFileKey);
//					int m_converType = TYPE_CONVER_COUNT;
//					if (nPicTexture == NULL)
//					{
//						XPackElemFileRef m_PackRef;
//						ZeroMemory(&m_PackRef, sizeof(XPackElemFileRef));
//						bool m_bHavePicMap = false;
//						if (g_pPakList)
//						{
//							//char nTemp[128];
//							//t_sprintf(nTemp,nJpaPath.c_str());
//							m_bHavePicMap = g_pPakList->pGetFilePath(pTemp->szImage, m_PackRef, m_converType);
//						}
//						if (m_bHavePicMap)
//						{
//							char * sBuf = NULL;
//							sBuf = (char *)malloc(m_PackRef.nSize + 1);
//							if (g_pPakList) //??????????? addImageWihtData
//								g_pPakList->ElemFileRead(m_PackRef, sBuf, m_PackRef.nSize);
//							if (sBuf)
//							{
//								nPicTexture = CCTextureCache::sharedTextureCache()->addImageWihtData(nSprFileKey, sBuf, m_PackRef.nSize, 0);
//								free(sBuf);
//								sBuf = NULL;
//							}
//						}
//					}
//					if (nPicTexture)
//					{
//						int nX = pTemp->oPosition.nX;
//						int nY = pTemp->oPosition.nY;
//						if (bSinglePlaneCoord == false)
//							SubWorld[0].GetLocalPositionByMps(nX, nY, pTemp->oPosition.nZ);
//						//ccRectTexture2D = CCRectMake(pTemp->oImgLTPos.nX,pTemp->oImgLTPos.nY,rc.right,rc.bottom);
//						ccRectTexture2D = CCRectMake(nX, nY, nPicTexture->getContentSize().width, nPicTexture->getContentSize().height);
//						//pTemp->Color.Color_dw
//						switch (m_AdjustColorKind)
//						{
//						case kind_color_freeze: //??
//							nPicTexture->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
//							break;
//						case kind_color_stun:   //??
//							nPicTexture->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
//							break;
//						case kind_color_poison: //??
//							nPicTexture->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
//							break;
//						default:
//							nPicTexture->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);
//							break;
//						}
//
//						/*if  (!backGroundJpg)
//						{
//						backGroundJpg->createWithTexture(nPicTexture);
//						ParentNode_map->setAnchorPoint(ccp(0,0));
//						ParentNode_map->setPosition(ccp(nX,nY));
//						ParentNode_map->addChild(backGroundJpg,-3);
//						break;
//						}
//						ParentNode_map->setPosition(ccp(nX,nY));*/
//						drawInRect_temp(nPicTexture, 0, 0, ccRectTexture2D);
//						//nPicTexture->getTexName(ccRectTexture2D); 
//					}
//				}
//			}
//			break;
//			default:
//				break;
//			}
//		}
//
//	}
//	break;
//	case RU_T_IMAGE_PART:
//	{
//		//break;
//		int nStartPointX, nStartPointY;
//		nStartPointX = xReg * 512;  //???x
//		nStartPointY = yReg * 1024; //???y
//
//									//SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
//									//nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????????λ??
//
//		KRUImagePart* pTemp = (KRUImagePart *)pPrimitives;
//
//		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
//		{
//			switch (pTemp->nType)
//			{
//			case ISI_T_SPR:
//			{
//				if (!pTemp->szImage[0])
//					break;
//				bgCur = ccgetTxtData_p(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
//				if (!bgCur) break;
//
//				ccRectTexture2D.size = bgCur->getContentSize();
//				// SubWorld[0].GetMpsByLocalPosition(NewscrX,NewscrY,pTemp->oPosition.nZ);//?????????μ?????????
//				RECT	rc;
//				rc.left = NewscrX;//???????
//				rc.top = NewscrY;
//				NewscrX -= pTemp->oImgLTPos.nX;
//				NewscrY -= pTemp->oImgLTPos.nY;
//
//				rc.right = NewscrX + pTemp->oImgRBPos.nX;
//				rc.bottom = NewscrY + pTemp->oImgRBPos.nY;
//
//				if (rc.left < origin.x)
//					rc.left = origin.x;
//				if (rc.top < origin.y)
//					rc.top = origin.y;
//
//				if (rc.right > visibleSize.width)
//					rc.right = visibleSize.width;
//				if (rc.bottom > visibleSize.height)
//					rc.bottom = visibleSize.height;
//
//				ccRectTexture2D = CCRectMake(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY - ccRectTexture2D.size.height, ccRectTexture2D.size.width, ccRectTexture2D.size.height);
//
//				//CCShaderCache::sharedShaderCache()->programForKey(kCCShader_Position_uColor);
//				//CCSpriteFrame *spFrame = CCSpriteFrame::createWithTexture(bgCur, ccRectTexture2D);
//				// pTemp->Color.Color_dw
//				switch (m_AdjustColorKind)
//				{
//				case kind_color_freeze: //??
//					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
//					break;
//				case kind_color_stun:   //??
//					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
//					break;
//				case kind_color_poison: //??
//					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
//					break;
//				default:
//					bgCur->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);
//					break;
//				}
//				//bgCur->getTexName(ccRectTexture2D); 
//				drawInRect_temp(bgCur, 0, 0, ccRectTexture2D);
//			}
//			break;
//			default:
//				break;
//			}
//		}
//	}
//	break;
//	default:
//		break;
//	}
//
//}

void  KgameWorld::gotoWorldFarme(int eStatus, char* picPath, int _nNpcIndex, int _nMissleId, int nSrcX, int  nSrcY, int nPZ)
{

	if (picPath)
	{
		char nKey[256];
		t_sprintf(nKey, "%s", picPath);
		if (_nNpcIndex > 0)
		{
			t_sprintf(nKey, "%s-%d", picPath, _nNpcIndex);
			if (ParentNode_miss_Special->getChildByTagKey(nKey))  //如果是同一个状态在同一个NPC上面就不绘画了。。
				return;
		}

		KuiSkillSpecial* nTempNode = KuiSkillSpecial::create(picPath, nSrcX, nSrcY, nPZ, _nNpcIndex, this, callfuncN_selector(KgameWorld::closeSpecialPad));
		nTempNode->setCallBackAndReMove(true);
		nTempNode->setTagbyKey(nKey);
		ParentNode_miss_Special->addChild(nTempNode, _globalZOrder);
	}

}

void  KgameWorld::closeSpecialPad(CCNode* pNode)
{

}

//ve toan bo hinh anh game
void  KgameWorld::getIniDataForGame(int nPrimitiveCount, KRepresentUnit* pPrimitives, unsigned int uGenre, int bSinglePlaneCoord, long xReg, long yReg, int m_converType, int m_AdjustColorKind, float _scaleVer)
{
    //ve map background va nhan vat
	if (!g_GameWorld || !pPrimitives)
		return;

	//_customCommand.init(_globalZOrder);//, transform, flags
	//_customCommand.func = CC_CALLBACK_0(KgameWorld::onDraw, this, nPrimitiveCount, pPrimitives, uGenre, bSinglePlaneCoord, xReg, yReg,  m_converType, m_AdjustColorKind);
	////_customCommand.isMany = true;
	//Director* director = Director::getInstance();
	//director->getRenderer()->addCommand(&_customCommand);
	//return;

	CCTexture2D* bgCur = NULL;
	int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
	CCRect ccRectTexture2D = CCRectMake(0, 0, 0, 0);
	int i;
	switch (uGenre)
	{
	case RU_T_SHADOW:
	{
		bgCur = ccgetTxtData(PIONT_YELLOW_SPR, 0, 0, 0, 0, &NewscrX, &NewscrY, 0, true, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
		if (!bgCur) break;

		KRUShadow* pTemp = (KRUShadow*)pPrimitives;
		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
		{
			int nX1 = pTemp->oPosition.nX;
			int nY1 = pTemp->oPosition.nY;
			int nX2 = pTemp->oEndPos.nX;
			int	nY2 = pTemp->oEndPos.nY;
			if (!bSinglePlaneCoord)
			{
				SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
				SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
			}

			//bgCur->drawInRect();
			//CCPoint nDestPos;
			//nDestPos.x = visibleSize.width/2;
			//nDestPos.y = visibleSize.height/2;
			//bgCur->drawAtPoint(ccp(nX1,visibleSize.height-nY1));//?????????????
			//ccMessageBox_new("?滭С???","?滭С???");
			//??????????
			//m_Canvas.ClearAlpha(nX1, nY1, nX2 - nX1, nY2 - nY1, g_RGB(pTemp->Color.Color_b.r,
			//	pTemp->Color.Color_b.g, pTemp->Color.Color_b.b), pTemp->Color.Color_b.a);
		}
	}
	break;
	case RU_T_RECT:
	{//?????
		KRURect* pTemp = (KRURect*)pPrimitives;
		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
		{
			int	nX1 = pTemp->oPosition.nX;
			int nY1 = pTemp->oPosition.nY;

			int nX2 = pTemp->oEndPos.nX;
			int nY2 = pTemp->oEndPos.nY;
			if (!bSinglePlaneCoord)
			{
				SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
				SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
			}
			glLineWidth(1);
			ccDrawColor4B(0, 255, 255, 130);
			ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY1));
			ccDrawLine(ccp(nX1, visibleSize.height - nY2), ccp(nX2, visibleSize.height - nY2));
			ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX1, visibleSize.height - nY2));
			ccDrawLine(ccp(nX2, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY2));
			/*int	Color = g_RGB(pTemp->Color.Color_b.r,
			pTemp->Color.Color_b.g, pTemp->Color.Color_b.b);
			m_Canvas.DrawLine(nX1, nY1, nX2, nY1, Color);	//???   //????
			m_Canvas.DrawLine(nX1, nY2, nX2, nY2, Color);	//?±?
			m_Canvas.DrawLine(nX1, nY1, nX1, nY2, Color);	//???
			m_Canvas.DrawLine(nX2, nY1, nX2, nY2, Color);	//???
			*/
		}
	}
	case RU_T_LINE:
	{//test set
		Point centerPos = { 0,0 };
		KRULine* pTemp = (KRULine*)pPrimitives;

		glLineWidth(1);
		ccColor4B nLineColor = ccColor4B(255, 255, 255, 255);

		switch (m_AdjustColorKind)
		{
		case Obstacle_Empty:
			nLineColor = ccColor4B(0, 255, 255, 255);
			break;
		case Obstacle_Full:
		case Obstacle_LT:
		case Obstacle_RT:
		case Obstacle_LB:
		case Obstacle_RB:
			nLineColor = ccColor4B(255, 255, 255, 255);
			break;
		}

		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
		{//0 1  2 3
			int nX1 = pTemp->oPosition.nX;
			int nY1 = pTemp->oPosition.nY;

			int nX2 = pTemp->oEndPos.nX;
			int nY2 = pTemp->oEndPos.nY;

			if (!bSinglePlaneCoord)
			{
				SubWorld[0].GetLocalPositionByMps(nX1, nY1, pTemp->oPosition.nZ);
				SubWorld[0].GetLocalPositionByMps(nX2, nY2, pTemp->oEndPos.nZ);
			}

			ccDrawColor4B(nLineColor.r, nLineColor.g, nLineColor.b, nLineColor.a);
			ccDrawLine(ccp(nX1, visibleSize.height - nY1), ccp(nX2, visibleSize.height - nY2));

			if (i == 0)
				centerPos.x = (nX1 + abs(nX2 - nX1) / 2);
			if (i == 1)
				centerPos.y = (visibleSize.height - nY1 + abs(nY1 - nY2) / 2);
		}

		Vec2 points_[] = { Vec2(centerPos.x,centerPos.y) };
		DrawPrimitives::setPointSize(5);
		DrawPrimitives::setDrawColor4B(nLineColor.r, nLineColor.g, nLineColor.b, nLineColor.a);
		DrawPrimitives::drawPoints(points_, 1);

	}
	break;
	case RU_T_POINT:
	{//??
		ccPointSize(4);
		ccDrawColor4B(0, 255, 255, 130);
		KRUPoint* pTemp = (KRUPoint*)pPrimitives;
		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
		{
			int nX = pTemp->oPosition.nX;
			int nY = pTemp->oPosition.nY;
			if (!bSinglePlaneCoord)
				SubWorld[0].GetLocalPositionByMps(nX, nY, pTemp->oPosition.nZ);
			/*m_Canvas.DrawPixel(nX, nY, g_RGB(pTemp->Color.Color_b.r,
			pTemp->Color.Color_b.g, pTemp->Color.Color_b.b));*/
			ccDrawPoint(ccp(nX, visibleSize.height - nY));
		}
	}
	break;
	case RU_T_IMAGE_4:
	{
		KRUImage4* pTemp = (KRUImage4*)pPrimitives;
		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
		{
			bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);

			if (!bgCur) continue;

			ccRectTexture2D.size = bgCur->getContentSize();

			RECT	rc;
			rc.left = 0;             //?????λ?? oImgRBPos
			rc.top = 0;             //?????λ??
			rc.right = pTemp->oImgRBPos.nX; //??????е???
			rc.bottom = pTemp->oImgRBPos.nY; //??????е???
			if (rc.left < ccRectTexture2D.origin.x)
				rc.left = ccRectTexture2D.origin.x;
			if (rc.top < ccRectTexture2D.origin.y)
				rc.top = ccRectTexture2D.origin.y;

			if (rc.right > ccRectTexture2D.size.width)
				rc.right = ccRectTexture2D.size.width;
			if (rc.bottom > ccRectTexture2D.size.height)
				rc.bottom = ccRectTexture2D.size.height;

			/*	if (_scaleVer != 0)
					ccRectTexture2D.size = ccRectTexture2D.size / _scaleVer;*/

					//ccRectTexture2D = CCRectMake(pTemp->oImgLTPos.nX,pTemp->oImgLTPos.nY,rc.right,rc.bottom);
			ccRectTexture2D = CCRectMake(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY - ccRectTexture2D.size.height, rc.right, rc.bottom);

			switch (m_AdjustColorKind)
			{
			case kind_color_freeze: //??
				bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
				break;
			case kind_color_stun:   //??
				bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
				break;
			case kind_color_poison: //??
				bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
				break;
			default:
				bgCur->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);//GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR
				break;
			}

			setInRect_temp(bgCur, 0, 0, ccRectTexture2D);
			//bgCur->getTexName(ccRectTexture2D); 

		}
	}
	break;
	case RU_T_IMAGE:
	{

		KRUImage* pTemp = (KRUImage*)pPrimitives;
		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
		{
			switch (pTemp->nType)
			{
			case ISI_T_SPR:
			{
				if (!pTemp->szImage[0])
					break;
				/*if (strstr(pTemp->szImage, "10160.spr"))
					t_sprintf(pTemp->szImage, "%s", "\\游戏资源\\地图动画\\熔岩\\10160.spr");*/
				if (strstr(pTemp->szImage, "\\游戏资源\\地图动画\\熔岩\\10160.spr")) 
				{
				//if (strstr(pTemp->szImage, "shengguanqindun.spr")) {
					break;
				}

				bgCur = ccgetTxtData(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);

				if (!bgCur)
					break;



				ccRectTexture2D.size = bgCur->getContentSize();
				ccRectTexture2D.origin.x = NewscrX + origin.x;
				ccRectTexture2D.origin.y = origin.y + visibleSize.height - NewscrY - ccRectTexture2D.size.height;

				/*
						char* str = strstr(pTemp->szImage, "\\spr\\obj");

						if (str) {
							Label* lbl = (Label*)this->getChildByTagKey(pTemp->szImage);
							if (!lbl) {
								lbl = Label::createWithTTF(pTemp->szImage, _language_FontPath, __FontSize);
								lbl->setTagbyKey(pTemp->szImage);
								this->addChild(lbl);
							}

							if(strstr(pTemp->szImage,"box001.spr" )){
								lbl->setString("abc");
							}else
								lbl->setString(str);
							lbl->setPosition(ccRectTexture2D.origin);
						}

		*/


				switch (m_AdjustColorKind)
				{
				case kind_color_freeze:
					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
					break;
				case kind_color_stun:
					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
					break;
				case kind_color_poison:
					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
					break;
				case kind_color_hide: //tang hinh
					{
						auto shader = GLProgramCache::getInstance()->getGLProgram("Shaders/blur");
						if (!shader) {
							shader = GLProgram::createWithFilenames("Shaders/blur.vsh", "Shaders/blur.fsh");
							GLProgramCache::getInstance()->addGLProgram(shader, "Shaders/blur");
						}
						bgCur->changeShaderProgram("Shaders/blur");
					}
					break;
				default:
					bgCur->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);
					break;
				}

				if (_scaleVer == IMAGE_RENDER_STYLE_ALPHA_COLOR_3D && pTemp->bRenderStyle == IMAGE_RENDER_STYLE_ALPHA_COLOR_3D)
				{//绘制残影
					float _a = (1.0f * pTemp->Color.Color_b.a) / 255; //透明度
					if (nGameShader_NpcBlur)
					{
						//glUseProgram(nGameShader_NpcBlur->getProgram());
						GLfloat colors_[4] = { 0.0f,0.0f,0.0f,_a }; //动态设置透明度
						nGameShader_NpcBlur->setUniformLocationWith4fv(m_nUniformColor_NpcBlur, colors_, 1);
					}
					bgCur->changeShaderProgram(GLProgram::KCCShader_ClearBlackColor);
				}

				setInRect_temp(bgCur, 0, 0, ccRectTexture2D);
			}
			break;
			case ISI_T_BITMAP16:
			{//
			 //char mjpgPath[256];
				char nSprFileKey[64] = { 0 };
				CCTexture2D* nPicTexture = NULL;
				if (strstr(pTemp->szImage, ".jpg") || strstr(pTemp->szImage, ".png"))
				{
					DWORD nFielpahtdwid = g_FileName2Id(pTemp->szImage);
					t_sprintf(nSprFileKey, "%u-%d", nFielpahtdwid, 0);
					nPicTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFileKey);
					int m_converType = TYPE_CONVER_ALL;
					if (nPicTexture == NULL)
					{
						XPackElemFileRef m_PackRef;
						ZeroMemory(&m_PackRef, sizeof(XPackElemFileRef));
						bool m_bHavePicMap = false;

						if (g_pPakList)
							m_bHavePicMap = g_pPakList->pGetFilePath(pTemp->szImage, m_PackRef, m_converType);

						if (m_bHavePicMap)
						{
							char* sBuf = NULL;
							sBuf = (char*)malloc(m_PackRef.nSize + 1);
							if (g_pPakList)
								g_pPakList->ElemFileRead(m_PackRef, sBuf, m_PackRef.nSize);
							if (sBuf)
							{
								nPicTexture = CCTextureCache::sharedTextureCache()->addImageWihtData(nSprFileKey, sBuf, m_PackRef.nSize, 0);
								free(sBuf);
								sBuf = NULL;
							}
						}
					}
					if (nPicTexture)
					{
						int nX = pTemp->oPosition.nX;
						int nY = pTemp->oPosition.nY;
						if (bSinglePlaneCoord == false)
							SubWorld[0].GetLocalPositionByMps(nX, nY, pTemp->oPosition.nZ);
						//ccRectTexture2D = CCRectMake(pTemp->oImgLTPos.nX,pTemp->oImgLTPos.nY,rc.right,rc.bottom);
						ccRectTexture2D = CCRectMake(-(nX + origin.x), visibleSize.height - nPicTexture->getContentSize().height + origin.y + nY, nPicTexture->getContentSize().width, nPicTexture->getContentSize().height);
						//pTemp->Color.Color_dw
						switch (m_AdjustColorKind)
						{
						case kind_color_freeze: //??
							nPicTexture->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
							break;
						case kind_color_stun:   //??
							nPicTexture->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
							break;
						case kind_color_poison: //??
							nPicTexture->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
							break;
						case kind_color_hide: //tang hinh
							{
									auto shader = GLProgramCache::getInstance()->getGLProgram("Shaders/blur");
									if (!shader) {
										shader = GLProgram::createWithFilenames("Shaders/blur.vsh", "Shaders/blur.fsh");
										GLProgramCache::getInstance()->addGLProgram(shader, "Shaders/blur");
									}
									nPicTexture->changeShaderProgram("Shaders/blur");

							}
							break;
						default:
							nPicTexture->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);
							break;
						}

						/*if  (!backGroundJpg)
						{
						backGroundJpg->createWithTexture(nPicTexture);
						ParentNode_map->setAnchorPoint(ccp(0,0));
						ParentNode_map->setPosition(ccp(nX,nY));
						ParentNode_map->addChild(backGroundJpg,-3);
						break;
						}
						ParentNode_map->setPosition(ccp(nX,nY));*/
						setInRect_temp(nPicTexture, 0, 0, ccRectTexture2D);
						//nPicTexture->getTexName(ccRectTexture2D); 
					}
				}
			}
			break;
			default:
				break;
			}
		}

	}
	break;
	case RU_T_IMAGE_PART:
	{
		//break;
		int nStartPointX, nStartPointY;
		nStartPointX = xReg * 512;  //???x
		nStartPointY = yReg * 1024; //???y

		 //SubWorld[0].GetLocalPositionByMps(nStartPointX,nStartPointY,0);
		//nBgRegSpr->setPosition(ccp(nStartPointX,visibleSize.height-nStartPointY-512));//????????λ??

		KRUImagePart* pTemp = (KRUImagePart*)pPrimitives;

		for (i = 0; i < nPrimitiveCount; ++i, ++pTemp)
		{
			switch (pTemp->nType)
			{
			case ISI_T_SPR:
			{
				if (!pTemp->szImage[0])
					break;
				bgCur = ccgetTxtData_p(pTemp->szImage, pTemp->nFrame, pTemp->oPosition.nX, pTemp->oPosition.nY, pTemp->oPosition.nZ, &NewscrX, &NewscrY, pTemp->bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear, m_converType);
				if (!bgCur) break;

				ccRectTexture2D.size = bgCur->getContentSize();
				// SubWorld[0].GetMpsByLocalPosition(NewscrX,NewscrY,pTemp->oPosition.nZ);//?????????μ?????????
				RECT	rc;
				rc.left = NewscrX;//???????
				rc.top = NewscrY;
				NewscrX -= pTemp->oImgLTPos.nX;
				NewscrY -= pTemp->oImgLTPos.nY;

				rc.right = NewscrX + pTemp->oImgRBPos.nX;
				rc.bottom = NewscrY + pTemp->oImgRBPos.nY;

				if (rc.left < origin.x)
					rc.left = origin.x;
				if (rc.top < origin.y)
					rc.top = origin.y;

				if (rc.right > visibleSize.width)
					rc.right = visibleSize.width;
				if (rc.bottom > visibleSize.height)
					rc.bottom = visibleSize.height;


				/*if (_scaleVer != 0)
					ccRectTexture2D.size = ccRectTexture2D.size / _scaleVer;*/

				ccRectTexture2D = CCRectMake(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY - ccRectTexture2D.size.height, ccRectTexture2D.size.width, ccRectTexture2D.size.height);

				switch (m_AdjustColorKind)
				{
				case kind_color_freeze: //??
					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_ice);
					break;
				case kind_color_stun:   //??
					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_black);
					break;
				case kind_color_poison: //??
					bgCur->changeShaderProgram(GLProgram::kCCShader_PositionTexture_uColor_green);
					break;
				default:
					bgCur->changeShaderProgram(GLProgram::SHADER_NAME_POSITION_TEXTURE);
					break;
				}
				//bgCur->getTexName(ccRectTexture2D); 
				setInRect_temp(bgCur, 0, 0, ccRectTexture2D);
			}
			break;
			default:
				break;
			}
		}
	}
	break;
	default:
		break;
	}
}


//????滭
void KgameWorld::DrawPrimitives_State(int nNpcIndex, int nstateIdx, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord)
{
	if (!g_GameWorld || !ParentNode_npc || pPrimitives == NULL || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;

	CCNode* nPartNpcNode = NULL;
	char nTempKey[64];
	t_sprintf(nTempKey, "npc_%d", nNpcIndex);
	std::string _npcKey = nTempKey;
	nPartNpcNode = ParentNode_npc->getChildByTagKey(_npcKey); //???NPC?????? ?????к??λ
	if (nPartNpcNode == NULL)
		return;
	CCNode* nPartNode = nPartNpcNode->getChildByTag(UI_EQ_PART_NPC_STATE);//????????
																		  //if (!nPartNode)
																		  //{
																		  // nPartNode = CCNode::create();
																		  //	 nPartNode->setAnchorPoint(ccp(0,0));
																		  //	 nPartNode->setPosition(ccp(0,0));
																		  //	 nPartNpcNode->addChild(nPartNode,2,UI_EQ_PART_NPC_STATE);
																		  // }

	if (pPrimitives[nPos].szImage[0])
	{
		//KAutoCriticalSection AutoLock(m_GameProcessLock);
		CCTexture2D* bgCur = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		char nKey[32];
		t_sprintf(nKey, "state_%d", nstateIdx);
		std::string m_stateKey = nKey;
		bgCur = ccgetTxtData(pPrimitives[nPos].szImage, pPrimitives[nPos].nFrame, pPrimitives[nPos].oPosition.nX, pPrimitives[nPos].oPosition.nY, pPrimitives[nPos].oPosition.nZ, &NewscrX, &NewscrY, pPrimitives[nPos].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
		if (bgCur)
		{//???????????
			CCSprite* nPartSpr = (CCSprite*)(nPartNpcNode->getChildByTagKey(m_stateKey));
			if (!nPartSpr)
			{//?????????? 
				nPartSpr = CCSprite::createWithTexture(bgCur);
				nPartSpr->setAnchorPoint(ccp(0, 0));
				nPartSpr->setTagbyKey(m_stateKey);
				//nPartSpr->setContentSize(nsprSize);
				nPartNpcNode->addChild(nPartSpr, 2);
			}
			CCRectZero.size = bgCur->getContentSize();
			nPartSpr->setTexture(bgCur);
			nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);
			float x, y;
			nPartNpcNode->getPosition(&x, &y);//???????

			NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;//;
			nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
			switch (bpartNo)
			{
			case STATE_PART_HEAD:
			{//?????
			 //nPartSpr->setZOrder(16);
				nPartSpr->setZOrder(16);
			}
			break;
			case STATE_PART_BODY_Q:
			{//???????
				nPartSpr->setZOrder(20);
			}
			break;
			case STATE_PART_BODY_H:
			{//???????
				nPartSpr->setZOrder(-1);
			}
			break;
			case STATE_PART_FOOT:
			{//?????
				nPartSpr->setZOrder(-1);
				//nPartNode->setZOrder(-1);
			}
			break;
			default:
				break;
			}
		}
	}
}

void KgameWorld::DrawPrimitives_NpcBlood(int nNpcIndex, int bloodindex, char* strBloodNo, int nNpcMpsX, int nNpcMpsY, int nOffsetY, bool isClear)
{
	if (!ParentNode_npcblood || !g_GameWorld || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;

	CCNode* NpcBloopParentNode = NULL;
	char nKey[64];
	t_sprintf(nKey, "blood_%d", nNpcIndex);
	std::string nTempKey = nKey;

	if (bloodindex == -1)
	{//删除父节点
		ParentNode_npcblood->removeChildByTagKey(nTempKey, true);
		return;
	}
	NpcBloopParentNode = ParentNode_npcblood->getChildByTagKey(nTempKey);
	if (!NpcBloopParentNode)
	{//???NPC??e??????
		NpcBloopParentNode = CCNode::create();
		NpcBloopParentNode->setAnchorPoint(ccp(0, 0));
		NpcBloopParentNode->setTagbyKey(nTempKey);
		NpcBloopParentNode->setGlobalZOrder(0);
		ParentNode_npcblood->addChild(NpcBloopParentNode, 1);
	}
	CCLabelBMFont* pBloodLabel = NULL;

	if (isClear)
	{
		NpcBloopParentNode->removeChildByTag(bloodindex + 1, true);
		return;
	}

	pBloodLabel = (CCLabelBMFont*)NpcBloopParentNode->getChildByTag(bloodindex + 1);
	if (!pBloodLabel)
	{
		pBloodLabel = CCLabelBMFont::create(strBloodNo, "fonts/number_16_r.fnt");
		pBloodLabel->setGlobalZOrder(-1);
		NpcBloopParentNode->addChild(pBloodLabel, bloodindex + 1, bloodindex + 1);
	}
	//char nBloodInfo[32];
	//t_sprintf(nBloodInfo,"%s",strBloodNo);
	//pBloodLabel->setColor(Color3B::GREEN);
	pBloodLabel->setString(strBloodNo);
	int NewscrX = nNpcMpsX, NewscrY = nNpcMpsY;
	SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, 0);
	pBloodLabel->setPosition(ccp(NewscrX, visibleSize.height - NewscrY + nOffsetY));
}

void KgameWorld::DrawPrimitives_NpcOther(int nNpcIndex, int m_Kind, bool isClear)
{
	//BatchLable::GetInstance()->ClearAllSubLable();
	if (!lifeBatchNode || !ParentNode_npcother || !g_GameWorld || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;

	char nKey[64];
	t_sprintf(nKey, "other_%d", nNpcIndex);
	std::string otherKey = nKey;
	CCNode* nNpcOtherNode = NULL;
	nNpcOtherNode = (CCNode*)ParentNode_npcother->getChildByTagKey(otherKey);
	if (!nNpcOtherNode)
	{
		nNpcOtherNode = CCNode::create();
		nNpcOtherNode->setAnchorPoint(ccp(0, 0));
		nNpcOtherNode->setTagbyKey(otherKey);
		ParentNode_npcother->addChild(nNpcOtherNode, 1);
	}
	if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
		(m_Kind == kind_player || m_Kind == kind_partner) && Npc[nNpcIndex].m_Hide.nTime > 0)//??????еж?????????????????? ?????
	{
		nNpcOtherNode->setVisible(false);
		/*Sprite *life =(Sprite*) lifeBatchNode->getChildByName(otherKey);
		if (life)
		life->setVisible(false);*/

		return;
	}
	int NewscrX, NewscrY, mapidx;
	Npc[nNpcIndex].GetMpsPos(&NewscrX, &NewscrY, &mapidx);
	SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, 0);
	nNpcOtherNode->setPosition(ccp(NewscrX, visibleSize.height - NewscrY));
	int chatPosOffset = 0;
	if (nNpcOtherNode)
	{//????滭???? ???  NPC_NAME
		if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
			(m_Kind == kind_player || m_Kind == kind_partner) && Npc[nNpcIndex].m_Hide.nTime > 0)
		{
			nNpcOtherNode->setVisible(false);
			/*Sprite *life = (Sprite*)lifeBatchNode->getChildByName(otherKey);
			if (life)
			life->setVisible(false);*/

			return;
		}

		if (!nNpcOtherNode->isVisible())
			nNpcOtherNode->setVisible(true);

		float nCurLife = Npc[nNpcIndex].m_CurrentLife;
		float nCurMaxLife = Npc[nNpcIndex].m_CurrentLifeMax;
		float nCurScaleX = nCurLife / nCurMaxLife;
		int   nOffHeight = Npc[nNpcIndex].GetNpcPate();
		int xMps, yMps, nMap1;
		Npc[nNpcIndex].GetMpsPos(&xMps, &yMps, &nMap1);

		//?????????
		Label* objnamelabel = NULL; //LabelTTF *
		LabelTTF* itemTanlabel = NULL;
		objnamelabel = (Label*)nNpcOtherNode->getChildByTag(NPC_NAME); //
		CCSprite* npcLifespr = NULL;
		npcLifespr = (CCSprite*)nNpcOtherNode->getChildByTag(NPC_LIFE);
		//npcLifespr = (CCSprite *)lifeBatchNode->getChildByName(otherKey);
		if (!npcLifespr)
		{
			//auto pinfo = AutoPolygon::generatePolygon("ui/state/life_normal.png");
			//npcLifespr = Sprite::create(pinfo);
			npcLifespr = CCSprite::create("ui/state/life_normal.png");//Arial
			nNpcOtherNode->addChild(npcLifespr, 10, NPC_LIFE);

			//npcLifespr = Sprite::createWithTexture(lifeBatchNode->getTexture());
			//lifeBatchNode->addChild(npcLifespr,1, otherKey);
			//npcLifespr->setTag(0);
		}
		//std::string sTempName = Npc[nNpcIndex].Name;

		char nTempName[128];
		ZeroMemory(nTempName, sizeof(nTempName));

		t_sprintf(nTempName, "%s", Npc[nNpcIndex].Name);

		//	
	//		t_sprintf(vName, "%s", strNpcInfo.at(nTempName).c_str());
		string s(nTempName);
		std::unordered_map<std::string, std::string>::iterator it = strNpcInfo.find(s);

		if (it != strNpcInfo.end()) {
			t_sprintf(nTempName, "%s", it->second.c_str());
		}
		else
			t_sprintf(nTempName, "%s", translate(nTempName).c_str());

		//t_sprintf(nTempName, "%s", "abcd");

		if (Npc[nNpcIndex].m_FreezeState.nTime || Npc[nNpcIndex].m_PoisonState.nTime || Npc[nNpcIndex].m_ConfuseState.nTime || Npc[nNpcIndex].m_StunState.nTime || Npc[nNpcIndex].m_Hide.nTime || Npc[nNpcIndex].m_randmove.nTime)
		{
			char vName[8];
			ZeroMemory(vName, sizeof(vName));
			strcat(nTempName, "(");
			if (Npc[nNpcIndex].m_FreezeState.nTime)
				t_sprintf(vName, "%s", translate(strCoreInfo["STATE_FREEZE"].c_str()).c_str());  //"冰"
			if (Npc[nNpcIndex].m_PoisonState.nTime)
				t_sprintf(vName, "%s", translate(strCoreInfo["STATE_POISON"].c_str()).c_str()); //毒
			if (Npc[nNpcIndex].m_ConfuseState.nTime)
				t_sprintf(vName, "%s", translate(strCoreInfo["STATE_CONFUSE"].c_str()).c_str());//乱
			if (Npc[nNpcIndex].m_StunState.nTime)
				t_sprintf(vName, "%s", translate(strCoreInfo["STATE_STUN"].c_str()).c_str());//晕
			if (Npc[nNpcIndex].m_randmove.nTime)
				t_sprintf(vName, "%s", translate(strCoreInfo["STATE_RANDOM_MOVE"].c_str()).c_str());// 恐
			if (Npc[nNpcIndex].m_Hide.nTime)
				t_sprintf(vName, "%s", translate(strCoreInfo["STATE_HIDE"].c_str()).c_str());//隐

			strcat(nTempName, translate(vName).c_str());
			strcat(nTempName, ")");
			//offset =2;
		}

		if (!objnamelabel)
		{
			/*ccFontDefinition strokeTextDef;
			strokeTextDef._fontSize = __FontSize;
			strokeTextDef._fontName = std::string(_language_FontPath);// std::string(_language_FontPath);//_language_FontPath
			strokeTextDef._stroke._strokeEnabled = true;
			strokeTextDef._stroke._strokeColor = Color3B::BLACK;
			strokeTextDef._stroke._strokeSize = 2;
			strokeTextDef._fontFillColor = Color3B::WHITE;
			strokeTextDef._alignment = TextHAlignment::CENTER;
			objnamelabel = (Label*) LabelTTF::createWithFontDefinition(nTempName, strokeTextDef);*/
			//TTFConfig ttfConfig(_language_FontPath, __FontSize);


            //TTFConfig ttfConfig(_language_FontPath, __FontSize);
            //objnamelabel = Label::createWithTTF(ttfConfig, nTempName, TextHAlignment::CENTER);
            //objnamelabel->enableOutline(Color4B::BLACK, 1);
			
            objnamelabel = Label::createWithBMFont("fonts/font_14.fnt", nTempName, TextHAlignment::CENTER);
            nNpcOtherNode->addChild(objnamelabel, 1, NPC_NAME);

		}

		if (objnamelabel)
		{
			/*
			if (_clientlanguage == LANGUAGE_KIND_CN)
				objnamelabel->setString(G2U(nTempName).c_str());
			else
				objnamelabel->setString(nTempName);
				*/
				//objnamelabel->setString(translate2(nTempName).c_str());


			objnamelabel->setString(nTempName);


			// 
			//objnamelabel->setString(translate("testnpc").c_str());
			/*char nkey[32];
			int nMapID, mapPosx, mapPosy;
			Npc[nNpcIndex].GetMpsPos(&mapPosx, &mapPosy, &nMapID);
			POINT nTempOS = SubWorld[0].getCellPos(mapPosx, mapPosy);
			t_sprintf(nkey, "%d %d", nTempOS.x, nTempOS.y);
			objnamelabel->setString(nkey);*/

			if (nIsHideName)
			{
				if (objnamelabel->isVisible())
					objnamelabel->setVisible(false);
			}

			if (!nIsHideName)
			{
				if (!objnamelabel->isVisible())
					objnamelabel->setVisible(true);
			}

		}

		ccColor3B nNameColor = Color3B::WHITE;
		CCSprite* npcSexspr = NULL;
		Label* nShowMsgLabel = NULL;
		switch (m_Kind)
		{
		case kind_player:
		{//
			int nTempHeight = nOffHeight;
			char* nPath = NULL;
			CCNode* objautoplaylabel = NULL;
			CCNode* ReBornLabel = NULL;
			CCNode* vipLabel = NULL;
			CCNode* _gmLabel = NULL;
			LabelTTF* ToneNameLabel = NULL;
			CCNode* nTempNode = NULL;
			LabelTTF* nTitleLabel = NULL;
			CCSprite* tanZuoSpr = NULL;
			CCSprite* tanYouSpr = NULL;
			CCSprite* tanCenterSpr = NULL;

			itemTanlabel = (LabelTTF*)nNpcOtherNode->getChildByTag(PLAYER_TAN);
			tanZuoSpr = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_TAN_ZUO);
			tanYouSpr = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_TAN_YOU);
			tanCenterSpr = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_TAN_CEBTER);
			if (Npc[nNpcIndex].m_BaiTan)
			{//?????????  PLAYER_TAN
				if (!itemTanlabel)
				{
					ccFontDefinition strokeTextDef;
					strokeTextDef._fontSize = 14;
					strokeTextDef._fontName = std::string(_language_FontPath);//_language_FontPath
					strokeTextDef._stroke._strokeEnabled = true;
					strokeTextDef._stroke._strokeColor = Color3B::BLACK;
					strokeTextDef._stroke._strokeSize = 2;
					strokeTextDef._fontFillColor = Color3B::WHITE;
					strokeTextDef._alignment = kCCTextAlignmentCenter;
					char nstrName[64] = { 0 };
					Npc[nNpcIndex].GetstrInfo(STR_SHOP_NAME, nstrName);
					//itemTanlabel->setString(UTEXT(nstrName,1).c_str());
					itemTanlabel = LabelTTF::createWithFontDefinition(translate(nstrName).c_str(), strokeTextDef);
					//itemTanlabel =  StrokeLabel::createWithAttribute(UTEXT(nstrName,1).c_str(),UI_GAME_FONT_SONG,14,Color3B::YELLOW,Color3B::RED,0.2,true);
					nNpcOtherNode->addChild(itemTanlabel, 2, PLAYER_TAN);
				}

				char nTempSprPath[128];
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				if (!tanCenterSpr)
				{
					t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－中.spr");
					//g_StrLower(nTempSprPath);
					bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
					if (bgCur)
					{
						tanCenterSpr = CCSprite::createWithTexture(bgCur);

						float nOffsetX = itemTanlabel->getContentSize().width / bgCur->getContentSize().width;
						tanCenterSpr->setScaleX(nOffsetX);
						nNpcOtherNode->addChild(tanCenterSpr, 1, PLAYER_TAN_CEBTER);
					}
				}

				if (!tanZuoSpr)
				{
					t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－左.spr");
					//g_StrLower(nTempSprPath);
					bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
					if (bgCur)
					{
						tanZuoSpr = CCSprite::createWithTexture(bgCur);
						nNpcOtherNode->addChild(tanZuoSpr, 1, PLAYER_TAN_ZUO);
					}
				}

				if (!tanYouSpr)
				{
					t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－右.spr");
					//g_StrLower(nTempSprPath);
					bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
					if (bgCur)
					{
						tanYouSpr = CCSprite::createWithTexture(bgCur);
						nNpcOtherNode->addChild(tanYouSpr, 1, PLAYER_TAN_YOU);
					}
				}
			}
			else
			{
				if (itemTanlabel)
				{
					nNpcOtherNode->removeChild(itemTanlabel, true);
					itemTanlabel = NULL;
				}

				if (tanZuoSpr)
				{
					nNpcOtherNode->removeChild(tanZuoSpr, true);
					tanZuoSpr = NULL;
				}

				if (tanYouSpr)
				{
					nNpcOtherNode->removeChild(tanYouSpr, true);
					tanYouSpr = NULL;
				}
				if (tanCenterSpr)
				{
					nNpcOtherNode->removeChild(tanCenterSpr, true);
					tanCenterSpr = NULL;
				}
			}

			if (npcSexspr)
				npcSexspr->setVisible(false);

			switch (Npc[nNpcIndex].m_CurrentCamp)
			{
			case camp_begin:  //????
				break;
			case camp_justice://????
				nNameColor = Color3B::ORANGE;
				break;
			case camp_evil:   //а??
				nNameColor = Color3B::MAGENTA;
				break;
			case camp_balance://????
				nNameColor = Color3B::GREEN;
				break;
			case camp_free://???
				nNameColor = Color3B::RED;
				break;
			case camp_blue://????
				break;
			case camp_green://???
				break;
			default:
				break;
			}

			//objnamelabel->enableOutline(Color4B::BLACK,);
			//objnamelabel->setTextColor(Color4B::WHITE);
			//

			objnamelabel->setColor(nNameColor);

			if (_openAutoPlyer > 0 && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex && Npc[nNpcIndex].m_FightMode)
			{
				_openAutoPlyer--;
				if (_openAutoPlyer <= 0 && !_clientOperation)//时间到 还没有操作 开始打开 助手面板
					autoCallback(NULL, true);
			}

			if (IsChangeTong > 0 && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{
				IsChangeTong--;
				if (IsChangeTong <= 0)
				{
					if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
					{
#ifdef WIN32
						Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNameID(g_FileName2Id(Npc[nNpcIndex].TongName));               //??????? 
#else
						char nTempNmae[64];
						t_sprintf(nTempNmae, "%s", Npc[nNpcIndex].TongName);
						Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNameID(g_CheckFileExist(nTempNmae));
#endif
					}

					//autoCallback(NULL);

					QueryAllChannel();

					KIniFile accinfo;
					int  nSkillIdx = 0, uGenre = 0;
					char nStrPath[128];
					bool iSave = false;
					if (accinfo.Load(ACC_FILE_PATH, true))
					{
						char nTmepKey[64];
						t_sprintf(nTmepKey, "skill_%u", g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
						if (accinfo.IsSectionExist(nTmepKey))
						{
							iSave = false;
							accinfo.GetInteger(nTmepKey, "left", 0, &nSkillIdx);
							accinfo.GetInteger(nTmepKey, "genre", 0, &uGenre);
							accinfo.GetString(nTmepKey, "path", "", nStrPath, sizeof(nStrPath));
						}
						else
							iSave = true;

						accinfo.Clear();
					}

					if (nSkillIdx > 0)
						setattackSprInfo(nSkillIdx, uGenre, nStrPath, iSave);
				}
			}

			if (nIsShowTitle)
			{
				float nTempOffsetX = 0;
				char nTempTongName[32];
				ZeroMemory(nTempTongName, sizeof(nTempTongName));
				if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
				{//???? ?????????
				 //CCMessageBox("tongmane","test");
					ccFontDefinition strokeTextDef;
					strokeTextDef._fontSize = __FontSize;
					strokeTextDef._fontName = std::string(_language_FontPath);//_language_FontPath
					strokeTextDef._stroke._strokeEnabled = true;
					strokeTextDef._stroke._strokeColor = Color3B::BLACK;
					strokeTextDef._stroke._strokeSize = 2;
					strokeTextDef._fontFillColor = nNameColor;//Color3B::WHITE;
					strokeTextDef._alignment = kCCTextAlignmentCenter;

					ToneNameLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(NPC_TONG);
					switch (Npc[nNpcIndex].m_nFigure)  //????λ
					{
						/*
						enumTONG_FIGURE_MEMBER,				// ????
						enumTONG_FIGURE_MANAGER,			    // ???
						enumTONG_FIGURE_DIRECTOR,			// ????
						enumTONG_FIGURE_MASTER,				// ????
						*/
					case enumTONG_FIGURE_MEMBER://????
						//t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(帮众)");
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_MEMBER"].c_str()).c_str());
						break;
					case enumTONG_FIGURE_MANAGER:
						//	t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(队长)");
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_MANAGER"].c_str()).c_str());
						break;
					case enumTONG_FIGURE_DIRECTOR: //????
					//	t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(长老)");
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_DIRECTOR"].c_str()).c_str());
						break;
					case enumTONG_FIGURE_MASTER:
						//	t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(帮主)");
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_MASTER"].c_str()).c_str());
						break;
					default:
						//t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(野人)");
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_ANCHORITE"].c_str()).c_str());
						break;
					}
					// t_sprintf(nTempTongName,Npc[nNpcIndex].TongName);

					if (!ToneNameLabel)
					{
						ToneNameLabel = LabelTTF::createWithFontDefinition(translate(nTempTongName).c_str(), strokeTextDef);
						//ToneNameLabel =  StrokeLabel::createWithAttribute(UTEXT(nTempTongName,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
						// nTitleLabel =  LabelTTF::create(UTEXT(PlayerRank,1).c_str(),_language_FontPath,12);//Arial
						ToneNameLabel->setColor(nNameColor);
						ToneNameLabel->setPosition(ccp(0, nTempHeight + 13));
						nNpcOtherNode->addChild(ToneNameLabel, 1, NPC_TONG);
					}

					ToneNameLabel->setString(nTempTongName);
					ToneNameLabel->setPosition(ccp(0, nTempHeight + 13));
					nTempHeight += 14;
				}
				else
				{//????
					nTitleLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(NPC_TONG);
					if (nTitleLabel)
						nNpcOtherNode->removeChild(nTitleLabel, true);
				}

				if (Npc[nNpcIndex].m_btRankFFId > 0 && Npc[nNpcIndex].m_btRankFFId != 88 && Npc[nNpcIndex].m_btRankFFId != 99)
				{//spr???	
				 //PaintHonor(m_btRankFFId,nMpsX,nMpsY,6);	         //???spr???	
					nPath = "\\spr\\skill\\special\\skill_heart.spr";  //?????????
					//SetClientSpr(nPath,nMpsX,nMpsY+50,0,8);
				}
				//转生
				if (Npc[nNpcIndex].nReBorn > 0)
				{
					ReBornLabel = nNpcOtherNode->getChildByTag(PLAYER_REBORN);
					if (!ReBornLabel)
					{
						nPath = "\\spr\\skill\\others\\totempole_phoenix.spr";
						ReBornLabel = KuiShowSprite::create(nPath, 0, nTempHeight + 20, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
						((KuiShowSprite*)ReBornLabel)->setShowVisible(true);
						nNpcOtherNode->addChild(ReBornLabel, 1, PLAYER_REBORN);
					}
					CCSize nTempSize = ((KuiShowSprite*)ReBornLabel)->getShowSize();
					((KuiShowSprite*)ReBornLabel)->setShowPosition(0 - nTempSize.width / 2, nTempHeight + 20);
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_REBORN))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}
				//gm称号
				if (Npc[nNpcIndex].m_isGm == 1)
				{
					_gmLabel = nNpcOtherNode->getChildByTag(PLAYER_GM);

					if (!_gmLabel)
					{
						nPath = "\\spr\\gm\\gm01.spr";
						_gmLabel = KuiShowSprite::create(nPath, 0, 0, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
						((KuiShowSprite*)_gmLabel)->setShowVisible(true);
						nNpcOtherNode->addChild(_gmLabel, 1, PLAYER_GM);
					}

					CCSize nTempSize = ((KuiShowSprite*)_gmLabel)->getShowSize();
					((KuiShowSprite*)_gmLabel)->setShowPosition(0 - nTempSize.width / 2, nTempHeight + 22);
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_GM))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}

				//vip 光环
				if (Npc[nNpcIndex].m_IsVip)
				{
					vipLabel = nNpcOtherNode->getChildByTag(PLAYER_VIP);
					if (!vipLabel)
					{
						nPath = "\\spr\\skill\\门派进阶\\金.spr";
						switch (Npc[nNpcIndex].m_Series)
						{
						case series_water:
							nPath = "\\spr\\skill\\门派进阶\\水.spr";
							break;
						case series_wood:
							nPath = "\\spr\\skill\\门派进阶\\木.spr";
							break;
						case series_metal:
							nPath = "\\spr\\skill\\门派进阶\\金.spr";
							break;
						case series_fire:
							nPath = "\\spr\\skill\\门派进阶\\火.spr";
							break;
						case series_earth:
							nPath = "\\spr\\skill\\门派进阶\\土.spr";
							break;
						}
						//nPath = "\\spr\\skill\\others\\huangdi.spr";
						vipLabel = KuiShowSprite::create(nPath, 0, 0, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
						((KuiShowSprite*)vipLabel)->setShowVisible(true);
						nNpcOtherNode->addChild(vipLabel, 1, PLAYER_VIP);
					}

					CCSize nTempSize = ((KuiShowSprite*)vipLabel)->getShowSize();
					((KuiShowSprite*)vipLabel)->setShowPosition(0 - nTempSize.width / 2, -nTempSize.height / 4 /*nTempHeight- 20*/);
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_VIP))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}
				//CCNode *nTempNode=NULL;
				if (Npc[nNpcIndex].m_PifengType > 0)
				{
					nTempNode = PaintPifeng(Npc[nNpcIndex].m_PifengType, nNpcOtherNode, 0, nOffHeight - 20);
					if (nTempNode)
					{
						CCSize nTempSize = ((KuiShowSprite*)nTempNode)->getShowSize();
						((KuiShowSprite*)nTempNode)->setShowPosition(0 - nTempSize.width - 15, nOffHeight - nTempSize.height / 2);
					}
					// objnamelabel->setPosition(ccp(0,nOffHeight));
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_PIFENG))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}

				objnamelabel->setPosition(ccp(0, nOffHeight));
				CCSprite* sitOrHorse = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_SIT_HORSE);
				if (Npc[nNpcIndex].m_MaskType > 0)
				{
					int m_nWidth, m_nHeight, nFrams;
					CCTexture2D* bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					nPath = NULL;
					if (Npc[nNpcIndex].m_bRideHorse)  //????????? ???????
						nPath = "\\spr\\ui3\\npc\\actionicon_ridehorse.spr";//Spr
					else if (Npc[nNpcIndex].m_Doing == do_sit)
						nPath = "\\spr\\ui3\\npc\\actionicon_sit.spr";

					if (!sitOrHorse && nPath)
					{
						bgCur = _getinidata.findinidata_one(nPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_COUNT);
						if (bgCur)
						{
							sitOrHorse = CCSprite::createWithTexture(bgCur);
							sitOrHorse->setAnchorPoint(ccp(0, 0));
							nNpcOtherNode->addChild(sitOrHorse, 1, PLAYER_SIT_HORSE);
						}
					}
					if (!nPath && sitOrHorse)
					{
						nNpcOtherNode->removeChild(sitOrHorse, true);
						sitOrHorse = NULL;
					}

					if (sitOrHorse)
						sitOrHorse->setPosition(ccp(objnamelabel->getContentSize().width / 2 + 5, 1.0 * nOffHeight - sitOrHorse->getContentSize().height / 2));
				}
				else
				{//
					if (sitOrHorse)
						nNpcOtherNode->removeChild(sitOrHorse, true);
				}

				char PlayerRank[32] = { 0 };
				ccFontDefinition strokeTextDef;
				strokeTextDef._fontSize = __FontSize;
				strokeTextDef._fontName = std::string(_language_FontPath);//_language_FontPath
				strokeTextDef._stroke._strokeEnabled = true;
				strokeTextDef._stroke._strokeColor = Color3B::BLACK;
				strokeTextDef._stroke._strokeSize = 2;
				strokeTextDef._fontFillColor = Color3B::MAGENTA;//Color3B::WHITE;
				strokeTextDef._alignment = kCCTextAlignmentCenter;
				if (Npc[nNpcIndex].m_CurNpcTitle > 0)
				{//????????
					nTitleLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(PLAYER_TITLE);
					g_PlayerTitle.GetString(1 + 1, "TitleName", "", PlayerRank, sizeof(PlayerRank));
					//nTitleLabel =  LabelTTF::create(UTEXT(PlayerRank,1).c_str(),_language_FontPath,12,nSize,kCCTextAlignmentCenter);//Arial
					if (!nTitleLabel)
					{
						nTitleLabel = LabelTTF::createWithFontDefinition(translate(PlayerRank).c_str(), strokeTextDef);
						//  nTitleLabel =  StrokeLabel::createWithAttribute(UTEXT(PlayerRank,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
						nTitleLabel->setColor(Color3B::MAGENTA);
						nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
						nNpcOtherNode->addChild(nTitleLabel, 1, PLAYER_TITLE);
					}

					nTitleLabel->setString(translate(PlayerRank).c_str());
					nTitleLabel->setPosition(ccp(0, nTempHeight + 13));

				}
				else if (Npc[nNpcIndex].m_NpcTitle > 0)
				{
					nTitleLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(PLAYER_TITLE);
					g_PlayerTitle.GetString(Npc[nNpcIndex].m_NpcTitle + 1, "TitleName", "", PlayerRank, sizeof(PlayerRank));
					//nTitleLabel =  LabelTTF::create(UTEXT(PlayerRank,1).c_str(),_language_FontPath,12,nSize,kCCTextAlignmentCenter);//Arial
					if (!nTitleLabel)
					{
						// nTitleLabel =  StrokeLabel::createWithAttribute(UTEXT(PlayerRank,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
						nTitleLabel = LabelTTF::createWithFontDefinition(translate(PlayerRank).c_str(), strokeTextDef);
						nTitleLabel->setColor(Color3B::MAGENTA);
						nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
						nNpcOtherNode->addChild(nTitleLabel, 1, PLAYER_TITLE);
					}
					nTitleLabel->setString(translate(PlayerRank).c_str());
					nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
				}
				else if (Npc[nNpcIndex].m_btRankId > 0)
				{//????????

					nTitleLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(PLAYER_TITLE);
					g_RankTabSetting.GetString(Npc[nNpcIndex].m_btRankId, "RANKSTR", "", PlayerRank, sizeof(PlayerRank));
					if (!nTitleLabel)
					{
						//nTitleLabel =  StrokeLabel::createWithAttribute(UTEXT(PlayerRank,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
						nTitleLabel = LabelTTF::createWithFontDefinition(translate(PlayerRank).c_str(), strokeTextDef);
						nTitleLabel->setColor(Color3B::MAGENTA);
						nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
						nNpcOtherNode->addChild(nTitleLabel, 1, PLAYER_TITLE);
					}
					nTitleLabel->setString(translate(PlayerRank).c_str());
					nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
				}
				else
				{//????
					nTitleLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(PLAYER_TITLE);
					if (nTitleLabel)
						nNpcOtherNode->removeChild(nTitleLabel, true);
				}
			}
			else
			{//???????????????????Щ???
				CCNode* nTempNode = NULL;
				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_PIFENG))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_REBORN))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_GM))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_VIP))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_SIT_HORSE))
					nNpcOtherNode->removeChild(nTempNode, true);

				nTitleLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(PLAYER_TITLE);
				if (nTitleLabel)
					nNpcOtherNode->removeChild(nTitleLabel, true);

				nTitleLabel = (LabelTTF*)nNpcOtherNode->getChildByTag(NPC_TONG);
				if (nTitleLabel)
					nNpcOtherNode->removeChild(nTitleLabel, true);

				objnamelabel->setPosition(ccp(0, nOffHeight));
			}


			if (m_Kind == kind_player && itemTanlabel)
			{
				itemTanlabel->setColor(Color3B::YELLOW);
				itemTanlabel->setPosition(ccp(0, nTempHeight + 30));

				if (tanZuoSpr)
				{
					tanZuoSpr->setPosition(ccp(-itemTanlabel->getContentSize().width / 2 - tanZuoSpr->getContentSize().width, nTempHeight + 30));
				}

				if (tanCenterSpr)
				{
					tanCenterSpr->setPosition(ccp(0, nTempHeight + 30));
				}

				if (tanYouSpr)
				{
					tanYouSpr->setPosition(ccp(itemTanlabel->getContentSize().width / 2 + tanYouSpr->getContentSize().width - 1, nTempHeight + 30));
				}
			}

			if (m_Kind == kind_player && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{
				int h = 0;
				objautoplaylabel = nNpcOtherNode->getChildByTag(PLAYER_AUTO);
				if (nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex && g_pCoreShell && g_pCoreShell->GetAutoplayid())	//??????????
				{
					if (!objautoplaylabel)
					{
						h = nTempHeight + 2;
						if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
							h = nTempHeight - 12;
						nPath = "\\spr\\Ui3\\剑侠助手\\state_autofight.spr";
						objautoplaylabel = KuiShowSprite::create(nPath, 0, h, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, true, RUIMAGE_RENDER_FLAG_REF_SPOT);
						((KuiShowSprite*)objautoplaylabel)->setShowVisible(true);
						nNpcOtherNode->addChild(objautoplaylabel, 1, PLAYER_AUTO);
					}
				}
				else
				{
					if (objautoplaylabel)
					{
						((KuiShowSprite*)objautoplaylabel)->removeShowSprite();
						nNpcOtherNode->removeChild(objautoplaylabel, true);
						objautoplaylabel = NULL;
					}
				}

				if (g_pCoreShell && g_pCoreShell->GetAutoplayid())
				{
					if (objautoplaylabel)
					{
						h = nTempHeight + 2;
						if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
							h = nTempHeight - 12;

						CCSize nTempSize = ((KuiShowSprite*)objautoplaylabel)->getShowSize();
						((KuiShowSprite*)objautoplaylabel)->setShowPosition(0, h);  //ccp(0,nOffHeight+20)  nTempSize.width/2
					}
				}
			}
			npcLifespr->setPosition(ccp(0, nOffHeight - 10));
            CCLOG("HP PLAYER 2");
			//npcLifespr->setPosition(ccp(NewscrX, visibleSize.height -NewscrY + nOffHeight - 12));
			CCTexture2D* plifeTexture = NULL;
			CCRect CCRectLife = CCRectMake(0, 0, 0, 0);
			//0  ??????? 1 ??д? 2 ????
			int nPk = Npc[nNpcIndex].m_nPKFlag;//Player[Npc[nNpcIndex].GetNpcPepoleID()].m_cPK.GetNormalPKState();//g_pCoreShell->GetGameData(GDI_PK_SETTING,0,0);
			switch (nPk)
			{
			case 0:
			{//????
				plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_normal.png");
			}
			break;
			case 1:
			{//?д?
				plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_pk.png");
			}
			break;
			case 2:
			{//???
				plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_tusha.png");
			}
			break;
			default:
				break;
			}

			if (plifeTexture)
			{
				CCRectLife.size = plifeTexture->getContentSize();
				//npcLifespr->setTexture(plifeTexture);
				//npcLifespr->setTextureRect(CCRectLife, false, CCRectLife.size);
				npcLifespr->initWithTexture(plifeTexture);
				//npcLifespr->setColor(ccColor3B::ORANGE);
			}
			npcLifespr->setScaleX(nCurScaleX);

			if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
				Npc[nNpcIndex].m_Kind == kind_player && nPk != 2)
			{
				npcLifespr->setVisible(false);
				break;
			}
			if (!npcLifespr->isVisible())
				npcLifespr->setVisible(true);


			chatPosOffset = nTempHeight + 55;
			//auto *colorLayer = nNpcOtherNode->getChildByTag(PLAYER_SHOWMSG);

			//if (Npc[nNpcIndex].m_nChatContentLen>0)
			//{
			//	if (!colorLayer)
			//	{
			//		colorLayer = KuiTopchat::create(Npc[nNpcIndex].m_szChatBuffer,"",0, nTempHeight + 55,this,NULL);
			//		nNpcOtherNode->addChild(colorLayer, 1, PLAYER_SHOWMSG);
			//		//ccMessageBox_new(Npc[nNpcIndex].m_szChatBuffer);
			//	}
			//	((KuiTopchat *)colorLayer)->Show(Npc[nNpcIndex].m_szChatBuffer,"");
			//	//((KuiTopchat *)colorLayer)->setChatPosition(ccp(0, nTempHeight + 55));
			//}
			//else
			//{
			//	if (colorLayer)
			//		nNpcOtherNode->removeChildByTag(PLAYER_SHOWMSG);
			//}
		}
		break;
		case kind_dialoger:
		{
			if (objnamelabel)
				objnamelabel->setPosition(ccp(0, nOffHeight / 2 + 50));
			if (npcSexspr)
				npcSexspr->setPosition(ccp(objnamelabel->getContentSize().width, nOffHeight / 2));
			if (npcLifespr)
				npcLifespr->setVisible(false);
			if (npcSexspr)
				npcSexspr->setVisible(false);

			chatPosOffset = nOffHeight / 2 + 60;
		}
		break;
		case kind_partner:
		case kind_normal:
		{
			if (!objnamelabel) break;

			int nType = Npc[nNpcIndex].m_cGold.GetGoldType();  //???????????0?????
			int nVal = 0;
			g_NpcSetting.GetInteger(Npc[nNpcIndex].m_NpcSettingIdx + 2, "AuraSkillId", 0, &nVal);

			if (nType == 0 && nVal == 0)
				nNameColor = Color3B::WHITE;         //??????????
			else if (nType == 1)
				nNameColor = Color3B::GREEN;	        // ???  ???
			else if (nType >= 2 && nType <= 4)
			{
				nNameColor.r = 100;
				nNameColor.g = 100;
				nNameColor.b = 255;
				//dwColor=TGetColor("100,100,255");//???100,100,255 ???? 0,0,160
			}
			else if (nType >= 5 && nType <= 11)
			{
				nNameColor.r = 234;
				nNameColor.g = 189;
				nNameColor.b = 11;
				//dwColor=TGetColor("234,189,11"); //GetColor(" 255,255,0");
			}
			else if (nType >= 12 && nType <= 16)
			{
				nNameColor.r = 255;
				nNameColor.g = 62;
				nNameColor.b = 62;
				//dwColor=TGetColor("255,62,62");	//   ???"210,0,0"
			}
			else
			{
				if (nVal > 0)
				{
					nNameColor.r = 234;
					nNameColor.g = 189;
					nNameColor.b = 11;
				}
			}
			char seriesPath[128];
			ZeroMemory(seriesPath, sizeof(seriesPath));
			switch (Npc[nNpcIndex].m_Series)
			{
			case 0:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series0.spr");
				break;
			case 1:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series1.spr");
				break;
			case 2:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series2.spr");
				break;
			case 3:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series3.spr");
				break;
			case 4:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series4.spr");
				break;
			default:
				break;
			}

			npcSexspr = (CCSprite*)nNpcOtherNode->getChildByTag(NPC_SEX);

			if (!npcSexspr)
			{
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				g_StrLower(seriesPath);
				bgCur = _getinidata.findinidata_one(seriesPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_COUNT);
				if (bgCur)
				{
					npcSexspr = CCSprite::createWithTexture(bgCur);
					nNpcOtherNode->addChild(npcSexspr, 1, NPC_SEX);
				}
			}

			int nNpcoffY;
			if (_clientlanguage != LANGUAGE_KIND_CN)
				nNpcoffY = nOffHeight/* - objnamelabel->getContentSize().height*/;
			else
				nNpcoffY = nOffHeight/* - objnamelabel->getContentSize().height*/;

			objnamelabel->setColor(nNameColor);

			if (Npc[nNpcIndex].m_Kind == kind_partner)
			{
				switch (Npc[nNpcIndex].m_CurrentCamp)
				{
				case camp_begin:
					break;
				case camp_justice:
					nNameColor = Color3B::ORANGE;
					break;
				case camp_evil:
					nNameColor = Color3B::MAGENTA;
					break;
				case camp_balance:
					nNameColor = Color3B::GREEN;
					break;
				case camp_free:
					nNameColor = Color3B::RED;
					break;
				case camp_blue:
					break;
				case camp_green:
					break;
				default:
					break;
				}
				objnamelabel->setColor(nNameColor);
				if (npcSexspr)
					npcSexspr->setVisible(false);
			}

			if (npcSexspr)
				npcSexspr->setPosition(ccp(0 - npcSexspr->getContentSize().width / 2 - objnamelabel->getContentSize().width / 2, nNpcoffY));

			objnamelabel->setPosition(ccp(0, nNpcoffY));
			if (_clientlanguage != LANGUAGE_KIND_CN)
				nNpcoffY -= 15;
			else
				nNpcoffY -= 10;

			npcLifespr->setPosition(ccp(0, nNpcoffY));
			//npcLifespr->setPosition(ccp(NewscrX, visibleSize.height - NewscrY+ nNpcoffY));
			npcLifespr->setScaleX(nCurScaleX);

			chatPosOffset = nOffHeight / 2 + 60;
		}
		break;
		default:
		{
			if (npcLifespr)
				npcLifespr->setVisible(false);
			if (npcSexspr)
				npcSexspr->setVisible(false);
		}
		break;
		}

		auto* colorLayer = nNpcOtherNode->getChildByTag(PLAYER_SHOWMSG);

		if (Npc[nNpcIndex].m_nChatContentLen > 0)
		{
			if (!colorLayer)
			{
				colorLayer = KuiTopchat::create(Npc[nNpcIndex].m_szChatBuffer, Npc[nNpcIndex].Name, 0, chatPosOffset, this, NULL);
				nNpcOtherNode->addChild(colorLayer, 1, PLAYER_SHOWMSG);
				//ccMessageBox_new(Npc[nNpcIndex].m_szChatBuffer);
			}
			((KuiTopchat*)colorLayer)->Show(Npc[nNpcIndex].m_szChatBuffer, Npc[nNpcIndex].Name);
			//((KuiTopchat *)colorLayer)->setChatPosition(ccp(0, nTempHeight + 55));
		}
		else
		{
			if (colorLayer)
				nNpcOtherNode->removeChildByTag(PLAYER_SHOWMSG);
		}

	}  //END IF nNpcOtherNode
}



void KgameWorld::DrawPrimitives_NpcOther_New(int nNpcIndex, int m_Kind, bool isClear)
{

	if (!lifeBatchNode || !ParentNode_npcother || !g_GameWorld || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;

	char nKey[64];
	t_sprintf(nKey, "other_%d", nNpcIndex);
	std::string otherKey = nKey;
	CCNode* nNpcOtherNode = NULL;
	nNpcOtherNode = (CCNode*)ParentNode_npcother->getChildByTagKey(otherKey);
	if (!nNpcOtherNode)
	{
		nNpcOtherNode = CCNode::create();
		nNpcOtherNode->setAnchorPoint(ccp(0, 0));
		nNpcOtherNode->setTagbyKey(otherKey);
		ParentNode_npcother->addChild(nNpcOtherNode, 1);
	}
	if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
		(m_Kind == kind_player || m_Kind == kind_partner) && Npc[nNpcIndex].m_Hide.nTime > 0)
	{
		nNpcOtherNode->setVisible(false);
		Sprite* life = (Sprite*)lifeBatchNode->getChildByName(otherKey);
		if (life)
			life->setVisible(false);

		return;
	}
	int NewscrX, NewscrY, mapidx;
	Npc[nNpcIndex].GetMpsPos(&NewscrX, &NewscrY, &mapidx);
	SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, 0);
	nNpcOtherNode->setPosition(ccp(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY));
	int chatPosOffset = 0;
	if (nNpcOtherNode)
	{//NPC_NAME
		if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
			(m_Kind == kind_player || m_Kind == kind_partner) && Npc[nNpcIndex].m_Hide.nTime > 0)
		{
			nNpcOtherNode->setVisible(false);
			Sprite* life = (Sprite*)lifeBatchNode->getChildByName(otherKey);
			if (life)
				life->setVisible(false);

			return;
		}

		if (!nNpcOtherNode->isVisible())
			nNpcOtherNode->setVisible(true);

		float nCurLife = Npc[nNpcIndex].m_CurrentLife;
		float nCurMaxLife = Npc[nNpcIndex].m_CurrentLifeMax;
		float nCurScaleX = nCurLife / nCurMaxLife;
		int   nOffHeight = Npc[nNpcIndex].GetNpcPate();
		int xMps, yMps, nMap1;
		Npc[nNpcIndex].GetMpsPos(&xMps, &yMps, &nMap1);

		CCSprite* npcLifespr = NULL;
		//npcLifespr = (CCSprite *)nNpcOtherNode->getChildByTag(NPC_LIFE);
		npcLifespr = (CCSprite*)lifeBatchNode->getChildByName(otherKey);
		if (!npcLifespr)
		{
			//npcLifespr = CCSprite::create("ui/state/life_normal.png");
			//nNpcOtherNode->addChild(npcLifespr,10, NPC_LIFE);

			npcLifespr = Sprite::createWithTexture(lifeBatchNode->getTexture());
			npcLifespr->setColor(ccColor3B::GREEN);
			lifeBatchNode->addChild(npcLifespr, 1, otherKey);
		}

		char nTempName[128];
		ZeroMemory(nTempName, sizeof(nTempName));

		t_sprintf(nTempName, "%s", Npc[nNpcIndex].Name);

		if (Npc[nNpcIndex].m_FreezeState.nTime || Npc[nNpcIndex].m_PoisonState.nTime || Npc[nNpcIndex].m_ConfuseState.nTime || Npc[nNpcIndex].m_StunState.nTime || Npc[nNpcIndex].m_Hide.nTime || Npc[nNpcIndex].m_randmove.nTime)
		{
			strcat(nTempName, "(");
			if (Npc[nNpcIndex].m_FreezeState.nTime)
				strcat(nTempName, translate(strCoreInfo["STATE_FREEZE"].c_str()).c_str());
			if (Npc[nNpcIndex].m_PoisonState.nTime)
				strcat(nTempName, translate(strCoreInfo["STATE_POISON"].c_str()).c_str());
			if (Npc[nNpcIndex].m_ConfuseState.nTime)
				strcat(nTempName, translate(strCoreInfo["STATE_CONFUSE"].c_str()).c_str());
			if (Npc[nNpcIndex].m_StunState.nTime)
				strcat(nTempName, translate(strCoreInfo["STATE_STUN"].c_str()).c_str());
			if (Npc[nNpcIndex].m_randmove.nTime)
				strcat(nTempName, translate(strCoreInfo["STATE_RANDOM_MOVE"].c_str()).c_str());
			if (Npc[nNpcIndex].m_Hide.nTime)
				strcat(nTempName, translate(strCoreInfo["STATE_HIDE"].c_str()).c_str());
			strcat(nTempName, ")");
			//offset =2;
		}


		ccColor3B nNameColor = Color3B::WHITE;
		CCSprite* npcSexspr = NULL;
		Label* nShowMsgLabel = NULL;
		switch (m_Kind)
		{
		case kind_player:
		{//
			int nTempHeight = nOffHeight;
			char* nPath = NULL;
			CCNode* objautoplaylabel = NULL;
			CCNode* ReBornLabel = NULL;
			CCNode* vipLabel = NULL;
			CCNode* _gmLabel = NULL;
			//	LabelTTF * ToneNameLabel = NULL;
			CCNode* nTempNode = NULL;
			//LabelTTF * nTitleLabel = NULL;
			CCSprite* tanZuoSpr = NULL;
			CCSprite* tanYouSpr = NULL;
			CCSprite* tanCenterSpr = NULL;

			//itemTanlabel = (LabelTTF *)nNpcOtherNode->getChildByTag(PLAYER_TAN);
			tanZuoSpr = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_TAN_ZUO);
			tanYouSpr = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_TAN_YOU);
			tanCenterSpr = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_TAN_CEBTER);
			if (Npc[nNpcIndex].m_BaiTan)
			{//  PLAYER_TAN
				char nstrName[64] = { 0 };
				Npc[nNpcIndex].GetstrInfo(STR_SHOP_NAME, nstrName);
				int  _titleLen = BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nTempHeight + 20, ccColor3B::YELLOW, 0, translate(nstrName));

				char nTempSprPath[128];
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				if (!tanCenterSpr)
				{
					t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－中.spr");
					//g_StrLower(nTempSprPath);
					bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
					if (bgCur)
					{
						tanCenterSpr = CCSprite::createWithTexture(bgCur);

						float nOffsetX = _titleLen / bgCur->getContentSize().width;
						tanCenterSpr->setScaleX(nOffsetX * 2);
						nNpcOtherNode->addChild(tanCenterSpr, 1, PLAYER_TAN_CEBTER);
					}
				}

				if (!tanZuoSpr)
				{
					t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－左.spr");
					//g_StrLower(nTempSprPath);
					bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
					if (bgCur)
					{
						tanZuoSpr = CCSprite::createWithTexture(bgCur);
						nNpcOtherNode->addChild(tanZuoSpr, 1, PLAYER_TAN_ZUO);
					}
				}

				if (!tanYouSpr)
				{
					t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－右.spr");
					//g_StrLower(nTempSprPath);
					bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_ALL);
					if (bgCur)
					{
						tanYouSpr = CCSprite::createWithTexture(bgCur);
						nNpcOtherNode->addChild(tanYouSpr, 1, PLAYER_TAN_YOU);
					}
				}

				if (m_Kind == kind_player /*&& itemTanlabel*/)
				{

					if (tanZuoSpr)
						tanZuoSpr->setPosition(ccp(-_titleLen - tanZuoSpr->getContentSize().width, nTempHeight + 30));

					if (tanCenterSpr)
						tanCenterSpr->setPosition(ccp(0, nTempHeight + 30));

					if (tanYouSpr)
						tanYouSpr->setPosition(ccp(_titleLen + tanYouSpr->getContentSize().width - 1, nTempHeight + 30));

				}
			}
			else
			{

				if (tanZuoSpr)
				{
					nNpcOtherNode->removeChild(tanZuoSpr, true);
					tanZuoSpr = NULL;
				}

				if (tanYouSpr)
				{
					nNpcOtherNode->removeChild(tanYouSpr, true);
					tanYouSpr = NULL;
				}
				if (tanCenterSpr)
				{
					nNpcOtherNode->removeChild(tanCenterSpr, true);
					tanCenterSpr = NULL;
				}
			}

			if (npcSexspr)
				npcSexspr->setVisible(false);

			switch (Npc[nNpcIndex].m_CurrentCamp)
			{
			case camp_begin:  //????
				break;
			case camp_justice://????
				nNameColor = Color3B::ORANGE;
				break;
			case camp_evil:   //а??
				nNameColor = Color3B::MAGENTA;
				break;
			case camp_balance://????
				nNameColor = Color3B::GREEN;
				break;
			case camp_free://???
				nNameColor = Color3B::RED;
				break;
			case camp_blue://????
				break;
			case camp_green://???
				break;
			default:
				break;
			}

			if (_openAutoPlyer > 0 && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex && Npc[nNpcIndex].m_FightMode)
			{
				_openAutoPlyer--;
				if (_openAutoPlyer <= 0 && !_clientOperation)//时间到 还没有操作 开始打开 助手面板
					autoCallback(NULL, true);
			}

			if (IsChangeTong > 0 && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{
				IsChangeTong--;
				if (IsChangeTong <= 0)
				{
					if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
					{
#ifdef WIN32
						Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNameID(g_FileName2Id(Npc[nNpcIndex].TongName));               //??????? 
#else
						char nTempNmae[64];
						t_sprintf(nTempNmae, "%s", Npc[nNpcIndex].TongName);
						Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNameID(g_CheckFileExist(nTempNmae));
#endif
					}

					QueryAllChannel();

					KIniFile accinfo;
					int  nSkillIdx = 0, uGenre = 0;
					char nStrPath[128];
					bool iSave = false;
					if (accinfo.Load(ACC_FILE_PATH, true))
					{
						char nTmepKey[64];
						t_sprintf(nTmepKey, "skill_%u", g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
						if (accinfo.IsSectionExist(nTmepKey))
						{
							iSave = false;
							accinfo.GetInteger(nTmepKey, "left", 0, &nSkillIdx);
							accinfo.GetInteger(nTmepKey, "genre", 0, &uGenre);
							accinfo.GetString(nTmepKey, "path", "", nStrPath, sizeof(nStrPath));
						}
						else
							iSave = true;

						accinfo.Clear();
					}

					if (nSkillIdx > 0)
						setattackSprInfo(nSkillIdx, uGenre, nStrPath, iSave);
				}
			}

			if (nIsShowTitle)
			{
				int  _nameLen = BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nOffHeight - 10, nNameColor, 0, translate(nTempName));

				float nTempOffsetX = 0;
				char nTempTongName[32];
				ZeroMemory(nTempTongName, sizeof(nTempTongName));
				if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
				{
					switch (Npc[nNpcIndex].m_nFigure)
					{
						/*
						enumTONG_FIGURE_MEMBER,				// ????
						enumTONG_FIGURE_MANAGER,			    // ???
						enumTONG_FIGURE_DIRECTOR,			// ????
						enumTONG_FIGURE_MASTER,				// ????
						*/
					case enumTONG_FIGURE_MEMBER://????
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_MEMBER"].c_str()).c_str());
						break;
					case enumTONG_FIGURE_MANAGER:
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_MANAGER"].c_str()).c_str());
						break;
					case enumTONG_FIGURE_DIRECTOR: //????
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_DIRECTOR"].c_str()).c_str());
						break;
					case enumTONG_FIGURE_MASTER:
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_MASTER"].c_str()).c_str());
						break;
					default:
						t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_ANCHORITE"].c_str()).c_str());
						break;
					}

					BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, visibleSize.height - NewscrY + nTempHeight + 3, nNameColor, 0, translate(nTempTongName));
					nTempHeight += 14;
				}

				if (Npc[nNpcIndex].m_btRankFFId > 0 && Npc[nNpcIndex].m_btRankFFId != 88 && Npc[nNpcIndex].m_btRankFFId != 99)
				{//spr???	
				 //PaintHonor(m_btRankFFId,nMpsX,nMpsY,6);	         //???spr???	
					nPath = "\\spr\\skill\\special\\skill_heart.spr";  //?????????
					//SetClientSpr(nPath,nMpsX,nMpsY+50,0,8);
				}
				//转生
				if (Npc[nNpcIndex].nReBorn > 0)
				{
					ReBornLabel = nNpcOtherNode->getChildByTag(PLAYER_REBORN);
					if (!ReBornLabel)
					{
						nPath = "\\spr\\skill\\others\\totempole_phoenix.spr";
						ReBornLabel = KuiShowSprite::create(nPath, 0, nTempHeight + 20, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
						((KuiShowSprite*)ReBornLabel)->setShowVisible(true);
						nNpcOtherNode->addChild(ReBornLabel, 1, PLAYER_REBORN);
					}
					CCSize nTempSize = ((KuiShowSprite*)ReBornLabel)->getShowSize();
					((KuiShowSprite*)ReBornLabel)->setShowPosition(0 - nTempSize.width / 2, nTempHeight + 20);
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_REBORN))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}
				//gm称号
				if (Npc[nNpcIndex].m_isGm == 1)
				{
					_gmLabel = nNpcOtherNode->getChildByTag(PLAYER_GM);

					if (!_gmLabel)
					{
						nPath = "\\spr\\gm\\gm01.spr";
						_gmLabel = KuiShowSprite::create(nPath, 0, 0, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
						((KuiShowSprite*)_gmLabel)->setShowVisible(true);
						nNpcOtherNode->addChild(_gmLabel, 1, PLAYER_GM);
					}

					CCSize nTempSize = ((KuiShowSprite*)_gmLabel)->getShowSize();
					((KuiShowSprite*)_gmLabel)->setShowPosition(0 - nTempSize.width / 2, nTempHeight + 22);
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_GM))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}

				//vip 光环
				if (Npc[nNpcIndex].m_IsVip)
				{
					vipLabel = nNpcOtherNode->getChildByTag(PLAYER_VIP);
					if (!vipLabel)
					{
						nPath = "\\spr\\skill\\门派进阶\\金.spr";
						switch (Npc[nNpcIndex].m_Series)
						{
						case series_water:
							nPath = "\\spr\\skill\\门派进阶\\水.spr";
							break;
						case series_wood:
							nPath = "\\spr\\skill\\门派进阶\\木.spr";
							break;
						case series_metal:
							nPath = "\\spr\\skill\\门派进阶\\金.spr";
							break;
						case series_fire:
							nPath = "\\spr\\skill\\门派进阶\\火.spr";
							break;
						case series_earth:
							nPath = "\\spr\\skill\\门派进阶\\土.spr";
							break;
						}
						//nPath = "\\spr\\skill\\others\\huangdi.spr";
						vipLabel = KuiShowSprite::create(nPath, 0, 0, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
						((KuiShowSprite*)vipLabel)->setShowVisible(true);
						nNpcOtherNode->addChild(vipLabel, 1, PLAYER_VIP);
					}

					CCSize nTempSize = ((KuiShowSprite*)vipLabel)->getShowSize();
					((KuiShowSprite*)vipLabel)->setShowPosition(0 - nTempSize.width / 2, -nTempSize.height / 4 /*nTempHeight- 20*/);
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_VIP))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}
				//CCNode *nTempNode=NULL;
				if (Npc[nNpcIndex].m_PifengType > 0)
				{
					nTempNode = PaintPifeng(Npc[nNpcIndex].m_PifengType, nNpcOtherNode, 0, nOffHeight - 20);
					if (nTempNode)
					{
						CCSize nTempSize = ((KuiShowSprite*)nTempNode)->getShowSize();
						((KuiShowSprite*)nTempNode)->setShowPosition(0 - nTempSize.width - 15/*- _nameLen*/, nOffHeight - nTempSize.height / 2);
					}
				}
				else
				{
					if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_PIFENG))
					{
						((KuiShowSprite*)nTempNode)->removeShowSprite();
						nNpcOtherNode->removeChild(nTempNode, true);
					}
				}

				//objnamelabel->setPosition(ccp(0, nOffHeight));
			  //  int  _nameLen=BatchLable::GetInstance()->DrawSubLable(NewscrX, visibleSize.height - NewscrY + nOffHeight-10, nNameColor, 0, G2U(nTempName));

				CCSprite* sitOrHorse = (CCSprite*)nNpcOtherNode->getChildByTag(PLAYER_SIT_HORSE);
				if (Npc[nNpcIndex].m_MaskType > 0)
				{
					int m_nWidth, m_nHeight, nFrams;
					CCTexture2D* bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					nPath = NULL;
					if (Npc[nNpcIndex].m_bRideHorse)
						nPath = "\\spr\\ui3\\npc\\actionicon_ridehorse.spr";//Spr
					else if (Npc[nNpcIndex].m_Doing == do_sit)
						nPath = "\\spr\\ui3\\npc\\actionicon_sit.spr";

					if (!sitOrHorse && nPath)
					{
						bgCur = _getinidata.findinidata_one(nPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_COUNT);
						if (bgCur)
						{
							sitOrHorse = CCSprite::createWithTexture(bgCur);
							sitOrHorse->setAnchorPoint(ccp(0, 0));
							nNpcOtherNode->addChild(sitOrHorse, 1, PLAYER_SIT_HORSE);
						}
					}
					if (!nPath && sitOrHorse)
					{
						nNpcOtherNode->removeChild(sitOrHorse, true);
						sitOrHorse = NULL;
					}

					if (sitOrHorse)
						sitOrHorse->setPosition(ccp(_nameLen + 5, 1.0 * nOffHeight - sitOrHorse->getContentSize().height / 2));
				}
				else
				{
					if (sitOrHorse)
						nNpcOtherNode->removeChild(sitOrHorse, true);
				}

				char PlayerRank[32] = { 0 };
				if (Npc[nNpcIndex].m_CurNpcTitle > 0)
				{
					g_PlayerTitle.GetString(1 + 1, "TitleName", "", PlayerRank, sizeof(PlayerRank));
					BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nTempHeight + 3, Color3B::MAGENTA, 0, translate(PlayerRank));
				}
				else if (Npc[nNpcIndex].m_NpcTitle > 0)
				{
					g_PlayerTitle.GetString(Npc[nNpcIndex].m_NpcTitle + 1, "TitleName", "", PlayerRank, sizeof(PlayerRank));
					BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nTempHeight + 3, Color3B::MAGENTA, 0, translate(PlayerRank));
				}
				else if (Npc[nNpcIndex].m_btRankId > 0)
				{
					g_RankTabSetting.GetString(Npc[nNpcIndex].m_btRankId, "RANKSTR", "", PlayerRank, sizeof(PlayerRank));
					BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nTempHeight + 3, Color3B::MAGENTA, 0, translate(PlayerRank));
				}
			}
			else
			{
				CCNode* nTempNode = NULL;
				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_PIFENG))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_REBORN))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_GM))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_VIP))
				{
					((KuiShowSprite*)nTempNode)->removeShowSprite();
					nNpcOtherNode->removeChild(nTempNode, true);
				}

				if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_SIT_HORSE))
					nNpcOtherNode->removeChild(nTempNode, true);

				BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nOffHeight - 10, nNameColor, 0, translate(nTempName));
			}

			if (m_Kind == kind_player && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			{
				int h = 0;
				objautoplaylabel = nNpcOtherNode->getChildByTag(PLAYER_AUTO);
				if (nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex && g_pCoreShell && g_pCoreShell->GetAutoplayid())	//??????????
				{
					if (!objautoplaylabel)
					{
						h = nTempHeight + 2;
						if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
							h = nTempHeight - 12;
						nPath = "\\spr\\Ui3\\剑侠助手\\state_autofight.spr";
						objautoplaylabel = KuiShowSprite::create(nPath, 0, h, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, true, RUIMAGE_RENDER_FLAG_REF_SPOT);
						((KuiShowSprite*)objautoplaylabel)->setShowVisible(true);
						nNpcOtherNode->addChild(objautoplaylabel, 1, PLAYER_AUTO);
					}
				}
				else
				{
					if (objautoplaylabel)
					{
						((KuiShowSprite*)objautoplaylabel)->removeShowSprite();
						nNpcOtherNode->removeChild(objautoplaylabel, true);
						objautoplaylabel = NULL;
					}
				}

				if (g_pCoreShell && g_pCoreShell->GetAutoplayid())
				{
					if (objautoplaylabel)
					{
						h = nTempHeight + 2;
						if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
							h = nTempHeight - 12;

						CCSize nTempSize = ((KuiShowSprite*)objautoplaylabel)->getShowSize();
						((KuiShowSprite*)objautoplaylabel)->setShowPosition(0, h);  //ccp(0,nOffHeight+20)  nTempSize.width/2
					}
				}
			}
			//npcLifespr->setPosition(ccp(0, nOffHeight - 10));
			npcLifespr->setPosition(ccp(NewscrX, visibleSize.height - NewscrY + nOffHeight - 12));
            
			CCTexture2D* plifeTexture = NULL;
			CCRect CCRectLife = CCRectMake(0, 0, 0, 0);
			//0
			int nPk = Npc[nNpcIndex].m_nPKFlag;//Player[Npc[nNpcIndex].GetNpcPepoleID()].m_cPK.GetNormalPKState();//g_pCoreShell->GetGameData(GDI_PK_SETTING,0,0);
			switch (nPk)
			{
			case 0:
			{
				npcLifespr->setColor(ccColor3B::GREEN);
				//plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_normal.png");
			}
			break;
			case 1:
			{//pk
				npcLifespr->setColor(ccColor3B::YELLOW);
				//plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_pk.png");
			}
			break;
			case 2:
			{//屠杀  (190,0,0)
				npcLifespr->setColor(Color3B::RED);
				//plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_tusha.png");
			}
			break;
			default:
				break;
			}

			//if (plifeTexture)
			//{
			//	CCRectLife.size = plifeTexture->getContentSize();
			//	//npcLifespr->setTexture(plifeTexture);
			//	//npcLifespr->setTextureRect(CCRectLife, false, CCRectLife.size);
			//	//批量时 不能修改纹理
			//	//npcLifespr->initWithTexture(plifeTexture);

			//	//npcLifespr->setColor(ccColor3B::ORANGE);
			//}
			npcLifespr->setScaleX(nCurScaleX);

			if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
				Npc[nNpcIndex].m_Kind == kind_player && nPk != 2)
			{
				npcLifespr->setVisible(false);
				break;
			}
			if (!npcLifespr->isVisible())
				npcLifespr->setVisible(true);


			chatPosOffset = nTempHeight + 55;
			//auto *colorLayer = nNpcOtherNode->getChildByTag(PLAYER_SHOWMSG);

			//if (Npc[nNpcIndex].m_nChatContentLen>0)
			//{
			//	if (!colorLayer)
			//	{
			//		colorLayer = KuiTopchat::create(Npc[nNpcIndex].m_szChatBuffer,"",0, nTempHeight + 55,this,NULL);
			//		nNpcOtherNode->addChild(colorLayer, 1, PLAYER_SHOWMSG);
			//		//ccMessageBox_new(Npc[nNpcIndex].m_szChatBuffer);
			//	}
			//	((KuiTopchat *)colorLayer)->Show(Npc[nNpcIndex].m_szChatBuffer,"");
			//	//((KuiTopchat *)colorLayer)->setChatPosition(ccp(0, nTempHeight + 55));
			//}
			//else
			//{
			//	if (colorLayer)
			//		nNpcOtherNode->removeChildByTag(PLAYER_SHOWMSG);
			//}
		}
		break;
		case kind_dialoger:
		{

			BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nOffHeight / 2 + 50, ccColor3B::WHITE, 0, translate(nTempName));

			if (npcLifespr)
				npcLifespr->setVisible(false);
			if (npcSexspr)
				npcSexspr->setVisible(false);

			chatPosOffset = nOffHeight + 60;
		}
		break;
		case kind_partner:
		case kind_normal:
		{
			//if (!objnamelabel) break;

			int nType = Npc[nNpcIndex].m_cGold.GetGoldType();  //???????????0?????
			int nVal = 0;
			g_NpcSetting.GetInteger(Npc[nNpcIndex].m_NpcSettingIdx + 2, "AuraSkillId", 0, &nVal);

			if (nType == 0 && nVal == 0)
				nNameColor = Color3B::WHITE;         //??????????
			else if (nType == 1)
				nNameColor = Color3B::GREEN;	        // ???  ???
			else if (nType >= 2 && nType <= 4)
			{
				nNameColor.r = 100;
				nNameColor.g = 100;
				nNameColor.b = 255;
				//dwColor=TGetColor("100,100,255");//???100,100,255 ???? 0,0,160
			}
			else if (nType >= 5 && nType <= 11)
			{
				nNameColor.r = 234;
				nNameColor.g = 189;
				nNameColor.b = 11;
				//dwColor=TGetColor("234,189,11"); //GetColor(" 255,255,0");
			}
			else if (nType >= 12 && nType <= 16)
			{
				nNameColor.r = 255;
				nNameColor.g = 62;
				nNameColor.b = 62;
				//dwColor=TGetColor("255,62,62");	//   ???"210,0,0"
			}
			else
			{
				if (nVal > 0)
				{
					nNameColor.r = 234;
					nNameColor.g = 189;
					nNameColor.b = 11;
				}
			}
			char seriesPath[128];
			ZeroMemory(seriesPath, sizeof(seriesPath));
			switch (Npc[nNpcIndex].m_Series)
			{
			case 0:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series0.spr");
				break;
			case 1:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series1.spr");
				break;
			case 2:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series2.spr");
				break;
			case 3:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series3.spr");
				break;
			case 4:
				t_sprintf(seriesPath, "%s", "\\spr\\ui3\\npc\\series4.spr");
				break;
			default:
				break;
			}

			npcSexspr = (CCSprite*)nNpcOtherNode->getChildByTag(NPC_SEX);

			if (!npcSexspr)
			{
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				g_StrLower(seriesPath);
				bgCur = _getinidata.findinidata_one(seriesPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_COUNT);
				if (bgCur)
				{
					npcSexspr = CCSprite::createWithTexture(bgCur);
					nNpcOtherNode->addChild(npcSexspr, 1, NPC_SEX);
				}
			}

			int nNpcoffY = nOffHeight;

			if (Npc[nNpcIndex].m_Kind == kind_partner)
			{
				switch (Npc[nNpcIndex].m_CurrentCamp)
				{
				case camp_begin:
					break;
				case camp_justice:
					nNameColor = Color3B::ORANGE;
					break;
				case camp_evil:   //а??
					nNameColor = Color3B::MAGENTA;
					break;
				case camp_balance://????
					nNameColor = Color3B::GREEN;
					break;
				case camp_free://???
					nNameColor = Color3B::RED;
					break;
				case camp_blue://????
					break;
				case camp_green://???
					break;
				default:
					break;
				}

				if (npcSexspr)
					npcSexspr->setVisible(false);
			}

			int namelen = BatchLable::GetInstance()->DrawSubLable(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nNpcoffY - 7, nNameColor, 0, translate(nTempName));

			if (npcSexspr)
				npcSexspr->setPosition(ccp(0 - npcSexspr->getContentSize().width / 2 - namelen, nNpcoffY + 2));

			if (_clientlanguage != LANGUAGE_KIND_CN)
				nNpcoffY -= 15;
			else
				nNpcoffY -= 10;

			//npcLifespr->setPosition(ccp(0, nNpcoffY));
			npcLifespr->setPosition(ccp(NewscrX + origin.x, origin.y + visibleSize.height - NewscrY + nNpcoffY));
			npcLifespr->setScaleX(nCurScaleX);

			chatPosOffset = nOffHeight + 60;
		}
		break;
		default:
		{
			if (npcLifespr)
				npcLifespr->setVisible(false);
			if (npcSexspr)
				npcSexspr->setVisible(false);
		}
		break;
		}

		auto* colorChatLayer = nNpcOtherNode->getChildByTag(PLAYER_SHOWMSG);

		if (Npc[nNpcIndex].m_nChatContentLen > 0)
		{
			if (!colorChatLayer)
			{
				colorChatLayer = KuiTopchat::create(Npc[nNpcIndex].m_szChatBuffer, Npc[nNpcIndex].Name, 0, chatPosOffset, this, NULL);
				nNpcOtherNode->addChild(colorChatLayer, 1, PLAYER_SHOWMSG);
				//ccMessageBox_new(Npc[nNpcIndex].m_szChatBuffer);
			}
			((KuiTopchat*)colorChatLayer)->Show(Npc[nNpcIndex].m_szChatBuffer, Npc[nNpcIndex].Name);
			//((KuiTopchat *)colorLayer)->setChatPosition(ccp(0, nTempHeight + 55));
		}
		else
		{
			if (colorChatLayer)
				nNpcOtherNode->removeChild(colorChatLayer);
		}

	}  //END IF nNpcOtherNode
}


void  KgameWorld::NewRankArrive(unsigned int uParam, KRankMessage* pRankData)
{
	if (!uParam || !pRankData) return;
	KuiCometoMap* nTemp = NULL;
	if (nTemp = (KuiCometoMap*)this->getChildByTag(OBJ_NODE_MOVEMAP))
		nTemp->NewRankArrive(uParam, pRankData);
}

void KgameWorld::removeShowMssg(int  nNpcIndex)
{
	if (!ParentNode_npcother) return;
	char nKey[64];
	t_sprintf(nKey, "other_%d", nNpcIndex);
	std::string otherKey = nKey;
	CCNode* nNpcOtherNode = NULL;
	nNpcOtherNode = (CCNode*)ParentNode_npcother->getChildByTagKey(otherKey);
	CCNode* nTempNode = NULL;
	if (nNpcOtherNode)
	{
		nTempNode = nNpcOtherNode->getChildByTag(PLAYER_SHOWMSG);
		if (nTempNode)
			nNpcOtherNode->removeChild(nTempNode, true);
	}
}
//????=================
CCNode* KgameWorld::PaintPifeng(int m_PifengType, CCNode* nNpcOtherNode, int nMpsX, int nMpsY)
{
	if (!nNpcOtherNode) return NULL;
	CCLayer* pShowSprite = NULL;
	if (pShowSprite = (CCLayer*)nNpcOtherNode->getChildByTag(PLAYER_PIFENG))
	{
		((KuiShowSprite*)pShowSprite)->setShowPosition(nMpsX, nMpsY);
		return (CCNode*)pShowSprite;
	}

	KIniFile nBank;
	nBank.Load("\\Ui\\npcbobo.ini");
	int nCount = 0, nTime = 20;
	char szImageName[128] = { 0 }, nDir[8] = { 0 };
	nBank.GetInteger("FortuneRank", "count", 11, &nCount);
	nBank.GetInteger("FortuneRank", "nTime", 20, &nTime);
	
	if (m_PifengType > nCount)
		m_PifengType = nCount;
	sprintf(nDir, "%d", m_PifengType);
	nBank.GetString("FortuneRank", nDir, "", szImageName, sizeof(szImageName));
	nBank.Clear();

	pShowSprite = KuiShowSprite::create(szImageName, nMpsX, nMpsX, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
	((KuiShowSprite*)pShowSprite)->setShowVisible(true);
    pShowSprite->setPositionX(-20);//set phi phong label
	nNpcOtherNode->addChild(pShowSprite, 1, PLAYER_PIFENG);

	return (CCNode*)pShowSprite;
}
//???
CCNode* KgameWorld::PaintHonor(int nbtRankFFId, CCNode* nNpcOtherNode, int nMpsX, int nMpsY)
{
	if (!nNpcOtherNode) return NULL;//CCSizeMake(0,0);

	CCLayer* pShowSprite = NULL;
	if (pShowSprite = (CCLayer*)nNpcOtherNode->getChildByTag(PLAYER_SPRCHENGHAO))
	{
		((KuiShowSprite*)pShowSprite)->setShowPosition(nMpsX, nMpsY);
		return (CCNode*)pShowSprite;
	}

	KTabFile nBank;
	nBank.Load("\\Settings\\HonorSetting.txt");
	int nRows = nBank.GetHeight(); //????
	int nLies = nBank.GetWidth();  //????
	char szImageName[128], nLuaField[64];
	int n_X, n_Y, mInterval = 100;
	ZeroMemory(szImageName, strlen(szImageName));
	ZeroMemory(nLuaField, strlen(nLuaField));
	if (nbtRankFFId <= nRows)
	{
		nBank.GetString(nbtRankFFId, "HONORLINK", "", nLuaField, sizeof(nLuaField));
		t_sprintf(szImageName, "%s", "\\spr\\skill\\others\\%s", nLuaField);
		nBank.GetInteger(nbtRankFFId, "HONORX", 10, &n_X);
		nBank.GetInteger(nbtRankFFId, "HONORY", 10, &n_Y);
		nBank.GetInteger(nbtRankFFId, "nInterval", 100, &mInterval);
	}
	else
	{//????
		t_sprintf(szImageName, "%s", "\\spr\\skill\\others\\助攻王.spr");

	}

	pShowSprite = KuiShowSprite::create(szImageName, nMpsX + n_X, nMpsX + n_Y, this, callfuncN_selector(KgameWorld::closeShowSpritePad), 0, false);
	((KuiShowSprite*)pShowSprite)->setShowVisible(true);
	nNpcOtherNode->addChild(pShowSprite, 1, PLAYER_SPRCHENGHAO);
	nBank.Clear();
	return (CCNode*)pShowSprite;
}

void  KgameWorld::closeShowSpritePad(CCNode* pNode)
{

}

//tasktrace
void KgameWorld::taskTraceMsgArrival(KNewsMessage* pMsg, int pTime, int nIsBtn)
{
	if (!pMsg) return;

	if (taskTraceNode)
	{
		// Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(pMsg->sMsg);
		TEncodeText_(pMsg->sMsg, strlen(pMsg->sMsg));
		((Kuitasktrace*)taskTraceNode)->addmsgIntolist(pMsg->sMsg, pMsg->nType, nIsBtn);
	}
}

void KgameWorld::taskTraceFindPathArrival(KTaskPathInfo* pMsg, int pTime, int nIsBtn)
{
	if (!pMsg) return;

	if (taskTraceNode)
	{
		((Kuitasktrace *)taskTraceNode)->addmsgTraceBtnInfo(pMsg);
		
	}
}

void KgameWorld::taskCilentMsgArrival(KNewsMessage* pMsg, int pTime, int nIsBtn)
{
	if (!pMsg) return;

	if (m_taskPadIsOpen)
	{
		//this->removeChildByTag(OBJ_NODE_TASK,true);
		KuiTaskInfo* nCurPtr = (KuiTaskInfo*)this->getChildByTag(OBJ_NODE_TASK);
		if (nCurPtr)
		{
			TEncodeText_(pMsg->sMsg, strlen(pMsg->sMsg));
			nCurPtr->addmsgInfo(pMsg->sMsg, nIsBtn, pMsg->nType);
		}
	}
}
//
void KgameWorld::taskCilentFindPathArrival(KTaskPathInfo* pMsg, int pTime, int nIsBtn)
{
	if (!pMsg) return;
	if (m_taskPadIsOpen)
	{
		KuiTaskInfo* nCurPtr = (KuiTaskInfo*)this->getChildByTag(OBJ_NODE_TASK);
		if (nCurPtr)
		{
			nCurPtr->addmsgBtnInfo(pMsg);
		}
	}
}

void KgameWorld::_setBuWeiHide(int nNpcIndex, bool isHide, int isthis)
{
	CCNode* nPartCurNode = NULL;
	char nTempKey[64];
	t_sprintf(nTempKey, "npc_%d", nNpcIndex);
	std::string _npcKey = nTempKey;
	nPartCurNode = ParentNode_npc->getChildByTagKey(_npcKey); //???NPC?????? ?????к??λ
	if (nPartCurNode == NULL)
		return;
	CCSprite* nPartSpr = NULL;
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(isthis));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);

}
void KgameWorld::setBuWeiHide(int nNpcIndex, bool isHide, int isthis)
{
	if (!g_GameWorld || !ParentNode_npc || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;

	CCNode* nPartCurNode = NULL;
	char nTempKey[64];
	t_sprintf(nTempKey, "npc_%d", nNpcIndex);
	std::string _npcKey = nTempKey;
	nPartCurNode = ParentNode_npc->getChildByTagKey(_npcKey); //???NPC?????? ?????к??λ
	if (nPartCurNode == NULL)
		return;
	CCSprite* nPartSpr = NULL;
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HEAD));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_BOBY));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	/* UI_EQ_PART_LEFTHD npc???
	UI_EQ_PART_LEFTHD,
	UI_EQ_PART_RIGTHHD,
	UI_EQ_PART_LEFTHD_W,
	UI_EQ_PART_RIGTHHD_W,
	UI_EQ_PART_HORSE_Q,
	UI_EQ_PART_HORSE_Z,
	UI_EQ_PART_HORSE_H,
	UI_EQ_PART_PIFENG,
	*/

	//nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD)); //npc???
	//if (nPartSpr)
	//	nPartSpr->setVisible(isHide);

	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD_W));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD_W));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_Q));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_Z));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_H));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
	nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_PIFENG));
	if (nPartSpr)
		nPartSpr->setVisible(isHide);
}

void KgameWorld::DrawShadow(int nNpcIndex, int nPos, KRUImage* pPrimitives)
{
	if (!g_GameWorld || !ParentNode_npc || pPrimitives == NULL || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;
}

void KgameWorld::DrawPrimitives(int nNpcIndex, int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo, int nOrDer, int bSinglePlaneCoord)
{//NPC??滭
	if (!g_GameWorld || !ParentNode_npc || pPrimitives == NULL || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;
    CCLOG("DrawPrimitives 10886");
	CCNode* nPartCurNode = NULL;
	char nTempKey[64];
	t_sprintf(nTempKey, "npc_%d", nNpcIndex);
	std::string _npcKey = nTempKey;
	nPartCurNode = ParentNode_npc->getChildByTagKey(_npcKey); //???NPC?????? ?????к??λ
	if (nPartCurNode == NULL)
		return;

	if (pPrimitives[nPos].szImage[0])
	{
		//KAutoCriticalSection AutoLock(m_GameProcessLock);
		CCTexture2D* bgCur = NULL;
		CCSprite* nPartSpr = NULL;
		int NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		CCRect CCRectZero = CCRectMake(0, 0, 0, 0);
		//????滭???
		if (Npc[nNpcIndex]._NpcShadow.szImage[0])
		{
			bgCur = ccgetTxtData(Npc[nNpcIndex]._NpcShadow.szImage, Npc[nNpcIndex]._NpcShadow.nFrame, Npc[nNpcIndex]._NpcShadow.nX, Npc[nNpcIndex]._NpcShadow.nY, Npc[nNpcIndex]._NpcShadow.nZ, &NewscrX, &NewscrY, 1, Npc[nNpcIndex]._NpcShadow.bInMenu, &nCavesWidth, &nCavesHeight, &nIsClear);
			if (bgCur)
			{
				CCRectZero.size = bgCur->getContentSize();
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_SHADOW));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 0, UI_EQ_PART_SHADOW);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					//setadjustColor(nNpcIndex,nPartSpr);
					nPartSpr->setZOrder(0);
				}
				else
				{//???????
					nPartSpr->setTexture(bgCur);
					nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					nPartSpr->setZOrder(0);
				}

				if (nPartSpr)
					nPartSpr->setVisible(nIsShowShadow);
			}
		}
		//-----????滭????-------
		NewscrX = 0, NewscrY = 0, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;
		bgCur = NULL;
		nPartSpr = NULL;
		CCRectZero = CCRectMake(0, 0, 0, 0);
		bgCur = ccgetTxtData(pPrimitives[nPos].szImage, pPrimitives[nPos].nFrame, pPrimitives[nPos].oPosition.nX, pPrimitives[nPos].oPosition.nY, pPrimitives[nPos].oPosition.nZ, &NewscrX, &NewscrY, pPrimitives[nPos].bRenderFlag, bSinglePlaneCoord, &nCavesWidth, &nCavesHeight, &nIsClear);
		if (!bgCur)
		{//?????????? ???????λ
			switch (uGenre)
			{
			case EQ_PART_BODY:
			{//??????
				switch (bpartNo)
				{
				case 6:
				{
					nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD));
					if (nPartSpr && nPartSpr->isVisible())
						nPartSpr->setVisible(false);
				}
				break;
				case 7:
				{
					nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD));
					if (nPartSpr && nPartSpr->isVisible())
						nPartSpr->setVisible(false);
				}
				break;
				default:
					break;
				}//switch(bpartNo)

			}
			break;
			case EQ_PART_HAND_W:
			{//??????????
				switch (bpartNo)
				{
				case 8:
				{
					nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD_W));
					if (nPartSpr && nPartSpr->isVisible())
						nPartSpr->setVisible(false);
				}
				break;
				case 9:
				{
					nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD_W));
					if (nPartSpr && nPartSpr->isVisible())
						nPartSpr->setVisible(false);
				}
				break;
				default:
					break;
				}//switch(bpartNo)
			}
			break;
			default:
				break;
			}
			return;
		}
		CCRectZero.size = bgCur->getContentSize();

		switch (uGenre)
		{
		case EQ_PART_HEAD:
		{//???
			switch (bpartNo)
			{
			case 0:
			{//???
				if (bgCur)
				{//???????????
					nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HEAD));
					if (!nPartSpr)
					{
						nPartSpr = CCSprite::createWithTexture(bgCur);
						nPartSpr->setAnchorPoint(ccp(0, 0));
						nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_HEAD);
						float x, y;
						(nPartCurNode)->getPosition(&x, &y);//???????
						NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
						nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
						setadjustColor(nNpcIndex, nPartSpr);
						nPartSpr->setZOrder(nOrDer);
						break;
					}
					nPartSpr->setTexture(bgCur);
					nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
				}
			}
			break;
			default:
				break;
			}
		}
		break;
		case EQ_PART_BODY:
		{//???λ????????м?
			switch (bpartNo)
			{
			case 5:
			{//????
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_BOBY));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_BOBY);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}
				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				/* bgCur = ccgetTxtData(pPrimitives[nPos].szImage,pPrimitives[nPos].nFrame,pPrimitives[nPos].oPosition.nX,pPrimitives[nPos].oPosition.nY,pPrimitives[nPos].oPosition.nZ,&NewscrX,&NewscrY,pPrimitives[nPos].bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{//???????????
				CCSprite *nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_BOBY));
				if (!nPartSpr)
				break;
				setadjustColor(nNpcIndex,nPartSpr);
				CCRectZero.size = bgCur->getContentSize();
				nPartSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
				float x,y;
				(nPartCurNode)->getPosition(&x,&y);//???????
				NewscrY = visibleSize.height-NewscrY-CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX-x,NewscrY-y));
				nPartSpr->setTexture(bgCur);
				nPartSpr->setZOrder(nOrDer);
				}*/
			}
			break;
			case 6:
			{//???? ?? NPC????
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_LEFTHD);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					if (Npc[nNpcIndex].m_Kind != kind_player)
						nPartSpr->setZOrder(1);
					else
						nPartSpr->setZOrder(nOrDer);
					break;
				}

				if (!nPartSpr->isVisible())
					nPartSpr->setVisible(true);

				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				if (Npc[nNpcIndex].m_Kind != kind_player)
					nPartSpr->setZOrder(1);
				else
					nPartSpr->setZOrder(nOrDer);
				/*bgCur = ccgetTxtData(pPrimitives[nPos].szImage,pPrimitives[nPos].nFrame,pPrimitives[nPos].oPosition.nX,pPrimitives[nPos].oPosition.nY,pPrimitives[nPos].oPosition.nZ,&NewscrX,&NewscrY,pPrimitives[nPos].bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{//???????????
				CCSprite * nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD));
				//bgCur->getContentSize();
				if (!nPartSpr)
				break;

				CCRectZero.size = bgCur->getContentSize();
				nPartSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
				float x,y;
				nPartCurNode->getPosition(&x,&y);//???????
				NewscrY = visibleSize.height-NewscrY-CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX-x,NewscrY-y));
				nPartSpr->setTexture(bgCur);
				setadjustColor(nNpcIndex,nPartSpr);
				if (Npc[nNpcIndex].m_Kind!=kind_player)
				nPartSpr->setZOrder(1);
				else
				nPartSpr->setZOrder(nOrDer);
				}	*/
			}
			break;
			case 7:
			{//????
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_RIGTHHD);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}
				if (!nPartSpr->isVisible())
					nPartSpr->setVisible(true);

				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				/*bgCur = ccgetTxtData(pPrimitives[nPos].szImage,pPrimitives[nPos].nFrame,pPrimitives[nPos].oPosition.nX,pPrimitives[nPos].oPosition.nY,pPrimitives[nPos].oPosition.nZ,&NewscrX,&NewscrY,pPrimitives[nPos].bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{//???????????
				CCSprite * nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD));
				if (!nPartSpr)
				break;

				CCRectZero.size = bgCur->getContentSize();
				nPartSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
				setadjustColor(nNpcIndex,nPartSpr);
				float x,y;
				(nPartCurNode)->getPosition(&x,&y);//???????
				NewscrY = visibleSize.height-NewscrY-CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX-x,NewscrY-y));
				nPartSpr->setTexture(bgCur);
				nPartSpr->setZOrder(nOrDer);
				}*/
			}
			break;
			default:
				break;
			}
		}
		break;
		case EQ_PART_HAND_W: //????????
		{//???λ????????м?
			switch (bpartNo)
			{
			case 8:
			{
				/*if  (nNpcIndex==Player[CLIENT_PLAYER_INDEX].m_nIndex)
				{//????????????
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(pPrimitives[nPos].szImage);
				}*/
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD_W));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_LEFTHD_W);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}
				if (!nPartSpr->isVisible())
					nPartSpr->setVisible(true);

				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
			}
			break;
			case 9:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD_W));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_RIGTHHD_W);
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}

				if (!nPartSpr->isVisible())
					nPartSpr->setVisible(true);

				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
			}
			break;
			default:
				break;
			}
		}
		break;
		case EQ_PART_HORSE:
		{
			switch (bpartNo)
			{
			case 12:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_Q));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_HORSE_Q);
					if (Npc[nNpcIndex].m_HorseType < 0)
						nPartSpr->setVisible(false);//???ò????
					else
						nPartSpr->setVisible(true); //??????
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}
				if (Npc[nNpcIndex].m_HorseType < 0)
					nPartSpr->setVisible(false);//???ò????
				else
					nPartSpr->setVisible(true); //??????
				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				/*bgCur = ccgetTxtData(pPrimitives[nPos].szImage,pPrimitives[nPos].nFrame,pPrimitives[nPos].oPosition.nX,pPrimitives[nPos].oPosition.nY,pPrimitives[nPos].oPosition.nZ,&NewscrX,&NewscrY,pPrimitives[nPos].bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{//???????????
				CCSprite * nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_Q));
				if (!nPartSpr)
				break;
				if (Npc[nNpcIndex].m_HorseType<0)
				nPartSpr->setVisible(false);
				else
				nPartSpr->setVisible(true);

				CCRectZero.size = bgCur->getContentSize();
				nPartSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
				float x,y;
				(nPartCurNode)->getPosition(&x,&y);
				NewscrY = visibleSize.height-NewscrY-CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX-x,NewscrY-y));
				nPartSpr->setTexture(bgCur);
				setadjustColor(nNpcIndex,nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				}*/
			}
			break;
			case 13:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_Z));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_HORSE_Z);
					if (Npc[nNpcIndex].m_HorseType < 0)
						nPartSpr->setVisible(false);//???ò????
					else
						nPartSpr->setVisible(true); //??????
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}
				if (Npc[nNpcIndex].m_HorseType < 0)
					nPartSpr->setVisible(false);//???ò????
				else
					nPartSpr->setVisible(true); //??????
				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				/*bgCur = ccgetTxtData(pPrimitives[nPos].szImage,pPrimitives[nPos].nFrame,pPrimitives[nPos].oPosition.nX,pPrimitives[nPos].oPosition.nY,pPrimitives[nPos].oPosition.nZ,&NewscrX,&NewscrY,pPrimitives[nPos].bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{//???????????
				CCSprite * nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_Z));
				if (!nPartSpr)
				break;
				if (Npc[nNpcIndex].m_HorseType<0)
				nPartSpr->setVisible(false);//???ò????
				else
				nPartSpr->setVisible(true); //??????

				nPartSpr->setTexture(bgCur);
				CCRectZero.size = bgCur->getContentSize();
				nPartSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
				float x,y;
				(nPartCurNode)->getPosition(&x,&y);//???????
				NewscrY = visibleSize.height-NewscrY-CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX-x,NewscrY-y));
				nPartSpr->setTexture(bgCur);
				setadjustColor(nNpcIndex,nPartSpr);
				nPartSpr->setZOrder(-1);
				}*/
			}
			break;
			case 14:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_H));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_HORSE_H);
					if (Npc[nNpcIndex].m_HorseType < 0)
						nPartSpr->setVisible(false);//???ò????
					else
						nPartSpr->setVisible(true); //??????
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}
				if (Npc[nNpcIndex].m_HorseType < 0)
					nPartSpr->setVisible(false);//???ò????
				else
					nPartSpr->setVisible(true); //??????
				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				/*bgCur = ccgetTxtData(pPrimitives[nPos].szImage,pPrimitives[nPos].nFrame,pPrimitives[nPos].oPosition.nX,pPrimitives[nPos].oPosition.nY,pPrimitives[nPos].oPosition.nZ,&NewscrX,&NewscrY,pPrimitives[nPos].bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{//???????????
				CCSprite * nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_HORSE_H));
				if (!nPartSpr)
				break;
				if (Npc[nNpcIndex].m_HorseType<0)
				nPartSpr->setVisible(false);//???ò????
				else
				nPartSpr->setVisible(true); //??????

				CCRectZero.size = bgCur->getContentSize();
				nPartSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
				float x,y;
				(nPartCurNode)->getPosition(&x,&y);//???????
				NewscrY = visibleSize.height-NewscrY-CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX-x,NewscrY-y));
				nPartSpr->setTexture(bgCur);
				setadjustColor(nNpcIndex,nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				}*/
			}
			break;
			default:
				break;
			}
		}
		break;
		case EQ_PART_PIFENG:
		{//????
			switch (bpartNo)
			{
			case 16:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_PIFENG));
				if (!nPartSpr)
				{
					nPartSpr = CCSprite::createWithTexture(bgCur);
					nPartSpr->setAnchorPoint(ccp(0, 0));
					nPartCurNode->addChild(nPartSpr, 2, UI_EQ_PART_PIFENG);
					if (Npc[nNpcIndex].m_PifengType <= 0)
						nPartSpr->setVisible(false);//???ò????
					else
					{
						if (!nPartSpr->isVisible())
							nPartSpr->setVisible(true); //??????
					}
					float x, y;
					(nPartCurNode)->getPosition(&x, &y);//???????
					NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
					nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
					setadjustColor(nNpcIndex, nPartSpr);
					nPartSpr->setZOrder(nOrDer);
					break;
				}
				if (Npc[nNpcIndex].m_PifengType <= 0)
					nPartSpr->setVisible(false);//???ò????
				else
				{
					if (!nPartSpr->isVisible())
						nPartSpr->setVisible(true); //??????
				}
				nPartSpr->setTexture(bgCur);
				nPartSpr->setTextureRect(CCRectZero, false, CCRectZero.size);

				float x, y;
				(nPartCurNode)->getPosition(&x, &y);//???????
				NewscrY = visibleSize.height - NewscrY - CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX - x, NewscrY - y));
				setadjustColor(nNpcIndex, nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				/*bgCur = ccgetTxtData(pPrimitives[nPos].szImage,pPrimitives[nPos].nFrame,pPrimitives[nPos].oPosition.nX,pPrimitives[nPos].oPosition.nY,pPrimitives[nPos].oPosition.nZ,&NewscrX,&NewscrY,pPrimitives[nPos].bRenderFlag,bSinglePlaneCoord,&nCavesWidth,&nCavesHeight);
				if (bgCur)
				{//???????????
				CCSprite * nPartSpr = (CCSprite *)(nPartCurNode->getChildByTag(UI_EQ_PART_PIFENG));
				if (!nPartSpr)
				break;
				if (Npc[nNpcIndex].m_PifengType<=0)
				nPartSpr->setVisible(false);//???ò????
				else
				{
				if (!nPartSpr->isVisible())
				nPartSpr->setVisible(true); //??????
				}

				CCRectZero.size = bgCur->getContentSize();
				nPartSpr->setTextureRect(CCRectZero,false,CCRectZero.size);
				float x,y;
				(nPartCurNode)->getPosition(&x,&y);//???????
				NewscrY = visibleSize.height-NewscrY-CCRectZero.size.height;
				nPartSpr->setPosition(ccp(NewscrX-x,NewscrY-y));
				nPartSpr->setTexture(bgCur);
				setadjustColor(nNpcIndex,nPartSpr);
				nPartSpr->setZOrder(nOrDer);
				}*/
			}
			break;
			default:
				break;
			}
		}
		break;
		default:
			break;
		}
	}
	else
	{//?????λ
		CCSprite* nPartSpr = NULL;
		switch (uGenre)
		{
		case EQ_PART_BODY:
		{//??????
			switch (bpartNo)
			{
			case 6:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD));
				if (nPartSpr && nPartSpr->isVisible())
					nPartSpr->setVisible(false);
			}
			break;
			case 7:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD));
				if (nPartSpr && nPartSpr->isVisible())
					nPartSpr->setVisible(false);
			}
			break;
			default:
				break;
			}//switch(bpartNo)

		}
		break;
		case EQ_PART_HAND_W:
		{//??????????
			switch (bpartNo)
			{
			case 8:
			{
				/*if  (nNpcIndex==Player[CLIENT_PLAYER_INDEX].m_nIndex)
				{//????????????
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("?ò?λ???????");
				}*/
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_LEFTHD_W));
				if (nPartSpr && nPartSpr->isVisible())
					nPartSpr->setVisible(false);
			}
			break;
			case 9:
			{
				nPartSpr = (CCSprite*)(nPartCurNode->getChildByTag(UI_EQ_PART_RIGTHHD_W));
				if (nPartSpr && nPartSpr->isVisible())
					nPartSpr->setVisible(false);
			}
			break;
			default:
				break;
			}//switch(bpartNo)
		}
		break;
		default:
			break;
		}//switch(uGenre)

	}
	//nPartCurNode->sortAllChildren();
}
//???t???????/???
void KgameWorld::SetHorseState(int  nNpcIndex)
{
	if (nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;

	if (ParentNode_npc && Npc[nNpcIndex].m_HorseType < 0)
	{
		char nTempKey[64];
		t_sprintf(nTempKey, "npc_%d", nNpcIndex);
		std::string _npcKey = nTempKey;

		CCNode* CurTempNode = ParentNode_npc->getChildByTagKey(_npcKey);
		if (!CurTempNode) return;
		//ccMessageBox_new("???","???");
		CCSprite* nPartSpr = (CCSprite*)(CurTempNode->getChildByTag(UI_EQ_PART_HORSE_Q));
		if (!nPartSpr)
			return;
		nPartSpr->setVisible(false);
		nPartSpr = (CCSprite*)(CurTempNode->getChildByTag(UI_EQ_PART_HORSE_Z));
		nPartSpr->setVisible(false);
		nPartSpr = (CCSprite*)(CurTempNode->getChildByTag(UI_EQ_PART_HORSE_H));
		nPartSpr->setVisible(false);
	}
}

//???t???????/???
void KgameWorld::SetPiFengState(int  nNpcIndex)
{
	if (nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;
	if (ParentNode_npc && Npc[nNpcIndex].m_PifengType <= 0)
	{
		char nTempKey[64];
		t_sprintf(nTempKey, "npc_%d", nNpcIndex);
		std::string _npcKey = nTempKey;

		CCNode* nTempNode = ParentNode_npc->getChildByTagKey(_npcKey);
		if (nTempNode)
		{
			CCSprite* nPartSpr = (CCSprite*)nTempNode->getChildByTag(UI_EQ_PART_PIFENG);
			if (!nPartSpr)
				return;

			if (nPartSpr->isVisible())
				nPartSpr->setVisible(false);
		}
	}
}

bool KgameWorld::isFileExist(const char* pFileName)
{
	if (!pFileName) return false;
	//strFilePathName is :/data/data/ + package name
	std::string filePath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();

	filePath += pFileName;

	FILE* fp = fopen(filePath.c_str(), "r");
	if (fp)
	{
		fclose(fp);
		fp = NULL;
		return true;
	}
	return false;
}

void KgameWorld::copyData(const char* pFileName)
{
	std::string strPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(pFileName);
	ssize_t len = 0;
	unsigned char* data = NULL;
	data = CCFileUtils::sharedFileUtils()->getFileData(strPath.c_str(), "r", &len);
	std::string destPath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();
	destPath += pFileName;
	FILE* fp = fopen(destPath.c_str(), "w+");
	if (fp)
	{
		fwrite(data, sizeof(unsigned char), len, fp);
		fclose(fp);
		fp = NULL;
	}

	if (data)
	{
		delete[] data;
		data = NULL;
	}
}

/*
void KgameWorld::onEnter()
{

}

void KgameWorld::onExit()
{

}
//????? ?? ???????
void KgameWorld::onEnterTransitionDidFinish()
{

}*/

/*bool KgameWorld::ccTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
return true;
}
void KgameWorld::ccTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{

}

void KgameWorld::ccTouchCancelled(CCTouch *pTouch, CCEvent *pEvent)
{

}
void KgameWorld::ccTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{//convertTouchToNodeSpace
}
*/
// default implements are used to call script callback if exist
void KgameWorld::onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event* event)
{
	//点击就停止寻路
	/*if (g_fp.getFaceBookState())
		g_fp.reSet();*/

	if (!m_bIsGameSevConnecting) return;

	if (sminMapLayer && sminMapLayer->getScrolling())
		return;

	if (_ItemImmediaBoxLayer && _ItemImmediaBoxLayer->getScrolling())
		return;

	if (nTopControlNode && ((KuiTopControl*)nTopControlNode)->getScrolling())
		return;

	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return;

	if (joystick)
	{
		bool nIsRun;
		nIsRun = joystick->getIsRun();
		//KuiItem *ItemPad = NULL;
		if (nIsRun)
		{
			joystick->setIsRun(false);
			return;
		}
	}

	if (m_tradePadIsOpen || m_skilPadIsOpen || m_itemsPadIsOpen || m_teamPadIsOpen || m_RoleStatePadIsOpen ||
		m_itemExPadIsOpen || m_NpcDialogPadIsOpen || m_talkDialogPadIsOpen || m_getstringPadIsOpen ||
		m_shopDialogPadIsOpen || m_storeboxPadIsOpen || m_npcshopPadIsOpen || m_givePadIsOpen)
	{
		return;
	}

	//CCSetIterator it = pTouches->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	for (auto& item : touches)
	{
		auto touch = item;
		if (touch)
		{
			CCPoint location = touch->getLocation();             //????OpenGL?????(+x?????+y????)????????
			screenPoint = touch->getLocationInView();        //????????(+x?????+y????)
			if (m_NpcIndex > 0 && g_pCoreShell)
			{//????
			 //if (g_pCoreShell->ThrowAwayItem())	//?????????????
			 //return ;
			 //int yyy=g_pCoreShell->GetAutoplayid();
			 //if(yyy)
			 
			 //g_pCoreShell->OperationRequest(GOI_SWITCH_SKILLS, 0, 0);      //?????????????
			 //g_pCoreShell->SceneMapOperation(GSMOI_DEL_GREEN_LINE, 0, 0);  //???????????????
			 //g_pCoreShell->OperationRequest(GOI_JINDUTIAO_CALLBACK, 0, 0); //????????
			 /*screenPoint.x+=origin.x;
			 screenPoint.y+=origin.y;*/

				KUiPlayerItem SelectPlayer;
				int nNPCKind = -1;
				if (g_pCoreShell->FindSelectNPC(screenPoint.x, screenPoint.y, relation_all, false, &SelectPlayer, nNPCKind))
				{
					//int nRelation = g_pCoreShell->GetNPCRelation(SelectPlayer.nIndex);
					if (nNPCKind == kind_player)
					{
						g_GameWorld->OpenSelNpcDialog(SelectPlayer.nIndex, -1);
					}

					g_pCoreShell->LockSomeoneAction(SelectPlayer.nIndex);
				}
				else
					g_pCoreShell->LockSomeoneAction(0);

				int nObjKind = -1;
				int nObjectIdx = 0;
				if (g_pCoreShell->FindSelectObject(screenPoint.x, screenPoint.y, false, nObjectIdx, nObjKind))
				{
					g_pCoreShell->LockObjectAction(nObjectIdx);
				}
				else
					g_pCoreShell->LockObjectAction(0);

				if (g_pCoreShell)
				{
					_clientOperation = true; //客户端有人在

					g_pCoreShell->GotoWhere(screenPoint.x, screenPoint.y, 0, false);
					//显示点击的坐标

#ifdef WIN32
					if (sminMapLayer)
						sminMapLayer->setMpsPos(screenPoint.x, screenPoint.y);
#endif

				}

				return;
			} //end if m_NpcIndex>0
		}//end touch
	}//end for
}

void KgameWorld::onTouchesMoved(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event* event)
{//????????????

 //CCSetIterator it = pTouches->begin();
 //CCTouch* touch = (CCTouch*)(*it);
	for (auto& item : touches)
	{
		auto touch = item;
		if (touch)
		{
			CCPoint location = touch->getLocation();      //????OpenGL?????(+x?????+y????)????????
			screenPoint = touch->getLocationInView();        //????????(+x?????+y????)

															 /*screenPoint.x+=origin.x;
															 screenPoint.y+=origin.y;*/

			if (sminMapLayer && sminMapLayer->getScrolling() && !joystick->getIsRun())
			{ //????????С?????
				sminMapLayer->moveLayer(location, screenPoint);
			}

			if (_ItemImmediaBoxLayer && _ItemImmediaBoxLayer->getScrolling() && _ItemImmediaBoxLayer->getUseModel())
				//??????
				_ItemImmediaBoxLayer->moveLayer(location, screenPoint);

			if (nTopControlNode && ((KuiTopControl*)nTopControlNode)->getScrolling())
				//??????
				((KuiTopControl*)nTopControlNode)->moveLayer(location, screenPoint);
		}
	}
}

void KgameWorld::onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event* event)
{//?????????? ??????
	if (sminMapLayer)
		sminMapLayer->EndedLayer();

	if (_ItemImmediaBoxLayer)
		_ItemImmediaBoxLayer->EndedLayer();

	if (nTopControlNode)
		((KuiTopControl*)nTopControlNode)->EndedLayer();
}

void KgameWorld::onTouchesCancelled(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event* event)
{//?????????????

}
//????????????????
void KgameWorld::buttonCallback(CCNode* pNode)
{//????????б?????????????????
 //#ifdef WIN32
 //	MessageBox("?????:","button call back. tag: %d", pNode->getTag());
 //#endif
}

void KgameWorld::buttonSkillCallback(CCNode* pNode)
{//????????б?????????????????
#ifdef WIN32
 //_CCMessageBox("???????:","button call back. tag: %d", pNode->getTag());
#endif
}

void KgameWorld::ClearOtherNode(int ObjKind, int nIndex)
{
	if (ParentNode_npcother && Player[CLIENT_PLAYER_INDEX].m_nIndex != nIndex)
	{
		if (ObjKind == 1 && Npc[nIndex].m_isDo)
			return;

		if (ObjKind == 1)
			Npc[nIndex].m_isDo = true;

		char nKey[64];
		t_sprintf(nKey, "other_%d", nIndex);
		std::string otherKey = nKey;
		ParentNode_npcother->removeChildByTagKey(otherKey, true);

		/*if (lifeBatchNode)
			lifeBatchNode->removeChildByName(otherKey,true);*/

		t_sprintf(nKey, "blood_%d", nIndex);
		otherKey = nKey;
		ParentNode_npcblood->removeChildByTagKey(otherKey, true);
	}
}

void KgameWorld::ClearObjNode(int ObjKind, int nIndex)
{
	if (!ParentNode_obj)
		return;

	if (ObjKind == 1 && Object_[nIndex].m_isDo)
		return;

	if (ObjKind == 1)
		Object_[nIndex].m_isDo = true;

	CCNode* nCurNode = ParentNode_obj->getChildByTag(nIndex);
	if (nCurNode)
	{
		nCurNode->setVisible(false);
		ParentNode_obj->removeChild(nCurNode, true);
	}
}

void KgameWorld::setUiplayerPos(int nIndex, int nPosX, int nPosY, int nPosZ)
{

	if (Player[CLIENT_PLAYER_INDEX].m_nIndex == nIndex)
	{
		int NewscrX = nPosX, NewscrY = nPosY;
		SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, nPosZ);

		if (joystick)
			joystick->setRolePoint(ccp(NewscrX, visibleSize.height - NewscrY));

		if (KskillMenu)
			KskillMenu->setRolePoint(ccp(NewscrX, visibleSize.height - NewscrY));
	}
}


void KgameWorld::MoveObject(int ObjKind, int nIndex, bool nIsClear, int nPosX, int nPosY, int nPosZ)
{ 
	CCLOG("gameWorld::MoveObject"); 
	//KAutoCriticalSection AutoLock(m_GameProcessLock);
	char msg[64] = { 0 };
	switch (ObjKind)
	{
	case OBJ_NODE_MISS:
	{//?????滭

		if (!ParentNode_miss || nIndex <= 0 || nIndex >= MAX_MISSLE)
			break;

		if (CCNode* nCurNode = ParentNode_miss->getChildByTag(nIndex))
		{//?????????? 
			if (nIsClear)
			{
				nCurNode->setVisible(false);                  //???????
															  //nCurNode->retain();
				ParentNode_miss->removeChild(nCurNode, true);  //?????????μ????????
															   //nCurNode->autorelease();
				break;
			}
			//????λ?? ??????????滭
			int NewscrX = nPosX, NewscrY = nPosY;
			SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, nPosZ);      //?????????????????????
			nCurNode->setPosition(ccp(NewscrX, visibleSize.height - NewscrY));  //GL????
			break;
		}
		CCNode* nMissNode = CCNode::create();
		if (!nMissNode)
			break;
		ParentNode_miss->addChild(nMissNode, 1, nIndex);
		int NewscrX = nPosX, NewscrY = nPosY;
		SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, nPosZ);        //?????????????????????
		NewscrY = visibleSize.height - NewscrY;
		nMissNode->setPosition(ccp(NewscrX, NewscrY));  //GL????

														/* CCSprite *zMissSpr=CCSprite::create();
														if (zMissSpr)
														{
														zMissSpr->setAnchorPoint(ccp(0,0));
														nMissNode->addChild(zMissSpr,2,1);
														}*/
	}
	break;
	case OBJ_NODE_OBJSET:
	{//????????
		if (!ParentNode_obj || nIndex <= 0 || nIndex >= MAX_OBJECT)
			break;
		if (CCNode* nCurNode = ParentNode_obj->getChildByTag(nIndex))
		{
			if (nIsClear)
			{
				nCurNode->setVisible(false);//???????
											// nCurNode->retain();
				ParentNode_obj->removeChild(nCurNode, true);  //?????????μ????????
															  //nCurNode->autorelease();
				break;
			}
			//????λ??
			int NewscrX = nPosX, NewscrY = nPosY;
			SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, nPosZ);      //?????????????????????
			nCurNode->setPosition(ccp(NewscrX, visibleSize.height - NewscrY));  //GL????
			break;
		}
		CCNode* nObjNode = CCNode::create();
		if (!nObjNode || nObjNode == NULL)
			break;
		ParentNode_obj->addChild(nObjNode, 0, nIndex);

		int NewscrX = nPosX, NewscrY = nPosY;
		SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, nPosZ);        //?????????????????????
		NewscrY = visibleSize.height - NewscrY;
		nObjNode->setPosition(ccp(NewscrX, NewscrY));  //GL????

													   /* CCSprite *zObjSpr=CCSprite::create();
													   if (zObjSpr)
													   {
													   zObjSpr->setAnchorPoint(ccp(0,0));
													   nObjNode->addChild(zObjSpr,1,1);
													   }

													   CCSize nTempSize;
													   nTempSize.width  = 100;
													   nTempSize.height = 14;
													   LabelTTF *objnamelabel = LabelTTF::create("",_language_FontPath,12,nTempSize,kCCTextAlignmentCenter);//Arial
													   //objnamelabel->setColor(Color3B::YELLOW);
													   objnamelabel->setPosition(ccp(0,20));
													   nObjNode->addChild(objnamelabel,1,2);
													   */
	}
	break;
	case OBJ_NODE_UI:
		break;
	case OBJ_NODE_MAP:
		break;
	case OBJ_NODE_NPC:
	{//NPC ???????λ?????
		if (nIndex <= 0 || nIndex >= MAX_NPC)
			break;
		//?????                     --???? --------------????
		//ParentNode_npc ????????? nCurNode???NPC???????滹?и??????????
		//if (CCNode * nCurNode = ParentNode_npc->getChildByTag(nIndex))
		char nKey[64];
		t_sprintf(nKey, "npc_%d", nIndex);
		std::string npcKey = nKey;

		if (CCNode* nCurNode = (CCNode*)ParentNode_npc->getChildByTagKey(npcKey))
		{
			if (nIsClear && Player[CLIENT_PLAYER_INDEX].m_nIndex != nIndex)
			{//??????????
			 //??????? ?????
				char nKey[64];
				t_sprintf(nKey, "other_%d", nIndex);
				std::string otherKey = nKey;
				ParentNode_npcother->removeChildByTagKey(otherKey, true);
				t_sprintf(nKey, "blood_%d", nIndex);
				std::string bloodKey = nKey;
				ParentNode_npcblood->removeChildByTagKey(bloodKey, true);

				nCurNode->setVisible(false);//???????
				ParentNode_npc->removeChild(nCurNode, true);  //?????????μ????????

				break;
			}
			//????λ??
			int NewscrX = nPosX, NewscrY = nPosY;
			SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, nPosZ);        //?????????????????????
			nCurNode->setPosition(ccp(NewscrX, visibleSize.height - NewscrY));  //GL????
																				//??????
																				//ccColor3B nAdiustColor = {255,255,255};
			if (Player[CLIENT_PLAYER_INDEX].m_nIndex == nIndex)
			{
				if (joystick)//?????????????
					joystick->setRolePoint(ccp(NewscrX, visibleSize.height - NewscrY));

				if (KskillMenu)//?????????????
					KskillMenu->setRolePoint(ccp(NewscrX, visibleSize.height - NewscrY));
			}
			break;
		}
		//CCNode *nNpcNode = CCNode::create();
		CCNode* nNpcNode = CCNode::create();
		if (!nNpcNode || nNpcNode == NULL)
			break;
		nNpcNode->setTagbyKey(npcKey);
		ParentNode_npc->addChild(nNpcNode, 1, nIndex);
		//??-??(??--??) ????????????????????????????
		int NewscrX = nPosX, NewscrY = nPosY;
		SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, nPosZ);        //?????????????????????
		nNpcNode->setPosition(ccp(NewscrX, visibleSize.height - NewscrY));  //GL????
	}//end case
	break;
	case OBJ_NODE_ITEM:
		break;
	default:
		break;
	}
}
/*
CCNode *KgameWorld::GetMainWorldNode(int nNodeKind)
{
switch(nNodeKind)
{
case OBJ_NODE_UI:
break;
case OBJ_NODE_MAP:
break;
case OBJ_NODE_NPC:
{//NPC ???????λ?????
return ParentNode_npc;
}
break;
case OBJ_NODE_MISS:
break;
case OBJ_NODE_ITEM:
break;
default:
break;
}
return NULL;
}
*/
void KgameWorld::RemoveObject(int ObjKind, int nIndex)
{
	//KAutoCriticalSection AutoLock(m_GameProcessLock);
	switch (ObjKind)
	{
	case OBJ_NODE_UI:
		break;
	case OBJ_NODE_MAP:
		break;
	case OBJ_NODE_NPC:
	{
		char nTempKey[64];
		t_sprintf(nTempKey, "npc_%d", nIndex);
		std::string _npcKey = nTempKey;
		if (CCNode* nCurNode = ParentNode_npc->getChildByTagKey(_npcKey))
		{
			//nCurNode->runAction(Sequence::create(DelayTime::create(0.1f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
			nCurNode->removeAllChildrenWithCleanup(true);//????????μ?????????
			ParentNode_npc->removeChild(nCurNode, true);  //?????????μ????????
														  //if (ParentNode_npc)//????????????????
														  //	ParentNode_npc->sortAllChildren();
														  //ParentNode_npc->removeChildByTag(nIndex,true);
														  //removeFromParent();
		}
	}
	break;
	default:
		break;
	}
	return;
}


//???????
int KgameWorld::getIndexBySkillID(int nSkillIdx)
{
	for (int i = 0; i < MAX_FUZHUSKILL_COUNT; i++)
	{
		if (auxiliaryskill[i].m_skillidx == nSkillIdx)
		{//?????????
			return i;
		}
	}
	return -1;
}

//skill nut phu
void KgameWorld::setaauxiliaryskillInfo(int nSkillIdx, int nModelSkill, int uGenre, char* icoPath, bool isRemove)
{
	UiSoundPlay_Ui(UI_SI_PICKPUT_ITEM);

	int nCount = 0;
	if (KskillMenu && nSkillIdx > 0 && nSkillIdx < MAX_SKILL && icoPath)
	{
		ISkill* pOrdinSkill = g_SkillManager.GetSkill(nSkillIdx, 1);

		int i, j;
		bool isReturn = false;
		for (i = 0; i < MAX_FUZHUSKILL_COUNT; i++)
		{
			if (auxiliaryskill[i].m_skillidx == nSkillIdx && isRemove == true)
			{
				if (pOrdinSkill && pOrdinSkill->IsAura())
					Npc[m_NpcIndex].SetAuraSkill(0);
				if (KskillMenu)
				{
					KskillMenu->removeChild(auxiliaryskill[i].auxiliaryskillSpr, true);
					KskillMenu->removeChild(auxiliaryskill[i].timeLoopLayer, true);
				}
				
				// xoa skill
				if (auxiliaryskill[i].auraEffectRing)
				{
					auxiliaryskill[i].auraEffectRing->removeFromParent();
					auxiliaryskill[i].auraEffectRing = NULL;
				}
				
				auxiliaryskill[i].timeLoopLayer = NULL;
				auxiliaryskill[i].auxiliaryskillSpr = NULL;
				auxiliaryskill[i].m_skillidx = 0;
				auxiliaryskill[i].m_nModelSkill = 0;
				//auxiliaryskill[i].nIndex = i;
				//auxiliaryskill[i]._loopCount = 0;
				auxiliaryskill[i]._nextUseTime = 0;
				isReturn = true;
                j = i;
			}
		}

		if (isReturn)
		{
			KIniFile accinfo;
			bool isSave = true;
			if (isSave && accinfo.Load(ACC_FILE_PATH, true))//add by tuanln xoa thong tin skill phim phu
			{
				char nTmepKey[64];
				t_sprintf(nTmepKey, "skill_%u_%d", g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name), j);
				char nTempStr[64];
				int nSkillIdx = 0, nModelSkill = 0, uGenre = 0; char icoPath[128] = "";
				t_sprintf(nTempStr, "%d", nSkillIdx);
				accinfo.WriteString(nTmepKey, "right", nTempStr);
				t_sprintf(nTempStr, "%d", uGenre);
				accinfo.WriteString(nTmepKey, "genre_p", nTempStr);
				t_sprintf(nTempStr, "%d", nModelSkill);
				accinfo.WriteString(nTmepKey, "model_p", nTempStr);
				accinfo.WriteString(nTmepKey, "path_p", icoPath);
                
				accinfo.Save(ACC_FILE_PATH);
				accinfo.Clear();
			}
			return;
		}

        
        //CCSprite* squareSprite = NULL;
        
        
		for (i = 0; i < MAX_FUZHUSKILL_COUNT; i++)
		{
			if (auxiliaryskill[i].m_skillidx == nSkillIdx && isRemove == true)
			{//?????????
				if (pOrdinSkill && pOrdinSkill->IsAura())
					Npc[m_NpcIndex].SetAuraSkill(0);
				if (KskillMenu)
				{
					KskillMenu->removeChild(auxiliaryskill[i].auxiliaryskillSpr, true);
					KskillMenu->removeChild(auxiliaryskill[i].timeLoopLayer, true);
				}
				
				// xoa skill
				if (auxiliaryskill[i].auraEffectRing)
				{
					auxiliaryskill[i].auraEffectRing->removeFromParent();
					auxiliaryskill[i].auraEffectRing = NULL;
				}
				
				auxiliaryskill[i].timeLoopLayer = NULL;
				auxiliaryskill[i].auxiliaryskillSpr = NULL;
				auxiliaryskill[i].m_skillidx = 0;
				auxiliaryskill[i].m_nModelSkill = 0;
				//auxiliaryskill[i].nIndex = i;
				//auxiliaryskill[i]._loopCount = 0;
				auxiliaryskill[i]._nextUseTime = 0;
				break;
			}
			
			if (auxiliaryskill[i].m_skillidx == nSkillIdx && isRemove == false)//fix by tuanln chuyen gs tu dong buff skill ho tro bi dong
				break;
				
			if (auxiliaryskill[i].m_skillidx <= 0)
			{
				auxiliaryskill[i].m_skillidx = nSkillIdx;
				auxiliaryskill[i].m_nModelSkill = nModelSkill;

				CCTexture2D* bgCur = NULL;
				int nTempX, nTempY, nCavesWidth = 0, nCavesHeight = 0, nIsClear = 0;

				bgCur = ccgetTxtData(icoPath, 0, 0, 0, 0, &nTempX, &nTempY, 0, 1, &nCavesWidth, &nCavesHeight, &nIsClear);
				if (bgCur)
				{
					CCSprite* btn_normal_sprite = CCSprite::createWithTexture(bgCur);
					CCSprite* btn_select_sprite = CCSprite::createWithTexture(bgCur);

					/*CCFadeTo* fadeto88 = CCFadeTo::create(0.5, 88);
					CCFadeTo* fadeto255 = CCFadeTo::create(1, 255);
					CCActionInterval* fadeaction = CCSequence::create(fadeto88, fadeto255, NULL);
					btn_normal_sprite->runAction(CCRepeatForever::create(fadeaction));*/
                    
                    CCSprite* nor_circleMask = CCSprite::create("mainskillmix.png");
                    CCSprite* sel_circleMask = CCSprite::create("mainskillmix.png");
                    nor_circleMask->setContentSize(CCSizeMake(40, 40));
                    sel_circleMask->setContentSize(CCSizeMake(40, 40));
                    //sel_circleMask->setScale(0.5f);
                    ccColor4F white = { 1, 1, 0, 1 };
                    CCDrawNode* stencil = CCDrawNode::create();
                    ClippingNode* clippingNode = ClippingNode::create();
                    stencil->drawSolidCircle(ccp(0, 0), 18, 0, 50, white);
                    CCSprite* squareSprite = CCSprite::createWithTexture(bgCur);
                    //clippingNode->addChild(nor_circleMask);
                    clippingNode->addChild(squareSprite);
                    clippingNode->setStencil(stencil);
                    
                    CCDrawNode* sel_stencil = CCDrawNode::create();
                    ClippingNode* sel_clippingNode = ClippingNode::create();
                    CCSprite* sel_squareSprite = CCSprite::createWithTexture(bgCur);
                    sel_stencil->drawSolidCircle(ccp(0, 0), 18, 0, 50, white);
                    //sel_clippingNode->addChild(sel_circleMask);

                    sel_clippingNode->addChild(sel_squareSprite);
                    sel_clippingNode->setStencil(sel_stencil);
                    sel_clippingNode->setPosition(ccp(35,35));

					float scaleGoc = 1.5f;

					// Phan lo?i t?ng case ?? bi?t scale g?c (gi?ng trong setauxiliaryskillInfo)
					switch (i)
					{
					case 0: scaleGoc = 1.5f; break;
					case 1: scaleGoc = 1.5f; break;
					case 2: scaleGoc = 1.5f; break;
					case 3: scaleGoc = 1.5f; break;
					case 4: scaleGoc = 1.5f; break;
					case 5: scaleGoc = 1.2f; break;
					case 6: scaleGoc = 1.2f; break;
					case 7: scaleGoc = 1.2f; break;
					default: scaleGoc = 1.0f; break;
					}

					//auxiliaryskill[i].auxiliaryskillSpr = CCMenuItemSprite::create(nor_circleMask, sel_circleMask, NULL, this, menu_selector(KgameWorld::auxiliaryskillCallback));
					auxiliaryskill[i].auxiliaryskillSpr = RunScaleItem::create(nor_circleMask, sel_circleMask, this, menu_selector(KgameWorld::auxiliaryskillCallback), scaleGoc);
                    clippingNode->setPosition(ccp(20,20));
                    auxiliaryskill[i].auxiliaryskillSpr->addChild(clippingNode, 3);
                    
					//Color4B nColor = Color4B(255, 255, 255, 200);
					//auxiliaryskill[i].timeLoopLayer = CCLayerColor::create(nColor);
					//auxiliaryskill[i].timeLoopLayer->setAnchorPoint(Vec2(0, 0));
					//	colorLayer = CCLayerColor::create(_ccColor);//颜色层
					//colorLayer->setPosition(_ccPoint);
					//colorLayer->setContentSize(_ccSize);//设置和窗口的大小
					//auxiliaryskill[i].auxiliaryskillSpr->setScale(1.5);

					if (i == 0)
					{
						//auxiliaryskill[i].auxiliaryskillSpr->setScale(1.5);
						auxiliaryskill[i].OffsetX = origin.x + visibleSize.width - auxiliaryskill[i].auxiliaryskillSpr->getContentSize().width / 2 - 215; //100 150
						auxiliaryskill[i].OffsetY = origin.y + auxiliaryskill[i].auxiliaryskillSpr->getContentSize().height / 2 - 5; //10 30
					}
					else
					{
						switch (i)
						{
						case 1:
						{
							//auxiliaryskill[i].auxiliaryskillSpr->setScale(1.5);
							auxiliaryskill[i].OffsetX = auxiliaryskill[i - 1].OffsetX + 20;
							auxiliaryskill[i].OffsetY = auxiliaryskill[i - 1].OffsetY + 65;
						}
						break;
						case 2:
						{
							//auxiliaryskill[i].auxiliaryskillSpr->setScale(1.5);
							auxiliaryskill[i].OffsetX = auxiliaryskill[i - 1].OffsetX + 35;
							auxiliaryskill[i].OffsetY = auxiliaryskill[i - 1].OffsetY + 55;
						}
						break;
                        case 3:
                        {
							//auxiliaryskill[i].auxiliaryskillSpr->setScale(1.5);
                            auxiliaryskill[i].OffsetX = auxiliaryskill[i - 1].OffsetX + 60;
                            auxiliaryskill[i].OffsetY = auxiliaryskill[i - 1].OffsetY + 30;
                        }
                        break;
                        case 4:
                        {	
							//auxiliaryskill[i].auxiliaryskillSpr->setScale(1.5);
                            auxiliaryskill[i].OffsetX = auxiliaryskill[i - 1].OffsetX + 65;
                            auxiliaryskill[i].OffsetY = auxiliaryskill[i - 1].OffsetY - 30;
                        }
                        break;
                            case 5:
                            {
                                //auxiliaryskill[i].auxiliaryskillSpr->setScale(1.2);
                                auxiliaryskill[i].OffsetX = origin.x + visibleSize.width - auxiliaryskill[i].auxiliaryskillSpr->getContentSize().width / 2 - 255;
                                auxiliaryskill[i].OffsetY = origin.y + auxiliaryskill[i].auxiliaryskillSpr->getContentSize().height / 2 + 40;
                            }
                            break;
                            case 6:
                            {
                                //auxiliaryskill[i].auxiliaryskillSpr->setScale(1.2);
                                auxiliaryskill[i].OffsetX = auxiliaryskill[i - 1].OffsetX + 35;
                                auxiliaryskill[i].OffsetY = auxiliaryskill[i - 1].OffsetY + 75;
                            }
                            break;
                            case 7:
                            {
                                //auxiliaryskill[i].auxiliaryskillSpr->setScale(1.2);
                                auxiliaryskill[i].OffsetX = auxiliaryskill[i - 1].OffsetX + 65;
                                auxiliaryskill[i].OffsetY = auxiliaryskill[i - 1].OffsetY + 65;
                            }
                            break;
                            
						default:
						{//3,4
							//auxiliaryskill[i].auxiliaryskillSpr->setScale(1.5);
							auxiliaryskill[i].OffsetX = auxiliaryskill[i - 1].OffsetX + 50;
							auxiliaryskill[i].OffsetY = auxiliaryskill[i - 1].OffsetY;
						}
						break;
						}
					}

					auxiliaryskill[i].auxiliaryskillSpr->setPosition(ccp(auxiliaryskill[i].OffsetX, auxiliaryskill[i].OffsetY));
					//Size nTempS = auxiliaryskill[i].auxiliaryskillSpr->getContentSize();
					//auxiliaryskill[i].timeLoopLayer->setContentSize(nTempS);
					//auxiliaryskill[i].timeLoopLayer->setPosition(ccp(auxiliaryskill[i].OffsetX - nTempS.width / 2, auxiliaryskill[i].OffsetY - nTempS.height / 2));

					// --- T?O TIME LOOP LAYER --- //
					Color4B nColor = Color4B(0, 0, 0, 100); // n?n ?en m?
					auxiliaryskill[i].timeLoopLayer = CCLayerColor::create(nColor);
					auxiliaryskill[i].timeLoopLayer->setAnchorPoint(Vec2(0, 0));

					Size nTempS = auxiliaryskill[i].auxiliaryskillSpr->getContentSize();
					auxiliaryskill[i].timeLoopLayer->setContentSize(nTempS);
					auxiliaryskill[i].timeLoopLayer->setAnchorPoint(Vec2(0.5f, 0.5f));
					auxiliaryskill[i].timeLoopLayer->setVisible(false);
					
					// Bo tròn timeLoopLayer b?ng mask
					CCDrawNode* loopStencil = CCDrawNode::create();
					loopStencil->drawSolidCircle(ccp(nTempS.width / 2, nTempS.height / 2), nTempS.width / 2, 0, 50, Color4F(1, 1, 1, 1));
					ClippingNode* loopClip = ClippingNode::create();
					loopClip->setAnchorPoint(Vec2(0.5f, 0.5f));
					loopClip->setStencil(loopStencil);
					loopClip->setContentSize(nTempS);
					loopClip->setPosition(ccp(auxiliaryskill[i].OffsetX, auxiliaryskill[i].OffsetY));
					loopClip->setScale(auxiliaryskill[i].auxiliaryskillSpr->getScale()); // s?a ?úng
					loopClip->addChild(auxiliaryskill[i].timeLoopLayer);

					// N?u là Aura thi add vao
					if (pOrdinSkill && pOrdinSkill->IsAura())
					{
						CCSprite* rotatingRing = CCSprite::create("ui/skill_selected.png");
						rotatingRing->setPosition(ccp(auxiliaryskill[i].auxiliaryskillSpr->getContentSize().width / 2,
															  auxiliaryskill[i].auxiliaryskillSpr->getContentSize().height / 2));
						//rotatingRing->setOpacity(200);
						rotatingRing->setContentSize(nTempS);
						if (i >=5)
							rotatingRing->setScale(auxiliaryskill[i].auxiliaryskillSpr->getScale()+0.1f); // tùy ch?nh
						else
							rotatingRing->setScale(auxiliaryskill[i].auxiliaryskillSpr->getScale()-0.2f); // tùy ch?nh
						
						auxiliaryskill[i].auxiliaryskillSpr->addChild(rotatingRing, 10);
								

						CCRotateBy* rotateAction = CCRotateBy::create(1.0f, 360);
						rotatingRing->runAction(CCRepeatForever::create(rotateAction));

						auxiliaryskill[i].auraEffectRing = rotatingRing; // l?u l?i ?? sau này xóa
					}


					// --- T?O LABEL B? ??M COOLDOWN --- //
					auxiliaryskill[i].cdLabel = Label::createWithSystemFont("", "Arial", 20); // font & size tùy ch?nh
					auxiliaryskill[i].cdLabel->setAnchorPoint(Vec2(0.5f, 0.5f));
					auxiliaryskill[i].cdLabel->setColor(Color3B::YELLOW);
					auxiliaryskill[i].cdLabel->enableOutline(Color4B::BLACK, 2);
					auxiliaryskill[i].cdLabel->setPosition(Vec2(nTempS.width / 2, nTempS.height / 2)); // n?m gi?a icon
					auxiliaryskill[i].cdLabel->setVisible(false); // ?n m?c ??nh
					auxiliaryskill[i].auxiliaryskillSpr->addChild(auxiliaryskill[i].cdLabel, 10); // add vào trên icon
					

					if (KskillMenu)
					{
						//auxiliaryskill[i]._loopCount = 0;
						auxiliaryskill[i]._nextUseTime = 0;

						auxiliaryskill[i].auxiliaryskillSpr->setTempTag(i + 1);
                        
						KskillMenu->addChild_(auxiliaryskill[i].auxiliaryskillSpr, nSkillIdx);
						auxiliaryskill[i].auxiliaryskillSpr->setLocalZOrder(-1);


						//auxiliaryskill[i].timeLoopLayer->setScaleY(100);

						KskillMenu->addChild_Key(loopClip, "color");

						ISkill* pSkill = g_SkillManager.GetSkill(auxiliaryskill[i].m_skillidx, 1);
						int loopTimel = 0;
						if (pSkill)
						{
							if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_HorseType)
								loopTimel = pSkill->GetHorsePerCast();
							else
								loopTimel = pSkill->GetDelayPerCast();
						}
						
						if (loopTimel <= 0)
							auxiliaryskill[i].timeLoopLayer->setVisible(false);

						//KskillMenu->setDialogPosition(Vec2(visibleSize.width / 2, -visibleSize.height / 2));
					}

					if (pOrdinSkill)
					{
						if (pOrdinSkill->IsAura())
						{
							Npc[m_NpcIndex].SetAuraSkill(nSkillIdx);
						}
						else
						{
							//Npc[m_NpcIndex].SetAuraSkill(0);
						}
						//****************************************************************
						KIniFile accinfo;
						bool isSave = true;
						if (isSave && accinfo.Load(ACC_FILE_PATH, true))//add by tuanln luu thong tin skill phim phu
						{
                            //ccMessageBox_new("luu skill phim phu 12558");
							char nTmepKey[64];
							t_sprintf(nTmepKey, "skill_%u_%d", g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name), i);
                            //t_sprintf(nTmepKey, "_%d", i);
                            //ccMessageBox_new(nTmepKey);
                            char nTempStr[64];
							t_sprintf(nTempStr, "%d", nSkillIdx);
							accinfo.WriteString(nTmepKey, "right", nTempStr);
							t_sprintf(nTempStr, "%d", uGenre);
							accinfo.WriteString(nTmepKey, "genre_p", nTempStr);
							t_sprintf(nTempStr, "%d", nModelSkill);
							accinfo.WriteString(nTmepKey, "model_p", nTempStr);
							accinfo.WriteString(nTmepKey, "path_p", icoPath);
                            //t_sprintf(nTempStr, "%d", i);
                            //accinfo.WriteString(nTmepKey, "index_p", nTempStr);
							accinfo.Save(ACC_FILE_PATH);
							accinfo.Clear();
						}
						//****************************************************************
					}
				}
				break;
			}
		}
	}
}

void KgameWorld::setattackSprInfo(int nSkillIdx, int uGenre, char* icoPath, bool isSave)
{

	if (nSkillIdx > 0 && nSkillIdx < MAX_SKILL && icoPath)
	{
		UiSoundPlay_Ui(UI_SI_PICKPUT_ITEM);

		mainattackSkill = nSkillIdx;
		Player[CLIENT_PLAYER_INDEX].SetLeftSkill(nSkillIdx, true);

		char nCurPath[128];
		t_sprintf(nCurPath, "%s", icoPath);
		g_StrLower(nCurPath);
		int m_nWidth, m_nHeight, nFrams;
		CCTexture2D* bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo, sizeof(nSprInfo));
		bgCur = _getinidata.findinidata_one(nCurPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_COUNT);
		if (bgCur == NULL)
			return;

		if (psortSkillItem_l)
		{
			CCSprite* btn_normal_sprite = CCSprite::createWithTexture(bgCur);
			psortSkillItem_l->setEnabled(true);
			psortSkillItem_l->setNormalImage((Node*)btn_normal_sprite);
			CCSprite* btn_normal_sprite_0 = CCSprite::createWithTexture(bgCur);
			psortSkillItem_l->setSelectedImage((Node*)btn_normal_sprite_0);
			//psortSkillItem_l->setDisabledImage(btn_normal_sprite);
			KIniFile accinfo;
			if (isSave && accinfo.Load(ACC_FILE_PATH, true))
			{

				char nTmepKey[64];
				t_sprintf(nTmepKey, "skill_%u", g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));

				char nTempStr[64];
				t_sprintf(nTempStr, "%d", nSkillIdx);
				accinfo.WriteString(nTmepKey, "left", nTempStr);

				t_sprintf(nTempStr, "%d", uGenre);
				accinfo.WriteString(nTmepKey, "genre", nTempStr);
				//t_sprintf(nTempStr,"%d",uGenre);
				accinfo.WriteString(nTmepKey, "path", icoPath);

				accinfo.Save(ACC_FILE_PATH);
				accinfo.Clear();
			}
		}
	}
}
/*
BOOL KgameWorld::MakeClip(long nX, long nY, long nWidth, long nHeight, KClipper* pClipper)
{
// ??????ü???
pClipper->x = nX; //λ??
pClipper->y = nY; //λ??
pClipper->width = nWidth; //???
pClipper->height = nHeight;//???
pClipper->top = 0;
pClipper->left = 0;
pClipper->right = 0;

// ????ü?
if (pClipper->y < m_ClipRect.top)
{
pClipper->y = m_ClipRect.top;
pClipper->top = m_ClipRect.top - nY;
pClipper->height -= pClipper->top;
}
if (pClipper->height <= 0)
return FALSE;

// ?±??ü?
if (pClipper->height > m_ClipRect.bottom - pClipper->y)
{
pClipper->height = m_ClipRect.bottom - pClipper->y;
}
if (pClipper->height <= 0)
return FALSE;

// ????ü?
if (pClipper->x < m_ClipRect.left)
{
pClipper->x = m_ClipRect.left;
pClipper->left = m_ClipRect.left - nX;
pClipper->width -= pClipper->left;
}
if (pClipper->width <= 0)
return FALSE;

// ????ü?
if (pClipper->width > m_ClipRect.right - pClipper->x)
{
pClipper->right = pClipper->width + pClipper->x - m_ClipRect.right;
pClipper->width -= pClipper->right;
}
if (pClipper->width <= 0)
return FALSE;

return TRUE;
}*/
//??????

int KgameWorld::FilterTextColor(char* pMsgBuff, unsigned short nMsgLength)
{
	nMsgLength = TClearSpecialCtrlInEncodedText(pMsgBuff, nMsgLength, KTC_ENTER);          //??????????
	nMsgLength = TClearSpecialCtrlInEncodedText(pMsgBuff, nMsgLength, KTC_COLOR);          //??????????
	//nMsgLength = TClearSpecialCtrlInEncodedText(pMsgBuff, nMsgLength, KTC_COLOR_RESTORE);  //?????????
	nMsgLength = TClearSpecialCtrlInEncodedText(pMsgBuff, nMsgLength, KTC_BORDER_COLOR);   //??????????
	// nMsgLength = TClearSpecialCtrlInEncodedText(pMsgBuff, nMsgLength, KTC_BORDER_RESTORE); //??????????
	nMsgLength = TClearSpecialCtrlInEncodedText(pMsgBuff, nMsgLength, KTC_INLINE_PIC);     //??????????
	//nMsgLength = TClearSpecialCtrlInEncodedText(pMsgBuff, nMsgLength, KTC_LINK);           //???????????
	//	return TEncodeText(pMsgBuff, nMsgLength);
	return  nMsgLength;
}

void KgameWorld::ChannelMessageArrival(UINT nChannelID, char* szSendName, char* pMsgBuff, unsigned short nMsgLength, bool bSucc, UINT nItemDwidx, int nPackage)
{//???? ?????
	if (!pMsgBuff || !sfunLayer) return;

	if (!bSucc)
	{
		//char szInfo[256];
		//int n = sprintf(szInfo, "???, ?????δ????,??????????!");
		//KUiMsgCentrePad::SystemMessageArrival(szInfo, n);
		return;
	}

	int nIndex = -1;
	if (nChannelID == -1)	//gm alias ID
	{
		//????????
		int nChannelDataCount = ((Kuiplayerfun*)sfunLayer)->GetChannelCount();
		for (int n = 0; n < nChannelDataCount; n++)
		{
			if (((Kuiplayerfun*)sfunLayer)->IsChannelType(n, ch_GM))
			{//GM?
				nIndex = n;
				break;
			}
		}
		if (nIndex < 0)
			return;

		nChannelID = ((Kuiplayerfun*)sfunLayer)->GetChannelID(nIndex);
		if (nChannelID == -1)
			return;
	}
	else
	{
		nIndex = ((Kuiplayerfun*)sfunLayer)->GetChannelIndex(nChannelID);
		if (nIndex < 0)
			return;
		//if (IsInBlackName(szSendName))  //?????????
		//	 return;
	}

	//int msglen = TEncodeText(pMsgBuff,nMsgLength);//??????????
	char nTempstr[512];
	ZeroMemory(nTempstr, sizeof(nTempstr));
	memcpy(&nTempstr[0], pMsgBuff, nMsgLength);
	nMsgLength = FilterTextColor(nTempstr, nMsgLength);
	nTempstr[nMsgLength] = '\0';
	char nTempSendname[64];
	t_sprintf(nTempSendname, "%s", szSendName);//nChannelID

	if (chatLayer)
		// chatLayer->addmsg(nTempSendname,nTempstr);
		chatLayer->NewChannelMessageArrival(nChannelID, nTempSendname, nTempstr, nMsgLength, nItemDwidx, szSendName, nPackage);

	((Kuiplayerfun*)sfunLayer)->NewChannelMessageArrival(nChannelID, nTempSendname, nTempstr, nMsgLength, nItemDwidx, szSendName, nPackage);

	/*if (((Kuiplayerfun*)sfunLayer)->GetChannelSubscribe(nIndex) &&
		((Kuiplayerfun*)sfunLayer)->IsChannelType(nIndex, ch_Screen))*/
	int nChannelIndex = ((Kuiplayerfun*)sfunLayer)->FindActivateChannelIndex(nChannelID);

	if (nChannelIndex >= CH_NEARBY)
	{
		int nID = ((Kuiplayerfun*)sfunLayer)->GetChannelResourceIndex(nChannelIndex);
		if (nID == CH_NEARBY)
		{//附近聊天 头顶显示
			//MessageBox(nTempstr,G2U(nTempSendname).c_str());
			KUiPlayerItem SelectPlayer;
			int nKind = -1;
			if (g_pCoreShell->FindSpecialNPC(szSendName, &SelectPlayer, nKind) && nKind == kind_player)
			{
				//	MessageBox(nTempstr, "FindSpecialNPC");
				g_pCoreShell->ChatSpecialPlayer(&SelectPlayer, nTempstr, nMsgLength);
			}
		}
	}

	return;
}

//chat mat
void KgameWorld::MSNMessageArrival(char* szSourceName, char* szSendName, const char* pMsgBuff, unsigned short nMsgLength, bool bSucc, UINT nItemDwidx, bool isClent)
{
	if (!szSourceName || !pMsgBuff) return;
	if (sfunLayer)
		((Kuiplayerfun*)sfunLayer)->ShowMSNMessage(szSourceName, pMsgBuff, nMsgLength, nItemDwidx, isClent);
	//???
	if (chatLayer)
	{
		char Buffer[512];
		char nTempSendName[64];
		ZeroMemory(nTempSendName, sizeof(nTempSendName));
		ZeroMemory(Buffer, sizeof(Buffer));
		int nOffset = 0;
		/*int nLen = 0;
		nLen = strlen(szName);
		memcpy(Buffer + nOffset,szName, nLen);
		nOffset += nLen;
		Buffer[nOffset++] = ':'*/
		memcpy(&Buffer[nOffset], pMsgBuff, nMsgLength);
		//n/Offset += FilterTextColor(Buffer + nOffset, nMsgLength);
		Buffer[nMsgLength] = '\0';
		t_sprintf(nTempSendName, "%s", translate(nTempSendName).c_str());
		t_sprintf(Buffer, "%s", translate(Buffer).c_str());
#ifdef WIN32
		chatLayer->addmsg((char*)translate(nTempSendName).c_str(), Buffer, 12, isClent);
#else	
		chatLayer->addmsg(nTempSendName, Buffer, 12, isClent);
#endif
	}
}

void KgameWorld::QueryAllChannel()
{
	//ccMessageBox_new("???????????","???????????");
	if (sfunLayer)
	{
		((Kuiplayerfun*)sfunLayer)->ReleaseActivateChannelAll();
		((Kuiplayerfun*)sfunLayer)->QueryAllChannel();
	}
}
void KgameWorld::NotifyChannelID(char* ChannelName, UINT channelid, BYTE cost)
{//????????
 // ccMessageBox_new(ChannelName,ChannelName);
 // CCMessageBox(ChannelName,ChannelName);
	if (sfunLayer)
		((Kuiplayerfun*)sfunLayer)->OpenChannel(ChannelName, channelid, cost);  //?????
}

//?????????
bool KgameWorld::AMessageArrival(KSystemMessage* pMsg, void* pParam)  // ???????
{
	if (pMsg == NULL || this == NULL || (pMsg->byParamSize != 0 && pParam == NULL))
		return false;
	//sMsg.eType = SMT_TEAM;
	//sMsg.byConfirmType = SMCT_UI_TEAM_INVITE;

	char agree[64] = { 0 };
	char refuse[64] = { 0 };

	t_sprintf(agree, "%s", (translate(strCoreInfo["G_TEXT_AGREE_JOIN"].c_str())).c_str());
	t_sprintf(refuse, "%s", (translate(strCoreInfo["G_TEXT_REFUSE"].c_str())).c_str());

	switch (pMsg->eType)
	{
	case SMT_CLIQUE://???
	{
		switch (pMsg->byConfirmType)
		{
		case SMCT_UI_TONG_JOIN_APPLY:
		{//???????????????
			KUiPlayerItem* nTempTong = (KUiPlayerItem*)pParam;
			if (!nTempTong)  break;
			if (__isAutoAddTong)
			{//?????????
				g_pCoreShell->TongOperation(GTOI_TONG_JOIN_REPLY, nTempTong->nIndex, true, 0, nTempTong->Name);
				break;
			}
			if (m_talkDialogPadIsOpen_1) break;
			m_talkDialogPadIsOpen_1 = true;
			//	CCLayer * sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "同意加入", "拒绝加入", SMCT_UI_TONG_JOIN_APPLY, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTempTong->nIndex, nTempTong->Name);
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, agree, refuse, SMCT_UI_TONG_JOIN_APPLY, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTempTong->nIndex, nTempTong->Name);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);
		}
		break;
		default:
			break;
		}
	}
	break;
	case SMT_TEAM:
	{//????
		switch (pMsg->byConfirmType)
		{
		case SMCT_UI_TEAM:
		{
			int nMsgLength = strlen(pMsg->szMessage);
			nMsgLength = FilterTextColor(pMsg->szMessage, nMsgLength);
			if (chatLayer)
				//chatLayer->addmsg("队伍:", pMsg->szMessage);
				chatLayer->addmsg((char*)translate(strCoreInfo["G_MESSAGE_SYSTEM_TEAM_HEAD"].c_str()).c_str(), pMsg->szMessage);
		}
		break;
		case SMCT_UI_TEAM_APPLY:
		{//???????????????????,
		 //ccMessageBox_new("??????","test");
			if (m_talkDialogPadIsOpen_1) break;
			//						this->removeChildByTag(OBJ_NODE_TALKDIALOG_NEW,true);
			unsigned int nTarNpcDwid = 0;
			KUiPlayerItem* nTempTeam = (KUiPlayerItem*)pParam;
			if (nTempTeam)
			{
				nTarNpcDwid = nTempTeam->uId;
			}

			m_talkDialogPadIsOpen_1 = true;
			//			CCLayer * sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "同意加入", "拒绝加入", SMCT_UI_TEAM_APPLY, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarNpcDwid);
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, agree, refuse, SMCT_UI_TEAM_APPLY, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarNpcDwid);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);
		}
		break;
		case SMCT_UI_TEAM_INVITE:
		{//???????????
		 //ccMessageBox_new("???????","test");
			if (m_talkDialogPadIsOpen_1) break;
			//						this->removeChildByTag(OBJ_NODE_TALKDIALOG_NEW,true);
			int nTarPlaerindex = 0;
			KUiPlayerItem* nTempTeam = (KUiPlayerItem*)pParam;
			if (nTempTeam)
			{
				nTarPlaerindex = nTempTeam->nIndex;
			}

			m_talkDialogPadIsOpen_1 = true;
			//			CCLayer * sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "同意加入", "拒绝加入", SMCT_UI_TEAM_INVITE, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarPlaerindex);
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, agree, refuse, SMCT_UI_TEAM_INVITE, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarPlaerindex);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);
		}
		break;
		default:
			break;
		}
	}
	break;
	case SMT_NORMAL:
	case SMT_SYSTEM:
	{
		switch (pMsg->byConfirmType)
		{
		case SMCT_UI_TRADE:
		{//????
			if (m_talkDialogPadIsOpen_1) break;
			//strcpy(sPlayer.Name, Npc[nNpcIdx].Name);
			//sPlayer.nIndex = pApply->m_nDestIdx;
			//sPlayer.uId = pApply->m_dwNpcId; KUiPlayerItem
			int nTarPlaerindex = 0;
			KUiPlayerItem* nTempTeam = (KUiPlayerItem*)pParam;
			if (nTempTeam)
			{
				nTarPlaerindex = nTempTeam->nIndex;
			}

			m_talkDialogPadIsOpen_1 = true;

			t_sprintf(agree, "%s", (translate(strCoreInfo["G_TEXT_AGREE_TRADE"].c_str())).c_str());
			t_sprintf(refuse, "%s", (translate(strCoreInfo["G_TEXT_REFUSE"].c_str())).c_str());

			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, agree, refuse, SMCT_UI_TRADE, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarPlaerindex);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);
		}
		break;
		default:
		{
			int nMsgLength = strlen(pMsg->szMessage);
			nMsgLength = FilterTextColor(pMsg->szMessage, nMsgLength);
			if (chatLayer)
			{
				//chatLayer->addmsg("提示:", pMsg->szMessage);

				chatLayer->addmsg((char*)translate(strCoreInfo["G_MESSAGE_SYSTEM_ADVICE_HEAD"].c_str()).c_str(), (char*)translate(pMsg->szMessage).c_str());
				break;
			}
			/*char nKey[32];
			std::string chatKey = "chat_key";
			ui::RichText  * chatRickText=NULL;
			CCLayerColor * chagbgspr =(CCLayerColor *)ParentNode_chat->getChildByTag(CHAT_NODE_BGSPR);
			chatRickText = (ui::RichText  *)chagbgspr->getChildByTagKey(chatKey);
			CCRect CCchatRect = CCRectMake(0,0,chagbgspr->getContentSize().width,80);
			CCSize nParentSize = chagbgspr->getContentSize();
			if (!chatRickText)
			{//?????
			chatRickText = ui::RichText::createWithParentSize(nParentSize);
			chatRickText->setSize(CCchatRect.size);
			chatRickText->ignoreContentAdaptWithSize(false);//?????????????????  ?????
			chatRickText->setAnchorPoint(ccp(0,0));
			chatRickText->setTagbyKey(chatKey);
			chagbgspr->addChild(chatRickText,1);
			}
			chatRickText->clearAllElement();
			chatRickText->setSize(CCchatRect.size);
			float nCurFontSize = 12;
			//t_sprintf(nTempSendname,"[???]:");
			ui::RichElementText* senname = ui::RichElementText::create(1,Color3B::RED,255,UTEXT("[???]:",1).c_str(),_language_FontPath,nCurFontSize);
			ui::RichElementText* Msg     = ui::RichElementText::create(2,Color3B::YELLOW,255,UTEXT(pMsg->szMessage,1).c_str(),_language_FontPath,nCurFontSize);
			chatRickText->pushBackElement(senname);
			chatRickText->pushBackElement(Msg);
			CCSize nRenderSize = chatRickText->getRenderSize();
			chatRickText->setSize(nRenderSize);*/
		}
		break;
		}
	}
	break;
	case SMT_PLAYER:
	{
		switch (pMsg->byConfirmType)
		{
		case SMCT_UI_RENASCENCE:
		{
			if (m_NpcDialogPadIsOpen)
				this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);

			if (m_talkDialogPadIsOpen)
			{
				this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
				m_talkDialogPadIsOpen = false;
			}
			if (m_givePadIsOpen)
			{
				this->removeChildByTag(OBJ_NODE_GIVE, true);
				m_givePadIsOpen = false;
			}
			if (m_npcshopPadIsOpen)
			{
				this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
				m_npcshopPadIsOpen = false;
			}
			if (m_laotouPadIsOpen)
			{
				this->removeChildByTag(OBJ_NODE_LAOTOU, true);
				m_laotouPadIsOpen = false;
			}

			if (m_talkDialogPadIsOpen_1)
				this->removeChildByTag(OBJ_NODE_TALKDIALOG_NEW, true);

			//#define	MSG_RENASCENCE	       "你已经身受重伤!"
			t_sprintf(agree, "%s", (translate(strCoreInfo["G_TEXT_DEATH_RETURN"].c_str())).c_str());
			t_sprintf(refuse, "%s", (translate(strCoreInfo["G_TEXT_DEATH_NOW"].c_str())).c_str());
			char msg[128];
			t_sprintf(msg, "%s", translate(strCoreInfo["G_TEXT_HURT"].c_str()).c_str());
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(msg, agree, refuse, SMCT_UI_RENASCENCE, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback));
			//CCLayer * sDialogLayer_1 = KuiTalkDialog1::create(MSG_RENASCENCE, "回城休养", "原地复活", SMCT_UI_RENASCENCE, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback));
			m_talkDialogPadIsOpen_1 = true;
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);
		}
		break;
		case SMCT_MSG_BOX:
			break;
		default:
			break;
		}
	}
	break;
	default:
		break;
	}

	return true;
}

void KgameWorld::closeNewDialogPadCallback(CCNode* pNode)
{
	m_talkDialogPadIsOpen_1 = false;
}

//??npc???
void KgameWorld::CreatNpcShopDialog()
{
	m_shopDialogPadIsOpen = true;
}
//??talk?????
void KgameWorld::CreatTalkDialog(KUiInformationParam* pWordDataList, int nCount)
{
	/*if (m_NpcDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
		m_NpcDialogPadIsOpen = false;
	}*/
	if (m_talkDialogPadIsOpen)
		this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);

	CCLayer* sTalkDialogLayer = KuiTalkDialog::create(pWordDataList, nCount, this, callfuncN_selector(KgameWorld::closeTaikDialogPadCallback));
	this->addChild(sTalkDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG);
	m_talkDialogPadIsOpen = true;
}

void  KgameWorld::closeTaikDialogPadCallback(CCNode* pNode)
{
	m_talkDialogPadIsOpen = false;
}


void KgameWorld::CreatNpcDialog(KUiQuestionAndAnswer* pContent, KUiNpcSpr* pImage, int nIsTimeClose)
{//
	if (m_NpcDialogPadIsOpen)
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);

	//if (m_talkDialogPadIsOpen)
	//{
	//	this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
	//	m_talkDialogPadIsOpen = false;
	//}

	CCLayer* sDialogLayer = KuiDialog::create(pContent, pImage, nIsTimeClose, this, callfuncN_selector(KgameWorld::closeNpcDialogPadCallback));

	if (sDialogLayer)
	{
		m_NpcDialogPadIsOpen = true;
		this->addChild(sDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_NPCDIALOG);
	}
}

void  KgameWorld::closeNpcDialogPadCallback(CCNode* pNode)
{
	m_NpcDialogPadIsOpen = false;
}


void KgameWorld::upItemDataUi(KUiObjAtRegion* pItem, KUiObjAtRegion* pdescItem, int nPlace)
{
	if (!pItem) return;

	//KuiItem_New *ItemPad = NULL;
	//ItemPad = (KuiItem_New *)this->getChildByTag(OBJ_NODE_ITEM);
	/*if (ItemPad)
	{
	ItemPad->UpdateItemOrDer(pItem);
	}*/

	CCLayer* ItemPad = NULL;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		ItemPad = (KuiItem*)this->getChildByTag(OBJ_NODE_ITEM);
		if (ItemPad)
			((KuiItem*)ItemPad)->UpdateItemOrDer(pItem->Obj.uId, pItem->Obj.uGenre, Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pItem->Obj.uId));
		break;
	default:
		ItemPad = (KuiItem_New*)this->getChildByTag(OBJ_NODE_ITEM);
		if (ItemPad)
			((KuiItem_New*)ItemPad)->UpdateItemOrDer(pItem);
		break;
	}


	//只更新颜色
	if (!pdescItem) return;

	switch (nPlace)
	{
	case pos_dazao:
	{
		if (m_comItemPadIsOpen)
		{//打造
			KuiCompoundItem* sCurPad = NULL;
			sCurPad = (KuiCompoundItem*)this->getChildByTag(OBJ_NODE_COM);
			if (sCurPad)
				sCurPad->UpdateCurComItem(pdescItem, true);
		}
		else if (m_gamgItemPadIsOpen)
		{//纹钢
			KuiWenGamgItem* sCurPad = NULL;
			sCurPad = (KuiWenGamgItem*)this->getChildByTag(OBJ_NODE_GANG);
			if (sCurPad)
				sCurPad->UpdateCurComItem(pdescItem, true);
		}

	}
	break;
	case pos_give:
	{
		KuiGive_New* sGivePad = NULL;
		if (m_givePadIsOpen)
			sGivePad = (KuiGive_New*)this->getChildByTag(OBJ_NODE_GIVE);
		if (sGivePad)
			sGivePad->UpdateGiveItem(pdescItem, true);
	}
	break;
	default:
		break;
	}
}
//?????????仯
void  KgameWorld::UpdateItem(KUiObjAtRegion* pItem, int bAdd)
{
	/*KuiItem *ItemPad = NULL;
	ItemPad = (KuiItem *)this->getChildByTag(OBJ_NODE_ITEM);
	if (ItemPad)
		ItemPad->UpdateItem(pItem, bAdd);*/

		/*KuiItem_New *ItemPad_n = NULL;
		ItemPad_n = (KuiItem_New *)this->getChildByTag(OBJ_NODE_ITEM);
		if (ItemPad_n)
			ItemPad_n->UpdateItem(pItem, bAdd);*/

	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
	{
		KuiItem* ItemPad = NULL;
		ItemPad = (KuiItem*)this->getChildByTag(OBJ_NODE_ITEM);
		if (ItemPad)
			ItemPad->UpdateItem(pItem, bAdd);
	}
	break;
	default:
	{
		KuiItem_New* ItemPad_n = NULL;
		ItemPad_n = (KuiItem_New*)this->getChildByTag(OBJ_NODE_ITEM);
		if (ItemPad_n)
			ItemPad_n->UpdateItem(pItem, bAdd);
	}
	break;
	}



	KuiSellItem* sItemPad = NULL;
	// if (m_playerSellPadIsOpen)
	sItemPad = (KuiSellItem*)this->getChildByTag(OBJ_NODE_ITEM_SELL);
	if (sItemPad)
		sItemPad->UpdateItem(pItem, bAdd);

	//KuiGive_New *sGivePad=NULL;
	////if (m_givePadIsOpen)
	//sGivePad  = (KuiGive_New *)this->getChildByTag(OBJ_NODE_GIVE);
	//if (sGivePad)
	//	sGivePad->UpdateItem(pItem,bAdd);

	KuiPlayerTrade* stradePad = NULL;
	stradePad = (KuiPlayerTrade*)this->getChildByTag(OBJ_NODE_TRADE);
	if (stradePad)
		stradePad->UpdateItem(pItem, bAdd);


	//KuiCompoundItem *scomPad=NULL;
	////if (m_givePadIsOpen)
	//scomPad  = (KuiCompoundItem *)this->getChildByTag(OBJ_NODE_COM);
	//if (scomPad)
	//	scomPad->UpdateItem(pItem,bAdd);

}

void  KgameWorld::UpdateItemEx(KUiObjAtRegion* pItem, int bAdd)
{
	Node* ItemPad = NULL;

	ItemPad =/* (KuiItemEx *)*/this->getChildByTag(OBJ_NODE_ITEMBOX_EX);

	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		if (ItemPad)
			((KuiItemEx_old*)ItemPad)->UpdateItem(pItem, bAdd);
		break;
	default:
		if (ItemPad)
			((KuiItemEx*)ItemPad)->UpdateItem(pItem, bAdd);
		break;
	}

}

void  KgameWorld::UpdateExBox(KUiObjAtRegion* pItem, int bAdd, int exBoxIndex)
{
	Node* ItemPad = NULL;
	ItemPad = /*(KuistoreBox *)*/this->getChildByTag(OBJ_NODE_STORE);
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		if (ItemPad)
			((KuistoreBox_old*)ItemPad)->UpdateExItem(pItem, bAdd, exBoxIndex);
		break;
	default:
		if (ItemPad)
			((KuistoreBox*)ItemPad)->UpdateExItem(pItem, bAdd, exBoxIndex);
		break;
	}

}
void  KgameWorld::UpdateStoreBox(KUiObjAtRegion* pItem, int bAdd)
{
	Node* ItemPad = NULL;
	ItemPad =/* (KuistoreBox *)*/this->getChildByTag(OBJ_NODE_STORE);

	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		if (ItemPad)
			((KuistoreBox_old*)ItemPad)->UpdateItem(pItem, bAdd);
		break;
	default:
		if (ItemPad)
			((KuistoreBox*)ItemPad)->UpdateItem(pItem, bAdd);
		break;
	}

	//if (ItemPad)
	//	ItemPad->UpdateItem(pItem, bAdd);
}

void  KgameWorld::openstringBox(const char* pszTitle, int nMinLen, int nMaxLen, const char* pszCallback, const char* pszError, int bNum)
{
	if (m_getstringPadIsOpen)
		this->removeChildByTag(OBJ_NODE_STRINGBOX, true);
	char strTitle[128];
	t_sprintf(strTitle, "%s", pszTitle);
	CCLayer* getStringDialogLayer = KuigetStringInUI::create(strTitle, nMinLen, nMaxLen, pszCallback, pszError, bNum, this, callfuncN_selector(KgameWorld::getStringPadCallback));
	this->addChild(getStringDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_STRINGBOX);
	m_getstringPadIsOpen = true;
}

void KgameWorld::getStringPadCallback(CCNode* pNode)
{
	m_getstringPadIsOpen = false;
}

void  KgameWorld::openNpcshop(int nshopidx)
{
	if (m_NpcDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
		m_NpcDialogPadIsOpen = false;
	}

	if (m_talkDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
		m_talkDialogPadIsOpen = false;
	}

	if (m_npcshopPadIsOpen)
		this->removeChildByTag(OBJ_NODE_NPCSHOP, true);

	if (m_itemsPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_ITEM, true);
		m_itemsPadIsOpen = false;
	}

	nOpenUiState = BTN_ITME_SHOP;
	CCLayer* snpcshopDialogLayer = KuiShop::create(nshopidx, this, callfuncN_selector(KgameWorld::NpcshopPadCallback));
	this->addChild(snpcshopDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_NPCSHOP);
	m_npcshopPadIsOpen = true;

	//CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
	//((KuiItem_New*)sItemsLayer)->setTouchModel(false);

	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemsLayer = KuiItem::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem*)sItemsLayer)->setTouchModel(false);
		break;
	default:
		sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		break;
	}

	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}

void  KgameWorld::ClosePlayerShop()
{
	if (m_tanweoPadIsOpen)
		this->removeChildByTag(OBJ_NODE_PLAYERSHOP, true);
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM_END, 0, 0);
}

//?????????????
void  KgameWorld::OpenFlyNewsDialog_a(KNewsMessage* pMsg, SYSTEMTIME* pTime)
{
	if (!pMsg) return;

	if (!sFlyMsgLayer_a)
	{
        //t_sprintf(pMsg->sMsg, translate(pMsg->sMsg).c_str());
        CCLOG("pMsg 13277: %s", pMsg->sMsg);
		sFlyMsgLayer_a = KuiFlyDialog::create(pMsg, this, callfuncN_selector(KgameWorld::closeflyMsgPadCallback_a), 1);
		//((KuiFlyDialog*)sFlyMsgLayer_a)->setRegisterWithTouchDispatcher(128);
		this->addChild(sFlyMsgLayer_a, ORDER_UI_DIALOD, OBJ_NODE_FLYMSG_A);
		return;
	}
	//#ifdef WIN32
	//	 t_sprintf(pMsg->sMsg, UTEXT(pMsg->sMsg,1).c_str());
	//	 t_sprintf(pMsg->sMsg,pMsg->sMsg);
	//#else
	//	 t_sprintf(pMsg->sMsg,pMsg->sMsg);
	//#endif
	//t_sprintf(pMsg->sMsg, translate(pMsg->sMsg).c_str());
    CCLOG("translate(pMsg->sMsg).c_str(): %s", pMsg->sMsg);
	((KuiFlyDialog*)sFlyMsgLayer_a)->AddMessage(pMsg, 0, 0, 1);
}

//?????????????
void  KgameWorld::OpenFlyNewsDialog_b(KNewsMessage* pMsg, SYSTEMTIME* pTime)
{
	if (!pMsg) return;

	if (!sFlyMsgLayer_b)
	{
		sFlyMsgLayer_b = KuiFlyDialog::create(pMsg, this, callfuncN_selector(KgameWorld::closeflyMsgPadCallback_b), 2);
		//((KuiFlyDialog*)sFlyMsgLayer_b)->setRegisterWithTouchDispatcher(128);
		this->addChild(sFlyMsgLayer_b, ORDER_UI_DIALOD, OBJ_NODE_FLYMSG_B);
		return;
	}

	//#ifdef WIN32
	//	// t_sprintf(pMsg->sMsg, UTEXT(pMsg->sMsg,1).c_str());
	//	t_sprintf(pMsg->sMsg,pMsg->sMsg);
	//#else
	//	t_sprintf(pMsg->sMsg,pMsg->sMsg);
	//#endif
	t_sprintf(pMsg->sMsg, translate(pMsg->sMsg).c_str());
	((KuiFlyDialog*)sFlyMsgLayer_b)->AddMessage(pMsg, 0, 0, 2);
}

void  KgameWorld::closeflyMsgPadCallback_a(CCNode* pNode)
{
	sFlyMsgLayer_a = NULL;
}

void  KgameWorld::closeflyMsgPadCallback_b(CCNode* pNode)
{
	sFlyMsgLayer_b = NULL;
}

void KgameWorld::OpenSelNpcDialog(int nTargetIndex, int nRelation)
{
	if (nTargetIndex <= 0 || nTargetIndex >= MAX_NPC) return;
	closeDialog();
	CCLayer* sTongLayer = KuiPlayerSelFun::create(Npc[nTargetIndex].Name, nTargetIndex, nRelation, this, callfuncN_selector(KgameWorld::closeNpcselPadCallback));

	m_npcSelPadIsOpen = true;
	this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_NPC_SEL);
	//setDialogEnble(false);//vo hieu hoa nut bam
}

void  KgameWorld::closeNpcselPadCallback(CCNode* pNode)
{
	m_npcSelPadIsOpen = false;
	setDialogEnble(true);
}

void  KgameWorld::OpenWenItemDialog()
{
	closeDialog();

	nOpenUiState = BTN_ITME_WEN;

	CCLayer* sTongLayer = KuiWenGamgItem::create(this, callfuncN_selector(KgameWorld::closeGangdPadCallback));
	m_gamgItemPadIsOpen = true;
	this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_GANG);
	setDialogEnble(false);

	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemsLayer = KuiItem::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem*)sItemsLayer)->setTouchModel(false);
		break;
	default:
		sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		break;
	}

	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}

void  KgameWorld::closeGangdPadCallback(CCNode* pNode)
{
	m_gamgItemPadIsOpen = false;
	setDialogEnble(true);
}


bool KgameWorld::getPadCondition(int nIndex)
{

	if (m_comItemPadIsOpen)
	{
		KuiCompoundItem* sCurPad = NULL;
		sCurPad = (KuiCompoundItem*)this->getChildByTag(OBJ_NODE_COM);
		if (sCurPad)
			return sCurPad->getPadCondition(nIndex);
	}
	else if (m_gamgItemPadIsOpen)
	{
		KuiWenGamgItem* sCurPad = NULL;
		sCurPad = (KuiWenGamgItem*)this->getChildByTag(OBJ_NODE_GANG);
		if (sCurPad)
			return sCurPad->getPadCondition(nIndex);
	}

	return false;
}
//?????????
void  KgameWorld::OpenComItemDialog()
{
	closeDialog();

	nOpenUiState = BTN_ITME_COM;

	CCLayer* sTongLayer = KuiCompoundItem::create(this, callfuncN_selector(KgameWorld::closeComPadCallback));
	//((KuiCompoundItem*)sTongLayer)->setRegisterWithTouchDispatcher(128);
	m_comItemPadIsOpen = true;
	this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_COM);
	setDialogEnble(false);

	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemsLayer = KuiItem::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem*)sItemsLayer)->setTouchModel(false);
		break;
	default:
		sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		break;
	}


	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);

}

void  KgameWorld::closeComPadCallback(CCNode* pNode)
{
	nOpenUiState = BTN_ITME_NONE;
	m_comItemPadIsOpen = false;
	setDialogEnble(true);
}

void  KgameWorld::OpenCreatTongSheet()
{
	closeDialog();

	CCLayer* sTongLayer = KuiTongCreateSheet::create("", this, callfuncN_selector(KgameWorld::closeTongSheetPadCallback));
	m_tongCreatPadIsOpen = true;
	this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_TONG_CREAT);
}

void KgameWorld::closeTongSheetPadCallback(CCNode* pNode)
{
	m_tongCreatPadIsOpen = false;
}

//????????????
void  KgameWorld::OpenItenLinkDialog(KUiLianItem* pDest)
{
	if (!pDest) return;

	if (m_itemLinkPadIsOpen) this->removeChildByTag(OBJ_NODE_ITEMLINK, true);
	//ccMessageBox_new("itemLink open",UTEXT(pDest->Name,1).c_str());
	KUiItemdObject nItemData;
	//nItemData.
	nItemData.nGenkind = -1;
	nItemData.uId = pDest->nIndex;//ItemSet.SearchID(pDest->uId);  //?????????
	nItemData.DataH = pDest->h;
	nItemData.DataW = pDest->w;
	//sfunLayer
	CCLayer* sDescLayer = KuiItemdesc::create(nItemData, this, callfuncN_selector(KgameWorld::closeLinkPadCallback), ITEM_DESC_TPEY_LINK);
	m_itemLinkPadIsOpen = true;
	this->addChild(sDescLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEMLINK);
}

void  KgameWorld::closeLinkPadCallback(CCNode* pNode)
{
	m_itemLinkPadIsOpen = false;
}
//?????????
void  KgameWorld::OpenPlayerTradeDialog(KUiPlayerItem* pDest)
{
	if (m_tradePadIsOpen) this->removeChildByTag(OBJ_NODE_TRADE, true);

	if (m_playerfunPadIsOpen && sfunLayer)
	{
		((Kuiplayerfun*)sfunLayer)->_removeDelegate(false);
		sfunLayer->setVisible(false);
		/*else
		{
		((Kuiplayerfun *)sfunLayer)->_removeDelegate(true);
		sfunLayer->setVisible(true);
		}*/
	}
	closeDialog();
	CCLayer* tradeLayer = KuiPlayerTrade::create(pDest, this, callfuncN_selector(KgameWorld::closetradePadCallback));
	this->addChild(tradeLayer, ORDER_UI_DIALOD, OBJ_NODE_TRADE);
	m_tradePadIsOpen = true;
	setDialogEnble(false);
}

void  KgameWorld::UpdateTradeOperData()
{
	if (m_tradePadIsOpen)
	{
		KuiPlayerTrade* nTempPad = (KuiPlayerTrade*)this->getChildByTag(OBJ_NODE_TRADE);
		if (nTempPad)
			nTempPad->UpdateTradeOperData();
	}
}
void  KgameWorld::UpdateTradeEnd()	//???????
{
	KuiPlayerTrade* nCurTrade = (KuiPlayerTrade*)this->getChildByTag(OBJ_NODE_TRADE);

	if (nCurTrade)
	{
		m_tradePadIsOpen = false;
		nCurTrade->__ClosePad();
	}
}
//?????????
void  KgameWorld::OnTarChangedItem(KUiObjAtRegion* pObj, int bAdd)
{
	//if (m_tradePadIsOpen)
	//{
	KuiPlayerTrade* nTempPad = (KuiPlayerTrade*)this->getChildByTag(OBJ_NODE_TRADE);
	if (nTempPad)
		nTempPad->UpdateTarGiveItem(pObj, bAdd);
	//}
}
//??????????
void  KgameWorld::OnSelfChangedItem(KUiObjAtRegion* pObj, int bAdd)
{
	if (m_tradePadIsOpen)
	{
		KuiPlayerTrade* nTempPad = (KuiPlayerTrade*)this->getChildByTag(OBJ_NODE_TRADE);
		if (nTempPad)
			nTempPad->UpdateGiveItem(pObj, bAdd);
	}
}
//????????
void  KgameWorld::OpenPlayerShopDialog(KUiPlayerItem* pDest)
{
    CCLOG("KgameWorld OpenPlayerShopDialog 13537");
	if (m_NpcDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
		m_NpcDialogPadIsOpen = false;
	}

	if (m_talkDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
		m_talkDialogPadIsOpen = false;
	}
	if (m_npcshopPadIsOpen)
		this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
	if (m_tanweoPadIsOpen)
		this->removeChildByTag(OBJ_NODE_PLAYERSHOP, true);

	if (!pDest) return;

	CCLayer* playershopDialogLayer = KuiPlayerShop::create(pDest, this, callfuncN_selector(KgameWorld::playershopPadCallback));
	this->addChild(playershopDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_PLAYERSHOP);
	m_tanweoPadIsOpen = true;
}

void  KgameWorld::playershopPadCallback(CCNode* pNode)
{
	setPaintDinhGia(false);
	m_tanweoPadIsOpen = false;
}

//???°?????
void  KgameWorld::UpPlayerShopData()
{
	KuiPlayerShop* ItemPad = NULL;
	if (m_tanweoPadIsOpen)
		ItemPad = (KuiPlayerShop*)this->getChildByTag(OBJ_NODE_PLAYERSHOP);
	if (ItemPad)
		ItemPad->UpdateItem();
}

void  KgameWorld::OpenViewStateDialog(KUiPlayerItem* pDest)
{
	if (!pDest) return;
	if (m_NpcDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
		m_NpcDialogPadIsOpen = false;
	}

	if (m_talkDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
		m_talkDialogPadIsOpen = false;
	}

	if (m_npcshopPadIsOpen)
		this->removeChildByTag(OBJ_NODE_NPCSHOP, true);

	if (m_viewPadIsOpen)
		this->removeChildByTag(OBJ_NODE_VIEW, true);

	CCLayer* viewDialogLayer = KuiViewRoleState::create(pDest, this, callfuncN_selector(KgameWorld::closeViewPadCallback));
	this->addChild(viewDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_VIEW);
	m_viewPadIsOpen = true;
}

void  KgameWorld::closeViewPadCallback(CCNode* pNode)
{
	m_viewPadIsOpen = false;
}
//????????????
void  KgameWorld::qiangItemCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	char str[128] = { 0 };

	if (nOpenUiState == BTN_ITME_SHOP) return;

	if (!g_pCoreShell) return;

	if (g_pCoreShell->GetAutoplayid())
	{
		t_sprintf(str, "%s", (translate(strCoreInfo["UPGRADE_INVALIDE_AUTO_ON"].c_str())).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		//this->addChild(KuiWarnInfo::ccMessageBox_new("挂机中,禁止强化!"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	if (g_pCoreShell->GetSkillLiveTime(1705) > 0)
	{
		t_sprintf(str, "%s", (translate(strCoreInfo["UPGRADE_INVALIDE_AUTO_EXP"].c_str())).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		//this->addChild(KuiWarnInfo::ccMessageBox_new("自动经验中,禁止强化!"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	if (g_pCoreShell->GetSkillLiveTime(1706) > 0)
	{
		t_sprintf(str, "%s", (translate(strCoreInfo["UPGRADE_INVALIDE_AUTO_WARM"].c_str())).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);

		//this->addChild(KuiWarnInfo::ccMessageBox_new("烤火中,禁止强化!"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);

		//#ifdef WIN32
		//		ccMessageBox_new("??????,??????!","???");
		//#else
		//		ccMessageBox_new(UTEXT("??????,??????!",1).c_str(),UTEXT("???",1).c_str());
		//#endif
		return;
	}
	if (m_givePadIsOpen)
		this->removeChildByTag(OBJ_NODE_GIVE, true);

	if (m_itemsPadIsOpen)
	{
		m_itemsPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_ITEM, true);
	}
	//???????????????Э??f
	g_pCoreShell->__opensysui(2, 1);
	/*CCLayer * giveLayer = Kuigive::create("?????????","???:??????????????????????????!???????:??????????,?????!",1,"sysqianghua","sysError",this,callfuncN_selector(KgameWorld::closegivePadCallback));
	m_givePadIsOpen = true;
	this->addChild(giveLayer,ORDER_UI_DIALOD,OBJ_NODE_GIVE);*/
}


void  KgameWorld::openGive(char* pszTitle, char* pszInitString, int nNum, char* pszCallback, char* pszError)
{
	if (m_givePadIsOpen)
		this->removeChildByTag(OBJ_NODE_GIVE, true);

	if (m_itemsPadIsOpen)
	{
		m_itemsPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_ITEM, true);
	}

	nOpenUiState = BTN_ITME_GIVE;

	CCLayer* giveLayer = KuiGive_New::create(pszTitle, pszInitString, nNum, pszCallback, pszError, this, callfuncN_selector(KgameWorld::closegivePadCallback));
	m_givePadIsOpen = true;
	this->addChild(giveLayer, ORDER_UI_DIALOD, OBJ_NODE_GIVE);

	/*CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
	((KuiItem_New*)sItemsLayer)->setTouchModel(false);*/
	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemsLayer = KuiItem::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem*)sItemsLayer)->setTouchModel(false);
		break;
	default:
		sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		break;
	}



	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);

}

void  KgameWorld::openlaotou(unsigned long uparam)//add by tuanln tang them 6 loai phan thuong da tau
{
    DATAU_BOX * pBox = (DATAU_BOX*)uparam;
    int param1 = pBox->m_nAWIndex[0];
    int param2 = pBox->m_nAWIndex[1];
    int param3 = pBox->m_nAWIndex[2];

	if (m_laotouPadIsOpen)
		this->removeChildByTag(OBJ_NODE_LAOTOU, true);

	CCLayer* slaotouLayer = Kuilaotou::create(pBox->sz_TitleAww,param1,param2,param3,this, callfuncN_selector(KgameWorld::closeLaoPadCallback));
	m_laotouPadIsOpen = true;
	this->addChild(slaotouLayer, ORDER_UI_DIALOD, OBJ_NODE_LAOTOU);
}
//????????
void  KgameWorld::openProgressbar(KUiJinDuTiaoInfo* pJinDu)
{
	if (m_ProgressPadIsOpen)
		this->removeChildByTag(OBJ_NODE_PROGRESS, true);

	if (!pJinDu)
	{
		if (m_ProgressPadIsOpen)
			this->removeChildByTag(OBJ_NODE_PROGRESS, true);

		m_ProgressPadIsOpen = false;
		return;
	}

	CCLayer* progressDialogLayer = KuiProgressbar::create(pJinDu, this, callfuncN_selector(KgameWorld::progressPadCallback));
	this->addChild(progressDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_PROGRESS);
	m_ProgressPadIsOpen = true;
}

void  KgameWorld::progressPadCallback(CCNode* pNode)
{
	m_ProgressPadIsOpen = false;
}
void  KgameWorld::NpcshopPadCallback(CCNode* pNode)
{
	m_npcshopPadIsOpen = false;
	//???????????
	setchatDelegate(true);
	nOpenUiState = BTN_ITME_NONE;
}

void  KgameWorld::openStorebox()
{
	if (m_NpcDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
		m_NpcDialogPadIsOpen = false;
	}
	if (m_talkDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
		m_talkDialogPadIsOpen = false;
	}
	if (m_storeboxPadIsOpen)
		this->removeChildByTag(OBJ_NODE_STORE, true);

	if (m_itemsPadIsOpen)
		this->removeChildByTag(OBJ_NODE_ITEM, true);

	nOpenUiState = BTN_ITME_SAVE;

	CCLayer* sstoreDialogLayer;// = KuistoreBox::create("", this, callfuncN_selector(KgameWorld::closestorePadCallback));
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sstoreDialogLayer = KuistoreBox_old::create("", this, callfuncN_selector(KgameWorld::closestorePadCallback));
		break;
	default:
		sstoreDialogLayer = KuistoreBox::create("", this, callfuncN_selector(KgameWorld::closestorePadCallback));
		break;
	}

	this->addChild(sstoreDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_STORE);
	m_storeboxPadIsOpen = true;

	/*CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
	((KuiItem_New*)sItemsLayer)->setTouchModel(false);*/

	CCLayer* sItemsLayer;
	switch (_ui_store_model)
	{
	case UI_STORE_TYPE_OLD:
		sItemsLayer = KuiItem::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem*)sItemsLayer)->setTouchModel(false);
		break;
	default:
		sItemsLayer = KuiItem_New::create(BTN_ITME_BAOFU, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
		((KuiItem_New*)sItemsLayer)->setTouchModel(false);
		break;
	}


	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}

void  KgameWorld::closestorePadCallback(CCNode* pNode)
{
	m_storeboxPadIsOpen = false;
	nOpenUiState = BTN_ITME_NONE;
}

void KgameWorld::UpdateSkill(KUiSkillData* pSkill, int nIndex)
{
	if (m_skilPadIsOpen)
	{//???????????????
		Kuiskill* Upskill = (Kuiskill*)this->getChildByTag(OBJ_NODE_SKILL);
		if (Upskill)
			Upskill->UpdateSkill(pSkill, nIndex);
	}
}

void  KgameWorld::FreeAllSprite()
{
	if (g_GameWorld)
	{//????????????????????
		CCNode* nRegNode = NULL;
		nRegNode = g_GameWorld->ParentNode_map;
		if (nRegNode)
			nRegNode->removeAllChildren();
		//nRegNode->setVisible(false);

		/*nRegNode = g_GameWorld->ParentNode_Bigmap;

		if (nRegNode)
		nRegNode->removeAllChildren();
		*/
		//nRegNode = g_GameWorld->ParentNode_npc;
		//if (nRegNode)
		//	nRegNode->removeAllChildren();

		nRegNode = g_GameWorld->ParentNode_obj;
		if (nRegNode)
			nRegNode->removeAllChildren();

		//nRegNode = g_GameWorld->ParentNode_miss;
		//if (nRegNode)
		//	nRegNode->removeAllChildren();

		nRegNode = g_GameWorld->ParentNode_npcother;
		if (nRegNode)
			nRegNode->removeAllChildren();

		nRegNode = g_GameWorld->ParentNode_npcblood;
		if (nRegNode)
			nRegNode->removeAllChildren();

	}
}

void  KgameWorld::removeMenuByIdx(int nNpcIndex, int nStateIdx)
{
	if (!ParentNode_npc || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;
	char nTempKey[64];
	t_sprintf(nTempKey, "npc_%d", nNpcIndex);
	std::string _npcKey = nTempKey;
	CCNode* PartNode = (CCNode*)ParentNode_npc->getChildByTagKey(_npcKey);
	if (PartNode)
	{
		char nKey[32];
		t_sprintf(nKey, "state_%d_menu", nStateIdx);
		std::string nstateKey = nKey;
		PartNode->removeChildByTagKey(nstateKey, true);
	}
}

void  KgameWorld::removespriteByIdx(int nNpcIndex, int nStateIdx, bool isAll)
{
	if (!ParentNode_npc || nNpcIndex <= 0 || nNpcIndex >= MAX_NPC)
		return;
	char nTempKey[64];
	t_sprintf(nTempKey, "npc_%d", nNpcIndex);
	std::string _npcKey = nTempKey;
	CCNode* PartNode = (CCNode*)ParentNode_npc->getChildByTagKey(_npcKey);
	if (PartNode)
	{
		//CCNode *nStateSpr = (CCNode *)PartNode->getChildByTag(UI_EQ_PART_NPC_STATE);
		//if (!isAll && nStateSpr)
		char nKey[32];
		t_sprintf(nKey, "state_%d", nStateIdx);
		std::string nstateKey = nKey;
		PartNode->removeChildByTagKey(nstateKey, true);
	}
}
//??????????
void  KgameWorld::UpdateDataTeam(KUiPlayerTeam* pInfo)
{
	if (m_teamPadIsOpen)
	{
		KuiTeam* nTempPtr = (KuiTeam*)this->getChildByTag(OBJ_NODE_TEAM);
		if (nTempPtr)
			nTempPtr->UpdateData(pInfo);
	}
}


void  KgameWorld::UpDataToTeamInfo(KUiPlayerTeam* pInfo)
{
	if (!pInfo)
	{//???
	 /*if (teamInfo)
	 teamInfo->closePopLayer(NULL);*/
		if (teamInfo)
		{
			this->removeChild(teamInfo, true);
			teamInfo = NULL;
		}
		return;
	}

	if (teamInfo)
		((KuiTeamInfo*)teamInfo)->UpdateData(pInfo);
	else
	{
		teamInfo = KuiTeamInfo::create_();

		//		((KuiTeamInfo*)teamInfo)->setRegisterWithTouchDispatcher(128);

		this->addChild(teamInfo, ORDER_UI_DIALOD, OBJ_NODE_COUNT);

		if (teamInfo)
			((KuiTeamInfo*)teamInfo)->UpdateData(pInfo);
	}
}


void KgameWorld::UpdateComItem(KUiObjAtRegion* pItem, int bAdd, int nBoxKind)
{
	/* KuiCompoundItem *scomPad=NULL;
	if (m_comItemPadIsOpen)
	scomPad  = (KuiCompoundItem *)this->getChildByTag(OBJ_NODE_COM);
	if (scomPad)
	scomPad->UpdateCurComItem(pItem,bAdd,nBoxKind);*/
}

void KgameWorld::UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd)
{
	KuiGive_New* sGivePad = NULL;
	if (m_givePadIsOpen)
		sGivePad = (KuiGive_New*)this->getChildByTag(OBJ_NODE_GIVE);
	if (sGivePad)
		sGivePad->UpdateGiveItem(pItem, bAdd);
}

void  KgameWorld::closetasktracePadCallback(CCNode* pNode)
{

}

void  KgameWorld::closeImmediaPadCallback(CCNode* pNode)
{
	_ItemImmediaBoxLayer = NULL;
}

//?????????????
void  KgameWorld::UpdateImmediaItem(int nIndex, unsigned int uGenre, unsigned int uId)
{
	if (!_ItemImmediaBoxLayer)
	{
		_ItemImmediaBoxLayer = KuiItemImmediaBox::create(this, callfuncN_selector(KgameWorld::closeImmediaPadCallback));
		//_ItemImmediaBoxLayer =(KuiItemImmediaBox *)sImmeDiaLayer;
		//	_ItemImmediaBoxLayer->setRegisterWithTouchDispatcher(128);
		this->addChild(_ItemImmediaBoxLayer, ORDER_UI_DIALOD, OBJ_NODE_IMMEDIA);
	}
	else
		_ItemImmediaBoxLayer->UpdateImmediaItem(nIndex, uGenre, uId);

}


bool KgameWorld::CheckImmediacyBox(int nGenre, int DetailType, int Part)
{
	if (_ItemImmediaBoxLayer)
		return _ItemImmediaBoxLayer->CheckImmediacyBox(nGenre, DetailType, Part);
	else
		return false;
}

void KgameWorld::setUpChatChannel()
{
	IsChangeTong = CHAT_SYNSERVER_TIME;
}

void KgameWorld::setIsPaint(bool ver)
{
	g_ScenePlace.setIsPaint(ver);
}

void KgameWorld::closewarnPadCallback(CCNode* pNode)
{
	m_warnPadIsOpen = false;
}

void KgameWorld::KickOutGame()
{
	if (m_warnPadIsOpen)
	{
		m_warnPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_WARNING, true);
	}

	char str[128] = { 0 };
	t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_KICK_OUT"].c_str()).c_str());
	CCLayer* sEscLayer = KuiWarnInfo::create(str, this, callfuncN_selector(KgameWorld::closewarnPadCallback), 0);
	m_warnPadIsOpen = true;
	this->addChild(sEscLayer, ORDER_UI_DIALOD, OBJ_NODE_WARNING);

	return;
}

void KgameWorld::setAttackSprVisible(bool ver)
{
	if (attackSpr_dir)
		attackSpr_dir->setVisible(ver);
}

void KgameWorld::setAttackSprPosition(CCPoint nPos)
{
	if (attackSpr_dir)
		attackSpr_dir->setPosition(nPos);
}

void KgameWorld::getAttackSprPosition(CCPoint& nPos)
{
    if (attackSpr_dir)
        nPos = attackSpr_dir->getPosition();
}

void KgameWorld::getAttackSprContentSize(Size& size)
{
    if (attackSpr_dir)
        size = attackSpr_dir->getContentSize();
}

float KgameWorld::getAttackSprScale()
{
    return attackSpr_dir ? attackSpr_dir->getScale() : 0.25f;
}

Vec2 KgameWorld::getAttackSprAnchorPoint()
{
    return attackSpr_dir ? attackSpr_dir->getAnchorPoint() : Vec2(0.5f, 0.5f);
}


void KgameWorld::getRoleDirPosition(CCPoint& nPos)
{
    if (role_dir)
        nPos = role_dir->getPosition();
}

void KgameWorld::setRoleDirPosition(CCPoint nPos)
{
	if (role_dir)
		role_dir->setPosition(nPos);
}

void KgameWorld::setRoleDirVisible(bool ver)
{
	if (role_dir)
		role_dir->setVisible(ver);
}

void KgameWorld::setRoleDirRotation(CCPoint moveEndPoint)
{
    if (!role_dir)
        return;

    // Lấy kích thước màn hình và tính toán trung tâm màn hình
    CCSize screenSize = CCDirector::sharedDirector()->getWinSize();
    CCPoint screenCenter = ccp(screenSize.width / 2, screenSize.height / 2);

    // Tính vector từ trung tâm màn hình đến điểm di chuyển
    CCPoint dir = ccpSub(moveEndPoint, screenCenter);

    if (dir.x == 0 && dir.y == 0)
        return;

    // Tính toán góc quay
    float angle = CC_RADIANS_TO_DEGREES(atan2f(dir.y, dir.x));

    // Xoay sprite với góc đã tính và thử điều chỉnh thêm 90 độ nếu cần
    role_dir->setRotation(-angle);  // Điều chỉnh nếu cần thêm +90 hoặc -90

	//CCLOG("KgameWorld::setRoleDirRotation Angle: %f ", angle);
}

void KgameWorld::setDialogEnble(bool ver)
{
	if (sortskillMenu)
		sortskillMenu->setEnabled(ver);
	if (pTopControlMenu)
		pTopControlMenu->setEnabled(ver);
	if (pcontrolMenu)
		pcontrolMenu->setEnabled(ver);
	if (pminMapMenu)
		pminMapMenu->setEnabled(ver);
	if (pFixedMenu)
		pFixedMenu->setEnabled(ver);

}

void KgameWorld::closeDialog(bool isclear)
{
    CCLOG("closeDialog KgameWorld.cpp 14049");
	if (m_comItemPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_COM, true);
		m_comItemPadIsOpen = false;
	}

	if (m_gamgItemPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_GANG, true);
		m_gamgItemPadIsOpen = false;
	}

	if (m_laotouPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_LAOTOU, true);
		m_laotouPadIsOpen = false;
	}

	if (m_givePadIsOpen)
	{
		m_givePadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_GIVE, true);
	}

	if (m_itemsPadIsOpen)
	{
		m_itemsPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_ITEM, true);
	}

	if (m_tongCreatPadIsOpen)
	{
		m_tongCreatPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_TONG_CREAT, true);
	}

	//if (m_npcSelPadIsOpen)
	//{
	//	m_npcSelPadIsOpen = false;
	//	this->removeChildByTag(OBJ_NODE_NPC_SEL, true);
	//}

	if (m_duanPadIsOpen)
	{
		m_duanPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_DUANZHAO, true);
	}

	if (m_RoleStatePadIsOpen)
	{
		m_RoleStatePadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_STATE, true);
	}

	if (m_skilPadIsOpen)
	{
		m_skilPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_SKILL, true);
	}

	if (m_itemExPadIsOpen)
	{
		m_itemExPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_ITEMBOX_EX, true);
	}
	if (m_storeboxPadIsOpen)
	{
		m_storeboxPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_STORE, true);
	}

	if (m_NpcDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
		m_NpcDialogPadIsOpen = false;
	}

	if (m_talkDialogPadIsOpen)
	{
		this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
		m_talkDialogPadIsOpen = false;
	}

	if (m_npcshopPadIsOpen)
	{
		m_npcshopPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
	}

	if (m_tanweoPadIsOpen)
	{
		m_tanweoPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_PLAYERSHOP, true);
	}

	if (m_tradePadIsOpen)
	{
		m_tradePadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_TRADE, true);
	}

	if (m_viewPadIsOpen)
	{
		m_viewPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_VIEW, true);
	}

	if (isclear)
	{
		if (teamInfo)
		{
			this->removeChild(teamInfo, true);
			teamInfo = NULL;
		}

		if (m_autoPadIsOpen)
		{
			m_autoPadIsOpen = false;
			this->removeChildByTag(OBJ_NODE_AUTOPLAY, true);
		}
	}

}


void KgameWorld::editBoxEditingDidBegin(cocos2d::ui::EditBox* editBox)
{
	//ccMessageBox_new("editBoxEditingDidBegin","111",true);
}

void KgameWorld::editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox)
{
	//ccMessageBox_new("editBoxEditingDidEnd","111",true);
}
//??????????
void KgameWorld::editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text)
{
	if (text.empty() || text.find_first_of("<") == std::string::npos)
		nlinkItemData.clear();
}

void KgameWorld::editBoxReturn(cocos2d::ui::EditBox* editBox)
{
	//ccMessageBox_new("editBoxReturn","111",true);
}


void KgameWorld::setInRect_temp(Texture2D* Texture, int _nFlipX, int _nFlipY, const Rect& rect, bool used, bool updata)
{
	/*????OpenGL?????????????????glEnable(GL_BLEND); ???ɡ?
	????OpenGL?????????????????glDisable(GL_BLEND); ???ɡ?*/
	if (!Texture) return;
	//glDisable(GL_BLEND);
	//glEnable(GL_BLEND);
	//Texture->setAliasTexParameters(); //设置不抗锯齿

#ifdef WIN32
	/* Enable vertex arrays. */
	glEnableClientState(GL_VERTEX_ARRAY);
	/* Enable texture arrays. */
	//glEnableClientState(GL_TEXTURE_COORD_ARRAY);
#endif

	float _maxT = Texture->getMaxT();
	float _maxS = Texture->getMaxS();
	GLuint _name = Texture->getName();

	GLfloat _top_1 = 0.0f, _right_1 = _maxT, _bottom_1 = _maxS, _left_1 = 0.0f;
	GLfloat _top_2 = _maxS, _right_2 = _maxT, _bottom_2 = 0.0f, _left_2 = 0.0f;

	if (_nFlipX)
	{
		_top_1 = 1.0 - _top_1;
		_bottom_1 = 1.0 - _bottom_1;
		_bottom_2 = 1.0 - _bottom_2;
		_top_2 = 1.0 - _top_2;
	}

	if (_nFlipY)
	{
		_right_1 = 1.0 - _right_1;
		_right_2 = 1.0 - _right_2;
		_left_1 = 1.0 - _left_1;
		_left_2 = 1.0 - _left_2;
	}
	//坐标 
	GLfloat    coordinates[] = {
		_top_1,    _right_1,
		_bottom_1,_right_2,
		_bottom_2 ,_left_1,
		_top_2,_left_2 };
	//顶点数据
	GLfloat    vertices[] = { rect.origin.x,        rect.origin.y,                            /*0.0f,*/
		rect.origin.x + rect.size.width,        rect.origin.y,                            /*0.0f,*/
		rect.origin.x,                            rect.origin.y + rect.size.height,        /*0.0f,*/
		rect.origin.x + rect.size.width,        rect.origin.y + rect.size.height,        /*0.0f*/ };

	GLubyte indices[] =
	{
		0,1,2,3
	};

	//GLubyte indices[] = {  // note that we start from 0!
	//	0, 1, 3,  // first Triangle
	//	1, 2, 3   // second Triangle
	//};

	//GLubyte indices[] =
	//{
	//	0,1,2,
	//	3,4,5
	//};
	//GL::VERTEX_ATTRIB_FLAG_POS_COLOR_TEX
	GL::enableVertexAttribs(GL::VERTEX_ATTRIB_FLAG_POSITION | GL::VERTEX_ATTRIB_FLAG_TEX_COORD);

	//if  (used)
	Texture->getGLProgram()->use();
	if (updata)
		Texture->getGLProgram()->setUniformsForBuiltins();
	GL::blendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	// 设置透明显示
	//glEnable(GL_ALPHA_TEST);
	//glAlphaFunc(GL_GREATER,0.8f);  //1为全部透明

	glBindTexture(GL_TEXTURE_2D, _name);
	glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_POSITION, 2, GL_FLOAT, GL_FALSE, 0, vertices);
	glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_TEX_COORD, 2, GL_FLOAT, GL_FALSE, 0, coordinates);

	//glEnable(GL_POLYGON_SMOOTH);
	//glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	glDrawElements(GL_TRIANGLE_STRIP, 4, GL_UNSIGNED_BYTE, indices);  //GL_UNSIGNED_BYTE，GL_UNSIGNED_SHORT或GL_UNSIGNED_INT， indices
	//glDisable(GL_POLYGON_SMOOTH);
}


BatchLable* BatchLable::GetInstance()
{
	static BatchLable* instance = NULL;
	if (NULL == instance) {
		if (instance = new (std::nothrow) BatchLable()) instance->retain();
	}
	return instance;
}

BatchLable* BatchLable::InitializeWithTTF(std::string font, int fontsize)
{
	TTFConfig ttfConfig;
	ttfConfig.fontFilePath = font;// "fonts/msyh.ttf"
	ttfConfig.fontSize = fontsize;
	ttfConfig.distanceFieldEnabled = true;
	ttfConfig.outlineSize = 0;
	ttfConfig.glyphs = GlyphCollection::DYNAMIC;
	ttfConfig.customGlyphs = nullptr;

	//	if (!this->initWithTTF(ttfConfig, G2U("剑侠归来剑侠归来剑侠归来剑侠归来").c_str(), TextHAlignment::CENTER, 0)) return NULL;
	if (!this->initWithTTF(ttfConfig, translate(strCoreInfo["G_TEXT_COME_BACK"].c_str()).c_str(), TextHAlignment::CENTER, 0)) return NULL;
	this->setAlignment(TextHAlignment::CENTER, TextVAlignment::CENTER);
	this->setTextColor(Color4B(255, 255, 255, 255));
	this->enableOutline(Color4B::BLACK, 1);
	this->autorelease();
	return this;
}

void BatchLable::ClearAllSubLable()
{
	for (auto&& batchNode : _batchNodes)
	{
		//batchNode->getTextureAtlas()->removeAllQuads();
		batchNode->removeAllChildrenWithCleanup(true);
	}
}

int BatchLable::DrawSubLable(int x, int y, ccColor3B fcolor, int bcolor, const std::string& str, int WDiv2, int HDiv2)
{

	std::u32string utf32String;
	if (StringUtils::UTF8ToUTF32(str, utf32String))
	{
		_utf32Text = utf32String;
		_lengthOfString = static_cast<int>(_utf32Text.length());
		_fontAtlas->prepareLetterDefinitions(_utf32Text);
		auto& textures = _fontAtlas->getTextures();
		if (textures.size() > _batchNodes.size())
		{
			for (auto index = _batchNodes.size(); index < textures.size(); ++index)
			{
				auto batchNode = SpriteBatchNode::createWithTexture(textures.at(index));
				if (batchNode)
				{
					_isOpacityModifyRGB = batchNode->getTexture()->hasPremultipliedAlpha();
					_blendFunc = batchNode->getBlendFunc();
					batchNode->setAnchorPoint(Vec2::ANCHOR_TOP_LEFT);
					batchNode->setPosition(Vec2::ZERO);
					_batchNodes.pushBack(batchNode);
				}
			}
		}
		//multilineTextWrapByWord();
        CCLOG("KgameWorld.cpp 14225: %s", str.c_str());
		multilineTextWrapByChar();
		int len = updateQuadsTest(x, y, fcolor, bcolor);
		_utf32Text.clear();
		_contentDirty = false;
		return len;
	}
	return 0;
}

bool BatchLable::updateQuads()
{
	return true;
}

int BatchLable::updateQuadsTest(int x, int y, Color3B fcolor, int bcolor)
{
	int ret = 0;

	_reusedLetter->setAtlasIndex(-1);

	/*if (fcolor >= 0 && fcolor <= 255)
		_reusedLetter->setColor(Color3B(palletes[fcolor][1], palletes[fcolor][2], palletes[fcolor][3]));
	else
		_reusedLetter->setColor(Color3B((fcolor >> 24) & 0xff, (fcolor >> 16) & 0xff, (fcolor >> 8) & 0xff));
*/
	_reusedLetter->setColor(fcolor);

	FontLetterDefinition letterDef;
	_fontAtlas->getLetterDefinitionForChar(_lettersInfo[_lengthOfString - 1].utf32Char, letterDef);

	int offsetX = _lengthOfString > 0 ? ((_lettersInfo[_lengthOfString - 1].positionX - _lettersInfo[0].positionX + letterDef.width) * 0.5) : 0;

	for (int ctr = 0; ctr < _lengthOfString; ++ctr)
	{
		if (_lettersInfo[ctr].valid)
		{
			_fontAtlas->getLetterDefinitionForChar(_lettersInfo[ctr].utf32Char, letterDef);
			//auto& letterDef = _fontAtlas->_letterDefinitions[_lettersInfo[ctr].utf32Char];
			_reusedRect.size.height = letterDef.height;
			_reusedRect.size.width = letterDef.width;
			_reusedRect.origin.x = letterDef.U;
			_reusedRect.origin.y = letterDef.V;

			auto py = _lettersInfo[ctr].positionY + _letterOffsetY;

			//auto lineIndex = _lettersInfo[ctr].lineIndex;
			//auto px = _lettersInfo[ctr].positionX + letterDef.width / 2 * _bmfontScale;
			//int lineIndex = _lettersInfo[ctr].lineIndex;
			//auto px = _lettersInfo[ctr].positionX + letterDef.width / 2 * _bmfontScale/* + _linesOffsetX[lineIndex]*/;
			//sprintf(strinfo, "posMaxX:%.2f,pos0X:%.2f,offsetX:%d  strlen:%d", _lettersInfo[ctr].positionX, _lettersInfo[0].positionX, offsetX, ctr);
			//MessageBox(strinfo, "2222222");
			//if (_reusedRect.size.height > 0.f && _reusedRect.size.width > 0.f)
			{
				_reusedLetter->setTextureRect(_reusedRect, false, _reusedRect.size);
				float letterPositionX = _lettersInfo[ctr].positionX;
				_reusedLetter->setPosition(letterPositionX + x - offsetX, py + y /*+ 7*/);

				auto index = static_cast<int>(_batchNodes.at(letterDef.textureID)->getTextureAtlas()->getTotalQuads());
				_lettersInfo[ctr].atlasIndex = index;

				this->updateLetterSpriteScale(_reusedLetter);

				_batchNodes.at(letterDef.textureID)->insertQuadFromSprite(_reusedLetter, index);

				/*_reusedLetter->setTextureRect(_reusedRect, false, _reusedRect.size);
				float letterPositionX = _lettersInfo[ctr].positionX + _linesOffsetX[_lettersInfo[ctr].lineIndex];
				_reusedLetter->setPosition(letterPositionX, py);
				auto index = static_cast<int>(_batchNodes.at(letterDef.textureID)->getTextureAtlas()->getTotalQuads());
				_lettersInfo[ctr].atlasIndex = index;

				this->updateLetterSpriteScale(_reusedLetter);

				_batchNodes.at(letterDef.textureID)->insertQuadFromSprite(_reusedLetter, index);*/
			}
		}
	}

	return offsetX;
}


void BatchLable::draw(Renderer* renderer, const Mat4& transform, uint32_t flags)
{
	if (_batchNodes.empty() || _lengthOfString <= 0)
		return;

	bool transformUpdated = flags & FLAGS_TRANSFORM_DIRTY;
	{
		if (!_shadowEnabled && (_currentLabelType == LabelType::BMFONT || _currentLabelType == LabelType::CHARMAP))
		{
			for (auto&& it : _letters)
			{
				it.second->updateTransform();
			}
			auto textureAtlas = _batchNodes.at(0)->getTextureAtlas();
			_quadCommand.init(_globalZOrder, textureAtlas->getTexture()->getName(), getGLProgramState(),
				_blendFunc, textureAtlas->getQuads(), textureAtlas->getTotalQuads(), transform, flags);
			renderer->addCommand(&_quadCommand);
		}
		else
		{
			_customCommand.init(_globalZOrder, transform, flags);
			_customCommand.func = CC_CALLBACK_0(BatchLable::onDraw, this, transform, transformUpdated);
			renderer->addCommand(&_customCommand);
		}
	}
}

void KgameWorld::getCurChannelName(char* name, char nSprName[128]){
    //mCurChannelName = nSprName;
    //snprintf(mCurChannelSpr, 128, nSprName);
	strcpy(mCurChannelSpr, nSprName);
    //mCurChannelName
    strcpy(mCurChannelName, name);
    printf("14463 Sprite Name: %s-mCurChannelName: %s", nSprName, mCurChannelName);
}

std::string KgameWorld::replaceMessageMain(const std::string& inputString, const std::string& target, const std::string& replacement)//add by khanh
{
        std::string result = inputString;

        size_t startPos = result.find(target);
        if (startPos != std::string::npos) {
            result.replace(startPos, inputString.length() - startPos, replacement);
        }

        return result;
}
//bo


//add kinh nghiem khi danh quai chet
void KgameWorld::addExpLabel(KSystemMessage *pMsg)
{
    int location_action = 50;
    //int location_compl = 120;
    switch(_mCurExpLabel)
    {
        case 0:
            {
                _npcExpLabel->setString(pMsg->szMessage);
                _npcExpLabel->setVisible(true);
                auto moveAction = MoveTo::create(1.0f, ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - location_action));
                auto moveCompleted = CallFunc::create([this]() {
                    _npcExpLabel->setVisible(false);  //
                    _npcExpLabel->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - 120));
                });
                _npcExpLabel->runAction(Sequence::create(moveAction, moveCompleted, nullptr));
                _mCurExpLabel ++;
            }
            break;
        case 1:
            {
                _npcExpLabel1->setString(pMsg->szMessage);
                _npcExpLabel1->setVisible(true);
                auto moveAction = MoveTo::create(1.0f, ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - location_action));
                auto moveCompleted = CallFunc::create([this]() {
                    _npcExpLabel1->setVisible(false);  //
                    _npcExpLabel1->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - 120));
                });
                _npcExpLabel1->runAction(Sequence::create(moveAction, moveCompleted, nullptr));
                _mCurExpLabel ++;
            }
            break;
        case 2:
            {
                _npcExpLabel2->setString(pMsg->szMessage);
                _npcExpLabel2->setVisible(true);
                auto moveAction = MoveTo::create(1.0f, ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - location_action));
                auto moveCompleted = CallFunc::create([this]() {
                    _npcExpLabel2->setVisible(false);  //
                    _npcExpLabel2->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - 120));
                });
                _npcExpLabel2->runAction(Sequence::create(moveAction, moveCompleted, nullptr));
                _mCurExpLabel ++;
            }
            break;
        case 3:
            {
                _npcExpLabel3->setString(pMsg->szMessage);
                _npcExpLabel3->setVisible(true);
                auto moveAction = MoveTo::create(1.0f, ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - location_action));
                auto moveCompleted = CallFunc::create([this]() {
                    _npcExpLabel3->setVisible(false);  //
                    _npcExpLabel3->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - 120));
                });
                _npcExpLabel3->runAction(Sequence::create(moveAction, moveCompleted, nullptr));
                _mCurExpLabel ++;
            }
            break;
        case 4:
            {
                _npcExpLabel4->setString(pMsg->szMessage);
                _npcExpLabel4->setVisible(true);
                auto moveAction = MoveTo::create(1.0f, ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - location_action));
                auto moveCompleted = CallFunc::create([this]() {
                    _npcExpLabel4->setVisible(false);  //
                    _npcExpLabel4->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - 120));
                });
                _npcExpLabel4->runAction(Sequence::create(moveAction, moveCompleted, nullptr));
                _mCurExpLabel = 0;
            }
            break;
        default:
            break;
    }
    
    
}

void KgameWorld::startplayershopCallback(int p_dwNpcID, char p_StatusName[8]) {
    // Create a JSON object
    Document document;
    document.SetObject();
    char buf_npcID[64];
    sprintf(buf_npcID, "%d", p_dwNpcID);
    INT intValue = p_dwNpcID;
    UINT uintValue = static_cast<UINT>(intValue);
    // Add data to the JSON object
    
    char strAcc[32];
    char strPas[64];
    char c_psWd[64];
    char strRole[32];
    
    ZeroMemory(strAcc, sizeof(strAcc));
    ZeroMemory(strPas, sizeof(strPas));
    ZeroMemory(c_psWd, sizeof(c_psWd));
    ZeroMemory(strRole, sizeof(strRole));
    std::string psWd;
    KIniFile accinfo;
    if (accinfo.Load(ACC_FILE_PATH, true))
    {
        accinfo.GetString("info", "role", "", strRole, sizeof(strRole));
        accinfo.GetString("info", "acc", "", strAcc, sizeof(strAcc));
        accinfo.GetString("info", "pas", "", c_psWd, sizeof(c_psWd));
        accinfo.Clear();
    }
    //CCLOG("c_psWd: %s", c_psWd);
    KSG_StringToMD5String(strPas, c_psWd);
    //CCLOG("g_GameWorld->mPlayerShopName: %s", g_GameWorld->mPlayerShopName);
    rapidjson::Value PlayerID(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerName(strRole, document.GetAllocator());
    rapidjson::Value PlayerShopId(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerShopName(g_GameWorld->mPlayerShopName, document.GetAllocator());
    rapidjson::Value StatusName(p_StatusName, document.GetAllocator());
    //
    
    rapidjson::Value UsName(strAcc, document.GetAllocator());
    rapidjson::Value PsWord(strPas, document.GetAllocator());
    
    
    document.AddMember("UsName", UsName, document.GetAllocator());
    document.AddMember("PsWord", PsWord, document.GetAllocator());
    
    document.AddMember("PlayerID", PlayerID, document.GetAllocator());
    document.AddMember("PlayerName", PlayerName, document.GetAllocator());
    document.AddMember("PlayerShopId", PlayerShopId, document.GetAllocator());
    document.AddMember("PlayerShopName", PlayerShopName, document.GetAllocator());
    document.AddMember("StatusName", StatusName, document.GetAllocator());

    // Convert the JSON object to a string
    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);
    document.Accept(writer);

    std::string jsonString = buffer.GetString();
    
    HttpRequest* request = new HttpRequest();
    request->setUrl("https://volam1ctcmobile.com/api/start-item-player-shop");
    request->setRequestType(HttpRequest::Type::POST);
    request->setRequestData(jsonString.c_str(), jsonString.length());
    //CCLOG("jsonString: %s", jsonString.c_str());
    // Set headers if needed
    request->setHeaders({ "Content-Type: application/json" });

    // Set the callback function to handle the API response
    request->setResponseCallback([this, uintValue](HttpClient* client, HttpResponse* response) {
        if (!response) {
            // Handle error
            return;
        }

        if (!response->isSucceed()) {
            // Handle API error
            return;
        }

        // Process the API response
        std::vector<char>* buffer = response->getResponseData();
        std::string responseString(buffer->begin(), buffer->end());

        // Parse the response JSON
        Document responseJson;
        responseJson.Parse(responseString.c_str());
        //CCLOG("responseString: %s" ,responseString.c_str());
        rapidjson::Document documentres;
        documentres.Parse(responseString.c_str());
        if(documentres.HasMember("Data"))
        {
            CCLOG("HasMember Data");
            const rapidjson::Value& data = documentres["Data"];
            if (data.IsArray() && data.Size() > 0)
            {
                CCLOG("data 6175 data.Size(): %d-uintValue: %d", data.Size(), uintValue);
                const rapidjson::Value& obj_dwid = data[0];
                //obj_dwid["PLAYER_SHOP_ID"].GetInt();
                if(obj_dwid["ERROR"].GetInt() == 1)
                {
                    //ccMessageBox_new("Dinh gia vat pham thanh cong!");
                }
                else if(obj_dwid["ERROR"].GetInt() >= 2)
                {
                    //ccMessageBox_new("Cap nhat vat pham thanh cong!");
                }
                else
                {
                    ccMessageBox_new("Bat dau bay ban that bai! Hang trang nhan vat bi loi!");
                }
            }
            else
            {
                char str_error[128];
                ZeroMemory(str_error, sizeof(str_error));
                sprintf(str_error, "Loi: %s", data[0].GetString());
                ccMessageBox_new(str_error);
            }
            
        }
        // Handle the response data
        // ...
    });

    // Send the API request
    HttpClient::getInstance()->send(request);
    request->release();

}


//nut auto va chuyen che do skill
void KgameWorld::useSkillModel(int chedodanh) 
{
    if (chedodanh == 1)
	{
        m_useSkillModel = 1;
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Chế độ kỹ năng: Chỉ định kéo thả mục tiêu");
	}
    else if (chedodanh == 2)
	{
        m_useSkillModel = 2;
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Chế độ kỹ năng:Điều hướng kỹ năng nhanh");
	}
    else
	{
        m_useSkillModel = 0;
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Chế độ kỹ năng: Tự tìm mục tiêu");
	}

/*    char nSprName[128];
    int m_nWidth, m_nHeight, nFrams;

        switch (m_useSkillModel) 
		{
            case 0://???
            {
                CCMenuItemImage *pUseModelItem;
                t_sprintf(nSprName, "%s", "\\ui\\attack\\model\\kind_z.spr");
                g_StrLower(nSprName);
                Texture2D *play = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                              &nFrams);
                if (play) {
                    char nSprFilePath[64] = {0};
                    DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
                    t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
                    Texture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                            nSprFilePath);

                    Sprite *tempSpr = Sprite::createWithTexture(pNormalTexture);
                    SpriteFrame *nTempFrame = SpriteFrame::createWithTexture(
                            tempSpr->getTexture());
                    nCurMenu->setNormalSpriteFrame(nTempFrame);
                    nCurMenu->setSelectedSpriteFrame(nTempFrame);
                }
            }
                break;
            case 1://???
            {
                CCMenuItemImage *pUseModelItem;
                t_sprintf(nSprName, "%s", "\\ui\\attack\\model\\kind_s.spr");
                g_StrLower(nSprName);
                Texture2D *play = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                              &nFrams);
                if (play) {
                    char nSprFilePath[64] = {0};
                    DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
                    t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
                    Texture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                            nSprFilePath);

                    Sprite *tempSpr = Sprite::createWithTexture(pNormalTexture);
                    SpriteFrame *nTempFrame = SpriteFrame::createWithTexture(
                            tempSpr->getTexture());
                    nCurMenu->setNormalSpriteFrame(nTempFrame);
                    nCurMenu->setSelectedSpriteFrame(nTempFrame);
                }
            }
                break;
            case 2://???
            {
                CCMenuItemImage *pUseModelItem;
                t_sprintf(nSprName, "%s", "\\ui\\attack\\model\\kind_s.spr");
                g_StrLower(nSprName);
                Texture2D *play = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight,
                                                              &nFrams);
                if (play) {
                    char nSprFilePath[64] = {0};
                    DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
                    t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
                    Texture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                            nSprFilePath);

                    Sprite *tempSpr = Sprite::createWithTexture(pNormalTexture);
                    SpriteFrame *nTempFrame = SpriteFrame::createWithTexture(
                            tempSpr->getTexture());
                    nCurMenu->setNormalSpriteFrame(nTempFrame);
                    nCurMenu->setSelectedSpriteFrame(nTempFrame);
                }
            }
                break;
            default:
                break;
        }*/
}


void KgameWorld::scaleKgameWorld(float scale)
{
	__scaleFactor = scale;  // __scaleFactor la bien toan cuc
    this->setScale(__scaleFactor);  // Áp dụng ngay lập tức
	g_pCoreShell->SetRepresentAreaSize(visibleSize.width, visibleSize.height);	
/*	
	int nDesX,nDesY,nDmap;
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nDesX, &nDesY,&nDmap);
	
	g_pCoreShell->Setpos(nDesX, nDesY);
*/

}

bool KgameWorld::getPaintDinhGia() 
{ 
	return m_PaintDinhGia;
}

void KgameWorld::setPaintDinhGia(bool isCheck)  
{ 
	m_PaintDinhGia = isCheck;
}