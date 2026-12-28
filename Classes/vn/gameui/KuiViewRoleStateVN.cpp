#include "KuiViewRoleStateVN.h"
#include "gamecore/CoreShell.h"
#include "gamecore/KItem.h"

#include "gamecore/KNpc.h"

#include "KuiItemdescVN.h"

#include "vn/gamescence/KgameWorldVN.h"
extern iCoreShell* g_pCoreShell;

static struct UE_CTRL_MAP_VIEW
{
	int				nPosition;
	const char* pIniSection;
	int             nCellx;    //宽占用几个格子
	int             nCelly;    //高占用几个格子
	float           nOffsetX;  //在面板中的位置偏移固定的
	float           nOffsetY;  //在面板中的位置偏移固定的
}ViewCtrlItemMap[_ITEM_COUNT] =
{
	{ UIEP_HEAD,		"Cap"		,2,2,84,92},	//0装备-帽子 //non
	{ UIEP_BODY,		"Cloth"		,2,3,84,174},	//1装备-衣服// ao
	{ UIEP_BELT,		"Sash"		,2,1,84,292},	//2装备-腰带// dai lung
	{ UIEP_WEAPON,		"Weapon"	,2,4,196,200},	//3装备-武器 //vu khi
	{ UIEP_FOOT,		"Shoes"		,2,2,196,349},	//4装备-鞋子// giay
	{ UIEP_CUFF,		"Bangle"	,1,2,11,191},	//5装备-手镯// bao tay
	{ UIEP_AMULET,		"Necklace"	,2,1,196,151},	//6装备-项链// day chuyen
	{ UIEP_RING1,		"Ring1"		,1,1,11,269},	//7装备-戒指// nhan tren
	{ UIEP_RING2,		"Ring2"		,1,1,11,309},	//8装备-戒指// nhan duoi
	{ UIEP_PENDANT,		"Pendant"	,1,2,11,352},	//9装备-腰缀// ngoc boi
	{ UIEP_HORSE,		"Horse"		,2,3,84,348},	//10装备-马// ngua
	{ UIEP_MASK,		"Mask"		,1,1,11,148},	//11装备-面具	// mat na
	{ UIEP_PIFENG,	    "Mantle"	,1,1,11,427},	//12披风//ao choang (phi phong)
	{ UIEP_YINJIAN,		"Signet"	,1,1,191,427},	//13印鉴// an
	{ UIEP_SHIPING,	    "Shipin"	,1,1,235,427},	//14饰品// trang suc
};

KuiViewRoleStateVN* KuiViewRoleStateVN::create(KUiPlayerItem* pDest, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiViewRoleStateVN* popLayer = KuiViewRoleStateVN::create();
	popLayer->ncurDest = pDest;

	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;

	popLayer->UpdateData(pDest);
	return popLayer;
}

bool KuiViewRoleStateVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCSprite* spriteBox = NULL;
	char tem[64];
	t_sprintf(tem, Npc[((KgameWorldVN*)g_GameWorld)->GetViewPlayerID()].Name);
	int temp = Npc[((KgameWorldVN*)g_GameWorld)->GetViewPlayerID()].m_NpcSettingIdx;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	t_sprintf(nSprName, "\\ui\\rolestate\\viewrolestate.spr");
	g_StrLower(nSprName);
	CCTexture2D* pTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pBoyTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pGirlTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		if (temp == PLAYER_FEMALE_NPCTEMPLATEID)
		{
			spriteBox = CCSprite::createWithTexture(pGirlTexture);
		}
		else /*if (temp == PLAYER_MALE_NPCTEMPLATEID)*/
		{
			spriteBox = CCSprite::createWithTexture(pBoyTexture);
		}
	}

	ParentNode_Team = spriteBox;
	spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
	this->setTouchEnabled(true);
	//this->scheduleUpdate
	this->setTouchMode(kCCTouchesOneByOne);
	return true;
}

