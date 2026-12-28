#include "gamecore/KCore.h"
#include "gamecore/CoreShell.h"
#include "KuiTongMemberChangeVN.h"
#include "engine/KStrBase.h"
#include <vn/gamecore/KCoreVN.h>


//#include "gamecore/KPlayer.h"
USING_NS_CC;

extern iCoreShell* g_pCoreShell;

KuiTongMemberChangeVN::KuiTongMemberChangeVN()
{
	isOpen = false;
	ParentNode_Positon = NULL;
	m_nPos = -1;
}

KuiTongMemberChangeVN::~KuiTongMemberChangeVN()
{
	isOpen = false;
}

//创建确定弹出框
KuiTongMemberChangeVN* KuiTongMemberChangeVN::create(BYTE ui, BYTE figure, char* curName, int pos, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongMemberChangeVN* popLayer = KuiTongMemberChangeVN::create();

	if (curName)
		strcpy(popLayer->curName, curName);
	popLayer->figure = figure;
	popLayer->m_nPos = pos;
	popLayer->addDialogData(ui);
	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTongMemberChangeVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	t_sprintf(nSprName, "\\ui\\tong\\tongmemberchange\\memberchangebox.spr");
	g_StrLower(nSprName);
	CCTexture2D* pDoiTenTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pDoiTenTexture)
	{
		CCSprite* spriteBox = CCSprite::createWithTexture(pDoiTenTexture);
		ParentNode_Positon = spriteBox;
		spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
		this->addChild(spriteBox);

		//获得背景图片的大小
		CCSize contentSize = spriteBox->getContentSize();
		m_size = contentSize;
		m_origin = spriteBox->getPosition();
	}


	this->setTouchEnabled(true);

	return true;
}

void KuiTongMemberChangeVN::addDialogData(BYTE ui)
{
	typ = ui;
	if (typ == UI_TONG_CHANGE_KICK)
	{
		char nSprName[128] = { 0 };
		int m_nWidth, m_nHeight, nFrams;
		t_sprintf(nSprName, "\\ui\\tong\\tongmemberchange\\title_kick.spr");
		g_StrLower(nSprName);
		CCTexture2D* pKickTitleTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pKickTitleTexture)
		{
			CCSprite* spriteBox = CCSprite::createWithTexture(pKickTitleTexture);
			spriteBox->setPosition(ccp(m_size.width / 2, m_size.height - 14));
			ParentNode_Positon->addChild(spriteBox, 1);
		}
	}
	CCSize lbSize = CCSize(120, 50);
	LabelTTF* pNameEditBox = LabelTTF::create(translate(U2V(curName).c_str()).c_str(), _language_FontPath, 14, lbSize, kCCTextAlignmentCenter);
	pNameEditBox->setPosition(ccp(m_size.width / 2, 32));
	ParentNode_Positon->addChild(pNameEditBox);
}

void KuiTongMemberChangeVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	CCMenuItemSprite* colseCancel = NULL;
	t_sprintf(nSprName, "\\UI\\common\\btn_cancel_2.spr");
	g_StrLower(nSprName);

	CCTexture2D* pHuyBo = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pHuyBo)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		colseCancel = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongMemberChangeVN::buttonCallBackFunc));

		colseCancel->setPosition(ccp(34, 0));
	}

	
	CCMenuItemSprite* colseConfirm = NULL;

	t_sprintf(nSprName, "\\UI\\common\\btn_confirm_2.spr");
	g_StrLower(nSprName);

	CCTexture2D* pXacNhan = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pXacNhan)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		colseConfirm = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongMemberChangeVN::confirmCallBackFunc));

		colseConfirm->setPosition(ccp(-32, 0));
	}

	CCMenu* menu = CCMenu::create(colseConfirm, colseCancel, NULL);
	menu->setPosition(ccp(m_size.width / 2, 17));
	ParentNode_Positon->addChild(menu);
}

void KuiTongMemberChangeVN::confirmCallBackFunc(CCObject* pSender)
{

	// type = 0 -> chuyen vi
	// type = 1 -> kick thanh vien
	//UI_TONG_CHANGE_MASTER = 0 -> chuyen vi
	//UI_TONG_CHANGE_KICK = 1 -> kick thanh vien
	KTongOperationParam Param;
	KTongMemberItem Players;
	memset(&Players, 0, sizeof(KTongMemberItem));
	memset(&Param, 0, sizeof(KTongOperationParam));

	switch (typ)
	{
	case UI_TONG_CHANGE_MASTER:
		Param.eOper = TONG_ACTION_DEMISE;
		Param.nData[0] = figure;
		Param.nData[1] = m_nPos;

		strcpy(Players.Name, curName);

		g_pCoreShell->TongOperation(GTOI_TONG_ACTION, (unsigned long)&Param, (long)&Players);
		break;
	case UI_TONG_CHANGE_KICK:
		Param.eOper = TONG_ACTION_DISMISS;
		Param.nData[0] = figure;
		Param.nData[1] = m_nPos;

		strcpy(Players.Name, curName);

		g_pCoreShell->TongOperation(GTOI_TONG_ACTION, (unsigned long)&Param, (long)&Players);
		break;
	default:
		break;
	}

	buttonCallBackFunc(pSender);
}
void KuiTongMemberChangeVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}

void KuiTongMemberChangeVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}
bool KuiTongMemberChangeVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
