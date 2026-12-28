#include <engine/KbugInfo.h>
#include <gamecore/KCore.h>
#include <engine/CXmlStream.h>
#include <gamecore/KBuySell.h>
#include "KuiDynamicShopVN.h"
//#include <gameui/KuigetStringInUI.h>
#include <vn/gameui/KuigetStringVN.h>
#include <gamecore/KItem.h>
#include <gamecore/KNpc.h>
#include <gamecore/KPlayer.h>
#include <gameui/KuiItemdesc.h>
#include <vn/gamescence/KgameWorldVN.h>


extern iCoreShell* g_pCoreShell;
#include <list>

USING_NS_CC;
//����ȷ��������
KuiDynamicShopVN * KuiDynamicShopVN::create(BuySellInfo* pBSinfo,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiDynamicShopVN* popLayer = KuiDynamicShopVN::create();
	//popLayer->setTitle(title);
	popLayer->m_CurShopIdx = 0;//nshopIdx;
	if (pBSinfo)
	   popLayer->m_pBSinfo = *pBSinfo;

	popLayer->addDialoaData();
	//���ð�ť
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiDynamicShopVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));

	//t_sprintf(nSprName, "%s", "\\ui\\dynamicshop\\dynamicshop_bg.spr");
	t_sprintf(nSprName, "%s", "\\spr\\ui3\\uidynamicshop\\main1.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return false;
	
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp((origin.x + visibleSize.width) / 2, origin.y + visibleSize.height / 2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak = m_origin = spriteBox->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();                  
	this->setTouchMode(kCCTouchesOneByOne);   
	return true;
}

void KuiDynamicShopVN::addDialoaData()
{
	if (!g_pCoreShell) return;

	//Left=24
	//Top=72
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO, 192, 0);

	m_StartPos.x = 60;
	m_StartPos.y = 166;

	m_pLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pLayer);

	pMoneyLabel = Label::create(translate(strCoreInfo["G_STRING_XU_MARKET"].c_str()).c_str(), _language_FontPath, __FontSize);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0, 0.5));
	pMoneyLabel->setPosition(ccp(25, 434));
	pMoneyLabel->setColor(Color3B::YELLOW);
	pMoneyLabel->enableOutline(Color4B::BLACK, 1);	
	ParentNode_ItemEx->addChild(pMoneyLabel, 1); 

	pXuLabel = Label::create("", _language_FontPath, __FontSize);//Arial
	pXuLabel->setAnchorPoint(ccp(0, 0.5));
	pXuLabel->setPosition(ccp(105, 434));
	pXuLabel->setColor(Color3B::RED);
	pXuLabel->enableOutline(Color4B::BLACK, 1);	
	ParentNode_ItemEx->addChild(pXuLabel,1);

	m_CurPageText = Label::create("", _language_FontPath, __FontSize);//Arial
	m_CurPageText->setAnchorPoint(ccp(0, 0.5));
	m_CurPageText->setPosition(ccp(60, 128));
	m_CurPageText->setColor(Color3B::YELLOW);
	m_CurPageText->enableOutline(Color4B::BLACK, 1);	
	ParentNode_ItemEx->addChild(m_CurPageText, 1);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0, 0));
	ItemNode->setPosition(ccp(0, 0));
	ParentNode_ItemEx->addChild(ItemNode, 1);

	//ccColor4B color = ccc4(112, 128, 144, 150);
	//colorLayer = CCLayerColor::create(color);//��ɫ��
	//colorLayer->setPosition(CCPointMake(0,0));
	//colorLayer->setContentSize(CCSizeMake(0,0));//���úʹ��ڵĴ�С
	//ParentNode_ItemEx->addChild(colorLayer,1000);

	//UpdateData(m_pBSinfo.m_nBuyIdx);

}

