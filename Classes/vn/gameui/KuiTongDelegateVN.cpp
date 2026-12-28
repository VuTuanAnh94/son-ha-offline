#include "gamecore/KCore.h"
#include "KuiTongDelegateVN.h"
#include "engine/KStrBase.h"

#include <list>
#include "gamecore/KPlayer.h"
USING_NS_CC;

KuiTongDelegateVN::KuiTongDelegateVN()
{
	isOpen = false;
	ParentNode_Positon = NULL;
	m_btnStudent = NULL;
	m_btnCatain = NULL;
	m_btnElder = NULL;
}

KuiTongDelegateVN::~KuiTongDelegateVN()
{
	isOpen = false;
}

KuiTongDelegateVN* KuiTongDelegateVN::create(char* title, int figure, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongDelegateVN* popLayer = KuiTongDelegateVN::create();
	popLayer->addDialogData(title, figure);
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiTongDelegateVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	t_sprintf(nSprName, "\\ui\\tong\\tongdelegate\\daithanbox.spr");
	g_StrLower(nSprName);
	CCTexture2D* pChucvuTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pChucvuTexture)
	{
		CCSprite* spriteBox = CCSprite::createWithTexture(pChucvuTexture);
		ParentNode_Positon = spriteBox;
		spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
		this->addChild(spriteBox);

		CCSize contentSize = spriteBox->getContentSize();
		m_size = contentSize;
		m_origin = spriteBox->getPosition();
	}


	this->setTouchEnabled(true);

	title = 0;

	return true;
}

void KuiTongDelegateVN::addDialogData(char* usr, int figure)
{
	strcpy(curName, usr);
	title = figure;

	char title[128];
	t_sprintf(title,"%s", usr);

	LabelTTF* lbOnOffline = LabelTTF::create(title, _language_FontPath, 12);
	lbOnOffline->setColor(Color3B::GREEN);
	lbOnOffline->setAnchorPoint(ccp(0, 0));
	lbOnOffline->setPosition(ccp(80, 89));
	ParentNode_Positon->addChild(lbOnOffline);
}

void KuiTongDelegateVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	CCMenuItemSprite* colseCancel = NULL;
	t_sprintf(nSprName, "%s","\\UI\\common\\btn_cancel_2.spr");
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
			pSelectedTexture, this, menu_selector(KuiTongDelegateVN::buttonCallBackFunc));

		colseCancel->setPosition(ccp(60, -60));
	}

	CCMenuItemSprite* colseConfirm = NULL;
	t_sprintf(nSprName, "%s","\\UI\\common\\btn_confirm_2.spr");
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
			pSelectedTexture, this, menu_selector(KuiTongDelegateVN::confirmCallBackFunc));

		colseConfirm->setPosition(ccp(-60, -60));
	}

	t_sprintf(nSprName, "%s","\\ui\\tong\\tongdelegate\\nguyensoai.spr");
	g_StrLower(nSprName);
	CCTexture2D* pCaptainTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCaptainTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		if (title != 2)
		{
			m_btnCatain = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiTongDelegateVN::btnCallBackFunc));
		}
		else
		{
			m_btnCatain = CCMenuItemImage::createWithTexture(
				pSelectedTexture,
				pNormalTexture,
				NULL, this, menu_selector(KuiTongDelegateVN::btnCallBackFunc));
		}

		m_btnCatain->setAnchorPoint(ccp(0, 0));
		m_btnCatain->setPosition(ccp(71 - 105 + 1, -29));
		m_btnCatain->setTag(2);
	}

	t_sprintf(nSprName, "%s","\\ui\\tong\\tongdelegate\\tienphong.spr");
	g_StrLower(nSprName);
	CCTexture2D* pstudentTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pstudentTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		if (title != 3)
		{
			m_btnStudent = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiTongDelegateVN::btnCallBackFunc));
		}
		else
		{
			m_btnStudent = CCMenuItemImage::createWithTexture(
				pSelectedTexture,
				pNormalTexture,
				NULL, this, menu_selector(KuiTongDelegateVN::btnCallBackFunc));
		}

		m_btnStudent->setAnchorPoint(ccp(0, 0));
		m_btnStudent->setPosition(ccp(71 * 2 - 105 + 2, -29));
		m_btnStudent->setTag(3);
	}

	CCMenu* menu = CCMenu::create(m_btnCatain, m_btnStudent, colseConfirm, colseCancel, NULL);
	menu->setPosition(ccp(m_size.width / 2, m_size.height / 2)); //菜单位置设置为弹出框左下
	ParentNode_Positon->addChild(menu);


	if (Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure() == enumTONG_FIGURE_MASTER)
	{
		t_sprintf(nSprName,"%s", "\\ui\\tong\\tongdelegate\\thuatuong.spr");
		g_StrLower(nSprName);
		CCTexture2D* pelderTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pelderTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			if (title != 1)
			{
				m_btnElder = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiTongDelegateVN::btnCallBackFunc));
			}
			else
			{
				m_btnElder = CCMenuItemImage::createWithTexture(
					pSelectedTexture,
					pNormalTexture,
					NULL, this, menu_selector(KuiTongDelegateVN::btnCallBackFunc));
			}

			m_btnElder->setAnchorPoint(ccp(0, 0));
			m_btnElder->setPosition(ccp(-105, -29));
			m_btnElder->setTag(1);
			menu->addChild(m_btnElder);
		}
	}
}

