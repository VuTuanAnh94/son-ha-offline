#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "KuiRoleStateVN.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
#include <gamecore/KItem.h>
#include <gamecore/KPlayer.h>
#include <vn/gameui/KuiItemdescVN.h>
#include <vn/gameui/KuigetStringVN.h>
USING_NS_CC;
static struct UE_CTRL_MAP
{
	int				nPosition;
	const char* pIniSection;
	int             nCellx;    //宽占用几个格子
	int             nCelly;    //高占用几个格子
	float           nOffsetX;  //在面板中的位置偏移固定的
	float           nOffsetY;  //在面板中的位置偏移固定的
}
CtrlItemMap[R_ITEM_COUNT] =
{
	{ UIEP_HEAD,		"Cap"		,2,2,89,11},	//0装备-帽子 //non
	{ UIEP_BODY,		"Cloth"		,2,3,89,94},	//4装备-衣服 // ao
	{ UIEP_BELT,		"Sash"		,2,1,89,212},	//5装备-腰带 // dai lung
	{ UIEP_WEAPON,		"Weapon"	,2,4,201,106},	//1装备-武器 //vu khi
	{ UIEP_FOOT,		"Shoes"		,2,2,201,260},	//9装备-鞋子 // giay
	{ UIEP_CUFF,		"Bangle"	,1,2,14,71},	//3装备-手镯 // bao tay
	{ UIEP_AMULET,		"Necklace"	,2,1,201,60},	//2装备-项链 // vong co
	{ UIEP_RING1,		"Ring1"		,1,1,14,150},	//6装备-戒指 // nhan tren
	{ UIEP_RING2,		"Ring2"		,1,1,14,190},	//7装备-戒指 // nhan duoi	
	{ UIEP_PENDANT,		"Pendant"	,1,2,14,237},	//8装备-腰缀 //ngoc boi
	{ UIEP_HORSE,		"Horse"		,2,3,89,266},	//10装备-马 // ngua
	{ UIEP_MASK,		"Mask"		,1,1,14,21},	//11装备-面具	// mat na
	{ UIEP_PIFENG,	    "Mantle"	,1,1,14,339},	//12披风 // ao choang (phi phong)
	{ UIEP_YINJIAN,		"Signet"	,1,1,197,339},	//13印鉴 // an
	{ UIEP_SHIPING,	    "Shipin"	,1,1,241,339},	//14饰品 // trang suc
};

int _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE = 60;

//创建确定弹出框
KuiRoleStateVN* KuiRoleStateVN::create(char* title, CCObject* callbackListener, SEL_CallFuncN callfun, int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE)
{
    _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE  = KONIS_OFFSET_TOP_FOR_WIDE_DEVICE;
	KuiRoleStateVN* popLayer = KuiRoleStateVN::create();
    //popLayer->setAnchorPoint(Vec2(0, +56));

	if (!popLayer)
		return NULL;

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiRoleStateVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}


	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	//添加模态背景  \Spr\UI3\状态与装备\角色信息底图.spr
	winSize = CCDirector::sharedDirector()->getWinSize();

	t_sprintf(nSprName, "%s", "\\ui\\rolestate\\rolestate.spr");//thong tin nhan vat


	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	CCSprite* spriteBox = NULL;

	if (!bgCur) return false;

	spriteBox = CCSprite::createWithTexture(bgCur);
	m_size = spriteBox->getContentSize();
	ParentNode_Team = spriteBox;
	spriteBox->setPosition(ccp(origin.x + bgCur->getContentSize().width/2 + 35, origin.y + visibleSize.height / 2));
    //spriteBox->setScale(0.9);
	this->addChild(spriteBox);
	//获得背景图片的大小
	m_origin_bak = m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	//-----------------------------------开始更新数据库
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_GENGXIN_CURDATA, 0, 0);
	//-----------------------------------
	return true;
}

