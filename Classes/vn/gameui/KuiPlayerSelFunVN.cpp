#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuiPlayerSelFunVN.h"
#include "gamecore/KTongProtocol.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
#include <gamecore/KNpc.h>
#include <gamecore/KPlayer.h>
USING_NS_CC;

KuiPlayerSelFunVN::KuiPlayerSelFunVN()
{
	isOpen = false;
	m_pMainLayer    = NULL;
	m_descPadIsOpen = false;
	__nSelIndex   = 0;
	__nSelnRelation   = 0;
	ZeroMemory(nRoleName,sizeof(nRoleName));
}

KuiPlayerSelFunVN::~KuiPlayerSelFunVN()
{
	isOpen = false;
}

//����ȷ��������
KuiPlayerSelFunVN * KuiPlayerSelFunVN::create(char* strNpcName, int nSelIndex, int nRelation, CCObject * callbackListener, SEL_CallFuncN callfun)
{
	if (nSelIndex<=0 || nSelIndex>=MAX_NPC) return NULL;

	KuiPlayerSelFunVN *popLayer = new KuiPlayerSelFunVN();
	if (popLayer && popLayer->init()) 
	{ 
		popLayer->autorelease();
		//return pRet;
	}
	else
	{
		if  (popLayer)
		{
			delete popLayer;
			popLayer = NULL;
			return NULL;
		}
	}
	if  (!popLayer) return NULL;

	popLayer->__nSelnRelation = nRelation;
	popLayer->__nSelIndex = nSelIndex;  //��ִ�нű����� kind  ���ǲ�ִ�нű�
	t_sprintf(popLayer->nRoleName, "%s", strNpcName);
	popLayer->addDialogData();
	//���ð�ť
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiPlayerSelFunVN::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	//���ģ̬����?
	winSize = CCDirector::sharedDirector()->getWinSize();

	ccColor4B color = ccc4(112, 128, 144, 0);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//��ɫ��
	

	CCSpriteFrame* nPic_frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("KuiPlayerSelFun/selplayeritem.png");
	CCSprite* nPic = CCSprite::createWithSpriteFrame(nPic_frame);
	m_size   = nPic->getContentSize();
	nPic->setPosition(ccp(m_size.width/2,m_size.height/2));
	colorLayer->addChild(nPic);
	colorLayer->setContentSize(m_size);//���úʹ��ڵĴ�С
	ParentNode_ItemEx = colorLayer;
	this->addChild(colorLayer);
	//��ñ���ͼƬ�Ĵ��?
	colorLayer->setPosition(ccp(visibleSize.width-350+origin.x, visibleSize.height-150+origin.y));
	m_origin = colorLayer->getPosition();
	//����������Ӧ
	this->setTouchEnabled(true);
	this->scheduleUpdate();                                       //���ú���
	this->setTouchMode(kCCTouchesOneByOne);   //��ֹ��㴥��?
	return true;
}

