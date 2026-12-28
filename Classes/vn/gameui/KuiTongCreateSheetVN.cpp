#include <gamecore/KCore.h>
#include <gamecore/CoreShell.h>
#include "KuiTongCreateSheetVN.h"

extern iCoreShell* g_pCoreShell;

KuiTongCreateSheetVN* KuiTongCreateSheetVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongCreateSheetVN* popLayer = KuiTongCreateSheetVN::create();

	popLayer->setScale(2);
	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}
bool KuiTongCreateSheetVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\UI\\tong\\tongcreate\\bg.spr");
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
	spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	return true;
}
void KuiTongCreateSheetVN::addDialogData()
{
	if (!g_pCoreShell) return;

	m_pMainLayer = Layer::create();
	ParentNode_Task->addChild(m_pMainLayer);

	pCampInfoLabel = LabelTTF::create(translate(strCoreInfo["TONG_CAMP_DESC"].c_str()).c_str(), _language_FontPath, 12);//Arial
	pCampInfoLabel->setAnchorPoint(ccp(0, 0));
	pCampInfoLabel->setPosition(ccp(20, m_size.height - 102));
	pCampInfoLabel->setColor(Color3B::YELLOW);
	ParentNode_Task->addChild(pCampInfoLabel);


	ui::Scale9Sprite* pBg;
	pBg = ui::Scale9Sprite::create("ui/editbg.png");
	//pBg->setColor(Color3B::GREEN);
	pNameEditBox = ui::EditBox::create(CCSize(80, 20), pBg); //fix by tuanln
	const ccColor3B nfcolor = { 255,255,255 };
	if (pNameEditBox)
	{
		pNameEditBox->setFontName(_language_FontPath.c_str());
		pNameEditBox->setPlaceHolder(translate(strCoreInfo["TONG_PLACE_HOLDER"].c_str()).c_str()); //fix by tuanln
		//pNameEditBox->setFontColor(Color3B::YELLOW);
		pNameEditBox->setFontSize(12);
		pNameEditBox->setMaxLength(64);
		pNameEditBox->setPosition(ccp(130, m_size.height - 40));
		pNameEditBox->setInputMode(ui::EditBox::InputMode::ANY);
		pNameEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		m_pMainLayer->addChild(pNameEditBox);
	}
}
void KuiTongCreateSheetVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	// item chinh phai
	CCMenuItemSprite* itemChinhPhai = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\common\\bt_cam1.spr");
	g_StrLower(nSprName);

	CCTexture2D* pChinhPhai = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pChinhPhai)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		itemChinhPhai = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiTongCreateSheetVN::btnCallBackFunc));

		itemChinhPhai->setTag(3);
	}

	// item ta phai
	CCMenuItemSprite* itemTaPhai = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\common\\bt_cam2.spr");
	g_StrLower(nSprName);

	CCTexture2D* pTaPhai = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTaPhai)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		itemTaPhai = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiTongCreateSheetVN::btnCallBackFunc));

		itemTaPhai->setTag(4);
	}

	// item trung lap
	CCMenuItemSprite* itemTrungLap = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\common\\bt_cam3.spr");
	g_StrLower(nSprName);

	CCTexture2D* pTrungLap = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTrungLap)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		itemTrungLap = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiTongCreateSheetVN::btnCallBackFunc));

		itemTrungLap->setTag(5);
	}

	Vector<MenuItem*> items;
	items.pushBack(itemChinhPhai);
	items.pushBack(itemTrungLap);
	items.pushBack(itemTaPhai);
	CCMenu* menuItems = CCMenu::createWithArray(items);
	menuItems->alignItemsHorizontallyWithPadding(1);
	menuItems->setPosition(0, 0);

	CCSize totalMenuItemSize = CCSize(itemChinhPhai->getContentSize().width + itemTrungLap->getContentSize().width + itemTaPhai->getContentSize().width,
		itemChinhPhai->getContentSize().height);
	menuItems->setPosition(menuItems->getPositionX() + totalMenuItemSize.width / 2 + 83, menuItems->getPositionY() + totalMenuItemSize.height / 2 + 67);
	ParentNode_Task->addChild(menuItems);

	CCMenuItemSprite* btnXacNhan = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\common\\btn_confirm.spr");
	g_StrLower(nSprName);

	CCTexture2D* pXacNhan = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pXacNhan)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		btnXacNhan = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiTongCreateSheetVN::btnCallBackFunc));

		btnXacNhan->setTag(1);
	}

	CCMenuItemSprite* btnHuyBo = NULL;
	t_sprintf(nSprName, "\\UI\\tong\\common\\btn_cancel.spr");
	g_StrLower(nSprName);

	CCTexture2D* pHuy = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pHuy)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		btnHuyBo = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiTongCreateSheetVN::btnCallBackFunc));

		btnHuyBo->setTag(2);
	}

	Vector<MenuItem*> btnItems;
	btnItems.pushBack(btnXacNhan);
	btnItems.pushBack(btnHuyBo);

	CCMenu* menuButtons = CCMenu::createWithArray(btnItems);
	menuButtons->alignItemsHorizontallyWithPadding(0);
	menuButtons->setPosition(0, 0);
	// menusize = size of box's items
	CCSize totalMenuButtonSize = CCSize(btnHuyBo->getContentSize().width * 2, btnHuyBo->getContentSize().height);
	menuButtons->setPosition(menuButtons->getPositionX() + totalMenuButtonSize.width / 2 + 4, menuButtons->getPositionY() + totalMenuButtonSize.height / 2 + 4);
	ParentNode_Task->addChild(menuButtons);

}
void KuiTongCreateSheetVN::btnCallBackFunc(CCObject* pSender)
{
	if (!g_pCoreShell || !g_GameWorld) return;

	char str[128] = { 0 };

	CCNode* node = NULL;
	if (pSender)
	{
		node = dynamic_cast<CCNode*>(pSender);
		switch (node->getTag())
		{
		case 1://确认 
		{
			char Buff[64], nTempBuff[64];
			ZeroMemory(Buff, sizeof(Buff));
			ZeroMemory(nTempBuff, sizeof(nTempBuff));
			t_sprintf(nTempBuff, "%s", pNameEditBox->getText());

			int leng = cc_utf8_strlen(nTempBuff);
			if (leng < 8 || leng > 16)
			{
				t_sprintf(str, "%s", translate(strCoreInfo["TONG_INVALID_NAME"].c_str()).c_str());
				ccMessageBox_new(str, "Warning");
				break;
			}

			//t_sprintf(Buff, "%s", U2G(nTempBuff).c_str());
			t_sprintf(Buff, "%s", U2V(nTempBuff).c_str()); //fix by tuanln ten bang hoi sai chuyen thanh tcvn3
			//int  leng = strlen(Buff); //dong lai khong xai
			if (Buff[0] && g_pCoreShell)
			{
				if (__nSelCamp != -1) {
					if (g_pCoreShell->TongOperation(GTOI_TONG_CREATE, 0, (int)__nSelCamp, 0, Buff))
						buttonCallBackFunc(NULL);
				}
				else
					pCampInfoLabel->setString(translate(strCoreInfo["TONG_INVALID_CAMP"].c_str()).c_str());
			}
			else
				pCampInfoLabel->setString(translate(strCoreInfo["TONG_ERROR_EMPTY_NAME"].c_str()).c_str());
		}
		break;
		case 2://取消
			buttonCallBackFunc(NULL);
			break;
		case 3:
			if (pCampInfoLabel)
				pCampInfoLabel->setString(translate(strCoreInfo["TONG_CAMP_JUSTICE"].c_str()).c_str());

			__nSelCamp = camp_justice;
			break;
		case 4:
			if (pCampInfoLabel)
				pCampInfoLabel->setString(translate(strCoreInfo["TONG_CAMP_EVIL"].c_str()).c_str());
			__nSelCamp = camp_evil;
			break;
		case 5:
			if (pCampInfoLabel)
				pCampInfoLabel->setString(translate(strCoreInfo["TONG_CAMP_NEUTRAL"].c_str()).c_str());

			__nSelCamp = camp_balance;
			break;
		default:
			break;
		}
	}
}