void KuiViewRoleStateVN::addDialogData()
{
	if (!g_pCoreShell) return;

	char str[128] = { 0 };

	m_StartPos.x = 24;
	m_StartPos.y = 72;

	AvatarSpr = Sprite::create("avatar/0.png"); //回调函数
	AvatarSpr->setAnchorPoint(ccp(0, 0));
	AvatarSpr->setPosition(ccp(179, m_size.height / 2 + 158));
	ParentNode_Team->addChild(AvatarSpr, 1, 1);

	float nfontsize = 14;
	float nScale = nfontsize / 16;

	Size topSize = Size(155, 25);

	//开始创建文本信息
	pRoleName = LabelTTF::create("", _language_FontPath, nfontsize, topSize, TextHAlignment::CENTER);//Arial
	pRoleName->setAnchorPoint(ccp(0, 0));
	pRoleName->setPosition(ccp(9, m_size.height / 2 + 214));
	pRoleName->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pRoleName);

	pRoleTitle = LabelTTF::create("", _language_FontPath, nfontsize, topSize, TextHAlignment::CENTER);   //Arial
	pRoleTitle->setAnchorPoint(ccp(0, 0));
	pRoleTitle->setPosition(ccp(9, m_size.height / 2 + 214 - 21));
	pRoleTitle->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pRoleTitle);

	pTongName = LabelTTF::create("", _language_FontPath, nfontsize, topSize, TextHAlignment::CENTER);   //Arial
	pTongName->setAnchorPoint(ccp(0, 0));
	pTongName->setPosition(ccp(9, m_size.height / 2 + 214 - 21 * 2));
	pTongName->setColor(Color3B::YELLOW);
	ParentNode_Team->addChild(pTongName);

	pZhuanSheng = LabelTTF::create("Tr漬g sinh:", _language_FontPath, nfontsize, topSize, TextHAlignment::CENTER);   //Arial
	pZhuanSheng->setAnchorPoint(ccp(0, 0));
	pZhuanSheng->setColor(Color3B::GREEN);
	pZhuanSheng->setPosition(ccp(9, m_size.height / 2 + 214 - 21 * 3));
	ParentNode_Team->addChild(pZhuanSheng);

	pPk = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, 36, TextHAlignment::CENTER);
	pPk->setPosition(ccp(61, m_size.height / 2 + 131));
	pPk->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pPk);

	pRank = LabelTTF::create("0", _language_FontPath, 14);
	pRank->setPosition(ccp(61, m_size.height / 2 + 131 - 24));
	pRank->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pRank);

	pPhucDuyen = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, 36, TextHAlignment::CENTER);
	pPhucDuyen->setPosition(ccp(61 + 187, m_size.height / 2 + 131));
	pPhucDuyen->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pPhucDuyen);

	pDanhVong = CCLabelBMFont::create("0", UI_GAME_FONT_NUMBER, 36, TextHAlignment::CENTER);
	pDanhVong->setPosition(ccp(61 + 187, m_size.height / 2 + 131 - 23));
	pDanhVong->setColor(Color3B::GREEN);
	ParentNode_Team->addChild(pDanhVong);

}

void KuiViewRoleStateVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_close_4.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_tips_btn_confirm_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_tips_btn_confirm_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* itemConfirm = CCMenuItemSprite::create(sprite_tips_btn_confirm_normal, sprite_tips_btn_confirm_select, this, menu_selector(KuiViewRoleStateVN::buttonCallBackFunc));
	itemConfirm->setPosition(ccp(0, 0));

	CCMenu* menu = CCMenu::create(itemConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 17));
	ParentNode_Team->addChild(menu);
}

