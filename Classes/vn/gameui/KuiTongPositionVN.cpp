#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "KuiTongPositionVN.h"
#include "engine/KStrBase.h"

#include <list>
#include "gamecore/KPlayer.h"
USING_NS_CC;

KuiTongPositionVN::KuiTongPositionVN()
{
	isOpen = false;
	m_nCurPos = -1;
	m_nCurFigure = -1;
	ParentNode_Positon = NULL;
	m_btnStudent = NULL;
	m_btnCatain = NULL;
	m_btnElder = NULL;

	m_nCurDirectorNum = -1;
	m_nCurManagerNum = -1;
	m_nCurMemberNum = -1;
}

KuiTongPositionVN::~KuiTongPositionVN()
{
	isOpen = false;
}

KuiTongPositionVN* KuiTongPositionVN::create(char* memName, int figure, int pos, KClientTongInfo tonginfo, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongPositionVN* popLayer = KuiTongPositionVN::create();
	popLayer->addDialogData(memName, figure, pos, tonginfo);

	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//��ʼ��
bool KuiTongPositionVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	t_sprintf(nSprName, "\\ui\\tong\\tongposition\\chucvu.spr");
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



	title = 0;

	return true;
}

void KuiTongPositionVN::addDialogData(char* memName, int figure, int pos, KClientTongInfo tonginfo)
{
	strcpy(curName, memName);
	if (figure == enumTONG_FIGURE_MEMBER)
		title = 3;
	else if (figure == enumTONG_FIGURE_MANAGER)
		title = 2;
	else if (figure == enumTONG_FIGURE_DIRECTOR)
		title = 1;

	m_nCurFigure = figure;
	m_nCurPos = pos;

	m_nCurDirectorNum = tonginfo.nDirectorCount;
	m_nCurManagerNum = tonginfo.nManagerCount;
	m_nCurMemberNum = tonginfo.nMemberCount;

	char title[128];
	t_sprintf (title,"%s", translate(U2V(memName).c_str()).c_str());

	LabelTTF* lbOnOffline = LabelTTF::create(title, _language_FontPath, 12);
	lbOnOffline->setColor(Color3B::GREEN);
	lbOnOffline->setAnchorPoint(ccp(0, 0));
	lbOnOffline->setPosition(ccp(80, 89));
	ParentNode_Positon->addChild(lbOnOffline);
}

void KuiTongPositionVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	CCMenuItemSprite* colseCancel = NULL;
	t_sprintf(nSprName,"%s", "\\UI\\common\\btn_cancel_2.spr");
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
			pSelectedTexture, this, menu_selector(KuiTongPositionVN::buttonCallBackFunc));

		colseCancel->setPosition(ccp(60, -60));
	}

	CCMenuItemSprite* colseConfirm = NULL;
	t_sprintf(nSprName,"%s", "\\UI\\common\\btn_confirm_2.spr");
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
			pSelectedTexture, this, menu_selector(KuiTongPositionVN::confirmCallBackFunc));

		colseConfirm->setPosition(ccp(-60, -60));
	}

	t_sprintf(nSprName,"%s", "\\ui\\tong\\tongposition\\captain.spr");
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
				NULL, this, menu_selector(KuiTongPositionVN::btnCallBackFunc));
		}
		else
		{
			m_btnCatain = CCMenuItemImage::createWithTexture(
				pSelectedTexture,
				pNormalTexture,
				NULL, this, menu_selector(KuiTongPositionVN::btnCallBackFunc));
		}

		m_btnCatain->setAnchorPoint(ccp(0, 0));
		m_btnCatain->setPosition(ccp(71 - 105 + 1, -29));
		m_btnCatain->setTag(2);
	}

	t_sprintf(nSprName,"%s", "\\ui\\tong\\tongposition\\student.spr");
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
				NULL, this, menu_selector(KuiTongPositionVN::btnCallBackFunc));
		}
		else
		{
			m_btnStudent = CCMenuItemImage::createWithTexture(
				pSelectedTexture,
				pNormalTexture,
				NULL, this, menu_selector(KuiTongPositionVN::btnCallBackFunc));
		}

		m_btnStudent->setAnchorPoint(ccp(0, 0));
		m_btnStudent->setPosition(ccp(71 * 2 - 105 + 2, -29));
		m_btnStudent->setTag(3);
	}

	CCMenu* menu = CCMenu::create(m_btnCatain, m_btnStudent, colseConfirm, colseCancel, NULL);
	menu->setPosition(ccp(m_size.width / 2, m_size.height / 2));
	ParentNode_Positon->addChild(menu);


	if (Player[CLIENT_PLAYER_INDEX].m_cTong.GetFigure() == enumTONG_FIGURE_MASTER)
	{
		t_sprintf(nSprName,"%s", "\\ui\\tong\\tongposition\\elder.spr");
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
					NULL, this, menu_selector(KuiTongPositionVN::btnCallBackFunc));
			}
			else
			{
				m_btnElder = CCMenuItemImage::createWithTexture(
					pSelectedTexture,
					pNormalTexture,
					NULL, this, menu_selector(KuiTongPositionVN::btnCallBackFunc));
			}

			m_btnElder->setAnchorPoint(ccp(0, 0));
			m_btnElder->setPosition(ccp(-105, -29));
			m_btnElder->setTag(1);
			menu->addChild(m_btnElder);
		}
	}
}

void KuiTongPositionVN::btnCallBackFunc(CCObject* pSender)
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
		t_sprintf(nSprName,"%s", "\\ui\\tong\\tongposition\\elder.spr");
		g_StrLower(nSprName);
		curItem = m_btnElder;
		break;
	}
	case 2:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongposition\\captain.spr");
		g_StrLower(nSprName);
		curItem = m_btnCatain;
		break;
	}
	case 3:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongposition\\student.spr");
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
		t_sprintf(nSprName,"%s", "\\ui\\tong\\tongposition\\elder.spr");
		g_StrLower(nSprName);
		curItem = m_btnElder;
		break;
	}
	case 2:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongposition\\captain.spr");
		g_StrLower(nSprName);
		curItem = m_btnCatain;
		break;
	}
	case 3:
	{
		t_sprintf(nSprName, "%s","\\ui\\tong\\tongposition\\student.spr");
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
			curItem->setNormalImage(sprite_old_select);
			curItem->setSelectedImage(sprite_old_normal);
		}
	}
}
void KuiTongPositionVN::confirmCallBackFunc(CCObject* pSender)
{
	/*
	*title
	* = 1 -> enumTONG_FIGURE_DIRECTOR
	* = 2 -> enumTONG_FIGURE_MANAGER
	* = 3 -> enumTONG_FIGURE_MEMBER
	*/
	switch (title)
	{
	case 1:
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInstate(m_nCurFigure, m_nCurPos, enumTONG_FIGURE_DIRECTOR, m_nCurDirectorNum, curName);
		break;

	case 2:
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInstate(m_nCurFigure, m_nCurPos, enumTONG_FIGURE_MANAGER, m_nCurManagerNum, curName);
		break;

	case 3:
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInstate(m_nCurFigure, m_nCurPos, enumTONG_FIGURE_MEMBER, m_nCurMemberNum, curName);
		break;
	default:
		break;
	}

	buttonCallBackFunc(pSender);
}
void KuiTongPositionVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);

	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}
void KuiTongPositionVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}
bool KuiTongPositionVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