void KuiPlayerSelFunVN::addDialogData()
{
	if  (!g_pCoreShell) return;
	
	m_pMainLayer = Layer::create();
	m_pMainLayer->setVisible(false);
	ParentNode_ItemEx->addChild(m_pMainLayer,1);
	
	char nPngFilePath[128] = { 0 };
	
	CCSpriteFrame* ShowAvatar_frame = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("KuiPlayerSelFun/0-0.png");
	ShowAvatar = CCSprite::createWithSpriteFrame(ShowAvatar_frame);
	ShowAvatar->setScale(0.5f); 
	ShowAvatar->setAnchorPoint(ccp(0, 0));
	ShowAvatar->setPosition(ccp(5, 20));
	ParentNode_ItemEx->addChild(ShowAvatar, 1);	 
	
	pRoleNameLabel = Label::createWithBMFont("fonts/font_12.fnt", "Tên nhân vật", kCCTextAlignmentCenter);
	pRoleNameLabel->setColor(ccGREEN);
	pRoleNameLabel->setAnchorPoint(ccp(0.5, 0));
	pRoleNameLabel->setPosition(ccp(m_pMainLayer->getPositionX() + 100, m_pMainLayer->getPositionY() + 45)); 
	ParentNode_ItemEx->addChild(pRoleNameLabel, 1);
	
	pRoleLevelLabel = Label::createWithBMFont("fonts/font_14.fnt", "0", kCCTextAlignmentCenter);
	pRoleLevelLabel->setColor(ccYELLOW);
	pRoleLevelLabel->setAnchorPoint(ccp(0.5, 0));
	pRoleLevelLabel->setPosition(ccp(m_pMainLayer->getPositionX() + 24, m_pMainLayer->getPositionY() + 5)); 
	ParentNode_ItemEx->addChild(pRoleLevelLabel, 1);


	t_sprintf(nPngFilePath, "%s", "KuiPlayerSelFun/selplayer_life.png");
	CCSpriteFrame* pCurText = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(nPngFilePath);
	if (pCurText)
	{
		plife_spr = CCSprite::createWithSpriteFrame(pCurText);
		plife_spr->setAnchorPoint(ccp(0, 0));
		plife_spr->setPosition(ccp(47, 26));
		ParentNode_ItemEx->addChild(plife_spr, 1);

		//plifeLabel = LabelTTF::create("0/0", _language_FontPath, 13);
		plifeLabel = Label::createWithBMFont("fonts/font_12.fnt", "0/0");
		plifeLabel->setPosition(ccp(plife_spr->getPosition().x + plife_spr->getContentSize().width/2, 26 + 6));
		ParentNode_ItemEx->addChild(plifeLabel, 1);
	}
	
}

//��ʼ��
void KuiPlayerSelFunVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	pPlayerMenu = CCMenu::create();
	pPlayerMenu->setVisible(false);
	//__nSelnRelation = 0;
	ParentNode_ItemEx->addChild(pPlayerMenu);
}

bool KuiPlayerSelFunVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCPoint location = pTouch->getLocation();//Ŀ�ĵ�����?��Ļ�����?
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);


	if (rect.containsPoint(point))//����ڷ�Χ��?�Ϳ����϶�
	{
		if (pPlayerMenu->isVisible())
			PlayerItemTurn(false);
		else
			PlayerItemTurn(true);
		return true;
	}
	//okCallBackFunc(NULL);
	return false;
}