void KuiRoleStateVN::addDialogData()
{
	if (!g_pCoreShell) return;

	m_pMainLayer = Layer::create();
	m_pMainLayer->setPosition(ccp(0, 0));
	ParentNode_Team->addChild(m_pMainLayer);

	if (nVipInfo.Load("\\settings\\rolevip\\rolevipsetting.txt"))
		nIsOpenTxt = true;

	m_StartPos.x = 24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 72;//+ITEM_CELL_SIZE/2;

	ccColor4B color = ccc4(112, 128, 144, 150);

	char nSprName[128] = { 0 };
	//t_sprintf(nSprName, "avatar/0.png");//default

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nSex ==1)
		t_sprintf(nSprName, "%s", "ui/gameworld/AvatarNu.png");
	else
		t_sprintf(nSprName, "%s", "ui/gameworld/AvatarNam.png");
	
	AvatarSpr = CCMenuItemImage::create(nSprName, nSprName, this, menu_selector(KuiRoleStateVN::AvatarCallback)); //回调函数
	AvatarSpr->setAnchorPoint(ccp(0, 0));
	AvatarSpr->setPosition(CCPoint(-273, 264));
	AvatarSpr->setScale(1.2f);
	AvatarSpr->setTag(0);

	float nfontsize = 14;
	float nScale = nfontsize / 16;

	CCSize nSize = CCSize(130, 18);

	t_sprintf(nSprName, "ui\\common\\check_box_3.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* checkBox = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (checkBox)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		CheckBox* cb_loginOff = CheckBox::create();
		cb_loginOff->loadTextures_data(pNormalTexture, pNormalTexture, pSelectedTexture, pDisabledTexture, pDisabledTexture);
		cb_loginOff->setSelectedState(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_MaskType);
		cb_loginOff->setPosition(ccp(m_size.width / 2 + 72, m_size.height - 91));
		cb_loginOff->addEventListenerCheckBox(this, checkboxselectedeventselector(KuiRoleStateVN::CheckBoxCallBackFunc));
		m_pMainLayer->addChild(cb_loginOff);
	}

	//开始创建文本信息
	pRoleName = LabelTTF::create("", _language_FontPath, nfontsize, CCSize(179, 16), kCCTextAlignmentCenter);//Arial // ten
	//pRoleName->setAnchorPoint(ccp(0, 0));
	pRoleName->setPosition(ccp(175, m_size.height / 2 + 190)); //fix by tuanln mac dinh 188
	pRoleName->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pRoleName);

	//pMateName = LabelTTF::create("", _language_FontPath, nfontsize);//Arial // phu the
	//pMateName->setAnchorPoint(ccp(0, 0));
	//pMateName->setPosition(ccp(314, m_size.height / 2 + 134));
	//pMateName->setColor(ccGREEN);
	//ParentNode_Team->addChild(pMateName);

	pRoleTitle = LabelTTF::create("", _language_FontPath, nfontsize, CCSize(179, 16), kCCTextAlignmentCenter);   //Arial //xung hieu
	//pRoleTitle->setAnchorPoint(ccp(0, 0));
	pRoleTitle->setPosition(ccp(175, m_size.height / 2 + 170)); //fix by tuanln mac dinh 168
	pRoleTitle->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pRoleTitle);

	pRoleTitle_1 = LabelTTF::create("", _language_FontPath, nfontsize);   //Arial
	pRoleTitle_1->setAnchorPoint(ccp(0, 0));
	pRoleTitle_1->setPosition(ccp(288, m_size.height / 2 + 149));
	pRoleTitle_1->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pRoleTitle_1);

	pFuYuan = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); // phuc duyen
	pFuYuan->setPosition(ccp(117, m_size.height / 2 + 150));
	pFuYuan->setScale(nScale);
	pFuYuan->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pFuYuan);

	pShenWang = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //danh vong
	pShenWang->setPosition(ccp(245, m_size.height / 2 + 150));
	pShenWang->setScale(nScale);
	pShenWang->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pShenWang);

	proelLevel = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //cap
	proelLevel->setPosition(ccp(117, m_size.height / 2 + 128));
	proelLevel->setScale(nScale);
	proelLevel->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(proelLevel);

	//pPaiMing = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //xep hang
	pPaiMing = LabelTTF::create("", _language_FontPath, nfontsize, CCSize(179, 16), kCCTextAlignmentCenter);//Arial // fix by tuanln
	pPaiMing->setPosition(ccp(245, m_size.height / 2 + 128));
	pPaiMing->setScale(nScale);
	pPaiMing->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pPaiMing);

	pLife = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); // mau
	pLife->setScale(nScale);
	pLife->setPosition(ccp(226, m_size.height / 2 + 103));
	pLife->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pLife);

	pMana = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); // mana
	pMana->setScale(nScale);
	pMana->setPosition(ccp(226, m_size.height / 2 - 19 + 103));
	pMana->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pMana);

	pTili = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); // the luc
	pTili->setScale(nScale);
	pTili->setPosition(ccp(226, m_size.height / 2 - 20 * 2 + 103));
	pTili->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pTili);

	pSex = LabelTTF::create("sex", _language_FontPath, 12, nSize, kCCTextAlignmentCenter);   //Arial //thuoc tinh
	//pSex->setAnchorPoint(ccp(0, 0));
	pSex->setPosition(ccp(228, m_size.height / 2 - 21 * 3 + 102));
	pSex->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pSex);

	pExp = CCLabelBMFont::create("0/0", UI_GAME_FONT_NUMBER, 179, kCCTextAlignmentCenter); // exp
	pExp->setPosition(ccp(179, m_size.height / 2 - 21 * 4 - 2 + 43));
	pExp->setScale(nScale);
	pExp->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pExp);

	pLeftAct = CCLabelBMFont::create("0/0", UI_GAME_FONT_NUMBER, 179, kCCTextAlignmentCenter); // tay trai
	pLeftAct->setPosition(ccp(179, m_size.height / 2 - 21 * 5 + 43));
	pLeftAct->setColor(Color3B::YELLOW);
	pLeftAct->setScale(nScale);

	ParentNode_Team->addChild(pLeftAct);

	pRigthAct = CCLabelBMFont::create("0/0", UI_GAME_FONT_NUMBER, 179, kCCTextAlignmentCenter); // tay phai
	pRigthAct->setPosition(ccp(179, m_size.height / 2 - 21 * 6 + 43));
	pRigthAct->setScale(nScale);
	pRigthAct->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pRigthAct);

	pMingZhong = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); // chinh xac
	pMingZhong->setPosition(ccp(99, 148));
	pMingZhong->setScale(nScale);
	pMingZhong->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pMingZhong);

	pShanBi = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //ne tranh
	pShanBi->setPosition(ccp(99, 149 - 21 * 1));
	pShanBi->setScale(nScale);
	pShanBi->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pShanBi);

	pRunSpeed = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter);//di chuyen
	pRunSpeed->setPosition(ccp(99, 149 - 21 * 2));
	pRunSpeed->setScale(nScale);
	pRunSpeed->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pRunSpeed);

	pActpeed = CCLabelBMFont::create("0/0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //cong kich(toc do)
	pActpeed->setPosition(ccp(99, 149 - 21 * 3));
	pActpeed->setScale(nScale);
	pActpeed->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pActpeed);

	pMicCount = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter);// diem tiem nang
	pMicCount->setScale(nScale);
	pMicCount->setColor(Color3B::RED);
	pMicCount->setPosition(ccp(99, 149 - 21 * 4 + 2));
	ParentNode_Team->addChild(pMicCount);

	CCSize btnsize = CCSize(62, 19);

	Button* pAddStrength = Button::create();
	pAddStrength->loadTextures("ui/textbg.png", "ui/state/life_pk.png", "ui/state/life_bg.png");
	pAddStrength->addTouchEventListener(this, toucheventselector(KuiRoleStateVN::AddPointCallBack));
	pAddStrength->setOpacity(5);
	pAddStrength->setScale9Enabled(true);
	pAddStrength->setTouchEnabled(true);
	pAddStrength->setSize(btnsize);
	pAddStrength->setTag(POWERTYPE);
	pAddStrength->setPosition(ccp(99, m_size.height / 2 + 13));
	m_pMainLayer->addChild(pAddStrength);

	pLiLiang = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //suc manh
	pLiLiang->setPosition(ccp(99, m_size.height / 2 + 13));
	pLiLiang->setScale(nScale);
	pLiLiang->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pLiLiang);

	Button* pAddLife = Button::create();
	pAddLife->loadTextures("ui/textbg.png", "ui/state/life_pk.png", "ui/state/life_bg.png");
	pAddLife->addTouchEventListener(this, toucheventselector(KuiRoleStateVN::AddPointCallBack));
	pAddLife->setOpacity(5);
	pAddLife->setScale9Enabled(true);
	pAddLife->setTouchEnabled(true);
	pAddLife->setSize(btnsize);
	pAddLife->setTag(LIFETYPE);
	pAddLife->setPosition(ccp(99, m_size.height / 2 + 9 - 27));
	m_pMainLayer->addChild(pAddLife);

	pWauGong = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //sinh khi
	pWauGong->setPosition(ccp(99, m_size.height / 2 + 9 - 27));
	pWauGong->setScale(nScale);
	pWauGong->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pWauGong);

	Button* pAddSpeed = Button::create();
	pAddSpeed->loadTextures("ui/textbg.png", "ui/state/life_pk.png", "ui/state/life_bg.png");
	pAddSpeed->addTouchEventListener(this, toucheventselector(KuiRoleStateVN::AddPointCallBack));
	pAddSpeed->setOpacity(5);
	pAddSpeed->setScale9Enabled(true);
	pAddSpeed->setTouchEnabled(true);
	pAddSpeed->setSize(btnsize);
	pAddSpeed->setTag(SPEEDTYPE);
	pAddSpeed->setPosition(ccp(99 + 140, m_size.height / 2 + 13));
	m_pMainLayer->addChild(pAddSpeed);

	pShenFa = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //than phap
	pShenFa->setPosition(ccp(99 + 140, m_size.height / 2 + 13));
	pShenFa->setScale(nScale);
	pShenFa->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pShenFa);

	Button* pAddMana = Button::create();
	pAddMana->loadTextures("ui/textbg.png", "ui/state/life_pk.png", "ui/state/life_bg.png");
	pAddMana->addTouchEventListener(this, toucheventselector(KuiRoleStateVN::AddPointCallBack));
	pAddMana->setOpacity(5);
	pAddMana->setScale9Enabled(true);
	pAddMana->setTouchEnabled(true);
	pAddMana->setSize(btnsize);
	pAddMana->setTag(MANADAMAGETYPE);
	pAddMana->setPosition(ccp(99 + 140, m_size.height / 2 + 9 - 27));
	m_pMainLayer->addChild(pAddMana);

	pNeiGong = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter); //noi cong
	pNeiGong->setPosition(ccp(99 + 140, m_size.height / 2 + 9 - 27));
	pNeiGong->setScale(nScale);
	pNeiGong->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pNeiGong);

	p_PuFang = LabelTTF::create("0", _language_FontPath, 14, nSize, kCCTextAlignmentCenter); // phong thu
	p_PuFang->setPosition(ccp(99 + 137, 148));
	p_PuFang->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(p_PuFang);

	p_BingFang = LabelTTF::create("0", _language_FontPath, 14, nSize, kCCTextAlignmentCenter);//khang bang
	p_BingFang->setPosition(ccp(99 + 137, 149 - 21 * 1));
	p_BingFang->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(p_BingFang);

	p_LeiFang = LabelTTF::create("0", _language_FontPath, 14, nSize, kCCTextAlignmentCenter); // khang loi
	p_LeiFang->setPosition(ccp(99 + 137, 149 - 21 * 2));
	p_LeiFang->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(p_LeiFang);

	p_HuoFang = LabelTTF::create("0", _language_FontPath, 14, nSize, kCCTextAlignmentCenter); // khang hoa
	p_HuoFang->setPosition(ccp(99 + 137, 149 - 21 * 3));
	p_HuoFang->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(p_HuoFang);

	p_DuFang = LabelTTF::create("0", _language_FontPath, 14, nSize, kCCTextAlignmentCenter); // khang doc
	p_DuFang->setPosition(ccp(99 + 137, 149 - 21 * 4 + 1));
	p_DuFang->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(p_DuFang);

	/*pLucky   = CCLabelBMFont::create("1",UI_GAME_FONT_NUMBER);
	pLucky->setAnchorPoint(ccp(0,0));
	pLucky->setPosition(ccp(0,0));
	pLucky->setScale(nScale);
	ParentNode_Team->addChild(pLucky);*/

	pPk = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, nSize.width, kCCTextAlignmentCenter);
	pPk->setPosition(ccp(m_size.width - 50, m_size.height / 2 + 163));
	pPk->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pPk);

	pZhuanSheng = LabelTTF::create("REBORN", _language_FontPath, 14);   //Arial
	pZhuanSheng->setAnchorPoint(ccp(0, 0));
	pZhuanSheng->setPosition(ccp(m_size.width - 100, m_size.height / 2 + 185));
	pZhuanSheng->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pZhuanSheng);

	UpdateBaseData();
	//_PageLayer_1->setVisible(true);

}