//����ȷ��ȡ����ť,���������ò���󣬵��ò�ص�����
void KuiDynamicShopVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO, 192, 0);
	//
	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	ZeroMemory(nSprName, sizeof(nSprName));

	ZeroMemory(nSprName, sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\买卖\\商店界面\\分页按钮.spr");//fix by tuanln 61-18
    //t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\btn\\btn_check_vn.spr");
    //t_sprintf(nSprName, "%s", "\\ui\\task\\btn_cancel_small.spr");
    //t_sprintf(nSprName,"%s", "\\test\\btn_kytrancac.spr");//
    t_sprintf(nSprName,"%s", "\\spr\\ui3\\uidynamicshop\\menu.spr");//	
	g_StrLower(nSprName);
    //m_nWidth = 61;
    //m_nHeight = 18;
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    //bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (bgCur == NULL)
    {
        CCLOG("btn KuiDynamicShop.cpp Null 135");
        return;
    } 
		
	CCTexture2D* check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    if (bgCur == NULL)
    {
        CCLOG("btn KuiDynamicShop.cpp Null 143");
        return;
    }
	CCTexture2D* check_btn_active = bgCur;

	float nTempFontSize = 16;
	float nOffsetX = 75;
	float nOffsetY = 66;
	KTabFile	cTabFile;
	if (!cTabFile.Load("\\settings\\Marketshop\\type.txt"))//Marketshop \\settings\\Marketshop
		return;
	int nTypeCount;
	nTypeCount = cTabFile.GetHeight() - 1;	//5
	m_nSellTypeCount = nTypeCount;
	for (int i = 0; i < nTypeCount; i++)	 //0 1 2 3 =2 3 4 5
	{
		if (i > MAX_DYNANMIC_PAGETAB)
			break;
		char szName[80] = { 0 };
		ZeroMemory(szName, sizeof(szName));
		int   nShopIdx = -1;
		cTabFile.GetString(i + 2, "shopname", "", szName, sizeof(szName));
		//m_pSelf->m_SellType[i].SetLabel(szName);	//�̳�����
		cTabFile.GetInteger(i + 2, "shopid", -1, &nShopIdx);
		m_nCurrentShopId[i] = nShopIdx;    //�̵�Idx

		btnPageBox[i] = Button::create();
		btnPageBox[i]->setTouchEnabled(true);
		btnPageBox[i]->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
		//btnPageBox[i]->setScale(1.2);
		//btnPageBox[i]->setSize(Size(110, 27));
		btnPageBox[i]->setTitleFontSize(nTempFontSize);
		btnPageBox[i]->setTitleText(translate(szName).c_str());
		//btnPageBox_1->setAnchorPoint(ccp(0,0));
		if (i == 0)
			btnPageBox[i]->setPosition(ccp(nOffsetX + check_btn_normal->getContentSize().width * i, m_size.height - nOffsetY));
		else
		{
			if (i >= 7)
			{
				nOffsetY += 20;

				if (i == 7)
					btnPageBox[i]->setPosition(ccp(nOffsetX + check_btn_normal->getContentSize().width * (i - 6), m_size.height - nOffsetY));
				else
					btnPageBox[i]->setPosition(ccp((nOffsetX + check_btn_normal->getContentSize().width + 2) * (i - 6), m_size.height - nOffsetY));
			}
			else
				btnPageBox[i]->setPosition(ccp(nOffsetX + (check_btn_normal->getContentSize().width + 2) * i, m_size.height - nOffsetY));
		}
		btnPageBox[i]->setTag(i + 1);
		btnPageBox[i]->addTouchEventListener(this, toucheventselector(KuiDynamicShopVN::touchPageBtnEvent));
		m_pLayer->addChild(btnPageBox[i]);
	}

	cTabFile.Clear();
	m_CurShopIdx = m_nCurrentShopId[0];

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\dynamicshop\\btn_close.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiDynamicShopVN::closeCallBackFunc));
	closeConfirm->setPosition(ccp(m_size.width / 2, 15));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName,"%s", "\\ui\\dynamicshop\\btn_card.spr");//"\\Spr\\Ui3\\����\\������壭��.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_card_normal = CCSprite::createWithTexture(bgCur);
	//sprite_back_normal->setScaleX(2.0);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_card_select = CCSprite::createWithTexture(bgCur);
	//sprite_back_select->setScaleX(2.0);
	CCMenuItemSprite* cardConfirm = CCMenuItemSprite::create(sprite_card_normal, sprite_card_select, this, menu_selector(KuiDynamicShopVN::CardCallBackFunc));
	cardConfirm->setPosition(ccp(82, 455));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\dynamicshop\\btn_prev.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_back_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_back_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* backConfirm = CCMenuItemSprite::create(sprite_back_normal, sprite_back_select, this, menu_selector(KuiDynamicShopVN::backCallBackFunc));
	backConfirm->setPosition(ccp(440, 432));
	
	m_CurPageText->setPosition(ccp(backConfirm->getPosition().x + (backConfirm->getContentSize().width/2)+10, backConfirm->getPosition().y));


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\dynamicshop\\btn_next.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_next_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_next_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* nextConfirm = CCMenuItemSprite::create(sprite_next_normal, sprite_next_select, this, menu_selector(KuiDynamicShopVN::nextCallBackFunc));
	nextConfirm->setPosition(ccp(580, 432)); 
	
	CCMenu* menu = CCMenu::create(closeConfirm, backConfirm, nextConfirm, NULL);//, cardConfirm
	menu->setPosition(ccp(0, 0));
	ParentNode_ItemEx->addChild(menu);         //�ӵ�������

	if (m_pBSinfo.m_nBuyIdx < 0)
		m_pBSinfo.m_nBuyIdx = 0;

	SellSortChange(m_pBSinfo.m_nBuyIdx);

	//if (g_GameWorld)//�����������Ĵ���
		//g_GameWorld->setchatDelegate(false);
}

