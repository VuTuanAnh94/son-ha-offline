#include "KuiTongListVN.h"
#include "engine/KbugInfo.h"
#include <gamecore/KPlayer.h>
extern iCoreShell* g_pCoreShell;

#include <list>

USING_NS_CC;

KuiTongListVN* g_TongList;

KuiTongListVN::KuiTongListVN()
{
	isOpen = false;
	curPage = 1;
	curTongNum = 0;
}

KuiTongListVN::~KuiTongListVN()
{
	isOpen = false;
}

KuiTongListVN* KuiTongListVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongListVN* popLayer = KuiTongListVN::create();
	popLayer->addDialogData();

	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiTongListVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\UI\\tong\\tonglist\\Bg.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Task = spriteBox;
	spriteBox->setPosition(ccp((winSize.width / 2 - 440), (winSize.height / 2)));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	pMainMenu = CCMenu::create(NULL);
	pMainMenu->setPosition(0, 0);
	ParentNode_Task->addChild(pMainMenu);

	g_TongList = this;

	return true;
}

void KuiTongListVN::addDialogData()
{
	if (!g_pCoreShell)
		return;

	// get tong list data
	// request to server get data
	//Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_LIST, 0, (defTONG_ONE_PAGE_TONG_NAME_MAX_NUM - 10) *(curPage - 1), (defTONG_ONE_PAGE_TONG_NAME_MAX_NUM - 10));// request to server
	Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_LIST, 0, (defTONG_ONE_PAGE_TONG_NAME_MAX_NUM - 10) *(curPage - 1), defTONG_ONE_PAGE_MAX_NUM);// request to server
	CCLOG("KuiTongListVN::addDialogData: nParam: %d-%d ",(defTONG_ONE_PAGE_TONG_NAME_MAX_NUM - 10) *(curPage - 1), (defTONG_ONE_PAGE_TONG_NAME_MAX_NUM - 10)); 
}
 
void KuiTongListVN::UpdateMemberList(int startNo, int curNum, KTongMemberItem* sInfo)
{
	// list Guild get from server

	pMainMenu->removeAllChildrenWithCleanup(true);
	curTongNum = curNum;
	CCSize btnSize = CCSize(142, 46);
	for (int i = 0; i < curNum; i++)
	{
		LabelTTF* guildName = LabelTTF::create(translate(sInfo[i].Name).c_str(), _language_FontPath, 14, btnSize, kCCTextAlignmentCenter);
		guildName->setColor(Color3B::GREEN);

		CCMenuItemLabel* guildBtn = CCMenuItemLabel::create(guildName, this, menu_selector(KuiTongListVN::btnCallBackFunc));
		guildBtn->setAnchorPoint(ccp(0, 0));
		guildBtn->setPosition(ccp(1, 480 - i * 47));
		guildBtn->setTag(3 + i);
		guildBtn->setTagbyKey(sInfo[i].Name);
		pMainMenu->addChild(guildBtn);
	}
}

void KuiTongListVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	CCMenuItemSprite* itemBtnDong = NULL;
	t_sprintf(nSprName, "\\UI\\common\\btn_close_4_1.spr");
	g_StrLower(nSprName);

	CCTexture2D* pDong = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pDong)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemBtnDong = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongListVN::btnCallBackFunc));
		itemBtnDong->setTag(0);
	}

	// button truoc
	CCMenuItemSprite* itemBtnTruoc = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tonglist\\btn_truoc.spr");
	g_StrLower(nSprName);

	CCTexture2D* pTruoc = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTruoc)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemBtnTruoc = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongListVN::btnCallBackFunc));
		itemBtnTruoc->setTag(1);
	}

	//// button sau
	CCMenuItemSprite* itemBtnSau = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\tonglist\\btn_sau.spr");
	g_StrLower(nSprName);

	CCTexture2D* pSau = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pSau)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemBtnSau = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongListVN::btnCallBackFunc));
		itemBtnSau->setTag(2);
	}

	itemBtnDong->setPosition(m_size.width / 2, itemBtnDong->getContentSize().height / 2 + 2);

	itemBtnTruoc->setPosition(itemBtnTruoc->getContentSize().width / 2 + 1, itemBtnTruoc->getContentSize().height / 2 + 38);

	itemBtnSau->setPosition(itemBtnSau->getContentSize().width / 2 + 71, itemBtnSau->getContentSize().height / 2 + 38);

	CCMenu* menu = CCMenu::create(itemBtnTruoc, itemBtnSau, itemBtnDong, NULL);
	menu->setPosition(0, 0);
	ParentNode_Task->addChild(menu);
}

void KuiTongListVN::btnCallBackFunc(CCObject* pSender)
{
	if (!pSender)
		return;

	if (pSender)
	{
		CCNode* node = dynamic_cast<CCNode*>(pSender);
		switch (node->getTag())
		{
		case 0:
			buttonCallBackFunc(NULL);
			break;

		case 1://truoc
		{
			if (curPage == 1)
				break;
			curPage--;
			//Giam so trang
			Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_LIST, 0, defTONG_ONE_PAGE_TONG_NAME_MAX_NUM * (curPage - 1), defTONG_ONE_PAGE_TONG_NAME_MAX_NUM);
			break;
		}
		case 2://sau
		{
			if (curTongNum < defTONG_ONE_PAGE_TONG_NAME_MAX_NUM)
				break;
			curPage++;
			//Tang so trang
			Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_LIST, 0, defTONG_ONE_PAGE_TONG_NAME_MAX_NUM * (curPage - 1), defTONG_ONE_PAGE_TONG_NAME_MAX_NUM);
			break;
		}
		default:
		{
			char tongName[64];
			t_sprintf(tongName, node->GetTagbyKey().c_str());

			// yeu cau server xem thong tin Bang hoi da chon.
			Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_TONG_HEAD, g_FileName2Id(tongName), 0, 0);
			break;
		}
		}
	}
}
void KuiTongListVN::buttonCallBackFunc(CCObject* pSender)
{
    CCNode* node = NULL;
    if (pSender)
        node = dynamic_cast<CCNode*>(pSender);

    if (m_callfun && m_callbackListener)
    {
        (m_callbackListener->*m_callfun)(node);
    }
    else
    {
        CCLOG("WARNING: Callback function or listener is NULL!");
    }

    this->removeFromParentAndCleanup(true);
    g_TongList = NULL;
}

bool KuiTongListVN::onTouchBegan(CCTouch* touch, CCEvent* pevent)
{
	return true;
}