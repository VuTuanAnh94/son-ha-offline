#include <engine/KbugInfo.h>
#include <gamecore/KCore.h>
#include <vn/gamecore/KCoreVN.h>
#include <engine/Text.h>
#include "KgameWorldVN.h"
#include <engine/CXmlStream.h>
#include <engine/KIniFile.h>
#include <gamecore/CoreShell.h>
#include <gamecore/KItemSet.h>
#include <gamecore/ImgRef.h>
//#include <gameui/PopupLayer.h>
#include <gameui/uiSkill.h>
#include <vn/gameui/KuiSkillVN.h>

#include <vn/gameui/KuiItemVN.h>
#include <gameui/KuiItem.h>
#include <gameui/KuiOptions.h>
#include <vn/gameui/Klogin_f_VN.h> 


#include <gameui/KuiItemEx.h>
#include <gameui/KuiItemEx_old.h>

#include "vn/gameui/KuistoreBoxVN.h"

#include <vn/gameui/KuiTeamVN.h>
#include <vn/gameui/KloginVN.h>

#include <vn/gameui/KuiRoleStateVN.h>
#include <gameui/KuiDialog.h>
#include <gameui/KuiTalkDialog.h>
#include <vn/gameui/KuiTalkDialog1VN.h>
#include <vn/gameui/KuiShopVN.h>
#include <vn/gameui/KuigetStringVN.h>
#include <gameui/KuiProgressbar.h>
#include <engine/KCodec.h>
#include <engine/KCodecLzo.h>
#include <engine/KFile.h>
#include <engine/KFilePath.h>
#include <engine/KList.h>
#include <engine/KMemBase.h>
#include <engine/KMemClass.h>
#include <engine/KMemStack.h>
#include <engine/KNode.h>
#include <engine/KPakFile.h>
#include <engine/KStrBase.h>
#include <engine/KPakList.h>
#include <engine/XPackFile.h>
#include <gamecore/KNpc.h>
#include <gamecore/KNpcSet.h>
#include <gamecore/KNpcAI.h>
#include <gamecore/KPlayer.h>
#include <gamecore/KPlayerSet.h>
#include <gamecore/KSubWorldSet.h>
#include <vn/gamescence/KScenePlaceCVN.h>
#include <gameui/KuiCometoMap.h>
#include <gameui/KuiSortSkill_r.h>
#include <gameui/KuiSortSkill_l.h>
#include <gameui/Kuigive.h>
#include <gameui/KuiGive_New.h>
#include <gameui/Kuilaotou.h>
#include <gameui/KuiAutoPlay.h>
#include <gameui/Kuiplayerfun.h>
#include <gameui/KuiViewRoleState.h>
#include <gameui/KuiPlayerShop.h>
//#include <gameui/KuiPaimaishop.h>
#include <gameui/KuiSellItem.h>
#include <vn/gameui/KuiPlayerTradeVN.h>
#include <vn/gameui/KuiDynamicShopVN.h>
#include <vn/gameui/KuiMaxMapVN.h>

#include <gameui/KuiMoveToMap.h>
#include <gameui/KuiItemdesc.h>
#include <gameui/KuiShowSprite.h>
#include <vn/gameui/KuiTaskInfoVN.h>
#include <gameui/KuiTongInfo.h>
#include <gameui/KuiEscInfo.h>
#include <gameui/KuiTongCreateSheet.h>
#include <vn/gameui/KuiTopControlVN.h>
#include <gameui/KuiFlyDialog.h>
#include <gameui/KuiCompoundItem.h>
#include <gameui/KuiWenGamgItem.h>
#include <vn/gameui/KuiPlayerSelFunVN.h>
#include <vn/gameui/KuiWarnInfoVN.h>
#include <gameui/KuiTeamInfo.h>
#include <gameui/KuiStateSkillControl.h>
#include <gameui/Kuiduan.h>
#include <gameui/KuiAttackSkillsMenu.h>
#include <gameui/KuiSkillSpecial.h>
#include <gameui/KuiTopchat.h>
#include <gameui/Kuitasktrace.h>
#include <gameui/KuiRankInfo.h>

#include <gameui/KuiChatList.h>
#include <vn/gameui/KuiItemImmediaBoxVN.h>
#include <vn/gameui/KuiFriendListVN.h>
#include <vn/gameui/KuiTongInfoVN.h>
#include <vn/gameui/KuiTongCreateSheetVN.h>
#include <vn/gameui/KuiViewRoleStateVN.h>
#include <vn/gameui/KuiGiveVN.h>
#include <vn/gameui/KuiPlayerShopVN.h>
#include <vn/gameui/KuiCometoMapVN.h>
#include <vn/gameui/KuiSelPKStateVN.h>
#include <vn/gameui/KuiShowSpriteVN.h>
#include <vn/gameui/KuiStateSkillControlVN.h>

#include <gameui/DeviceInfo.h>


#include <gameui/KuiSelserver.h> //add by khanh
#include <gamecore/KSellItem.h> //add by khanh
#include <gameui/KuiChatList.h>
#include "cocos/network/HttpClient.h"
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"
#include <math.h>
#include <ctime>
//#include <ctype.h>
#ifndef WIN32
//#include <xtype.h>
#endif

using namespace cocos2d::network;
using namespace rapidjson;
extern iCoreShell *g_pCoreShell;

//extern KgameWorldVN  *g_GameWorld = NULL;


#include <list>
#include <vn/gamecore/ConnectionStatus.h>

USING_NS_CC;

#define    MINIMAP_INI_SMALL    "\\ui\\ui3\\荨地菁_荨.ini"        //tuanln
#define    MINIMAP_INI_BIG        "\\ui\\ui3\\荨地菁_浏览版.ini"
#define    BTNSCAE 2.0  //1.3
#define    BTNOFFSETX 25
#define    BTNOFFSETY 200 //150
#define    DRAW_COUNT 2

#define    CHAT_SYNSERVER_TIME 90

#define     SKILL_M_OFFSET_X -20
#define     SKILL_M_OFFSET_Y  20

#define SPR_PATH_KIND 0

#define UI_RUN_ITEM "ui/tools/dibo-001.png"
#define UI_RUN_ITEM_SEL "ui/tools/dibo-002.png"
#define UI_PK_ITEM "ui/tools/practise.png"
#define UI_PK_ITEM_SEL "ui/tools/fight.png"
#define UI_PK_ITEM_SEL_DO_SAT "ui/tools/muder.png"
#define UI_EXCHANGE_ITEM "ui/tools/giaodich-001.png"
#define UI_EXCHANGE_ITEM_SEL "ui/tools/giaodich-002.png"

#define UI_HIDE_MENU_ITEM "ui/buttons/collapse_new.png"
#define UI_HIDE_MENU_ITEM_SEL "ui/buttons/expand_new.png"

#if SPR_PATH_KIND == 0
#define SPR_PATH_SHUXING "\\spr\\UI3\\主界面\\人物属性按钮_0.spr"
#define SPR_PATH_BEIBAO "\\spr\\UI3\\主界面\\背包按钮.spr"
#define SPR_PATH_ZIMUDAI "\\spr\\UI3\\主界面\\子母袋按钮.spr"
#define SPR_PATH_JINENG "\\spr\\UI3\\主界面\\技能按钮.spr"
#define SPR_PATH_TEAM "\\spr\\UI3\\主界面\\队伍按钮.spr"
#define SPR_PATH_TONG "\\spr\\UI3\\主界面\\帮会按钮.spr"
#define SPR_PATH_SYSTEM "\\spr\\UI3\\主界面\\系统按钮.spr"
#define SPR_PATH_TASK "\\spr\\UI3\\主界面\\任务按钮.spr"

#define SPR_PATH_HORSE  "ui\\btn\\horse.spr"// "\\spr\\UI3\\主界面\\骑马按钮.spr"
#define SPR_PATH_SIT  "\\spr\\UI3\\主界面\\打坐按钮.spr"
#define SPR_PATH_RUN  "\\spr\\UI3\\主界面\\跑步按钮.spr"
#define SPR_PATH_PK  "\\spr\\UI3\\主界面\\PK按钮.spr"
#define SPR_PATH_JIAOYI  "\\spr\\UI3\\主界面\\交易按钮.spr"

#define SPR_PATH_CHAT  "\\spr\\UI3\\主界面\\聊天室按钮.spr"
#elif SPR_PATH_KIND == 1
#define SPR_PATH_SHUXING "\\spr\\ui3\\主界面\\newui\\人物.spr"
#define SPR_PATH_BEIBAO "\\spr\\ui3\\主界面\\newui\\包裹.spr"
#define SPR_PATH_ZIMUDAI "\\spr\\ui3\\主界面\\newui\\子母袋.spr"
#define SPR_PATH_JINENG "\\spr\\ui3\\主界面\\newui\\技能.spr"
#define SPR_PATH_TEAM "\\spr\\ui3\\主界面\\newui\\队伍.spr"
#define SPR_PATH_TONG "\\spr\\ui3\\主界面\\newui\\帮派.spr"
#define SPR_PATH_SYSTEM "\\spr\\ui3\\主界面\\newui\\莸莩按钮.spr"
#define SPR_PATH_TASK "\\spr\\ui3\\主界面\\newui\\任务.spr"

#define SPR_PATH_HORSE "\\spr\\ui3\\主界面\\按钮条按钮\\骑马.spr"
#define SPR_PATH_SIT "\\spr\\ui3\\主界面\\按钮条按钮\\打坐.spr"
#define SPR_PATH_RUN "\\spr\\ui3\\主界面\\按钮条按钮\\跑步.spr"
#define SPR_PATH_PK "\\spr\\ui3\\主界面\\按钮条按钮\\pk.spr"
#define SPR_PATH_JIAOYI "\\spr\\ui3\\主界面\\按钮条按钮\\交易.spr"
#define SPR_PATH_CHAT "\\spr\\ui3\\主界面\\newui\\菽天室.spr"
#elif SPR_PATH_KIND==2
#define SPR_PATH_SHUXING "\\ui\\btn01\\人物.png"
#define SPR_PATH_BEIBAO "\\ui\\btn01\\背包.png"
#define SPR_PATH_ZIMUDAI "\\ui\\btn01\\子背包.png"
#define SPR_PATH_JINENG "\\ui\\btn01\\技能.png"
#define SPR_PATH_TEAM "\\ui\\btn01\\组队.png"
#define SPR_PATH_TONG "\\spr\\ui3\\主界面\\newui\\帮派.spr"
#define SPR_PATH_SYSTEM "\\spr\\ui3\\主界面\\newui\\莸莩按钮.spr"
#define SPR_PATH_TASK "\\ui\\btn01\\任务.png"

#define SPR_PATH_HORSE "\\ui\\btn01\\骑乘.png"
#define SPR_PATH_SIT "\\ui\\btn01\\打坐.png"
#define SPR_PATH_RUN "\\spr\\ui3\\主界面\\按钮条按钮\\跑步.spr"
#define SPR_PATH_PK "\\spr\\ui3\\主界面\\按钮条按钮\\pk.spr"
#define SPR_PATH_JIAOYI "\\spr\\ui3\\主界面\\按钮条按钮\\交易.spr"
#define SPR_PATH_CHAT "\\spr\\ui3\\主界面\\newui\\菽天室.spr"

#endif

#define SPR_PATH_FRIEND    "\\ui\\btn\\friend.spr"
#define SPR_PATH_SELECT_NPC "\\ui\\btn\\selectnpc.spr"


#define        TEXT_CTRL_CMD_PREFIX    '?'

#define        TEXT_CTRL_CHAT_PREFIX    '/'

#define        TEXT_CTRL_CHANNEL_PREFIX    '&'

#define        TEXT_CTRL_EMOTE_PREFIX    '.'
#define         RECONTNET_TIME 180
#define         KONIS_TOP_ICON_SIZE 40.0
#define         KONIS_LEFT_ICON_SIZE 20.0

int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN = 40;
int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH = KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 20;

//void ccMessageBox_new(char* pMsg,char* warnText)
//{
//	if  (g_GameWorld)
//		g_GameWorld->ccMessageBox_new(pMsg,warnText);
//}
//bool a = false;
bool b = false;

CCScene *KgameWorldVN::scene() {
    // 'scene' is an autorelease object
    CCScene *scene = CCScene::create();

    winsize = Director::getInstance()->getWinSize();
    if(winsize.height < 500) {
        KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN = 40;
        KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH = KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 20;
    }
    else {
        KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN = 0;
        KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH = 0;
    }


    // 'layer' is an autorelease object
    KgameWorld *layer = KgameWorldVN::create();
    //a = false;
    b = false;

    if (!layer)
        return NULL;


    //if(winsize.height < 500) {
    //    layer->setScale(0.5);
    //}
	
    // add layer as a child to scene
    scene->addChild(layer);

	g_UiPlayerBar = KUiPlayerBar::create();         // GáN VàO BI?N TOàN C?C
    scene->addChild(g_UiPlayerBar, 1); 
	
    // return the scene
    return scene;
}

