#include "KuiLockChestVN.h"
#include "gamecore/KCore.h"
#include "gamecore/CoreShell.h"
#include "vn/gameui/KuiWarnInfoVN.h"

extern iCoreShell* g_pCoreShell;
USING_NS_CC;

KuiLockChestVN::KuiLockChestVN()
{
	isOpen = false;
}

KuiLockChestVN::~KuiLockChestVN()
{
	isOpen = false;
}

KuiLockChestVN* KuiLockChestVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiLockChestVN* popLayer = KuiLockChestVN::create();
	
	popLayer->addDialogData();

	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;

	return popLayer;
}

bool KuiLockChestVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();


	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\chestlock\\createlock.spr");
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

void KuiLockChestVN::addDialogData()
{
	if (!g_pCoreShell) return;

	pPassEditBox = EditBox::create(CCSize(112, 24), Scale9Sprite::create());
	const ccColor3B nfcolor = { 255,255,255 };
	if (pPassEditBox)
	{
		pPassEditBox->setFontColor(nfcolor);
		pPassEditBox->setFontSize(24);
		pPassEditBox->setMaxLength(10);
		pPassEditBox->setPosition(ccp(110, 69));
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
		pRePassEditBox->setPosition(ccp(110, 45));
		pRePassEditBox->setInputFlag(EditBox::InputFlag::PASSWORD);
		pRePassEditBox->setInputMode(EditBox::InputMode::NUMERIC);
		pRePassEditBox->setReturnType(EditBox::KeyboardReturnType::DONE);

		ParentNode_ItemEx->addChild(pRePassEditBox);
	}

}


void KuiLockChestVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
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
	okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuiLockChestVN::CreatePassCallBackFunc));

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
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiLockChestVN::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(37, 11));

	CCMenu* menu = CCMenu::create(okConfirm, closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 3));
	ParentNode_ItemEx->addChild(menu);
}

void KuiLockChestVN::CreatePassCallBackFunc(CCObject* pSender)
{
	std::string strText1;
	std::string strText2;

	char str[256];
	if (pPassEditBox && pRePassEditBox)
	{
		strText1 = pPassEditBox->getText();
		strText2 = pRePassEditBox->getText();
		
		if ((strText1.length() > 10 || strText1.length() < 0) && (strText2.length() > 10 || strText2.length() < 0))
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Chest_WrongLengthOrNull"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
		if (strcmp(strText1.c_str(), strText2.c_str()) != 0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Chest_DifferencePass"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
	}
	else
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_DATA_ERROR"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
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

	SendClientCPResetCmd(atoi((char*)pPassEditBox->getText())); // tao password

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
bool KuiLockChestVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}

void KuiLockChestVN::buttonCallBackFunc(CCObject* pSender)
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

void KuiLockChestVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}


CCRect KuiLockChestVN::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition();
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x;
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y;

	return rc;
}