void KuiRoleStateVN::AddPointCallBack(CCObject* pObject, TouchEventType pEvent)
{
	if (m_addPadIsOpen)
		return;

	m_addType = ((Button*)pObject)->getTag();
	char text[64];
	if (!m_addType)
		return;

	switch (m_addType)
	{
	case POWERTYPE:
		t_sprintf(text, "%s", translate(strCoreInfo["ROLE_STATE_STRENGTH"].c_str()).c_str());
		break;
	case LIFETYPE:
		t_sprintf(text, "%s", translate(strCoreInfo["ROLE_STATE_VITALITY"].c_str()).c_str());
		break;
	case SPEEDTYPE:
		t_sprintf(text, "%s", translate(strCoreInfo["ROLE_STATE_DEXTERIT"].c_str()).c_str());
		break;
	case MANADAMAGETYPE:
		t_sprintf(text, "%s", translate(strCoreInfo["ROLE_STATE_ENERGY"].c_str()).c_str());
		break;
	default:
		break;
	}

	
	CCLayer* addPointLayer = KuigetStringVN::create(text, 1, 10, NULL, NULL, 1, this, callfuncN_selector( KuiRoleStateVN::DoAddPointCallback), 1);
	m_addPadIsOpen = true;
	this->addChild(addPointLayer, 8, 1005);
}