// on "init" you need to initialize your instance
bool KgameWorldVN::init() 
{	
	//Director::getInstance()->setDisplayStats(true);   
	//Director::getInstance()->setAnimationInterval(1.0f/60);

    Sprite *bgSprite = Sprite::create("transence.png");//???????
    bgSprite->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
    float winw = visibleSize.width;   //?????????
    float winh = visibleSize.height;  //?????????
    float spx = bgSprite->getTextureRect().getMaxX();
    float spy = bgSprite->getTextureRect().getMaxY();
    //KONIS -- scale ratio
    float scaleRatio = winw / spx;
    bgSprite->setScaleX(scaleRatio); //????????????????
    bgSprite->setScaleY(scaleRatio);
    this->addChild(bgSprite, 0, 1009);


	// T?o batch node cho spritesheet
	CCSpriteFrameCache::sharedSpriteFrameCache()->addSpriteFramesWithFile("ui_vn/UiKgameWorld.plist");
	CCSpriteBatchNode* ImgFilePatch = CCSpriteBatchNode::create("ui_vn/UiKgameWorld.png");
	this->addChild(ImgFilePatch);

    //Load setting Config
    KIniFile n_SettingFile;
    int nisOpen;
    n_SettingFile.Load("jx50ai/Setting.ini", 0, TRUE);
    n_SettingFile.GetFloat("AAAA", "SoundEffect", 0.5f, &_soundVolume);
    n_SettingFile.GetFloat("AAAA", "MusicSound", 0.5f, &_musicVolume);
    n_SettingFile.GetFloat("AAAA", "ScaleZoom", 1.0f, &_ScaleZoom);
    n_SettingFile.GetFloat("AAAA", "LimitFPS", 30, &_LimitFPS);
	// N?u giá tr? nh? h?n 30, t? ??ng gán l?i là 30
	if (_LimitFPS < 30)
	{
		_LimitFPS = 30;
	}
	Director::getInstance()->setAnimationInterval(1.0f / _LimitFPS);
	
    n_SettingFile.GetInteger("BBBB", "IsHideNPC", 0, &nisOpen);
    nIsHideNpc = nisOpen;
    n_SettingFile.GetInteger("BBBB", "IsHidePlayer", 0, &nisOpen);
    nIsHidePlayer = nisOpen;
    n_SettingFile.GetInteger("BBBB", "IsHideName", 0, &nisOpen);
    nIsHideName = nisOpen;
    n_SettingFile.GetInteger("BBBB", "IsHideMis", 0, &nisOpen);
    nIsHideMis = nisOpen;
    n_SettingFile.GetInteger("BBBB", "IsHideHouseAndTree", 0, &nisOpen);
    nIsHideTreeAndBuilding = nisOpen;
    n_SettingFile.GetInteger("BBBB", "IsShowSameSkill", 0, &nisOpen);
    nIsShowSameMissle = nisOpen;
    n_SettingFile.GetInteger("BBBB", "IsShowSamePlayer", 0, &nisOpen);
    nIsShowSamePlayer = nisOpen;
	
    nIsShowShadow = !nisOpen;
    n_SettingFile.Clear();
    //--------------

    //////////////////////////////
    // 1. super init first
    if (!CCLayer::init()) {
        return false;
    }

    visibleSize = Director::getInstance()->getVisibleSize();
    origin = Director::getInstance()->getVisibleOrigin();
	
    _pixeSize = Director::getInstance()->getWinSizeInPixels();
    winsize = Director::getInstance()->getWinSize();
    char nSprName[128] = {0};
    int m_nWidth, m_nHeight, nFrams;

    m_AutoAttack = false;
    m_FriendPadIsOpen = false;

    this->setTouchEnabled(true);
    this->setTouchMode(kCCTouchesAllAtOnce);
 //   this->scheduleUpdate();
	this->schedule(CC_SCHEDULE_SELECTOR(KgameWorldVN::custom_update), 0.1f); // C?p nh?t m?i 0.1 giay thay vì m?i frame
	
	
    //this->setTouchMode(kCCTouchesAllAtOnce);
    nLoopCount = 0;
    m_ViewPlayerID = 0;
    timerStart.Passed(1);

	bSkipBreatheOnce = false;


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
    ParentNode_Bigmap = NULL;
    ParentNode_rolestate = NULL;
    ParentNode_npc_state = NULL;
    ParentNode_npcother = NULL;
    ParentNode_npcblood = NULL;
    ParentNode_objabove = NULL;

    nGameShader_NpcBlur = NULL;
    m_nUniformColor_NpcBlur = -1;



    nGameShader_NpcBlur = CCShaderCache::sharedShaderCache()->programForKey(GLProgram::KCCShader_ClearBlackColor);
    if (nGameShader_NpcBlur) 
	{
        glUseProgram(nGameShader_NpcBlur->getProgram());
        m_nUniformColor_NpcBlur = glGetUniformLocation(nGameShader_NpcBlur->getProgram(),"u_color");
    }
/*	
	//mini map
    ParentNode_minmap = CCNode::create();
    ParentNode_minmap->setAnchorPoint(ccp(0, 0));
    ParentNode_minmap->setPosition(ccp(0 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, 0 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    ParentNode_minmap->unscheduleAllCallbacks();
    ParentNode_minmap->unscheduleAllSelectors();
    this->addChild(ParentNode_minmap, ORDER_UI_DIALOD, OBJ_NODE_MINMAP); //ORDER_UI_DIALOD		
*/
    ParentNode_objabove = CCNode::create();
    ParentNode_objabove->setAnchorPoint(ccp(0, 0));
    ParentNode_objabove->setPosition(ccp(0, 0));
    ParentNode_objabove->unscheduleAllCallbacks();
    ParentNode_objabove->unscheduleAllSelectors();
    this->addChild(ParentNode_objabove, ORDER_OBJ_ABOVE, OBJ_NODE_COUNT);

    if (__ui_model == UI_MODEL_CHUANQI) {//????ui??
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
    ParentNode_chat->setPosition(ccp(origin.x, origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    ParentNode_chat->unscheduleAllCallbacks();
    ParentNode_chat->unscheduleAllSelectors();
    this->addChild(ParentNode_chat, ORDER_UI_DIALOD, OBJ_NODE_CHAT);

    ParentNode_rolestate = CCNode::create();
    ParentNode_rolestate->setAnchorPoint(ccp(0, 0));
    ParentNode_rolestate->setPosition(ccp(0, 0));
    ParentNode_rolestate->unscheduleAllCallbacks();
    ParentNode_rolestate->unscheduleAllSelectors();
    this->addChild(ParentNode_rolestate, ORDER_UI_DIALOD, OBJ_NODE_ROLESTATE);

    ParentNode_Bigmap = CCNode::create();
    ParentNode_Bigmap->setAnchorPoint(ccp(0, 0));
    ParentNode_Bigmap->setPosition(ccp(0, 0));
    ParentNode_Bigmap->unscheduleAllCallbacks();
    ParentNode_Bigmap->unscheduleAllSelectors();
    this->addChild(ParentNode_Bigmap, ORDER_TREE_HOUSE, OBJ_NODE_BIGMAP);

    ParentNode_map = CCNode::create();
    ParentNode_map->setAnchorPoint(ccp(0, 0));
    ParentNode_map->setPosition(ccp(0, 0));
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
	
/*
    if (!_ItemImmediaBoxLayer) {
        _ItemImmediaBoxLayer = KuiItemImmediaBoxVN::create(this, callfuncN_selector(
                KgameWorldVN::closeImmediaPadCallback));
        auto currentPosition = _ItemImmediaBoxLayer->getPosition();
        _ItemImmediaBoxLayer->setPosition(currentPosition.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y);
        this->addChild(_ItemImmediaBoxLayer, ORDER_UI_DIALOD, OBJ_NODE_IMMEDIA);
    }
	
	//bang theo doi nhiem vu
    if (!taskTraceNode) 
	{//???????
        taskTraceNode = Kuitasktrace::create(this, callfuncN_selector(
                KgameWorldVN::closetasktracePadCallback));
        ((Kuitasktrace *) taskTraceNode)->setCurPosition(
                Vec2(origin.x + 80, origin.y + visibleSize.height / 2 + 30));
        auto currentPosition = _ItemImmediaBoxLayer->getPosition();
        taskTraceNode->setPosition(currentPosition.x, currentPosition.y + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
        this->addChild(taskTraceNode, ORDER_UI_DIALOD, OBJ_NODE_TASKTRACE);
		((Kuitasktrace *)taskTraceNode)->setCurVisible(false);
    }
*/
    //skill chinh khi an xuong vong tron xanh
/*	CCSprite* pMainSkillItem_Normal = CCSprite::createWithSpriteFrameName("KgameWorld/mr-1_new.png");
	CCSprite* pMainSkillItem_Selected = CCSprite::createWithSpriteFrameName("KgameWorld/mr-2_new.png");
    pMainSkillItem = CCMenuItemSprite::create(pMainSkillItem_Normal, pMainSkillItem_Selected,this, menu_selector(KgameWorldVN::mianSkillCallback));
    pMainSkillItem->setScale(1.2);
    pMainSkillItem->setPosition(
            ccp(visibleSize.width - pMainSkillItem->getContentSize().width / 2 - 85 +
                SKILL_M_OFFSET_X, //20
                pMainSkillItem->getContentSize().height / 2 + SKILL_M_OFFSET_Y + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 25));//10


    //CCSpriteFrame* load_attackSpr_dir = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("KgameWorld/attackSpr_dir.png");
    //attackSpr_dir = CCSprite::createWithSpriteFrame(load_attackSpr_dir);
    //attackSpr_dir->setAnchorPoint(ccp(0,0));
	
	
	attackSpr_dir = CCSprite::create("ui/user_skill_.png");
	attackSpr_dir->setOpacity(150);
	attackSpr_dir->setScale(0.25f);
    attackSpr_dir->setVisible(false);
    this->addChild(attackSpr_dir, ORDER_TREE_HOUSE, OBJ_NODE_COUNT + 1);


	role_dir = CCSprite::create("ui/dir_role_new_1.png");
	role_dir->setAnchorPoint(ccp(0.5f, 0.5f));  
	role_dir->setOpacity(100);
	role_dir->setScale(0.3f);
    role_dir->setVisible(false);
    this->addChild(role_dir, ORDER_TREE_HOUSE, OBJ_NODE_COUNT + 1);

/*

	Sprite* pExchangeItemNormal = Sprite::createWithSpriteFrameName("toolbar/giaodich.png");
	Sprite* pExchangeItemSelected = Sprite::createWithSpriteFrameName("toolbar/giaodich2.png");
	Sprite* pExchangeItemDisabled = Sprite::createWithSpriteFrameName("toolbar/giaodich2.png");	
	pExchangeItem = CCMenuItemSprite::create(pExchangeItemNormal, pExchangeItemSelected, pExchangeItemDisabled,this,menu_selector(KgameWorldVN::mianExcCallback));
	pExchangeItem->setScale(0.5f);

	Sprite* pPKItemNormal = Sprite::createWithSpriteFrameName("toolbar/trangthai.png");
	Sprite* pPKItemSelected = Sprite::createWithSpriteFrameName("toolbar/trangthai2.png");
	Sprite* pPKItemDisabled = Sprite::createWithSpriteFrameName("toolbar/trangthai3.png");
	pPKItem = CCMenuItemSprite::create(pPKItemNormal, pPKItemSelected, pPKItemDisabled,this,menu_selector(KgameWorldVN::mianPkCallback));
	pPKItem->setScale(0.5f);

	Sprite* pRunItemNormal = Sprite::createWithSpriteFrameName("toolbar/dichay.png");
	Sprite* pRunItemSelected = Sprite::createWithSpriteFrameName("toolbar/dichay2.png");
	Sprite* pRunItemDisabled = Sprite::createWithSpriteFrameName("toolbar/dichay3.png");
	pRunItem = CCMenuItemSprite::create(pRunItemNormal, pRunItemSelected, pRunItemDisabled,this,menu_selector(KgameWorldVN::mianRunCallback));
	pRunItem->setScale(0.5f);


	Sprite* pSitItemNormal = Sprite::createWithSpriteFrameName("toolbar/ngoi.png");
	Sprite* pSitItemSelected = Sprite::createWithSpriteFrameName("toolbar/ngoi2.png");
	Sprite* pSitItemDisabled = Sprite::createWithSpriteFrameName("toolbar/ngoi2.png");	
	CCMenuItemSprite * pSitItem = CCMenuItemSprite::create(pSitItemNormal, pSitItemSelected, pSitItemDisabled,this,menu_selector(KgameWorldVN::mianSitCallback));
	pSitItem->setScale(0.5f);

	Sprite* pSelectNPCNormal = Sprite::createWithSpriteFrameName("toolbar/giaotiep.png");
	Sprite* pSelectNPCSelected = Sprite::createWithSpriteFrameName("toolbar/giaotiep2.png");
	Sprite* pSelectNPCDisabled = Sprite::createWithSpriteFrameName("toolbar/giaotiep2.png");
	CCMenuItemSprite * pSelectNPCItem = CCMenuItemSprite::create(pSelectNPCNormal, pSelectNPCDisabled, pSelectNPCSelected,this,menu_selector(KgameWorldVN::mSelectNPCCallback));
	pSelectNPCItem->setScale(0.5f);


	Sprite* pHideItemNormal = Sprite::createWithSpriteFrameName("toolbar/hide.png");
	Sprite* pHideItemSelected = Sprite::createWithSpriteFrameName("toolbar/hide2.png");
	Sprite* pHideItemDisabled = Sprite::createWithSpriteFrameName("toolbar/hide2.png");	
	CCMenuItemSprite* pHideItem = CCMenuItemSprite::create(pHideItemNormal, pHideItemSelected, pHideItemDisabled,this,menu_selector(KgameWorldVN::mTaskCallback));
	pHideItem->setScale(1.5f);

    pcontrolMenu = MenuVN::create( pExchangeItem, pSelectNPCItem, pSitItem, pRunItem, pPKItem, pHideItem, NULL);
	pcontrolMenu->alignItemsVertically();
    pcontrolMenu->alignItemsVerticallyWithPadding(5);
    pcontrolMenu->setTouchEnabled(true);
    pcontrolMenu->setVisible(true);
    pcontrolMenu->setPosition(ccp(40 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, visibleSize.height / 2 - 20));
    this->addChild(pcontrolMenu, ORDER_UI_DIALOD);

*/
/*
	//nut bam ky nang
    actionManager = CCDirector::sharedDirector()->getActionManager();

    animation_attack = CCAnimation::create();//???????????
    _Maniattack_State = Sprite::create();
    _Maniattack_State->setPosition(ccp(pMainSkillItem->getPosition().x + origin.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN,
                                       pMainSkillItem->getPosition().y + origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));

    _MainButton_State = Sprite::create();
    _MainButton_State->setScale(0.5f);
    this->addChild(_MainButton_State, ORDER_COUNT);

    //_Maniattack_State->setVisible(false);
    this->addChild(_Maniattack_State, ORDER_COUNT);//?????

    int j;
    char nTempPath[128];
    for (j = 0; j < 6; j++) {
        t_sprintf(nTempPath, "KgameWorld/attack_%d.png", j);
        //animation_attack->addSpriteFrameWithFileName(nTempPath);
		CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(nTempPath);
		if (frame) 
		{  
			animation_attack->addSpriteFrame(frame);
		}
    }
    animation_attack->setDelayPerUnit(0.05f);
    animation_attack->setLoops(1);
    animation_attack->setRestoreOriginalFrame(TRUE);
    animation_attack->retain();
    //Attackanimate = CCAnimate::create(animation_attack);
    //CCAnimationCache::sharedAnimationCache()->addAnimation(animation_attack,"main_attack");

	//nut di chuyen
    Sprite *controlSprite = Sprite::createWithSpriteFrameName("KgameWorld/yaoganx.png");//nguoi di chuyen
    controlSprite->setScale(2.0);

    Sprite *ygSprite = Sprite::createWithSpriteFrameName("KgameWorld/useskill_b.png");//vong tron mau xanh
    if(ygSprite) 
	{
        auto currentPosition = ygSprite->getPosition();
        ygSprite->setPosition(currentPosition.x - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
        ygSprite->setOpacity(100);//100
    }

    joystick = HRocker::HRockerWithCenter(ccp(150, 150), 85, controlSprite, ygSprite,true);
    if(joystick) { 
        auto currentPosition = joystick->getPosition();
        joystick->setPosition(currentPosition.x - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
    }
    this->addChild(joystick, 3);
	//joystick->setScale(0);
    if (joystick) {
        joystick->setCoreShell(g_pCoreShell);
    }

	//box media item
    Sprite *bgjoyStick = Sprite::createWithSpriteFrameName("KgameWorld/life_bg_null.png");
    bgjoyStick->setPosition(ccp(200, 150.0f));
    bgjoyStick->setOpacity(80);
    bgjoyStick->setScale(1.0f);
    this->addChild(bgjoyStick, 0);
*/	
	
/*
    //KONIS -- phim ky nang phu           vong tron skill quanh mainskill
    KskillMenu = KuiMyMenu::menuWithItem(NULL, KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
    KskillMenu->setDialogPosition(Vec2(SKILL_M_OFFSET_X + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN,SKILL_M_OFFSET_Y));
    this->addChild(KskillMenu, ORDER_UI_DIALOD);
*/

/*
    CCRect CCRectZero;
    CCSize nchatsize = Size(320, 85);
    float nChatTempH = 10;

    Texture2D *bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));

    t_sprintf(nSprName, "%s", "\\ui\\chatlist\\chatbox.spr");
    g_StrLower(nSprName);

    Sprite *bgChat = NULL;
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo,TYPE_CONVER_ALL);
    if (bgCur)
    bgChat = Sprite::createWithTexture(bgCur);
    bgChat->setPosition(ccp(visibleSize.width / 2 - 10, 30));
    ParentNode_chat->addChild(bgChat);
    ccColor4B color_4 = ccc4(0, 0, 0, 0);
    CCLayerColor *MainChatSprite = CCLayerColor::create(color_4);//?????
    MainChatSprite->setAnchorPoint(ccp(0, 0));
    CCRectZero = CCRectMake(0, 0, nchatsize.width, 24);
    MainChatSprite->setContentSize(CCRectZero.size);
    MainChatSprite->setPosition(ccp(visibleSize.width / 2 - nchatsize.width / 2 - 7, bgChat->getPosition().y-10));
    ParentNode_chat->addChild(MainChatSprite, ORDER_UI_DIALOD + 1, CHAT_NODE_BGSPR);

	//khung chat
    chatLayer = KuiChatList::create(Size(380, 90), this, callfuncN_selector(KgameWorldVN::closeChatlistPad));
	chatLayer->setPosition(ccp(bgChat->getPosition().x - nchatsize.width - 190, bgChat->getPosition().y - 14));//layer khi an/hien
	chatLayer->_setPosition(ccp(bgChat->getPosition().x, bgChat->getPosition().y + 58)); //layer khi moi vao game
    ParentNode_chat->addChild(chatLayer, ORDER_UI_DIALOD, CHAT_NODE_CHATLIST); 

	//open box chat
    t_sprintf(nSprName, "%s", "\\ui\\chat\\nearby.spr");
    g_StrLower(nSprName);
    //if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
    Sprite *btn_normal_sprite = NULL;
    Sprite *btn_select_sprite = NULL;
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo,
                                        TYPE_CONVER_ALL);
    if (bgCur)
        btn_normal_sprite = Sprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo,
                                        TYPE_CONVER_ALL);
    if (bgCur)
        btn_select_sprite = Sprite::createWithTexture(bgCur);
    ChannelSpr = CCMenuItemSprite::create(btn_normal_sprite, btn_select_sprite, NULL, this,menu_selector(KgameWorldVN::playerfunCallback));
    ChannelSpr->setPosition(ccp(-32, 0));
    //ChannelSpr->setScale(1.4);
    //goi ham add equiment vao chatlist add obj,...
    //playerfunCallbackMain();


	//time h choi
	CCSprite *tiliSprite = CCSprite::createWithSpriteFrameName("KgameWorld/tili.png");
	tiliSprite->setAnchorPoint(ccp(0, 0));
	tiliSprite->setScaleX(1.1);
	tiliSprite->setScaleY(1.3);
	tiliSprite->setPosition(ccp(ChannelSpr->getPosition().x+75, -10));
	bgChat->addChild(tiliSprite); 

	Label* pExpTimeLimit = Label::createWithBMFont("fonts/font_11.fnt","0/0 0%");
	pExpTimeLimit->setColor(ccColor3B::GREEN);
	pExpTimeLimit->setPosition(ccp(tiliSprite->getContentSize().width / 2, tiliSprite->getContentSize().height / 2));
	tiliSprite->addChild(pExpTimeLimit);

    t_sprintf(nSprName, "%s", "\\ui\\chatlist\\expbar.spr");
    //t_sprintf(nSprName, "%s", "\\ui\\chatlist\\expbar_vn.png");

    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (bgCur)
	{
        pExp_spr = Sprite::createWithTexture(bgCur);
        pExp_spr->setAnchorPoint(ccp(0, 0));
        pExp_spr->setPosition(ccp(43,0));
		pExp_spr->setScaleY(2.0);
        bgChat->addChild(pExp_spr);

		pExpLabel = Label::createWithBMFont("fonts/font_14.fnt","0/0 0%");
		pExpLabel->setColor(ccColor3B::YELLOW);
        pExpLabel->setPosition(ccp(pExp_spr->getPosition().x + pExp_spr->getContentSize().width / 2, pExp_spr->getContentSize().height/2+3));
        bgChat->addChild(pExpLabel);
    }
	//nhap noi dung chat
    ui::Scale9Sprite *pBg = ui::Scale9Sprite::create();
    inputEditBox = ui::EditBox::create(CCSize(300, 20), pBg);
    const ccColor3B nfcolor = {255, 255, 255};
    if (inputEditBox) {
        inputEditBox->setPlaceHolder(translate(strCoreInfo["G_TEXT_INPUT_MSG"].c_str()).c_str());
        inputEditBox->setFontColor(nfcolor);
        inputEditBox->setFontName("fonts/font_14.fnt");
        inputEditBox->setFontSize(16);
        inputEditBox->setMaxLength(256);
        inputEditBox->setPosition(ccp(ChannelSpr->getContentSize().width + 115, bgChat->getPosition().y-12));
        inputEditBox->setInputMode(ui::EditBox::InputMode::ANY);
        inputEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
        MainChatSprite->addChild(inputEditBox, 3);
        inputEditBox->setDelegate(this);
    }
	//nut enter
    t_sprintf(nSprName, "%s", "\\ui\\chatlist\\btn_send.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur)
        btn_normal_sprite = Sprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur)
        btn_select_sprite = Sprite::createWithTexture(bgCur);
    CCMenuItemSprite *chatsendSpr = CCMenuItemSprite::create(btn_normal_sprite, btn_select_sprite,NULL, this, menu_selector(KgameWorldVN::onsendCallback));
    chatsendSpr->setPosition(ccp(MainChatSprite->getContentSize().width - btn_normal_sprite->getContentSize().width / 2 + 25, 0));


	//hide chat
	CCSprite* pHideChatNormal = CCSprite::createWithSpriteFrameName("KuiChatList/ChatListIcon-001.png");
	CCSprite* pHideChatSelected = CCSprite::createWithSpriteFrameName("KuiChatList/ChatListIcon-002.png");
	CCSprite* pHideChatDisabled = CCSprite::createWithSpriteFrameName("KuiChatList/ChatListIcon-003.png");
    CCMenuItemSprite * HideChatListMain = CCMenuItemSprite::create(pHideChatNormal, pHideChatSelected, pHideChatDisabled, this,menu_selector(KgameWorldVN::hideListBoxMenu));// hidechatCallback));
    HideChatListMain->setPosition(ccp(-72, 0));
    HideChatListMain->setScale(1.9f);
	
    CCMenu *pchatMenu = CCMenu::create(HideChatListMain, ChannelSpr, chatsendSpr, NULL);
    pchatMenu->setPosition(ccp(10, nChatTempH));
    MainChatSprite->addChild(pchatMenu, 2);


    plifeLabel = NULL;

	timeLabel = Label::createWithBMFont("fonts/font_16.fnt","00:00:00");
    timeLabel->setColor(Color3B::GREEN);  
    timeLabel->setPosition(ccp(origin.x + 150, origin.y + 30 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
	ParentNode_chat->addChild(timeLabel);

    // T?o sprite làm khung (outline) t? file "ui/battery_small.png"
	auto outlineSprite = CCSprite::createWithSpriteFrameName("KgameWorld/battery_small.png");
    outlineSprite->setPosition(Vec2(timeLabel->getPositionX() - 20, timeLabel->getPositionY() - 10));
    outlineSprite->setScaleX(1.2f);
    ParentNode_chat->addChild(outlineSprite,0);
         
    // L?y kích th??c c?a outline và xác ??nh vùng fill bên trong
    Size outlineSize = outlineSprite->getContentSize();
    float margin = 2.0f; // margin nh? ?? fill kh?ng che sát khung
    Size fillSize(outlineSize.width - 2 * margin, outlineSize.height - 2 * margin);
        
    // T?o sprite fill t? file "ui/white.png" (?nh tr?ng 1x1 pixel)
    auto fillSprite = Sprite::create("64x64.png");
    fillSprite->setColor(Color3B::GREEN);  // Tint màu xanh
    fillSprite->setTextureRect(Rect(0, 0, fillSize.width, fillSize.height));
        
    // T?o ProgressTimer s? d?ng fillSprite ?? hi?n th? ph?n fill theo ph?n tr?m
    _progressTimer = ProgressTimer::create(fillSprite);
    _progressTimer->setType(ProgressTimer::Type::BAR);
    _progressTimer->setMidpoint(Vec2(0, 0.5f));    // ?i?m b?t ??u fill: t? trái sang ph?i
    _progressTimer->setBarChangeRate(Vec2(1, 0));    // Ch? thay ??i theo chi?u ngang
    _progressTimer->setPercentage(100);             // Ban ??u ??y pin
        
     // ??t v? trí c?a ProgressTimer bên trong outline
    _progressTimer->setPosition(Vec2(margin + fillSize.width / 2, margin + fillSize.height / 2));
	_progressTimer->setScaleY(1.2f);
    // Thêm _progressTimer vào outline (v?i z-order am ?? fill n?m phía sau khung)
    outlineSprite->addChild(_progressTimer, -1);
           
    // ??t contentSize c?a BatteryIndicator theo kích th??c c?a outline
    outlineSprite->setContentSize(outlineSize);









    //add label exp by khanh
    int local_y = 120;
    _npcExpLabel = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel->setColor(Color3B::GREEN);
    _npcExpLabel->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel->setVisible(false);
    this->addChild(_npcExpLabel, 2);

    _npcExpLabel1 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel1->setColor(Color3B::GREEN);
    _npcExpLabel1->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel1->setVisible(false);
    this->addChild(_npcExpLabel1, 2);

    _npcExpLabel2 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel2->setColor(Color3B::GREEN);
    _npcExpLabel2->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel2->setVisible(false);
    this->addChild(_npcExpLabel2, 2);

    _npcExpLabel3 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel3->setColor(Color3B::GREEN);
    _npcExpLabel3->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel3->setVisible(false);
    this->addChild(_npcExpLabel3, 2);

    _npcExpLabel4 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel4->setColor(Color3B::GREEN);
    _npcExpLabel4->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel4->setVisible(false);
    this->addChild(_npcExpLabel4, 2);

*/
/*

    //=================================== KONIS ROLE AVATAR ===========================================
    nTopControlNode = KuiTopControlVN::create_();
    if(nTopControlNode) {
       auto currentPosition = nTopControlNode->getPosition();
       nTopControlNode->setPosition(currentPosition.x, currentPosition.y + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
       this->addChild(nTopControlNode, ORDER_UI_DIALOD, OBJ_NODE_COUNT);
    }
    //=================================== KONIS ROLE AVATAR ===========================================
	//===========Thanh trang thai buff================
    nSkillStateControlNode = KuiStateSkillControlVN::create_();
    ((KuiStateSkillControlVN *) nSkillStateControlNode)->setLayerVisible(false);
    this->addChild(nSkillStateControlNode, ORDER_UI_DIALOD, OBJ_NODE_COUNT);

    KIniFile pIni;

    if (pIni.Load(MINIMAP_INI_SMALL)) {
        pIni.GetInteger("MapRect", "Left", 0, (int *) &m_MapPos.x);
        pIni.GetInteger("MapRect", "Top", 0, (int *) &m_MapPos.y);
        pIni.GetInteger("MapRect", "Width", 0, (int *) &m_MapSize.cx);
        pIni.GetInteger("MapRect", "Height", 0, (int *) &m_MapSize.cy);
        int inOpen = false;
        pIni.GetInteger("shop", "shop_1", 0, &inOpen);

        pIni.Clear();
    }

    CCSize nMapSize;
    nMapSize.width = (float) m_MapSize.cx;
    nMapSize.height = (float) m_MapSize.cy;

    nMapStartLeft = (int) (visibleSize.width - nMapSize.width);
    nMapStartTop = 0;

*/
/*    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\guidebutton.spr");
    g_StrLower(nSprName);
    Texture2D *pHuo_1 = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                    &nSprInfo);
    Sprite *btn_normal_huo_1 = Sprite::createWithTexture(pHuo_1);
    pHuo_1 = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    Sprite *btn_select_huo_1 = Sprite::createWithTexture(pHuo_1);
    CCMenuItemSprite *pHuoDongSpr = CCMenuItemSprite::create(btn_normal_huo_1, btn_select_huo_1,
                                                             NULL, this, menu_selector(
                                                                     KgameWorldVN::huodongCallback));
    pHuoDongSpr->setScale(1.2);
    pHuoDongSpr->setPosition(ccp(0, -20));
    Sprite *btn_normal_Cave_1 = Sprite::create("ui/main/mountain.png");
    Sprite *btn_select_Cave_1 = Sprite::create("ui/main/mountain.png");

    btn_normal_Cave_1->setContentSize(Size(13.0f, 13.0f));
    btn_select_Cave_1->setContentSize(Size(13.0f, 13.0f));

    CCMenuItemSprite *pCaveSpr = CCMenuItemSprite::create(btn_normal_Cave_1, btn_select_Cave_1,
                                                          NULL, this, menu_selector(
                                                                  KgameWorldVN::caveCallback));
    pCaveSpr->setScale(2.0);
    pCaveSpr->setPosition(Vec2(0, -52));
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    Sprite *sprite_mapmax_normal = Sprite::create("ui/main/search.png");
    Sprite *sprite_mapmax_select = Sprite::create("ui/main/search.png");
    sprite_mapmax_normal->setContentSize(Size(13.0f, 13.0f));
    sprite_mapmax_select->setContentSize(Size(13.0f, 13.0f));

    CCMenuItemSprite *maxMapConfirm = CCMenuItemSprite::create(sprite_mapmax_normal, sprite_mapmax_select,
                                                               this, menu_selector(
                                                                       KgameWorldVN::maxmapCallBackFunc));
    maxMapConfirm->setPosition(Vec2(0, -84));
    maxMapConfirm->setScale(2.0);

    t_sprintf(nSprName, "%s", "\\spr\\Ui3\\arena\\ico.spr");
    g_StrLower(nSprName);
    Texture2D *pAuto_1 = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams,
                                                     &nSprInfo);
    Sprite *btn_normal_Auto_1;
    if (pAuto_1)
        btn_normal_Auto_1 = Sprite::createWithTexture(pAuto_1);
    pAuto_1 = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    Sprite *btn_select_Auto_1;
    if (pAuto_1)
        btn_select_Auto_1 = Sprite::createWithTexture(pAuto_1);

    CCMenuItemSprite *pAutoSpr = CCMenuItemSprite::create(btn_normal_Auto_1, btn_select_Auto_1,
                                                          NULL, this, menu_selector(
                                                                  KgameWorldVN::autoCallback_));
    pAutoSpr->setScale(1.3);
    pAutoSpr->setPosition(ccp(0, -116));*/
/*
	//huong dan hoat dong
	CCMenuItemImage* pHuoDongSpr = CCMenuItemImage::create("ui/tools/pHuo_1.png", "ui/tools/pHuo_2.png", "ui/tools/pHuo_3.png", this, menu_selector(KgameWorldVN::huodongCallback));
	pHuoDongSpr->setAnchorPoint(ccp(0, 0));
	pHuoDongSpr->setPosition(ccp(-25,-40)); 
	pHuoDongSpr->setScale(1.4f);
    Label * pHuoDongLabel = Label::createWithBMFont("fonts/font_11.fnt","");
	pHuoDongLabel->setString(CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_TOOLBAR_HOATDONG"));
	pHuoDongLabel->setColor(ccWHITE);
	pHuoDongLabel->setAnchorPoint(ccp(0.5, 0)); 
	pHuoDongLabel->setPosition(ccp(pHuoDongSpr->getContentSize().width / 2, pHuoDongSpr->getContentSize().height -pHuoDongSpr->getContentSize().height)); 
	pHuoDongLabel->setScale(0.7);
	pHuoDongSpr->addChild(pHuoDongLabel,1);

	//hang dong
	CCMenuItemImage* pCaveSpr = CCMenuItemImage::create("ui/tools/pCave_1.png", "ui/tools/pCave_2.png", "ui/tools/pCave_3.png", this, menu_selector(KgameWorldVN::caveCallback));
	pCaveSpr->setAnchorPoint(ccp(0, 0));
	pCaveSpr->setPosition(ccp(-25, -85)); 
	pCaveSpr->setScale(1.4f);
    Label * pCaveLabel = Label::createWithBMFont("fonts/font_11.fnt","");
	pCaveLabel->setString(CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_TOOLBAR_HANGDONG")); 
	pCaveLabel->setColor(ccWHITE);
	pCaveLabel->setAnchorPoint(ccp(0.5, 0)); 
	pCaveLabel->setPosition(ccp(pCaveSpr->getContentSize().width / 2, pCaveSpr->getContentSize().height -pCaveSpr->getContentSize().height)); 
	pCaveLabel->setScale(0.7);
	pCaveSpr->addChild(pCaveLabel,1);
	
	//auto
	CCMenuItemImage* pAutoSpr = CCMenuItemImage::create("ui/tools/pAuto_1.png", "ui/tools/pAuto_2.png", "ui/tools/pAuto_3.png", this, menu_selector(KgameWorldVN::autoCallback_));
	pAutoSpr->setAnchorPoint(ccp(0, 0));
	pAutoSpr->setPosition(ccp(-25,-130)); 
	pAutoSpr->setScale(1.5f);
    Label * pAutoLabel = Label::createWithBMFont("fonts/font_11.fnt",""); 
	pAutoLabel->setString("Auto");
	pAutoLabel->setColor(ccWHITE);
	pAutoLabel->setAnchorPoint(ccp(0.5, 0)); 
	pAutoLabel->setPosition(ccp(pAutoSpr->getContentSize().width / 2, pAutoSpr->getContentSize().height -pAutoSpr->getContentSize().height)); 
	pAutoLabel->setScale(0.7);
	pAutoSpr->addChild(pAutoLabel,1);

	//menu minimap
    pminMapMenu = MenuVN::create(pHuoDongSpr, pCaveSpr/*, maxMapConfirm//, pAutoSpr, NULL);
    pminMapMenu->setPosition(
            ccp(visibleSize.width - 150 + origin.x, visibleSize.height + origin.y));
    pminMapMenu->setAnchorPoint(CCPointMake(0, 0));
    ParentNode_minmap->addChild(pminMapMenu, 0, MINIMAP_NODE_MAXMAP);
    CCPoint nChatTempPos = MainChatSprite->getPosition();*/
/*
	// T?o m?t layer ?? qu?n ly Label
	//CCNode* labelLayer = CCNode::create();
	//this->addChild(labelLayer);

	// HuoDong Button
	CCSprite* pHuoDongNormal = CCSprite::createWithSpriteFrameName("toolbar/xephang.png");
	CCSprite* pHuoDongSelected = CCSprite::createWithSpriteFrameName("toolbar/xephang2.png");
	CCSprite* pHuoDongDisabled = CCSprite::createWithSpriteFrameName("toolbar/xephang2.png");
	
	CCMenuItemSprite* pHuoDongSpr = CCMenuItemSprite::create(pHuoDongNormal, pHuoDongSelected, pHuoDongDisabled, this, menu_selector(KgameWorldVN::huodongCallback));
	pHuoDongSpr->setScale(0.6f);
	pHuoDongSpr->setAnchorPoint(ccp(0, 0));
	pHuoDongSpr->setPosition(ccp(-25, -45));

	// Cave Button
	CCSprite* pCaveNormal = CCSprite::createWithSpriteFrameName("toolbar/hangdong.png");
	CCSprite* pCaveSelected = CCSprite::createWithSpriteFrameName("toolbar/hangdong2.png");	
	CCSprite* pCaveDisabled = CCSprite::createWithSpriteFrameName("toolbar/hangdong2.png");	
	
	CCMenuItemSprite* pCaveSpr = CCMenuItemSprite::create(pCaveNormal, pCaveSelected, pCaveDisabled, this, menu_selector(KgameWorldVN::caveCallback));
	pCaveSpr->setScale(0.8f);
	pCaveSpr->setAnchorPoint(ccp(0, 0));
	pCaveSpr->setPosition(ccp(-35, -95));

	// Auto Button
	CCSprite* pAutoNormal = CCSprite::createWithSpriteFrameName("toolbar/auto.png");
	CCSprite* pAutoSelected = CCSprite::createWithSpriteFrameName("toolbar/auto2.png");
	CCSprite* pAutoDisabled = CCSprite::createWithSpriteFrameName("toolbar/auto2.png");
	CCMenuItemSprite* pAutoSpr = CCMenuItemSprite::create(pAutoNormal, pAutoSelected, pAutoDisabled, this, menu_selector(KgameWorldVN::autoCallback_));
	pAutoSpr->setScale(0.4f);
	pAutoSpr->setAnchorPoint(ccp(0, 0)); 
	pAutoSpr->setPosition(ccp(-25, -130));

	// T?o menu ch?a các button 
	pminMapMenu = CCMenu::create(pHuoDongSpr, pCaveSpr, pAutoSpr, NULL);
	pminMapMenu->setPosition(ccp(visibleSize.width - 150 + origin.x, visibleSize.height + origin.y));
	pminMapMenu->setAnchorPoint(ccp(0, 0));
	ParentNode_minmap->addChild(pminMapMenu, 0, MINIMAP_NODE_MAXMAP);




/*
	Sprite* pHide_Normal = Sprite::createWithSpriteFrameName("toolbar/hide.png");
	Sprite* pHide_Selected = Sprite::createWithSpriteFrameName("toolbar/hide2.png");
    pHide_Normal->setContentSize(Size(25.0f, 30.0f));
    pHide_Selected->setContentSize(Size(25.0f, 30.0f));
    pHideMenu = CCMenuItemSprite::create(pHide_Normal, pHide_Selected,NULL, this, menu_selector(KgameWorldVN::hideItemCallback));
    pHideMenu->setScale(1.4, 1.4);
    pHideMenu->setPosition(ccp(visibleSize.width - 240 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, visibleSize.height - 30 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN*2));

 

    CCMenuItemImage *pUseModelItem;
    t_sprintf(nSprName, "%s", "\\ui\\attack\\model\\kind_z.spr");
    g_StrLower(nSprName);
    Texture2D *play = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (play) 
	{
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        Texture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);

        pUseModelItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                NULL,
                NULL, this, menu_selector(KgameWorldVN::ActiveAuto));
        pUseModelItem->setPosition(visibleSize.width - 140, visibleSize.height / 2 + 75);
    }
    //?????

	CCSprite* pPickItem_Normal = CCSprite::createWithSpriteFrameName("toolbar/nhatnhanh.png");
	CCSprite* pPickItem_Selected = CCSprite::createWithSpriteFrameName("toolbar/nhatnhanh2.png");
    CCMenuItemSprite* pPickItem = CCMenuItemSprite::create(pPickItem_Normal, pPickItem_Selected, this, menu_selector(KgameWorldVN::pickCallback));
	pPickItem->setScale(0.5f);
    pPickItem->setPosition(visibleSize.width / 2 + 210 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, 30 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);

	//thong bao loi moi
	pNotifyItem = NULL;
	CCSprite* pNotifyItem_Normal = CCSprite::createWithSpriteFrameName("toolbar/mess.png");
	CCSprite* pNotifyItem_Selected = CCSprite::createWithSpriteFrameName("toolbar/mess2.png");
	pNotifyItem = CCMenuItemSprite::create(pNotifyItem_Normal, pNotifyItem_Selected,this, menu_selector(KgameWorldVN::mMessageCallback)
	);
	pNotifyItem->setAnchorPoint(ccp(0, 0));
	pNotifyItem->setScale(0.9f);
	pNotifyItem->setPosition(ccp(visibleSize.width - 180, visibleSize.height / 2 - 80));
    pNotifyItem->setVisible(false);

	CCSprite* pHorse_Normal = CCSprite::createWithSpriteFrameName("toolbar/horse.png");
	CCSprite* pHorse_Selected = CCSprite::createWithSpriteFrameName("toolbar/horse2.png");
    pHorse_Normal->setContentSize(Size(40.0f, 40.0f)); 
    pHorse_Selected->setContentSize(Size(40.0f, 40.0f));
    MenuItemSprite* pHorseItem = CCMenuItemSprite::create(pHorse_Normal, pHorse_Selected,NULL, this, menu_selector(KgameWorldVN::mianHorseCallback));
    pHorseItem->setScale(1.5);
    pHorseItem->setPosition(visibleSize.width - 140, visibleSize.height / 2 + 10);

    pFixedMenu = MenuVN::create(pUseModelItem, pHorseItem, pHideMenu, pPickItem, pMainSkillItem,
                                pNotifyItem,
                                NULL); //maxMapConfirm,playersellItem,qianghItem,playerfunItem
    pFixedMenu->setPosition(ccp(origin.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    this->addChild(pFixedMenu, ORDER_UI_DIALOD);

    setattackSprInfo(0, 0, "");
*/
    g_ScenePlace.SetMapParam(SCENE_PLACE_MAP_ELEM_PIC | SCENE_PLACE_MAP_ELEM_CHARACTER |
                             SCENE_PLACE_MAP_ELEM_PARTNER, (m_MapSize.cx | (m_MapSize.cy << 16)));

    IR_UpdateTime();
    g_GameWorld = this;
/*
	//khung chat
    //mCurStatusChatList = false;
    sfunLayer = Kuiplayerfun::create(this,callfuncN_selector(KgameWorldVN::closeplayerfunPadCallback));
    sfunLayer->setPosition(0, chatLayer->getPositionY()+80);
    if (sfunLayer) 
	{
        //this->addChild(sfunLayer, ORDER_COUNT, OBJ_NODE_PLAYFUN);
        this->addChild(sfunLayer, ORDER_UI_DIALOD, OBJ_NODE_PLAYFUN);
        ((Kuiplayerfun *) sfunLayer)->_removeDelegate(false);//neu ko remove se chan touch di chuyen player
        sfunLayer->setVisible(false);
        m_playerfunPadIsOpen = false;
        //((Kuiplayerfun *) sfunLayer)->CreateListViewObj();
//        sfunLayer->setVisible(true);
//        m_playerfunPadIsOpen = true;
    }

    setchatCurChannel("CH_NEARBY");
    //setchatCurChannel("CH_WORLD");
    if (chatLayer)
        chatLayer->_setPlayerFun((Kuiplayerfun *) sfunLayer);
    //chatLayer->setVisible(true);
*/


    //CreateListViewObj();//tao listview chat moi

    //this->setScale(0.7f);
    //stopplayershopCallback(CLIENT_PLAYER_INDEX, "N");

    return true;
}


void KgameWorldVN::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags) 
{
    if (!g_GameWorld || !g_pClient /*|| !m_bIsPlayerInGame*/)
        return;

	if (bInBackground) return;

//if(!a) {
    //a=true;
//}
/*
	if (g_GameWorld) 
	{
        if (g_pCoreShell) 
		{
            if (nLoopCount > 2000000)
			{
                nLoopCount = 0;
                timerStart.Passed(1);
            }
            if (nLoopCount * 1000 <= timerStart.GetElapse() * 18) //FPS_GAME 18
			{
                g_pCoreShell->Breathe();
                ++nLoopCount;
            }

            if (nLoopCount * 1000 > timerStart.GetElapse() * 18) //FPS_GAME 18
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


    if (g_pCoreShell)
    {
        // Neu dang skip khung dau tien sau resume: chi reset counters, khong goi Breathe
        if (bSkipBreatheOnce)
        {
            nLoopCount        = 0;
            bSkipBreatheOnce  = false;
            // Dua moc thoi gian sang khung moi de tranh backlog
            timerStart.Start();
        }
        else
        {
            // Binh thuong: cho phep toi ?a MAX_BREATHE_LOOP lan goi Breathe moi frame
            const int MAX_BREATHE_LOOP = 128;
            int loopCount = 0;
            while (nLoopCount * 1000 <= timerStart.GetElapse() * 18 && loopCount < MAX_BREATHE_LOOP)
            {  
                g_pCoreShell->Breathe();
                ++nLoopCount;
                ++loopCount;
            }
        }

        // Phan sleep nh??ng CPU
        if (nLoopCount * 1000 > timerStart.GetElapse() * 18 || (nLoopCount >> 3))
        {
    #ifdef WIN32
            Sleep(1);
    #else
            usleep(1000);
    #endif
        }
    }






    BatchLable::GetInstance()->ClearAllSubLable();

    if (lifeBatchNode)
        lifeBatchNode->removeAllChildrenWithCleanup(true);
	
	//setBatchingEnabled(true)
	
    g_ScenePlace.Paint(); 
    g_ScenePlace.PaintMap(nMapStartLeft, nMapStartTop);
	
    g_fp.Activate();
    if (!b) {
        b = true;
        this->removeChildByTag(1009);
    }

}

void KgameWorldVN::DrawPrimitives_minmap(int nposX, int nposY, RECT pRc, std::string nJpaPath, int nbPicMapType) 
{
    if (!m_bIsPlayerInGame/* || !ParentNode_minmap */ /*|| m_NpcIndex <= 0 */|| !g_GameWorld)
        return;

    maxMapRc = pRc;
    _nbPicMapType = nbPicMapType;

    char nSprFileKey[64] = {0}, mjpgPath[256];
    t_sprintf(mjpgPath, "%s", nJpaPath.c_str());
    DWORD nFielpahtdwid = g_FileName2Id(mjpgPath);
    t_sprintf(nSprFileKey, "%u-%d", nFielpahtdwid, 0);

    if (maxMapPicPath != nJpaPath) //??????????
    {
        maxMapPicPath = nJpaPath; //??????????? ??
        Texture2D *nPicTexture = NULL;
        nPicTexture = _getinidata.getpicPath(mjpgPath, TYPE_CONVER_ALL);  //??????????????
    }

    int nMapidx = -1, nRoleMpsX = 0, nRoleMpsY = 0;
    g_ScenePlace.GetSceneFocus(nMapidx, nRoleMpsX, nRoleMpsY);
	
    if (!sminMapLayer) 
	{
        sminMapLayer = KuiMinMapVN::create(nFielpahtdwid, this, callfuncN_selector(
                KgameWorldVN::closeMinMapPadCallback));
        m_minMapPadIsOpen = true;
        auto currentPosition = sminMapLayer->getPosition();
        sminMapLayer->setPosition(currentPosition.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
        this->addChild(sminMapLayer, ORDER_UI_DIALOD, OBJ_NODE_NEW_MINMAP);
        return;
    }
    sminMapLayer->upDataMap(nRoleMpsX, nRoleMpsY, nMapidx, nFielpahtdwid);
}
//bat list chat
void KgameWorldVN::playerfunCallback(CCObject *pSender) 
{
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    if (sfunLayer) 
	{
        if (sfunLayer->isVisible())
			{
            nOpenUiState = BTN_ITME_NONE;
            m_playerfunPadIsOpen = false;
            ((Kuiplayerfun *) sfunLayer)->_removeDelegate(false);
            sfunLayer->setVisible(false);
            mCurStatusChatList = false;
        }
		else 
		{
            nOpenUiState = BTN_ITME_CHAT;
            m_playerfunPadIsOpen = true;
            ((Kuiplayerfun *) sfunLayer)->_removeDelegate(true);
            sfunLayer->setVisible(true);
            mCurStatusChatList = true;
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

    if (!sfunLayer) {
        mCurStatusChatList = true;
        sfunLayer = Kuiplayerfun::create(this, callfuncN_selector(KgameWorldVN::closeplayerfunPadCallback));

        if (!sfunLayer)
            return;

        m_playerfunPadIsOpen = true;
        this->addChild(sfunLayer, ORDER_UI_DIALOD, OBJ_NODE_PLAYFUN);
        nOpenUiState = BTN_ITME_CHAT;
    }


    ((Kuiplayerfun *) sfunLayer)->QueryAllChannel();
}


void KgameWorldVN::closeplayerfunPadCallback(CCNode *pNode) {//??????????????
    //m_playerfunPadIsOpen =false;
    nOpenUiState = BTN_ITME_NONE;

    if (sfunLayer) {
        m_playerfunPadIsOpen = false;
        mCurStatusChatList = false;
        ((Kuiplayerfun *) sfunLayer)->_removeDelegate(false);
        ((Kuiplayerfun *) sfunLayer)->setVisible(false);
    }
}


void KgameWorldVN::hideItemCallback(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (g_ScenePlace.GetClearMap())
        g_ScenePlace.SetClearMap(false);
    else
        g_ScenePlace.SetClearMap(true);

    if (pTopControlMenu) 
	{
        if (pTopControlMenu->isVisible()) 
		{
			Sprite*	pHideNormal = Sprite::createWithSpriteFrameName("toolbar/hide.png");
			Sprite*	pHideSelected = Sprite::createWithSpriteFrameName("toolbar/hide2.png");
			pHideNormal->setContentSize(Size(25.0f, 30.0f));
			pHideSelected->setContentSize(Size(25.0f, 30.0f));
		
		
            pHideMenu->setNormalImage(pHideNormal);
            pHideMenu->setSelectedImage(pHideSelected);
            pTopControlMenu->setVisible(false);
            pTopControlMenu->setTouchEnabled(false);
        }
		else 
		{
			Sprite*	pHideNormal = Sprite::createWithSpriteFrameName("toolbar/hide.png");
			Sprite*	pHideSelected = Sprite::createWithSpriteFrameName("toolbar/hide2.png");
			pHideNormal->setContentSize(Size(25.0f, 30.0f));
			pHideSelected->setContentSize(Size(25.0f, 30.0f));
			
            pHideMenu->setNormalImage(pHideSelected);
            pHideMenu->setSelectedImage(pHideNormal);
            pTopControlMenu->setVisible(true);
            pTopControlMenu->setTouchEnabled(true);
        }
    }
}

void KgameWorldVN::setchatDelegate(bool isYes) {
    if (chatLayer) {
        KuiChatList *nTempNode = (KuiChatList *) chatLayer;
        chatLayer->_removeDelegate(isYes);
        //printf("setchatDelegate");
    }
}


void KgameWorldVN::mOptionsCallback(CCObject *pSender) {
    if (m_escPadIsOpen) {
        m_escPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_ESC, true);
    }
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    CCLayer *sEscLayer = NULL;

    sEscLayer = KuiOptions::create(true, this,
                                     callfuncN_selector(KgameWorldVN::closeescPadCallback));

    if (!sEscLayer)
        return;

    m_escPadIsOpen = true;
    this->addChild(sEscLayer, ORDER_UI_DIALOD, OBJ_NODE_ESC);
    //if(g_pClient)
    //    g_pClient->Shutdown();
    return;
}


void KgameWorldVN::_quitGame(bool offOnline) {
    //KAutoCriticalSection AutoLock(m_OutGameLock);
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
    CCMessageBox("You pressed the close button. Windows Store Apps do not implement a close button.", "Alert");
#else
    {
        if (nAcclient) {
            m_bIsClientConnecting = false;
            nAcclient->setBufferEmpty();
            /*nAcclient->Shutdown();
			nAcclient->Cleanup();*/
        }

        if (g_pClient) {
            g_pClient->setKeyModel(1);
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
        _clientOperation = false;
        g_ReleaseCore();
		//ccMessageBox_new("Fix giai phong bo nho");
		CCTextureCache::sharedTextureCache()->removeUnusedTextures();
		//CCAnimationCache::sharedAnimationCache()->removeAllAnimation();
		CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();

        if (!offOnline) {
            CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
        }
 
    }

#endif
}


bool KgameWorldVN::CanOpenUI() {
    int m_countUIOpen = 0;

    if (m_RoleStatePadIsOpen)
        m_countUIOpen++;

    if (m_itemsPadIsOpen)
        m_countUIOpen++;

    /*if (m_itemExPadIsOpen)
		m_countUIOpen++;*/

    if (m_playerfunPadIsOpen)
        m_countUIOpen++;

    if (m_skilPadIsOpen)
        m_countUIOpen++;

    /*if (m_FriendPadIsOpen)
		m_countUIOpen++;*/

    if (m_taskPadIsOpen)
        m_countUIOpen++;

    if (m_teamPadIsOpen)
        m_countUIOpen++;

    if (m_tongPadIsOpen)
        m_countUIOpen++;

    if (m_escPadIsOpen)
        m_countUIOpen += 2;

    if (m_tradePadIsOpen)
        m_countUIOpen += 2;

    if (m_dyshopPadIsOpen)
        m_countUIOpen++;

    if (m_shopDialogPadIsOpen)
        m_countUIOpen++;

    if (m_storeboxPadIsOpen)
        m_countUIOpen++;

    if (m_npcshopPadIsOpen)
        m_countUIOpen++;

    if (m_givePadIsOpen)
        m_countUIOpen++;

    if (m_maxMapPadIsOpen)
        m_countUIOpen++;

    /*if (rankLayer)
		if (rankLayer->isOpen)
			m_countUIOpen++;

	if (SongJinSpr)
		if (SongJinSpr->isVisible())
			m_countUIOpen++;*/

    /*if (m_autoPadIsOpen)
			{
				CCLayer* autoLayer = (CCLayer*)pUILayer->getChildByTag(OBJ_NODE_AUTOPLAY);
				if (autoLayer)
					if (autoLayer->isVisible())
						m_countUIOpen++;
			}*/

    if (m_cavePadIsOpen)
        m_countUIOpen++;

    if (m_countUIOpen < 2)
        return true;
    return false;
}
//auto mo shop
bool KgameWorldVN::CheckOpenUI(int uiID) {
    switch (uiID) {
        case OBJ_NODE_NPCSHOP:
            return m_npcshopPadIsOpen;
        case OBJ_NODE_GIVE:
            return m_givePadIsOpen;
        case OBJ_NODE_TRADE:
            return m_tradePadIsOpen;
        case OBJ_NODE_ITEM:
            return m_itemsPadIsOpen;
        case OBJ_NODE_ITEMBOX_EX:
            return m_itemExPadIsOpen;
        case OBJ_NODE_STORE:
            return m_storeboxPadIsOpen;
        case OBJ_NODE_STATE:
            return m_RoleStatePadIsOpen;
        case OBJ_NODE_VIEW:
            return m_viewPadIsOpen;
        case OBJ_NODE_PLAYERSHOP:
            return m_tanweoPadIsOpen;
        case OBJ_NODE_DYSHOP:
            return m_dyshopPadIsOpen;
        case OBJ_NODE_NPCDIALOG:
            return m_NpcDialogPadIsOpen;
        case OBJ_NODE_TALKDIALOG_NEW:
            return m_talkDialogPadIsOpen_1;
        default:
            break;
    }
    return false;
}

//auto tu mo giao dien
void KgameWorldVN::CloseOpenUI(int uiID) {
	
    if (CheckOpenUI(uiID))
        this->removeChildByTag(uiID);

    switch (uiID) {
        case OBJ_NODE_NPCSHOP:
			nOpenUiState = BTN_ITME_NONE;
			m_npcshopPadIsOpen = false;
			KgameWorldVN::hidechatCallback(NULL);
			KgameWorldVN::hidechatCallback(NULL);		
            break;
        case OBJ_NODE_GIVE:
            m_givePadIsOpen = false;
            break;
        case OBJ_NODE_TRADE:
            m_tradePadIsOpen = false;
            break;
        case OBJ_NODE_ITEM:
            m_itemsPadIsOpen = false;
            break;
        case OBJ_NODE_ITEMBOX_EX:
            m_itemExPadIsOpen = false;
            break;
        case OBJ_NODE_STORE:
            m_storeboxPadIsOpen = false;
            break;
        case OBJ_NODE_STATE:
            m_RoleStatePadIsOpen = false;
            break;
        case OBJ_NODE_VIEW:
            m_viewPadIsOpen = false;
            break;
        case OBJ_NODE_PLAYERSHOP:
            m_playerSellPadIsOpen = false;
            break;
        case OBJ_NODE_DYSHOP:
            m_dyshopPadIsOpen = false;
            break;
        case OBJ_NODE_NPCDIALOG:
            m_NpcDialogPadIsOpen = false;
            break;
        case OBJ_NODE_TALKDIALOG_NEW:
            m_talkDialogPadIsOpen_1 = false;
        default:
            break;
    }
}

void KgameWorldVN::mItemsCallback(CCObject *pSender) {
    if (m_playerSellPadIsOpen || m_givePadIsOpen) {
        if (m_itemsPadIsOpen) {
            this->removeChildByTag(OBJ_NODE_ITEM, true);
            m_itemsPadIsOpen = false;
        }
        return;
    }

    if (m_itemsPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_ITEM, true);
        m_itemsPadIsOpen = false;
    }

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);


    CCLayer *sItemsLayer;//KuiItemVN hanh trang
    sItemsLayer = KuiItemVN::create(BTN_ITME_BAOFU, this,
                                    callfuncN_selector(KgameWorldVN::closeItemPadCallback), KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH);
    if (!sItemsLayer)
        return;
    ((KuiItemVN *) sItemsLayer)->setTouchModel(false);

    m_itemsPadIsOpen = true;
    this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}


void KgameWorldVN::setchatCurChannel(char *name) 
{
    if (!name) return;
    CCLOG("setchatCurChannel 1930: %s", name);
    m_nCurChannel = GetChannelIndex(name);
    CCLOG("m_nCurChannel 1930: %d", m_nCurChannel);
    if (ChannelSpr) {//
        Texture2D *bgCur = NULL;
        Sprite *btn_normal_sprite = NULL;
        Sprite *btn_select_sprite = NULL;
        char nSprName[128] = {0};
        int m_nWidth, m_nHeight, nFrams;
        SPRFRAMSINFO nSprInfo;
        ZeroMemory(&nSprInfo, sizeof(nSprInfo));
        if (strstr(name, "CH_NEARBY")) {//
            t_sprintf(nSprName, "%s", "\\ui\\chat\\nearby.spr");
        } else if (strstr(name, "CH_TEAM")) {//
            t_sprintf(nSprName, "%s", "\\ui\\chat\\team.spr");
        } else if (strstr(name, "CH_WORLD")) {//
            t_sprintf(nSprName, "%s", "\\ui\\chat\\world.spr");
        } else if (strstr(name, "CH_CITY")) {//-> bang
			t_sprintf(nSprName, "%s", "\\ui\\chat\\tong.spr");
			//t_sprintf(nSprName, "%s", "\\ui\\chat\\city.spr");
        } else if (strstr(name, "CH_TONG")) {//-> thong bao
           t_sprintf(nSprName, "%s", "\\ui\\chat\\nearby.spr");
        } else if (strstr(name, "CH_FACTION")) {//
            t_sprintf(nSprName, "%s", "\\ui\\chat\\faction.spr");
        } else if (strstr(name, "CH_JABBER")) {
            t_sprintf(nSprName, "%s", "\\ui\\chat\\private.spr");
        }
        g_GameWorld->getCurChannelName(name, nSprName);
        g_StrLower(nSprName);
        bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
        if (!bgCur) return;
        btn_normal_sprite = Sprite::createWithTexture(bgCur);
        ChannelSpr->setNormalImage(btn_normal_sprite);
        bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
        if (!bgCur) return;
        btn_select_sprite = Sprite::createWithTexture(bgCur);
        ChannelSpr->setSelectedImage(btn_select_sprite);
    }
}

void KgameWorldVN::hideListBoxMenu(CCObject *pSender) 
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
		LayerChatBoxMenu = KuiChatList::Chat_ListBoxMenu(this,callfuncN_selector(KgameWorldVN::closeChatlistPad));
		LayerChatBoxMenu->setPosition(ccp(chatLayer->getPositionX() + 70, chatLayer->getPositionY() + 140));
		ParentNode_chat->addChild(LayerChatBoxMenu, ORDER_UI_DIALOD, CHAT_NODE_CHATLIST);
	}
} 

void KgameWorldVN::hidechatCallback(CCObject *pSender) 
{
    if (__ui_model == UI_MODEL_CHUANQI) return;

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    //return;

    if (chatLayer) 
	{
        //static_cast<CCNode*>chatLayer->
        CCNode *nTempNode = (CCNode *) chatLayer;
        if (nTempNode->isVisible()) {
            chatLayer->_removeDelegate(false);
            nTempNode->setVisible(false);


        } 
		else 
		{
            chatLayer->_removeDelegate(true);
            nTempNode->setVisible(true);
        }
    }
	else
	{
        chatLayer = KuiChatList::create(Size(380, 90), this,callfuncN_selector(KgameWorldVN::closeChatlistPad));
        ParentNode_chat->addChild(chatLayer, ORDER_UI_DIALOD, CHAT_NODE_CHATLIST);
        if (chatLayer)
            chatLayer->_setPlayerFun((Kuiplayerfun *) sfunLayer);
    }
}

void KgameWorldVN::mSkillsCallback(CCObject *pSender) {//OBJ_NODE_SKILL

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (m_skilPadIsOpen)
        return;

    CCLayer *skillLayer = KuiskillVN::create(0, this, callfuncN_selector(
            KgameWorldVN::closeSkillPadCallback));
    m_skilPadIsOpen = true;
    this->addChild(skillLayer, ORDER_UI_DIALOD, OBJ_NODE_SKILL);
}

void KgameWorldVN::mQizCallback(CCObject *pSender) {
    if (!g_pCoreShell) return;

    if (g_pCoreShell->GetAutoplayid(true) ||
        Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode) {
        if (m_dyshopPadIsOpen)
            this->removeChildByTag(OBJ_NODE_DYSHOP, true);

        m_dyshopPadIsOpen = false;
        //ccMessageBox_new("???/??? ??,????????", nullptr, true);
        char str[128] = {0};
        t_sprintf(str, "%s", translate(strCoreInfo["G_DYN_SHOP_INVALID_OPEN"].c_str()).c_str());
        ccMessageBox_new(str, nullptr, true);
        return;
    }


    if (m_laotouPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_LAOTOU, true);
        m_laotouPadIsOpen = false;
    }
    if (m_npcshopPadIsOpen) {
        m_npcshopPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
    }

    if (m_givePadIsOpen) {
        m_givePadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_GIVE, true);
    }

    if (m_dyshopPadIsOpen)
        this->removeChildByTag(OBJ_NODE_DYSHOP, true);

    if (m_itemsPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_ITEM, true);
        m_itemsPadIsOpen = false;
    }

    BuySellInfo nShopInfo;
    nShopInfo.Clear();
    nShopInfo.m_nPriceType = 0;
    nShopInfo.m_SubWorldID = 0;


    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    nOpenUiState = BTN_ITME_SHOP;

    /*CCLayer* sItemsLayer;
	sItemsLayer = KuiItemVN::create(nOpenUiState, this, callfuncN_selector(KgameWorldVN::closeItemPadCallback));
	((KuiItemVN*)sItemsLayer)->setTouchModel(false);

	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);*/

    CCLayer *dyshopLayer = KuiDynamicShopVN::create(&nShopInfo, this, callfuncN_selector(
            KgameWorldVN::closeDyshopPadCallback));
    auto currentPosition = dyshopLayer->getPosition();
    dyshopLayer->setPosition(currentPosition.x, currentPosition.y + 20);
    this->addChild(dyshopLayer, ORDER_UI_DIALOD, OBJ_NODE_DYSHOP);

    m_dyshopPadIsOpen = true;


    //CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
    //((KuiItem_New*)sItemsLayer)->setTouchModel(false);



}