void KuiViewRoleStateVN::addpicBox(int index, int nItemIndx, bool isAdd)
{
    //lay hinh anh trang bi o day
	char nKey[32];
	t_sprintf(nKey, "%s", ViewCtrlItemMap[index].pIniSection);
	std::string m_ItemBoxKey = nKey;
	t_sprintf(nKey, "%s_color", ViewCtrlItemMap[index].pIniSection);
	std::string m_colorbgKey = nKey;
    CCLOG("pEquip->Obj.uId: %d-index: %d-isAdd: %d", nItemIndx, index, isAdd);
	if (isAdd)
	{
		if (nItemIndx <= 0 || nItemIndx >= MAX_ITEM) return;
		if (ParentNode_Team)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
			CCTexture2D* bgCur = NULL;
			int nItemW = Item[nItemIndx].GetWidth() * ITEM_CELL_SIZE;
			int nItemH = Item[nItemIndx].GetHeight() * ITEM_CELL_SIZE;
			m_itemIndexBox[index] = nItemIndx;
			if (Item[nItemIndx].GetImagePath())
			{
				t_sprintf(nItemSprPath, "%s", Item[nItemIndx].GetImagePath());
			}
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if (nItemSprPath[0])
			{
				g_StrLower(nItemSprPath);
				int m_nWidth, m_nHeight, nFrams;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
			}

			if (bgCur == NULL)
				return;

			CCSprite* tempSpr = (CCSprite*)ParentNode_Team->getChildByTagKey(m_ItemBoxKey);
			CCSize nTempSize = bgCur->getContentSize();
			float tempOffsetY = 55;
			if (!tempSpr)
			{
				tempSpr = CCSprite::createWithTexture(bgCur);
				tempSpr->setPosition(ccp(0, 0));
				tempSpr->setAnchorPoint(ccp(0, 0));
				tempSpr->setTagbyKey(m_ItemBoxKey);
				ParentNode_Team->addChild(tempSpr, 2);
			}

			CCSize bgsize;
			bgsize.width = ViewCtrlItemMap[index].nCellx * ITEM_CELL_SIZE;
			bgsize.height = ViewCtrlItemMap[index].nCelly * ITEM_CELL_SIZE;

			KuiEffect* bgcolorLayer = (KuiEffect*)ParentNode_Team->getChildByTagKey(m_colorbgKey);
			int nTempColor = 0;
			if (Item[nItemIndx].GetGenre() == item_equip)
			{
				if (Item[nItemIndx].GetGoldId() > 0)
				{
					if (Item[nItemIndx].IsPlatina())
						nTempColor = 3;
					else
						nTempColor = 2;
				}
				if (Item[nItemIndx].IsPurple())
					nTempColor = 1;
			}

			if (!bgcolorLayer)
			{
				CCSize _ccSize = CCSizeMake(bgsize.width, bgsize.height);
				ccColor4B _ccColor = ccc4(0, 93, 57, 120);
				CCSize _ccPointOffset = Size(0, 0);

				bgcolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiViewRoleStateVN::layerCallBakc));
				bgcolorLayer->setTagbyKey(m_colorbgKey);
				bgcolorLayer->setDialogPosition(ccp(ViewCtrlItemMap[index].nOffsetX + 2, m_size.height - ViewCtrlItemMap[index].nOffsetY - bgsize.height - tempOffsetY + 2));
				bgcolorLayer->setAnchorPoint(ccp(0, 0));
				ParentNode_Team->addChild(bgcolorLayer, 0);
			}
			bgcolorLayer->upItemColor(nTempColor);


			CCRect nRectZero = CCRectMake(0, 0, 0, 0);
			nRectZero.size = bgCur->getContentSize();
			tempSpr->setTexture(bgCur);
			tempSpr->setTextureRect(nRectZero, false, nRectZero.size);
			tempSpr->setPosition(ccp(0 + ViewCtrlItemMap[index].nOffsetX + bgsize.width / 2 - nTempSize.width / 2, m_size.height - ViewCtrlItemMap[index].nOffsetY - (bgsize.height + nTempSize.height) / 2 - tempOffsetY));

			KUiObjAtContRegion	Obj;
			Obj.Obj.uGenre = CGOG_ITEM;
			Obj.Obj.uId = nItemIndx;
			Obj.Region.h = Obj.Region.v = 0;
			Obj.Region.Width = Obj.Region.Height = 0;
			Obj.nContainer = UOC_EQUIPTMENT;
            CCLOG("Obj.uId 300: %d-%d-uGenre: %d", nItemIndx, UOC_EQUIPTMENT, CGOG_ITEM);

			ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
				GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
			//if (eProp == IIEP_NORMAL)
			//else 
			if (eProp == IIEP_NOT_USEABLE)
			{
				ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0,125);
				bgcolorLayer->setDialogColor(color_);
			}
		}
	}
	else
	{
		if (ParentNode_Team)
		{
			m_itemIndexBox[index] = 0;
			ParentNode_Team->removeChildByTagKey(m_ItemBoxKey);
			ParentNode_Team->removeChildByTagKey(m_colorbgKey);
		}
	}
}

