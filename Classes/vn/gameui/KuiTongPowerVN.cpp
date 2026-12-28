#include "KuiTongPowerVN.h"
#include "engine/KStrBase.h"
#include "gamecore/KCore.h"
#include "gamecore/KPlayer.h"

#include "vn/gamecore/KCoreVN.h"
USING_NS_CC;

KuiTongPowerVN::KuiTongPowerVN()
{
	isOpen = false;
	m_isCanSendRequest = false;
	curPos = -1;
	memset(m_memberPower, 0, sizeof(m_memberPower));
	t_sprintf(curName, "");
}
KuiTongPowerVN::~KuiTongPowerVN()
{
	isOpen = false;
}

KuiTongPowerVN* KuiTongPowerVN::create(char* memberName,int pos, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiTongPowerVN* popLayer = KuiTongPowerVN::create();
	popLayer->curPos = pos;
	t_sprintf(popLayer->curName, memberName);
	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);

	popLayer->isOpen = true;
	return popLayer;
}

bool KuiTongPowerVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\tong\\tongpower\\powerbox.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Power = spriteBox;
	spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
	this->addChild(spriteBox);
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiTongPowerVN::addDialogData()
{
	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;

	t_sprintf(nSprName, "\\ui\\common\\switch.spr");
	g_StrLower(nSprName);
	CCTexture2D* pSwitchTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	CCTexture2D* pMaskTexture = NULL;
	CCTexture2D* pOnTexture = NULL;
	CCTexture2D* pOffTexture = NULL;
	CCTexture2D* pThumbTexture = NULL;
	if (pSwitchTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pMaskTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pOnTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		pOffTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 3);
		pThumbTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
	}


	switchControl_Diary = ControlSwitch::create(
		CCSprite::createWithTexture(pMaskTexture),
		CCSprite::createWithTexture(pOnTexture),
		CCSprite::createWithTexture(pOffTexture),
		CCSprite::createWithTexture(pThumbTexture),
		NULL,
		NULL
	);

	switchControl_Diary->setTag(enumTONG_ROLE_NOTE);
	switchControl_Diary->setPosition(ccp(45, 160));
	ParentNode_Power->addChild(switchControl_Diary, 6);
	switchControl_Diary->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiTongPowerVN::valueChanged), Control::EventType::VALUE_CHANGED);
	switchControl_Diary->setOn(false);

	LabelTTF* pDiarylbl = LabelTTF::create(translate(strCoreInfo["Guild_Diary"].c_str()).c_str(), _language_FontPath, 13);//Arial
	pDiarylbl->setAnchorPoint(ccp(0, 0));
	pDiarylbl->setPosition(ccp(switchControl_Diary->getPosition().x + switchControl_Diary->getContentSize().width, switchControl_Diary->getPosition().y - 8));
	ParentNode_Power->addChild(pDiarylbl);

	switchControl_Kick = ControlSwitch::create(
		CCSprite::createWithTexture(pMaskTexture),
		CCSprite::createWithTexture(pOnTexture),
		CCSprite::createWithTexture(pOffTexture),
		CCSprite::createWithTexture(pThumbTexture),
		NULL,
		NULL
	);

	switchControl_Kick->setTag(enumTONG_ROLE_KICK);
	switchControl_Kick->setPosition(ccp(45 + 179, 160));
	ParentNode_Power->addChild(switchControl_Kick, 6);
	switchControl_Kick->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiTongPowerVN::valueChanged), Control::EventType::VALUE_CHANGED);
	switchControl_Kick->setOn(false);

	LabelTTF* pKicklbl = LabelTTF::create(translate(strCoreInfo["Label_Kick"].c_str()).c_str(), _language_FontPath, 13);//Arial
	pKicklbl->setAnchorPoint(ccp(0, 0));
	pKicklbl->setPosition(ccp(switchControl_Kick->getPosition().x + switchControl_Kick->getContentSize().width, switchControl_Kick->getPosition().y - 8));
	ParentNode_Power->addChild(pKicklbl);

	switchControl_SwitchSide = ControlSwitch::create(
		CCSprite::createWithTexture(pMaskTexture),
		CCSprite::createWithTexture(pOnTexture),
		CCSprite::createWithTexture(pOffTexture),
		CCSprite::createWithTexture(pThumbTexture),
		NULL,
		NULL
	);

	switchControl_SwitchSide->setTag(enumTONG_ROLE_SWITCHSIDE);
	switchControl_SwitchSide->setPosition(ccp(45, 160 - 43 * 1));
	ParentNode_Power->addChild(switchControl_SwitchSide, 6);
	switchControl_SwitchSide->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiTongPowerVN::valueChanged), Control::EventType::VALUE_CHANGED);
	switchControl_SwitchSide->setOn(false);

	LabelTTF* pSwitchSidelbl = LabelTTF::create(translate(strCoreInfo["Guild_Switch_Side"].c_str()).c_str(), _language_FontPath, 13);//Arial
	pSwitchSidelbl->setAnchorPoint(ccp(0, 0));
	pSwitchSidelbl->setPosition(ccp(switchControl_SwitchSide->getPosition().x + switchControl_SwitchSide->getContentSize().width, switchControl_SwitchSide->getPosition().y - 8));
	ParentNode_Power->addChild(pSwitchSidelbl);

	switchControl_GetMoney = ControlSwitch::create(
		CCSprite::createWithTexture(pMaskTexture),
		CCSprite::createWithTexture(pOnTexture),
		CCSprite::createWithTexture(pOffTexture),
		CCSprite::createWithTexture(pThumbTexture),
		NULL,
		NULL
	);

	switchControl_GetMoney->setTag(enumTONG_ROLE_CREDIT);
	switchControl_GetMoney->setPosition(ccp(45 + 179, 160 - 43 * 1));
	ParentNode_Power->addChild(switchControl_GetMoney, 6);
	switchControl_GetMoney->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiTongPowerVN::valueChanged), Control::EventType::VALUE_CHANGED);
	switchControl_GetMoney->setOn(false);

	LabelTTF* pGetMoneylbl = LabelTTF::create(translate(strCoreInfo["Guild_Money_Credit"].c_str()).c_str(), _language_FontPath, 13);//Arial
	pGetMoneylbl->setAnchorPoint(ccp(0, 0));
	pGetMoneylbl->setPosition(ccp(switchControl_GetMoney->getPosition().x + switchControl_GetMoney->getContentSize().width, switchControl_GetMoney->getPosition().y - 8));
	ParentNode_Power->addChild(pGetMoneylbl);

	switchControl_ChangeName = ControlSwitch::create(
		CCSprite::createWithTexture(pMaskTexture),
		CCSprite::createWithTexture(pOnTexture),
		CCSprite::createWithTexture(pOffTexture),
		CCSprite::createWithTexture(pThumbTexture),
		NULL,
		NULL
	);

	switchControl_ChangeName->setTag(enumTONG_ROLE_RENMY);
	switchControl_ChangeName->setPosition(ccp(45, 160 - 43 * 2));
	ParentNode_Power->addChild(switchControl_ChangeName, 6);
	switchControl_ChangeName->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiTongPowerVN::valueChanged), Control::EventType::VALUE_CHANGED);
	switchControl_ChangeName->setOn(false);

	LabelTTF* pChangeNamelbl = LabelTTF::create(translate(strCoreInfo["Label_Change_Name"].c_str()).c_str(), _language_FontPath, 13);//Arial
	pChangeNamelbl->setAnchorPoint(ccp(0, 0));
	pChangeNamelbl->setPosition(ccp(switchControl_ChangeName->getPosition().x + switchControl_ChangeName->getContentSize().width, switchControl_ChangeName->getPosition().y - 8));
	ParentNode_Power->addChild(pChangeNamelbl);

	switchControl_ChangePos = ControlSwitch::create(
		CCSprite::createWithTexture(pMaskTexture),
		CCSprite::createWithTexture(pOnTexture),
		CCSprite::createWithTexture(pOffTexture),
		CCSprite::createWithTexture(pThumbTexture),
		NULL,
		NULL
	);

	switchControl_ChangePos->setTag(enumTONG_ROLE_APPOINTDISMISS);
	switchControl_ChangePos->setPosition(ccp(45 + 179, 160 - 43 * 2));
	ParentNode_Power->addChild(switchControl_ChangePos, 6);
	switchControl_ChangePos->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiTongPowerVN::valueChanged), Control::EventType::VALUE_CHANGED);
	switchControl_ChangePos->setOn(false);

	LabelTTF* pChangePoslbl = LabelTTF::create(strCoreInfo["Guild_Appoint_Dismiss"].c_str(), _language_FontPath, 13);//Arial
	pChangePoslbl->setAnchorPoint(ccp(0, 0));
	pChangePoslbl->setPosition(ccp(switchControl_ChangePos->getPosition().x + switchControl_ChangePos->getContentSize().width, switchControl_ChangePos->getPosition().y - 8));
	ParentNode_Power->addChild(pChangePoslbl);

	/************************* Request Server get data Power off player **********************/
	
	Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInfo(enumTONG_APPLY_INFO_ID_POWER, g_FileName2Id(Player[CLIENT_PLAYER_INDEX].m_cTong.m_szName), 0, 0, 0, curName);

	/************************* Request Server get data Power off player ***********************/


}
void KuiTongPowerVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	CCMenuItemSprite* closeConfirm = NULL;
	t_sprintf(nSprName, "\\ui\\tong\\tongpower\\btn_close.spr");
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
		closeConfirm = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiTongPowerVN::buttonCallBackFunc));
	}

	CCMenu* botMenu = CCMenu::create(closeConfirm, NULL);
	botMenu->setPosition(ccp(m_size.width / 2, 27));
	ParentNode_Power->addChild(botMenu, 1);
}