void KgameWorldVN::UpdateItem(KUiObjAtRegion *pItem, int bAdd) {
    /*KuiItem *ItemPad = NULL;
	ItemPad = (KuiItem *)this->getChildByTag(OBJ_NODE_ITEM);
	if (ItemPad)
		ItemPad->UpdateItem(pItem, bAdd);*/

    /*KuiItem_New *ItemPad_n = NULL;
		ItemPad_n = (KuiItem_New *)this->getChildByTag(OBJ_NODE_ITEM);
		if (ItemPad_n)
			ItemPad_n->UpdateItem(pItem, bAdd);*/

    KuiItemVN *ItemPad = NULL;
    ItemPad = (KuiItemVN *) this->getChildByTag(OBJ_NODE_ITEM);
    if (ItemPad)
    {
        ItemPad->UpdateItem(pItem, bAdd);
        CCLOG("KgameWorldVN::UpdateItem 2235");
    }



    KuiSellItem *sItemPad = NULL;
    // if (m_playerSellPadIsOpen)
    sItemPad = (KuiSellItem *) this->getChildByTag(OBJ_NODE_ITEM_SELL);
    if (sItemPad)
    {
        sItemPad->UpdateItem(pItem, bAdd);
        CCLOG("KgameWorldVN::UpdateItem 2246");
    }



    //KuiGive_New *sGivePad=NULL;
    ////if (m_givePadIsOpen)
    //sGivePad  = (KuiGive_New *)this->getChildByTag(OBJ_NODE_GIVE);
    //if (sGivePad)
    //	sGivePad->UpdateItem(pItem,bAdd);

    KuiPlayerTradeVN *stradePad = NULL;//giao dich
    stradePad = (KuiPlayerTradeVN *) this->getChildByTag(OBJ_NODE_TRADE);
    if (stradePad)
    {
        stradePad->UpdateItem(pItem, bAdd);
        CCLOG("KgameWorldVN::UpdateItem 2261");
    }



    //KuiCompoundItem *scomPad=NULL;
    ////if (m_givePadIsOpen)
    //scomPad  = (KuiCompoundItem *)this->getChildByTag(OBJ_NODE_COM);
    //if (scomPad)
    //	scomPad->UpdateItem(pItem,bAdd);
    ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->TempUpdataImmediacy();
}


//kich hoat treo may
void KgameWorldVN::ActiveAuto(CCObject *pSender) 
{
    if (!pSender) return;
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (pSender) 
	{
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, pNode->getPosition().y + origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                            callfunc_selector(KgameWorldVN::buttonFinish)),NULL));
    }
    int autoVer = g_pCoreShell->GetAutoplayid();

    if (autoVer > 0)
        autoVer = 1;
    else
        autoVer = 0;

    CCLayer *autoLayer = NULL;
    autoLayer = (CCLayer *) this->getChildByTag(OBJ_NODE_AUTOPLAY);

    if (!autoLayer)
	{
        autoCallback_(NULL);
        autoLayer = (CCLayer *) this->getChildByTag(OBJ_NODE_AUTOPLAY);
        if (!autoLayer) return;
    }

    //Bat auto khi vao game
    if (autoVer <= 0)
        ((KuiAutoPlay *) autoLayer)->setAutoPlay(false);
    else
        ((KuiAutoPlay *) autoLayer)->setAutoPlay(true);

}

void KgameWorldVN::openNpcshop(int nshopidx) {
    if (m_NpcDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
        m_NpcDialogPadIsOpen = false;
    }

    if (m_talkDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
        m_talkDialogPadIsOpen = false;
    }

    if (m_npcshopPadIsOpen)
        this->removeChildByTag(OBJ_NODE_NPCSHOP, true);

    if (m_itemsPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_ITEM, true);
        m_itemsPadIsOpen = false;
    }

    nOpenUiState = BTN_ITME_SHOP;
    CCLayer *sItemsLayer = KuiItemVN::create(BTN_ITME_BAOFU, this, callfuncN_selector(
            KgameWorldVN::closeItemPadCallback), KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH);
    ((KuiItemVN *) sItemsLayer)->setTouchModel(false);


    CCLayer *snpcshopDialogLayer = KuiShopVN::create(nshopidx, this, callfuncN_selector(
            KgameWorldVN::NpcshopPadCallback));
    this->addChild(snpcshopDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_NPCSHOP);
    m_npcshopPadIsOpen = true;

    //CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
    //((KuiItem_New*)sItemsLayer)->setTouchModel(false);
    m_itemsPadIsOpen = true;
    this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);

}


void KgameWorldVN::mRoleStatusCallback(CCObject *pSender) {
    CCLOG("nhan thong tin 2360");
    if (m_RoleStatePadIsOpen) {
        this->removeChildByTag(OBJ_NODE_STATE, true);
        //return;
    }

    if (chatLayer) {
        CCNode *nTempNode = (CCNode *) chatLayer;
        if (nTempNode->isVisible()) {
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

    CCLayer *sRoleStateLayer = KuiRoleStateVN::create("", this, callfuncN_selector(
            KgameWorldVN::closeRolePadCallback), KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH);
    m_RoleStatePadIsOpen = true;
    //sRoleStateLayer->setAnchorPoint(Vec2(KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    this->addChild(sRoleStateLayer, ORDER_UI_DIALOD, OBJ_NODE_STATE);
}

void KgameWorldVN::mTaskCallback(CCObject *pSender) {
    if (m_taskPadIsOpen) 
	{
        m_taskPadIsOpen = false;
		//((Kuitasktrace *)taskTraceNode)->setCurVisible(false);
        this->removeChildByTag(OBJ_NODE_TASK, true);
		return;
    }
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLayer *sTaskExLayer = KuiTaskInfoVN::create("", this, callfuncN_selector(KgameWorldVN::closetaskPadCallback));
    m_taskPadIsOpen = true;
    this->addChild(sTaskExLayer, ORDER_UI_DIALOD, OBJ_NODE_TASK);	
	//((Kuitasktrace *)taskTraceNode)->setCurVisible(true);	
}

void KgameWorldVN::mTeamCallback(CCObject *pSender) {
    if (m_teamPadIsOpen)
        return;
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLayer *sTeamLayer = KuiTeamVN::create("", this,
                                            callfuncN_selector(KgameWorldVN::closeTeamPadCallback));
    m_teamPadIsOpen = true;
    this->addChild(sTeamLayer, ORDER_UI_DIALOD, OBJ_NODE_TEAM);
}

void KgameWorldVN::OpenSelNpcDialog(int nTargetIndex, int nRelation) {
    if (nTargetIndex <= 0 || nTargetIndex >= MAX_NPC) return;
    //closeDialog();
	
	if (m_npcSelPadIsOpen)
	{
		m_npcSelPadIsOpen = false;
		this->removeChildByTag(OBJ_NODE_NPC_SEL, true);
	}
    CCLayer *sPlayerSelLayer = KuiPlayerSelFunVN::create(Npc[nTargetIndex].Name, nTargetIndex,
                                                         nRelation, this, callfuncN_selector(
                                                                 KgameWorldVN::closeNpcselPadCallback));
    m_npcSelPadIsOpen = true;
	
    this->addChild(sPlayerSelLayer, ORDER_UI_DIALOD, OBJ_NODE_NPC_SEL);
    //setDialogEnble(false);//vo hieu hoa nut bam
}

void KgameWorldVN::maxmapCallBackFunc(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLOG("open Min Map KgameWorld.cpp 2349");

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
	{
		ccMessageBox_new("Ban dang buon ban khong the mo ban do!");
		return;
	}

    if (m_NpcDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
        m_NpcDialogPadIsOpen = false;
    }
    if (m_talkDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
        m_talkDialogPadIsOpen = false;
    }

    if (m_storeboxPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_STORE, true);
        m_storeboxPadIsOpen = false;
    }

    if (m_movemapPadIsOpen)
        this->removeChildByTag(OBJ_NODE_MOVEMAP, true);

    if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
        return;

    if (chatLayer) {
        CCNode *nTempNode = (CCNode *) chatLayer;
        if (nTempNode->isVisible()) {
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

    if (m_maxMapPadIsOpen) 
	{
		if (KskillMenu)
			KskillMenu->setTouchEnabled(true);
		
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
    CCLayer *maxmapLayer = KuiMaxMapVN::create("MaxMapVN", this, callfuncN_selector(
            KgameWorldVN::closeMaxMapPadFunc));//KuiMaxMapVN
    this->addChild(maxmapLayer, ORDER_UI_DIALOD, OBJ_NODE_MAXMAP);

    //	if (sminMapLayer)
    //	( (KuiMinMap*) sminMapLayer)->setMaxNode(this->getChildByTag(OBJ_NODE_MAXMAP));

    m_maxMapPadIsOpen = true;
}

void KgameWorldVN::setIsPaint(bool ver) {

    if (ver) {
        _nReconnectTime = 0;
        return;
    }


    if (_nReconnectTime >= RECONTNET_TIME) {//???? ???? 10?? ????? ????
        _nReconnectTime = 0;
        _clientOperation = false;
        _openAutoPlyer = CHAT_SYNSERVER_TIME * 2;
        m_bIsClientConnecting = false;
        Reconnect();
    } else
        _nReconnectTime++;
}


void KgameWorldVN::Reconnect() {
    cleanClient();
    // g_ScenePlace.setIsPaint(true);
    KuiWarnInfoVN *nTempNode = (KuiWarnInfoVN *) this->getChildByTag(OBJ_NODE_WARNING);
    if (nTempNode && nTempNode->getShowKind() == 2) //???????  ?????
    {
        if (!m_bIsClientConnecting)  //????????????? ??????????
            nTempNode->sendAccInfoToRelink();

        return;
    }
    //?????????? ????????
    closeDialog(true);

    if (_ItemImmediaBoxLayer)
        _ItemImmediaBoxLayer->clearItemData();
    //cleanClient(); //????? g_pClient??? ?????????

    this->removeChildByTag(OBJ_NODE_WARNING, true);

    this->addChild(KuiWarnInfoVN::ccMessageBox_new(".....", "warning", 2), ORDER_UI_DIALOD,
                   OBJ_NODE_WARNING);
}


void KgameWorldVN::cleanClient() {

    //KAutoCriticalSection AutoLock(m_OutGameLock);
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
    CCMessageBox("You pressed the close button. Windows Store Apps do not implement a close button.", "Alert");
#else
    {
        if (nAcclient) {
            m_bIsClientConnecting = false;
            nAcclient->setBufferEmpty();
            /*nAcclient->Shutdown();
				nAcclient->Cleanup();*/
        }

        if (g_pClient) {
            g_pClient->setKeyModel(1);
            g_pClient->setBreakTheead(true);

            //if (!offOnline)
            //m_bIsPlayerInGame = false;

            m_bIsGameSevConnecting = false;
            g_pClient->setBufferEmpty();
            g_pClient->Cleanup();
        }
        //setIsPaint(false);
        //	nPlaceId = -1;
        //	nNativePlaceId = -1;
        //	_clientOperation = false;
        //	g_ReleaseCore();
        //	CCTextureCache::sharedTextureCache()->removeUnusedTextures();
        //	CCAnimationCache::sharedAnimationCache()->removeAllAnimation();
        //	SpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();



    }

#endif
}

//Open auto
/*void KgameWorldVN::autoCallback_(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

//    if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_isGm) {
//        Director *director = Director::getInstance();
//        if (director) {
//            if (director->isDisplayStats())
//                director->setDisplayStats(false);
//            else
//                director->setDisplayStats(true);
//        }
//    }


    if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
        return;

    CCLayer *autoLayer = (CCLayer *) this->getChildByTag(OBJ_NODE_AUTOPLAY); //NULL;
    if (m_autoPadIsOpen)
    {
        //autoLayer = (CCLayer *) this->getChildByTag(OBJ_NODE_AUTOPLAY);
        if (autoLayer) 
		{
            if (!pSender) return;
//            if (autoLayer->isVisible()) {//????
//                ((KuiAutoPlay *) autoLayer)->_removeDelegate(false);
//                autoLayer->setVisible(false);
//            } else {//???
//                ((KuiAutoPlay *) autoLayer)->_removeDelegate(true);
//                autoLayer->setVisible(true);
//            }
//            return;
        }
    }

    autoLayer = KuiAutoPlay::create("", this, callfuncN_selector(KgameWorldVN::autoPadCallback));
    this->addChild(autoLayer, ORDER_UI_DIALOD, OBJ_NODE_AUTOPLAY);
    m_autoPadIsOpen = true;
    //???????? ??????????
    if (!pSender && autoLayer) 
	{
        if (autoLayer->isVisible()) 
		{//????
            ((KuiAutoPlay *) autoLayer)->_removeDelegate(false);
            autoLayer->setVisible(false);
        }
		else 
		{//???
            ((KuiAutoPlay *) autoLayer)->_removeDelegate(true);
            autoLayer->setVisible(true);
        }
        //???????
        //((KuiAutoPlay_MrTuan*)autoLayer)->OpenAutoPlay();
    }
    return;
}*/

//打开助手面板
void KgameWorldVN::autoCallback_(CCObject* pSender)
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

	autoLayer = KuiAutoPlay::create("", this, callfuncN_selector(KgameWorldVN::autoPadCallback));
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


void KgameWorldVN::mFactionCallback(CCObject *pSender) {
    if (m_laotouPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_LAOTOU, true);
        m_laotouPadIsOpen = false;
    }

    if (m_givePadIsOpen) {
        m_givePadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_GIVE, true);
    }

    if (m_tongPadIsOpen) {
        m_tongPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_TONG, true);
        return;
    }
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLayer *sTongLayer = KuiTongInfoVN::create(this, callfuncN_selector(
            KgameWorldVN::closeTongPadCallback));
    //sTongLayer->setScale(0.8);
    m_tongPadIsOpen = true;
    this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_TONG);

}

void KgameWorldVN::mFriendCallback(CCObject *pSender) {
    if (m_FriendPadIsOpen) {
        m_FriendPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_FRIEND, true);
        return;
    }

    CCLayer *sTaskExLayer = KuiFriendListVN::create(this, callfuncN_selector(
            KgameWorldVN::closeFriendCallback));

    if (!sTaskExLayer)
        return;

    m_FriendPadIsOpen = true;
    this->addChild(sTaskExLayer, ORDER_UI_DIALOD, OBJ_NODE_FRIEND);
}

void KgameWorldVN::closeFriendCallback(CCNode *pNode) {
    m_FriendPadIsOpen = false;
}

void KgameWorldVN::mSelectNPCCallback(CCObject *pSender) {
//	int nTargetNpc = NpcAI.GetNearestObj(Player[CLIENT_PLAYER_INDEX].m_nIndex);

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (pSender) {
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + 23 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 5,
                                           pNode->getPosition().y + origin.y +
                                           visibleSize.height / 2));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                                               callfunc_selector(
                                                                                       KgameWorldVN::buttonFinish)),
                                                            NULL));
    }

    int nTargetIdx = NpcAI.GetNearestCharacter(relation_dialog, Player[CLIENT_PLAYER_INDEX].m_nIndex);
    if (nTargetIdx > 0) {

        int x = 0, y = 0, map = 0;

        //SubWorld[Npc[nTargetIdx].m_SubWorldIndex].NewMap2Mps(Npc[nTargetIdx].m_RegionIndex, Npc[nTargetIdx].m_MapX, Npc[nTargetIdx].m_MapY, Npc[nTargetIdx].m_OffX, Npc[nTargetIdx].m_OffY, &x, &y);
        Npc[nTargetIdx].GetMpsPos(&x, &y, &map);
        SubWorld[Npc[nTargetIdx].m_SubWorldIndex].GetLocalPositionByMps(x, y, 0);
        //Npc[nTargetIdx].GetMpsPos(&npcMpsX, &npcMpsY, &Mmap);

        if (g_pCoreShell)
            g_pCoreShell->GotoWhere(x, y, 0);

        g_pCoreShell->LockSomeoneAction(nTargetIdx);
        return;
    }
    //int nTargetIdx = NpcAI.GetNearestObject(Player[CLIENT_PLAYER_INDEX].m_nIndex);
}

/*AutoVN*/
void KgameWorldVN::PostGameMessage(DWORD dwID, int cost, char *Buffer, int nLen, int nItemDwIdx) {
    int nUseMana = 0;
    int nUseMoney = 0;
    int nUseLevel = 0;
    int nMoney = 10, nLevel = 10, nMana = 100, nFullMana = 100;
    int nForBitChat = 0;
    CCLOG("PostGameMessage Buffer 2796: dwID: %d-%s-nItemDwIdx: %d", dwID, Buffer, nItemDwIdx);
    //t_sprintf(Buffer, "%s[U]", Buffer);
    CCLOG("Auto Send Chat Buffer 2798: %s", Buffer);
    //UpdateXXXNumber(nMana, nFullMana);  //? ?? ??????????
    if (g_pCoreShell) {
        KUiPlayerRuntimeInfo Info;
        memset(&Info, 0, sizeof(KUiPlayerRuntimeInfo));
        g_pCoreShell->GetGameData(GDI_PLAYER_RT_INFO, (unsigned long) &Info, 0);
        nMana = max(Info.nMana, 0);
        nFullMana = max(Info.nManaFull, 0);

        //UpdateRuntimeAttribute(nMoney, nLevel,nForBitChat);//? ????? ???  ????????
        KUiPlayerAttribute _Info;
        memset(&_Info, 0, sizeof(KUiPlayerAttribute));
        g_pCoreShell->GetGameData(GDI_PLAYER_RT_ATTRIBUTE, (unsigned long) &_Info, 0);
        nMoney = _Info.nMoney;  //?????
        nLevel = _Info.nLevel;  //?????
        nForBitChat = _Info.nForBitChat;
    }

    int nRet = IsHasCost(cost, nMoney, nLevel, nMana, nFullMana, nUseMoney, nUseLevel, nUseMana);
    bool bSend = !nRet;
    char szSystem[256] = {0};
    if (!bSend) {
        if (nRet == 2 && nUseLevel > 0)
            t_sprintf(szSystem, "%s", translate(strCoreInfo["Chat_Level_Error"].c_str()).c_str(),nUseLevel);

        if (nRet == 1 && nUseMoney > 0)
            t_sprintf(szSystem, "%s", translate(strCoreInfo["Chat_Money_Error"].c_str()).c_str(),nUseMoney);

        if (nRet == 3 && nUseMana > 0)
            t_sprintf(szSystem, "%s", translate(strCoreInfo["Chat_Mana_Error"].c_str()).c_str(),nUseMana);
    } else {
        if (nUseMoney > 0)
            t_sprintf(szSystem, "%s", translate(strCoreInfo["Chat_Money_OK"].c_str()).c_str(),nUseMoney);
        if (nUseMana > 0)
            t_sprintf(szSystem, "%s", translate(strCoreInfo["Chat_Mana_OK"].c_str()).c_str(),nUseMana);
    }
    //??????????
    if (bSend)
    {
        //OnDirectSendChannelMessage(dwID, cost, Buffer, nLen, nItemDwIdx);    ///???????????????????
        int nMsgLength = 0;
        //auto send chat auto gui tin nhan
        t_sprintf(Buffer, "%s", Buffer);
        //nChannelID = 2;//7 la mon phai
        nMsgLength = strlen(Buffer);
        ((Kuiplayerfun*)sfunLayer)->PushChannelData(dwID, Buffer, nMsgLength + 3);
        //OnSendChannelMessage(dwID, Buffer, nMsgLength + 3);
    }
    else if (szSystem[0] && chatLayer) //??????????
    {
        chatLayer->addmsg((char *) strCoreInfo["G_MESSAGE_SYSTEM_TONGZHI_HEAD"].c_str(), szSystem);
    }
}

void KgameWorldVN::mMessageCallback(CCObject *pSender) 
{
    if (m_talkDialogPadIsOpen_1)
        return;

    if (m_messageQueue.size() <= 0) // have no messsage
    {
        pNotifyItem->setVisible(false);
        return;
    }

    char agree[64] = {0};
    char refuse[64] = {0};

    t_sprintf(agree, "%s", strCoreInfo["Btn_Agree"].c_str());   //fix by tuanln
    t_sprintf(refuse, "%s", strCoreInfo["Btn_Refuse"].c_str());

    CCLayer *sDialogLayer_1 = KuiTalkDialog1VN::createVN(m_messageQueue.front().pContent,
                                                         agree,
                                                         refuse,
                                                         m_messageQueue.front().nKind, this,
                                                         callfuncN_selector(
                                                                 KgameWorldVN::closeNewDialogPadCallback),
                                                         m_messageQueue.front().nParam,
                                                         m_messageQueue.front().strParam);
    this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);
    m_talkDialogPadIsOpen_1 = true;

    m_messageQueue.pop_front();

    pNotifyItem->setVisible(m_messageQueue.size());
}

void KgameWorldVN::saveMessage(char *pContent, int nKind, unsigned int nParam, char *strParam) {
    if (nKind < 0 && nParam < 0)
        return;
    NotifyMessage temp;
    if (pContent)
        strcpy(temp.pContent, pContent);
    temp.nKind = nKind;
    temp.nParam = nParam;
    if (strParam)
        strcpy(temp.strParam, strParam);
    if (m_messageQueue.size() >= 5) {
        m_messageQueue.pop_front();
    }
    m_messageQueue.push_back(temp);

    pNotifyItem->setVisible(m_messageQueue.size());
}

