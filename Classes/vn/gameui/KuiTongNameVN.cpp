#include "gamecore/KCore.h"
#include "KuiTongNameVN.h"
#include "gamecore/CoreShell.h"

#include "vn/gameui/KuiWarnInfoVN.h"

#include <vn/gamecore/KCoreVN.h>
extern iCoreShell* g_pCoreShell;
#include <list>
#include "gamecore/KPlayer.h"
USING_NS_CC;

KuiTongNameVN::KuiTongNameVN()
{
	isOpen = false;
	ParentNode_Positon = NULL;
	__isCanMove = true;
	m_bScrolling = false;
	m_nCurPos = -1;
}

KuiTongNameVN::~KuiTongNameVN()
{
	isOpen = false;
}

//创建确定弹出框
KuiTongNameVN* KuiTongNameVN::create(BYTE ui, BYTE figure, char* curName, int curPos, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongNameVN* popLayer = KuiTongNameVN::create();

	if (curName)
		strcpy(popLayer->curName, curName);
	popLayer->figure = figure;
	popLayer->m_nCurPos = curPos;
	popLayer->addDialogData(ui);
	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTongNameVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	t_sprintf(nSprName, "\\ui\\tong\\tongchangetitle\\changetitlebox.spr");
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

void KuiTongNameVN::addDialogData(BYTE ui)
{
	typ = ui;
	if (typ > UI_TONG_RENAME_CUSTOM)
	{
		char nSprName[128] = { 0 };
		int m_nWidth, m_nHeight, nFrams;
		t_sprintf(nSprName, "\\ui\\tong\\tongchangetitle\\title_boy.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDoiTenNamTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		t_sprintf(nSprName, "\\ui\\tong\\tongchangetitle\\title_girl.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDoiTenNuTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pDoiTenNamTexture && pDoiTenNuTexture)
		{
			CCSprite* spriteBox = CCSprite::createWithTexture(typ == UI_TONG_RENAME_BOY ? pDoiTenNamTexture : pDoiTenNuTexture);
			spriteBox->setPosition(ccp(m_size.width / 2, m_size.height - 17));
			ParentNode_Positon->addChild(spriteBox, 1);
		}
	}

	Scale9Sprite* pBg = Scale9Sprite::create("ui/editbg.png");
	pNameEditBox = EditBox::create(CCSize(120, 20), pBg);
	if (pNameEditBox)
	{
		pNameEditBox->setPlaceHolder(translate(strCoreInfo["G_TEXT_INPUT_MSG"].c_str()).c_str());
		pNameEditBox->setFontName(_language_FontPath.c_str());
		pNameEditBox->setFontSize(12);	//fix by tuanln mac dinh 14 khung doi hieu (title) thanh vien bang
		pNameEditBox->setMaxLength(64);
		CCSize boxSize = pNameEditBox->getContentSize();
		pNameEditBox->setPositionX(pNameEditBox->getPositionX() + boxSize.width / 2 + 12);
		pNameEditBox->setPositionY(pNameEditBox->getPositionY() + boxSize.height / 2 + 46);
		ParentNode_Positon->addChild(pNameEditBox);
	}
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiTongNameVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;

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
			pSelectedTexture, this, menu_selector(KuiTongNameVN::buttonCallBackFunc));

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
			pSelectedTexture, this, menu_selector(KuiTongNameVN::confirmCallBackFunc));

		colseConfirm->setPosition(ccp(-32, 0));
	}

	CCMenu* menu = CCMenu::create(colseConfirm, colseCancel, NULL);
	menu->setPosition(ccp(m_size.width / 2, 17)); //菜单位置设置为弹出框左下
	ParentNode_Positon->addChild(menu);
}

void KuiTongNameVN::confirmCallBackFunc(CCObject* pSender)
{
	char nTempBuff[64];
	t_sprintf(nTempBuff, pNameEditBox->getText());

	int length = cc_utf8_strlen(nTempBuff);

	if(length < 6 || length > 12)
	{
		char str[256];
		t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_MIN"].c_str()).c_str());
		this->addChild(KuiWarnInfoVN::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	if (nTempBuff[0])
	{
		//fix by tuanln fix loi font title thanh vien bang 0917427342 lengoctuan.dl@gmail.com
		char newTitleTranTCVN3[NAME_LENGHT] = {0};
		t_sprintf(newTitleTranTCVN3, translateUTF8ToTCVN3(nTempBuff).c_str());
		//end fix
		/*
		* UI_TONG_RENAME_CUSTOM // doi ten chi dinh
		* UI_TONG_RENAME_GIRL // doi ten nu
		* UI_TONG_RENAME_BOY // doi ten nam
		*/
		switch (typ)
		{
		case UI_TONG_RENAME_CUSTOM:
			if (figure == enumTONG_FIGURE_MASTER)
				Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongMasterTitle(curName, newTitleTranTCVN3);
			else if (figure == enumTONG_FIGURE_DIRECTOR)
				Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongDirectorTitle(curName, newTitleTranTCVN3, m_nCurPos);
			else if (figure == enumTONG_FIGURE_MANAGER)
				Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongManagerTitle(curName, newTitleTranTCVN3, m_nCurPos);
			break;
		case UI_TONG_RENAME_GIRL:
			Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNormalTitle(newTitleTranTCVN3, UI_TONG_RENAME_GIRL);
			break;
		case UI_TONG_RENAME_BOY:
			Player[CLIENT_PLAYER_INDEX].m_cTong.SetTongNormalTitle(newTitleTranTCVN3, UI_TONG_RENAME_BOY);
			break;
		default:
			break;
		}
		buttonCallBackFunc(pSender);
	}
}
void KuiTongNameVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);

	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}

void KuiTongNameVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}

bool KuiTongNameVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