void KuiRoleStateVN::DoAddPointCallback(CCNode* pNode) {
	
	m_addPadIsOpen = false;
	
	if (pNode && m_addType) {
		char nTempStr[64];
		t_sprintf(nTempStr, pNode->GetTagbyKey().c_str());
		int nCount = g_Atoui(nTempStr);
		if (nCount < 0 || nCount>250 )
		{
			char sText[128],sTitle[64];
			t_sprintf(sText, "%s", translate(strCoreInfo["ROLE_STATE_INVALID_ADDPOINT"].c_str()).c_str());
			t_sprintf(sTitle, "%s", translate(strCoreInfo["G_TITLE_NOTIFY"].c_str()).c_str());

			ccMessageBox_new(sText, sTitle);
			return;
		}

		if (nCount <= __RemainPoint)
		{
			if (g_pCoreShell)
			{

				switch (m_addType)
				{
					case POWERTYPE:
						g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE, UIPA_STRENGTH, nCount);
						break;
					case LIFETYPE:
						g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE, UIPA_VITALITY, nCount);
						break;
					case SPEEDTYPE:
						g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE, UIPA_DEXTERITY, nCount);
						break;
					case MANADAMAGETYPE:
						g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE, UIPA_ENERGY, nCount);
						break;
					default:
						break;
				}

			}
			m_addType = NULL;
			return;
		}
		m_addType = NULL;
		char sText[128], sTitle[64];
		t_sprintf(sText, "%s", translate(strCoreInfo["ROLE_STATE_INVALID_OVERPOINT"].c_str()).c_str());
		t_sprintf(sTitle, "%s", translate(strCoreInfo["G_TITLE_NOTIFY"].c_str()).c_str());

		ccMessageBox_new(sText, sTitle);
	}
}