bool KgameWorldVN::AMessageArrival(KSystemMessage *pMsg, void *pParam)  // ???????
{
	//包袱空间不足bf!!
    CCLOG("KgameWorldVN::AMessageArrival: %s",G2U(pMsg->szMessage).c_str()); 
    if (pMsg == NULL || this == NULL || (pMsg->byParamSize != 0 && pParam == NULL))
        return false;
    //sMsg.eType = SMT_TEAM;
    //sMsg.byConfirmType = SMCT_UI_TEAM_INVITE;

    switch (pMsg->eType) {
        case SMT_FRIEND:
            CCLOG("SMT_FRIEND");
            switch (pMsg->byConfirmType) {
                case SMCT_CLICK: {
                    if (chatLayer)
                        chatLayer->addmsg((char *) translate(strCoreInfo["G_MESSAGE_SYSTEM_FRIEND_HEAD"].c_str()).c_str(), pMsg->szMessage);
                    if(sfunLayer)
                    {
                        //g_GameWorld->pListView_all_main

                    }
                }
                    break;

                case SMCT_UI_INTERVIEW: {
                    if (chatLayer)
                        chatLayer->addmsg((char *) translate(strCoreInfo["G_MESSAGE_SYSTEM_FRIEND_HEAD"].c_str()).c_str(),pMsg->szMessage);
                }
                    break;

                case SMCT_UI_FRIEND_INVITE: {
                    KUiPlayerItem *nTempTong = (KUiPlayerItem *) pParam;
                    if (!nTempTong) break;

                    this->saveMessage(pMsg->szMessage, SMCT_UI_FRIEND_INVITE, nTempTong->nIndex, nTempTong->Name);
                }
                    break;
            }
            break;
        case SMT_CLIQUE: {
            CCLOG("SMT_CLIQUE");
            switch (pMsg->byConfirmType) {
                case SMCT_UI_TONG_JOIN_APPLY: {
                    KUiPlayerItem *nTempTong = (KUiPlayerItem *) pParam;
                    if (!nTempTong) break;
                    if (__isAutoAddTong) {
                        g_pCoreShell->TongOperation(GTOI_TONG_JOIN_REPLY, nTempTong->nIndex, true,
                                                    0, nTempTong->Name);
                        break;
                    }
                    this->saveMessage(pMsg->szMessage, SMCT_UI_TONG_JOIN_APPLY, nTempTong->nIndex,
                                      nTempTong->Name);
                    /*if (m_talkDialogPadIsOpen_1) break;
			m_talkDialogPadIsOpen_1 = true;
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "????????", "???????", SMCT_UI_TONG_JOIN_APPLY, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTempTong->nIndex, nTempTong->Name);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);*/
                }
                case SMCT_UI_TONG_JOIN_INVITE: {
                    KUiPlayerItem *nTempTong = (KUiPlayerItem *) pParam;
                    if (!nTempTong) break;
                    this->saveMessage(pMsg->szMessage, SMCT_UI_TONG_JOIN_INVITE, nTempTong->nIndex,
                                      nTempTong->Name);
                    /*if (m_talkDialogPadIsOpen_1) break;
			m_talkDialogPadIsOpen_1 = true;
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "????????", "???????", SMCT_UI_TONG_JOIN_APPLY, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTempTong->nIndex, nTempTong->Name);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);*/
                }
                    break;
                default:
                    break;
            }
        }
            break;
        case SMT_TEAM: {
            CCLOG("SMT_TEAM");
            switch (pMsg->byConfirmType) {
                case SMCT_UI_TEAM: {
                    int nMsgLength = strlen(pMsg->szMessage);
                    nMsgLength = FilterTextColor(pMsg->szMessage, nMsgLength);
                    if (chatLayer)
                        chatLayer->addmsg((char *) translate(
                                                  strCoreInfo["G_MESSAGE_SYSTEM_TEAM_HEAD"].c_str()).c_str(),
                                          pMsg->szMessage);
                }
                    break;
                case SMCT_UI_TEAM_APPLY: {
                    if (m_talkDialogPadIsOpen_1) break;
                    //						this->removeChildByTag(OBJ_NODE_TALKDIALOG_NEW,true);
                    unsigned int nTarNpcDwid = 0;
                    KUiPlayerItem *nTempTeam = (KUiPlayerItem *) pParam;
                    if (nTempTeam) {
                        nTarNpcDwid = nTempTeam->uId;
                    }
                    this->saveMessage(pMsg->szMessage, SMCT_UI_TEAM_APPLY, nTarNpcDwid);
                    /*m_talkDialogPadIsOpen_1 = true;
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "????????", "???????", SMCT_UI_TEAM_APPLY, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarNpcDwid);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);*/
                }
                    break;
                case SMCT_UI_TEAM_INVITE: {
                    if (m_talkDialogPadIsOpen_1) break;
                    //						this->removeChildByTag(OBJ_NODE_TALKDIALOG_NEW,true);
                    int nTarPlaerindex = 0;
                    KUiPlayerItem *nTempTeam = (KUiPlayerItem *) pParam;
                    if (nTempTeam) {
                        nTarPlaerindex = nTempTeam->nIndex;
                    }
                    this->saveMessage(pMsg->szMessage, SMCT_UI_TEAM_INVITE, nTarPlaerindex);
                    /*m_talkDialogPadIsOpen_1 = true;
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "????????", "???????", SMCT_UI_TEAM_INVITE, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarPlaerindex);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);*/
                }
                    break;
                default:
                    break;
            }
        }
            break;
        case SMT_NORMAL: {
            CCLOG("SMT_NORMAL");
        }
        case SMT_SYSTEM: {
            CCLOG("SMT_SYSTEM");
            switch (pMsg->byConfirmType) {
                case SMCT_UI_TRADE: {
                    CCLOG("SMCT_UI_TRADE");
                    if (m_talkDialogPadIsOpen_1) break;
                    //strcpy(sPlayer.Name, Npc[nNpcIdx].Name);
                    //sPlayer.nIndex = pApply->m_nDestIdx;
                    //sPlayer.uId = pApply->m_dwNpcId; KUiPlayerItem
                    int nTarPlaerindex = 0;
                    KUiPlayerItem *nTempTeam = (KUiPlayerItem *) pParam;
                    if (nTempTeam) {
                        nTarPlaerindex = nTempTeam->nIndex;
                    }
                    this->saveMessage(pMsg->szMessage, SMCT_UI_TRADE, nTarPlaerindex);
                    /*m_talkDialogPadIsOpen_1 = true;
			CCLayer* sDialogLayer_1 = KuiTalkDialog1::create(pMsg->szMessage, "?????", "???????", SMCT_UI_TRADE, this, callfuncN_selector(KgameWorld::closeNewDialogPadCallback), nTarPlaerindex);
			this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);*/
                }
//                case SMCT_UI_PLAYER_SELL_ITEM:
//                {
//                    //mo cua so giao dich == thay cho buon ban
//                    CCLOG("SMCT_UI_PLAYER_SELL_ITEM");
//                    if (m_talkDialogPadIsOpen_1) break;
//                    int nTarPlaerindex = 0;
//                    KUiPlayerItem *nTempTeam = (KUiPlayerItem *) pParam;
//                    if (nTempTeam) {
//                        nTarPlaerindex = nTempTeam->nIndex;
//                    }
//                    this->saveMessage(pMsg->szMessage, SMCT_UI_TRADE, nTarPlaerindex);
//                }
                    break;
                default: {
                    CCLOG("default");
                    //g_pCoreShell->OperationRequest(GOI_TRADE_WILLING, 0, true);
                    int nMsgLength = strlen(pMsg->szMessage);
                    nMsgLength = FilterTextColor(pMsg->szMessage, nMsgLength);
                    if (chatLayer) {
                        chatLayer->addmsg((char *) translate(
                                                  //strCoreInfo["G_MESSAGE_SYSTEM_ADVICE_HEAD"].c_str()).c_str(),
												  strCoreInfo["G_MESSAGE_SYSTEM_TONGZHI_HEAD"].c_str()).c_str(),
                                          pMsg->szMessage);
                        break;
                    }
                }
                    break;
            }
        }
            break;
        case SMT_PLAYER: {
            CCLOG("SMT_PLAYER");
            switch (pMsg->byConfirmType) {
                case SMCT_UI_RENASCENCE: {
                    if (m_NpcDialogPadIsOpen)
                        this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);

                    if (m_talkDialogPadIsOpen) {
                        this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
                        m_talkDialogPadIsOpen = false;
                    }
                    if (m_givePadIsOpen) {
                        this->removeChildByTag(OBJ_NODE_GIVE, true);
                        m_givePadIsOpen = false;
                    }
                    if (m_npcshopPadIsOpen) {
                        this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
                        m_npcshopPadIsOpen = false;
                    }
                    if (m_laotouPadIsOpen) {
                        this->removeChildByTag(OBJ_NODE_LAOTOU, true);
                        m_laotouPadIsOpen = false;
                    }

                    if (m_talkDialogPadIsOpen_1)
                        this->removeChildByTag(OBJ_NODE_TALKDIALOG_NEW, true);

//#define	MSG_RENASCENCE	       "?????????????!"

                    char agree[64] = {0};
                    char refuse[64] = {0};

                    t_sprintf(agree, "%s",
                              (translate(strCoreInfo["G_TEXT_DEATH_NOW"].c_str())).c_str());
                    t_sprintf(refuse, "%s",
                              (translate(strCoreInfo["G_TEXT_DEATH_RETURN"].c_str())).c_str());
                    char msg[128];
                    t_sprintf(msg, "%s", translate(strCoreInfo["G_TEXT_HURT"].c_str()).c_str());
                    CCLayer *sDialogLayer_1 = KuiTalkDialog1VN::createVN(msg, agree, refuse,
                                                                         SMCT_UI_RENASCENCE, this,
                                                                         callfuncN_selector(
                                                                                 KgameWorldVN::closeNewDialogPadCallback));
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
            CCLOG("default");
            break;
    }

    return true;
}

int KgameWorldVN::GetKind_TalkDialog1() {
    KuiTalkDialog1VN *sDialogLayer_1 = NULL;
    sDialogLayer_1 = (KuiTalkDialog1VN *) this->getChildByTag(OBJ_NODE_TALKDIALOG_NEW);

    if (sDialogLayer_1)
        return sDialogLayer_1->getDialogKind();
    return -1;
}

int KgameWorldVN::GetParam_TalkDialog1() {
    KuiTalkDialog1VN *sDialogLayer_1 = NULL;
    sDialogLayer_1 = (KuiTalkDialog1VN *) this->getChildByTag(OBJ_NODE_TALKDIALOG_NEW);

    if (sDialogLayer_1)
        return sDialogLayer_1->getParam();
    return -1;
}

void KgameWorldVN::update(float delta) 
{
	
	
	
/*	
    static auto lastTime = std::chrono::high_resolution_clock::now();
    auto start = std::chrono::high_resolution_clock::now();
    
    // --- X? ly logic game ? ?ay ---

    auto end = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float, std::milli> cpuTime = end - start;

    // ?o FPS
    auto now = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> frameTime = now - lastTime;
    lastTime = now;
    CCLOG("FPS: %.1f - CPU Time: %.3f ms GL: %s", 1.0f / frameTime.count(), cpuTime.count(), glGetString(GL_VERSION));*/
}

float elapsedTime = 0.0f; // Bi?n l?u th?i gian ?? tr?i qua


void KgameWorldVN::custom_update(float delta) 
{ 
    if (!nisgetinfo) 
	{
        _quitGame();
        return;
    }
	

    size_t nSize = 0;
    const char *pBuffer = NULL;
    char str[128] = {0};

    if (/*m_bIsGameSevConnecting && */g_pClient) {
        nSize = 0;
        pBuffer = NULL;
        while (true) {
            if (!g_pClient)
                break;
            nSize = 0;
            pBuffer = NULL;

            pBuffer = (const char *) g_pClient->GetPackFromServer(nSize);

            if (!(pBuffer && nSize))
                break;

            PROTOCOL_MSG_TYPE *pMsg = (PROTOCOL_MSG_TYPE *) pBuffer; //?????

            while (pMsg < (PROTOCOL_MSG_TYPE *) (pBuffer + nSize)) {
                PROTOCOL_MSG_TYPE Msg = *pMsg;
                if (Msg == s2c_notifyplayerexchange) {
                    ProcessSwitchGameSvrMsg(pMsg);
                    break;
                } else if (g_pCoreShell && m_bIsGameSevConnecting) {
                    if (Msg <= s2c_clientbegin || Msg >= s2c_end ||
                        g_pCoreShell->GetProtocolSize(Msg) == 0)
                        break;
//#ifndef WIN32
//#endif
                    g_pCoreShell->NetMsgCallbackFunc(pMsg);

                    if (g_pCoreShell->GetProtocolSize(Msg) > 0)
                        pMsg = (PROTOCOL_MSG_TYPE *) (((char *) pMsg) +
                                                      g_pCoreShell->GetProtocolSize(Msg));
                    else
                        pMsg = (PROTOCOL_MSG_TYPE *) (((char *) pMsg) + PROTOCOL_MSG_SIZE +
                                                      (*(unsigned short *) (((char *) pMsg) +
                                                                            PROTOCOL_MSG_SIZE)));

                }
            }
        }
    }    //end

    if (!g_pClient) {
        return;
    }



	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx > 0)
	{
		if (m_npcSelPadIsOpen)
		{
		}
		else
			OpenSelNpcDialog(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx, -1);
	}
	
    if (g_ScenePlace.blackLoop >= RECONTNET_TIME) 
	{
        g_ScenePlace.blackLoop = 0;
        _clientOperation = false;
        _openAutoPlyer = CHAT_SYNSERVER_TIME * 2;
        t_sprintf(str, "%s",translate(strCoreInfo["G_ERROR_GAMESERVER_DISCONNECTING"].c_str()).c_str());
        ccMessageBox_new(str, "warning", true, 2);
    }

    if (g_GameWorld && m_bIsPlayerInGame) 
	{
        m_NpcIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

        if (m_NpcIndex > 0 && m_NpcIndex < MAX_NPC) 
		{
			
//            if (g_pCoreShell)
//            	g_pCoreShell->Activate_Ai(m_NpcIndex); //tim danh sach cua hang player
            //ccMessageBox_new("m_NpcIndex > 0");
/*            if (joystick)
                joystick->setRoleIndex(m_NpcIndex);

            if (KskillMenu)
                KskillMenu->setRoleIndex(m_NpcIndex);

            if (nTopControlNode)
                ((KuiTopControl *) nTopControlNode)->setNpcIndex(m_NpcIndex);

			//===========Thanh trang thai buff================
            if (nSkillStateControlNode)
                ((KuiStateSkillControlVN *) nSkillStateControlNode)->setNpcIndex(m_NpcIndex);
*/			
            //if (!pRoleNameLabel->getString())
            char msg[64], tempName[64];
            t_sprintf(m_szSelfName, "%s", Npc[m_NpcIndex].Name);

            float nTempScalX = 0.0;
            Sprite *nTempSprite = NULL;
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

 /*           if (plifeLabel) 
			{
                if (nTempNpcIndex > 0 && nTempNpcIndex < MAX_NPC)
                    t_sprintf(nkey, "%d", Npc[nTempNpcIndex].m_CurrentLife);
                else
                    t_sprintf(nkey, "%s", "null");

                plifeLabel->setString(nkey);
            }

				// Tích l?y th?i gian
				elapsedTime += delta;

				// Ch? update n?u ?? ?? 1 giay
				if (elapsedTime >= 1.0f) 
				{
					elapsedTime = 0.0f;
					
					//g_ScenePlace.PaintMap(nMapStartLeft, nMapStartTop ); // V? mini map
					//get ve paint 
					if (!g_ScenePlace.getIsPaint())
						t_sprintf(_strPing, "%u %d", g_SubWorldSet.GetPing(), g_pClient->getSocketStates());
					else
						t_sprintf(_strPing, "%ums", g_SubWorldSet.GetPing());//, g_pClient->getSocketStates()
					
					float percentage = DeviceInfo::getDeviceBatteryPercentage();
					if (_progressTimer)
						_progressTimer->setPercentage(percentage);
					
					char szTime[64];
					time_t curtm = ::time(NULL);
					struct tm *ptm = localtime(&curtm);
					GetFormatedTimeString(ptm, szTime);
					 
					
					//float animationInterval = CCDirector::sharedDirector()->getAnimationInterval();
					//float fps = (animationInterval > 0) ? (1.0f / animationInterval) : 0.0f;
					float fps = Director::getInstance()->getFrameRate();
					//float fps = (delta > 0.0001f) ? (1.0f / delta) : 0.0f; // ngan chia cho 0
					//float fps = 1.0f / delta;
					char fpsStr[16];
					sprintf(fpsStr, "%.0f", fps);
						t_sprintf(nkey, "%s\n%s                 %s  FPS %s ", m_ClientChoices.nServerRegionName, szTime, _strPing, fpsStr);

					if (timeLabel)
						timeLabel->setString(nkey);
					
					//update 1s 1 lan 
					if (pExp_spr) 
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
						pExp_spr->setScaleX(nTempScalX);

						if (isFu)
							pExp_spr->setColor(Color3B::MAGENTA);
						else
							pExp_spr->setColor(Color3B::WHITE);

						if (pExpLabel) 
						{
							char nTempStr[64],nTempexpStr[64];
							float fkPer = nTempScalX * 100;
							t_sprintf(nTempexpStr, "%.02f %%",fkPer);
							t_sprintf(nTempStr, "%d/%d (%s)", (int)nCurExp, (int)nCurMaxExp, nTempexpStr);//fix by tuanln
							pExpLabel->setString(nTempStr);
						}
					}
					
					if (__ui_model == UI_MODEL_CHUANQI)//????ui??
					{
						nTempScalX = nCurLife / nCurMaxLife;
						if (nTempScalX > 1)
							nTempScalX = 1;
						if (nTempScalX < 0)
							nTempScalX = 0;

						if (m_xuetiao) 
						{
							Rect rect = m_xuetiao->getTextureRect();
							rect.size.width = _bakLifeTextureSize_a.width * nTempScalX;
							m_xuetiao->setTextureRect(rect, m_xuetiao->isTextureRectRotated(), rect.size);
						}

						nTempScalX = nCurmana / nCurMaxmana;

						if (nTempScalX > 1)
							nTempScalX = 1;
						if (nTempScalX < 0)
							nTempScalX = 0;

						if (m_lantiao) 
						{
							Rect rect = m_lantiao->getTextureRect();
							rect.size.width = _bakLanTextureSize_a.width * nTempScalX;
							m_lantiao->setTextureRect(rect, m_lantiao->isTextureRectRotated(), rect.size);
						}
					}
					//toi uu giai phong chay lien tuc
					Director::getInstance()->getTextureCache()->removeUnusedTextures();
				}
				
				//TOI UU HOA
				/*float fps = 1.0f / delta;
				if (fps < 10.0f) {
					CCLOG("KGAME FPS thap (%f), toi uu hieu suat...", fps);
					nIsHideNpc = 1;
					nIsHidePlayer = 1;
					//Director::getInstance()->setAnimationInterval(1.0f / 30); //  30 FPS
					//Director::getInstance()->getOpenGLView()->setFrameZoomFactor(0.8f); /
					// D?n d?p b? nh?
					//Director::getInstance()->getTextureCache()->removeUnusedTextures();
				}
				else if (fps > 20.0f) 
				{
					CCLOG("KGAME FPS 30 > (%f), bat lai hieu ung...", fps);
					KIniFile n_SettingFile;
					int nisOpen;
					if (n_SettingFile.Load("jx50ai/Setting.ini"))
					{
						n_SettingFile.GetInteger("BBBB", "IsHideNPC", 0, &nisOpen);
						nIsHideNpc = nisOpen;
						n_SettingFile.GetInteger("BBBB", "IsHideSamePlayer", 0, &nisOpen);
						nIsShowSamePlayer = nisOpen;
						n_SettingFile.GetInteger("BBBB", "IsHidePlayer", 0, &nisOpen);
						nIsHidePlayer = nisOpen;
						//n_SettingFile.Clear();
					}
					else
						CCLOG("KGAME FPS khong tim thay file jx50ai/Setting.ini ");
				}*/
				

/*
            if (nTopControlNode) 
			{
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(nCurLife, nCurMaxLife, 0);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(nCurmana, nCurMaxmana, 1);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(nCurTiLi, nCurMaxTiLi, 2);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(Npc[m_NpcIndex].m_Level, 0, 4);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(Player[CLIENT_PLAYER_INDEX].m_nWorldStat, 0, 5);
            }
*/

            //if (__ui_model == UI_MODEL_NOR)//????ui??
 
                //nTempSprite = (Sprite *)ParentNode_chat->getChildByTag(CHAT_NODE_TILI);

            //if (Npc[m_NpcIndex].m_SubWorldIndex>=0 && Npc[m_NpcIndex].m_RegionIndex>=0)
            //  g_ScenePlace.Paint();
		
        }
        else
        {
            //ccMessageBox_new("m_NpcIndex < 0");
        }

/*
		if (sminMapLayer) 
		{
			g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapidx, nPosX, nPosY, nMapKind);
			char nPoinInfo[32];
			t_sprintf(nPoinInfo, "%d/%d", nPosX / 8, nPosY / 8);
			sminMapLayer->setMapNameAndPoint(nMapName, nPoinInfo);
			//sminMapLayer->upDataMap(nPosX*32,nPosY*64,nMapidx);
		}
*/
		/*
        if (pRunItem) 
		{
            if (Player[CLIENT_PLAYER_INDEX].m_RunStatus != pRunItem->getTag()) 
			{
				
				Sprite* pRun_ItemNormal = Sprite::createWithSpriteFrameName("toolbar/dichay.png");
				Sprite* pRun_ItemSelected = Sprite::createWithSpriteFrameName("toolbar/dichay2.png");
				
                if (Player[CLIENT_PLAYER_INDEX].m_RunStatus) 
				{
                    pRunItem->setNormalImage(pRun_ItemSelected);
                    pRunItem->setSelectedImage(pRun_ItemNormal);
                }
				else 
				{
                    pRunItem->setNormalImage(pRun_ItemNormal);
                    pRunItem->setSelectedImage(pRun_ItemSelected);
                }
                pRunItem->setTag(Player[CLIENT_PLAYER_INDEX].m_RunStatus);
            }
        }

        if (pPKItem) 
		{
            int nPk = g_pCoreShell->GetGameData(GDI_PK_SETTING, 0, 0);

            if (nPk != pPKItem->getTag()) 
			{
				CCSprite* pPK_Normal = CCSprite::createWithSpriteFrameName("toolbar/trangthai.png");
				CCSprite* pPK_Selected = CCSprite::createWithSpriteFrameName("toolbar/trangthai2.png");
				CCSprite* pPK_Disabled = CCSprite::createWithSpriteFrameName("toolbar/trangthai3.png");

                bool isOK = false;
                if (!nPk) //hoa binh
                {
                    isOK = true;
                    pPKItem->setNormalImage(pPK_Normal);
                    pPKItem->setSelectedImage(pPK_Selected);
                } else if (nPk == 1)//chien dau
                {
                    isOK = true;
                    pPKItem->setNormalImage(pPK_Selected);
                    pPKItem->setSelectedImage(pPK_Normal);
                } else if (nPk == 2)//do sat
                {
                    isOK = true;
                    pPKItem->setNormalImage(pPK_Disabled);
                    pPKItem->setSelectedImage(pPK_Normal);
                }
                if (isOK)
                    pPKItem->setTag(nPk);
            }
        }
		
        if (pExchangeItem) 
		{
            bool check = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMenuState() == PLAYER_MENU_STATE_TRADEOPEN;

            if (check != pExchangeItem->getTag()) 
			{
				Sprite* pExchange_ItemNormal = Sprite::createWithSpriteFrameName("toolbar/giaodich.png");
				Sprite* pExchange_ItemSelected = Sprite::createWithSpriteFrameName("toolbar/giaodich2.png");
				
                if (check) 
				{
					pExchangeItem->setNormalImage(pExchange_ItemSelected);
					pExchangeItem->setSelectedImage(pExchange_ItemNormal);
				}
				else 
				{
					pExchangeItem->setNormalImage(pExchange_ItemNormal);
					pExchangeItem->setSelectedImage(pExchange_ItemSelected);
                }
                pExchangeItem->setTag(check);
			}
        }*/
    }

/*
    if (!sfunLayer) return;
    int nUseMana = 0, nUseMoney = 0, nUseLevel = 0;
    int nItemDwIdx = 0, nMoney = 10, nLevel = 10, nMana = 100, nFullMana = 100, nForBitChat = 0;
    //UpdateXXXNumber(nMana, nFullMana);
    if (g_pCoreShell) 
	{
        KUiPlayerRuntimeInfo Info;
        memset(&Info, 0, sizeof(KUiPlayerRuntimeInfo));
        g_pCoreShell->GetGameData(GDI_PLAYER_RT_INFO, (long) &Info, 0);
        nMana = max(Info.nMana, 0);
        nFullMana = max(Info.nManaFull, 0);

        //UpdateRuntimeAttribute(nMoney, nLevel,nForBitChat);
        KUiPlayerAttribute _Info;
        memset(&_Info, 0, sizeof(KUiPlayerAttribute));
        g_pCoreShell->GetGameData(GDI_PLAYER_RT_ATTRIBUTE, (unsigned long) &_Info, 0);
        nMoney = _Info.nMoney;
        nLevel = _Info.nLevel;
        nForBitChat = _Info.nForBitChat;
    }
    DWORD dwID;
    int nLen;
    BYTE cost;
    char *Buffer;
    while (((Kuiplayerfun *) sfunLayer)->GetChannelData(dwID, cost, Buffer, nLen,nItemDwIdx))  //???????
    {
        int nRet = IsHasCost(cost, nMoney, nLevel, nMana, nFullMana, nUseMoney, nUseLevel,nUseMana);
        bool bSend = !nRet;
        char szSystem[256] = {0};
        szSystem[0] = 0;
        if (!bSend) 
		{
            if (nRet == 2 && nUseLevel > 0)
                t_sprintf(szSystem,translate(strCoreInfo["CHAT_ERROR_REQUIRE_LEVEL"].c_str()).c_str(),nUseLevel);
            if (nRet == 1 && nUseMoney > 0)
                t_sprintf(szSystem,translate(strCoreInfo["CHAT_ERROR_REQUIRE_MONEY"].c_str()).c_str(),nUseMoney);

            if (nRet == 3 && nUseMana > 0)
                t_sprintf(szSystem,translate(strCoreInfo["CHAT_ERROR_REQUIRE_MANA"].c_str()).c_str(),nUseMana);
        } else {
            if (nUseMoney > 0)
                t_sprintf(szSystem, translate(strCoreInfo["CHAT_REQUIRE_MONEY"].c_str()).c_str(),nUseMoney);
            if (nUseMana > 0)
                t_sprintf(szSystem, translate(strCoreInfo["CHAT_REQUIRE_MANA"].c_str()).c_str(),nUseMana); //fix by tuanln
        }

        if (bSend)
            OnDirectSendChannelMessage(dwID, cost, Buffer, nLen, nItemDwIdx);

        ((Kuiplayerfun *) sfunLayer)->PopChannelData(dwID);

        if (szSystem[0]) 
		{
            if (chatLayer)
                chatLayer->addmsg((char *) translate(strCoreInfo["G_MESSAGE_SYSTEM_TONGZHI_HEAD"].c_str()).c_str(), szSystem);
        }
    }
*/

}

void KgameWorldVN::openstringBox(const char *pszTitle, int nMinLen, int nMaxLen, const char *pszCallback,
                            const char *pszError, int bNum) {
    if (m_getstringPadIsOpen)
        this->removeChildByTag(OBJ_NODE_STRINGBOX, true);
    char strTitle[128];
    t_sprintf(strTitle, "%s", pszTitle);
    CCLayer *getStringDialogLayer = KuigetStringVN::create(strTitle, nMinLen, nMaxLen, pszCallback,
                                                           pszError, bNum, this, callfuncN_selector(
                                                                   KgameWorldVN::getStringPadCallback));
    this->addChild(getStringDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_STRINGBOX);
    m_getstringPadIsOpen = true;
}

void KgameWorldVN::ChannelMessageArrival(UINT nChannelID, char *szSendName, char *pMsgBuff,
                                         unsigned short nMsgLength, bool bSucc, UINT nItemDwidx,
                                         int nPackage) {//???? ?????
    CCLOG("KgameWorldVN::ChannelMessageArrival: %s_%s", U2V(pMsgBuff).c_str(), pMsgBuff);
    if (!pMsgBuff || !sfunLayer) return;

    if (!bSucc) {
        //char szInfo[256];
        //int n = sprintf(szInfo, "???, ???????????,??????????!");
        //KUiMsgCentrePad::SystemMessageArrival(szInfo, n);
        return;
    }

    int nIndex = -1;
    if (nChannelID == -1)    //gm alias ID
    {
        //????????
        int nChannelDataCount = ((Kuiplayerfun *) sfunLayer)->GetChannelCount();
        for (int n = 0; n < nChannelDataCount; n++) {
            if (((Kuiplayerfun *) sfunLayer)->IsChannelType(n, ch_GM)) {//GM?
                nIndex = n;
                break;
            }
        }
        if (nIndex < 0)
            return;

        nChannelID = ((Kuiplayerfun *) sfunLayer)->GetChannelID(nIndex);
        if (nChannelID == -1)
            return;
    } else {
        nIndex = ((Kuiplayerfun *) sfunLayer)->GetChannelIndex(nChannelID);
        if (nIndex < 0)
            return;
        //if (IsInBlackName(szSendName))  //?????????
        //	 return;
    }

    //int msglen = TEncodeText(pMsgBuff,nMsgLength);//??????????
    CCLOG("pMsgBuff: %s", pMsgBuff);
    char nTempstr[512];
    ZeroMemory(nTempstr, sizeof(nTempstr));
    memcpy(&nTempstr[0], pMsgBuff, nMsgLength);
    nMsgLength = FilterTextColor(nTempstr, nMsgLength);
    nTempstr[nMsgLength] = '\0';
    char nTempSendname[64];
    //t_sprintf(nTempSendname, "%s",translate(szSendName).c_str());//nChannelID//fix by tuanln VH dong thong bao //#can kiem tra
    t_sprintf(nTempSendname, "%s", szSendName);//nChannelID
    char *noTrans = strstr(nTempstr, "[U]");
    if (noTrans && noTrans[0] == '[' && noTrans[1] == 'U' && noTrans[2] == ']') {
        nTempstr[strlen(nTempstr) - 3] = '\0';
        t_sprintf(nTempstr, "%s", nTempstr);

    } 
	else 
        t_sprintf(nTempstr, "%s", translate(nTempstr).c_str());
    if (chatLayer) 
        // chatLayer->addmsg(nTempSendname,nTempstr);
        chatLayer->NewChannelMessageArrival(nChannelID, nTempSendname, nTempstr, nMsgLength,nItemDwidx, szSendName, nPackage);

    ((Kuiplayerfun *) sfunLayer)->NewChannelMessageArrival(nChannelID, nTempSendname, nTempstr,nMsgLength, nItemDwidx, szSendName,nPackage);

    /*if (((Kuiplayerfun*)sfunLayer)->GetChannelSubscribe(nIndex) &&
		((Kuiplayerfun*)sfunLayer)->IsChannelType(nIndex, ch_Screen))*/
    int nChannelIndex = ((Kuiplayerfun *) sfunLayer)->FindActivateChannelIndex(nChannelID);

    if (nChannelIndex >= CH_NEARBY) 
	{
        int nID = ((Kuiplayerfun *) sfunLayer)->GetChannelResourceIndex(nChannelIndex);
        if (nID == CH_NEARBY) {//???????? ??????
            //MessageBox(nTempstr,G2U(nTempSendname).c_str());
            KUiPlayerItem SelectPlayer;
            int nKind = -1;
            if (g_pCoreShell->FindSpecialNPC(szSendName, &SelectPlayer, nKind) &&
                nKind == kind_player) {
                //	MessageBox(nTempstr, "FindSpecialNPC");
                g_pCoreShell->ChatSpecialPlayer(&SelectPlayer, nTempstr, nMsgLength);
            }
        }
    }




    return;
}

void	KgameWorldVN::onTouchesBegan(const std::vector<cocos2d::Touch *> &touches, cocos2d::Event *event) {
    //??????????
    /*if (g_fp.getFaceBookState())
		g_fp.reSet();*/
    CCLOG("press KgameWorldVN 3637");
    touched = false;


    if (!m_bIsGameSevConnecting) return;

    if (sminMapLayer && sminMapLayer->getScrolling())
        return;

    if (_ItemImmediaBoxLayer && _ItemImmediaBoxLayer->getScrolling())
        return;

    if (nTopControlNode && ((KuiTopControl *) nTopControlNode)->getScrolling())
        return;

    if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
        return;

    if (joystick) {
        bool nIsRun;
        nIsRun = joystick->getIsRun();
        //KuiItem *ItemPad = NULL;
        if (nIsRun) {
            joystick->setIsRun(false);
            return;
        }
    }
    touched = true;

}

void KgameWorldVN::onTouchesEnded(const std::vector<cocos2d::Touch *> &touches, cocos2d::Event *event) 
{//?????????? ??????
    CCLOG("KgameWorldVN 3666");
    if (m_tradePadIsOpen || m_skilPadIsOpen || m_itemsPadIsOpen || m_teamPadIsOpen ||
        m_RoleStatePadIsOpen ||
        m_itemExPadIsOpen || m_NpcDialogPadIsOpen || m_talkDialogPadIsOpen ||
        m_getstringPadIsOpen ||
        m_shopDialogPadIsOpen || m_storeboxPadIsOpen || m_npcshopPadIsOpen || m_givePadIsOpen) {
        return;
    }
    if (!touched)
        return;

    touched = false;
    //CCSetIterator it = pTouches->begin();
    //CCTouch* touch = (CCTouch*)(*it);
    //for (auto &item : touches) {
    //auto touch = item;
    //if (touch) {
    for (auto &touch : touches) 
	{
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
                //g_pCoreShell->OperationRequest(GOI_AUTOPALYOPEN,0,-1,100);    //?????????????[????????????]
                //g_pCoreShell->OperationRequest(GOI_SWITCH_SKILLS, 0, 0);      //?????????????
                //g_pCoreShell->SceneMapOperation(GSMOI_DEL_GREEN_LINE, 0, 0);  //???????????????
                //g_pCoreShell->OperationRequest(GOI_JINDUTIAO_CALLBACK, 0, 0); //????????
                /*screenPoint.x+=origin.x;
                screenPoint.y+=origin.y;*/
                CCLOG("KgameWorldVN 3699 m_NpcIndex: %d", m_NpcIndex);
                KUiPlayerItem SelectPlayer;
                int nNPCKind = -1;
                if (g_pCoreShell->FindSelectNPC(screenPoint.x, screenPoint.y, relation_all, false, &SelectPlayer, nNPCKind)) 
				{
                    CCLOG("KgameWorldVN 3704 nNPCKind: %d- kind_player:%d", nNPCKind, kind_player);

                    if (nNPCKind == kind_player )// && nRelation != relation_enemy)
                    {
                        //nhan vao player show hop thoai tan gau cuu sat ,...
                        g_GameWorld->OpenSelNpcDialog(SelectPlayer.nIndex, -1);
                    }
					CCLOG("KuiPlayerSelFunVN::update:333  (%d)",nNPCKind);
					
                    CCLOG("KgameWorldVN 3721 %d-m_BaiTan: %d-m_dwID: %d", SelectPlayer.nIndex, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan, Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_dwID);
                    if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)//nguoi choi ko phai trang thai buon ban
                    {
                        //g_GameWorld->OpenPlayerShopDialog(&SelectPlayer);
                        if(Npc[SelectPlayer.nIndex].m_Kind==kind_player && Npc[SelectPlayer.nIndex].m_BaiTan == 1)
                        {
                            CCLOG("KgameWorldVN 3728 open player shop: %d-GDCNI_VIEW_PLAYERSELLITEM: %d", SelectPlayer.nIndex, GDCNI_VIEW_PLAYERSELLITEM);
							
							//strcpy(g_GameWorld->mPlayerShopName, SelectPlayer.Name);
                            //g_GameWorld->mPlayerShopIndex = SelectPlayer.nIndex;
 
							//Player[CLIENT_PLAYER_INDEX].OpenBaiTan(Npc[SelectPlayer.nIndex].m_dwID);//????????
							//g_GameWorld->OpenPlayerShopDialog(&SelectPlayer); 
							//g_cSellItem.DeleteLAll();//xoa du lieu shop cu
							g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM, 0, SelectPlayer.nIndex);
							//Player[CLIENT_PLAYER_INDEX].OpenBaiTan(SelectPlayer.uId);
							//g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM, 0, SelectPlayer.nIndex);
                            //viewplayershopCallback(SelectPlayer.uId, SelectPlayer.Name, SelectPlayer.Name);
							

                        }
                        else
                        {
                            //doi thoai vs npc
                            g_pCoreShell->LockSomeoneAction(SelectPlayer.nIndex);
							CCLOG("KgameWorldVN Debug:1 nNPCKind: %d",nNPCKind);
                        }
                    }
                }
                else
                {
                    g_pCoreShell->LockSomeoneAction(0);
					CCLOG("KgameWorldVN Debug: nNPCKind:2 %d",nNPCKind);
                }

                int nObjKind = -1;
                int nObjectIdx = 0;
                if (g_pCoreShell->FindSelectObject(screenPoint.x, screenPoint.y, false, nObjectIdx,nObjKind)) 
				{
                    CCLOG("KgameWorldVN 3718");
                    if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
                    {
                        g_pCoreShell->LockObjectAction(nObjectIdx);
						CCLOG("KgameWorldVN Debug:3 nNPCKind: %d nObjectIdx: %d",nNPCKind, nObjectIdx);
                    }
                }
                else
                {
                    CCLOG("KgameWorldVN 3731");
                    g_pCoreShell->LockObjectAction(0);
					CCLOG("KgameWorldVN Debug:4 nNPCKind: %d",nNPCKind);
                }

                if (g_pCoreShell) 
				{
                    _clientOperation = true; //???????????
                    //CCLOG("location: x = %f, y = %f", location.x, location.y);
                    //g_pCoreShell->GotoWhere(screenPoint.x, screenPoint.y, 0, false);
                    if (isTouchInSpecificArea(location))
                    {
                        g_pCoreShell->GotoWhere(screenPoint.x, screenPoint.y, 0, false);//
                    }

                    //??????????????

#ifdef WIN32
                    if (sminMapLayer)
                        sminMapLayer->setMpsPos(screenPoint.x, screenPoint.y);
#endif

                }

                return;
            } //end if m_NpcIndex>0
        }//end touch
    }//end for

    if (sminMapLayer)
        sminMapLayer->EndedLayer();

    if (_ItemImmediaBoxLayer)
        _ItemImmediaBoxLayer->EndedLayer();

    if (nTopControlNode)
        ((KuiTopControl *) nTopControlNode)->EndedLayer();
}