void KuiDynamicShopVN::buyCallBackFunc(CCObject* pSender)
{
	if (m_buyPadIsOpen)
		return;

	CCMenuItemSprite* btn = (CCMenuItemSprite*)pSender;
	m_selItemIndex = btn->getTag();
	if (m_selItemIndex < 0)//if  (m_selItemIndex<0)
	{
		//CCMessageBox(strClientInfo["MissItem"].c_str(),strCoreInfo[MESSAGE_SYSTEM_TONGZHI_HEAD].c_str());
		return;
	}

	char temp[1024];
	//const char* szShop = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_9);
	t_sprintf(temp, "%s", translate(strCoreInfo["ITEM_DESC_QUANTITY"].c_str()).c_str());//fix by tuanln //t_sprintf(temp, "%s", translate(strCoreInfo["ITEM_DESC_QUANTITY"].c_str()).c_str() );
    //CCLOG("KuiDyShopVN: %s", temp);
	CCLayer* savemonyLayer = KuigetStringVN::create(temp, 1, 999, NULL, NULL, 1, this, callfuncN_selector(KuiDynamicShopVN::closeBuyPadCallback), 1);
    savemonyLayer->setScale(1.3);
    m_buyPadIsOpen = true;
	this->addChild(savemonyLayer, ORDER_COUNT, 1005);
}

void KuiDynamicShopVN::closeBuyPadCallback(CCNode* pNode)
{
	if (pNode)
	{
		int  nCount = 1;

		KUiDraggedObject* pItem = (KUiDraggedObject*)&m_pObjsList[m_selItemIndex];
		if (pItem)
		{
			KUiObjAtContRegion	Obj;
			Obj.Obj.uGenre = pItem->uGenre;
			Obj.Obj.uId = pItem->uId;
			Obj.Region.h = pItem->DataX;
			Obj.Region.v = pItem->DataY;
			Obj.Region.Width = pItem->DataW;
			Obj.Region.Height = pItem->DataH;
			Obj.eContainer = UOC_NPC_SHOP;
			char nTempStr[64];
			t_sprintf(nTempStr, pNode->GetTagbyKey().c_str());
			nCount = g_Atoui(nTempStr);

			if (nCount <= 0)
				nCount = 1;

            if (Player[CLIENT_PLAYER_INDEX].m_CUnlocked == '\0') 
			{
                // Gán giá trị cho m_CUnlocked nếu nó là null
                Player[CLIENT_PLAYER_INDEX].m_CUnlocked = '1';
            }
            else 
			{
                if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW) 
				{
                    Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
                    return;
                }
            }

			if (g_pCoreShell)
            {
                CCLOG("GOI_TRADE_NPC_BUY nCount: %d", nCount);
                g_pCoreShell->OperationRequest(GOI_TRADE_NPC_BUY, (long)(&Obj), nCount);
            }
				
		}
	}
	m_buyPadIsOpen = false;
}