void KuiRoleStateVN::AvatarCallback(CCObject* pSender)
{

}
void KuiRoleStateVN::DinhCallBack(CCObject* pSender)
{

}

void KuiRoleStateVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	CCMenuItemSprite* itemConfirm = NULL;
	t_sprintf(nSprName, "\\ui\\common\\btn_close_4.spr");//"\\spr\\Ui3\\activityguide\\closebutton.spr"
	g_StrLower(nSprName);

	CCTexture2D* pClose = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pClose)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		itemConfirm = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiRoleStateVN::buttonCallBackFunc));

		itemConfirm->setPosition(ccp(0, 0));
	}
/*
	CCMenuItemSprite* khoaConfirm = NULL;
	t_sprintf(nSprName, "\\ui\\rolestate\\btn_khoa.spr");//"\\spr\\Ui3\\activityguide\\closebutton.spr"
	g_StrLower(nSprName);

	CCTexture2D* pKhoa = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pKhoa)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		khoaConfirm = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiRoleStateVN::DinhCallBack));

		khoaConfirm->setPosition(ccp(53, 40));
	}

	CCMenuItemSprite* dinhConfirm = NULL;
	t_sprintf(nSprName, "\\ui\\rolestate\\btn_dinh.spr");//"\\spr\\Ui3\\activityguide\\closebutton.spr"
	g_StrLower(nSprName);

	CCTexture2D* pDinh = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pDinh)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		dinhConfirm = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiRoleStateVN::DinhCallBack));

		dinhConfirm->setPosition(ccp(53 + 92 * 1, 40));
	}

	CCMenuItemSprite* thaoConfirm = NULL;
	t_sprintf(nSprName, "\\ui\\rolestate\\btn_thao.spr");//"\\spr\\Ui3\\activityguide\\closebutton.spr"
	g_StrLower(nSprName);

	CCTexture2D* pThao = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pThao)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };


		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);


		thaoConfirm = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pNormalTexture, this, menu_selector(KuiRoleStateVN::DinhCallBack));

		thaoConfirm->setPosition(ccp(53 + 92 * 2, 40));
	}
*/
	CCMenu* menu = CCMenu::create(AvatarSpr, itemConfirm,/* khoaConfirm, dinhConfirm, thaoConfirm,*/ NULL);//, addPower, addLife, addSpeed, addManaDamage, NULL);//itemEqConfirm,addConfirm,itemXiuConfirm,NULL);
	menu->setPosition(ccp(m_size.width / 2, 24));
	ParentNode_Team->addChild(menu);          //加到父层里