void KgameWorldVN::onsendCallback(CCObject *pSender) 
{
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLOG("send chat KgameWorldVN 3752");//nut send ben ngoai
    if (g_pCoreShell == NULL)
        return;
    //int  nChannelDataCount = 0;
    //if (sfunLayer)
    //	nChannelDataCount =((Kuiplayerfun*)sfunLayer)->GetChannelCount();
    //char pin[64];
    //t_sprintf(pin,"%d",nChannelDataCount);
    //ccMessageBox_new(pin,"???");

    char Buffer[512] = {0};
    ZeroMemory(Buffer, sizeof(Buffer));
    //char nTenmpstr[512];
    //ZeroMemory(nTenmpstr,sizeof(nTenmpstr));
    //int nMsgLength = inputEditBox.getText();  // h??????????
    if (!inputEditBox || !inputEditBox->getText()) {
        nlinkItemData.clear();
        return;
    }
    //t_sprintf(nTenmpstr,inputEditBox->getText());
    std::string nTempBuffer = inputEditBox->getText();
    t_sprintf(Buffer, "%s.", inputEditBox->getText());
    int nMsgLength = strlen(Buffer);
    //ccMessageBox_new("????????","????????");
    int bChannel = false;
    int nDestChannel = -1;
    char Name[NAME_LENGHT] = {0};
    ZeroMemory(Name, sizeof(Name));
    int nName = 0;
    Name[0] = 0;
    if (Buffer[nName] == TEXT_CTRL_CHAT_PREFIX || Buffer[nName] == TEXT_CTRL_CHANNEL_PREFIX) {//???
        bChannel = (Buffer[nName] == TEXT_CTRL_CHANNEL_PREFIX);
        while (nName < nMsgLength) {
            if (Buffer[nName] == ':')
                if (Buffer[nName + 1] == ' ') {
                    Buffer[nName] = 0;
                    Buffer[nName + 1] = 0;
                    nName += 2;
                    break;
                }
            nName++;
        }

        if (bChannel) {
            ReplaceSpecialName(Name, NAME_LENGHT, Buffer + 1);  //?????????????? ?????????
            nDestChannel = GetChannelIndex(Name);
        } else {
            strncpy(Name, Buffer + 1, NAME_LENGHT);
        }
        Name[NAME_LENGHT - 1] = 0;
    }

    if (Name[0] == 0)    //?????????
    {//???????
        bChannel = true;
        int nChannelDataCount = 0;//
        if (sfunLayer)
            nChannelDataCount = ((Kuiplayerfun *) sfunLayer)->GetChannelCount();//KUiMsgCentrePad::GetChannelCount();
        if (m_nCurChannel >= 0 && m_nCurChannel < nChannelDataCount) {
            nDestChannel = m_nCurChannel;
        } else {
            //????????
            for (int n = 0; n < nChannelDataCount; ++n) {
                if (sfunLayer && ((Kuiplayerfun *) sfunLayer)->IsChannelType(n, ch_Screen)) {
                    //ccMessageBox_new("??????","suue");
                    nDestChannel = n;
                    break;
                }
            }
        }

        if (nDestChannel >= 0) {
            if (sfunLayer)
                strncpy(Name, ((Kuiplayerfun *) sfunLayer)->GetChannelTitle(nDestChannel),
                        NAME_LENGHT - 1);  //????????????
        }

        Name[NAME_LENGHT - 1] = 0;
    } else    //??????????Buffer????
    {
        Buffer[nName - 1] = ' ';
    }

    nMsgLength -= nName;

    if (bChannel && sfunLayer && ((Kuiplayerfun *) sfunLayer)->IsChannelType(nDestChannel,
                                                                             ch_GM))    //???GM?????????GM???,????????,????????
    {
        return;    //GM??? ?????
    }

    if (bChannel && sfunLayer && ((Kuiplayerfun *) sfunLayer)->IsChannelType(nDestChannel,
                                                                             ch_GM))    //???GM?????????GM???,????????,????????
    {
        if (nMsgLength > 3 &&
            Buffer[nName] == '?' &&
            (Buffer[nName + 1] == 'g' || Buffer[nName + 1] == 'G') &&
            (Buffer[nName + 2] == 'm' || Buffer[nName + 2] == 'M'))  //??????GM??????? ????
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
    if (startpos != std::string::npos) {
        strFirstContent = nTempBufer.substr(0, startpos);//???????
        endpos = nTempBufer.find(">", startpos + 1);
        if (endpos != std::string::npos) {
            t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor,
                      nlinkItemData.strName.c_str());
            Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
            //ccMessageBox_new(strItemColorName,"test");
            //????????
            if (nstrLenth > endpos + 1)
                strLastContent = nTempBufer.substr(endpos + 1, nstrLenth - endpos - 1);
        } else {//????????? >
            t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor,
                      nlinkItemData.strName.c_str());
            Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
            if (nstrLenth > startpos + 1)
                strLastContent = nTempBufer.substr(startpos + 1, nstrLenth - startpos - 1);
        }
        ZeroMemory(Buffer, sizeof(Buffer));
        t_sprintf(Buffer, "%s%s%s", strFirstContent.c_str(), strItemColorName,
                  strLastContent.c_str());
        nMsgLength = strlen(Buffer);
    }

    if (bChannel) {//???????
        DWORD nChannelID = -1;
        if (sfunLayer)
            nChannelID = ((Kuiplayerfun *) sfunLayer)->GetChannelID(nDestChannel);
        if (nChannelID != -1) {
            if (sfunLayer)
                ((Kuiplayerfun *) sfunLayer)->CheckChannel(nDestChannel, true);
            if (nMsgLength > 0) {
                t_sprintf(Buffer, "%s[U]", Buffer);

                //nChannelID = 2;//7 la mon phai
                OnSendChannelMessage(nChannelID, Buffer, nMsgLength + 3); //???????????? ?????
            }
            //inputEditBox->setText("");
            setchatInputText("");

            //if (nIsAutoSay)
            //	InputCurrentChannel(nDestChannel,false);
            //else
            InputCurrentChannel(nDestChannel, true);;
        }
    } else if (!IsSelfName(Name)) //????
    {
        std::string::size_type pos = nTempBuffer.find(": "); //??????????? ?????

        if (pos == std::string::npos) {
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
        if (startpos != std::string::npos) {
            strFirstContent = nTempBufer.substr(0, startpos);//???????
            endpos = nTempBufer.find(">", startpos + 1);
            if (endpos != std::string::npos) {
                t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor,
                          nlinkItemData.strName.c_str());
                Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
                //ccMessageBox_new(strItemColorName,"test");
                //????????
                if (nstrLenth > endpos + 1)
                    strLastContent = nTempBufer.substr(endpos + 1, nstrLenth - endpos - 1);
            } else {//????????? >
                t_sprintf(strItemColorName, "<c=%d><%s><c>", nlinkItemData.nColor,
                          nlinkItemData.strName.c_str());
                Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = nlinkItemData.nItemDwIdx;
                if (nstrLenth > startpos + 1)
                    strLastContent = nTempBufer.substr(startpos + 1, nstrLenth - startpos - 1);
            }

            ZeroMemory(Buffer, sizeof(Buffer));
            t_sprintf(Buffer, "%s%s%s", strFirstContent.c_str(), strItemColorName,
                      strLastContent.c_str());
            nMsgLength = strlen(Buffer);
        }

        OnSendSomeoneMessage(Name, Buffer, nMsgLength, TRUE);           //???

        int nAdd = AddRecentPlayer(Name);
        if (nAdd >= 0) {
            char nTempName[NAME_LENGHT];
            ZeroMemory(nTempName, sizeof(nTempName));
            t_sprintf(nTempName, "%s%s%s", "/", Name, ": "); //fix by tuanln tan gau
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

void KgameWorldVN::OpenCreatTongSheet() {
    closeDialog();

    KuiTongCreateSheetVN *sTongLayer = KuiTongCreateSheetVN::create(this, callfuncN_selector(
            KgameWorldVN::closeTongSheetPadCallback));
    m_tongCreatPadIsOpen = true;
    this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_TONG_CREAT);
}

void KgameWorldVN::closeTongSheetPadCallback(CCNode *pNode) {
    m_tongCreatPadIsOpen = false;
}
//Ve ten nhan vat
void KgameWorldVN::DrawPrimitives_NpcOther(int nNpcIndex, int m_Kind, bool isClear) 
{
    //BatchLable::GetInstance()->ClearAllSubLable();
    if (!lifeBatchNode || !ParentNode_npcother || !g_GameWorld || nNpcIndex <= 0 ||
        nNpcIndex >= MAX_NPC)
        return;

    char nKey[64];
    t_sprintf(nKey, "other_%d", nNpcIndex);
    //CCLOG("nNpcIndex: %d", nNpcIndex);
    //CCLOG("m_Kind: %d", m_Kind);
    std::string otherKey = nKey;
    CCNode *nNpcOtherNode = NULL;
    nNpcOtherNode = (CCNode *) ParentNode_npcother->getChildByTagKey(otherKey);
    if (!nNpcOtherNode) 
	{
        nNpcOtherNode = CCNode::create();
        nNpcOtherNode->setAnchorPoint(ccp(0, 0));
        nNpcOtherNode->setTagbyKey(otherKey);
		nNpcOtherNode->setGlobalZOrder(0);
        ParentNode_npcother->addChild(nNpcOtherNode, 1);
    }
	
    if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
        (m_Kind == kind_player || m_Kind == kind_partner) && Npc[nNpcIndex].m_Hide.nTime > 0)
    {
        nNpcOtherNode->setVisible(false);
        /*Sprite *life =(Sprite*) lifeBatchNode->getChildByName(otherKey);
		if (life)
		life->setVisible(false);*/
		//CCLOG("DrawPrimitives_NpcOther1 nNpcIndex: %d", nNpcIndex);
		//CCLOG("DrawPrimitives_NpcOther1 m_Kind: %d", m_Kind);
        return;
    }
	
    int NewscrX, NewscrY, mapidx;
    Npc[nNpcIndex].GetMpsPos(&NewscrX, &NewscrY, &mapidx);
    SubWorld[0].GetLocalPositionByMps(NewscrX, NewscrY, 0);
    nNpcOtherNode->setPosition(ccp(NewscrX, visibleSize.height - NewscrY));
    int chatPosOffset = 0;
    if (nNpcOtherNode) 
	{//NPC_NAME
        if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
            (m_Kind == kind_player || m_Kind == kind_partner) && Npc[nNpcIndex].m_Hide.nTime > 0)
			{
            nNpcOtherNode->setVisible(false);
            /*Sprite *life = (Sprite*)lifeBatchNode->getChildByName(otherKey);
			if (life)
			life->setVisible(false);*/
            //CCLOG("relation_enemy");
			//CCLOG("DrawPrimitives_NpcOther2 nNpcIndex: %d", nNpcIndex);
			//CCLOG("DrawPrimitives_NpcOther2 m_Kind: %d", m_Kind);
            return;
        }

        if (!nNpcOtherNode->isVisible())
            nNpcOtherNode->setVisible(true);

        float nCurLife = Npc[nNpcIndex].m_CurrentLife;
        float nCurMaxLife = Npc[nNpcIndex].m_CurrentLifeMax;
        float nCurScaleX = nCurLife / nCurMaxLife;
        int nOffHeight = Npc[nNpcIndex].GetNpcPate();
        //CCLOG("nOffHeight 4035: %d", nOffHeight);
        int xMps, yMps, nMap1;
        Npc[nNpcIndex].GetMpsPos(&xMps, &yMps, &nMap1);

        //?????????
        Label *objnamelabel = NULL; //LabelTTF *
        LabelTTF *itemTanlabel = NULL;
        objnamelabel = (Label *) nNpcOtherNode->getChildByTag(NPC_NAME); //

        Sprite *npcLifespr = NULL;
        Sprite *npcLifespr_bg = NULL;

        npcLifespr = (Sprite *) nNpcOtherNode->getChildByTag(NPC_LIFE);
        npcLifespr_bg = (Sprite *) nNpcOtherNode->getChildByTag(NPC_LIFE_BG);

        //npcLifespr = (Sprite *)lifeBatchNode->getChildByName(otherKey);
        if (!npcLifespr) 
		{
            //auto pinfo = AutoPolygon::generatePolygon("ui/state/life_normal.png");
            //npcLifespr = Sprite::create(pinfo);
            npcLifespr = Sprite::create("ui/state/life_normal.png");//Arial
            nNpcOtherNode->addChild(npcLifespr, 11, NPC_LIFE);

            npcLifespr_bg = Sprite::create("ui/state/life_bg_null.png");
            nNpcOtherNode->addChild(npcLifespr_bg, 10, NPC_LIFE_BG);


            //npcLifespr = Sprite::createWithTexture(lifeBatchNode->getTexture());
            //lifeBatchNode->addChild(npcLifespr,1, otherKey);
            //npcLifespr->setTag(0);
        }
        else
        {

        }
        if (!npcLifespr_bg) 
		{
            //Sprite *npcLifespr_bg = NULL;
        }
        //std::string sTempName = Npc[nNpcIndex].Name;

        char nTempName[128];
        ZeroMemory(nTempName, sizeof(nTempName));

        if (Npc[nNpcIndex].m_Kind == kind_player)
            t_sprintf(nTempName, "%s", U2V(Npc[nNpcIndex].Name).c_str());
        else
            t_sprintf(nTempName, "%s", Npc[nNpcIndex].Name);

        //
        //		t_sprintf(vName, "%s", strNpcInfo.at(nTempName).c_str());
        string s(nTempName);
        std::unordered_map<std::string, std::string>::iterator it = strNpcInfo.find(s);

        if (it != strNpcInfo.end()) {
            t_sprintf(nTempName, "%s", it->second.c_str());
        } else
            t_sprintf(nTempName, "%s", translate(nTempName).c_str());

        //t_sprintf(nTempName, "%s", "abcd");
		//thanh trang thai
        if (Npc[nNpcIndex].m_FreezeState.nTime || Npc[nNpcIndex].m_PoisonState.nTime ||
            Npc[nNpcIndex].m_ConfuseState.nTime || Npc[nNpcIndex].m_StunState.nTime ||
            Npc[nNpcIndex].m_Hide.nTime || Npc[nNpcIndex].m_randmove.nTime) 
			{
				
			char vName[128]; // T?ng kích th??c ?? ch?a nhi?u tr?ng thái h?n
			ZeroMemory(vName, sizeof(vName));
			strcat(nTempName, "(");

			if (Npc[nNpcIndex].m_FreezeState.nTime)
				strcat(vName, translate(strCoreInfo["STATE_FREEZE"].c_str()).c_str());
			
			if (Npc[nNpcIndex].m_PoisonState.nTime)
				strcat(vName, translate(strCoreInfo["STATE_POISON"].c_str()).c_str());
			
			if (Npc[nNpcIndex].m_ConfuseState.nTime)
				strcat(vName, translate(strCoreInfo["STATE_RANDOM_MOVE"].c_str()).c_str());
			
			if (Npc[nNpcIndex].m_StunState.nTime)
				strcat(vName, translate(strCoreInfo["STATE_STUN"].c_str()).c_str());
			
			if (Npc[nNpcIndex].m_randmove.nTime)
				strcat(vName, translate(strCoreInfo["STATE_CONFUSE"].c_str()).c_str());
			
			if (Npc[nNpcIndex].m_Hide.nTime)
				strcat(vName, translate(strCoreInfo["STATE_HIDE"].c_str()).c_str());

			strcat(nTempName, vName);
			strcat(nTempName, ")");
			
            //offset =2;
        }

        if (!objnamelabel) {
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

            //CCLOG("objnamelabel 4491: %s", nTempName);//ten player va npc
            //TTFConfig ttfConfig(_language_FontPath, __FontSize);
            //objnamelabel = Label::createWithTTF(ttfConfig, nTempName, TextHAlignment::CENTER);
            //objnamelabel->enableOutline(Color4B::BLACK, 1);
			
            objnamelabel = Label::createWithBMFont("fonts/font_14.fnt", nTempName, TextHAlignment::CENTER);
			objnamelabel->setGlobalZOrder(-1); 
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


		
			objnamelabel->setVisible(!nIsHideName || nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex);
			

        }

        ccColor3B nNameColor = Color3B::WHITE;
        Sprite *npcSexspr = NULL;
        Label *nShowMsgLabel = NULL;
        switch (m_Kind) {
            case kind_player: {//
                //npcLifespr_bg->setPosition(ccp(20, nOffHeight - 12));
                //CCLOG("HAVE npcLifespr 4173");
                int nTempHeight = nOffHeight;
                //CCLOG("nOffHeight 4176: %d", nOffHeight);
                char *nPath = NULL;
                CCNode *objautoplaylabel = NULL;
                CCNode *ReBornLabel = NULL;
                CCNode *vipLabel = NULL;
                CCNode *_gmLabel = NULL;
                LabelTTF *ToneNameLabel = NULL;
                CCNode *nTempNode = NULL;
                LabelTTF *nTitleLabel = NULL;
                Sprite *tanZuoSpr = NULL;
                Sprite *tanYouSpr = NULL;
                Sprite *tanCenterSpr = NULL;

                itemTanlabel = (LabelTTF *) nNpcOtherNode->getChildByTag(PLAYER_TAN);
                tanZuoSpr = (Sprite *) nNpcOtherNode->getChildByTag(PLAYER_TAN_ZUO);
                tanYouSpr = (Sprite *) nNpcOtherNode->getChildByTag(PLAYER_TAN_YOU);
                tanCenterSpr = (Sprite *) nNpcOtherNode->getChildByTag(PLAYER_TAN_CEBTER);
                if (Npc[nNpcIndex].m_BaiTan) {//?????????  PLAYER_TAN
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
                        char nstrName[64] = {0};
                        Npc[nNpcIndex].GetstrInfo(STR_SHOP_NAME, nstrName);
                        //itemTanlabel->setString(UTEXT(nstrName,1).c_str());
                        //itemTanlabel = LabelTTF::createWithFontDefinition(translate(nstrName).c_str(), strokeTextDef);
						itemTanlabel = LabelTTF::createWithFontDefinition(nstrName, strokeTextDef);
                        //itemTanlabel =  StrokeLabel::createWithAttribute(UTEXT(nstrName,1).c_str(),UI_GAME_FONT_SONG,14,Color3B::YELLOW,Color3B::RED,0.2,true);
						itemTanlabel->setGlobalZOrder(-4); 
                        nNpcOtherNode->addChild(itemTanlabel, 2, PLAYER_TAN);
                    }
                    if (!itemTanlabel->getString().length()) {
                        char nstrName[64] = {0};
                        Npc[nNpcIndex].GetstrInfo(STR_SHOP_NAME, nstrName);
                        //itemTanlabel->setString(translate(nstrName).c_str());
						itemTanlabel->setString(nstrName);

                        if (tanCenterSpr) {
                            float nOffsetX = itemTanlabel->getContentSize().width /
                                             tanCenterSpr->getContentSize().width;
                            tanCenterSpr->setScaleX(nOffsetX);
                        }
                    }

                    char nTempSprPath[128];
                    int m_nWidth, m_nHeight, nFrams;
                    Texture2D *bgCur = NULL;
                    SPRFRAMSINFO nSprInfo;
                    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
                    if (!tanCenterSpr) 
					{
                        t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－中.spr");
                        //g_StrLower(nTempSprPath);
                        bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight,
                                                            &nFrams, &nSprInfo, TYPE_CONVER_ALL);
                        if (bgCur) {
                            tanCenterSpr = Sprite::createWithTexture(bgCur);

                            float nOffsetX = itemTanlabel->getContentSize().width /
                                             bgCur->getContentSize().width;
                            tanCenterSpr->setScaleX(nOffsetX);
							tanCenterSpr->setGlobalZOrder(-5); 
                            nNpcOtherNode->addChild(tanCenterSpr, 1, PLAYER_TAN_CEBTER);
                        }
                    }

                    if (!tanZuoSpr) 
					{
                        t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－左.spr");;
                        //g_StrLower(nTempSprPath);
                        bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight,
                                                            &nFrams, &nSprInfo, TYPE_CONVER_ALL);
                        if (bgCur) 
						{
                            tanZuoSpr = Sprite::createWithTexture(bgCur);
							tanZuoSpr->setGlobalZOrder(-6); 
                            nNpcOtherNode->addChild(tanZuoSpr, 1, PLAYER_TAN_ZUO);
                        }
                    }

                    if (!tanYouSpr) {
                        t_sprintf(nTempSprPath, "%s", "\\spr\\ui3\\摆摊\\摆摊头顶条－右.spr");
                        //g_StrLower(nTempSprPath);
                        bgCur = _getinidata.findinidata_one(nTempSprPath, 0, &m_nWidth, &m_nHeight,
                                                            &nFrams, &nSprInfo, TYPE_CONVER_ALL);
                        if (bgCur) 
						{
                            tanYouSpr = Sprite::createWithTexture(bgCur);
							tanYouSpr->setGlobalZOrder(-7); 
                            nNpcOtherNode->addChild(tanYouSpr, 1, PLAYER_TAN_YOU);
                        }
                    }
                } else {
                    if (itemTanlabel) {
                        nNpcOtherNode->removeChild(itemTanlabel, true);
                        itemTanlabel = NULL;
                    }

                    if (tanZuoSpr) {
                        nNpcOtherNode->removeChild(tanZuoSpr, true);
                        tanZuoSpr = NULL;
                    }

                    if (tanYouSpr) {
                        nNpcOtherNode->removeChild(tanYouSpr, true);
                        tanYouSpr = NULL;
                    }
                    if (tanCenterSpr) {
                        nNpcOtherNode->removeChild(tanCenterSpr, true);
                        tanCenterSpr = NULL;
                    }
                }

                if (npcSexspr)
                    npcSexspr->setVisible(false);

                switch (Npc[nNpcIndex].m_CurrentCamp) {
                    case camp_begin:  //????
                        break;
                    case camp_justice://????
                        //nNameColor = Color3B::ORANGE; //RGB: (255, 168, 94) - Mau cam nhat
						nNameColor = ccc3(255, 168, 94);
                        break;
                    case camp_evil:   //????
                        //nNameColor = Color3B::MAGENTA; //(255, 146, 255) - Mau tim nhat
						nNameColor = ccc3(255, 146, 255);
                        break;
                    case camp_balance://????
                        //nNameColor = Color3B::GREEN; //(85, 255, 145) - Mau xanh la nhat
						nNameColor = ccc3(85, 255, 145);
                        break;
                    case camp_free:
                        nNameColor = Color3B::RED;
                        break;
                    case camp_event:
                        nNameColor = ccc3(238, 18, 137);
                        break;
                    case camp_blue:
                        nNameColor = ccc3(74, 74, 255);
                        break;
                    case camp_green:
                        nNameColor = Color3B::GREEN;
                        break;
                    default:
                        break;
                }

                //objnamelabel->enableOutline(Color4B::BLACK,);
                //objnamelabel->setTextColor(Color4B::WHITE);

                objnamelabel->setColor(nNameColor);

                if (_openAutoPlyer > 0 && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex &&
                    Npc[nNpcIndex].m_FightMode) {
                    _openAutoPlyer--;
                    if (_openAutoPlyer <= 0 && !_clientOperation)//??? ??????? ????? ?????????
                        autoCallback(NULL, false);
                }

                if (IsChangeTong > 0 && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex) {
                    IsChangeTong--;
                    if (IsChangeTong <= 0) {
                        if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0]) {
#ifdef WIN32
                            Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNameID(g_FileName2Id(Npc[nNpcIndex].TongName));               //???????
#else
                            char nTempNmae[64];
                            t_sprintf(nTempNmae, "%s", Npc[nNpcIndex].TongName);
                            Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNameID(g_CheckFileExist(nTempNmae));
#endif
                        }

                        //autoCallback(NULL);

                        QueryAllChannel();//goi check kenh chat

                        KIniFile accinfo;
                        int nSkillIdx = 0, uGenre = 0;
                        char nStrPath[128];
                        bool iSave = false;
                        if (accinfo.Load(ACC_FILE_PATH, true)) {
                            char nTmepKey[64];
                            t_sprintf(nTmepKey, "skill_%u", g_FileName2Id(
                                    Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
                            if (accinfo.IsSectionExist(nTmepKey)) {
                                iSave = false;
                                accinfo.GetInteger(nTmepKey, "left", 0, &nSkillIdx);
                                accinfo.GetInteger(nTmepKey, "genre", 0, &uGenre);
                                accinfo.GetString(nTmepKey, "path", "", nStrPath, sizeof(nStrPath));
                            } else
                                iSave = true;

                            accinfo.Clear();
                        }

                        if (nSkillIdx > 0)
                           g_UiPlayerBar->setattackSprInfo(nSkillIdx, uGenre, nStrPath, iSave);
                        //******************************************************************************
                        for(int i = 0 ; i < MAX_FUZHUSKILL_COUNT ; i++)
                        {

                            int nSkillIdx_p = 0, nModel_p = 0, uGenre_p = 0;
                            char nStrPath_p[128];
                            if (accinfo.Load(ACC_FILE_PATH,
                                             true))    //load thong tin skill phim phu by tuanln 0917427342
                            {
                                char nTmepKey[64];
                                t_sprintf(nTmepKey, "skill_%u_%d", g_FileName2Id(
                                        Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name), i);
                                //t_sprintf(nTmepKey, "_%d", i);
                                CCLOG("nTmepKey 4765: %s", nTmepKey);
                                if (accinfo.IsSectionExist(nTmepKey)) {
                                    iSave = false;
                                    accinfo.GetInteger(nTmepKey, "right", 0, &nSkillIdx_p);
                                    accinfo.GetInteger(nTmepKey, "genre_p", 0, &uGenre_p);
                                    accinfo.GetInteger(nTmepKey, "model_p", 0, &nModel_p);									
                                    accinfo.GetString(nTmepKey, "path_p", "", nStrPath_p,
                                                      sizeof(nStrPath_p));

                                } else
                                    iSave = true;

                                accinfo.Clear();
                            }
							//phim chinh
                            if (nSkillIdx_p > 0)
                                g_UiPlayerBar->setaauxiliaryskillInfo(nSkillIdx_p, nModel_p, uGenre_p, nStrPath_p);
                            //*******************************End Add***********************************************
                        }
                    }
                }

                if (nIsShowTitle) 
				{//danh hieu bang chu
                    float nTempOffsetX = 0;
                    char nTempTongName[NAME_LENGHT];
                    ZeroMemory(nTempTongName, sizeof(nTempTongName));
                    if (Npc[nNpcIndex].m_nFigure >= 0 &&
                        Npc[nNpcIndex].TongName[0]) {//???? ?????????
                        //CCMessageBox("tongmane","test");

                        ccFontDefinition strokeTextDef;
                        strokeTextDef._fontSize = __FontSize;
                        strokeTextDef._fontName = std::string(_language_FontPath);//_language_FontPath
                        strokeTextDef._stroke._strokeEnabled = true;
                        strokeTextDef._stroke._strokeColor = Color3B::BLACK;
                        strokeTextDef._stroke._strokeSize = 2;
                        strokeTextDef._fontFillColor = Color3B::WHITE;
                        strokeTextDef._alignment = kCCTextAlignmentCenter;
                        ToneNameLabel = (LabelTTF *) nNpcOtherNode->getChildByTag(NPC_TONG);
                        //CCLOG("TongTitle: %s", Npc[nNpcIndex].TongTitle);
                        //t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName,translate(Npc[nNpcIndex].TongTitle).c_str());

                        switch (Npc[nNpcIndex].m_nFigure)  //??????
                        {
                            /*
                            enumTONG_FIGURE_MEMBER,				// ????
                            enumTONG_FIGURE_MANAGER,			    // ???
                            enumTONG_FIGURE_DIRECTOR,			// ????
                            enumTONG_FIGURE_MASTER,				// ????
                            */
                            case enumTONG_FIGURE_MEMBER://????
                                //t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(????)");
                                t_sprintf(nTempTongName, "%s [%s]", translate(Npc[nNpcIndex].TongName).c_str(), translate(strCoreInfo["TONG_FIGURE_MEMBER"].c_str()).c_str());
                                break;
                            case enumTONG_FIGURE_MANAGER:
                                //	t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(????)");
                                t_sprintf(nTempTongName, "%s [%s]", translate(Npc[nNpcIndex].TongName).c_str(), translate(strCoreInfo["TONG_FIGURE_MANAGER"].c_str()).c_str());
                                break;
                            case enumTONG_FIGURE_DIRECTOR: //????
                                //	t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(????)");
                                t_sprintf(nTempTongName, "%s [%s]", translate(Npc[nNpcIndex].TongName).c_str(), translate(strCoreInfo["TONG_FIGURE_DIRECTOR"].c_str()).c_str());
                                break;
                            case enumTONG_FIGURE_MASTER:
                                //	t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(????)");
                                t_sprintf(nTempTongName, "%s [%s]", translate(Npc[nNpcIndex].TongName).c_str(), translate(strCoreInfo["TONG_FIGURE_MASTER"].c_str()).c_str());
                                //CCLOG("TONG_FIGURE_MASTER: %s", strCoreInfo["TONG_FIGURE_MASTER"].c_str());
                                //CCLOG("TONG_FIGURE_MASTER: %s", translate(strCoreInfo["TONG_FIGURE_MASTER"].c_str()).c_str());
                                break;
                            default:
                                //t_sprintf(nTempTongName, "%s%s", Npc[nNpcIndex].TongName, "(????)");
                                t_sprintf(nTempTongName, "%s [%s]", Npc[nNpcIndex].TongName, translate(strCoreInfo["TONG_FIGURE_ANCHORITE"].c_str()).c_str());
                                break;
                        }
                        //t_sprintf(nTempTongName,Npc[nNpcIndex].TongName);

                        if (!ToneNameLabel) 
						{
                            ToneNameLabel = LabelTTF::createWithFontDefinition(nTempTongName, strokeTextDef);
                            //ToneNameLabel =  StrokeLabel::createWithAttribute(UTEXT(nTempTongName,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
                            // nTitleLabel =  LabelTTF::create(UTEXT(PlayerRank,1).c_str(),_language_FontPath,12);//Arial
                            ToneNameLabel->setColor(nNameColor);
                            ToneNameLabel->setPosition(ccp(0, nTempHeight + 13));
							ToneNameLabel->setGlobalZOrder(-8); 
                            nNpcOtherNode->addChild(ToneNameLabel, 1, NPC_TONG);
                        }
                        //CCLOG("nTempTongName 4895: %s", nTempTongName);
                        ToneNameLabel->setString(nTempTongName);
                        ToneNameLabel->setColor(nNameColor);
                        ToneNameLabel->setPosition(ccp(0, nTempHeight + 13));
                        nTempHeight += 14;

						//an bang
						ToneNameLabel->setVisible(!nIsHideName || nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex);
                    }
					else 
					{//????
                        ToneNameLabel = (LabelTTF *) nNpcOtherNode->getChildByTag(NPC_TONG);
                        if (ToneNameLabel)
                           nNpcOtherNode->removeChild(ToneNameLabel, true);
                    }
					
					if (Npc[nNpcIndex].m_CurNpcTitle > 0 || Npc[nNpcIndex].m_NpcTitle > 0) 
					{
                        char PlayerRank[32] = {0};
                        ccFontDefinition strokeTextDef;
                        strokeTextDef._fontSize = __FontSize;
                        strokeTextDef._fontName = std::string(
                                _language_FontPath);//_language_FontPath
                        strokeTextDef._stroke._strokeEnabled = true;
                        strokeTextDef._stroke._strokeColor = Color3B::BLACK;
                        strokeTextDef._stroke._strokeSize = 2;
                        strokeTextDef._fontFillColor = Color3B::MAGENTA;//Color3B::WHITE;
                        strokeTextDef._alignment = kCCTextAlignmentCenter;
                        if (Npc[nNpcIndex].m_CurNpcTitle > 0) 
						{//????????
                            nTitleLabel = (LabelTTF *) nNpcOtherNode->getChildByTag(PLAYER_TITLE);
                            g_PlayerTitle.GetString(1 + 1, "TitleName", "", PlayerRank, sizeof(PlayerRank));
                            //nTitleLabel =  LabelTTF::create(UTEXT(PlayerRank,1).c_str(),_language_FontPath,12,nSize,kCCTextAlignmentCenter);//Arial
                            if (!nTitleLabel) 
							{
                                nTitleLabel = LabelTTF::createWithFontDefinition(translate(PlayerRank).c_str(), strokeTextDef);
                                //  nTitleLabel =  StrokeLabel::createWithAttribute(UTEXT(PlayerRank,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
                                nTitleLabel->setColor(Color3B::MAGENTA);
                                nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
								nTitleLabel->setGlobalZOrder(-9); 
                                nNpcOtherNode->addChild(nTitleLabel, 1, PLAYER_TITLE);
                                //xep hang nhan vat
                            }

                            nTitleLabel->setString(translate(PlayerRank).c_str());
                            nTitleLabel->setPosition(ccp(0, nTempHeight + 13));

                        } 
						else 
							if (Npc[nNpcIndex].m_NpcTitle > 0) 
							{
                            nTitleLabel = (LabelTTF *) nNpcOtherNode->getChildByTag(PLAYER_TITLE);
                            g_PlayerTitle.GetString(Npc[nNpcIndex].m_NpcTitle + 1, "TitleName", "", PlayerRank, sizeof(PlayerRank));
                            //nTitleLabel =  LabelTTF::create(UTEXT(PlayerRank,1).c_str(),_language_FontPath,12,nSize,kCCTextAlignmentCenter);//Arial
                            if (!nTitleLabel) 
							{
                                // nTitleLabel =  StrokeLabel::createWithAttribute(UTEXT(PlayerRank,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
                                nTitleLabel = LabelTTF::createWithFontDefinition(translate(PlayerRank).c_str(), strokeTextDef);
                                nTitleLabel->setColor(Color3B::MAGENTA);
                                nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
								nTitleLabel->setGlobalZOrder(-9); 
                                nNpcOtherNode->addChild(nTitleLabel, 1, PLAYER_TITLE);
                            }
                            nTitleLabel->setString(translate(PlayerRank).c_str());
                            nTitleLabel->setPosition(ccp(0, nTempHeight + 13));
                        }
						else 
						{//????
                            nTitleLabel = (LabelTTF *) nNpcOtherNode->getChildByTag(PLAYER_TITLE);
                            if (nTitleLabel)
                                nNpcOtherNode->removeChild(nTitleLabel, true);
                        }
					}
						

                    if (Npc[nNpcIndex].m_btRankFFId > 0 && Npc[nNpcIndex].m_btRankFFId != 88 &&
                        Npc[nNpcIndex].m_btRankFFId != 99) {//spr???
                        //PaintHonor(m_btRankFFId,nMpsX,nMpsY,6);	         //???spr???
                        nPath = "\\spr\\skill\\special\\skill_heart.spr";  //?????????
                        //SetClientSpr(nPath,nMpsX,nMpsY+50,0,8);
                    }
                    //???
                    if (Npc[nNpcIndex].nReBorn > 0) 
					{
                        ReBornLabel = nNpcOtherNode->getChildByTag(PLAYER_REBORN);
                        if (!ReBornLabel) 
						{
                            nPath = "\\spr\\skill\\others\\totempole_phoenix.spr";
                            ReBornLabel = KuiShowSprite::create(nPath, 0, nTempHeight + 20, this,
                                                                callfuncN_selector(
                                                                        KgameWorldVN::closeShowSpritePad),
                                                                0, false);
                            ((KuiShowSprite *) ReBornLabel)->setShowVisible(true);
							ReBornLabel->setGlobalZOrder(-10); 
                            nNpcOtherNode->addChild(ReBornLabel, 1, PLAYER_REBORN);
                        }
                        CCSize nTempSize = ((KuiShowSprite *) ReBornLabel)->getShowSize();
                        ((KuiShowSprite *) ReBornLabel)->setShowPosition(0 - nTempSize.width / 2,
                                                                         nTempHeight + 20);
                    }
					else 
					{
                        if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_REBORN)) {
                            ((KuiShowSprite *) nTempNode)->removeShowSprite();
                            nNpcOtherNode->removeChild(nTempNode, true);
                        }
                    }
                    //gm
                    if (Npc[nNpcIndex].m_isGm == 1) {
                        _gmLabel = nNpcOtherNode->getChildByTag(PLAYER_GM);

                        if (!_gmLabel) 
						{
                            nPath = "\\spr\\gm\\gmvn.spr";
                            _gmLabel = KuiShowSprite::create(nPath, 0, 0, this, callfuncN_selector(
                                    KgameWorldVN::closeShowSpritePad), 0, false);
                            ((KuiShowSprite *) _gmLabel)->setShowVisible(true);
							_gmLabel->setGlobalZOrder(-11); 
                            nNpcOtherNode->addChild(_gmLabel, 1, PLAYER_GM);
                        }

                        CCSize nTempSize = ((KuiShowSprite *) _gmLabel)->getShowSize();
                        ((KuiShowSprite *) _gmLabel)->setShowPosition(0 - nTempSize.width / 2,
                                                                      nTempHeight + 22);
                    } else {
                        if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_GM)) {
                            ((KuiShowSprite *) nTempNode)->removeShowSprite();
                            nNpcOtherNode->removeChild(nTempNode, true);
                        }
                    }

                    //vip 
                    if (Npc[nNpcIndex].m_IsVip) {
                        vipLabel = nNpcOtherNode->getChildByTag(PLAYER_VIP);
                        if (!vipLabel) {
                            nPath = "\\spr\\skill\\门派进阶\\金.spr";
                            switch (Npc[nNpcIndex].m_Series) {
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
                            vipLabel = KuiShowSprite::create(nPath, 0, 0, this, callfuncN_selector(
                                    KgameWorldVN::closeShowSpritePad), 0, false);
                            ((KuiShowSprite *) vipLabel)->setShowVisible(true);
							vipLabel->setGlobalZOrder(-12); 
                            nNpcOtherNode->addChild(vipLabel, 1, PLAYER_VIP);
                        }

                        CCSize nTempSize = ((KuiShowSprite *) vipLabel)->getShowSize();
                        ((KuiShowSprite *) vipLabel)->setShowPosition(0 - nTempSize.width / 2,
                                                                      -nTempSize.height /
                                                                      4 /*nTempHeight- 20*/);
                    } else {
                        if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_VIP)) {
                            ((KuiShowSprite *) nTempNode)->removeShowSprite();
                            nNpcOtherNode->removeChild(nTempNode, true);
                        }
                    }
                    //CCNode *nTempNode=NULL;
                    if (Npc[nNpcIndex].m_PifengType > 0) 
					{
                        nTempNode = PaintPifeng(Npc[nNpcIndex].m_PifengType, nNpcOtherNode, 0,nOffHeight - 20);
                        if (nTempNode) 
						{
                            CCSize nTempSize = ((KuiShowSprite *) nTempNode)->getShowSize();
                            ((KuiShowSprite *) nTempNode)->setShowPosition(0 - nTempSize.width - 15, nOffHeight - nTempSize.height / 2);
                        }
                        // objnamelabel->setPosition(ccp(0,nOffHeight));
                    } 
					else 
					{
                        if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_PIFENG)) {
                            ((KuiShowSprite *) nTempNode)->removeShowSprite();
                            nNpcOtherNode->removeChild(nTempNode, true);
                        }
                    }

                    objnamelabel->setPosition(ccp(0, nOffHeight));
                    Sprite *sitOrHorse = (Sprite *) nNpcOtherNode->getChildByTag(
                            PLAYER_SIT_HORSE);
                    if (Npc[nNpcIndex].m_MaskType > 0) {
                        int m_nWidth, m_nHeight, nFrams;
                        Texture2D *bgCur = NULL;
                        SPRFRAMSINFO nSprInfo;
                        ZeroMemory(&nSprInfo, sizeof(nSprInfo));
                        nPath = NULL;
                        if (Npc[nNpcIndex].m_bRideHorse)  //????????? ???????
                            nPath = "\\spr\\ui3\\npc\\actionicon_ridehorse.spr";//Spr
                        else if (Npc[nNpcIndex].m_Doing == do_sit)
                            nPath = "\\spr\\ui3\\npc\\actionicon_sit.spr";

                        if (!sitOrHorse && nPath) {
                            bgCur = _getinidata.findinidata_one(nPath, 0, &m_nWidth, &m_nHeight,
                                                                &nFrams, &nSprInfo,
                                                                TYPE_CONVER_COUNT);
                            if (bgCur) {
                                sitOrHorse = Sprite::createWithTexture(bgCur);
                                sitOrHorse->setAnchorPoint(ccp(0, 0));
								sitOrHorse->setGlobalZOrder(-13); 
                                nNpcOtherNode->addChild(sitOrHorse, 1, PLAYER_SIT_HORSE);
                            }
                        }
                        if (!nPath && sitOrHorse) {
                            nNpcOtherNode->removeChild(sitOrHorse, true);
                            sitOrHorse = NULL;
                        }

                        if (sitOrHorse)
                            sitOrHorse->setPosition(ccp(objnamelabel->getContentSize().width / 2 + 5,
                                        1.0 * nOffHeight -
                                        sitOrHorse->getContentSize().height / 2));
                    } else {//
                        if (sitOrHorse)
                            nNpcOtherNode->removeChild(sitOrHorse, true);
                    }
                } else {//????????????????????????
                    CCNode *nTempNode = NULL;
                    if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_PIFENG)) {
                        ((KuiShowSprite *) nTempNode)->removeShowSprite();
                        nNpcOtherNode->removeChild(nTempNode, true);
                    }

                    if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_REBORN)) {
                        ((KuiShowSprite *) nTempNode)->removeShowSprite();
                        nNpcOtherNode->removeChild(nTempNode, true);
                    }

                    if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_GM)) {
                        ((KuiShowSprite *) nTempNode)->removeShowSprite();
                        nNpcOtherNode->removeChild(nTempNode, true);
                    }

                    if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_VIP)) {
                        ((KuiShowSprite *) nTempNode)->removeShowSprite();
                        nNpcOtherNode->removeChild(nTempNode, true);
                    }

                    if (nTempNode = nNpcOtherNode->getChildByTag(PLAYER_SIT_HORSE))
                    {
                        nNpcOtherNode->removeChild(nTempNode, true);

                    }


                    nTitleLabel = (LabelTTF *) nNpcOtherNode->getChildByTag(PLAYER_TITLE);
                    if (nTitleLabel)
                        nNpcOtherNode->removeChild(nTitleLabel, true);

                    nTitleLabel = (LabelTTF *) nNpcOtherNode->getChildByTag(NPC_TONG);
                    if (nTitleLabel)
                        nNpcOtherNode->removeChild(nTitleLabel, true);

                    objnamelabel->setPosition(ccp(0, nOffHeight));
                }


                if (m_Kind == kind_player && itemTanlabel) {
                    itemTanlabel->setColor(Color3B::YELLOW);
                    itemTanlabel->setPosition(ccp(0, nTempHeight + 30));

                    if (tanZuoSpr) {
                        tanZuoSpr->setPosition(ccp(-itemTanlabel->getContentSize().width / 2 -
                                                   tanZuoSpr->getContentSize().width / 2,
                                                   nTempHeight + 30));
                    }

                    if (tanCenterSpr) {
                        tanCenterSpr->setPosition(ccp(0, nTempHeight + 30));
                    }

                    if (tanYouSpr) {
                        tanYouSpr->setPosition(ccp(itemTanlabel->getContentSize().width / 2 +
                                                   tanYouSpr->getContentSize().width / 2,
                                                   nTempHeight + 30));
                    }
                }
//chatLayer->_setPosition(ccp(bgChat->getPosition().x, bgChat->getPosition().y + 58)); //layer khi moi vao game

                if (m_Kind == kind_player && nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex) {
                    int h = 0;
                    objautoplaylabel = nNpcOtherNode->getChildByTag(PLAYER_AUTO);
                    if (nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex && (g_pCoreShell && g_pCoreShell->GetAutoplayid()))    //??????????
                    {	//icon auto
                        if (!objautoplaylabel) 
						{
                            //h = nTempHeight + 2;
                           // if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
                            //    h = nTempHeight - 12;
                            nPath = "\\ui\\auto\\state_autofight.spr";
                            objautoplaylabel = KuiShowSpriteVN::create(nPath, -60, chatLayer->getPosition().y - 150/*-100/*h + 15*/, this,
                                                                       callfuncN_selector(
                                                                               KgameWorldVN::closeShowSpritePad),
                                                                       0, true,
                                                                       RUIMAGE_RENDER_FLAG_REF_SPOT);
                            ((KuiShowSprite *) objautoplaylabel)->setShowVisible(true);
                            ((KuiShowSpriteVN *) objautoplaylabel)->SetFramePerSec(60);
							objautoplaylabel->setGlobalZOrder(-14); 
                            nNpcOtherNode->addChild(objautoplaylabel, 1, PLAYER_AUTO);
                        }
                        else
                        {
                            //CCLOG("objautoplaylabel 4755");
                        }
                    } else {
                        //CCLOG("objautoplaylabel 4761");
                        if (objautoplaylabel) {
                            CCLOG("objautoplaylabel 4763");
                            ((KuiShowSprite *) objautoplaylabel)->removeShowSprite();
                            nNpcOtherNode->removeChild(objautoplaylabel, true);
                            objautoplaylabel = NULL;
                        }
                        else
                        {
                            //CCLOG("objautoplaylabel 4770");

                            nNpcOtherNode->removeChild(objautoplaylabel, true);
                            objautoplaylabel = NULL;
                        }
                    }

                    if (g_pCoreShell && g_pCoreShell->GetAutoplayid()) {
                        if (objautoplaylabel) {
                            h = nTempHeight + 2;
                            if (Npc[nNpcIndex].m_nFigure >= 0 && Npc[nNpcIndex].TongName[0])
                                h = nTempHeight - 12;

                            CCSize nTempSize = ((KuiShowSprite *) objautoplaylabel)->getShowSize();
						    ((KuiShowSprite *) objautoplaylabel)->setShowPosition(-60, chatLayer->getPosition().y - 150 /*h +15*/);//ccp(0,nOffHeight+20)  nTempSize.width/2
                        }
                    }
                }
                //CCLOG("Set HP Player");

                npcLifespr->setPosition(ccp(20, nOffHeight - 12));// HP Player
                //kiem tra co ngua hay ko
                npcLifespr_bg->setPosition(ccp(20, nOffHeight - 12));

                //CCLOG("equip_horse1: %d", itempart_horse);

                Texture2D *plifeTexture = NULL;
                Texture2D *plifeTexture_bg = NULL;
                //Texture2D *pexTexture = NULL;
                //Texture2D *pexTexture_bg = NULL;
                CCRect CCRectLife = CCRectMake(0, 0, 0, 0);
                //0  ??????? 1 ????? 2 ????
                int nPk = Npc[nNpcIndex].m_nPKFlag;//Player[Npc[nNpcIndex].GetNpcPepoleID()].m_cPK.GetNormalPKState();//g_pCoreShell->GetGameData(GDI_PK_SETTING,0,0);
                switch (nPk) 
				{
                    case 0: {//????
                        plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_normal.png");
                    }
                        break;
                    case 1: 
					{//????
                        plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_pk.png");//life_pk
                    }
                        break;
                    case 2: 
					{//???
                        plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_killer.png");
                    }
                        break;
                    default:
                        break;
                }

                if (Npc[nNpcIndex].nPKValue >= 10)
                {
                    plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_tusha.png");
                }


                if (Npc[nNpcIndex].m_dwID ==
                    Player[CLIENT_PLAYER_INDEX].m_cPK.GetEnmityPKAimNpcID() &&
                    Player[CLIENT_PLAYER_INDEX].m_cPK.GetEnmityPKState() ==
                    enumPK_ENMITY_STATE_PKING)
                {
                    plifeTexture = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_deathmatch.png");
                }


                if (plifeTexture) {
                    CCRectLife.size = plifeTexture->getContentSize();
                    //npcLifespr->setTexture(plifeTexture);
                    //npcLifespr->setTextureRect(CCRectLife, false, CCRectLife.size);
                    npcLifespr->initWithTexture(plifeTexture);
                    //npcLifespr->setColor(ccColor3B::ORANGE);
                    plifeTexture_bg = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_bg.png");
                    if(plifeTexture_bg)
                    {
                        //CCRectLife.size = plifeTexture_bg->getContentSize();
                        npcLifespr_bg->initWithTexture(plifeTexture_bg);
                    }
                }



                //CCLOG("nCurLife: %.0f", nCurLife);
                //CCLOG("nCurMaxLife: %.0f", nCurMaxLife);

                float currentScaleX_bg = npcLifespr_bg->getScaleX();
                float newScaleX = (nCurLife / nCurMaxLife);
                //CCLOG("newScaleX: %.2f", newScaleX);
                Texture2D *plifeTexturePlayer = NULL;
                if(nPk == 0) {
                    if ((newScaleX * 100) > 40 && (newScaleX * 100) < 70) {
                        //chuyen thanh mau vang
                        plifeTexturePlayer = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_deathmatch.png");
                        npcLifespr->initWithTexture(plifeTexturePlayer);
                    } else if ((newScaleX * 100) <= 40) {
                        //mau do
                        plifeTexturePlayer = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_tusha.png");
                        npcLifespr->initWithTexture(plifeTexturePlayer);
                    } else if ((newScaleX * 100) >= 70) {
                        //mau do
                        plifeTexturePlayer = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_normal.png");
                        npcLifespr->initWithTexture(plifeTexturePlayer);
                    }
                }
                //CCLOG("4914 nOffHeight: %d", nOffHeight);
                npcLifespr->setScaleX(newScaleX);
                //npcLifespr_bg->setScaleX(currentScaleX_bg);
                float positionOffsetX = ( newScaleX - 1) * npcLifespr->getContentSize().width * 0.5f;
                //CCLOG("positionOffsetX: %.2f", positionOffsetX);
                npcLifespr->setPositionX(npcLifespr->getPositionX() + positionOffsetX -20);
                //CCLOG("positionOffsetX  2");
                float positionOffsetX_bg = ( -1) * npcLifespr_bg->getContentSize().width * 0.5f;
                //npcLifespr_bg->setPositionX(npcLifespr_bg->getPositionX() + positionOffsetX_bg);
                npcLifespr_bg->setPosition(ccp(npcLifespr_bg->getPositionX() + positionOffsetX_bg , nOffHeight - 12));

                //npcEx->setPos(ccp(0,-100));
                //npcEx_bg->setPos(ccp(-100,-200));



                //CCLOG("4925 nOffHeight: %d", nOffHeight);

                //CCLOG("positionOffsetX  3");
                //npcLifespr->setScaleX(nCurScaleX);

                //if (relation_enemy == NpcSet.GetRelation(nNpcIndex, Player[CLIENT_PLAYER_INDEX].m_nIndex) &&
                //	Npc[nNpcIndex].m_Kind == kind_player/* && nPk != 2*/)
                //{
                //	npcLifespr->setVisible(false);
                //	break;
                //}
                //if (!npcLifespr->isVisible())
                //	npcLifespr->setVisible(true);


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
            case kind_dialoger: {
                if (objnamelabel)
                    objnamelabel->setPosition(ccp(0, nOffHeight / 2 + 50));
                if (npcSexspr)
                    npcSexspr->setPosition(
                            ccp(objnamelabel->getContentSize().width, nOffHeight / 2));
                if (npcLifespr)
                    npcLifespr->setVisible(false);
                if (npcSexspr)
                    npcSexspr->setVisible(false);

                chatPosOffset = nOffHeight / 2 + 60;
            }
                break;
            case kind_partner:
            case kind_normal: {
                if (!objnamelabel) break;

                int nType = Npc[nNpcIndex].m_cGold.GetGoldType();  //???????????0?????
                int nVal = 0;
                g_NpcSetting.GetInteger(Npc[nNpcIndex].m_NpcSettingIdx + 2, "AuraSkillId", 0,
                                        &nVal);

                if (nType == 0 && nVal == 0)
                    nNameColor = Color3B::WHITE;         //??????????
                else if (nType == 1)
                    nNameColor = Color3B::GREEN;            // ???  ???
                else if (nType >= 2 && nType <= 4) {
                    nNameColor.r = 100;
                    nNameColor.g = 100;
                    nNameColor.b = 255;
                    //dwColor=TGetColor("100,100,255");//???100,100,255 ???? 0,0,160
                } else if (nType >= 5 && nType <= 11) {
                    nNameColor.r = 234;
                    nNameColor.g = 189;
                    nNameColor.b = 11;
                    //dwColor=TGetColor("234,189,11"); //GetColor(" 255,255,0");
                } else if (nType >= 12 && nType <= 16) {
                    nNameColor.r = 255;
                    nNameColor.g = 62;
                    nNameColor.b = 62;
                    //dwColor=TGetColor("255,62,62");	//   ???"210,0,0"
                } else {
                    if (nVal > 0) {
                        nNameColor.r = 234;
                        nNameColor.g = 189;
                        nNameColor.b = 11;
                    }
                }
                char seriesPath[128];
                ZeroMemory(seriesPath, sizeof(seriesPath));
                switch (Npc[nNpcIndex].m_Series) {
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

                npcSexspr = (Sprite *) nNpcOtherNode->getChildByTag(NPC_SEX);

                if (!npcSexspr) 
				{
                    int m_nWidth, m_nHeight, nFrams;
                    Texture2D *bgCur = NULL;
                    SPRFRAMSINFO nSprInfo;
                    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
                    g_StrLower(seriesPath);
                    bgCur = _getinidata.findinidata_one(seriesPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_COUNT);
                    if (bgCur) 
					{
                        npcSexspr = Sprite::createWithTexture(bgCur);
                        nNpcOtherNode->addChild(npcSexspr, 1, NPC_SEX);
                    }
                }
				//an he npc
				npcSexspr->setVisible(!nIsHideName || nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex);				
				
                int nNpcoffY;
                if (_clientlanguage != LANGUAGE_KIND_CN)
                    nNpcoffY = nOffHeight/* - objnamelabel->getContentSize().height*/;
                else
                    nNpcoffY = nOffHeight/* - objnamelabel->getContentSize().height*/;

                objnamelabel->setColor(nNameColor);

                if (Npc[nNpcIndex].m_Kind == kind_partner) {
                    switch (Npc[nNpcIndex].m_CurrentCamp) {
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
                    npcSexspr->setPosition(ccp(0 - npcSexspr->getContentSize().width / 2 -
                                               objnamelabel->getContentSize().width / 2, nNpcoffY));

                objnamelabel->setPosition(ccp(0, nNpcoffY));
                if (_clientlanguage != LANGUAGE_KIND_CN)
                    nNpcoffY -= 15;
                else
                    nNpcoffY -= 10;



                npcLifespr->setPosition(ccp(0, nNpcoffY)); //hp NPC
                npcLifespr_bg->setPosition(ccp(0, nNpcoffY));

                //CCLOG("nNpcoffY: %d", nNpcoffY);
                //npcLifespr->setPosition(ccp(NewscrX, visibleSize.height - NewscrY+ nNpcoffY));
                //npcLifespr->setScaleX(nCurScaleX);


				float newScaleX = (nCurLife / nCurMaxLife);
                //CCLOG("newScaleX 5002: %.2f", newScaleX);
                npcLifespr->setScaleX(newScaleX);
                Texture2D *plifeTextureNPC = NULL;
                Texture2D *plifeTextureNPC_BG = NULL;
                plifeTextureNPC_BG = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_bg.png");
                if(plifeTextureNPC_BG)
                {
                    npcLifespr_bg->initWithTexture(plifeTextureNPC_BG);
                }

                if((newScaleX * 100) > 40 && (newScaleX * 100) < 70)
                {
                    //chuyen thanh mau vang
                    plifeTextureNPC = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_deathmatch.png");
                    npcLifespr->initWithTexture(plifeTextureNPC);
                }
                else if((newScaleX * 100) <= 40)
                {
                    //mau do
                    plifeTextureNPC = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_tusha.png");
                    npcLifespr->initWithTexture(plifeTextureNPC);
                }
                else if((newScaleX * 100) >= 70)
                {
                    //mau do
                    plifeTextureNPC = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_normal.png");
                    npcLifespr->initWithTexture(plifeTextureNPC);
                }
				
/*				
				static Texture2D* plifeTextureNPC_BG = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_bg.png");
				static Texture2D* plifeTextureNPC_Normal = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_normal.png");
				static Texture2D* plifeTextureNPC_Deathmatch = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_deathmatch.png");
				static Texture2D* plifeTextureNPC_Tusha = CCTextureCache::sharedTextureCache()->addImage("ui/state/life_tusha.png");
						
				float newScaleX = (nCurLife / nCurMaxLife);
				npcLifespr->setScaleX(newScaleX);

				// ??t background n?u ch?a có
				if (npcLifespr_bg->getTexture() != plifeTextureNPC_BG) {
					npcLifespr_bg->setTexture(plifeTextureNPC_BG);
				}

				// Xác ??nh texture m?i
				Texture2D* newTexture = nullptr;
				if ((newScaleX * 100) > 40 && (newScaleX * 100) < 70) {
					newTexture = plifeTextureNPC_Deathmatch;
				} else if ((newScaleX * 100) <= 40) {
					newTexture = plifeTextureNPC_Tusha;
				} else {
					newTexture = plifeTextureNPC_Normal;
				}

				// Ch? ??i texture n?u c?n thi?t
				if (npcLifespr->getTexture() != newTexture) {
					npcLifespr->setTexture(newTexture);
				}
*/
				
				
                float positionOffsetX = ( newScaleX - 1) * npcLifespr->getContentSize().width * 0.5f;
                //CCLOG("positionOffsetX: %.2f", positionOffsetX);
                npcLifespr->setPositionX(npcLifespr->getPositionX() + positionOffsetX);

                chatPosOffset = nOffHeight / 2 + 60;
				
				//thanh mau npc
				npcLifespr->setVisible(!nIsHideName || nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex);	
				npcLifespr_bg->setVisible(!nIsHideName || nNpcIndex == Player[CLIENT_PLAYER_INDEX].m_nIndex);	
            }
                break;
            default: {
                if (npcLifespr)
                    npcLifespr->setVisible(false);
                if (npcSexspr)
                    npcSexspr->setVisible(false);
            }
                break;
        }

        auto *colorLayer = nNpcOtherNode->getChildByTag(PLAYER_SHOWMSG);

        if (Npc[nNpcIndex].m_nChatContentLen > 0) {
            if (!colorLayer) 
			{
                colorLayer = KuiTopchat::create(Npc[nNpcIndex].m_szChatBuffer, Npc[nNpcIndex].Name,
                                                0, chatPosOffset, this, NULL);
				colorLayer->setGlobalZOrder(-16); 								
                nNpcOtherNode->addChild(colorLayer, 1, PLAYER_SHOWMSG);
                //ccMessageBox_new(Npc[nNpcIndex].m_szChatBuffer);
            }
            ((KuiTopchat *) colorLayer)->Show(Npc[nNpcIndex].m_szChatBuffer, Npc[nNpcIndex].Name);
            //((KuiTopchat *)colorLayer)->setChatPosition(ccp(0, nTempHeight + 55));
        } else {
            if (colorLayer)
                nNpcOtherNode->removeChildByTag(PLAYER_SHOWMSG);
        }

    }  //END IF nNpcOtherNode
}

