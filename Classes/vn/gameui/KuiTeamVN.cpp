#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuiTeamVN.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;



//创建确定弹出框
KuiTeamVN * KuiTeamVN::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiTeamVN* popLayer = KuiTeamVN::create();

	if (!popLayer)
		return NULL;

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTeamVN::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//精灵帧缓存
	//CCSpriteFrameCache * sfCache = CCSpriteFrameCache::sharedSpriteFrameCache();
	//sfCache->addSpriteFramesWithFile("p_tips.plist");
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	/*ccColor4B color = ccc4(112, 128, 144, 150);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setPosition(CCPointMake(0,0));
	//colorLayer->setContentSize(winSize);//设置和窗口的大小
	this->addChild(colorLayer);
	*/
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));

	t_sprintf(nSprName, "%s", "\\ui\\team\\teambox.spr");

	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Team= spriteBox;
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2, origin.y+visibleSize.height/2));
    spriteBox->setScale(1.5);
	this->addChild(spriteBox);
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();

	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiTeamVN::addDialogData()
{
	if  (!g_pCoreShell) return;

	btnSize.width = 126;
	btnSize.height = 14;

	pMoneyLabel = LabelTTF::create("", "fonts/gb_song.ttf", 12);//统帅
	pMoneyLabel->setAnchorPoint(ccp(0, 0));
	pMoneyLabel->setPosition(ccp(72, 36));
	ParentNode_Team->addChild(pMoneyLabel, 1);

	m_pLayer = Layer::create();
	ParentNode_Team->addChild(m_pLayer);

	// Create the checkbox
	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\team\\btn_team.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCTexture2D* check_box_normal = bgCur;

	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCTexture2D* check_box_active = bgCur;

	bgCur = _getinidata.findinidata_one(nSprName, 2, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCTexture2D* check_box_active_disable = bgCur;
	//checkBox = CheckBox::create();
	checkBox = ui::CheckBox::createWithTexture2D(check_box_normal,
		check_box_active_disable,
		check_box_active_disable, check_box_normal, check_box_active);
	checkBox->setTouchEnabled(true);
	checkBox->setPosition(ccp(105, 13));
	checkBox->addEventListenerCheckBox(this, checkboxselectedeventselector(KuiTeamVN::selectedBoxStateEvent));
	ParentNode_Team->addChild(checkBox);

	pPlayersListView = ListView::create();
	// set list view direction
	pPlayersListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	pPlayersListView->setTouchEnabled(true);
	pPlayersListView->setBounceEnabled(true);
	pPlayersListView->setBackGroundImage("loadingStart.png");
	pPlayersListView->setBackGroundImageScale9Enabled(true);
	pPlayersListView->setBackGroundImageColor(ccc3(0, 30, 19));
	pPlayersListView->setBackGroundImageOpacity(0);
	pPlayersListView->setSize(CCSizeMake(126, 110));
	pPlayersListView->setPosition(ccp(5, m_size.height / 2 - 50));
	pPlayersListView->addEventListenerListView(this, listvieweventselector(KuiTeamVN::selectedPlayersListItemEvent));
	ParentNode_Team->addChild(pPlayersListView);
	UpdateData(NULL);
	pPlayersListView->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
	pPlayersListView->refreshView();
	pPlayersListView->jumpToBottom();
	//周围玩家
	pNearbyPlayerslistView = ListView::create();
	// set list view direction
	pNearbyPlayerslistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	pNearbyPlayerslistView->setTouchEnabled(true);
	pNearbyPlayerslistView->setBounceEnabled(true);
	pNearbyPlayerslistView->setBackGroundImage("loadingStart.png");
	pNearbyPlayerslistView->setBackGroundImageScale9Enabled(true);
	pNearbyPlayerslistView->setBackGroundImageColor(ccc3(0, 30, 19));
	pNearbyPlayerslistView->setBackGroundImageOpacity(0);
	pNearbyPlayerslistView->setSize(CCSizeMake(126, 110));
	pNearbyPlayerslistView->setPosition(ccp(m_size.width / 2 + 40, m_size.height / 2 - 50));
	pNearbyPlayerslistView->addEventListenerListView(this, listvieweventselector(KuiTeamVN::selectedItemEvent));
	ParentNode_Team->addChild(pNearbyPlayerslistView);
	OnRefresh();

	pNearbyPlayerslistView->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
	pNearbyPlayerslistView->refreshView();
	pNearbyPlayerslistView->jumpToBottom();
	
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数

void KuiTeamVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	t_sprintf(nSprName, "%s", "\\ui\\team\\btn_close.spr");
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

	CCMenuItemSprite* colseConfirm = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(KuiTeamVN::buttonCallBackFunc));
	colseConfirm->setPosition(ccp(177 + 177 / 2, m_size.height - 207 - sprite_colse_select->getContentSize().height / 2));
	//邀请加入
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\team\\btn_invite.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Invite_normal = CCSprite::createWithTexture(bgCur);
	sprite_Invite_normal->setAnchorPoint(ccp(0, 0));
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Invite_select = CCSprite::createWithTexture(bgCur);
	sprite_Invite_select->setAnchorPoint(ccp(0, 0));

	CCMenuItemSprite* InviteConfirm = CCMenuItemSprite::create(sprite_Invite_normal, sprite_Invite_select, this, menu_selector(KuiTeamVN::btnCallBackFunc));
	InviteConfirm->setPosition(ccp(m_size.width / 2, 163));
	InviteConfirm->setTag(1);

	//踢出队伍 \Spr\Ui3\组队\邀请加入.spr
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\team\\btn_kick.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Kick_normal = CCSprite::createWithTexture(bgCur);
	sprite_Kick_normal->setAnchorPoint(ccp(0, 0));
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Kick_select = CCSprite::createWithTexture(bgCur);
	sprite_Kick_select->setAnchorPoint(ccp(0, 0));

	CCMenuItemSprite* KickConfirm = CCMenuItemSprite::create(sprite_Kick_normal, sprite_Kick_select, this, menu_selector(KuiTeamVN::btnCallBackFunc));
	KickConfirm->setPosition(ccp(m_size.width / 2, 143));
	KickConfirm->setTag(2);
	//队长移交 \Spr\Ui3\组队\队长移交.spr
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\team\\btn_appoint.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Appoint_normal = CCSprite::createWithTexture(bgCur);
	sprite_Appoint_normal->setAnchorPoint(ccp(0, 0));
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Appoint_select = CCSprite::createWithTexture(bgCur);
	sprite_Appoint_select->setAnchorPoint(ccp(0, 0));

	CCMenuItemSprite* AppointConfirm = CCMenuItemSprite::create(sprite_Appoint_normal, sprite_Appoint_select, this, menu_selector(KuiTeamVN::btnCallBackFunc));
	AppointConfirm->setPosition(ccp(m_size.width / 2, 123));
	AppointConfirm->setTag(3);
	//刷新
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\team\\btn_refesh.spr");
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

	CCMenuItemSprite* RefreshConfirm = CCMenuItemSprite::create(sprite_Refresh_normal, sprite_Refresh_select, this, menu_selector(KuiTeamVN::btnCallBackFunc));
	RefreshConfirm->setPosition(ccp(m_size.width / 2, 103));
	RefreshConfirm->setTag(4);

	//离开队伍
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\team\\btn_leave.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Leave_normal = CCSprite::createWithTexture(bgCur);
	sprite_Leave_normal->setAnchorPoint(ccp(0, 0));
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_Leave_select = CCSprite::createWithTexture(bgCur);
	sprite_Leave_select->setAnchorPoint(ccp(0, 0));

	CCMenuItemSprite* LeaveConfirm = CCMenuItemSprite::create(sprite_Leave_normal, sprite_Leave_select, this, menu_selector(KuiTeamVN::btnCallBackFunc));
	LeaveConfirm->setPosition(ccp(m_size.width / 2, 83));
	LeaveConfirm->setTag(5);
	//加入菜单
	CCMenu* menu = CCMenu::create(colseConfirm, InviteConfirm, KickConfirm, AppointConfirm, RefreshConfirm, LeaveConfirm, NULL);
	menu->setAnchorPoint(ccp(0, 0));
	menu->setPosition(ccp(0, 0));             //菜单位置设置为弹出框左下
	ParentNode_Team->addChild(menu);         //加到父层里

	KUiPlayerTeam mTeam;
	ZeroMemory(&mTeam, sizeof(mTeam));
	if (g_pCoreShell->TeamOperation(TEAM_OI_GD_INFO, (unsigned long)&mTeam, 0)) //没有队伍 就创建一支队伍
	{//有队伍
		if (mTeam.bTeamLeader)
		{//队长
			//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("提示:已经是队长,不能选择队员！");
			KickConfirm->setEnabled(true);
			AppointConfirm->setEnabled(true);
			LeaveConfirm->setEnabled(true);
		}
		else
		{//队员
			LeaveConfirm->setEnabled(true);
			KickConfirm->setEnabled(false);
			AppointConfirm->setEnabled(false);
		}
	}
	else
	{//没有队伍
		KickConfirm->setEnabled(false);
		AppointConfirm->setEnabled(false);
		LeaveConfirm->setEnabled(false);
	}

}

void KuiTeamVN::selectedBoxStateEvent(CCObject* pSender, ui::CheckBoxEventType type)
{
	if (!g_pCoreShell || !g_GameWorld) return;
	switch (type)
	{
	case CHECKBOX_STATE_EVENT_UNSELECTED:
	{
		g_pCoreShell->TeamOperation(TEAM_OI_LEAVE, 0, 0);
	}
	break;
	case CHECKBOX_STATE_EVENT_SELECTED:
		g_pCoreShell->TeamOperation(TEAM_OI_CREATE, 0, 0);
		break;
	default:
		break;
	}
}