//CCPoint bgSpritePoint = ParentNode_Team->getPosition();
}

void KuiRoleStateVN::addpicBox(int index, int nItemIndx, bool isAdd)
{
	char nKey[32];
	t_sprintf(nKey, "%s", CtrlItemMap[index].pIniSection);
	std::string m_ItemBoxKey = nKey;
	t_sprintf(nKey, "%s_color", CtrlItemMap[index].pIniSection);
	std::string m_colorbgKey = nKey;//颜色层的key
    CCLOG("pEquip->Obj.uId: %d-index: %d-isAdd: %d", nItemIndx, index, isAdd);
	if (isAdd)
	{//增加 
		if (nItemIndx <= 0 || nItemIndx >= MAX_ITEM) return;
		if (ParentNode_Team)
		{
			char nItemSprPath[256];
			CCTexture2D* bgCur = NULL;
			int nItemW = Item[nItemIndx].GetWidth() * ITEM_CELL_SIZE;
			int nItemH = Item[nItemIndx].GetHeight() * ITEM_CELL_SIZE;
			m_itemIndexBox[index] = nItemIndx;
			ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
			if (Item[nItemIndx].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[nItemIndx].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if (nItemSprPath[0])
			{
				//t_sprintf(nItemSprPath,Item[nItemIndx].GetImagePath());
				g_StrLower(nItemSprPath);
				int m_nWidth, m_nHeight, nFrams;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return;
			}

			CCSprite* tempSpr = (CCSprite*)ParentNode_Team->getChildByTagKey(m_ItemBoxKey);
			CCSize nTempSize = bgCur->getContentSize();
			float tempOffsetY = 55;
			if (!tempSpr)
			{
				tempSpr = CCSprite::createWithTexture(bgCur);
				tempSpr->setPosition(ccp(0, 0));
				tempSpr->setAnchorPoint(ccp(0, 0));
				tempSpr->setTagbyKey(m_ItemBoxKey);
				//tempSpr->setPosition(ccp(m_size.width/2+CtrlItemMap[index].nOffsetX+bgsize.width/2-nItemW/2,m_size.height-CtrlItemMap[index].nOffsetY));
				ParentNode_Team->addChild(tempSpr, 2);
				//  return;
			}
			CCSize bgsize;
			bgsize.width = CtrlItemMap[index].nCellx * ITEM_CELL_SIZE;
			bgsize.height = CtrlItemMap[index].nCelly * ITEM_CELL_SIZE;

			KuiEffect* bgcolorLayer = (KuiEffect*)ParentNode_Team->getChildByTagKey(m_colorbgKey);

			int nTempColor = 0; //白色或蓝色
			if (Item[nItemIndx].GetGenre() == item_equip)
			{
				if (Item[nItemIndx].GetGoldId() > 0)
				{
					if (Item[nItemIndx].IsPlatina())
						nTempColor = 3;//白金
					else
						nTempColor = 2;//黄金
				}
				if (Item[nItemIndx].IsPurple()) //紫装
					nTempColor = 1;
			}

			if (!bgcolorLayer)
			{
				CCSize _ccSize = CCSizeMake(bgsize.width, bgsize.height);
				ccColor4B _ccColor = ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
				CCSize _ccPointOffset = Size(0, 0);

				bgcolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiRoleStateVN::layerCallBakc));
				bgcolorLayer->setTagbyKey(m_colorbgKey);
				bgcolorLayer->setDialogPosition(ccp(m_size.width / 2 + CtrlItemMap[index].nOffsetX, m_size.height - CtrlItemMap[index].nOffsetY - bgsize.height - tempOffsetY));
				bgcolorLayer->setAnchorPoint(ccp(0, 0));
				ParentNode_Team->addChild(bgcolorLayer, 1);
			}

			bgcolorLayer->upItemColor(nTempColor);

			CCRect nRectZero = CCRectMake(0, 0, 0, 0);
			nRectZero.size = bgCur->getContentSize();
			tempSpr->setTexture(bgCur);
			tempSpr->setTextureRect(nRectZero, false, nRectZero.size);
			tempSpr->setPosition(ccp(m_size.width / 2 + CtrlItemMap[index].nOffsetX + bgsize.width / 2 - nTempSize.width / 2, m_size.height - CtrlItemMap[index].nOffsetY - (bgsize.height + nTempSize.height) / 2 - tempOffsetY));

			//开始检测设置背景颜色
			KUiObjAtContRegion	Obj;
			Obj.Obj.uGenre = CGOG_ITEM;
			Obj.Obj.uId = nItemIndx;
			Obj.Region.h = Obj.Region.v = 0;
			Obj.Region.Width = Obj.Region.Height = 0;
			Obj.nContainer = UOC_EQUIPTMENT;
            CCLOG("KUiObjAtContRegion .uId: %d-CGOG_ITEM: %d", nItemIndx, CGOG_ITEM);

			ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
				GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);

			if (eProp == IIEP_NOT_USEABLE)  //不可用
			{
				ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0,125);
				bgcolorLayer->setDialogColor(color_);
			}

		}
	}
	else
	{//删除

		if (ParentNode_Team)
		{
			m_itemIndexBox[index] = 0;
			ParentNode_Team->removeChildByTagKey(m_ItemBoxKey);
			ParentNode_Team->removeChildByTagKey(m_colorbgKey);
		}

	}
}