void KuiDynamicShopVN::CardCallBackFunc(CCObject* pSender)
{

}

string KuiDynamicShopVN::MoneyDescType(int nSeries)
{
	switch (nSeries)
	{
	case moneyunit_money:
	case moneyunit_moneya:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_3);

	case moneyunit_xu:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_4);

	case moneyunit_fuyuan:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_9);

	case moneyunit_repute:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_10);

	case moneyunit_expoint: //vinh du
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_11);

	case moneyunit_jifen: //tich luy
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_12);
		/*case moneyunit_battle:
			return "Tich luy:"*/

	}
	return "None";
}

int KuiDynamicShopVN::AddObject(KUiDraggedObject* pObject, int nItemIndex)
{
	if (!pObject)
	{
		for (int i = 0; i < nItemIndex; ++i)
		{
			char nItemSprPath[256];
			g_StrLower(nItemSprPath);
			int m_nWidth, m_nHeight, nFrams;
			CCTexture2D* bgCur = NULL;
			SPRFRAMSINFO nSprInfo;
			ZeroMemory(&nSprInfo, sizeof(nSprInfo));

			t_sprintf(nItemSprPath, "\\spr\\ui3\\uidynamicshop\\cell.spr");
			g_StrLower(nItemSprPath);
			ZeroMemory(&nSprInfo, sizeof(nSprInfo));

			bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
			if (bgCur == NULL)
				return false;

			//int nX = (m_nCurrentCount + i) / 4;
			//int nY = (m_nCurrentCount + i) % 4;//xep do tu doc -> ngang

			int nX = (m_nCurrentCount + i) % 3;
			int nY = (m_nCurrentCount + i) / 3;//xep do tu ngang -> doc

			int nCurX = m_StartPos.x + nX * ITEM_BG_SIZE_X + ITEM_BG_SIZE_X / 4 + 14;
			int nCurY = m_StartPos.y - (ITEM_BG_SIZE_Y + 1) + nY * ITEM_BG_SIZE_Y + ITEM_BG_SIZE_Y;
			CCSprite* sprite_bg_cell = CCSprite::createWithTexture(bgCur);
			sprite_bg_cell->setPosition(ccp(nCurX, m_size.height - nCurY));
			ItemNode->addChild(sprite_bg_cell, -1);
		}
		return false;
	}
	

	//for (int i = 0; i < nCount; ++i)
//	{
		int nIndex = BuySell.GetItemIndex(m_CurShopIdx, pObject->uId);
		KItem* pItem = BuySell.GetItemidx(nIndex);

		if (pItem == NULL) return false;

		if (!pItem->GetIsSHow()) //如果是不显示的
		{
			int _npcLevel = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Level;
			bool isShow = false;
			int _Genre = pItem->GetGenre();
			int _Detail = pItem->GetDetailType();
			int _Particular = pItem->GetParticular();

			if (_npcLevel >= 120 && _npcLevel < 150)
			{//显示 120技能书 和 大剩
				if (_Genre == item_mine && _Detail == 1 && (_Particular == 1127 || _Particular == 1642))
					isShow = true; //设置显示 120技能和大剩

			}
			else if (_npcLevel >= 150)
			{//显示 120技能书 和 大剩 150技能书 和 大剩
				if (_Genre == item_mine && _Detail == 1 && (_Particular == 1127 || _Particular == 1642 || _Particular == 1644 || _Particular == 1645))
					isShow = true; //设置显示 120技能和大剩 150技能和大剩
			}

			if (!isShow && !Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_isGm)
			{
				char nItemSprPath[128];
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				int m_nWidth, m_nHeight, nFrams;

				KUiDraggedObject no;
				no.uGenre = pObject->uGenre;
				no.uId = pObject->uId;
				no.DataX = pObject->DataX;
				no.DataY = pObject->DataY;
				no.DataW = pObject->DataW;
				no.DataH = pObject->DataH;

				t_sprintf(nItemSprPath, "\\spr\\ui3\\uidynamicshop\\cell.spr");
				g_StrLower(nItemSprPath);
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));

				CCTexture2D* bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return false;

				//nCurX = m_StartPos.x + no.DataX * ITEM_BG_SIZE_X + ITEM_BG_SIZE_X/4 + 14;
				//nCurY = m_StartPos.y  - (ITEM_BG_SIZE_Y+1) + no.DataY * ITEM_BG_SIZE_Y + ITEM_BG_SIZE_Y;//xep do tu doc -> ngang

				int nCurX = m_StartPos.x + no.DataY * ITEM_BG_SIZE_X + ITEM_BG_SIZE_X / 4 + 14;
				int nCurY = m_StartPos.y - (ITEM_BG_SIZE_Y + 1) + no.DataX * ITEM_BG_SIZE_Y + ITEM_BG_SIZE_Y;//xep do tu ngang -> doc

				CCSprite* sprite_bg_cell = CCSprite::createWithTexture(bgCur);
				sprite_bg_cell->setPosition(ccp(nCurX, m_size.height - nCurY));
				ItemNode->addChild(sprite_bg_cell, -1);
				//continue;
			}
		}

		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId = pObject->uId;
		no.DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
		no.DataY = pObject->DataY;     //包袱中的起点Y位置
		no.DataW = pObject->DataW;     //物品的高度(占用了多少个格子)
		no.DataH = pObject->DataH;     //物品的宽度(占用了多少个格子)
		if (pItem)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
			if (pItem->GetImagePath())
				t_sprintf(nItemSprPath, "%s", pItem->GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
			if (nItemSprPath[0])
				//if  (pItem->GetImagePath())
			{
				//t_sprintf(nItemSprPath,"%s",pItem->GetImagePath());
				g_StrLower(nItemSprPath);
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return false;
				char nItemKey[32];
				ZeroMemory(&nItemKey, sizeof(nItemKey));
				t_sprintf(nItemKey, "item_%u", nIndex + 1);
				std::string nKey = nItemKey;
				CCSprite* nItemSpr = (CCSprite*)ItemNode->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					nItemSpr->setTagbyKey(nKey);				

					Size n_TempS = nItemSpr->getContentSize();
					Size m_ItemSize = Size(ITEM_CELL_SIZE, ITEM_CELL_SIZE);
					if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
					{
						if (n_TempS.height > 50)
							if (n_TempS.width < 30)
								nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
							else if (n_TempS.width < 50)
								nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
							else
								nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
						else
							nItemSpr->setContentSize(m_ItemSize);
					}
					ItemNode->addChild(nItemSpr, 1);
				}
				ccColor4B color = ccc4(0, 93, 57, 120);//  ccc4(112, 128, 144, 150);
				//ccColor4B color = ccc4(112, 128, 144, 150);
				t_sprintf(nItemKey, "color_%d", nIndex + 1);
				nKey = nItemKey;
				CCLayerColor* bgcolorLayer = (CCLayerColor*)ItemNode->getChildByTagKey(nKey);
				if (!bgcolorLayer)
				{ 
					bgcolorLayer = CCLayerColor::create(color);//颜色层
					bgcolorLayer->setAnchorPoint(ccp(0, 0));
					CCSize bgsize;
					bgsize.width = no.DataW * ITEM_CELL_SIZE - 2;
					bgsize.height = no.DataH * ITEM_CELL_SIZE - 2;
					bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
					bgcolorLayer->setTagbyKey(nKey);
					ItemNode->addChild(bgcolorLayer, 0);
/*
					if (pItem->GetGenre() != item_equip && pItem->IsStack())
					{//不是装备 可叠加物品
						char stack[32];
						t_sprintf(stack, "%d", pItem->GetStackNum());
						CCSize labelSize = CCSize(37, 16);
						LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14, labelSize, kCCTextAlignmentRight);
						stuckCountlabel->setColor(Color3B::YELLOW);
						stuckCountlabel->setAnchorPoint(ccp(0, 0));
						stuckCountlabel->setPosition(ccp(5, -2));
						stuckCountlabel->setTagbyKey("stack");
						bgcolorLayer->addChild(stuckCountlabel, 1);
					}
*/					
				}

				//int nCurX = m_StartPos.x + no.DataX*ITEM_BG_SIZE_X;
				//int nCurY = m_StartPos.y + no.DataY * ITEM_BG_SIZE_Y;////xep do tu doc -> ngang

				int nCurX = m_StartPos.x + no.DataY * ITEM_BG_SIZE_X;
				int nCurY = m_StartPos.y + no.DataX * ITEM_BG_SIZE_Y;//xep do tu ngang -> doc

				nItemSpr->setPosition(ccp(nCurX - 5, m_size.height - nCurY));
				//颜色层
				//nCurX = m_StartPos.x + 1 + no.DataX * ITEM_BG_SIZE_X -  ITEM_CELL_SIZE/2;
				//nCurY = m_StartPos.y + no.DataH*ITEM_CELL_SIZE-1 + no.DataY * ITEM_BG_SIZE_Y  -  ITEM_CELL_SIZE / 2;////xep do tu doc -> ngang

				nCurX = m_StartPos.x + no.DataY * ITEM_BG_SIZE_X - ITEM_CELL_SIZE / 2;
				nCurY = m_StartPos.y + no.DataH * ITEM_CELL_SIZE - 2 + no.DataX * ITEM_BG_SIZE_Y - ITEM_CELL_SIZE / 2;//xep do tu ngang -> doc
				bgcolorLayer->setPosition(ccp(nCurX - 5, m_size.height - nCurY));

				t_sprintf(nItemSprPath, "\\spr\\ui3\\uidynamicshop\\cell.spr");
				g_StrLower(nItemSprPath);
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));

				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return false;

				//nCurX = m_StartPos.x + no.DataX * ITEM_BG_SIZE_X + ITEM_BG_SIZE_X/4 + 14;
				//nCurY = m_StartPos.y  - (ITEM_BG_SIZE_Y+1) + no.DataY * ITEM_BG_SIZE_Y + ITEM_BG_SIZE_Y;///xep do tu doc -> ngang

				nCurX = m_StartPos.x + no.DataY * ITEM_BG_SIZE_X + ITEM_BG_SIZE_X / 4 + 14;
				nCurY = m_StartPos.y - (ITEM_BG_SIZE_Y + 1) + no.DataX * ITEM_BG_SIZE_Y + ITEM_BG_SIZE_Y;//xep do tu ngang -> doc

				CCSprite* sprite_bg_cell = CCSprite::createWithTexture(bgCur);
				sprite_bg_cell->setPosition(ccp(nCurX, m_size.height - nCurY));
				ItemNode->addChild(sprite_bg_cell, -1);
				CCSize lbName;
				lbName.width = sprite_bg_cell->getContentSize().width - 10;
				lbName.height = sprite_bg_cell->getContentSize().height;
				Label* itemName = Label::create(translate(pItem->GetName()), _language_FontPath, 12, lbName, kCCTextAlignmentCenter);
				itemName->setPosition(ccp(sprite_bg_cell->getContentSize().width / 2, sprite_bg_cell->getContentSize().height / 2 - 2));
				itemName->setColor(ccc3(218, 165, 32));
				itemName->enableOutline(Color4B::BLACK, 1);	
				sprite_bg_cell->addChild(itemName, 1);

				char szPrice[64] = { 0 }, nInfo[24] = { 0 };
				char fullMoney[128];
				int nPriceType = pItem->GetcModel();
				t_sprintf(nInfo, MoneyDescType(nPriceType).c_str());
				int  nPrice = 0;
				if (nPriceType == moneyunit_money || nPriceType == moneyunit_moneya)
					nPrice = pItem->GetPrice();
				else if (nPriceType == moneyunit_xu)
					nPrice = pItem->GetPriceXu();
				else if (nPriceType == moneyunit_fuyuan)
					nPrice = pItem->GetPriceXu();
				else if (nPriceType == moneyunit_repute)
					nPrice = pItem->GetPriceXu();
				else if (nPriceType == moneyunit_expoint)
					nPrice = pItem->GetPriceXu();
				else if (nPriceType == moneyunit_jifen)
					nPrice = pItem->GetPriceXu();
				//else if (nPriceType == moneyunit_battle)
				//	nPrice = pItem->GetPriceXu();

				if (nPrice / BUY_SELL_SCALE_DE < 10000)//��
					t_sprintf(szPrice, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), nPrice / BUY_SELL_SCALE_DE, nInfo);
				else
				{
					int vPrice = (nPrice / BUY_SELL_SCALE_DE) / 10000;//TakeTrader(TakeTrader(m_CommonAttrib.nPrice,nPriceScale), 10000);
					int lPrice = (nPrice / BUY_SELL_SCALE_DE) % 10000;//TakeRemainder(TakeTrader(m_CommonAttrib.nPrice, nPriceScale),10000);
					if (lPrice == 0)
						t_sprintf(szPrice, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, nInfo);
					else
						t_sprintf(szPrice, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, nInfo);
				}

				t_sprintf(fullMoney, "%s\n%s", translate(strCoreInfo["Label_Base_Price"].c_str()).c_str(), translate(strCoreInfo["Lable_Present_Price"].c_str()).c_str());
				Label* pInfoPrice = Label::create(fullMoney, _language_FontPath, 12);
				pInfoPrice->setAnchorPoint(ccp(0, 0));
				pInfoPrice->setColor(ccc3(255, 168, 94));
				pInfoPrice->enableOutline(Color4B::BLACK, 1);		
				pInfoPrice->setPosition(ccp(sprite_bg_cell->getContentSize().width / 4 + 15, sprite_bg_cell->getContentSize().height / 2 - 12));
				sprite_bg_cell->addChild(pInfoPrice, 1);

				t_sprintf(fullMoney, "%s", szPrice);
				Label* lbCurPrice = Label::create(fullMoney, _language_FontPath, 12);
				lbCurPrice->setAnchorPoint(ccp(1.0f, 0));
				lbCurPrice->setColor(ccc3(85, 255, 145));
				lbCurPrice->enableOutline(Color4B::BLACK, 1);		
				lbCurPrice->setPosition(ccp(sprite_bg_cell->getContentSize().width / 4 + 140, sprite_bg_cell->getContentSize().height / 2 + 5));
				sprite_bg_cell->addChild(lbCurPrice, 1);

				t_sprintf(fullMoney, "%s", szPrice);
				Label* lbSalePrice = Label::create(fullMoney, _language_FontPath, 12);
				lbSalePrice->setAnchorPoint(ccp(1.0f, 0));
				lbSalePrice->setColor(Color3B::GREEN);
				lbSalePrice->enableOutline(Color4B::BLACK, 1);		
				lbSalePrice->setPosition(ccp(sprite_bg_cell->getContentSize().width / 4 + 140, sprite_bg_cell->getContentSize().height / 2 - 12));
				sprite_bg_cell->addChild(lbSalePrice, 1);


				if (pItem->GetExpirePoint())
				{
					char szBuf[64] = {0};
					int nTimeBan = pItem->GetExpirePoint();
					t_sprintf(szBuf, translate(strCoreInfo["G_ITEM_35"].c_str()).c_str(), nTimeBan);
					
					Label* ExpirePoint = Label::create(szBuf, _language_FontPath, 12);
					ExpirePoint->setAnchorPoint(ccp(0, 0));
					ExpirePoint->setColor(Color3B::GREEN);
					ExpirePoint->enableOutline(Color4B::BLACK, 1);		
					ExpirePoint->setPosition(ccp(sprite_bg_cell->getContentSize().width / 4 - 44, sprite_bg_cell->getContentSize().height / 2 - 42));
					sprite_bg_cell->addChild(ExpirePoint, 1);
					
				}


				t_sprintf(nItemSprPath, "\\ui\\dynamicshop\\btn_buy.spr");//"\\Spr\\Ui3\\����\\������壭��.spr");
				g_StrLower(nItemSprPath);
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return false;
				CCSprite* sprite_buy_normal = CCSprite::createWithTexture(bgCur);
				//sprite_next_normal->setScaleX(2.0);
				bgCur = _getinidata.findinidata_one(nItemSprPath, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return false;
				CCSprite* sprite_buy_select = CCSprite::createWithTexture(bgCur);
				//sprite_next_select->setScaleX(2.0);
				CCMenuItemSprite* buyConfirm = CCMenuItemSprite::create(sprite_buy_normal, sprite_buy_select, this, menu_selector(KuiDynamicShopVN::buyCallBackFunc));
				buyConfirm->setPosition(ccp(181 - 10, 16));
				//buyConfirm->setTag(index);
				buyConfirm->setTag(nItemIndex);

				CCMenu* menu = CCMenu::create(buyConfirm, NULL);//buyConfirm,
				menu->setPosition(ccp(0, 0));
				sprite_bg_cell->addChild(menu);

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId = no.uId;
				Obj.Region.h = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_NPC_SHOP;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //����
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //������
				{
					ccColor3B color_ = ccc3(97, 2, 0);
					bgcolorLayer->setColor(color_);
				}
				//else if (eProp == IIEP_SPECIAL) //����������Ʒ
			}
		}