void KgameWorldVN::openStorebox() {
    if (m_NpcDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
        m_NpcDialogPadIsOpen = false;
    }
    if (m_talkDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
        m_talkDialogPadIsOpen = false;
    }
    if (m_storeboxPadIsOpen)
        this->removeChildByTag(OBJ_NODE_STORE, true);

    if (m_itemsPadIsOpen)
        this->removeChildByTag(OBJ_NODE_ITEM, true);

    nOpenUiState = BTN_ITME_SAVE;

    CCLayer *sstoreDialogLayer;// = KuistoreBox::create("", this, callfuncN_selector(KgameWorld::closestorePadCallback));
    sstoreDialogLayer = KuistoreBoxVN::create("", this, callfuncN_selector(
            KgameWorldVN::closestorePadCallback));

    this->addChild(sstoreDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_STORE);
    m_storeboxPadIsOpen = true;
	
	g_pCoreShell->SetNpcCurPos();//dung yen
	
    /*CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
	((KuiItem_New*)sItemsLayer)->setTouchModel(false);*/

    CCLayer *sItemsLayer;
    sItemsLayer = KuiItemVN::create(BTN_ITME_BAOFU, this,
                                    callfuncN_selector(KgameWorldVN::closeItemPadCallback), KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH);
    ((KuiItemVN *) sItemsLayer)->setTouchModel(false);


    m_itemsPadIsOpen = true;
    this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}

void KgameWorldVN::UpdateExBox(KUiObjAtRegion *pItem, int bAdd, int exBoxIndex) {
    Node *ItemPad = NULL;
    ItemPad = /*(KuistoreBox *)*/this->getChildByTag(OBJ_NODE_STORE);

    if (ItemPad)
        ((KuistoreBoxVN *) ItemPad)->UpdateExItem(pItem, bAdd, exBoxIndex);

}

void KgameWorldVN::UpdateStoreBox(KUiObjAtRegion *pItem, int bAdd) {
    Node *ItemPad = NULL;
    ItemPad =/* (KuistoreBox *)*/this->getChildByTag(OBJ_NODE_STORE);

    if (ItemPad)
        ((KuistoreBoxVN *) ItemPad)->UpdateItem(pItem, bAdd);

    //if (ItemPad)
    //	ItemPad->UpdateItem(pItem, bAdd);
}

void KgameWorldVN::OpenPlayerTradeDialog(KUiPlayerItem *pDest) {
    if (m_tradePadIsOpen) this->removeChildByTag(OBJ_NODE_TRADE, true);

    if (m_playerfunPadIsOpen && sfunLayer) {
        ((Kuiplayerfun *) sfunLayer)->_removeDelegate(false);
        sfunLayer->setVisible(false);
        /*else
		{
		((Kuiplayerfun *)sfunLayer)->_removeDelegate(true);
		sfunLayer->setVisible(true);
		}*/
    }
    closeDialog();
    KuiPlayerTradeVN *tradeLayer = KuiPlayerTradeVN::create(pDest, this, callfuncN_selector(
            KgameWorldVN::closetradePadCallback));
    this->addChild(tradeLayer, ORDER_UI_DIALOD, OBJ_NODE_TRADE);
    m_tradePadIsOpen = true;
    setDialogEnble(false);
}

void KgameWorldVN::UpdateTradeOperData() {
    if (m_tradePadIsOpen) {
        KuiPlayerTradeVN *nTempPad = (KuiPlayerTradeVN *) this->getChildByTag(OBJ_NODE_TRADE);
        if (nTempPad)
            nTempPad->UpdateTradeOperData();
    }
}

void KgameWorldVN::UpdateTradeEnd()    //???????
{
    KuiPlayerTradeVN *nCurTrade = (KuiPlayerTradeVN *) this->getChildByTag(OBJ_NODE_TRADE);

    if (nCurTrade) {
        m_tradePadIsOpen = false;
        nCurTrade->__ClosePad();
    }
}

//?????????
void KgameWorldVN::OnTarChangedItem(KUiObjAtRegion *pObj, int bAdd) {
    //if (m_tradePadIsOpen)
    //{
    //nguoi choi khac them vat pham vao
    CCLOG("KgameWorldVN::OnTarChangedItem 5696 add money and equi");
    KuiPlayerTradeVN *nTempPad = (KuiPlayerTradeVN *) this->getChildByTag(OBJ_NODE_TRADE);
    if (nTempPad)
        nTempPad->UpdateTarGiveItem(pObj, bAdd);
    //}
}

//??????????
void KgameWorldVN::OnSelfChangedItem(KUiObjAtRegion *pObj, int bAdd) {
    if (m_tradePadIsOpen) {
        KuiPlayerTradeVN *nTempPad = (KuiPlayerTradeVN *) this->getChildByTag(OBJ_NODE_TRADE);
        if (nTempPad)
            nTempPad->UpdateGiveItem(pObj, bAdd);
    }
}

void KgameWorldVN::buttonFinish() {
    CCLOG("buttonFinish 5232");
    if (actionManager && _MainButton_State)
        actionManager->removeAllActionsFromTarget(_MainButton_State);
    //them set toa do hp bg
}


void KgameWorldVN::mianHorseCallback(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLOG("BTN HOUSE 5332");
    if (g_pCoreShell)
        g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, PA_RIDE, 0);

    if (pSender) {
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(
                ccp(pNode->getPosition().x + origin.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, pNode->getPosition().y + origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                                               callfunc_selector(
                                                                                       KgameWorldVN::buttonFinish)),
                                                            NULL));
    }
}

bool KgameWorldVN::InAuxiliary(int nSkillID) {
    for (int i = 0; i < MAX_FUZHUSKILL_COUNT; ++i) {
        if (auxiliaryskill[i].m_skillidx == nSkillID) {
            return true;
        }
    }
    return false;
}

void KgameWorldVN::ccMessageBox_new(char *title, char *warmtext, bool isClear, int nShowKind, int nType,
                               int ver) {

    if (nShowKind == 2) {//???????????? ?????
        KuiWarnInfo *nTempNode = (KuiWarnInfo *) this->getChildByTag(OBJ_NODE_WARNING);
        if (nTempNode && nTempNode->getShowKind() == nShowKind) //???????  ?????
        {
            if (!m_bIsClientConnecting)  //????????????? ??????????
                nTempNode->sendAccInfoToRelink();

            return;
        }
        //?????????? ????????
        closeDialog(true);

        if (_ItemImmediaBoxLayer)
            ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->clearItemData();
        _quitGame(true); //????? g_pClient??? ?????????
    }

    if (isClear)
        this->removeChildByTag(OBJ_NODE_WARNING, true);

    this->addChild(KuiWarnInfo::ccMessageBox_new(title, warmtext, nShowKind, nType, ver),
                   ORDER_UI_DIALOD, OBJ_NODE_WARNING);
}

void KgameWorldVN::UpdateItemImmediacyBox() {
    for (int i = 0; i < UPB_IMMEDIA_ITEM_COUNT; i++)
        ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->UpdateImmediaItem(i, CGOG_NOTHING, 0);
    ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->TempUpdataImmediacy();
}

void KgameWorldVN::OpenViewStateDialog(KUiPlayerItem *pDest) {
    if (!pDest) return;
    CCLOG("Name: %s", pDest->Name);
    CCLOG("uId: %d", pDest->uId);
    CCLOG("nIndex: %d", pDest->nIndex);
    CCLOG("nData: %d", pDest->nData);
    CCLOG("BZname: %s", pDest->BZname);
    CCLOG("nShopType: %d", pDest->nShopType);
    CCLOG("KgameWorldVN nApplyStartPos: %d", pDest->nApplyStartPos);
    if (m_NpcDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
        m_NpcDialogPadIsOpen = false;
    }

    if (m_talkDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
        m_talkDialogPadIsOpen = false;
    }

    if (m_npcshopPadIsOpen)
        this->removeChildByTag(OBJ_NODE_NPCSHOP, true);

    if (m_viewPadIsOpen)
        this->removeChildByTag(OBJ_NODE_VIEW, true);

    m_ViewPlayerID = pDest->nIndex;

    CCLayer *viewDialogLayer = KuiViewRoleStateVN::create(pDest, this, callfuncN_selector(
            KgameWorldVN::closeViewPadCallback));
    this->addChild(viewDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_VIEW);
    m_viewPadIsOpen = true;
}

void KgameWorldVN::openGive(char *pszTitle, char *pszInitString, int nNum, char *pszCallback,
                            char *pszError) {
    if (m_givePadIsOpen)
        this->removeChildByTag(OBJ_NODE_GIVE, true);

    if (m_itemsPadIsOpen) {
        m_itemsPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_ITEM, true);
    }

    nOpenUiState = BTN_ITME_GIVE;

    CCLayer *giveLayer = KuiGiveVN::create(pszTitle, pszInitString, nNum, pszCallback, pszError,
                                           this,
                                           callfuncN_selector(KgameWorldVN::closegivePadCallback));
    m_givePadIsOpen = true;
    this->addChild(giveLayer, ORDER_UI_DIALOD, OBJ_NODE_GIVE);

    CCLayer *sItemsLayer = KuiItemVN::create(nOpenUiState, this, callfuncN_selector(
            KgameWorldVN::closeItemPadCallback), KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH);
    ((KuiItemVN *) sItemsLayer)->setTouchModel(false);

    m_itemsPadIsOpen = true;
    this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}

void KgameWorldVN::OpenPlayerShopDialog(KUiPlayerItem *pDest) {
    CCLOG("KgameWorldVN OpenPlayerShopDialog 5489");
    //pDest->nData = 1;
    //mPlayerShopName[64] = {0};
    //mPlayerShopIndex = 0;

//    strcpy(pDest->Name, g_GameWorld->mPlayerShopName);
//    pDest->nIndex = g_GameWorld->mPlayerShopIndex;

	setPaintDinhGia(true);

	g_GameWorld->m_PlayerShopUID = pDest->uId;
    CCLOG("KgameWorldVN OpenPlayerShopDialog Name: %s", pDest->Name);
    CCLOG("KgameWorldVN OpenPlayerShopDialog uId: %d", pDest->uId);
    CCLOG("KgameWorldVN OpenPlayerShopDialog nIndex: %d", pDest->nIndex);
    CCLOG("KgameWorldVN OpenPlayerShopDialog nData: %d", pDest->nData);
    CCLOG("KgameWorldVN OpenPlayerShopDialog BZname: %s", pDest->BZname);
    CCLOG("KgameWorldVN OpenPlayerShopDialog nShopType: %d", pDest->nShopType);
    CCLOG("KgameWorldVN OpenPlayerShopDialog KgameWorldVN nApplyStartPos: %d", pDest->nApplyStartPos);
//    if(pDest->nData == 0)
//    {
//        pDest->nData = 1;
//    }

    if (m_NpcDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
        m_NpcDialogPadIsOpen = false;
    }

    if (m_talkDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
        m_talkDialogPadIsOpen = false;
    }
    if (m_npcshopPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
        m_npcshopPadIsOpen = false;
    }
    if (m_tanweoPadIsOpen)
        this->removeChildByTag(OBJ_NODE_PLAYERSHOP, true);

    if (!pDest) return;

    CCLayer *playershopDialogLayer = KuiPlayerShop::create(pDest, this, callfuncN_selector(
            KgameWorldVN::playershopPadCallback));

    this->addChild(playershopDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_PLAYERSHOP);
    m_tanweoPadIsOpen = true;
}

void KgameWorldVN::huodongCallback(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (m_NpcDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_NPCDIALOG, true);
        m_NpcDialogPadIsOpen = false;
    }
    if (m_talkDialogPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_TALKDIALOG, true);
        m_talkDialogPadIsOpen = false;
    }

    if (m_storeboxPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_STORE, true);
        m_storeboxPadIsOpen = false;
    }

    if (m_movemapPadIsOpen)
        this->removeChildByTag(OBJ_NODE_MOVEMAP, true);

    if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
        return;

    if (chatLayer) {
        CCNode *nTempNode = (CCNode *) chatLayer;
        if (nTempNode->isVisible()) {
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

//    CCLayer *moveDialogLayer = KuiCometoMapVN::create(this, callfuncN_selector(
//            KgameWorldVN::closemapPadCallback));
    CCLayer *viewListRankLayer = KuiCometoMapVN::create(this, callfuncN_selector(
            KgameWorldVN::closemapPadCallback));

    //if(moveDialogLayer)
    //this->addChild(moveDialogLayer, ORDER_UI_DIALOD, OBJ_NODE_MOVEMAP);
    if(viewListRankLayer)
        this->addChild(viewListRankLayer, ORDER_UI_DIALOD, OBJ_NODE_MOVEMAP);
    m_movemapPadIsOpen = true;
}

void KgameWorldVN::ClosePlayerShop() {
    CCLOG("KgameWorldVN::ClosePlayerShop 5643");
    if (m_tanweoPadIsOpen)
        this->removeChildByTag(OBJ_NODE_PLAYERSHOP, true);

    m_tanweoPadIsOpen = false;
    setchatDelegate(true);

    if (g_pCoreShell)
        g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM_END, 0, 0);
}

void KgameWorldVN::MSNMessageArrival(char *szSourceName, char *szSendName, const char *pMsgBuff,unsigned short nMsgLength, bool bSucc, UINT nItemDwidx,bool isClent) 
{
    if (!szSourceName || !pMsgBuff) return;
    if (sfunLayer)
        ((Kuiplayerfun *) sfunLayer)->ShowMSNMessage(szSourceName, pMsgBuff, nMsgLength, nItemDwidx,isClent);
	
    if (chatLayer) 
	{
        char Buffer[512];
        char nTempSendName[512];
        ZeroMemory(nTempSendName, sizeof(nTempSendName));
        ZeroMemory(Buffer, sizeof(Buffer));
        int nOffset = 0;
        memcpy(&Buffer[nOffset], pMsgBuff, nMsgLength);
        Buffer[nMsgLength] = '\0';
		
		t_sprintf(nTempSendName,"%s ",Buffer);
        chatLayer->addmsg((char *)szSendName, nTempSendName, 13, isClent);
    }
}

bool KgameWorldVN::isTouchInSpecificArea(const cocos2d::Vec2& touchPos)
{
    cocos2d::Vec2 topLeft = cocos2d::Vec2(150, 450); //
    cocos2d::Vec2 bottomRight = cocos2d::Vec2(800, 210); //

    if (touchPos.x >= topLeft.x && touchPos.x <= bottomRight.x &&
        touchPos.y >= bottomRight.y  && touchPos.y <= topLeft.y)
        //diemnhan y >= 205 va y <= 450
    {
        CCLOG("isTouchInSpecificArea 1");
        return true;
    }
    return false;
}

//bat list chat
void KgameWorldVN::playerfunCallbackMain() {

    if (sfunLayer) {
        if (sfunLayer->isVisible()) {
            nOpenUiState = BTN_ITME_NONE;
            m_playerfunPadIsOpen = false;
            ((Kuiplayerfun *) sfunLayer)->_removeDelegate(false);
            sfunLayer->setVisible(false);
            mCurStatusChatList = false;
        } else {
            nOpenUiState = BTN_ITME_CHAT;
            m_playerfunPadIsOpen = true;
            ((Kuiplayerfun *) sfunLayer)->_removeDelegate(true);
            sfunLayer->setVisible(true);
            mCurStatusChatList = true;
        }
        return;
    }

    if (!sfunLayer) {
        mCurStatusChatList = true;
        sfunLayer = Kuiplayerfun::create(this, callfuncN_selector(
                KgameWorldVN::closeplayerfunPadCallback));

        if (!sfunLayer)
            return;

        m_playerfunPadIsOpen = true;

        this->addChild(sfunLayer, ORDER_UI_DIALOD, OBJ_NODE_PLAYFUN);
        nOpenUiState = BTN_ITME_CHAT;
    }

    ((Kuiplayerfun *) sfunLayer)->QueryAllChannel();

}

void KgameWorldVN::viewplayershopCallback(int p_dwNpcID, char p_playername[64], char p_shopname[64]) {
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
    ZeroMemory(strAcc, sizeof(strAcc));
    ZeroMemory(strPas, sizeof(strPas));
    ZeroMemory(c_psWd, sizeof(c_psWd));
    std::string psWd;
    KIniFile accinfo;
    if (accinfo.Load(ACC_FILE_PATH, true))
    {
        accinfo.GetString("info", "acc", "", strAcc, sizeof(strAcc));
        accinfo.GetString("info", "pas", "", c_psWd, sizeof(c_psWd));
        accinfo.Clear();
    }
    //CCLOG("c_psWd: %s", c_psWd);
    KSG_StringToMD5String(strPas, c_psWd);
    //CCLOG("strPas: %s", strPas);

    rapidjson::Value UsName(strAcc, document.GetAllocator());
    rapidjson::Value PsWord(strPas, document.GetAllocator());
    //rapidjson::Value PlayerName(p_playername);
    rapidjson::Value PlayerName(p_playername, document.GetAllocator());
    //rapidjson::Value PlayerShopId("46338");
    rapidjson::Value PlayerShopId(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerShopName(p_shopname, document.GetAllocator());
    document.AddMember("UsName", UsName, document.GetAllocator());
    document.AddMember("PsWord", PsWord, document.GetAllocator());
    document.AddMember("PlayerName", PlayerName, document.GetAllocator());
    document.AddMember("PlayerShopId", PlayerShopId, document.GetAllocator());
    document.AddMember("PlayerShopName", PlayerShopName, document.GetAllocator());

    // Convert the JSON object to a string
    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);
    document.Accept(writer);

    std::string jsonString = buffer.GetString();

    HttpRequest* request = new HttpRequest();
    request->setUrl("https://volam1ctcmobile.com/api/get-item-player-shop");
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
                //unsigned int dwid = p_dwNpcID;
                g_GameWorld->m_nPlayerShopObjCount = data.Size();
                VIEW_ITEM_SYNC equipSync;
                equipSync.ProtocolType = 145;  //
                const rapidjson::Value& obj_dwid = data[0];
                equipSync.m_dwNpcID = uintValue; //obj_dwid["PLAYER_SHOP_ID"].GetInt();

                for (rapidjson::SizeType i = 0; i < data.Size(); i++)
                {
                    const rapidjson::Value& obj_item = data[i];
                    // Do something with the data
                    if (obj_item["nIdx"].IsInt()) {
                        equipSync.m_sInfo[i].m_nIdx = obj_item["nIdx"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_nIdx = 0;
                    }
                    //equipSync.m_sInfo[i].m_nIdx = object["PLAYER_ID"].GetInt();
 /*                   if (obj_item["ShopName"].IsString()) {
                        std::string player_shop_name = obj_item["ShopName"].GetString();
                        strcpy(equipSync.m_sInfo[i].nShopName, player_shop_name.c_str());
                    }*/
//fix playershop					
                    if (obj_item["GoldId"].IsInt()) {
                        equipSync.m_sInfo[i].m_GoldId = obj_item["GoldId"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_GoldId = 0;
                    }
                    if (obj_item["m_ID"].IsInt()) {
                        equipSync.m_sInfo[i].m_ID = obj_item["m_ID"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_ID = 0;
                    }
                    if (obj_item["Genre"].IsInt()) {
                        equipSync.m_sInfo[i].m_Genre = obj_item["Genre"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_Genre = 0;
                    }
                    if (obj_item["Series"].IsString()) {
                        std::string strSer = obj_item["Series"].GetString();
                        BYTE bSer = std::stoi(strSer, nullptr, 16);
                        equipSync.m_sInfo[i].m_Series = bSer; //object["Series"].GetInt(); //BYTE
                    }

                    if (obj_item["Level"].IsString()) {
                        std::string strLev = obj_item["Level"].GetString();
                        BYTE bLev = std::stoi(strLev, nullptr, 16);
                        equipSync.m_sInfo[i].m_Level = bLev; //object["Level"].GetInt(); //BYTE
                    }
                    if (obj_item["Luck"].IsInt()) {
                        equipSync.m_sInfo[i].m_Luck = obj_item["Luck"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_Luck = 0;
                    }
                    if (obj_item["Detail"].IsInt()) {
                        equipSync.m_sInfo[i].m_Detail = obj_item["Detail"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_Detail = 0;
                    }
                    if (obj_item["Particur"].IsInt()) {
                        equipSync.m_sInfo[i].m_Particur = obj_item["Particur"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_Particur = 0;
                    }
                    if (obj_item["Version"].IsInt()) {
                        equipSync.m_sInfo[i].m_Version = obj_item["Version"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_Version = 0;
                    }
                    if (obj_item["RandomSeed"].IsInt()) {
                        equipSync.m_sInfo[i].m_RandomSeed = obj_item["RandomSeed"].GetInt();
                    }
                    else
                    {
                        equipSync.m_sInfo[i].m_RandomSeed = 0;
                    }


                    if (obj_item["EnChance"].IsString()) {
                        std::string strEnc = obj_item["EnChance"].GetString();
                        BYTE bEnc = std::stoi(strEnc, nullptr, 16);
                        equipSync.m_sInfo[i].m_EnChance = bEnc; //object["EnChance"].GetInt(); //BYTE
                    }
                    if (obj_item["Point"].IsString()) {
                        std::string strPoi = obj_item["Point"].GetString();
                        BYTE bPoi = std::stoi(strPoi, nullptr, 16);
                        equipSync.m_sInfo[i].m_Point = bPoi; //object["Point"].GetInt(); //BYTE
                    }
                    equipSync.m_sInfo[i].m_Time.bYear = obj_item["Time_Year"].GetInt();
                    equipSync.m_sInfo[i].m_Time.bMonth = obj_item["Time_Month"].GetInt();
                    equipSync.m_sInfo[i].m_Time.bDay = obj_item["Time_Day"].GetInt();
                    equipSync.m_sInfo[i].m_Time.bHour = obj_item["Time_Hour"].GetInt();
                    equipSync.m_sInfo[i].m_Time.bMin = obj_item["Time_Min"].GetInt();
                    if (obj_item["Rongpiont"].IsString()) {
                        std::string strRongp = obj_item["Rongpiont"].GetString();
                        BYTE bRongp = std::stoi(strRongp, nullptr, 16);
                        equipSync.m_sInfo[i].m_Rongpiont = bRongp; //object["Rongpiont"].GetInt(); //BYTE
                    }
                    if (obj_item["Model"].IsString()) {//tien van hay xu
                        std::string strMod = obj_item["Model"].GetString();
                        BYTE bMod = std::stoi(strMod, nullptr, 8);
                        equipSync.m_sInfo[i].m_Model = bMod; //object["Rongpiont"].GetInt(); //BYTE
                    }
                    equipSync.m_sInfo[i].m_IsBaiJin = obj_item["IsBaiJin"].GetInt();
                    equipSync.m_sInfo[i].m_uPrice = obj_item["uPrice"].GetInt();

                    equipSync.m_sInfo[i].m_btX = obj_item["X"].GetInt();
                    equipSync.m_sInfo[i].m_btY = obj_item["Y"].GetInt();
                    for (int j = 0; j < 1; ++j)
                    {
                        equipSync.m_sInfo[i].m_MagicLevel[0] = obj_item["MagicLevel1"].GetInt();
                        equipSync.m_sInfo[i].m_MagicLevel[1] = obj_item["MagicLevel2"].GetInt();
                        equipSync.m_sInfo[i].m_MagicLevel[2] = obj_item["MagicLevel3"].GetInt();
                        equipSync.m_sInfo[i].m_MagicLevel[3] = obj_item["MagicLevel4"].GetInt();
                        equipSync.m_sInfo[i].m_MagicLevel[4] = obj_item["MagicLevel5"].GetInt();
                        equipSync.m_sInfo[i].m_MagicLevel[5] = obj_item["MagicLevel6"].GetInt();

                        equipSync.m_sInfo[i].m_RongMagicLev[0] = obj_item["RongMagicLev1"].GetInt();
                        equipSync.m_sInfo[i].m_RongMagicLev[1] = obj_item["RongMagicLev2"].GetInt();
                        equipSync.m_sInfo[i].m_RongMagicLev[2] = obj_item["RongMagicLev3"].GetInt();
                        equipSync.m_sInfo[i].m_RongMagicLev[3] = obj_item["RongMagicLev4"].GetInt();
                        equipSync.m_sInfo[i].m_RongMagicLev[4] = obj_item["RongMagicLev5"].GetInt();
                        equipSync.m_sInfo[i].m_RongMagicLev[5] = obj_item["RongMagicLev6"].GetInt();
//fix playerItemShop						
/*
                        equipSync.m_sInfo[i].nAttribType[0] = obj_item["AttribType1"].GetInt();//0
                        equipSync.m_sInfo[i].nAttribType[1] = obj_item["AttribType2"].GetInt();
                        equipSync.m_sInfo[i].nAttribType[2] = obj_item["AttribType3"].GetInt();
                        equipSync.m_sInfo[i].nAttribType[3] = obj_item["AttribType4"].GetInt();
                        equipSync.m_sInfo[i].nAttribType[4] = obj_item["AttribType5"].GetInt();
                        equipSync.m_sInfo[i].nAttribType[5] = obj_item["AttribType6"].GetInt();

                        equipSync.m_sInfo[i].nValue0[0] = obj_item["Value0_1"].GetInt();//0
                        equipSync.m_sInfo[i].nValue0[1] = obj_item["Value0_2"].GetInt();
                        equipSync.m_sInfo[i].nValue0[2] = obj_item["Value0_3"].GetInt();
                        equipSync.m_sInfo[i].nValue0[3] = obj_item["Value0_4"].GetInt();
                        equipSync.m_sInfo[i].nValue0[4] = obj_item["Value0_5"].GetInt();
                        equipSync.m_sInfo[i].nValue0[5] = obj_item["Value0_6"].GetInt();

                        equipSync.m_sInfo[i].nValue1[0] = obj_item["Value1_1"].GetInt();//-1
                        equipSync.m_sInfo[i].nValue1[1] = obj_item["Value1_2"].GetInt();
                        equipSync.m_sInfo[i].nValue1[2] = obj_item["Value1_3"].GetInt();
                        equipSync.m_sInfo[i].nValue1[3] = obj_item["Value1_4"].GetInt();
                        equipSync.m_sInfo[i].nValue1[4] = obj_item["Value1_5"].GetInt();
                        equipSync.m_sInfo[i].nValue1[5] = obj_item["Value1_6"].GetInt();

                        equipSync.m_sInfo[i].nValue2[0] = obj_item["Value2_1"].GetInt();//0
                        equipSync.m_sInfo[i].nValue2[1] = obj_item["Value2_2"].GetInt();
                        equipSync.m_sInfo[i].nValue2[2] = obj_item["Value2_3"].GetInt();
                        equipSync.m_sInfo[i].nValue2[3] = obj_item["Value2_4"].GetInt();
                        equipSync.m_sInfo[i].nValue2[4] = obj_item["Value2_5"].GetInt();
                        equipSync.m_sInfo[i].nValue2[5] = obj_item["Value2_6"].GetInt();
*/						
                    }
                }
                BYTE pMsgt[sizeof(VIEW_ITEM_SYNC)];
                memcpy(pMsgt, &equipSync, sizeof(VIEW_ITEM_SYNC));
                g_cSellItem.GetData(pMsgt, 0);
                //g_ProtocolProcess.SyncObjectAddNew(pMsgt);
            }
            else
            {
                ccMessageBox_new("Shop khong ton tai hoac khong con buon ban!");
            }

        }
        // Handle the response data
        // ...
    });

    // Send the API request
    HttpClient::getInstance()->send(request);
    request->release();

}

std::string KgameWorldVN::convertListToJsonString(const std::vector<std::string>& list) {
    // Create a JSON array
    Document document;
    document.SetArray();

    // Add elements to the JSON array
    for (const auto& item : list) {
        rapidjson::Value value(item.c_str(), document.GetAllocator());
        document.PushBack(value, document.GetAllocator());
    }

    // Convert the JSON array to a string
    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);
    document.Accept(writer);

    return buffer.GetString();
}

void KgameWorldVN::stopplayershopCallback(int p_dwNpcID, char p_StatusName[8]) {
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
    //CCLOG("strPas: %s", strPas);
    rapidjson::Value PlayerID(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerName(strRole, document.GetAllocator());
    rapidjson::Value PlayerShopId(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerShopName(strRole, document.GetAllocator());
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
    request->setUrl("https://volam1ctcmobile.com/api/stop-item-player-shop");
    request->setRequestType(HttpRequest::Type::POST);
    request->setRequestData(jsonString.c_str(), jsonString.length());
    //CCLOG("jsonString dinh gia vat pham: %s", jsonString.c_str());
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
                    //ccMessageBox_new("Xoa vat pham that bai! Hang trang nhan vat bi loi!");
                }
            }
            else
            {
//                char str_error[128];
//                ZeroMemory(str_error, sizeof(str_error));
//                sprintf(str_error, "Loi: %s", data[0].GetString());
//                ccMessageBox_new(str_error);
            }

        }
        // Handle the response data
        // ...
    });

    // Send the API request
    HttpClient::getInstance()->send(request);
    request->release();

}





//===============================KUiPlayerBar========================-------------
extern KUiPlayerBar* g_UiPlayerBar = NULL;
USING_NS_CC;

KUiPlayerBar::KUiPlayerBar()
{
    // Constructor - n?u c?n kh?i t?o các giá tr? m?c ??nh
}

KUiPlayerBar::~KUiPlayerBar()
{
    // Destructor - gi?i phóng tài nguyên n?u c?n
}