void  KuiRoleStateVN::layerCallBakc(CCNode *pNode)
{

}

void KuiRoleStateVN::onTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_Team->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Team->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (isMove && _isTouchItem)
	{
		isMove = false;
		_isTouchItem = false;

		//选中物品不能移动
		if (handNode)
		{
			//执行丢弃
			CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
			CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
			bool  isIn = rect.containsPoint(point); //如果在范围内 就可以拖动
			if (!isIn)//移动到 面版外面了  就卸装
			{
				if (g_pCoreShell)
				{
					if (g_pCoreShell->GetAutoplayid(true))
						ccMessageBox_new("挂机中,禁止卸载!", "提示");
					else
						g_pCoreShell->AutoChangeItem(m_itemIndexBox[handNode->getCustomTag()]);
				}
			}

			UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
			handNode->setTagbyKey("0");
			handNode->setCustomTag(0);
			handNode->removeAllChildrenWithCleanup(true);
			handNode->setVisible(false);
			handNode->setTempTag(0);
			handNode->setPos(Vec2(0, 0));
		}

		return;
	}

	onTouchItem(pTouch);

	if (handNode)
	{
		UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
		handNode->setTagbyKey("0");
		handNode->setCustomTag(0);
		handNode->removeAllChildrenWithCleanup(true);
		handNode->setTempTag(0);
		handNode->setVisible(false);
		handNode->setPos(Vec2(0, 0));
	}


	isMove = false;
	_isTouchItem = false;


	m_origin = ParentNode_Team->getPosition();

	if (!m_bScrolling) return;
	m_bScrolling = false;

}

void KuiRoleStateVN::onTouchItem(CCTouch* pTouch)
{

	if (!pTouch) return;

	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处

    location.x += _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE / 2;
    location.y -= _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE;

	CCSprite* itemBoxSpr = NULL;
	KuiEffect* colorBoxbg = NULL;
	bool isthis = false;
	for (int i = 0; i < R_ITEM_COUNT; i++)
	{
		char nKey[32];
		t_sprintf(nKey, "%s", CtrlItemMap[i].pIniSection);
		std::string m_ItemBoxKey = nKey;
		t_sprintf(nKey, "%s_color", CtrlItemMap[i].pIniSection);
		std::string m_colorbgKey = nKey;//颜色层的key

		itemBoxSpr = (CCSprite*)ParentNode_Team->getChildByTagKey(m_ItemBoxKey);
		colorBoxbg = (KuiEffect*)ParentNode_Team->getChildByTagKey(m_colorbgKey);

		if (itemBoxSpr && colorBoxbg)
		{
			CCRect rect = CCRectMake(m_origin.x + colorBoxbg->getDialogPosition().x - m_size.width / 2, m_origin.y + colorBoxbg->getDialogPosition().y - m_size.height / 2 - _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE, colorBoxbg->getDialogSize().width, colorBoxbg->getDialogSize().height + _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE / 2);
			if (rect.containsPoint(location)) //如果在范围内 就可以拖动
			{//点中了 
				itemBoxSpr->setColor(Color3B::RED);
				m_CurSelItemIndex = m_itemIndexBox[i];

				isthis = true;

				KUiItemdObject second;
				second.uId = m_CurSelItemIndex;
				second.uGenre = CGOG_ITEM;
				second.nRect = getRect((KuiEffect*)colorBoxbg);
				second.nGenkind = UOC_EQUIPTMENT;
				second.DataW = Item[second.uId].GetWidth();
				second.DataH = Item[second.uId].GetHeight();
				CCLayer* sDescLayer = KuiItemdescVN::create(second, this, callfuncN_selector(KuiRoleStateVN::closedescPadCallback), ITEM_DESC_TPEY_NONE);
				m_descPadIsOpen = true;
				this->addChild(sDescLayer, 2, 1001);
				break;
			}
			else
			{
				if (!isthis)
					m_CurSelItemIndex = 0;

				itemBoxSpr->setColor(Color3B::WHITE);           //默认颜色
			}
		}
	}

}