//	}
    return true;
}


void KuiDynamicShopVN::SetPage(int nIndex)
{
	if (nIndex * PAGE_MAX_COUNT_ITEM >= m_nObjCount)
		return;


	if (ItemNode)
		ParentNode_ItemEx->removeChild(ItemNode, true);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0, 0));
	ItemNode->setPosition(ccp(0, 0));
	ParentNode_ItemEx->addChild(ItemNode, 1);

	if (nIndex >= 0 && nIndex < m_nPageCount && m_pObjsList)
	{
		//m_ItemsBox.Clear();
		int nTempCount = 0;
		int i;
		//for (i = 0; i < PAGE_MAX_COUNT_ITEM; i++)
		//{//
		//	m_ItemIndex[i] = -1;
		//}

		int maxItemInPage = nIndex * PAGE_MAX_COUNT_ITEM + PAGE_MAX_COUNT_ITEM;

		if (maxItemInPage > m_nObjCount)
			maxItemInPage = m_nObjCount;

		for (i = nIndex * PAGE_MAX_COUNT_ITEM; i < maxItemInPage; i++)
		{//��ʼ������Ʒ
			m_ItemIndex[nTempCount] = -1;
			int curIndex = i - nIndex * PAGE_MAX_COUNT_ITEM;

			KUiDraggedObject drawObj;
			drawObj.uGenre = m_pObjsList[i].Obj.uGenre;
			drawObj.uId = m_pObjsList[i].Obj.uId;
			drawObj.DataX = curIndex / 3;
			drawObj.DataY = curIndex % 3;
			drawObj.DataW = 1;
			drawObj.DataH = 1;

			AddObject(&drawObj, i);
			m_ItemIndex[nTempCount] = i; //ÿҳ���������
			nTempCount++;
		}
		m_nCurrentCount = nTempCount;
		if (m_nCurrentCount < MAX_DYNANMIC_PAGETAB)
			AddObject(NULL, MAX_DYNANMIC_PAGETAB - m_nCurrentCount);
		m_nCurrentPage = nIndex;
		
		char nPages[16]={0};
		t_sprintf(nPages,"%d/%d", m_nCurrentPage +1, m_nPageCount);
		m_CurPageText->setString(nPages); 
	}
}