bool KUiPlayerBar::init()
{
    // G?i ph??ng th?c kh?i t?o c?a l?p c? s?
    if (!Layer::init()) {
        return false;  // N?u init kh?ng thành c?ng thì tr? v? false
    }
	
	char nSprName[128] = {0};
    int m_nWidth, m_nHeight, nFrams;

	this->schedule(CC_SCHEDULE_SELECTOR(KUiPlayerBar::custom_update), 0.1f); // C?p nh?t m?i 0.1 giay thay vì m?i frame

	CCSpriteFrameCache::sharedSpriteFrameCache()->addSpriteFramesWithFile("ui_vn/UiKgameWorld.plist");
	CCSpriteBatchNode* ImgFilePatch = CCSpriteBatchNode::create("ui_vn/UiKgameWorld.png");
	this->addChild(ImgFilePatch); 



	//Box su dung item
    if (!_ItemImmediaBoxLayer) {
        _ItemImmediaBoxLayer = KuiItemImmediaBoxVN::create(this, callfuncN_selector(
                KUiPlayerBar::closeImmediaPadCallback));
        auto currentPosition = _ItemImmediaBoxLayer->getPosition();
        _ItemImmediaBoxLayer->setPosition(currentPosition.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y);
        this->addChild(_ItemImmediaBoxLayer, ORDER_UI_DIALOD, OBJ_NODE_IMMEDIA);
    }

    //skill chinh khi an xuong vong tron xanh
	CCSprite* pMainSkillItem_Normal = CCSprite::createWithSpriteFrameName("KgameWorld/mr-1_new.png");
	CCSprite* pMainSkillItem_Selected = CCSprite::createWithSpriteFrameName("KgameWorld/mr-2_new.png");
    pMainSkillItem = CCMenuItemSprite::create(pMainSkillItem_Normal, pMainSkillItem_Selected,this, menu_selector(KUiPlayerBar::mianSkillCallback));
    pMainSkillItem->setScale(1.2);
    pMainSkillItem->setPosition(
            ccp(visibleSize.width - pMainSkillItem->getContentSize().width / 2 - 85 +
                SKILL_M_OFFSET_X, //20
                pMainSkillItem->getContentSize().height / 2 + SKILL_M_OFFSET_Y + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 25));//10


		CCSprite* pRoleeq_Normal = CCSprite::createWithSpriteFrameName("toolbar/nhanvat.png");
		CCSprite* pRoleeq_Selected = CCSprite::createWithSpriteFrameName("toolbar/nhanvat2.png");
		CCSprite* pRoleeq_Disabled = CCSprite::createWithSpriteFrameName("toolbar/nhanvat2.png");	
		CCMenuItemSprite* pRoleeq = CCMenuItemSprite::create(pRoleeq_Normal, pRoleeq_Selected, pRoleeq_Disabled,this,menu_selector(KUiPlayerBar::mRoleStatusCallback));
		pRoleeq->setScale(0.5f);

		CCSprite* ppItems_Normal = CCSprite::createWithSpriteFrameName("toolbar/hanhtrang.png");
		CCSprite* ppItems_Selected = CCSprite::createWithSpriteFrameName("toolbar/hanhtrang2.png");
		CCSprite* ppItems_Disabled = CCSprite::createWithSpriteFrameName("toolbar/hanhtrang2.png");	
		CCMenuItemSprite* ppItems = CCMenuItemSprite::create(ppItems_Normal, ppItems_Selected, ppItems_Disabled,this,menu_selector(KUiPlayerBar::mItemsCallback));
		ppItems->setScale(0.5f);

		CCSprite* pFriend_Normal = CCSprite::createWithSpriteFrameName("toolbar/banghuu.png");
		CCSprite* pFriend_Selected = CCSprite::createWithSpriteFrameName("toolbar/banghuu2.png");
		CCSprite* pFriend_Disabled = CCSprite::createWithSpriteFrameName("toolbar/banghuu2.png");	
		CCMenuItemSprite* pFriend = CCMenuItemSprite::create(pFriend_Normal, pFriend_Selected, pFriend_Disabled,this,menu_selector(KUiPlayerBar::mFriendCallback));
		pFriend->setScale(0.5f);

		CCSprite* pSkills_Normal = CCSprite::createWithSpriteFrameName("toolbar/vocong.png");
		CCSprite* pSkills_Selected = CCSprite::createWithSpriteFrameName("toolbar/vocong2.png");
		CCSprite* pSkills_Disabled = CCSprite::createWithSpriteFrameName("toolbar/vocong2.png");	
		CCMenuItemSprite* pSkills = CCMenuItemSprite::create(pSkills_Normal, pSkills_Selected, pSkills_Disabled,this,menu_selector(KUiPlayerBar::mSkillsCallback));
		pSkills->setScale(0.5f);

		CCSprite* pTask_Normal = CCSprite::createWithSpriteFrameName("toolbar/baodanh.png");
		CCSprite* pTask_Selected = CCSprite::createWithSpriteFrameName("toolbar/baodanh2.png");
		CCSprite* pTask_Disabled = CCSprite::createWithSpriteFrameName("toolbar/baodanh2.png");	
		CCMenuItemSprite* pTask = CCMenuItemSprite::create(pTask_Normal, pTask_Selected, pTask_Disabled,this,menu_selector(KUiPlayerBar::mTaskCallback));
		pTask->setScale(0.5f);

		CCSprite* pTeam_Normal = CCSprite::createWithSpriteFrameName("toolbar/todoi.png");
		CCSprite* pTeam_Selected = CCSprite::createWithSpriteFrameName("toolbar/todoi2.png");
		CCSprite* pTeam_Disabled = CCSprite::createWithSpriteFrameName("toolbar/todoi2.png");	
		CCMenuItemSprite* pTeam = CCMenuItemSprite::create(pTeam_Normal, pTeam_Selected, pTeam_Disabled,this,menu_selector(KUiPlayerBar::mTeamCallback));
		pTeam->setScale(0.5f);

		CCSprite* pFaction_Normal = CCSprite::createWithSpriteFrameName("toolbar/banghoi.png");
		CCSprite* pFaction_Selected = CCSprite::createWithSpriteFrameName("toolbar/banghoi2.png");
		CCSprite* pFaction_Disabled = CCSprite::createWithSpriteFrameName("toolbar/banghoi2.png");	
		CCMenuItemSprite* pFaction = CCMenuItemSprite::create(pFaction_Normal, pFaction_Selected, pFaction_Disabled,this,menu_selector(KUiPlayerBar::mFactionCallback));
		pFaction->setScale(0.5f);

		CCSprite* pSettings_Normal = CCSprite::createWithSpriteFrameName("toolbar/caidat.png");
		CCSprite* pSettings_Selected = CCSprite::createWithSpriteFrameName("toolbar/caidat2.png");
		CCSprite* pSettings_Disabled = CCSprite::createWithSpriteFrameName("toolbar/caidat2.png");	
		CCMenuItemSprite* pSettings = CCMenuItemSprite::create(pSettings_Normal, pSettings_Selected, pSettings_Disabled,this,menu_selector(KUiPlayerBar::mOptionsCallback));
		pSettings->setScale(0.65f);
		//pSettings->setVisible(false);

		//button pShopItem  ky tran cac
		CCSprite* pShopItem_Normal = CCSprite::createWithSpriteFrameName("toolbar/kytrancac1.png");
		CCSprite* pShopItem_Selected = CCSprite::createWithSpriteFrameName("toolbar/kytrancac2.png");
		CCSprite* pShopItem_Disabled = CCSprite::createWithSpriteFrameName("toolbar/kytrancac3.png");	
		CCMenuItemSprite* pShopItem = CCMenuItemSprite::create(pShopItem_Normal, pShopItem_Selected, pShopItem_Disabled,this,menu_selector(KUiPlayerBar::mQizCallback));
		pShopItem->setPosition(215,0);
		pShopItem->setScale(0.9f);

    pTopControlMenu = NULL;
    pTopControlMenu = CCMenu::create(pRoleeq, ppItems, pSkills, pTask, pFriend, pTeam, pFaction, pSettings, pShopItem,NULL);//pItemExItem
    pTopControlMenu->alignItemsHorizontally();
    pTopControlMenu->alignItemsHorizontallyWithPadding(5);
    pTopControlMenu->setTouchEnabled(true);
    pTopControlMenu->setVisible(true);
    pTopControlMenu->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height + origin.y - 30 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));//30
    addChild(pTopControlMenu, ORDER_UI_DIALOD);


	Sprite* pExchangeItemNormal = Sprite::createWithSpriteFrameName("toolbar/giaodich.png");
	Sprite* pExchangeItemSelected = Sprite::createWithSpriteFrameName("toolbar/giaodich2.png");
	Sprite* pExchangeItemDisabled = Sprite::createWithSpriteFrameName("toolbar/giaodich2.png");	
	pExchangeItem = CCMenuItemSprite::create(pExchangeItemNormal, pExchangeItemSelected, pExchangeItemDisabled,this,menu_selector(KUiPlayerBar::mianExcCallback));
	pExchangeItem->setScale(0.5f);

	Sprite* pPKItemNormal = Sprite::createWithSpriteFrameName("toolbar/trangthai.png");
	Sprite* pPKItemSelected = Sprite::createWithSpriteFrameName("toolbar/trangthai2.png");
	Sprite* pPKItemDisabled = Sprite::createWithSpriteFrameName("toolbar/trangthai3.png");
	pPKItem = CCMenuItemSprite::create(pPKItemNormal, pPKItemSelected, pPKItemDisabled,this,menu_selector(KUiPlayerBar::mianPkCallback));
	pPKItem->setScale(0.5f);

	Sprite* pRunItemNormal = Sprite::createWithSpriteFrameName("toolbar/dichay.png");
	Sprite* pRunItemSelected = Sprite::createWithSpriteFrameName("toolbar/dichay2.png");
	Sprite* pRunItemDisabled = Sprite::createWithSpriteFrameName("toolbar/dichay3.png");
	pRunItem = CCMenuItemSprite::create(pRunItemNormal, pRunItemSelected, pRunItemDisabled,this,menu_selector(KUiPlayerBar::mianRunCallback));
	pRunItem->setScale(0.5f);


	Sprite* pSitItemNormal = Sprite::createWithSpriteFrameName("toolbar/ngoi.png");
	Sprite* pSitItemSelected = Sprite::createWithSpriteFrameName("toolbar/ngoi2.png");
	Sprite* pSitItemDisabled = Sprite::createWithSpriteFrameName("toolbar/ngoi2.png");	
	CCMenuItemSprite * pSitItem = CCMenuItemSprite::create(pSitItemNormal, pSitItemSelected, pSitItemDisabled,this,menu_selector(KUiPlayerBar::mianSitCallback));
	pSitItem->setScale(0.5f);

	Sprite* pSelectNPCNormal = Sprite::createWithSpriteFrameName("toolbar/giaotiep.png");
	Sprite* pSelectNPCSelected = Sprite::createWithSpriteFrameName("toolbar/giaotiep2.png");
	Sprite* pSelectNPCDisabled = Sprite::createWithSpriteFrameName("toolbar/giaotiep2.png");
	CCMenuItemSprite * pSelectNPCItem = CCMenuItemSprite::create(pSelectNPCNormal, pSelectNPCDisabled, pSelectNPCSelected,this,menu_selector(KUiPlayerBar::mSelectNPCCallback));
	pSelectNPCItem->setScale(0.5f);


	Sprite* pHideItemNormal = Sprite::createWithSpriteFrameName("toolbar/hide.png");
	Sprite* pHideItemSelected = Sprite::createWithSpriteFrameName("toolbar/hide2.png");
	Sprite* pHideItemDisabled = Sprite::createWithSpriteFrameName("toolbar/hide2.png");	
	CCMenuItemSprite* pHideItem = CCMenuItemSprite::create(pHideItemNormal, pHideItemSelected, pHideItemDisabled,this,menu_selector(KUiPlayerBar::mTaskCallback));
	pHideItem->setScale(1.5f);

	pcontrolMenu = NULL;
    pcontrolMenu = MenuVN::create( pExchangeItem, pSelectNPCItem, pSitItem, pRunItem, pPKItem, pHideItem, NULL);
	pcontrolMenu->alignItemsVertically();
    pcontrolMenu->alignItemsVerticallyWithPadding(5);
    pcontrolMenu->setTouchEnabled(true);
    pcontrolMenu->setVisible(true);
    pcontrolMenu->setPosition(ccp(40 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, visibleSize.height / 2 - 20));
    this->addChild(pcontrolMenu, ORDER_UI_DIALOD);


	//nut bam ky nang
    actionManager = CCDirector::sharedDirector()->getActionManager();

    animation_attack = CCAnimation::create();//???????????
    _Maniattack_State = Sprite::create();
    _Maniattack_State->setPosition(ccp(pMainSkillItem->getPosition().x + origin.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN,
                                       pMainSkillItem->getPosition().y + origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));

    _MainButton_State = Sprite::create();
    _MainButton_State->setScale(0.5f);
    this->addChild(_MainButton_State, ORDER_COUNT);

    //_Maniattack_State->setVisible(false);
    this->addChild(_Maniattack_State, ORDER_COUNT);//?????

    int j;
    char nTempPath[128];
    for (j = 0; j < 6; j++) {
        t_sprintf(nTempPath, "KgameWorld/attack_%d.png", j);
        //animation_attack->addSpriteFrameWithFileName(nTempPath);
		CCSpriteFrame* frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(nTempPath);
		if (frame) 
		{  
			animation_attack->addSpriteFrame(frame);
		}
    }
    animation_attack->setDelayPerUnit(0.05f);
    animation_attack->setLoops(1);
    animation_attack->setRestoreOriginalFrame(TRUE);
    animation_attack->retain();
    //Attackanimate = CCAnimate::create(animation_attack);
    //CCAnimationCache::sharedAnimationCache()->addAnimation(animation_attack,"main_attack");

	//nut di chuyen
    Sprite *controlSprite = Sprite::createWithSpriteFrameName("KgameWorld/yaoganx.png");//nguoi di chuyen
    controlSprite->setScale(2.0);

    Sprite *ygSprite = Sprite::createWithSpriteFrameName("KgameWorld/useskill_b.png");//vong tron mau xanh
    if(ygSprite) 
	{
        auto currentPosition = ygSprite->getPosition();
        ygSprite->setPosition(currentPosition.x - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
        ygSprite->setOpacity(100);//100
    }

    joystick = HRocker::HRockerWithCenter(ccp(150, 150), 85, controlSprite, ygSprite,true);
    if(joystick) { 
        auto currentPosition = joystick->getPosition();
        joystick->setPosition(currentPosition.x - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
    }
    this->addChild(joystick, 3);
	//joystick->setScale(0);
    if (joystick) {
        joystick->setCoreShell(g_pCoreShell);
    }

	//box media item
    Sprite *bgjoyStick = Sprite::createWithSpriteFrameName("KgameWorld/life_bg_null.png");
    bgjoyStick->setPosition(ccp(200, 150.0f));
    bgjoyStick->setOpacity(80);
    bgjoyStick->setScale(1.0f);
    this->addChild(bgjoyStick, 0);

	//KONIS -- phim ky nang phu           vong tron skill quanh mainskill
    KskillMenu = KuiMyMenu::menuWithItem(NULL, KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
    KskillMenu->setDialogPosition(Vec2(SKILL_M_OFFSET_X + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN,SKILL_M_OFFSET_Y));
    this->addChild(KskillMenu, ORDER_UI_DIALOD);
	


	//mini map
    ParentNode_minmap = CCNode::create();
    ParentNode_minmap->setAnchorPoint(ccp(0, 0));
    ParentNode_minmap->setPosition(ccp(0 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, 0 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    ParentNode_minmap->unscheduleAllCallbacks();
    ParentNode_minmap->unscheduleAllSelectors();
    this->addChild(ParentNode_minmap, ORDER_UI_DIALOD, OBJ_NODE_MINMAP); //ORDER_UI_DIALOD	
	
	// HuoDong Button
	CCSprite* pHuoDongNormal = CCSprite::createWithSpriteFrameName("toolbar/xephang.png");
	CCSprite* pHuoDongSelected = CCSprite::createWithSpriteFrameName("toolbar/xephang2.png");
	CCSprite* pHuoDongDisabled = CCSprite::createWithSpriteFrameName("toolbar/xephang2.png");
	CCMenuItemSprite* pHuoDongSpr = CCMenuItemSprite::create(pHuoDongNormal, pHuoDongSelected, pHuoDongDisabled, this, menu_selector(KUiPlayerBar::huodongCallback));
	pHuoDongSpr->setScale(0.6f);
	pHuoDongSpr->setAnchorPoint(ccp(0, 0));
	pHuoDongSpr->setPosition(ccp(-25, -45));
	// Cave Button
	CCSprite* pCaveNormal = CCSprite::createWithSpriteFrameName("toolbar/hangdong.png");
	CCSprite* pCaveSelected = CCSprite::createWithSpriteFrameName("toolbar/hangdong2.png");	
	CCSprite* pCaveDisabled = CCSprite::createWithSpriteFrameName("toolbar/hangdong2.png");	
	CCMenuItemSprite* pCaveSpr = CCMenuItemSprite::create(pCaveNormal, pCaveSelected, pCaveDisabled, this, menu_selector(KUiPlayerBar::caveCallback));
	pCaveSpr->setScale(0.8f);
	pCaveSpr->setAnchorPoint(ccp(0, 0));
	pCaveSpr->setPosition(ccp(-35, -95));
	// Auto Button
	CCSprite* pAutoNormal = CCSprite::createWithSpriteFrameName("toolbar/auto.png");
	CCSprite* pAutoSelected = CCSprite::createWithSpriteFrameName("toolbar/auto2.png");
	CCSprite* pAutoDisabled = CCSprite::createWithSpriteFrameName("toolbar/auto2.png");
	CCMenuItemSprite* pAutoSpr = CCMenuItemSprite::create(pAutoNormal, pAutoSelected, pAutoDisabled, this, menu_selector(KUiPlayerBar::autoCallback_));
	pAutoSpr->setScale(0.4f);
	pAutoSpr->setAnchorPoint(ccp(0, 0)); 
	pAutoSpr->setPosition(ccp(-25, -130));
	// T?o menu ch?a các button 
	pminMapMenu = CCMenu::create(pHuoDongSpr, pCaveSpr, pAutoSpr, NULL);
	pminMapMenu->setPosition(ccp(visibleSize.width - 150 + origin.x, visibleSize.height + origin.y));
	pminMapMenu->setAnchorPoint(ccp(0, 0));
	ParentNode_minmap->addChild(pminMapMenu, 0, MINIMAP_NODE_MAXMAP);





	
	Sprite* pHide_Normal = Sprite::createWithSpriteFrameName("toolbar/hide.png");
	Sprite* pHide_Selected = Sprite::createWithSpriteFrameName("toolbar/hide2.png");
    pHide_Normal->setContentSize(Size(25.0f, 30.0f));
    pHide_Selected->setContentSize(Size(25.0f, 30.0f));
    pHideMenu = CCMenuItemSprite::create(pHide_Normal, pHide_Selected,NULL, this, menu_selector(KUiPlayerBar::hideItemCallback));
    pHideMenu->setScale(1.4, 1.4);
    pHideMenu->setPosition(ccp(visibleSize.width - 240 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, visibleSize.height - 30 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN*2));

    CCMenuItemImage *pUseModelItem;
    t_sprintf(nSprName, "%s", "\\ui\\attack\\model\\kind_z.spr");
    g_StrLower(nSprName);
    Texture2D *play = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (play) 
	{
        char nSprFilePath[64] = {0};
        DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
        t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
        Texture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(
                nSprFilePath);

        pUseModelItem = CCMenuItemImage::createWithTexture(
                pNormalTexture,
                NULL,
                NULL, this, menu_selector(KUiPlayerBar::ActiveAuto));
        pUseModelItem->setPosition(visibleSize.width - 140, visibleSize.height / 2 + 75);
    }
    //?????

	CCSprite* pPickItem_Normal = CCSprite::createWithSpriteFrameName("toolbar/nhatnhanh.png");
	CCSprite* pPickItem_Selected = CCSprite::createWithSpriteFrameName("toolbar/nhatnhanh2.png");
    CCMenuItemSprite* pPickItem = CCMenuItemSprite::create(pPickItem_Normal, pPickItem_Selected, this, menu_selector(KUiPlayerBar::pickCallback));
	pPickItem->setScale(0.5f);
    pPickItem->setPosition(visibleSize.width / 2 + 210 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, 30 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);

	//thong bao loi moi
	pNotifyItem = NULL;
	CCSprite* pNotifyItem_Normal = CCSprite::createWithSpriteFrameName("toolbar/mess.png");
	CCSprite* pNotifyItem_Selected = CCSprite::createWithSpriteFrameName("toolbar/mess2.png");
	pNotifyItem = CCMenuItemSprite::create(pNotifyItem_Normal, pNotifyItem_Selected,this, menu_selector(KUiPlayerBar::mMessageCallback)
	);
	pNotifyItem->setAnchorPoint(ccp(0, 0));
	pNotifyItem->setScale(0.9f);
	pNotifyItem->setPosition(ccp(visibleSize.width - 180, visibleSize.height / 2 - 80));
    pNotifyItem->setVisible(false);

	CCSprite* pHorse_Normal = CCSprite::createWithSpriteFrameName("toolbar/horse.png");
	CCSprite* pHorse_Selected = CCSprite::createWithSpriteFrameName("toolbar/horse2.png");
    pHorse_Normal->setContentSize(Size(40.0f, 40.0f)); 
    pHorse_Selected->setContentSize(Size(40.0f, 40.0f));
    MenuItemSprite* pHorseItem = CCMenuItemSprite::create(pHorse_Normal, pHorse_Selected,NULL, this, menu_selector(KUiPlayerBar::mianHorseCallback));
    pHorseItem->setScale(1.5);
    pHorseItem->setPosition(visibleSize.width - 140, visibleSize.height / 2 + 10);

    pFixedMenu = MenuVN::create(pUseModelItem, pHorseItem, pHideMenu, pPickItem, pMainSkillItem,
                                pNotifyItem,
                                NULL); //maxMapConfirm,playersellItem,qianghItem,playerfunItem
    pFixedMenu->setPosition(ccp(origin.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    this->addChild(pFixedMenu, ORDER_UI_DIALOD);

    setattackSprInfo(0, 0, "");



	//phan khung chat
    ParentNode_chat = CCNode::create();
    ParentNode_chat->setAnchorPoint(ccp(0, 0));
    ParentNode_chat->setPosition(ccp(origin.x, origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    ParentNode_chat->unscheduleAllCallbacks();
    ParentNode_chat->unscheduleAllSelectors();
    this->addChild(ParentNode_chat, ORDER_UI_DIALOD, OBJ_NODE_CHAT);
	
	CCRect CCRectZero;
    CCSize nchatsize = Size(320, 85);
    float nChatTempH = 10;
    Texture2D *bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));

    t_sprintf(nSprName, "%s", "\\ui\\chatlist\\chatbox.spr");
    g_StrLower(nSprName);

    Sprite *bgChat = NULL;
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo,TYPE_CONVER_ALL);
    if (bgCur)
    bgChat = Sprite::createWithTexture(bgCur);
    bgChat->setPosition(ccp(visibleSize.width / 2 - 10, 30));
    ParentNode_chat->addChild(bgChat);
    ccColor4B color_4 = ccc4(0, 0, 0, 0);
    CCLayerColor *MainChatSprite = CCLayerColor::create(color_4);//?????
    MainChatSprite->setAnchorPoint(ccp(0, 0));
    CCRectZero = CCRectMake(0, 0, nchatsize.width, 24);
    MainChatSprite->setContentSize(CCRectZero.size);
    MainChatSprite->setPosition(ccp(visibleSize.width / 2 - nchatsize.width / 2 - 7, bgChat->getPosition().y-10));
    ParentNode_chat->addChild(MainChatSprite, ORDER_UI_DIALOD + 1, CHAT_NODE_BGSPR);

	//khung chat
    chatLayer = KuiChatList::create(Size(380, 90), this, callfuncN_selector(KUiPlayerBar::closeChatlistPad));
	chatLayer->setPosition(ccp(bgChat->getPosition().x - nchatsize.width - 190, bgChat->getPosition().y - 14));//layer khi an/hien
	chatLayer->_setPosition(ccp(bgChat->getPosition().x, bgChat->getPosition().y + 58)); //layer khi moi vao game
    ParentNode_chat->addChild(chatLayer, ORDER_UI_DIALOD, CHAT_NODE_CHATLIST); 

	//open box chat
    t_sprintf(nSprName, "%s", "\\ui\\chat\\nearby.spr");
    g_StrLower(nSprName);
    //if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
    Sprite *btn_normal_sprite = NULL;
    Sprite *btn_select_sprite = NULL;
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo,
                                        TYPE_CONVER_ALL);
    if (bgCur)
        btn_normal_sprite = Sprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo,
                                        TYPE_CONVER_ALL);
    if (bgCur)
        btn_select_sprite = Sprite::createWithTexture(bgCur);
    ChannelSpr = CCMenuItemSprite::create(btn_normal_sprite, btn_select_sprite, NULL, this,menu_selector(KUiPlayerBar::playerfunCallback));
    ChannelSpr->setPosition(ccp(-32, 0));
    //ChannelSpr->setScale(1.4);
    //goi ham add equiment vao chatlist add obj,...
    //playerfunCallbackMain();


	//time h choi
	CCSprite *tiliSprite = CCSprite::createWithSpriteFrameName("KgameWorld/tili.png");
	tiliSprite->setAnchorPoint(ccp(0, 0));
	tiliSprite->setScaleX(1.1);
	tiliSprite->setScaleY(1.3);
	tiliSprite->setPosition(ccp(ChannelSpr->getPosition().x+75, -10));
	bgChat->addChild(tiliSprite); 

	Label* pExpTimeLimit = Label::createWithBMFont("fonts/font_11.fnt","0/0 0%");
	pExpTimeLimit->setColor(ccColor3B::GREEN);
	pExpTimeLimit->setPosition(ccp(tiliSprite->getContentSize().width / 2, tiliSprite->getContentSize().height / 2));
	tiliSprite->addChild(pExpTimeLimit);

    t_sprintf(nSprName, "%s", "\\ui\\chatlist\\expbar.spr");
    //t_sprintf(nSprName, "%s", "\\ui\\chatlist\\expbar_vn.png");

    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
    if (bgCur)
	{
        pExp_spr = Sprite::createWithTexture(bgCur);
        pExp_spr->setAnchorPoint(ccp(0, 0));
        pExp_spr->setPosition(ccp(43,0));
		pExp_spr->setScaleY(2.0);
        bgChat->addChild(pExp_spr);

		pExpLabel = Label::createWithBMFont("fonts/font_14.fnt","0/0 0%");
		pExpLabel->setColor(ccColor3B::YELLOW);
        pExpLabel->setPosition(ccp(pExp_spr->getPosition().x + pExp_spr->getContentSize().width / 2, pExp_spr->getContentSize().height/2+3));
        bgChat->addChild(pExpLabel);
    }
	//nhap noi dung chat
    ui::Scale9Sprite *pBg = ui::Scale9Sprite::create();
    inputEditBox = ui::EditBox::create(CCSize(300, 20), pBg);
    const ccColor3B nfcolor = {255, 255, 255};
    if (inputEditBox) {
        inputEditBox->setPlaceHolder(translate(strCoreInfo["G_TEXT_INPUT_MSG"].c_str()).c_str());
        inputEditBox->setFontColor(nfcolor);
        inputEditBox->setFontName("fonts/font_14.fnt");
        inputEditBox->setFontSize(16);
        inputEditBox->setMaxLength(256);
        inputEditBox->setPosition(ccp(ChannelSpr->getContentSize().width + 115, bgChat->getPosition().y-12));
        inputEditBox->setInputMode(ui::EditBox::InputMode::ANY);
        inputEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
        MainChatSprite->addChild(inputEditBox, 3);
        inputEditBox->setDelegate(this);
    }
	//nut enter
    t_sprintf(nSprName, "%s", "\\ui\\chatlist\\btn_send.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur)
        btn_normal_sprite = Sprite::createWithTexture(bgCur);
    bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur)
        btn_select_sprite = Sprite::createWithTexture(bgCur);
    CCMenuItemSprite *chatsendSpr = CCMenuItemSprite::create(btn_normal_sprite, btn_select_sprite,NULL, this, menu_selector(KUiPlayerBar::onsendCallback));
    chatsendSpr->setPosition(ccp(MainChatSprite->getContentSize().width - btn_normal_sprite->getContentSize().width / 2 + 25, 0));


	//hide chat
	CCSprite* pHideChatNormal = CCSprite::createWithSpriteFrameName("KuiChatList/ChatListIcon-001.png");
	CCSprite* pHideChatSelected = CCSprite::createWithSpriteFrameName("KuiChatList/ChatListIcon-002.png");
	CCSprite* pHideChatDisabled = CCSprite::createWithSpriteFrameName("KuiChatList/ChatListIcon-003.png");
    CCMenuItemSprite * HideChatListMain = CCMenuItemSprite::create(pHideChatNormal, pHideChatSelected, pHideChatDisabled, this,menu_selector(KUiPlayerBar::hideListBoxMenu));// hidechatCallback));
    HideChatListMain->setPosition(ccp(-72, 0));
    HideChatListMain->setScale(1.9f);
	
    CCMenu *pchatMenu = CCMenu::create(HideChatListMain, ChannelSpr, chatsendSpr, NULL);
    pchatMenu->setPosition(ccp(10, nChatTempH));
    MainChatSprite->addChild(pchatMenu, 2);


    plifeLabel = NULL;

	timeLabel = Label::createWithBMFont("fonts/font_16.fnt","00:00:00");
    timeLabel->setColor(Color3B::GREEN);  
    timeLabel->setPosition(ccp(origin.x + 150, origin.y + 30 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
	ParentNode_chat->addChild(timeLabel);

    // T?o sprite làm khung (outline) t? file "ui/battery_small.png"
	auto outlineSprite = CCSprite::createWithSpriteFrameName("KgameWorld/battery_small.png");
    outlineSprite->setPosition(Vec2(timeLabel->getPositionX() - 20, timeLabel->getPositionY() - 10));
    outlineSprite->setScaleX(1.2f);
    ParentNode_chat->addChild(outlineSprite,0);
         
    // L?y kích th??c c?a outline và xác ??nh vùng fill bên trong
    Size outlineSize = outlineSprite->getContentSize();
    float margin = 2.0f; // margin nh? ?? fill kh?ng che sát khung
    Size fillSize(outlineSize.width - 2 * margin, outlineSize.height - 2 * margin);
        
    // T?o sprite fill t? file "ui/white.png" (?nh tr?ng 1x1 pixel)
    auto fillSprite = Sprite::create("64x64.png");
    fillSprite->setColor(Color3B::GREEN);  // Tint màu xanh
    fillSprite->setTextureRect(Rect(0, 0, fillSize.width, fillSize.height));
        
    // T?o ProgressTimer s? d?ng fillSprite ?? hi?n th? ph?n fill theo ph?n tr?m
    _progressTimer = ProgressTimer::create(fillSprite);
    _progressTimer->setType(ProgressTimer::Type::BAR);
    _progressTimer->setMidpoint(Vec2(0, 0.5f));    // ?i?m b?t ??u fill: t? trái sang ph?i
    _progressTimer->setBarChangeRate(Vec2(1, 0));    // Ch? thay ??i theo chi?u ngang
    _progressTimer->setPercentage(100);             // Ban ??u ??y pin
        
     // ??t v? trí c?a ProgressTimer bên trong outline
    _progressTimer->setPosition(Vec2(margin + fillSize.width / 2, margin + fillSize.height / 2));
	_progressTimer->setScaleY(1.2f);
    // Thêm _progressTimer vào outline (v?i z-order am ?? fill n?m phía sau khung)
    outlineSprite->addChild(_progressTimer, -1);
           
    // ??t contentSize c?a BatteryIndicator theo kích th??c c?a outline
    outlineSprite->setContentSize(outlineSize);








    //add label exp by khanh
    int local_y = 120;
    _npcExpLabel = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel->setColor(Color3B::GREEN);
    _npcExpLabel->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel->setVisible(false);
    this->addChild(_npcExpLabel, 2);

    _npcExpLabel1 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel1->setColor(Color3B::GREEN);
    _npcExpLabel1->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel1->setVisible(false);
    this->addChild(_npcExpLabel1, 2);

    _npcExpLabel2 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel2->setColor(Color3B::GREEN);
    _npcExpLabel2->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel2->setVisible(false);
    this->addChild(_npcExpLabel2, 2);

    _npcExpLabel3 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel3->setColor(Color3B::GREEN);
    _npcExpLabel3->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel3->setVisible(false);
    this->addChild(_npcExpLabel3, 2);

    _npcExpLabel4 = Label::createWithBMFont("fonts/font_18.fnt","");
    _npcExpLabel4->setColor(Color3B::GREEN);
    _npcExpLabel4->setPosition(ccp(origin.x + visibleSize.width/2, origin.y + visibleSize.height/2 - local_y));
    _npcExpLabel4->setVisible(false);
    this->addChild(_npcExpLabel4, 2);


    //=================================== KONIS ROLE AVATAR ===========================================
    nTopControlNode = KuiTopControlVN::create_();
    if(nTopControlNode) {
       auto currentPosition = nTopControlNode->getPosition();
       nTopControlNode->setPosition(currentPosition.x, currentPosition.y + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
       this->addChild(nTopControlNode, ORDER_UI_DIALOD, OBJ_NODE_COUNT);
    }
    //=================================== KONIS ROLE AVATAR ===========================================
	//===========Thanh trang thai buff================
    nSkillStateControlNode = KuiStateSkillControlVN::create_();
    ((KuiStateSkillControlVN *) nSkillStateControlNode)->setLayerVisible(false);
    this->addChild(nSkillStateControlNode, ORDER_UI_DIALOD, OBJ_NODE_COUNT);

    KIniFile pIni;

    if (pIni.Load(MINIMAP_INI_SMALL)) {
        pIni.GetInteger("MapRect", "Left", 0, (int *) &m_MapPos.x);
        pIni.GetInteger("MapRect", "Top", 0, (int *) &m_MapPos.y);
        pIni.GetInteger("MapRect", "Width", 0, (int *) &m_MapSize.cx);
        pIni.GetInteger("MapRect", "Height", 0, (int *) &m_MapSize.cy);
        int inOpen = false;
        pIni.GetInteger("shop", "shop_1", 0, &inOpen);

        pIni.Clear();
    }

    CCSize nMapSize;
    nMapSize.width = (float) m_MapSize.cx;
    nMapSize.height = (float) m_MapSize.cy;

    nMapStartLeft = (int) (visibleSize.width - nMapSize.width);
    nMapStartTop = 0;



	//phan chat
  sfunLayer = Kuiplayerfun::create(this,callfuncN_selector(KUiPlayerBar::closeplayerfunPadCallback));
    sfunLayer->setPosition(0, chatLayer->getPositionY()+80);
    if (sfunLayer) 
	{
        this->addChild(sfunLayer, ORDER_UI_DIALOD, OBJ_NODE_PLAYFUN);
        ((Kuiplayerfun *) sfunLayer)->_removeDelegate(false);//neu ko remove se chan touch di chuyen player
        sfunLayer->setVisible(false);
        m_playerfunPadIsOpen = false;
    }
    setchatCurChannel("CH_NEARBY");
	
    if (chatLayer)
        chatLayer->_setPlayerFun((Kuiplayerfun *) sfunLayer);



    return true;  // Kh?i t?o thành c?ng
}



void KUiPlayerBar::mRoleStatusCallback(CCObject *pSender) {
    CCLOG("nhan thong tin 2360");
    if (m_RoleStatePadIsOpen) {
        this->removeChildByTag(OBJ_NODE_STATE, true);
        //return;
    }

    if (chatLayer) {
        CCNode *nTempNode = (CCNode *) chatLayer;
        if (nTempNode->isVisible()) {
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

    CCLayer *sRoleStateLayer = KuiRoleStateVN::create("", this, callfuncN_selector(
            KUiPlayerBar::closeRolePadCallback), KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH);
    m_RoleStatePadIsOpen = true;
    //sRoleStateLayer->setAnchorPoint(Vec2(KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
    this->addChild(sRoleStateLayer, ORDER_UI_DIALOD, OBJ_NODE_STATE);
}
	
void KUiPlayerBar::mItemsCallback(CCObject *pSender) 
{
    if (m_playerSellPadIsOpen || m_givePadIsOpen) {
        if (m_itemsPadIsOpen) {
            this->removeChildByTag(OBJ_NODE_ITEM, true);
            m_itemsPadIsOpen = false;
        }
        return;
    }

    if (m_itemsPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_ITEM, true);
        m_itemsPadIsOpen = false;
    }

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);


    CCLayer *sItemsLayer;//KuiItemVN hanh trang
    sItemsLayer = KuiItemVN::create(BTN_ITME_BAOFU, this,
                                    callfuncN_selector(KUiPlayerBar::closeItemPadCallback), KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN_TOUCH);
    if (!sItemsLayer)
        return;
    ((KuiItemVN *) sItemsLayer)->setTouchModel(false);

    m_itemsPadIsOpen = true;
    this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);
}


void KUiPlayerBar::closeItemPadCallback(CCNode* pNode)
{//????????б?????????????????
	m_itemsPadIsOpen = false;
}

void KUiPlayerBar::mFriendCallback(CCObject *pSender) {
    if (m_FriendPadIsOpen) {
        m_FriendPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_FRIEND, true);
        return;
    }

    CCLayer *sTaskExLayer = KuiFriendListVN::create(this, callfuncN_selector(
            KUiPlayerBar::closeFriendCallback));

    if (!sTaskExLayer)
        return;

    m_FriendPadIsOpen = true;
    this->addChild(sTaskExLayer, ORDER_UI_DIALOD, OBJ_NODE_FRIEND);
}

void KUiPlayerBar::closeFriendCallback(CCNode *pNode) {
    m_FriendPadIsOpen = false;
}


void KUiPlayerBar::mSkillsCallback(CCObject *pSender) {//OBJ_NODE_SKILL

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (m_skilPadIsOpen)
        return;

    CCLayer *skillLayer = KuiskillVN::create(0, this, callfuncN_selector(
            KUiPlayerBar::closeSkillPadCallback));
    m_skilPadIsOpen = true;
    this->addChild(skillLayer, ORDER_UI_DIALOD, OBJ_NODE_SKILL);
}


void KUiPlayerBar::mTaskCallback(CCObject *pSender) {
    if (m_taskPadIsOpen) 
	{
        m_taskPadIsOpen = false;
		//((Kuitasktrace *)taskTraceNode)->setCurVisible(false);
        this->removeChildByTag(OBJ_NODE_TASK, true);
		return;
    }
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLayer *sTaskExLayer = KuiTaskInfoVN::create("", this, callfuncN_selector(KUiPlayerBar::closetaskPadCallback));
    m_taskPadIsOpen = true;
    this->addChild(sTaskExLayer, ORDER_UI_DIALOD, OBJ_NODE_TASK);	
	//((Kuitasktrace *)taskTraceNode)->setCurVisible(true);	
}

void KUiPlayerBar::mTeamCallback(CCObject *pSender) {
    if (m_teamPadIsOpen)
        return;
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLayer *sTeamLayer = KuiTeamVN::create("", this,
                                            callfuncN_selector(KUiPlayerBar::closeTeamPadCallback));
    m_teamPadIsOpen = true;
    this->addChild(sTeamLayer, ORDER_UI_DIALOD, OBJ_NODE_TEAM);
}


void KUiPlayerBar::mFactionCallback(CCObject *pSender) {
    if (m_laotouPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_LAOTOU, true);
        m_laotouPadIsOpen = false;
    }

    if (m_givePadIsOpen) {
        m_givePadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_GIVE, true);
    }

    if (m_tongPadIsOpen) {
        m_tongPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_TONG, true);
        return;
    }
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    CCLayer *sTongLayer = KuiTongInfoVN::create(this, callfuncN_selector(
            KUiPlayerBar::closeTongPadCallback));
    //sTongLayer->setScale(0.8);
    m_tongPadIsOpen = true;
    this->addChild(sTongLayer, ORDER_UI_DIALOD, OBJ_NODE_TONG);

}

void KUiPlayerBar::mOptionsCallback(CCObject *pSender) {
    if (m_escPadIsOpen) {
        m_escPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_ESC, true);
    }
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    CCLayer *sEscLayer = NULL;

    sEscLayer = KuiOptions::create(true, this,callfuncN_selector(KUiPlayerBar::closeescPadCallback));

    if (!sEscLayer)
        return;

    m_escPadIsOpen = true;
    this->addChild(sEscLayer, ORDER_UI_DIALOD, OBJ_NODE_ESC);
    //if(g_pClient)
    //    g_pClient->Shutdown();
    return;
}

