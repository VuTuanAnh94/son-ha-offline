#include "KuiChangeLockChestVN.h"
#include "gamecore/KCore.h"
#include "gamecore/CoreShell.h"
#include "vn/gameui/KuiWarnInfoVN.h"

extern iCoreShell* g_pCoreShell;
USING_NS_CC;

KuiChangeLockChestVN::KuiChangeLockChestVN()
{
	isOpen = false;
}

KuiChangeLockChestVN::~KuiChangeLockChestVN()
{
	isOpen = false;
}

KuiChangeLockChestVN* KuiChangeLockChestVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiChangeLockChestVN* popLayer = KuiChangeLockChestVN::create();

	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;

	return popLayer;
}

bool KuiChangeLockChestVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();


	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\chestlock\\changelockchest.spr");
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

void KuiChangeLockChestVN::addDialogData()
{
	if (!g_pCoreShell) return;

	pOldPassEditBox = EditBox::create(CCSize(112, 24), Scale9Sprite::create());
	const ccColor3B nfcolor = { 255,255,255 };
	if (pOldPassEditBox)
	{
		pOldPassEditBox->setFontColor(nfcolor);
		pOldPassEditBox->setFontSize(24);
		pOldPassEditBox->setMaxLength(10);
		pOldPassEditBox->setPosition(ccp(123, 74));
		pOldPassEditBox->setInputFlag(EditBox::InputFlag::PASSWORD);
		pOldPassEditBox->setInputMode(EditBox::InputMode::NUMERIC);
		pOldPassEditBox->setReturnType(EditBox::KeyboardReturnType::DONE);

		ParentNode_ItemEx->addChild(pOldPassEditBox);
	}

	pPassEditBox = EditBox::create(CCSize(112, 24), Scale9Sprite::create());
	if (pPassEditBox)
	{
		pPassEditBox->setFontColor(nfcolor);
		pPassEditBox->setFontSize(24);
		pPassEditBox->setMaxLength(10);
		pPassEditBox->setPosition(ccp(123, 54));
		pPassEditBox->setInputFlag(EditBox::InputFlag::PASSWORD);
		pPassEditBox->setInputMode(EditBox::InputMode::NUMERIC);
		pPassEditBox->setReturnType(EditBox::KeyboardReturnType::DONE);

		ParentNode_ItemEx->addChild(pPassEditBox);
	}
	pRePassEditBox = EditBox::create(CCSize(112, 24), Scale9Sprite::create());
	if (pRePassEditBox)
	{
		pRePassEditBox->setFontColor(nfcolor);
		pRePassEditBox->setFontSize(24);
		pRePassEditBox->setMaxLength(10);
		pRePassEditBox->setPosition(ccp(123, 36));
		pRePassEditBox->setInputFlag(EditBox::InputFlag::PASSWORD);
		pRePassEditBox->setInputMode(EditBox::InputMode::NUMERIC);
		pRePassEditBox->setReturnType(EditBox::KeyboardReturnType::DONE);

		ParentNode_ItemEx->addChild(pRePassEditBox);
	}
}


void KuiChangeLockChestVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\input\\btn_ok.spr");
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
	okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuiChangeLockChestVN::ChangePassCallBackFunc));

	okConfirm->setPosition(ccp(-37, 11));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\input\\btn_cancel.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiChangeLockChestVN::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(37, 11));

	CCMenu* menu = CCMenu::create(okConfirm, closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 3));
	ParentNode_ItemEx->addChild(menu);
}

void KuiChangeLockChestVN::ChangePassCallBackFunc(CCObject* pSender)
{
	std::string strText;
	std::string strText1;
	std::string strText2;
	char str[256];

	if (pOldPassEditBox && pPassEditBox && pRePassEditBox)
	{
		strText = pOldPassEditBox->getText();
		strText1 = pPassEditBox->getText();
		strText2 = pRePassEditBox->getText();

		if ((strText1.length() > 10 || strText1.length() < 0) && (strText2.length() > 10 || strText2.length() < 0) && (strText.length() > 10 || strText.length() < 0))
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Chest_WrongLengthOrNull"].c_str()).c_str());
			this->addChild(KuiWarnInfoVN::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
		if (strcmp(strText1.c_str(), strText2.c_str()) != 0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["DifferencePass"].c_str()).c_str());
			this->addChild(KuiWarnInfoVN::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
	}
	else
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_DATA_ERROR"].c_str()).c_str());
		this->addChild(KuiWarnInfoVN::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	string oldPass = pOldPassEditBox->getText();

	if (oldPass.length() <= 0) return;

	for (int i = 0; i < oldPass.length(); i++)
	{
		if (!isdigit((unsigned char)oldPass[i]))
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Chest_WrongPass"].c_str()).c_str());
			this->addChild(KuiWarnInfoVN::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
	}

	string newPass = pPassEditBox->getText();

	if (newPass.length() <= 0) return;

	for (int i = 0; i < newPass.length(); i++)
	{
		if (!isdigit((unsigned char)newPass[i]))
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Chest_WrongPass"].c_str()).c_str());
			this->addChild(KuiWarnInfoVN::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
	}

	//Gui Request doi ma~ ruong
	SendClientCPChangeCmd(atoi((char*)pOldPassEditBox->getText()), atoi((char*)pPassEditBox->getText()));

	CCNode* node = NULL;

	if (pSender)
	{
		node = dynamic_cast<CCNode*>(pSender);
	}

	if (m_callfun && m_callbackListener)
	{
		(m_callbackListener->*m_callfun)(node);
	}
	this->removeFromParentAndCleanup(true);


}
void KuiChangeLockChestVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;

	if (pSender)
	{
		CCNode* node = dynamic_cast<CCNode*>(pSender);
		node->setTag(3000);
	}

	if (m_callfun && m_callbackListener)
	{
		(m_callbackListener->*m_callfun)(node);
	}
	this->removeFromParentAndCleanup(true);
}

void KuiChangeLockChestVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}

bool KuiChangeLockChestVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
CCRect KuiChangeLockChestVN::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition();
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x;
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y;

	return rc;
}
