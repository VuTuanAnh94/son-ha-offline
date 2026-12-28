#include "KuiDelLockChestVN.h"
#include "gamecore/KCore.h"
#include "gamecore/CoreShell.h"

extern iCoreShell* g_pCoreShell;
USING_NS_CC;

KuiDelLockChestVN::KuiDelLockChestVN()
{
	isOpen = false;
}

KuiDelLockChestVN::~KuiDelLockChestVN()
{
	isOpen = false;
}

KuiDelLockChestVN* KuiDelLockChestVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiDelLockChestVN* popLayer = KuiDelLockChestVN::create();

	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;

	return popLayer;
}

bool KuiDelLockChestVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();


	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\chestlock\\dellockchest.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
	this->addChild(spriteBox);


	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	return true;
}

void KuiDelLockChestVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\UI\\common\\btn_confirm_2.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_ok_btn_confirm_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_ok_btn_confirm_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* okConfirm = NULL;
	okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuiDelLockChestVN::DelLockChestCallBackFunc));
	okConfirm->setPosition(ccp(-34, 0));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\UI\\common\\btn_cancel_2.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiDelLockChestVN::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(34, 0));

	CCMenu* menu = CCMenu::create(okConfirm, closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 17));
	ParentNode_ItemEx->addChild(menu);
}

void KuiDelLockChestVN::DelLockChestCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;

	SendClientCPResetCmd(0);

	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);

	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}
void KuiDelLockChestVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;

	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}

void KuiDelLockChestVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}
bool KuiDelLockChestVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}

CCRect KuiDelLockChestVN::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition();
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x;
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y;

	return rc;
}