void KUiPlayerBar::closeescPadCallback(CCNode* pNode)
{
	m_escPadIsOpen = false;
}


void KUiPlayerBar::mQizCallback(CCObject *pSender) {
    if (!g_pCoreShell) return;

    if (g_pCoreShell->GetAutoplayid(true) ||
        Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode) {
        if (m_dyshopPadIsOpen)
            this->removeChildByTag(OBJ_NODE_DYSHOP, true);

        m_dyshopPadIsOpen = false;
        //ccMessageBox_new("???/??? ??,????????", nullptr, true);
        char str[128] = {0};
        t_sprintf(str, "%s", translate(strCoreInfo["G_DYN_SHOP_INVALID_OPEN"].c_str()).c_str());
        ccMessageBox_new(str, nullptr, true);
        return;
    }


    if (m_laotouPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_LAOTOU, true);
        m_laotouPadIsOpen = false;
    }
    if (m_npcshopPadIsOpen) {
        m_npcshopPadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_NPCSHOP, true);
    }

    if (m_givePadIsOpen) {
        m_givePadIsOpen = false;
        this->removeChildByTag(OBJ_NODE_GIVE, true);
    }

    if (m_dyshopPadIsOpen)
        this->removeChildByTag(OBJ_NODE_DYSHOP, true);

    if (m_itemsPadIsOpen) {
        this->removeChildByTag(OBJ_NODE_ITEM, true);
        m_itemsPadIsOpen = false;
    }

    BuySellInfo nShopInfo;
    nShopInfo.Clear();
    nShopInfo.m_nPriceType = 0;
    nShopInfo.m_SubWorldID = 0;


    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    nOpenUiState = BTN_ITME_SHOP;

    /*CCLayer* sItemsLayer;
	sItemsLayer = KuiItemVN::create(nOpenUiState, this, callfuncN_selector(KgameWorldVN::closeItemPadCallback));
	((KuiItemVN*)sItemsLayer)->setTouchModel(false);

	m_itemsPadIsOpen = true;
	this->addChild(sItemsLayer, ORDER_UI_DIALOD, OBJ_NODE_ITEM);*/

    CCLayer *dyshopLayer = KuiDynamicShopVN::create(&nShopInfo, this, callfuncN_selector(
            KUiPlayerBar::closeDyshopPadCallback));
    auto currentPosition = dyshopLayer->getPosition();
    dyshopLayer->setPosition(currentPosition.x, currentPosition.y + 20);
    this->addChild(dyshopLayer, ORDER_UI_DIALOD, OBJ_NODE_DYSHOP);

    m_dyshopPadIsOpen = true;


    //CCLayer * sItemsLayer = KuiItem_New::create(nOpenUiState, this, callfuncN_selector(KgameWorld::closeItemPadCallback));
    //((KuiItem_New*)sItemsLayer)->setTouchModel(false);
}


void KUiPlayerBar::mSelectNPCCallback(CCObject *pSender) {
//	int nTargetNpc = NpcAI.GetNearestObj(Player[CLIENT_PLAYER_INDEX].m_nIndex);

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (pSender) {
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + 23 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 5,
                                           pNode->getPosition().y + origin.y +
                                           visibleSize.height / 2));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                                               callfunc_selector(
                                                                                       KUiPlayerBar::buttonFinish)),
                                                            NULL));
    }

    int nTargetIdx = NpcAI.GetNearestCharacter(relation_dialog, Player[CLIENT_PLAYER_INDEX].m_nIndex);
    if (nTargetIdx > 0) {

        int x = 0, y = 0, map = 0;

        //SubWorld[Npc[nTargetIdx].m_SubWorldIndex].NewMap2Mps(Npc[nTargetIdx].m_RegionIndex, Npc[nTargetIdx].m_MapX, Npc[nTargetIdx].m_MapY, Npc[nTargetIdx].m_OffX, Npc[nTargetIdx].m_OffY, &x, &y);
        Npc[nTargetIdx].GetMpsPos(&x, &y, &map);
        SubWorld[Npc[nTargetIdx].m_SubWorldIndex].GetLocalPositionByMps(x, y, 0);
        //Npc[nTargetIdx].GetMpsPos(&npcMpsX, &npcMpsY, &Mmap);

        if (g_pCoreShell)
            g_pCoreShell->GotoWhere(x, y, 0);

        g_pCoreShell->LockSomeoneAction(nTargetIdx);
        return;
    }
    //int nTargetIdx = NpcAI.GetNearestObject(Player[CLIENT_PLAYER_INDEX].m_nIndex);
}
void KUiPlayerBar::buttonFinish() {
    CCLOG("buttonFinish 5232");
    if (actionManager && _MainButton_State)
        actionManager->removeAllActionsFromTarget(_MainButton_State);
    //them set toa do hp bg
}


void KUiPlayerBar::mianExcCallback(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    if (g_pCoreShell) {
        g_pCoreShell->OperationRequest(GOI_TRADE_WILLING, 0, true);
    }

    if (pSender) {
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + 23 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 5,
                                           pNode->getPosition().y + origin.y +
                                           visibleSize.height / 2));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                                               callfunc_selector(
                                                                                       KUiPlayerBar::buttonFinish)),
                                                            NULL));
    }

}

void KUiPlayerBar::mianPkCallback(CCObject *pSender) {
    //int nPk = g_pCoreShell->GetGameData(GDI_PK_SETTING, 0, 0);
    //if (!nPk)
    //	nPk = 1; //??????
    //else if (nPk == 1)
    //	nPk = 2; //?????
    //else
    //	nPk = 0; //??????

    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
    //g_pCoreShell->OperationRequest(GOI_PK_SETTING, 0, nPk);

    if (pSender) {
        CCNode *pNode = (CCNode *) pSender;

        Point curPoint = ccp(pNode->getPosition().x + origin.x + 45,
                             pNode->getPosition().y + origin.y - 45 + visibleSize.height / 2);

        KuiSelPKStateVN *pState = KuiSelPKStateVN::create(curPoint, this, NULL);
        this->addChild(pState, ORDER_UI_DIALOD);

        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + 23 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 5,
                                           pNode->getPosition().y + origin.y +
                                           visibleSize.height / 2));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                                               callfunc_selector(
                                                                                       KUiPlayerBar::buttonFinish)),
                                                            NULL));
    }
}

void KUiPlayerBar::mianRunCallback(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (g_pCoreShell)
        g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, PA_RUN, 0);

    if (pSender) {
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + 23 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 5,
                                           pNode->getPosition().y + origin.y +
                                           visibleSize.height / 2));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                                               callfunc_selector(
                                                                                       KUiPlayerBar::buttonFinish)),
                                                            NULL));
    }
}

void KUiPlayerBar::mianSitCallback(CCObject *pSender) {
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (g_pCoreShell)
        g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, PA_SIT, 0);

    if (pSender) {
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + 23 - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN + 5,
                                           pNode->getPosition().y + origin.y +
                                           visibleSize.height / 2));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                                               callfunc_selector(
                                                                                       KUiPlayerBar::buttonFinish)),
                                                            NULL));

    }
}

//kich hoat treo may
void KUiPlayerBar::ActiveAuto(CCObject *pSender) 
{
    if (!pSender) return;
    UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

    if (pSender) 
	{
        CCNode *pNode = (CCNode *) pSender;
        _MainButton_State->setPosition(ccp(pNode->getPosition().x + origin.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, pNode->getPosition().y + origin.y - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN));
        if (_MainButton_State && animation_attack)
            _MainButton_State->runAction(CCSequence::create(CCAnimate::create(animation_attack),
                                                            CCCallFunc::create(this,
                                                            callfunc_selector(KUiPlayerBar::buttonFinish)),NULL));
    }
    int autoVer = g_pCoreShell->GetAutoplayid();

    if (autoVer > 0)
        autoVer = 1;
    else
        autoVer = 0;

    CCLayer *autoLayer = NULL;
    autoLayer = (CCLayer *) this->getChildByTag(OBJ_NODE_AUTOPLAY);

    if (!autoLayer)
	{
        autoCallback_(NULL);
        autoLayer = (CCLayer *) this->getChildByTag(OBJ_NODE_AUTOPLAY);
        if (!autoLayer) return;
    }

    //Bat auto khi vao game
    if (autoVer <= 0)
        ((KuiAutoPlay *) autoLayer)->setAutoPlay(false);
    else
        ((KuiAutoPlay *) autoLayer)->setAutoPlay(true);

}


void KUiPlayerBar::mMessageCallback(CCObject *pSender) 
{
    if (m_talkDialogPadIsOpen_1)
        return;

    if (m_messageQueue.size() <= 0) // have no messsage
    {
        pNotifyItem->setVisible(false);
        return;
    }

    char agree[64] = {0};
    char refuse[64] = {0};

    t_sprintf(agree, "%s", strCoreInfo["Btn_Agree"].c_str());   //fix by tuanln
    t_sprintf(refuse, "%s", strCoreInfo["Btn_Refuse"].c_str());

    CCLayer *sDialogLayer_1 = KuiTalkDialog1VN::createVN(m_messageQueue.front().pContent,
                                                         agree,
                                                         refuse,
                                                         m_messageQueue.front().nKind, this,
                                                         callfuncN_selector(
                                                                 KUiPlayerBar::closeNewDialogPadCallback),
                                                         m_messageQueue.front().nParam,
                                                         m_messageQueue.front().strParam);
    this->addChild(sDialogLayer_1, ORDER_UI_DIALOD, OBJ_NODE_TALKDIALOG_NEW);
    m_talkDialogPadIsOpen_1 = true;

    m_messageQueue.pop_front();

    pNotifyItem->setVisible(m_messageQueue.size());
}



//GameSaceChange
///
void KUiPlayerBar::UpdateItem(KUiObjAtRegion *pItem, int bAdd) {
    /*KuiItem *ItemPad = NULL;
	ItemPad = (KuiItem *)this->getChildByTag(OBJ_NODE_ITEM);
	if (ItemPad)
		ItemPad->UpdateItem(pItem, bAdd);*/

    /*KuiItem_New *ItemPad_n = NULL;
		ItemPad_n = (KuiItem_New *)this->getChildByTag(OBJ_NODE_ITEM);
		if (ItemPad_n)
			ItemPad_n->UpdateItem(pItem, bAdd);*/

    KuiItemVN *ItemPad = NULL;
    ItemPad = (KuiItemVN *) this->getChildByTag(OBJ_NODE_ITEM);
    if (ItemPad)
    {
        ItemPad->UpdateItem(pItem, bAdd);
        CCLOG("KUiPlayerBar::UpdateItem 2235");
    }

    KuiSellItem *sItemPad = NULL;
    // if (m_playerSellPadIsOpen)
    sItemPad = (KuiSellItem *) this->getChildByTag(OBJ_NODE_ITEM_SELL);
    if (sItemPad)
    {
        sItemPad->UpdateItem(pItem, bAdd);
        CCLOG("KUiPlayerBar::UpdateItem 2246");
    }
	
    KuiPlayerTradeVN *stradePad = NULL;//giao dich
    stradePad = (KuiPlayerTradeVN *) this->getChildByTag(OBJ_NODE_TRADE);
    if (stradePad)
    {
        stradePad->UpdateItem(pItem, bAdd);
        CCLOG("KUiPlayerBar::UpdateItem 2261");
    }

    ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->TempUpdataImmediacy();
}


void  KUiPlayerBar::closeImmediaPadCallback(CCNode* pNode)
{
	_ItemImmediaBoxLayer = NULL;
}

void KUiPlayerBar::UpdateItemImmediacyBox() {
    for (int i = 0; i < UPB_IMMEDIA_ITEM_COUNT; i++)
        ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->UpdateImmediaItem(i, CGOG_NOTHING, 0);
    ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->TempUpdataImmediacy();
}








void KUiPlayerBar::ccMessageBox_new(char *title, char *warmtext, bool isClear, int nShowKind, int nType,
                               int ver) {

    if (nShowKind == 2) {//???????????? ?????
        KuiWarnInfo *nTempNode = (KuiWarnInfo *) this->getChildByTag(OBJ_NODE_WARNING);
        if (nTempNode && nTempNode->getShowKind() == nShowKind) //???????  ?????
        {
            if (!m_bIsClientConnecting)  //????????????? ??????????
                nTempNode->sendAccInfoToRelink();

            return;
        }
        //?????????? ????????
        closeDialog(true);

        if (_ItemImmediaBoxLayer)
            ((KuiItemImmediaBoxVN *) _ItemImmediaBoxLayer)->clearItemData();
        _quitGame(true); //????? g_pClient??? ?????????
    }

    if (isClear)
        this->removeChildByTag(OBJ_NODE_WARNING, true);

    this->addChild(KuiWarnInfo::ccMessageBox_new(title, warmtext, nShowKind, nType, ver),
                   ORDER_UI_DIALOD, OBJ_NODE_WARNING);
}






void KUiPlayerBar::DrawPrimitives_minmap(int nposX, int nposY, RECT pRc, std::string nJpaPath, int nbPicMapType) 
{
    if (!m_bIsPlayerInGame/* || !ParentNode_minmap */ /*|| m_NpcIndex <= 0 */|| !g_GameWorld)
        return;

    maxMapRc = pRc;
    _nbPicMapType = nbPicMapType;

    char nSprFileKey[64] = {0}, mjpgPath[256];
    t_sprintf(mjpgPath, "%s", nJpaPath.c_str());
    DWORD nFielpahtdwid = g_FileName2Id(mjpgPath);
    t_sprintf(nSprFileKey, "%u-%d", nFielpahtdwid, 0);

    if (maxMapPicPath != nJpaPath) //??????????
    {
        maxMapPicPath = nJpaPath; //??????????? ??
        Texture2D *nPicTexture = NULL;
        nPicTexture = _getinidata.getpicPath(mjpgPath, TYPE_CONVER_ALL);  //??????????????
    }

    int nMapidx = -1, nRoleMpsX = 0, nRoleMpsY = 0;
    g_ScenePlace.GetSceneFocus(nMapidx, nRoleMpsX, nRoleMpsY);
	
    if (!sminMapLayer) 
	{
        sminMapLayer = KuiMinMapVN::create(nFielpahtdwid, this, callfuncN_selector(
                KUiPlayerBar::closeMinMapPadCallback));
        m_minMapPadIsOpen = true;
        auto currentPosition = sminMapLayer->getPosition();
        sminMapLayer->setPosition(currentPosition.x + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN, currentPosition.y + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_VN);
        this->addChild(sminMapLayer, ORDER_UI_DIALOD, OBJ_NODE_NEW_MINMAP);
        return;
    }
    sminMapLayer->upDataMap(nRoleMpsX, nRoleMpsY, nMapidx, nFielpahtdwid);
}



//phim chinh
void KUiPlayerBar::setattackSprInfo(int nSkillIdx, int uGenre, char *icoPath, bool isSave) {

    char nCurPath[128];
    t_sprintf(nCurPath, "%s", icoPath);
    g_StrLower(nCurPath);
    int m_nWidth, m_nHeight, nFrams;
    int posSkill_x = 105; //-
    int posSkill_y = 15; // +
    Texture2D *bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
 
    if (nSkillIdx > 0 && nSkillIdx < MAX_SKILL && icoPath) 
	{
        UiSoundPlay_Ui(UI_SI_PICKPUT_ITEM);

        mainattackSkill = nSkillIdx;
        Player[CLIENT_PLAYER_INDEX].SetLeftSkill(nSkillIdx, true);

        bgCur = _getinidata.findinidata_one(nCurPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo,
                                            TYPE_CONVER_COUNT);
        if (bgCur == NULL)
            return;

        if (pMainSkillItem) 
		{
            pMainSkillItem->removeFromParentAndCleanup(true);
            Texture2D *pSkillTexture = _getinidata.findinidata_new(nCurPath, 0, &m_nWidth,
                                                                   &m_nHeight, &nFrams);
            if (pSkillTexture) {
                char nSprFilePath[64] = {0};
                DWORD nFielpahtdwid = g_FileName2Id(nCurPath);
                t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);

                Texture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
                /*t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
				Texture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/


				//CCSprite* circleMask = CCSprite::createWithSpriteFrameName("KgameWorld/mainskillmix.png");
                //auto stencil = Sprite::createWithTexture(circleMask->getTexture());
				
				if (!clippingNode)
				{
					squareSprite = Sprite::createWithTexture(pNormalTexture);
				
					CCDrawNode* stencil = CCDrawNode::create();
					ccColor4F white = { 1, 1, 0, 1 };
					stencil->drawSolidCircle(ccp(0, 0), 18, 0, 50, white);
				
					clippingNode = ClippingNode::create();
					clippingNode->addChild(squareSprite);
					clippingNode->setStencil(stencil);
					clippingNode->setPosition(ccp(35,35));
					clippingNode->setScale(2.0f);
					pMainSkillItem->addChild(clippingNode, 3);
				}
				else 
				{
					squareSprite->setTexture(pNormalTexture);

				}
                //pMainSkillItem = CCMenuItemImage::create(
//                pMainSkillItem = CCMenuItemImage::createWithTexture(
//                pNormalTexture,
//                pNormalTexture,
//                pNormalTexture,
//                this, menu_selector(KgameWorldVN::mianSkillCallback));
                //pMainSkillItem->setScale(2.5);//chinh skill chinh

				pFixedMenu->addChild(pMainSkillItem, 1);
//              pMainSkillItem->setPosition(ccp(origin.x + visibleSize.width - pMainSkillItem->getContentSize().width / 2 -
//                                                posSkill_x, origin.y + pMainSkillItem->getContentSize().height / 2 + posSkill_y));

            }
        }
    } 
	else 
	{
        if (pMainSkillItem) 
            pMainSkillItem->removeFromParentAndCleanup(true);

        int handSkill = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetCurActiveWeaponSkill();
        ISkill *pSkill = g_SkillManager.GetSkill(handSkill, 1);
        mainattackSkill = handSkill;
        Player[CLIENT_PLAYER_INDEX].SetLeftSkill(handSkill, true);

        t_sprintf(nCurPath, "%s", pSkill->getIconPath().c_str());

        if (!nCurPath[0])
            t_sprintf(nCurPath, "%s", "\\spr\\Ui\\技能图标\\icon_sk_ty_ap.spr");

        g_StrLower(nCurPath);
        Sprite *btn_sprite = NULL;
        bgCur = _getinidata.findinidata_new(nCurPath, 0, &m_nWidth, &m_nHeight, &nFrams);

        if (bgCur) 
		{
			if (!clippingNode)
			{
				CCSprite* circleMask = CCSprite::createWithSpriteFrameName("KgameWorld/mainskillmix.png");
				squareSprite = Sprite::createWithTexture(bgCur);
				
				CCDrawNode* stencil = CCDrawNode::create();
				ccColor4F white = { 1, 1, 0, 1 };
				stencil->drawSolidCircle(ccp(0, 0), 18, 0, 50, white);
				
				clippingNode = ClippingNode::create();
				clippingNode->addChild(squareSprite);
				clippingNode->setStencil(stencil);
				clippingNode->setPosition(ccp(35,35));
				clippingNode->setScale(2.0f);
					
				//circleMask->setScale(0.78);
				circleMask->setScale(0.82);
				circleMask->setPosition(ccp(35,35));
					
				pMainSkillItem->addChild(circleMask, 2);
				pMainSkillItem->addChild(clippingNode, 3);
			}
			else 
			{
				squareSprite->setTexture(bgCur);
			}
		
//            pMainSkillItem = CCMenuItemImage::createWithTexture(
//                    pNormalTexture,
//                                                     NULL,
//                                                     NULL, this, menu_selector(KgameWorldVN::mianSkillCallback));
            //pMainSkillItem->setScale(2.5);
            pFixedMenu->addChild(pMainSkillItem, 1);
//            pMainSkillItem->setPosition(ccp(origin.x + visibleSize.width - pMainSkillItem->getContentSize().width / 2 -
//                                            posSkill_x, origin.y + pMainSkillItem->getContentSize().height / 2 + posSkill_y));
        }
    }
    //add count time effect for main skill
    if (!pMainCountDownSpr) {
        if (!pMainSkillItem)
            return;

        CCSize tempSize = pMainSkillItem->getContentSize();
        pMainCountDownSpr = Sprite::create();
        pMainCountDownSpr->setTextureRect(CCRect(0, 0, tempSize.width, tempSize.height));
        pMainCountDownSpr->setColor(ccColor3B::BLACK);
        pMainCountDownSpr->setOpacity(180);
        pMainCountDownSpr->setScale(1.6f);
        pMainCountDownSpr->setScaleY(0);

        if (pMainSkillItem)
            pMainCountDownSpr->setPosition(ccp(origin.x + visibleSize.width - pMainSkillItem->getContentSize().width / 2 - 30 -
                                               posSkill_x, origin.y + pMainSkillItem->getContentSize().height / 2 + posSkill_y -30));
        pcontrolMenu->addChild(pMainCountDownSpr, 2);
    }

    KIniFile accinfo;
    if (isSave && accinfo.Load(ACC_FILE_PATH, true)) {

        char nTmepKey[64];
        t_sprintf(nTmepKey, "skill_%u",
                  g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));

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

//skill nut phu
void KUiPlayerBar::setaauxiliaryskillInfo(int nSkillIdx, int nModelSkill, int uGenre, char* icoPath, bool isRemove)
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








void KUiPlayerBar::_quitGame(bool offOnline) {
    //KAutoCriticalSection AutoLock(m_OutGameLock);
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
    CCMessageBox("You pressed the close button. Windows Store Apps do not implement a close button.", "Alert");
#else
    {
        if (nAcclient) {
            m_bIsClientConnecting = false;
            nAcclient->setBufferEmpty();
            /*nAcclient->Shutdown();
			nAcclient->Cleanup();*/
        }

        if (g_pClient) {
            g_pClient->setKeyModel(1);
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
        _clientOperation = false;
        g_ReleaseCore();
		//ccMessageBox_new("Fix giai phong bo nho");
		CCTextureCache::sharedTextureCache()->removeUnusedTextures();
		//CCAnimationCache::sharedAnimationCache()->removeAllAnimation();
		CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();

        if (!offOnline) {
            CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
        }
 
    }

#endif
}

void KUiPlayerBar::Reconnect() {
    cleanClient();
    // g_ScenePlace.setIsPaint(true);
    KuiWarnInfoVN *nTempNode = (KuiWarnInfoVN *) this->getChildByTag(OBJ_NODE_WARNING);
    if (nTempNode && nTempNode->getShowKind() == 2) //???????  ?????
    {
        if (!m_bIsClientConnecting)  //????????????? ??????????
            nTempNode->sendAccInfoToRelink();

        return;
    }
    //?????????? ????????
    closeDialog(true);

    if (_ItemImmediaBoxLayer)
        _ItemImmediaBoxLayer->clearItemData();
    //cleanClient(); //????? g_pClient??? ?????????

    this->removeChildByTag(OBJ_NODE_WARNING, true);

    this->addChild(KuiWarnInfoVN::ccMessageBox_new(".....", "warning", 2), ORDER_UI_DIALOD,
                   OBJ_NODE_WARNING);
}

void KUiPlayerBar::cleanClient() {

    //KAutoCriticalSection AutoLock(m_OutGameLock);
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
    CCMessageBox("You pressed the close button. Windows Store Apps do not implement a close button.", "Alert");
#else
    {
        if (nAcclient) {
            m_bIsClientConnecting = false;
            nAcclient->setBufferEmpty();
            /*nAcclient->Shutdown();
				nAcclient->Cleanup();*/
        }

        if (g_pClient) {
            g_pClient->setKeyModel(1);
            g_pClient->setBreakTheead(true);

            //if (!offOnline)
            //m_bIsPlayerInGame = false;

            m_bIsGameSevConnecting = false;
            g_pClient->setBufferEmpty();
            g_pClient->Cleanup();
        }
        //setIsPaint(false);
        //	nPlaceId = -1;
        //	nNativePlaceId = -1;
        //	_clientOperation = false;
        //	g_ReleaseCore();
        //	CCTextureCache::sharedTextureCache()->removeUnusedTextures();
        //	CCAnimationCache::sharedAnimationCache()->removeAllAnimation();
        //	SpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();
    }

#endif
}



void KUiPlayerBar::custom_update(float delta) 
{ 
    if (m_bIsPlayerInGame) 
	{
        m_NpcIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

        if (m_NpcIndex > 0 && m_NpcIndex < MAX_NPC) 
		{
//            if (g_pCoreShell)
//            	g_pCoreShell->Activate_Ai(m_NpcIndex); //tim danh sach cua hang player
            //ccMessageBox_new("m_NpcIndex > 0");
            if (joystick)
                joystick->setRoleIndex(m_NpcIndex);

            if (KskillMenu)
                KskillMenu->setRoleIndex(m_NpcIndex);

            if (nTopControlNode)
                ((KuiTopControl *) nTopControlNode)->setNpcIndex(m_NpcIndex);

			//===========Thanh trang thai buff================
            if (nSkillStateControlNode)
                ((KuiStateSkillControlVN *) nSkillStateControlNode)->setNpcIndex(m_NpcIndex);
			
            char msg[64], tempName[64];
            t_sprintf(m_szSelfName, "%s", Npc[m_NpcIndex].Name);

   
            float nTempScalX = 0.0;
            Sprite *nTempSprite = NULL;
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

				// Tích l?y th?i gian
				elapsedTime += delta;

				// Ch? update n?u ?? ?? 1 giay
				if (elapsedTime >= 1.0f) 
				{
					elapsedTime = 0.0f;
					
					//g_ScenePlace.PaintMap(nMapStartLeft, nMapStartTop ); // V? mini map
					//get ve paint 
					if (!g_ScenePlace.getIsPaint())
						t_sprintf(_strPing, "%u %d", g_SubWorldSet.GetPing(), g_pClient->getSocketStates());
					else
						t_sprintf(_strPing, "%ums", g_SubWorldSet.GetPing());//, g_pClient->getSocketStates()
					
					float percentage = DeviceInfo::getDeviceBatteryPercentage();
					if (_progressTimer)
						_progressTimer->setPercentage(percentage);
					
					char szTime[64];
					time_t curtm = ::time(NULL);
					struct tm *ptm = localtime(&curtm);
					GetFormatedTimeString(ptm, szTime);
					 
					
					//float animationInterval = CCDirector::sharedDirector()->getAnimationInterval();
					//float fps = (animationInterval > 0) ? (1.0f / animationInterval) : 0.0f;
					float fps = Director::getInstance()->getFrameRate();
					//float fps = (delta > 0.0001f) ? (1.0f / delta) : 0.0f; // ngan chia cho 0
					//float fps = 1.0f / delta;
					char fpsStr[16];
					sprintf(fpsStr, "%.0f", fps);
						t_sprintf(nkey, "%s\n%s                 %s  FPS %s ", m_ClientChoices.nServerRegionName, szTime, _strPing, fpsStr);

					if (timeLabel)
						timeLabel->setString(nkey);
				
					//update 1s 1 lan 
					if (pExp_spr) 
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
						pExp_spr->setScaleX(nTempScalX);

						if (isFu)
							pExp_spr->setColor(Color3B::MAGENTA);
						else
							pExp_spr->setColor(Color3B::WHITE);
						
						if (pExpLabel) 
						{
							char nTempStr[64],nTempexpStr[64];
							float fkPer = nTempScalX * 100;
							t_sprintf(nTempexpStr, "%.02f %%",fkPer);
							t_sprintf(nTempStr, "%d/%d (%s)", (int)nCurExp, (int)nCurMaxExp, nTempexpStr);//fix by tuanln
							pExpLabel->setString(nTempStr);
						}
					}
					
				
					if (__ui_model == UI_MODEL_CHUANQI)//????ui??
					{
						nTempScalX = nCurLife / nCurMaxLife;
						if (nTempScalX > 1)
							nTempScalX = 1;
						if (nTempScalX < 0)
							nTempScalX = 0;

						if (m_xuetiao) 
						{
							Rect rect = m_xuetiao->getTextureRect();
							rect.size.width = _bakLifeTextureSize_a.width * nTempScalX;
							m_xuetiao->setTextureRect(rect, m_xuetiao->isTextureRectRotated(), rect.size);
						}

						nTempScalX = nCurmana / nCurMaxmana;

						if (nTempScalX > 1)
							nTempScalX = 1;
						if (nTempScalX < 0)
							nTempScalX = 0;

						if (m_lantiao) 
						{
							Rect rect = m_lantiao->getTextureRect();
							rect.size.width = _bakLanTextureSize_a.width * nTempScalX;
							m_lantiao->setTextureRect(rect, m_lantiao->isTextureRectRotated(), rect.size);
						}
					}
					//toi uu giai phong chay lien tuc
					Director::getInstance()->getTextureCache()->removeUnusedTextures();
				}	

			
		    if (nTopControlNode) 
			{
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(nCurLife, nCurMaxLife, 0);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(nCurmana, nCurMaxmana, 1);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(nCurTiLi, nCurMaxTiLi, 2);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(Npc[m_NpcIndex].m_Level, 0, 4);
                ((KuiTopControlVN *) nTopControlNode)->upRoleInfo(Player[CLIENT_PLAYER_INDEX].m_nWorldStat, 0, 5);
            }


            //if (__ui_model == UI_MODEL_NOR)//????ui??
 
                //nTempSprite = (Sprite *)ParentNode_chat->getChildByTag(CHAT_NODE_TILI);

            //if (Npc[m_NpcIndex].m_SubWorldIndex>=0 && Npc[m_NpcIndex].m_RegionIndex>=0)
            //  g_ScenePlace.Paint();
        }
        else
        {
            //ccMessageBox_new("m_NpcIndex < 0");
        }	
			
			
	
		if (sminMapLayer) 
		{
			g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapidx, nPosX, nPosY, nMapKind);
			char nPoinInfo[32];
			t_sprintf(nPoinInfo, "%d/%d", nPosX / 8, nPosY / 8);
			sminMapLayer->setMapNameAndPoint(nMapName, nPoinInfo);
			//sminMapLayer->upDataMap(nPosX*32,nPosY*64,nMapidx);
		}

        if (pRunItem) 
		{
            if (Player[CLIENT_PLAYER_INDEX].m_RunStatus != pRunItem->getTag()) 
			{
				
				Sprite* pRun_ItemNormal = Sprite::createWithSpriteFrameName("toolbar/dichay.png");
				Sprite* pRun_ItemSelected = Sprite::createWithSpriteFrameName("toolbar/dichay2.png");
				
                if (Player[CLIENT_PLAYER_INDEX].m_RunStatus) 
				{
                    pRunItem->setNormalImage(pRun_ItemSelected);
                    pRunItem->setSelectedImage(pRun_ItemNormal);
                }
				else 
				{
                    pRunItem->setNormalImage(pRun_ItemNormal);
                    pRunItem->setSelectedImage(pRun_ItemSelected);
                }
                pRunItem->setTag(Player[CLIENT_PLAYER_INDEX].m_RunStatus);
            }
        }

        if (pPKItem) 
		{
            int nPk = g_pCoreShell->GetGameData(GDI_PK_SETTING, 0, 0);

            if (nPk != pPKItem->getTag()) 
			{
				CCSprite* pPK_Normal = CCSprite::createWithSpriteFrameName("toolbar/trangthai.png");
				CCSprite* pPK_Selected = CCSprite::createWithSpriteFrameName("toolbar/trangthai2.png");
				CCSprite* pPK_Disabled = CCSprite::createWithSpriteFrameName("toolbar/trangthai3.png");

                bool isOK = false;
                if (!nPk) //hoa binh
                {
                    isOK = true;
                    pPKItem->setNormalImage(pPK_Normal);
                    pPKItem->setSelectedImage(pPK_Selected);
                } else if (nPk == 1)//chien dau
                {
                    isOK = true;
                    pPKItem->setNormalImage(pPK_Selected);
                    pPKItem->setSelectedImage(pPK_Normal);
                } else if (nPk == 2)//do sat
                {
                    isOK = true;
                    pPKItem->setNormalImage(pPK_Disabled);
                    pPKItem->setSelectedImage(pPK_Normal);
                }
                if (isOK)
                    pPKItem->setTag(nPk);
            }
        }
		
        if (pExchangeItem) 
		{
            bool check = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMenuState() == PLAYER_MENU_STATE_TRADEOPEN;

            if (check != pExchangeItem->getTag()) 
			{
				Sprite* pExchange_ItemNormal = Sprite::createWithSpriteFrameName("toolbar/giaodich.png");
				Sprite* pExchange_ItemSelected = Sprite::createWithSpriteFrameName("toolbar/giaodich2.png");
				
                if (check) 
				{
					pExchangeItem->setNormalImage(pExchange_ItemSelected);
					pExchangeItem->setSelectedImage(pExchange_ItemNormal);
				}
				else 
				{
					pExchangeItem->setNormalImage(pExchange_ItemNormal);
					pExchangeItem->setSelectedImage(pExchange_ItemSelected);
                }
                pExchangeItem->setTag(check);
			}
        }
	}
   


    if (!sfunLayer) return;
    int nUseMana = 0, nUseMoney = 0, nUseLevel = 0;
    int nItemDwIdx = 0, nMoney = 10, nLevel = 10, nMana = 100, nFullMana = 100, nForBitChat = 0;
    //UpdateXXXNumber(nMana, nFullMana);
    if (g_pCoreShell) 
	{
        KUiPlayerRuntimeInfo Info;
        memset(&Info, 0, sizeof(KUiPlayerRuntimeInfo));
        g_pCoreShell->GetGameData(GDI_PLAYER_RT_INFO, (long) &Info, 0);
        nMana = max(Info.nMana, 0);
        nFullMana = max(Info.nManaFull, 0);

        //UpdateRuntimeAttribute(nMoney, nLevel,nForBitChat);
        KUiPlayerAttribute _Info;
        memset(&_Info, 0, sizeof(KUiPlayerAttribute));
        g_pCoreShell->GetGameData(GDI_PLAYER_RT_ATTRIBUTE, (unsigned long) &_Info, 0);
        nMoney = _Info.nMoney;
        nLevel = _Info.nLevel;
        nForBitChat = _Info.nForBitChat;
    }
    DWORD dwID;
    int nLen;
    BYTE cost;
    char *Buffer;
    while (((Kuiplayerfun *) sfunLayer)->GetChannelData(dwID, cost, Buffer, nLen,nItemDwIdx))  //???????
    {
        int nRet = IsHasCost(cost, nMoney, nLevel, nMana, nFullMana, nUseMoney, nUseLevel,nUseMana);
        bool bSend = !nRet;
        char szSystem[256] = {0};
        szSystem[0] = 0;
        if (!bSend) 
		{
            if (nRet == 2 && nUseLevel > 0)
                t_sprintf(szSystem,translate(strCoreInfo["CHAT_ERROR_REQUIRE_LEVEL"].c_str()).c_str(),nUseLevel);
            if (nRet == 1 && nUseMoney > 0)
                t_sprintf(szSystem,translate(strCoreInfo["CHAT_ERROR_REQUIRE_MONEY"].c_str()).c_str(),nUseMoney);

            if (nRet == 3 && nUseMana > 0)
                t_sprintf(szSystem,translate(strCoreInfo["CHAT_ERROR_REQUIRE_MANA"].c_str()).c_str(),nUseMana);
        } else {
            if (nUseMoney > 0)
                t_sprintf(szSystem, translate(strCoreInfo["CHAT_REQUIRE_MONEY"].c_str()).c_str(),nUseMoney);
            if (nUseMana > 0)
                t_sprintf(szSystem, translate(strCoreInfo["CHAT_REQUIRE_MANA"].c_str()).c_str(),nUseMana); //fix by tuanln
        }

        if (bSend)
            OnDirectSendChannelMessage(dwID, cost, Buffer, nLen, nItemDwIdx);

        ((Kuiplayerfun *) sfunLayer)->PopChannelData(dwID);

        if (szSystem[0]) 
		{
            if (chatLayer)
                chatLayer->addmsg((char *) translate(strCoreInfo["G_MESSAGE_SYSTEM_TONGZHI_HEAD"].c_str()).c_str(), szSystem);
        }
    }


	//phim phu
	for (int s = 0; s < MAX_FUZHUSKILL_COUNT; s++) 
	{
		if (auxiliaryskill[s].m_skillidx > 0 &&
			auxiliaryskill[s]._nextUseTime > 0 &&
			auxiliaryskill[s].timeLoopLayer &&
			auxiliaryskill[s].cdLabel) 
		{
			unsigned int now = SubWorld[0].m_dwCurrentTime;
			int remaining = auxiliaryskill[s]._nextUseTime - now;

			if (remaining > 0) 
			{
				auxiliaryskill[s].timeLoopLayer->setVisible(true);
				auxiliaryskill[s].cdLabel->setVisible(true);

				// Tính th?i gian còn l?i (giay, có 1 s? th?p phan n?u mu?n)
				float secondsLeft = remaining / 18.0f;

				// N?u mu?n hi?n th? d?ng "5.2"
				char buf[16];
				snprintf(buf, sizeof(buf), "%.1f", secondsLeft); // ho?c "%d" n?u b?n kh?ng c?n ph?n th?p phan

				auxiliaryskill[s].cdLabel->setString(buf);
			} 
			else 
			{
				auxiliaryskill[s]._nextUseTime = 0;
				auxiliaryskill[s].timeLoopLayer->setVisible(false);
				auxiliaryskill[s].cdLabel->setVisible(false);
			}
		}
		
        if (Npc[m_NpcIndex].m_ActiveAuraID == auxiliaryskill[s].m_skillidx)
        {
			if (auxiliaryskill[s].auraEffectRing)
				auxiliaryskill[s].auraEffectRing->setVisible(true);
        }
        else
        {
			if (auxiliaryskill[s].auraEffectRing)
				auxiliaryskill[s].auraEffectRing->setVisible(false);
        }
	}

}
