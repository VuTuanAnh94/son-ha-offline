#include "KuiTongChangeCamVN.h"
#include "gamecore/KCore.h"
#include "engine/KStrBase.h"

#include "gamecore/KPlayer.h"
USING_NS_CC;

KuiTongChangeCamVN::KuiTongChangeCamVN()
{
	isOpen = false;
	__nSelCamp = 0;
}

KuiTongChangeCamVN::~KuiTongChangeCamVN()
{
	isOpen = false;
}

KuiTongChangeCamVN* KuiTongChangeCamVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongChangeCamVN* popLayer = KuiTongChangeCamVN::create();

	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}

bool KuiTongChangeCamVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\changecambox.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Task = spriteBox;
	spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
	this->setTouchEnabled(true);
	return true;
}
void KuiTongChangeCamVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	// item chinh phai
	itemChinhPhai = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_justice.spr");
	g_StrLower(nSprName);

	CCTexture2D* pCp = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCp)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemChinhPhai = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongChangeCamVN::btnCallBackFunc));
		itemChinhPhai->setTag(1);
	}

	// item ta phai
	itemTaPhai = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_evil.spr");
	g_StrLower(nSprName);

	CCTexture2D* pTp = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTp)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemTaPhai = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongChangeCamVN::btnCallBackFunc));
		itemTaPhai->setTag(2);
	}

	// item trung lap
	itemTrungLap = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_balance.spr");
	g_StrLower(nSprName);

	CCTexture2D* pTl = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTl)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemTrungLap = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongChangeCamVN::btnCallBackFunc));
		itemTrungLap->setTag(3);
	}

	Vector<MenuItem*> items;
	items.pushBack(itemChinhPhai);
	items.pushBack(itemTrungLap);
	items.pushBack(itemTaPhai);

	CCMenu* menuItems = CCMenu::createWithArray(items);
	menuItems->alignItemsHorizontallyWithPadding(7);
	// menusize = size of box's items
	CCSize totalMenuItemSize = CCSize(itemChinhPhai->getContentSize().width + itemTrungLap->getContentSize().width + itemTaPhai->getContentSize().width,
		itemChinhPhai->getContentSize().height);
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
			pSelectedTexture, this, menu_selector(KuiTongChangeCamVN::btnConfirmCallBackFunc));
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
			pSelectedTexture, this, menu_selector(KuiTongChangeCamVN::buttonCallBackFunc));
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

	if (Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag)
	{
		__nSelCamp = Player[CLIENT_PLAYER_INDEX].m_cTong.GetCamp();
		switch (__nSelCamp)
		{
		case camp_justice:
			btnCallBackFunc(itemChinhPhai);
			break;

		case camp_evil:
			btnCallBackFunc(itemTaPhai);
			break;

		case camp_balance:
			btnCallBackFunc(itemTrungLap);
			break;
		default:
			__nSelCamp = 1;
			btnCallBackFunc(itemChinhPhai);
			break;
		}
	}
}

void KuiTongChangeCamVN::btnConfirmCallBackFunc(CCObject* pSender)
{
	if (!pSender)
		return;

	Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongCamp(__nSelCamp);
	buttonCallBackFunc(NULL);
}
void KuiTongChangeCamVN::btnCallBackFunc(CCObject* pSender)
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
		case 1:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_justice.spr");
			g_StrLower(nSprName);
			curItem = itemChinhPhai;
			break;
		}
		case 2:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_evil.spr");
			g_StrLower(nSprName);
			curItem = itemTaPhai;
			break;
		}
		case 3:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_balance.spr");
			g_StrLower(nSprName);
			curItem = itemTrungLap;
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
		case 1:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_justice.spr");
			g_StrLower(nSprName);
			curItem = itemChinhPhai;
			break;
		}
		case 2:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_evil.spr");
			g_StrLower(nSprName);
			curItem = itemTaPhai;
			break;
		}
		case 3:
		{
			t_sprintf(nSprName, "\\UI\\tong\\tongchangecam\\cam_balance.spr");
			g_StrLower(nSprName);
			curItem = itemTrungLap;
			break;
		}
		default:
			break;
			/*case 1:
				__nSelCamp = camp_justice;
				break;
			case 2:
				__nSelCamp = camp_evil;
				break;
			case 3:
				__nSelCamp = camp_balance;
				break;*/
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
void KuiTongChangeCamVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}

void KuiTongChangeCamVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}

bool KuiTongChangeCamVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