void KuiPlayerSelFunVN::playerItemChatCallback(CCObject* pSender)
{
	char nTempName[64];
	ZeroMemory(nTempName, sizeof(nTempName));
	t_sprintf(nTempName, "%s%s%s", "/", translate(nRoleName).c_str(), ": "); //fix by tuanln VH ten nhan vat khi bam tan gau khi bam vao player khac
	if (g_GameWorld)
		//g_GameWorld->setchatInputText(translate(U2V(nTempName).c_str()).c_str());
		g_GameWorld->setchatInputText(nTempName);

	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemFriendCallback(CCObject* pSender)
{
	//Old add friend request
	/*CHAT_APPLY_ADD_FRIEND_COMMAND sAdd;

	sAdd.ProtocolType = c2s_chatapplyaddfriend;
	sAdd.m_dwTargetNpcID = Npc[__nSelIndex].m_dwID;
	sAdd.m_wLength = sizeof(sAdd) - 1;
	if (g_pClient)
		g_pClient->SendPackToServer(&sAdd, sAdd.m_wLength + 1);*/

	g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_INVITE, (unsigned long)Npc[__nSelIndex].Name, 0);

	/*KSystemMessage	sMsg;
	t_sprintf(sMsg.szMessage, strCoreInfo[MSG_CHAT_APPLY_ADD_FRIEND].c_str(), __nSelIndex);
	sMsg.eType = SMT_NORMAL;
	sMsg.byConfirmType = SMCT_NONE;
	sMsg.byPriority = 0;
	sMsg.byParamSize = 0;
	sMsg.nMsgLen = strlen(sMsg.szMessage);
	CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned int)&sMsg, 0);
	*/
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemBlackListCallback(CCObject* pSender)
{
	g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_BLACKLIST, (unsigned long)Npc[__nSelIndex].Name, (long)&BLACKLIST_UNITNAME);
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemInviteTeamCallback(CCObject* pSender)
{
	KUiPlayerItem SelectPlayer;
	strncpy(SelectPlayer.Name, Npc[__nSelIndex].Name, NAME_LENGHT);
	SelectPlayer.nIndex = Npc[__nSelIndex].m_Index;
	SelectPlayer.uId = Npc[__nSelIndex].m_dwID;
	SelectPlayer.nData = Npc[__nSelIndex].GetMenuState();

	if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag)
	{
		if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFigure == TEAM_CAPTAIN)
		{
			g_pCoreShell->TeamOperation(TEAM_OI_INVITE, (long)(&SelectPlayer), 0);
		}
	}
	else
	{
		g_pCoreShell->TeamOperation(TEAM_OI_CREATE, 0, 0);
		g_pCoreShell->TeamOperation(TEAM_OI_INVITE, (long)(&SelectPlayer), 0);
	}
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemTeamCallback(CCObject* pSender)
{
	int num = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentCamp, i = 0;
	//g_pCoreShell->__ApplyAddTeam(SelectPlayer.nIndex);
	/*KUiTeamItem* pTeam = NpcSet.GetAroundOpenCaptain(num);
	bool isCap = false;
	while (i < num)
	{
		if (pTeam[i].Leader.nIndex == SelectPlayer.nIndex)
		{
			isCap = true;
			break;
		}
		i++;
	}
	if (isCap)
		g_pCoreShell->__ApplyAddTeam(SelectPlayer.nIndex);*/


		/*if(Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag && Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFigure == TEAM_CAPTAIN)
			g_pCoreShell->TeamOperation(TEAM_OI_INVITE,	(unsigned int)(SelectPlayer.nIndex),0);*/
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemFollowCallback(CCObject* pSender)
{
	int x1, y1, mapID1;
	int x2, y2, mapID2;
	Npc[__nSelIndex].GetMpsPos(&x1, &y1, &mapID1);
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&x2, &y2, &mapID2);
	int distance = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);

	if (strcmp(Npc[__nSelIndex].Name, Npc[__nSelIndex].Name) == 0 && distance < 1024 * 1024 && mapID1 == mapID2)
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = __nSelIndex;


	pPlayerMenu->setVisible(false);
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemInfoCallback(CCObject* pSender)
{
	g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERITEM, 0, __nSelIndex);//XEM trang bi
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemSellCallback(CCObject* pSender)
{
    CCLOG("VIEW ITEM SELL 195");//
    g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM,0,__nSelIndex);
    
    PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemBangCallback(CCObject* pSender)
{
	/*if (Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag)
	{
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInviteTong(Npc[__nSelIndex].m_dwID);
	}
	else
	{
		Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyAddTong(Npc[__nSelIndex].m_dwID);
	}
	*/
	KTongOperationParam Param;
	KTongMemberItem Players;
	memset(&Players, 0, sizeof(KTongMemberItem));
	memset(&Param, 0, sizeof(KTongOperationParam));

	if (Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag)
		Param.eOper = TONG_ACTION_INVITE;
	else
		Param.eOper = TONG_ACTION_APPLY;

	Param.nData[0] = Npc[__nSelIndex].m_nFigure;
	Param.nData[1] = __nSelIndex;

	strcpy(Players.Name, Npc[__nSelIndex].Name);
	g_pCoreShell->TongOperation(GTOI_TONG_ACTION, (unsigned long)&Param, (long)&Players);
	
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemPkCallback(CCObject* pSender)
{
	g_pCoreShell->OperationRequest(GOI_REVENGE_SOMEONE, 0, __nSelIndex);
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::playerItemTradeCallback(CCObject* pSender)
{
	g_pCoreShell->TradeApplyStart(__nSelIndex);
	PlayerItemTurn(false);
}
void KuiPlayerSelFunVN::PlayerItemTurn(bool visible)
{
	if (!visible)
	{
		pPlayerMenu->setVisible(false);
		return;
	}
	
	CCMenuItemImage* pPlayerItem;
	CCMenuItemImage* pPlayerItemChat;
	CCMenuItemImage* pPlayerItemFriend;
	CCMenuItemImage* pPlayerItemTeam;
	CCMenuItemImage* pPlayerItemApplyTeam;
	CCMenuItemImage* pPlayerItemFollow;
	CCMenuItemImage* pPlayerItemInfo;
    CCMenuItemImage* pPlayerItemSell;
	CCMenuItemImage* pPlayerItemBang;
	CCMenuItemImage* pPlayerItemPk;
	CCMenuItemImage* pPlayerItemTrade;
	CCMenuItemImage* pPlayerClose;
	CCMenuItemImage* pPlayerBlackList;

	char nSprName[128];
	int m_nWidth, m_nHeight, nFrams;
	t_sprintf(nSprName, "\\ui\\btn\\tanngau.spr");
	g_StrLower(nSprName);
	CCTexture2D* pChatTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pChatTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemChat = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemChatCallback));


	}

	t_sprintf(nSprName, "\\ui\\btn\\haohuu.spr");
	g_StrLower(nSprName);
	CCTexture2D* pFriendTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pFriendTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemFriend = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemFriendCallback));
	}

	t_sprintf(nSprName, "\\ui\\btn\\todoi.spr");
	g_StrLower(nSprName);
	CCTexture2D* pTeamTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTeamTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemTeam = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemInviteTeamCallback));
	}

	t_sprintf(nSprName, "\\ui\\btn\\xintodoi.spr");
	g_StrLower(nSprName);
	CCTexture2D* pApplyTeamTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pApplyTeamTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemApplyTeam = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemTeamCallback));
	}

	t_sprintf(nSprName, "\\ui\\btn\\theosau.spr");
	g_StrLower(nSprName);
	CCTexture2D* pFollowTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pFollowTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemFollow = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemFollowCallback));
	}
    //xem tin tuc trang bi nhan vat
	t_sprintf(nSprName, "\\ui\\btn\\tintuc.spr");
	g_StrLower(nSprName);
	CCTexture2D* pInfoTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pInfoTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemInfo = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemInfoCallback));
        
        
	}

	t_sprintf(nSprName, "\\ui\\btn\\vaobang.spr");
	g_StrLower(nSprName);
	CCTexture2D* pBangTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pBangTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemBang = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemBangCallback));
	}

	t_sprintf(nSprName, "\\ui\\btn\\cuusat.spr");
	g_StrLower(nSprName);
	CCTexture2D* pPkTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pPkTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemPk = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemPkCallback));
	}

	t_sprintf(nSprName, "\\ui\\btn\\giaodich.spr");
	g_StrLower(nSprName);
	CCTexture2D* pTraTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTraTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pPlayerItemTrade = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemTradeCallback));
	}

	t_sprintf(nSprName, "\\ui\\btn\\dong.spr");
	g_StrLower(nSprName);
	CCTexture2D* pCloseTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pTraTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		/*t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

		pPlayerClose = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			NULL,
			NULL, this, menu_selector(KuiPlayerSelFunVN::okCallBackFunc));
	}

	t_sprintf(nSprName, "\\ui\\btn\\blacklist.spr");
	g_StrLower(nSprName);
	CCTexture2D* pBackListTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pBackListTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		/*t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);*/

		pPlayerBlackList = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			NULL,
			NULL, this, menu_selector(KuiPlayerSelFunVN::playerItemBlackListCallback));
	}

	pPlayerMenu->setVisible(true);
	pPlayerMenu->removeAllChildrenWithCleanup(true);

	if (Npc[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx].m_Kind != 1)
	{
		pPlayerMenu->addChild(pPlayerClose);
		pPlayerMenu->alignItemsVerticallyWithPadding(5);
		pPlayerMenu->setPosition(ccp(pPlayerClose->getContentSize().width / 2 - 5, 5 - (pPlayerClose->getContentSize().height + 5) / 2 * pPlayerMenu->getChildrenCount()));
		return;
	}

	pPlayerMenu->addChild(pPlayerItemChat);


	int x1, y1, mapID1;
	int x2, y2, mapID2;
	Npc[__nSelIndex].GetMpsPos(&x1, &y1, &mapID1);
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&x2, &y2, &mapID2);
	int distance = (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);

	if (distance < 1024 * 1024 && mapID1 == mapID2)
	{
		pPlayerMenu->addChild(pPlayerItemFriend);

		if (!Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag)
		{
			int num = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentCamp, j = 0;
			//g_pCoreShell->__ApplyAddTeam(SelectPlayer.nIndex);
			//KUiTeamItem* pTeam = NpcSet.GetAroundOpenCaptain(num);
			bool isCap = false;
			/*while (j < num)
			{
				if (pTeam[j].Leader.nIndex == SelectPlayer.nIndex)
				{
					isCap = true;
					break;
				}
				j++;
			}*/
			if (isCap)
			{
				pPlayerMenu->addChild(pPlayerItemApplyTeam);
			}
			else
			{
				pPlayerMenu->addChild(pPlayerItemTeam);
			}
		}
		else
		{
			if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFigure == TEAM_CAPTAIN)
			{
				pPlayerMenu->addChild(pPlayerItemTeam);
			}
		}

		pPlayerMenu->addChild(pPlayerItemFollow);
		pPlayerMenu->addChild(pPlayerItemInfo);
        //pPlayerMenu->addChild(pPlayerItemSell);//add by khanh

		if (Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag && ((Npc[__nSelIndex].m_nFigure < 0) || !Npc[__nSelIndex].TongName[0]))
		{
			switch (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nFigure)
			{
			case enumTONG_FIGURE_MANAGER:
			case enumTONG_FIGURE_DIRECTOR:
			case enumTONG_FIGURE_MASTER:
				pPlayerMenu->addChild(pPlayerItemBang);
				break;
			default:
				break;
			}
		}
		else
		{
			if (!Player[CLIENT_PLAYER_INDEX].m_cTong.m_nFlag && ((Npc[__nSelIndex].m_nFigure >= 0) && Npc[__nSelIndex].TongName[0]))
			{
				switch (Npc[__nSelIndex].m_nFigure)
				{
				case enumTONG_FIGURE_MANAGER:
				case enumTONG_FIGURE_DIRECTOR:
				case enumTONG_FIGURE_MASTER:
					pPlayerMenu->addChild(pPlayerItemBang);

					break;
				default:
					break;
				}
			}
		}

		pPlayerMenu->addChild(pPlayerItemPk);

		if (__nSelIndex != 0)
		{
			if (Npc[__nSelIndex].GetMenuState() == PLAYER_MENU_STATE_TRADEOPEN)
				pPlayerMenu->addChild(pPlayerItemTrade);
		}
	}
	pPlayerMenu->addChild(pPlayerBlackList);
	pPlayerMenu->addChild(pPlayerClose);
	pPlayerMenu->alignItemsVerticallyWithPadding(5);
	pPlayerMenu->setPosition(ccp(pPlayerClose->getContentSize().width / 2 - 5, 5 - (pPlayerClose->getContentSize().height + 5) / 2 * pPlayerMenu->getChildrenCount()));
}