void KuiTongPowerVN::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);

	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);


	this->removeFromParentAndCleanup(true);
}

void KuiTongPowerVN::valueChanged(CCObject* sender, Control::EventType controlEvent)
{
	if (!sender)
		return;
	ControlSwitch* pSwitch = (ControlSwitch*)sender;

	int tag = pSwitch->getTag();
	m_memberPower[tag] = pSwitch->isOn();

	if (m_isCanSendRequest)
	{
		//change tag == Power role
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyPower(curName, curPos, m_memberPower);
	}
}
void KuiTongPowerVN::UpdateMemberPower(bool power[defTONG_MAX_POWER])
{

	//Update khi thay doi Power
	
	/*for (int i = 0; i < defTONG_MAX_POWER; i++)
		m_memberPower[i] = power[i];*/

	m_isCanSendRequest = false;

	for (int i = 0; i < defTONG_MAX_POWER; i++)
	{
		switch (i)
		{
		case enumTONG_ROLE_APPOINTDISMISS:
		{
			if (switchControl_ChangePos)
				switchControl_ChangePos->setOn(power[enumTONG_ROLE_APPOINTDISMISS]);
			break;
		}
		case enumTONG_ROLE_SWITCHSIDE:
		{
			if (switchControl_SwitchSide)
				switchControl_SwitchSide->setOn(power[enumTONG_ROLE_SWITCHSIDE]);
			break;
		}
		case enumTONG_ROLE_RENMY:
		{
			if (switchControl_ChangeName)
				switchControl_ChangeName->setOn(power[enumTONG_ROLE_RENMY]);
			break;
		}
		case enumTONG_ROLE_KICK:
		{
			if (switchControl_Kick)
				switchControl_Kick->setOn(power[enumTONG_ROLE_KICK]);
			break;
		}
		case enumTONG_ROLE_NOTE:
		{
			if (switchControl_Diary)
				switchControl_Diary->setOn(power[enumTONG_ROLE_NOTE]);
			break;
		}
		case enumTONG_ROLE_CREDIT:
		{
			if (switchControl_GetMoney)
				switchControl_GetMoney->setOn(power[enumTONG_ROLE_CREDIT]);
			break;
		}
		default:
			break;
		}
	}
	m_isCanSendRequest = true;
}

bool KuiTongPowerVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	return true;
}