bool KuiViewRoleStateVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCSprite* itemBoxSpr = NULL;
	bool isthis = false;
	for (int i = 0; i < _ITEM_COUNT; ++i)
	{
		char nKey[32];
		t_sprintf(nKey, "%s", ViewCtrlItemMap[i].pIniSection);
		std::string m_ItemBoxKey = nKey;
		t_sprintf(nKey, "%s_color", ViewCtrlItemMap[i].pIniSection);
		std::string m_colorbgKey = nKey;
		itemBoxSpr = (CCSprite*)ParentNode_Team->getChildByTagKey(m_ItemBoxKey);

		KuiEffect* colorBoxbg = (KuiEffect*)ParentNode_Team->getChildByTagKey(m_colorbgKey);
		if (itemBoxSpr && colorBoxbg)
		{
			CCRect rect = CCRectMake(m_origin.x + colorBoxbg->getDialogPosition().x - m_size.width / 2, m_origin.y + colorBoxbg->getDialogPosition().y - m_size.height / 2, colorBoxbg->getDialogSize().width, colorBoxbg->getDialogSize().height);
			if (rect.containsPoint(location))
			//if (getRect(colorBoxbg,i+1).containsPoint(location))
			{//点中了
				itemBoxSpr->setColor(Color3B::RED);
				//itemBoxSpr->runAction(red);  

				KUiItemdObject second;
				second.uId = m_itemIndexBox[i];
				second.uGenre = CGOG_ITEM;
				second.nRect = getRect(colorBoxbg);
				second.nGenkind = UOC_EQUIPTMENT;
				CCLayer* sDescLayer = KuiItemdescVN::create(second, this, callfuncN_selector(KuiViewRoleStateVN::closedescPadCallback), ITEM_DESC_TPEY_NONE);
				m_descPadIsOpen = true;
				m_CurSelItemIndex = m_itemIndexBox[i];//m_ItemData[i].uId;
				//nstrCurSelItemKey =nItemKey;
				isthis = true;
				this->addChild(sDescLayer, 2, 1001);
			}
			else
			{
				if (!isthis)
					m_CurSelItemIndex = 0;

				itemBoxSpr->setColor(Color3B::WHITE);
			}
		}
	}
	return true;
}

void KuiViewRoleStateVN::UpdateBaseData(KUiPlayerItem* pDest)
{
	KUiPlayerBaseInfo	Info;
	memset(&Info, 0, sizeof(KUiPlayerBaseInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_BASE_INFO, (long)&Info, pDest->uId);

	char temp[64];

	pRoleName->setString(translate(U2V(Info.Name).c_str()).c_str());
	pRoleTitle->setString(translate(Info.Title).c_str());

	t_sprintf(temp, "%d", Info.nPKValue);
	pPk->setString(temp);

	t_sprintf(temp, "%d", Info.nFuYuan);
	pPhucDuyen->setString(temp);

	t_sprintf(temp, "%d", Info.nRepute);
	pDanhVong->setString(temp);

	if(Npc[((KgameWorldVN*)g_GameWorld)->GetViewPlayerID()].m_nFigure >= 0 && Npc[((KgameWorldVN*)g_GameWorld)->GetViewPlayerID()].TongName[0])
		pTongName->setString(translate(Npc[((KgameWorldVN*)g_GameWorld)->GetViewPlayerID()].TongName).c_str());

	t_sprintf(temp, "%d", Info.nReBorn);
	pZhuanSheng->setString(temp);

	if(Info.nRankInWorld > 0)
		t_sprintf(temp, "%d", Info.nRankInWorld);
	else
		t_sprintf(temp, "%s", RANK_WORLD_ZERO);  //fix by tuanln
	pRank->setString(temp);
}