void KuiPlayerSelFunVN::okCallBackFunc(CCObject * pSender)
{
	if (g_pCoreShell)
	{

	}
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//����tag���ڵ��ò���Ի�ȡ��?
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

void KuiPlayerSelFunVN::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("����ѭ��","draw");
}


void KuiPlayerSelFunVN::update(float delta)
{
	//sel info player or npc
	if (g_pCoreShell)
	{	//m_Series m_nSex
		float nTempScalX = 0;
		char nTempStr[64];
		int	nNpcIdx = 1,m_dwNpcID = 1;
		int m_nPeapleIdx = 0;
		char nkey[32];
		KUiPlayerItem SelectPlayer;
		if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx > 0)
		{
			m_dwNpcID = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx; 
		}
		else
		{
			m_dwNpcID = 0; 
		}
			SelectPlayer.uId = m_dwNpcID;
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx > 0)
			{
				nNpcIdx = m_dwNpcID;
			}
			else
			{
				nNpcIdx = NpcSet.SearchID(m_dwNpcID);
			} 
			
			if (nNpcIdx > 0)
			{
				//ParentNode_ItemEx->setVisible(true);
				SelectPlayer.nIndex = nNpcIdx;
				pRoleNameLabel->setString(translate(Npc[nNpcIdx].Name).c_str());
				if (pRoleLevelLabel)
				{
					t_sprintf(nkey,"%d",Npc[nNpcIdx].m_Level);
					pRoleLevelLabel->setString(nkey);
				}
				float nCurLife    = Npc[nNpcIdx].m_CurrentLife;
				float nCurMaxLife = Npc[nNpcIdx].m_CurrentLifeMax; 
				
				if (plife_spr)
				{
					nTempScalX = nCurLife / nCurMaxLife;
					if (nTempScalX > 1)
						nTempScalX = 1;
					if (nTempScalX < 0)
						nTempScalX = 0;
					plife_spr->setScaleX(nTempScalX);
				}
				if (plifeLabel)
				{
					t_sprintf(nTempStr, "%d/%d", (int)nCurLife, (int)nCurMaxLife);//,100*nTempScalX,"%%"
					plifeLabel->setString(nTempStr);
				}
				
				if (Npc[nNpcIdx].m_Kind==kind_player)
				{
					char npngFilePath[64] = {0};
					t_sprintf(npngFilePath, "KuiPlayerSelFun/%d-%d.png", Npc[nNpcIdx].m_Series, Npc[nNpcIdx].m_nSex);
					if (ShowAvatar) 
					{
						CCSpriteFrame* loadcachespite = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(npngFilePath);
						if (loadcachespite)
						{
							ShowAvatar->setScale(0.5f);
							ShowAvatar->setSpriteFrame(loadcachespite);
							ShowAvatar->setPosition(ShowAvatar->getPosition());
							ShowAvatar->setAnchorPoint(ShowAvatar->getAnchorPoint());
						}
					}
				}
				else
				{
					char npngFilePath[64] = {0};
					t_sprintf(npngFilePath, "KuiPlayerSelFun/series-%d.png", Npc[nNpcIdx].m_Series);
					if (ShowAvatar) 
					{
						CCSpriteFrame* loadcachespite = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(npngFilePath);
						if (loadcachespite)
						{
							ShowAvatar->setSpriteFrame(loadcachespite);
							ShowAvatar->setScale(1.9f);
							ShowAvatar->setPosition(ShowAvatar->getPosition());
							ShowAvatar->setAnchorPoint(ShowAvatar->getAnchorPoint());
						}
					}
				}
			}
			else
			{
					//ParentNode_ItemEx->setVisible(false);
					//__nSelnRelation = 0;
					SelectPlayer.nIndex = 0;
					SelectPlayer.Name[0] = 0;
					SelectPlayer.nData = 0;
			}
	}

}