void KuiTongDelegateVN::btnCallBackFunc(CCObject* pSender)
{

	char nSprName[64] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	SPRFRAMSINFO nSprInfo;
	CCTexture2D* bgCur = NULL;
	CCMenuItemImage* curItem = NULL;

	switch (title)
	{
	case 1:
	{
		t_sprintf(nSprName,"%s", "\\ui\\tong\\tongdelegate\\thuatuong.spr");
		g_StrLower(nSprName);
		curItem = m_btnElder;
		break;
	}
	case 2:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongdelegate\\nguyensoai.spr");
		g_StrLower(nSprName);
		curItem = m_btnCatain;
		break;
	}
	case 3:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongdelegate\\tienphong.spr");
		g_StrLower(nSprName);
		curItem = m_btnStudent;
		break;
	}
	default:
		break;
	}

	CCTexture2D* pCurItem = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCurItem)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);

		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_old_normal = CCSprite::createWithTexture(bgCur);

		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_old_select = CCSprite::createWithTexture(bgCur);

		if (curItem)
		{
			curItem->setNormalImage(sprite_old_normal);
			curItem->setSelectedImage(sprite_old_select);
		}
	}

	CCNode* node = dynamic_cast<CCNode*>(pSender);
	title = (unsigned char)node->getTag();
	bgCur = NULL;
	curItem = NULL;
	switch (title)
	{
	case 1:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongdelegate\\thuatuong.spr");
		g_StrLower(nSprName);
		curItem = m_btnElder;
		break;
	}
	case 2:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongdelegate\\nguyensoai.spr");
		g_StrLower(nSprName);
		curItem = m_btnCatain;
		break;
	}
	case 3:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongdelegate\\tienphong.spr");
		g_StrLower(nSprName);
		curItem = m_btnStudent;
		break;
	}
	default:
		break;
	}

	CCTexture2D* pCurItem2 = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCurItem2)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);

		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_old_normal = CCSprite::createWithTexture(bgCur);

		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_old_select = CCSprite::createWithTexture(bgCur);

		if (curItem)
		{
			curItem->setNormalImage(sprite_old_normal);
			curItem->setSelectedImage(sprite_old_select);
		}
	}
}
void KuiTongDelegateVN::confirmCallBackFunc(CCObject* pSender)
{
	switch (title)
	{
		//case 0:
		//	//pCampInfoLabel->setString(strClientInfo["tong62"].c_str());
		//	return;

	case 1:
		//Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInstate(curName, enumTONG_FIGURE_DIRECTOR);
		break;

	case 2:
		//Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInstate(curName, enumTONG_FIGURE_MANAGER);
		break;

	case 3:
		//Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInstate(curName, enumTONG_FIGURE_MEMBER);
		break;
	default:
		break;
	}

	buttonCallBackFunc(pSender);
}
void KuiTongDelegateVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}

void KuiTongDelegateVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}

bool KuiTongDelegateVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
