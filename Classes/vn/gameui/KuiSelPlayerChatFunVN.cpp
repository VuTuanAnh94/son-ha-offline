#include "KuiSelPlayerChatFunVN.h"
#include "gamecore/KCore.h"
#include "gameui/Kuiplayerfun.h"
#include "gamecore/KTongProtocol.h"
#include "gamecore/CoreShell.h"

extern iCoreShell* g_pCoreShell;

KuiSelPlayerChatFunVN::KuiSelPlayerChatFunVN()
{
	colorLayer = NULL;
	playerName = "";
	needClose = false;
}

KuiSelPlayerChatFunVN::~KuiSelPlayerChatFunVN()
{
	colorLayer = NULL;
	playerName = "";
	needClose = false;
}

KuiSelPlayerChatFunVN* KuiSelPlayerChatFunVN::create(char* playerName, Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiSelPlayerChatFunVN* popLayer = KuiSelPlayerChatFunVN::create();
	popLayer->setcoloseButton(pos, callbackListener, callfun);
	popLayer->SetPlayerName(playerName);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiSelPlayerChatFunVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	ccColor4B color = ccc4(112, 128, 144, 0);
	colorLayer = CCLayerColor::create(color);
	colorLayer->setAnchorPoint(ccp(0.5f, 0));
	colorLayer->setContentSize(CCSizeMake(90, 80));

	this->addChild(colorLayer);

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne);
	return true;
}

void KuiSelPlayerChatFunVN::setcoloseButton(Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	ZeroMemory(nSprName, sizeof(nSprName));

	colorLayer->setPosition(pos);

	t_sprintf(nSprName, "%s", "\\ui\\selname\\chat.spr");//chon tu khung chat
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_chat_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_chat_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* chatConfirm = CCMenuItemSprite::create(sprite_chat_normal, sprite_chat_select, this, menu_selector(KuiSelPlayerChatFunVN::ChatCallBackFunc));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\selname\\friend.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_friend_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_friend_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* friendConfirm = CCMenuItemSprite::create(sprite_friend_normal, sprite_friend_select, this, menu_selector(KuiSelPlayerChatFunVN::FriendCallBackFunc));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\selname\\blacklist.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_blacklist_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_blacklist_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* blacklistConfirm = CCMenuItemSprite::create(sprite_blacklist_normal, sprite_blacklist_select, this, menu_selector(KuiSelPlayerChatFunVN::BackListCallBackFunc));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\selname\\searchname.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_searchname_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_searchname_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* searchnameConfirm = CCMenuItemSprite::create(sprite_searchname_normal, sprite_searchname_select, this, menu_selector(KuiSelPlayerChatFunVN::SearchNameCallBackFunc));



	CCMenu* menu = CCMenu::create(chatConfirm,friendConfirm,blacklistConfirm,searchnameConfirm, NULL);
	menu->alignItemsVerticallyWithPadding(0);
	menu->setPosition(ccp(sprite_searchname_select->getContentSize().width / 2, sprite_searchname_select->getContentSize().height * 4 / 2));
	colorLayer->addChild(menu);
}

void KuiSelPlayerChatFunVN::ChatCallBackFunc(CCObject* pSender)  //fix by tuanln VH ten nhan vat tan gau khi bam vao khung giao tiep
{
	char nTempName[64];
    t_sprintf(nTempName, "%s%s%s", "/", playerName.c_str(), ": ");
    if (g_GameWorld)
		g_GameWorld->setchatInputText(nTempName); //set input tren khung chat giua

	buttonCallBackFunc(pSender);
}

void KuiSelPlayerChatFunVN::FriendCallBackFunc(CCObject* pSender)
{
	g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_INVITE, (unsigned long)playerName.c_str(), 0);
	buttonCallBackFunc(pSender);
}

void KuiSelPlayerChatFunVN::BackListCallBackFunc(CCObject* pSender)
{
	g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_BLACKLIST, (unsigned long)playerName.c_str(), (long)&BLACKLIST_UNITNAME);
	buttonCallBackFunc(pSender);
}

void KuiSelPlayerChatFunVN::SearchNameCallBackFunc(CCObject* pSender)
{
	buttonCallBackFunc(pSender);
}

void KuiSelPlayerChatFunVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParent();
}

bool KuiSelPlayerChatFunVN::onTouchBegan(CCTouch* touch, CCEvent* pevent)
{
	CCPoint point = colorLayer->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(touch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, colorLayer->getContentSize().width, colorLayer->getContentSize().height);
	m_bScrolling = rect.containsPoint(point);
	m_lastPoint = point;

	if (m_bScrolling)
		return true;
	else
	{
		needClose = true;
		return false;
	}
}

void KuiSelPlayerChatFunVN::update(float delta)
{
	if (needClose)
		buttonCallBackFunc(NULL);
}
