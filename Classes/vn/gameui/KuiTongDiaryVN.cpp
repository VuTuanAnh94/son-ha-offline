#include "gamecore/KCore.h"
#include "KuiTongDiaryVN.h"
#include "engine/KStrBase.h"

#include "gamecore/KPlayer.h"
USING_NS_CC;

KuiTongDiaryVN::KuiTongDiaryVN()
{
	isOpen = false;
	ParentNode_Diary = NULL;
}

KuiTongDiaryVN::~KuiTongDiaryVN()
{
	isOpen = false;
}

//创建确定弹出框
KuiTongDiaryVN* KuiTongDiaryVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongDiaryVN* popLayer = KuiTongDiaryVN::create();

	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTongDiaryVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	t_sprintf(nSprName, "\\ui\\tong\\tongdiary\\diarybox.spr");
	g_StrLower(nSprName);
	CCTexture2D* pDoiTenTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pDoiTenTexture)
	{
		CCSprite* spriteBox = CCSprite::createWithTexture(pDoiTenTexture);
		ParentNode_Diary = spriteBox;
		spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
		this->addChild(spriteBox);

		CCSize contentSize = spriteBox->getContentSize();
		m_size = contentSize;
		m_origin = spriteBox->getPosition();
	}


	this->setTouchEnabled(true);

	return true;
}

void KuiTongDiaryVN::addDialogData()
{
	Scale9Sprite* pBg = Scale9Sprite::create("ui/editbg.png");
	//pBg->setColor(ccGREEN);
	pDiaryEditBox = EditBox::create(CCSize(293, 88), pBg);
	if (pDiaryEditBox)
	{
		pDiaryEditBox->setPlaceHolder("");
		pDiaryEditBox->setFontName(_language_FontPath.c_str());
		pDiaryEditBox->setFontSize(14);
		pDiaryEditBox->setMaxLength(128);
		pDiaryEditBox->setAnchorPoint(ccp(0,0));
		pDiaryEditBox->setPosition(ccp(5, 23));
		ParentNode_Diary->addChild(pDiaryEditBox);
	}
}

void KuiTongDiaryVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	t_sprintf(nSprName, "\\UI\\tong\\tongdiary\\btn_close.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_colse_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_colse_select = CCSprite::createWithTexture(bgCur);

	CCMenuItemSprite* colseCancel = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(KuiTongDiaryVN::buttonCallBackFunc));
	colseCancel->setPosition(ccp(70, 0));

	t_sprintf(nSprName, "\\UI\\tong\\tongdiary\\btn_save.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_confirm_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_confirm_select = CCSprite::createWithTexture(bgCur);

	CCMenuItemSprite* colseConfirm = CCMenuItemSprite::create(sprite_confirm_normal, sprite_confirm_select, this, menu_selector(KuiTongDiaryVN::confirmCallBackFunc));
	colseConfirm->setPosition(ccp(-70, 0));

	CCMenu* menu = CCMenu::create(colseConfirm, colseCancel, NULL);
	menu->setPosition(ccp(m_size.width / 2, 12));
	ParentNode_Diary->addChild(menu);
}

void KuiTongDiaryVN::confirmCallBackFunc(CCObject* pSender)
{

	char nMessage[1024];
	t_sprintf(nMessage, pDiaryEditBox->getText());

	int len = cc_utf8_strlen(nMessage);
	if (len < 1 || len>128)
	{
		//CCMessageBox(strClientInfo["NameIsLength"].c_str(),strCoreInfo[MESSAGE_SYSTEM_TONGZHI_HEAD].c_str());
		//WarningMessage(strCoreInfo["AnnounceLength"].c_str());
		return;
	}

	std::string strcheck = "check";
	strcheck += nMessage;
	for (int i = 0; i < strcheck.length(); i++)
	{
		//	if(isdigit(strcheck[i]))
		//		count++;
		bool checkLetterUTF8 = true;
		unsigned int c;
		c = (unsigned char)strcheck[i];
		if (
			//c>=0   &&
			c <= 127) i += 0;
		else if ((c & 0xE0) == 0xC0) i += 1;
		else if ((c & 0xF0) == 0xE0) i += 2;
		else if ((c & 0xF8) == 0xF0) i += 3;
		//else if (($c & 0xFC) == 0xF8) i+=4; // 111110bb //byte 5, unnecessary in 4 byte UTF-8
		//else if (($c & 0xFE) == 0xFC) i+=5; // 1111110b //byte 6, unnecessary in 4 byte UTF-8
		else checkLetterUTF8 = false;//invalid utf8
		if (!checkLetterUTF8)// || ispunct(strcheck[i])
		{
			//WarningMessage(strClientInfo["AnnounceError1"].c_str());
			return;
		}
	}

	if (!Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyChangeAnnounce(nMessage))
	{
		//WarningMessage(strClientInfo["AnnounceError2"].c_str());
	}
	buttonCallBackFunc(NULL);
}
void KuiTongDiaryVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParentAndCleanup(true);
}

void KuiTongDiaryVN::closePopLayer(CCObject* pSender)
{
	this->removeFromParentAndCleanup(true);
}
bool KuiTongDiaryVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
