#include "KuiSelPKStateVN.h"
#include "gamecore/KCore.h"

#include "gamecore/CoreShell.h"

extern iCoreShell* g_pCoreShell;

KuiSelPKStateVN::KuiSelPKStateVN()
{
	colorLayer = NULL;
	needClose = false;
}

KuiSelPKStateVN::~KuiSelPKStateVN()
{
	colorLayer = NULL;
	needClose = false;
}

KuiSelPKStateVN* KuiSelPKStateVN::create(Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiSelPKStateVN* popLayer = KuiSelPKStateVN::create();
	popLayer->setcoloseButton(pos, callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiSelPKStateVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	ccColor4B color = ccc4(112, 128, 144, 0);
	colorLayer = CCLayerColor::create(color);
	colorLayer->setContentSize(CCSizeMake(90, 80));

	this->addChild(colorLayer);

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne);
	return true;
}

void KuiSelPKStateVN::setcoloseButton(Vec2 pos, CCObject* callbackListener, SEL_CallFuncN callfun)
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

	CCMenuItemImage* pPK_0_Item;
	CCMenuItemImage* pPK_1_Item;
	CCMenuItemImage* pPK_2_Item;

	t_sprintf(nSprName, "\\ui\\btn\\btn_pk_0.spr");
	g_StrLower(nSprName);
	CCTexture2D* pPk_0_ItemTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPk_0_ItemTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pPK_Normal_Texture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pPK_Click_Texture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPK_0_Item = CCMenuItemImage::createWithTexture(pPK_Normal_Texture, pPK_Click_Texture, NULL, this, menu_selector(KuiSelPKStateVN::mainPkSwitchCallback));
		pPK_0_Item->setTag(UI_CONTROL_PK_0);
	}

	t_sprintf(nSprName, "\\ui\\btn\\btn_pk_1.spr");
	g_StrLower(nSprName);
	CCTexture2D* pPk_1_ItemTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPk_1_ItemTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pPK_Normal_Texture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pPK_Click_Texture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPK_1_Item = CCMenuItemImage::createWithTexture(pPK_Normal_Texture, pPK_Click_Texture, NULL, this, menu_selector(KuiSelPKStateVN::mainPkSwitchCallback));
		pPK_1_Item->setTag(UI_CONTROL_PK_1);
	}

	t_sprintf(nSprName, "\\ui\\btn\\btn_pk_2.spr");
	g_StrLower(nSprName);
	CCTexture2D* pPk_2_ItemTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPk_2_ItemTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pPK_Normal_Texture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pPK_Click_Texture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPK_2_Item = CCMenuItemImage::createWithTexture(pPK_Normal_Texture, pPK_Click_Texture, NULL, this, menu_selector(KuiSelPKStateVN::mainPkSwitchCallback));
		pPK_2_Item->setTag(UI_CONTROL_PK_2);
	}


	CCMenu* menu = CCMenu::create(pPK_0_Item, pPK_1_Item, pPK_2_Item, NULL);
	menu->alignItemsVerticallyWithPadding(5);
	menu->setPosition(ccp(pPK_0_Item->getContentSize().width / 2, pPK_0_Item->getContentSize().height * 4 / 2));
	colorLayer->addChild(menu);
}

void KuiSelPKStateVN::mainPkSwitchCallback(CCObject* pSender)
{
	CCMenuItemImage* temp = (CCMenuItemImage*)pSender;
	int pkChange = temp->getTag();

	int nPk = g_pCoreShell->GetGameData(GDI_PK_SETTING, 0, 0);

	CCLOG("KuiSelPKStateVN pkChange: %d nPk: %d",pkChange,nPk);

	//if (nPk != pkChange)
		g_pCoreShell->OperationRequest(GOI_PK_SETTING, 0, pkChange);

	buttonCallBackFunc(pSender);
}

void KuiSelPKStateVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParent();
}

bool KuiSelPKStateVN::onTouchBegan(CCTouch* touch, CCEvent* pevent)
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

void KuiSelPKStateVN::update(float delta)
{
	if (needClose)
		buttonCallBackFunc(NULL);
}