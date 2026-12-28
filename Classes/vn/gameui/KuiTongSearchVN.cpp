#include "KuiTongSearchVN.h"
#include "gamecore/KCore.h"
#include "engine/KStrBase.h"

#include "gamecore/KPlayer.h"
USING_NS_CC;

KuiTongSearchVN::KuiTongSearchVN()
{
	isOpen = false;
	__nSelCamp = 0;
}

KuiTongSearchVN::~KuiTongSearchVN()
{
	isOpen = false;
}

KuiTongSearchVN* KuiTongSearchVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongSearchVN* popLayer = KuiTongSearchVN::create();

	//popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}

bool KuiTongSearchVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\searchbox.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (bgCur)
	{
		CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
		ParentNode_Task = spriteBox;
		spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
		this->addChild(spriteBox);

		CCSize contentSize = spriteBox->getContentSize();
		m_size = contentSize;
		m_origin = spriteBox->getPosition();
	}
	this->setTouchEnabled(true);

	return true;
}
void KuiTongSearchVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;



	// item truy tim chuc vu
	itemPosition = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\position.spr");
	g_StrLower(nSprName);

	CCTexture2D* pPosition = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPosition)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemPosition = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongSearchVN::btnCallBackFunc));

		itemPosition->setTag(0);
	}

	// item diem cong hien
	itemPoint = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\point.spr");
	g_StrLower(nSprName);

	CCTexture2D* pPoint = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPoint)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemPoint = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongSearchVN::btnCallBackFunc));

		itemPoint->setTag(1);
	}

	// item truy tim cap
	itemLevel = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\level.spr");
	g_StrLower(nSprName);

	CCTexture2D* pLevel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pLevel)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemLevel = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongSearchVN::btnCallBackFunc));

		itemLevel->setTag(2);
	}

	Vector<MenuItem*> items;
	items.pushBack(itemPosition);
	items.pushBack(itemPoint);
	items.pushBack(itemLevel);

	CCMenu* menuItems = CCMenu::createWithArray(items);
	menuItems->alignItemsHorizontallyWithPadding(7);

	CCSize totalMenuItemSize = CCSize(itemLevel->getContentSize().width + itemPosition->getContentSize().width + itemPoint->getContentSize().width,
		itemPosition->getContentSize().height);
	menuItems->setPosition(m_size.width / 2, 77);

	ParentNode_Task->addChild(menuItems);

	CCMenuItemSprite* btnXacNhan = NULL;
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
		btnXacNhan = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongSearchVN::btnConfirmCallBackFunc));
	}

	CCMenuItemSprite* btnHuyBo = NULL;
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
		btnHuyBo = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongSearchVN::buttonCallBackFunc));
	}

	Vector<MenuItem*> btnItems;
	btnItems.pushBack(btnXacNhan);
	btnItems.pushBack(btnHuyBo);

	CCMenu* menuButtons = CCMenu::createWithArray(btnItems);
	menuButtons->alignItemsHorizontallyWithPadding(50);
	menuButtons->setPosition(0, 0);
	CCSize totalMenuButtonSize = CCSize(btnHuyBo->getContentSize().width * 2, btnHuyBo->getContentSize().height);
	menuButtons->setPosition(m_size.width / 2 + 4, 15);
	ParentNode_Task->addChild(menuButtons);

	btnCallBackFunc(itemLevel);
}

void KuiTongSearchVN::btnConfirmCallBackFunc(CCObject* pSender)
{
	if (!pSender)
		return;

	/*Goi lenh search theo _Selcamp
	* 0 = vi tri
	* 1 = diem cong hien
	* 2 = Cap do
	*/
	switch (__nSelCamp)
	{
	case 0:
	{
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_TONG_HEAD, 0, 0, 0);
	}
	break;
	case 1:
	{
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_SEARCH, g_FileName2Id(Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName), 0, defTONG_ONE_PAGE_MAX_NUM, enumTONG_SEARCH_POINT);
	}
	break;
	case 2:
	{
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_SEARCH, g_FileName2Id(Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName), 0, defTONG_ONE_PAGE_MAX_NUM, enumTONG_SEARCH_LEVEL);
	}
	break;
	default:
		break;
	}
	buttonCallBackFunc(NULL);

}
void KuiTongSearchVN::btnCallBackFunc(CCObject* pSender)
{
	char nSprName[64] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	SPRFRAMSINFO nSprInfo;
	CCTexture2D* bgCur = NULL;
	CCMenuItemSprite* curItem = NULL;

	if (pSender)
	{
		switch (__nSelCamp)
		{
		case 0:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\position.spr");
			g_StrLower(nSprName);
			curItem = itemPosition;
			break;
		}
		case 1:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\point.spr");
			g_StrLower(nSprName);
			curItem = itemPoint;
			break;
		}
		case 2:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\level.spr");
			g_StrLower(nSprName);
			curItem = itemLevel;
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

		CCNode* node = NULL;
		node = dynamic_cast<CCNode*>(pSender);
		__nSelCamp = node->getTag();
		curItem = NULL;
		bgCur = NULL;
		switch (node->getTag())
		{
		case 0:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\position.spr");
			g_StrLower(nSprName);
			curItem = itemPosition;
			break;
		}
		case 1:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\point.spr");
			g_StrLower(nSprName);
			curItem = itemPoint;
			break;
		}
		case 2:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongsearch\\level.spr");
			g_StrLower(nSprName);
			curItem = itemLevel;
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
}

void KuiTongSearchVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);

	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}
void KuiTongSearchVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}

bool KuiTongSearchVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