void  KuiRoleStateVN::BreathAttributeUpdate()
{
	KUiPlayerAttribute	Info;
	memset(&Info, 0, sizeof(KUiPlayerAttribute));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_RT_ATTRIBUTE, (unsigned long)&Info, 0);

	char nTempS4tr[64];
	ZeroMemory(nTempS4tr, sizeof(nTempS4tr));
	t_sprintf(nTempS4tr, "%d", Info.nAttack);//命中
	pMingZhong->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d/%d", Info.nAttackSpeed, Info.nCastSpeed);//外/内 攻击速度
	pActpeed->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nDefence);   //闪避
	pShanBi->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nDexterity); //身法
	pShenFa->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nEnergy);    //内功
	pNeiGong->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nStrength);  //力量
	pLiLiang->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nVitality);  //外攻
	pWauGong->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nFuYuan);  //复原
	pFuYuan->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nRepute);  //声望
	pShenWang->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nLevel);  //等级
	proelLevel->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%s", Info.StatusDesc);  //五行

	pSex->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nBARemainPoint);  //属性点
	__RemainPoint = Info.nBARemainPoint;
	pMicCount->setString(nTempS4tr);
	t_sprintf(nTempS4tr, "%d", Info.nMoveSpeed);    //跑速
	pRunSpeed->setString(nTempS4tr);

	if(Info.nRankInWorld > 0)
		t_sprintf(nTempS4tr, "%d", Info.nRankInWorld);  //排名
	else
		t_sprintf(nTempS4tr, "%s", RANK_WORLD_ZERO);  //fix by tuanln

	pPaiMing->setString(nTempS4tr);

	//fix by tuanln bo so 0 luc danh tay trai tay phai lengoctuan.dl@gmail.com 0917427342
	//int nTempVal =/*Player[CLIENT_PLAYER_INDEX].m_cVip.GetRoleVipNum()**/Player[CLIENT_PLAYER_INDEX].m_cVip.GetRoleVipDamageMaxVal();
	//t_sprintf(nTempS4tr, "%d/%d(%d)", Info.nKillMIN, Info.nKillMAX, nTempVal);            //左攻击
	t_sprintf(nTempS4tr, "%d/%d", Info.nKillMIN, Info.nKillMAX);
	pLeftAct->setString(nTempS4tr);
	//t_sprintf(nTempS4tr, "%d/%d(%d)", Info.nRightKillMin, Info.nRightKillMax, nTempVal);  //左攻击
	t_sprintf(nTempS4tr, "%d/%d", Info.nRightKillMin, Info.nRightKillMax);
	pRigthAct->setString(nTempS4tr);
	if (pRoleVip)
	{
		_VipLevel = Player[CLIENT_PLAYER_INDEX].m_cVip.GetRoleVipNum();
		char nTempInfo[64];
		ZeroMemory(nTempInfo, sizeof(nTempInfo));
		t_sprintf(nTempInfo, "%s%d", "VIP:", _VipLevel);
		pRoleVip->setString(nTempInfo);
		if (_VipLevel > 0)
			pRoleVip->setVisible(true);
	}

	p_PuFang->setString(Info.nPhyDef);
	p_BingFang->setString(Info.nCoolDef);
	p_HuoFang->setString(Info.nFireDef);
	p_LeiFang->setString(Info.nLightDef);
	p_DuFang->setString(Info.nPoisonDef);
	//m_cFaction.m_nCurFaction 
	t_sprintf(nTempS4tr, "%d", Info.nPKValue);
	pPk->setString(nTempS4tr);

	t_sprintf(nTempS4tr, "%s: %d", strCoreInfo["G_TEXT_RE_LIFE"].c_str(), Info.nReBorn);
	pZhuanSheng->setString(translate(nTempS4tr).c_str());

	//t_sprintf(nTempS4tr,"转生次数:%d",Info.);
	//pZhuanSheng->setString(UTEXT(nTempS4tr,1).c_str());

}

void KuiRoleStateVN::CheckBoxCallBackFunc(CCObject* pObject, CheckBoxEventType pEvent)
{
	switch (pEvent)
	{
	case CHECKBOX_STATE_EVENT_SELECTED:
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ApplySetMaskLock(false);
		break;
	case CHECKBOX_STATE_EVENT_UNSELECTED:
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ApplySetMaskLock(true);
		break;
	default:
		break;
	}
}
