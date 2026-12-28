#include <engine/KbugInfo.h>
#include <gamecore/KCore.h>
#include <engine/CXmlStream.h>
#include "KuiItemdescVN.h"
#include <engine/KIniFile.h>
#include <gamecore/CoreShell.h>
#include <gamecore/KPlayer.h>
//#include <engine/KPalette.h>
#include <engine/KCodec.h>
#include <engine/KCodecLzo.h>
#include <engine/KFile.h>
#include <engine/KFilePath.h>
#include <engine/KList.h>
#include <engine/KMemBase.h>
#include <engine/KMemClass.h>
#include <engine/KMemStack.h>
#include <engine/KNode.h>
#include <engine/KPakFile.h>
#include <engine/KStrBase.h>
#include <engine/KPakList.h>
#include <engine/XPackFile.h>
#include <engine/Text.h>
#include <gamecore/KSkillManager.h>
#include <gamecore/KItem.h>
#include <gameui/KuiItem.h>
#include <gameui/KuiItemEx.h>
#include <gameui/KuiShop.h>
#include <gamecore/KBuySell.h>
#include <gameui/KuiShowSprite.h>
#include <gamecore/ImgRef.h>
#include <vn/gamescence/KgameWorldVN.h>
#include <vn/gameui/KuigetStringVN.h>
//#include "vn/gameui/UiglobaldataVN.h"

#include <vn/gamecore/KCoreVN.h>
#include "cocos/network/HttpClient.h"
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"
//#include <gameui/StrokeLabel.h>
using namespace cocos2d::network;
using namespace rapidjson;
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

#define COLOR_LINE_ITEM_W 1


KuiItemdescVN* KuiItemdescVN::create(int nshopIndex, KUiItemdObject nItemData, CCObject* callbackListener, SEL_CallFuncN callfun, int nBtnKind)
{
	KuiItemdescVN* popLayer = KuiItemdescVN::create();
	popLayer->m_ItemData = nItemData;
	popLayer->_BtnKind = nBtnKind;
	popLayer->needOff = false;
	popLayer->addshopdesc(nshopIndex);
	//���ð�ť
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}
//����ȷ��������
KuiItemdescVN* KuiItemdescVN::create(KUiItemdObject nItemData, CCObject* callbackListener, SEL_CallFuncN callfun, int nShowKind, int nBtnKind)
{
	KuiItemdescVN* popLayer = KuiItemdescVN::create();
	popLayer->m_ItemData = nItemData;
	popLayer->m_ShowKind = nShowKind;
	popLayer->_BtnKind = nBtnKind;
	popLayer->needOff = false;
	//popLayer->setTitle(title);
	//char msg[64];
	//t_sprintf(msg,"%d",popLayer->m_ItemData.uId);
	//ccMessageBox_new(msg,"KuiItemdescVN");
	popLayer->addDialogData();
	//���ð�ť
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}



void KuiItemdescVN::addshopdesc(int nshopIndex)
{
	if (!g_pCoreShell) return;

	KuiItemdesc::addshopdesc(nshopIndex);
	if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_DYSHOP))
		return;

	char nSprName[128];
	float offSet = 0;
	offsetBtn.x = m_size.width + 30;
	offsetBtn.y = m_size.height;

    //mua vat pham cua NPC
	CCMenuItemImage* ItemMuaConfirm = NULL;
	t_sprintf(nSprName, "\\ui\\btn_equip\\buy.spr");
	g_StrLower(nSprName);
	CCTexture2D* pBuyTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pBuyTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		ItemMuaConfirm = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiItemdescVN::BuyCallBackFunc));
		ItemMuaConfirm->setAnchorPoint(ccp(0.5f,1));
	}

	CCMenu* menu = CCMenu::create(ItemMuaConfirm, NULL);
	menu->setPosition(ccp(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y));
	this->addChild(menu);
	return;

}



void KuiItemdescVN::addDialogData()
{
	if (!g_pCoreShell) return;

	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM) return;

	if (!g_pCoreShell) return;

	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM) return;

	ccColor3B nItemColor;
	int nItemKind = 0;
	nItemKind = Item[m_ItemData.uId].getItemKind();//kiem tra xem la do gi hk, xanh, tim, trang
	ccColor3B __Color3B_BLUE = { 100,100,255 };

//    item_equip = 0,            // trang bi
//    item_medicine,            // thuoc
//    item_mine,                // ��ʯ
//    item_materials,            // vat lieu
//    item_task,                // nhiem vu
//    item_townportal,        // tho dia phu
//    item_fusion,            // hop nhat
//    item_number,
    CCLOG("Item[m_ItemData.uId].GetGenre() 141: %d", Item[m_ItemData.uId].GetGenre());
	if (Item[m_ItemData.uId].GetGenre() == item_equip)
	{
		int nItemKind = 0;
        nItemKind = Item[m_ItemData.uId].getItemKind();//
        CCLOG("nItemKind 145: %d", nItemKind);
		if (nItemKind == 1)
			nItemColor = Color3B::YELLOW; //��ɫhk hkmp goldid > 0
		else if (nItemKind == 2)
			nItemColor = __Color3B_BLUE;//do xanh nPoint == 7 || == 0 && nAttribType > 0
		else if (nItemKind == 3)
			nItemColor = Color3B::MAGENTA;//Ʒ�� mau do tuoi nPoint > 0 && nPoint <= 6
		else
			nItemColor = Color3B::WHITE;//do trang == 0
	}
	else
		nItemColor = ccc3(140, 255, 255);

	int  nEnChance = Item[m_ItemData.uId].GetEnChance();
	int  nItemGenre = Item[m_ItemData.uId].GetGenre();
	int  nDetailType = Item[m_ItemData.uId].GetDetailType();
	int  nParticularType = Item[m_ItemData.uId].GetParticular();
	int  nItemLevel = Item[m_ItemData.uId].GetLevel();
	int  nIsPlatina = Item[m_ItemData.uId].GetIsPlatima();
	int  nGenKind = m_ItemData.nGenkind;
    //int mnIdx = Item[m_ItemData.uId].GetIndex();
    
    CCLOG("nItemGenre: %d", nItemGenre);
    //add obj item by khanh
    g_GameWorld->itemPlayerShop.ProtocolType = 145;
    g_GameWorld->itemPlayerShop.m_dwNpcID = 145;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_ID = Item[m_ItemData.uId].GetID();
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_GoldId = Item[m_ItemData.uId].GetGoldId();
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Series = static_cast<BYTE>(Item[m_ItemData.uId].GetSeries());
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Level = static_cast<BYTE>(nItemLevel);
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Luck = Item[m_ItemData.uId].m_GeneratorParam.nLuck;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Detail = nDetailType;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Particur = nParticularType;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Version = Item[m_ItemData.uId].m_GeneratorParam.nVersion;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_RandomSeed = Item[m_ItemData.uId].m_GeneratorParam.uRandomSeed;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_EnChance = static_cast<BYTE>(nEnChance);
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Point = static_cast<BYTE>(Item[m_ItemData.uId].GetPoint());
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bYear = Item[m_ItemData.uId].GetTime()->bYear;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bMonth = Item[m_ItemData.uId].GetTime()->bMonth;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bDay = Item[m_ItemData.uId].GetTime()->bDay;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bHour = Item[m_ItemData.uId].GetTime()->bHour;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bMin = Item[m_ItemData.uId].GetTime()->bMin;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Rongpiont = static_cast<BYTE>(Item[m_ItemData.uId].IsRong());
    //g_GameWorld->itemPlayerShop.m_sInfo[0].m_IsBaiJin = Item[m_ItemData.uId]
    
    //g_GameWorld->itemPlayerShop.m_sInfo[0].m_nIdx = mnIdx;
    int mStackNum = Item[m_ItemData.uId].GetStackNum();
    int mIsWhere = Item[m_ItemData.uId].GetIsWhere();
    int mIsCanUse = Item[m_ItemData.uId].GetIsCanUse();
    int mncSellModel = Item[m_ItemData.uId].GetcModel();
    BYTE mModel = Item[m_ItemData.uId].GetcModel();
    CCLOG("mStackNum: %d-mIsWhere: %d-mIsCanUse: %d-mModel: %02X-mncSellModel: %d", mStackNum, mIsWhere, mIsCanUse, mModel, mncSellModel);
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_StackNum = static_cast<BYTE>(mStackNum);//static_cast<BYTE>(mStackNum);
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_IsWhere = mIsWhere;//mIsWhere;
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_Model = static_cast<BYTE>(mModel);
    g_GameWorld->itemPlayerShop.m_sInfo[0].m_IsCanUse = static_cast<BYTE>(mIsCanUse); //Item[m_ItemData.uId].GetIsCanUse();
    
    for (int j = 0; j < 1; ++j)
    {
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[0] = Item[m_ItemData.uId].GetItemMagicLevel(0);
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[1] = Item[m_ItemData.uId].GetItemMagicLevel(1);
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[2] = Item[m_ItemData.uId].GetItemMagicLevel(2);
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[3] = Item[m_ItemData.uId].GetItemMagicLevel(3);
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[4] = Item[m_ItemData.uId].GetItemMagicLevel(4);
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[5] = Item[m_ItemData.uId].GetItemMagicLevel(5);

        g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[0] = Item[m_ItemData.uId].GetItemParam()->nRGeneratorLevel[0];
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[1] = Item[m_ItemData.uId].GetItemParam()->nRGeneratorLevel[1];
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[2] = Item[m_ItemData.uId].GetItemParam()->nRGeneratorLevel[2];
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[3] = Item[m_ItemData.uId].GetItemParam()->nRGeneratorLevel[3];
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[4] = Item[m_ItemData.uId].GetItemParam()->nRGeneratorLevel[4];
        g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[5] = Item[m_ItemData.uId].GetItemParam()->nRGeneratorLevel[5];
    }
	
    //g_GameWorld->itemPlayerShop.m_sInfo[0].nAttribType = nullptr;
  /*  for (int i = 0; i < 6; i++) {
        g_GameWorld->itemPlayerShop.m_sInfo[0].nAttribType[i] = 0;
        g_GameWorld->itemPlayerShop.m_sInfo[0].nValue0[i] = 0;
        g_GameWorld->itemPlayerShop.m_sInfo[0].nValue1[i] = -1;
        g_GameWorld->itemPlayerShop.m_sInfo[0].nValue2[i] = 0;
    }
*/
 //fix playershop   
	
	
    //CCLOG("mViewPlayerShop: %d", g_GameWorld->mViewPlayerShop);
    //luu 6 dong nay vo bang item
    //neu ko co thuoc tinh se = 0
    if(g_GameWorld->mViewPlayerShop)
    {
        CCLOG("mViewPlayerShop = TRUE");
    }
    
	int  i;
	char nItemName[80], pszMsg[128];
	ZeroMemory(&pszMsg, sizeof(pszMsg));
	t_sprintf(nItemName, "%s", translate(Item[m_ItemData.uId].GetName()).c_str());
    t_sprintf(g_GameWorld->mItemName, nItemName);
	m_StartPos.x = 24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 72;//+ITEM_CELL_SIZE/2;
	CCSize nDsize;
	float offSet = 0;
	nDsize.width = m_size.width;
	nDsize.height = 0;
	int nActive = 0;
	float _nTempOffY = 0;
	if (m_ItemData.nGenkind == UOC_EQUIPTMENT)
	{//װ���ŵ� 
		nActive = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetActiveAttribNum(m_ItemData.uId);

		if (Player[CLIENT_PLAYER_INDEX].m_ItemList.GetIfActive())
		{//����Ǵ򿪵�?
			nActive = 3;
		}
	}
	//-------------------------�ƽ�������װ-----------------
	if (nItemKind == 1 /*&& m_CommonAttrib.nSet>0*/) //do hk hkmp
	{//�ǻƽ�
		KTabFile GoldTab;
		char szGoldName[80] = { 0 };
		if (nIsPlatina == 0)
        {
            GoldTab.Load("\\update10\\settings\\item\\004\\GoldItem.txt");
            //ccMessageBox_new("Load GoldItem.txt");
        }
		else
        {
            GoldTab.Load("\\update10\\settings\\item\\004\\platinaequip.txt");
            //ccMessageBox_new("Load platinaequip.txt");
        }

		int nSetCount = Item[m_ItemData.uId].GetSetNum();
		int nSetId = Item[m_ItemData.uId].GetSetId();
		int nGoldId = Item[m_ItemData.uId].GetGoldId();
		int nSet = Item[m_ItemData.uId].GetSet();
        

		for (int k = 0; k < nSetCount; k++)  //��ʾ��װ�������?
		{

			if (k >= 10) break;

			GoldTab.GetString(nGoldId + 3 - nSetId + k, 1, " ", szGoldName, sizeof(szGoldName));

			//g_GoldItemSuit
			int ncolor = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetGoldColor(nSet, k + 1);

			if (!szGoldName[0])
				continue;
			ccColor3B nNameColor = ccc3(255, 255, 255);
			switch (ncolor)
			{
			case 0:
				nNameColor = ccc3(110, 110, 0); //mau da` dam
				//strcat(pszMsg, "<color=DGreen>");
				//nNameColor = ccc3(0, 75, 0);
				break;
			case 1:
				//nNameColor = ccc3(234, 189, 11);//cam nhat
				//strcat(pszMsg, "<color=Hgreen>");
				nNameColor = ccc3(0, 175, 0);
				break;
			case 2:
				//nNameColor = ccc3(255, 90, 0);//cam dam
				nNameColor = ccc3(0, 255, 0); // mau xanh lime
				break;
			default:
				nNameColor = ccc3(255, 255, 255);//mau trang
				break;
			}

			goldSetLabel[k] = Label::createWithTTF(translate(szGoldName).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);


			//goldSetLabel[k]->enableOutline(Color4B::BLACK, 2);

			if (goldSetLabel[k]->getContentSize().width > _nTempOffY)
				_nTempOffY = goldSetLabel[k]->getContentSize().width;

			goldSetLabel[k]->setDimensions(nDsize);
			goldSetLabel[k]->setAnchorPoint(ccp(0, 0));
			goldSetLabel[k]->setPosition(ccp(0, offSet));
			goldSetLabel[k]->setColor(nNameColor);
			goldSetLabel[k]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
			ParentNode_Team->addChild(goldSetLabel[k], 1);
			offSet += goldSetLabel[k]->getContentSize().height + 1;
		}	  //end for

		GoldTab.Clear();
	}
	
	//hien thi thoi gian han su dung item all
	char strHSD[64];
	ZeroMemory(&strHSD, sizeof(strHSD));
    if (Item[m_ItemData.uId].GetTimeItem(4) > 1) //
    {
        time_t rawtime;
        struct tm *timeinfo;
        time(&rawtime);
        timeinfo = localtime(&rawtime);
        //timeinfo->tm_year
		int nMin = Item[m_ItemData.uId].GetTimeItem(4);
		int nHour = Item[m_ItemData.uId].GetTimeItem(3);
		int nDay = Item[m_ItemData.uId].GetTimeItem(2);
		int nMonth = Item[m_ItemData.uId].GetTimeItem(1);
		int nYear = Item[m_ItemData.uId].GetTimeItem(0);
		
        /*if (Item[m_ItemData.uId].GetIsWhere() > 0 && Item[m_ItemData.uId].GetIsCanUse() == 0)
            t_sprintf(strHSD,"%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_HSD"),
		nMin,nHour,nDay,nMonth,nYear);
        else if (Item[m_ItemData.uId].GetIsCanUse() == 0) {
            t_sprintf(strHSD,"%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_HSD_VP"));
        } else
            t_sprintf(strHSD,"%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_HSD"),
		nMin,nHour,nDay,nMonth,nYear);*/
		
		if (Item[m_ItemData.uId].CheckItemTime())
		{
            t_sprintf(strHSD, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_HSD"), nHour,nMin,nDay,nMonth,nYear);
		}
		else
		{
            t_sprintf(strHSD,"%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_HSD_VP"));
		}
		pdescRichText = CustomRichLabel(strHSD, _language_FontPath, __FontSize, nDsize, Color3B::WHITE);
		pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

		if (pdescRichText->getContentSize().width > _nTempOffY)
			_nTempOffY = pdescRichText->getContentSize().width;

		pdescRichText->setPosition(ccp(0, offSet));
		ParentNode_Team->addChild(pdescRichText, 1);
		offSet += pdescRichText->getContentSize().height + 1;
	}
	//han su dung item
	

	
	if (Item[m_ItemData.uId].GetGenre()==item_equip && Item[m_ItemData.uId].GetMagicCount() >= 2 && Item[m_ItemData.uId].GetGenre() < equip_horse)
	{
		if (m_ItemData.nGenkind==UOC_EQUIPTMENT)
		{
			char szReturn[32];
			char Guide[100];
			
			//int nSplace=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquPlace(Item[m_ItemData.uId].GetDetailType()); 
			//int nEuqIdx=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(nSplace); 
			
			ItemPos Position;
			Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(m_ItemData.uId, &Position);
			int m_Place = Position.nX;
			if (m_Place == itempart_weapon || m_Place == itempart_head)
			{
				ReturnSupportSeries(Item[m_ItemData.uId].GetSeries(),szReturn);
				t_sprintf(Guide, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_0"), szReturn);
			}
			else if(m_Place == itempart_foot || m_Place == itempart_ring1) //ring 1
			{
				ReturnSupportSeries(Item[m_ItemData.uId].GetSeries(),szReturn);
				t_sprintf(Guide, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_1"), szReturn);
			}
			else if(m_Place == itempart_pendant || m_Place == itempart_cuff)
			{
				ReturnSupportSeries(Item[m_ItemData.uId].GetSeries(),szReturn); 
				t_sprintf(Guide, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_2"), szReturn);
			}
			else if(m_Place == itempart_belt || m_Place==itempart_ring2) //ring2
			{
				ReturnSupportSeries(Item[m_ItemData.uId].GetSeries(),szReturn);
				t_sprintf(Guide, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_3"), szReturn);
			}
			else if(m_Place == itempart_body || m_Place == itempart_amulet)
			{
				ReturnSupportSeries(Item[m_ItemData.uId].GetSeries(),szReturn);
				t_sprintf(Guide, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_4"), szReturn);
			}
			

			
			/*Label* ActiveAttribLabel = Label::createWithTTF(Guide, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			if (ActiveAttribLabel->getContentSize().width > _nTempOffY)
				_nTempOffY = ActiveAttribLabel->getContentSize().width;

			ActiveAttribLabel->setDimensions(nDsize);
			ActiveAttribLabel->setAnchorPoint(ccp(0, 0));
			ActiveAttribLabel->setPosition(ccp(0, offSet));
			ccColor3B nMauCam = ccc3(255, 90, 0);
			ActiveAttribLabel->setColor(nMauCam);
			ActiveAttribLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
			ParentNode_Team->addChild(ActiveAttribLabel, 1);
			offSet += ActiveAttribLabel->getContentSize().height + 1;*/
			
			pdescRichText = CustomRichLabel(Guide, _language_FontPath, __FontSize, nDsize, Color3B::WHITE);
			pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

			if (pdescRichText->getContentSize().width > _nTempOffY)
				_nTempOffY = pdescRichText->getContentSize().width;

			pdescRichText->setPosition(ccp(0, offSet));
			ParentNode_Team->addChild(pdescRichText, 1);
			offSet += pdescRichText->getContentSize().height + 1;
			
		}
	}
	

	
	//----------------------do xanh------------------------
    
    
	char magicMsg[256];
	ZeroMemory(&magicMsg, sizeof(magicMsg));
	int nTempOff = 0;
	int s = 0;
	for (i = 6; i--; s += i)
		//for (i = 0; i < 6; ++i) 
	{
		if (nItemGenre != item_equip)
			break;
		int  nAttribType = Item[m_ItemData.uId].GetAttribType(i);//lay thuoc tinh do xanh
        //CCLOG("nAttribType 339: %d", nAttribType);
		if (!nAttribType)// nAttribType int
		{
			if (Item[m_ItemData.uId].IsPurple() && i < Item[m_ItemData.uId].GetPoint())  
			{
				t_sprintf(magicMsg, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_NULL));

				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if (magicLabel[i]->getContentSize().width > _nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setColor(Color3B::YELLOW);
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
			continue;
		}
		KMagicAttrib nCurAttrib;
		ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
		nCurAttrib = Item[m_ItemData.uId].getaryMagicAttrib(i);//lay thuoc tinh o day
        //CCLOG("do xanh 351: %d-nAttribType: %d-nValue[0]: %d-nValue[1]: %d-nValue[2]: %d", i, nCurAttrib.nAttribType, nCurAttrib.nValue[0], nCurAttrib.nValue[1], nCurAttrib.nValue[2]);
		
/*        g_GameWorld->itemPlayerShop.m_sInfo[0].nAttribType[i] = nCurAttrib.nAttribType;
        g_GameWorld->itemPlayerShop.m_sInfo[0].nValue0[i] = nCurAttrib.nValue[0];
        g_GameWorld->itemPlayerShop.m_sInfo[0].nValue1[i] = nCurAttrib.nValue[1];
        g_GameWorld->itemPlayerShop.m_sInfo[0].nValue2[i] = nCurAttrib.nValue[2];
*/
//fix playershop
		
        //dong 6 50(sat thuong vl-ngc) = -1 = 0
        //dong 5 137(hut noi luc) = 10 = -1 = 0
        //dong 4 101(khang doc) = 25 = -1 = 0
        //dong 3 166(do chinh xac) = 300 = -1 = 0
        //dong 2 168(st vl-nc) = 200 = -1 = 0
        //dong 1 89(noi luc) = 200 = -1 = 0
		//g_MagicDesc.GetDesc_New(pszInfo,&(nCurAttrib));
#ifdef WIN32
		char* pszInfo = (char*)g_MagicDesc.GetDesc(&nCurAttrib);
#else
		//char* pszInfo = (char *)g_MagicDesc.GetDesc_(&nCurAttrib);
		char pszInfo[512];
		ZeroMemory(pszInfo, sizeof(pszInfo));
		g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
		if (!pszInfo || !pszInfo[0])
			continue;
		if ((i & 1) == 0) //i=1 Ĭ���Ǽ��� �����ж�
		{//1 3 5 ����
			t_sprintf(magicMsg, "%s", pszInfo); //UTEXT(magicMsg, 0).c_str()			
            CCLOG("do xanh 364 dong an: %d-pszInfo: %s", i, pszInfo);
			magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

			if (magicLabel[i]->getContentSize().width > _nTempOffY)
				_nTempOffY = magicLabel[i]->getContentSize().width;

			magicLabel[i]->setDimensions(nDsize);
			magicLabel[i]->setAnchorPoint(ccp(0, 0));
			magicLabel[i]->setColor(nItemColor);
			magicLabel[i]->setPosition(ccp(0, offSet));
			magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
			ParentNode_Team->addChild(magicLabel[i], 1);
			offSet += magicLabel[i]->getContentSize().height + 1;
		}
		else
		{//2 4 6 ż��
			if ((i >> 1) < nActive) // ����Ǳ������ UTEXT(magicMsg, 0).c_str()
			{
				t_sprintf(magicMsg, "%s", pszInfo);
                CCLOG("do xanh 383 dong: %d-pszInfo: %s", i, pszInfo);
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);


				if (magicLabel[i]->getContentSize().width > _nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setColor(nItemColor);
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
			else
			{//û�б�����
				t_sprintf(magicMsg, "%s", pszInfo);
                CCLOG("do xanh 402 dong hien: %d-pszInfo: %s", i, pszInfo);
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if (magicLabel[i]->getContentSize().width > _nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setColor(Color3B::GRAY);
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
		}
	}
	//6����������
	char reqMsg[256];
	ZeroMemory(&reqMsg, sizeof(reqMsg));
	nTempOff = 0;

	int  nreqCount = Item[m_ItemData.uId].getReqCount();//dem so thuoc tinh yeu cau mac duoc
    //yeu cau trang bi
	s = 0;
	//for (i = nreqCount; i--; s += i)
	for (i = 0; i < nreqCount; ++i)
	{
		int nreqnAttribType = Item[m_ItemData.uId].GetItemReqType(i);

		if (nreqnAttribType <= 0)
			continue;

		KMagicAttrib nCurAttrib;
		ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
		nCurAttrib = Item[m_ItemData.uId].getaryRequireAttrib(i);
#ifdef WIN32
		char* pszInfo = (char*)g_MagicDesc.GetDesc(&nCurAttrib);
#else
		char pszInfo[512];
		ZeroMemory(pszInfo, sizeof(pszInfo));
		g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
		if (!pszInfo || !pszInfo[0])
			continue;
		t_sprintf(reqMsg, "%s", pszInfo);
        //CCLOG("do xanh 448 dong: %d-pszInfo: %s", i, pszInfo);
		ReqLabel[i] = Label::createWithTTF(reqMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (ReqLabel[i]->getContentSize().width > _nTempOffY)
			_nTempOffY = ReqLabel[i]->getContentSize().width;

		ReqLabel[i]->setDimensions(nDsize);
		ReqLabel[i]->setAnchorPoint(ccp(0, 0));
		ReqLabel[i]->setPosition(ccp(0, offSet));
		ReqLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(ReqLabel[i], 1);

		if (i >= 0 && i < nreqCount)
			offSet += ReqLabel[i]->getContentSize().height + 1;

		if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.EnoughAttrib(&nCurAttrib))
			ReqLabel[i]->setColor(Color3B::RED);
	}

	//7����������
	char baseMsg[256];
	ZeroMemory(&baseMsg, sizeof(baseMsg));
	int  nbaseCount = Item[m_ItemData.uId].getBaseCount();//baseAttrib
	s = 0;
	//for (i = nbaseCount; i--; s += i)
	for (i = 0; i < nbaseCount; i++)  //��������
	{
		int nAttribType = Item[m_ItemData.uId].GetItemBaseType(i);
		if (!nAttribType)
			continue;
		if (nAttribType == magic_durability_v)
		{
			char szDurInfo[64] = { 0 };
			int  m_nCurrentDur = Item[m_ItemData.uId].GetDurability();
			if (m_nCurrentDur == -1)
				t_sprintf(szDurInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_FOREVER));
			else if (m_nCurrentDur == 0 || m_nCurrentDur == 1) //trang bi hong add by tuanln
				t_sprintf(szDurInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_BROKEN));
			else
			{
				if (Item[m_ItemData.uId].GetDurability() <= 5 && Item[m_ItemData.uId].GetDurability() > 0)
				{
					if (nItemGenre == item_equip && nDetailType == equip_mask)
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_COUNT), Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());//thoi gian con lai cua vat pham
					else
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_NEEDFIX), Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());
				}
				else
				{
					if (nItemGenre == item_equip && nDetailType == equip_mask)
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_COUNT), Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());
					else
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_LIFE), Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());
				}

			}

			strcat(baseMsg, szDurInfo);

			if (i == nbaseCount - 1)
				break;

			strcat(baseMsg, "\n");
		}
		else
		{//��������
			KMagicAttrib nCurAttrib;
			ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
			nCurAttrib = Item[m_ItemData.uId].getaryBaseAttrib(i);
			//g_MagicDesc.GetDesc_New(pszInfo,&(nCurAttrib));
#ifdef WIN32
			char* pszInfo = (char*)g_MagicDesc.GetDesc(&nCurAttrib);
#else
			//char* pszInfo = (char *)g_MagicDesc.GetDesc_(&nCurAttrib);
			char pszInfo[512];
			ZeroMemory(pszInfo, sizeof(pszInfo));
			g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
			if (!pszInfo || !pszInfo[0])
				continue;
			strcat(baseMsg, pszInfo);

			if (i == nbaseCount - 1)
				break;

			strcat(baseMsg, "\n");
		}
	}

	if (nbaseCount)
	{
		pbaseLabel = Label::createWithTTF(baseMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (pbaseLabel->getContentSize().width > _nTempOffY)
			_nTempOffY = pbaseLabel->getContentSize().width;

		pbaseLabel->setDimensions(nDsize);

		pbaseLabel->setAnchorPoint(ccp(0, 0));
		pbaseLabel->setPosition(ccp(0, offSet));
		pbaseLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pbaseLabel, 1);
		offSet += pbaseLabel->getContentSize().height + 1;
	}
	//-------------------------------��Ƕ�õ� ��ʯ ԭʯ ----------------------------
	if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)
	{
		char pszMsg_[128];
		ZeroMemory(&pszMsg_, sizeof(pszMsg_));
		//������----����ʯ
		char szIntor[64];
		KTabFile MagicTab;
		MagicTab.Load(TABFILE_MAGICALEVEL_PATH);
		//		char szTmp[8];
		int nskillidx, nRows;
		//sprintf(szTmp,"%d",m_aryBaseAttrib[0].nValue[0]); //ֻ���ǵ�һ���� ���� Ϊ ����������?
		nRows = MagicTab.GetHeight();
		nskillidx = Item[m_ItemData.uId].GetItemBaseMagic(0);//m_aryBaseAttrib[0].nValue[0];
		if (nskillidx > 0)
			for (int k = 0; k < nRows; ++k)
			{
				int nDestidx, nMagcType;
				MagicTab.GetInteger(k + 1, "MAGIC_ID", 0, &nDestidx);
				MagicTab.GetInteger(k + 1, "MAGIC_TTPE", 0, &nMagcType);
				if (nDestidx == nskillidx && nMagcType == 0)
				{
					MagicTab.GetString(k + 1, "DESC", "", szIntor, 64);
					strcat(pszMsg_, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_SHUXING));
					strcat(pszMsg_, szIntor);
					strcat(pszMsg_, "\n");
					MagicTab.GetString(k + 1, "FIT_EQUIP", "", szIntor, 64);
					strcat(pszMsg_, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_POS_X));
					strcat(pszMsg_, szIntor);
					strcat(pszMsg_, "\n");
					break;
				}

			}
		MagicTab.Clear();

		pdescLabel_2 = Label::createWithTTF(pszMsg_, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (pdescLabel_2->getContentSize().width > _nTempOffY)
			_nTempOffY = pdescLabel_2->getContentSize().width;

		pdescLabel_2->setDimensions(nDsize);

		pdescLabel_2->setAnchorPoint(ccp(0, 0));
		pdescLabel_2->setPosition(ccp(0, offSet));
		pdescLabel_2->setColor(Color3B::YELLOW);
		pdescLabel_2->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel_2, 1);
		offSet += pdescLabel_2->getContentSize().height + 1;
	}
	
	//hien thi thuoc tinh pham chat
	char strKhamNam[64];
	ZeroMemory(&strKhamNam, sizeof(strKhamNam));
    if ((nItemGenre == item_mine) && (nParticularType == 147 || nParticularType == 162 || nParticularType == 163) || (nParticularType >= 200 && nParticularType <= 205))
    {
		int nLevel = Item[m_ItemData.uId].GetLevel();
		char strMsg[64];
		t_sprintf(strMsg, Item[m_ItemData.uId].GetName());
		if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)
		{
			t_sprintf(strKhamNam, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_PHAMCHAT"), nLevel);
		}
		else if(nItemGenre == item_mine && nParticularType == 147)
		{
			t_sprintf(strKhamNam, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_PHAMCHAT"), nLevel);
		}
		else if((nItemGenre == item_mine) && (nParticularType == 162 || nParticularType == 163))
		{
			t_sprintf(strKhamNam, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CONDU"), Item[m_ItemData.uId].GetSeries());
		}
		
		pdescRichText = CustomRichLabel(strKhamNam, _language_FontPath, __FontSize, nDsize, Color3B::YELLOW);
		pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

		if (pdescRichText->getContentSize().width > _nTempOffY)
			_nTempOffY = pdescRichText->getContentSize().width;

		pdescRichText->setPosition(ccp(0, offSet));
		ParentNode_Team->addChild(pdescRichText, 1);
		offSet += pdescRichText->getContentSize().height + 1;
		
	}
	
	//˵��������
	char szIntro[512], strSeries[64];
	ZeroMemory(&szIntro, sizeof(szIntro));
	ZeroMemory(&strSeries, sizeof(strSeries));
	nTempOff = 0;
	
	//he thuoc tinh kham nam sat thu gian,..
	if (nItemGenre == item_equip || (nItemGenre == item_mine &&
		(nParticularType == 131 || nParticularType == 132 || nParticularType == 150 || nParticularType == 152 || nParticularType == 154 ||
			(nParticularType >= 200 && nParticularType <= 205)
			)))
	{//��װ������ʾ����
		int  nSeries = Item[m_ItemData.uId].GetSeries();
		switch (nSeries)
		{
		case series_metal:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_METAL));
			break;
		case series_wood:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_WOOD));
			break;
		case series_water:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_WATER));
			break;
		case series_fire:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_FIRE));
			break;
		case series_earth:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_EARTH));
			break;
		}
		
		pdescRichText = CustomRichLabel(strSeries, _language_FontPath, __FontSize, nDsize, Color3B::WHITE);
		pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

		if (pdescRichText->getContentSize().width > _nTempOffY)
			_nTempOffY = pdescRichText->getContentSize().width;

		pdescRichText->setPosition(ccp(0, offSet));
		ParentNode_Team->addChild(pdescRichText, 1);
		offSet += pdescRichText->getContentSize().height + 1;
	}
	
	

	
	//thong tin infor
	//char szIntro[512];pdescLabel
	t_sprintf(szIntro, "%s", Item[m_ItemData.uId].GetItmeInfo());
	if (szIntro[0])
	{
		t_sprintf(szIntro, "%s", translate(szIntro).c_str());
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		pdescLabel_1 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (pdescLabel_1->getContentSize().width > _nTempOffY)
			_nTempOffY = pdescLabel_1->getContentSize().width;

		pdescLabel_1->setDimensions(nDsize);

		pdescLabel_1->setAnchorPoint(ccp(0, 0));
		pdescLabel_1->setPosition(ccp(0, offSet));
		pdescLabel_1->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel_1, 1);
		offSet += pdescLabel_1->getContentSize().height + 1;
	}
 

	//hien thi trang bi dinh thao
	char strLockItem[64];
	ZeroMemory(&strLockItem, sizeof(strLockItem));
	KLockItem* pLockItem = Item[m_ItemData.uId].GetLockItem();
	if (pLockItem->nState != 0)
	{
		switch (pLockItem->nState)
		{
		case LOCK_STATE_CHARACTER:
			t_sprintf(strLockItem, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_LOCK_ITEM_1"));
			break;
		case LOCK_STATE_FOREVER:
			t_sprintf(strLockItem, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_LOCK_ITEM_2"));
			break;
		case LOCK_STATE_LOCK: //-1
			t_sprintf(strLockItem, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_LOCK_ITEM_3"));
			break;
		case LOCK_STATE_UNLOCK: //1
			if (pLockItem->dwLockTime > KSG_GetCurSec())
			{
				char pszTemp2[64];
			   // Chuyển đổi dwLockTime (YYYYMMDDHH) thành time_t
				int32_t dwLockTime = pLockItem->dwLockTime;

				// Tách năm, tháng, ngày và giờ từ dwLockTime
				int year = dwLockTime / 1000000;      // Lấy năm
				int month = (dwLockTime / 10000) % 100; // Lấy tháng
				int day = (dwLockTime / 100) % 100;    // Lấy ngày
				int hour = dwLockTime % 100;          // Lấy giờ

				// Cập nhật các thông tin vào struct tm
				struct tm timeinfo = {};
				timeinfo.tm_year = year - 1900;  // tm_year là số năm tính từ 1900
				timeinfo.tm_mon = month - 1;     // tm_mon là tháng (0-11)
				timeinfo.tm_mday = day;          // tm_mday là ngày trong tháng (1-31)
				timeinfo.tm_hour = hour;         // tm_hour là giờ (0-23)
				timeinfo.tm_min = 0;             // Phút mặc định là 0
				timeinfo.tm_sec = 0;             // Giây mặc định là 0

				// Chuyển đổi từ struct tm thành time_t (số giây từ epoch)
				time_t nowtime = mktime(&timeinfo);

				// Chuyển đổi time_t thành struct tm
				localtime_r(&nowtime, &timeinfo);  // Dùng localtime_r() trên Android & iOS
				strftime(pszTemp2, sizeof(pszTemp2), "%H:00 %d-%m-%Y", &timeinfo);

				t_sprintf(strLockItem, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_LOCK_ITEM_4"), pszTemp2);
			}
			break;
		}
		CCLOG("pLockItem->nState: %d",pLockItem->nState);
				pdescRichText = CustomRichLabel(strLockItem, _language_FontPath, __FontSize, nDsize, Color3B::GREEN);
				pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

				if (pdescRichText->getContentSize().width > _nTempOffY)
					_nTempOffY = pdescRichText->getContentSize().width;

				pdescRichText->setPosition(ccp(0, offSet));
				ParentNode_Team->addChild(pdescRichText, 1);
				offSet += pdescRichText->getContentSize().height + 1;
	}


	//��Ʒ����--------------------------------------------
	char otherzMsg[256];
	ZeroMemory(&otherzMsg, sizeof(otherzMsg));
	int  nUseMap = Item[m_ItemData.uId].GetUseMapIdx();
	if (nUseMap > 0)
	{
		//strcat(otherzMsg, "\n");
		char nMapKey[32] = { 0 }, nMapName[64] = { 0 };
		ZeroMemory(&nMapName, sizeof(nMapName));
		t_sprintf(nMapKey, "%d_name", nUseMap);
		g_NpcMapDropRate.GetString("List", nMapKey, "null data", nMapName, sizeof(nMapName));

		if (nItemGenre == item_equip)//����
			strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_LOCK_0));
		else
			strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_LOCK_1));

		int  nUseKind = Item[m_ItemData.uId].GetUseKind();
		if (nUseKind == 0)  
			strcat(otherzMsg, nMapName);
		else
		{
			t_sprintf(nMapName, "%s<%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_1), nUseMap, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_2));
			strcat(otherzMsg, nMapName);
		}
	}
	
    //quy dinh gia vat pham ban nguoi choi
	if (m_ShowKind == ITEM_DESC_TPEY_SHOWMONEY && Item[m_ItemData.uId].GetTradePrice() > 0 && g_GameWorld->getPaintDinhGia() == 1)
	{//
		//strcat(otherzMsg, "\n");
		char szPrice[32] = { 0 }, nInfo[4] = { 0 };
		int  ncSellModel = Item[m_ItemData.uId].GetcModel();
		if (ncSellModel == moneyunit_money || ncSellModel == moneyunit_moneya)//tien van 0-1
			t_sprintf(nInfo, "<c=metal>%s<c>", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_3));
		else if (ncSellModel == moneyunit_xu)//xu 2
			t_sprintf(nInfo, "<c=red>%s<c>", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_4));
		else if (ncSellModel == moneyunit_expoint) // vinh du
			t_sprintf(nInfo, "<c=green>%s<c>", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_11));
		else if (ncSellModel == moneyunit_jifen) //tong kim
			t_sprintf(nInfo, "<c=green>%s<c>", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_12));
		else
			t_sprintf(nInfo, "<c=green>%s<c>", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_5));
		int  nPrice = Item[m_ItemData.uId].GetTradePrice();
		if (nPrice < 10000)
			t_sprintf(szPrice, "%s <c=metal>%d<c> %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_7), nPrice / BUY_SELL_SCALE_DE, nInfo);
		else
		{
			int vPrice = nPrice / 10000;//TakeTrader(TakeTrader(m_CommonAttrib.nPrice,nPriceScale), 10000);
			int lPrice = nPrice % 10000;//TakeRemainder(TakeTrader(m_CommonAttrib.nPrice, nPriceScale),10000);
			if (lPrice == 0)
				t_sprintf(szPrice, "%s <c=metal>%d %s<c> %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_7), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), nInfo);
			else
				t_sprintf(szPrice, "%s <c=metal>%d %s<c> <c=metal>%d<c> %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_7), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), lPrice, nInfo);
		}
		strcat(otherzMsg, szPrice);
	}
	
	else if (nGenKind == UOC_NPC_SHOP)
	{
		strcat(otherzMsg, "\n");
		char szPrice[32] = { 0 }, nInfo[4] = { 0 };
		int  ncSellModel = Item[m_ItemData.uId].GetcModel();
		if (ncSellModel == moneyunit_money || ncSellModel == moneyunit_moneya)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_3));
		else if (ncSellModel == moneyunit_xu)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_4));
		else if (ncSellModel == moneyunit_expoint) // vinh du
			t_sprintf(nInfo, "<c=green>%s<c>", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_11));
		else if (ncSellModel == moneyunit_jifen) //tong kim
			t_sprintf(nInfo, "<c=green>%s<c>", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_12));
		else
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_5));
		int  nPrice = Item[m_ItemData.uId].GetPrice();
		if (nPrice < 10000)//
			t_sprintf(szPrice, "%s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), nPrice / BUY_SELL_SCALE_DE, nInfo);
		else
		{
			int vPrice = nPrice / 10000;//TakeTrader(TakeTrader(m_CommonAttrib.nPrice,nPriceScale), 10000);
			int lPrice = nPrice % 10000;//TakeRemainder(TakeTrader(m_CommonAttrib.nPrice, nPriceScale),10000);
			if (lPrice == 0)
				t_sprintf(szPrice, "%s %d %s %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), nInfo);
			else
				t_sprintf(szPrice, "%s %d %s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), lPrice, nInfo);
		}
		strcat(otherzMsg, szPrice);
		//strcat(otherzMsg,"\n");
	}

	pdescRichText = CustomRichLabel(otherzMsg, _language_FontPath, __FontSize, nDsize, Color3B::WHITE);
	pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

	if (pdescRichText->getContentSize().width > _nTempOffY)
		_nTempOffY = pdescRichText->getContentSize().width;

	pdescRichText->setPosition(ccp(0, offSet));
	ParentNode_Team->addChild(pdescRichText, 1);
	offSet += pdescRichText->getContentSize().height + 1;





	int nIsBang = Item[m_ItemData.uId].GetIsBang();
	if (nIsBang > 1)
	{
		char szLabel[128] = { 0 };
		t_sprintf(szLabel, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_BANG));
		pHaveLabel = Label::create(szLabel, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial
		
		if (pHaveLabel->getContentSize().width > _nTempOffY)
			_nTempOffY = pHaveLabel->getContentSize().width;

		pHaveLabel->setDimensions(nDsize);

		pHaveLabel->setColor(Color3B::GREEN);
		pHaveLabel->setAnchorPoint(ccp(0, 0));
		pHaveLabel->setPosition(ccp(0, offSet));
		pHaveLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pHaveLabel, 1);
		offSet += pHaveLabel->getContentSize().height + 1;
	}
/*
	if (nItemGenre == item_fusion)
	{//
		    char szIntor[128];
			char pszMsgg[256];
		    int szRows,nMin=0;
		    KTabFile MagicTab;
			ZeroMemory(&pszMsgg, sizeof(pszMsgg));
			ZeroMemory(szIntor, sizeof(szIntor));

			int skillType = 0;
			
		    MagicTab.Load(TABFILE_BIANSHI_PATH);
			skillType = Item[m_ItemData.uId].GetSkillType();
			CCLOG("nItemGenre == item_fusion: SkillType: %d", skillType);
		 
            MagicTab.GetString(skillType ,1,"null",szIntor,sizeof(szIntor));
			
			if (!MagicTab.GetInteger(skillType ,6,1,&nMin)) 
			{
				nMin = 0;
				CCLOG("nItemGenre == item_fusion: !nMin faild");
			}
			else
				CCLOG("nItemGenre == item_fusion: nMin: %d ok",nMin);
		
           // MagicTab.GetInteger(skillType ,6,1,&nMin);   //Ä§·¨µÄË÷Òý

			if (strcmp(szIntor, "null") == 0) {
				strcat(pszMsgg, "<c=Yellow>Chua co du lieu van cuong:<c>");
				strcat(pszMsgg, " \n ");
			} else {
				strcat(pszMsgg, "<c=Yellow>Van cuong: ");
				strcat(pszMsgg, szIntor);
				strcat(pszMsgg, "<c> \n ");
			}
			
			const char* name = Item[m_ItemData.uId].GetName();
			if (name && strstr(name, "专属"))
			    sprintf(szIntor, "<c=cyan>Pham chat: cap %d \n OTP (%d %s)<c>", Item[m_ItemData.uId].GetWengangPin(),nMin,"%%");
			else
		        sprintf(szIntor, "<c=blue>Pham chat: cap %d \n OTP (%d Diem)<c>", Item[m_ItemData.uId].GetWengangPin(),nMin);

		    strcat(pszMsgg, szIntor);
			strcat(pszMsgg, " \n ");
            MagicTab.Clear();

			char SubBuWei[15][128] = {
				"Vu khi",        // 武器
				"Am khi",        // 暗器
				"Y Phuc",      	 // 衣服
				"Nhan",          // 戒子
				"Day chuyen",    // 项链
				"Giay",          // 靴子
				"That lung",     // 腰带
				"Mu",            // 帽子
				"Vong tay",      // 手镯护腕
				"Ngoc boi",      // 玉佩香囊
				"Ngua",          // 马匹
				"Mat na",        // 面具
				"Ao choang",     // 披风
				"Ngu Hanh An",   // 印鉴
				"Trang suc"      // 饰品
			};
	
		  for (int i = 0; i < 6; ++i)  
		  {
			KMagicAttrib nCurAttrib;
			ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
			nCurAttrib = Item[m_ItemData.uId].getaryMagicAttrib(i);//lay thuoc tinh o day
			  
			if (nCurAttrib.nValue[0] > -1)
			{ 
				sprintf(szIntor, "<c=yellow>Loai trang bi co the dung luyen: %s<c>",SubBuWei[nCurAttrib.nValue[0]]);
				strcat(pszMsgg, szIntor);
				strcat(pszMsgg, " \n ");
			}
		  }
		
		pdescRichText = CustomRichLabel(pszMsgg, _language_FontPath, __FontSize, nDsize, Color3B::WHITE);
		pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

		if (pdescRichText->getContentSize().width > _nTempOffY)
			_nTempOffY = pdescRichText->getContentSize().width;

		pdescRichText->setPosition(ccp(0, offSet));
		ParentNode_Team->addChild(pdescRichText, 1);
		offSet += pdescRichText->getContentSize().height + 1;
	}
*/

	//��Ʒ���ơ��ȼ�
	if (nEnChance)
	{//�мӳɵ�
		if (nItemGenre == 0)
		{
			char sItemName[80] = { 0 };
			t_sprintf(sItemName, "%s", nItemName);//ǿ��
			char    TextLevel[128] = { 0 };
			char    TextLevelCuongHoa[128] = { 0 };
			int     LevelItem = nItemLevel;
			if (LevelItem > 10)
			{
				if (LevelItem < 100)
				{
					if (LevelItem % 10 == 0)
						t_sprintf(TextLevelCuongHoa, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem / (LevelItem / 10));
					else
						t_sprintf(TextLevelCuongHoa, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem % 10);
				}
				else if (LevelItem < 1000)
				{
					if (LevelItem % 100 == 0)
						t_sprintf(TextLevelCuongHoa, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem / (LevelItem / 100));
					else
						t_sprintf(TextLevelCuongHoa, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem % 100);
				}
			}
			else
				t_sprintf(TextLevelCuongHoa, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem);

			t_sprintf(TextLevel, "%s +%d", TextLevelCuongHoa, nEnChance);
			strcat(pszMsg, TextLevel);
		}
		else
		{//��װ��
			strcat(pszMsg, nItemName);
		}
	}
	else
	{//�޼ӳɵ�
		if (nItemGenre == 0)
		{//��װ��
			char sItemName[80] = { 0 };
			t_sprintf(sItemName, "%s", nItemName);
			char    TextLevel[128] = { 0 };
			int     LevelItem = nItemLevel;

			if (LevelItem > 10)
			{
				if (LevelItem < 100)
				{
					if (LevelItem % 10 == 0)
						t_sprintf(TextLevel, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem / (LevelItem / 10));
					else
						t_sprintf(TextLevel, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem % 10);
				}
				else if (LevelItem < 1000)
				{
					if (LevelItem % 100 == 0)
						t_sprintf(TextLevel, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem / (LevelItem / 100));
					else
						t_sprintf(TextLevel, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem % 100);
				}
			}
			else
				t_sprintf(TextLevel, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_ITEM"), sItemName, LevelItem);

			strcat(pszMsg, TextLevel);
		}
		else
		{//��װ��
			strcat(pszMsg, nItemName);  //Ten vat pham MINE LEVEL
			if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)
			{
				char nMsg[32] = { 0 };
				t_sprintf(nMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_HT"), nItemLevel);
				strcat(pszMsg, nMsg);
			}
			else if (nItemGenre == item_mine && nParticularType == 131 || nParticularType == 132 || nParticularType == 147)
			{
				char nMsg[32] = { 0 };
				t_sprintf(nMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_CAP_HT"), nItemLevel);
				strcat(pszMsg, nMsg);
			}
			/*else if (nItemLevel>10)
			{
			char nMsg[32]={0};
			t_sprintf(nMsg,"[%d]��",nItemLevel);
			strcat(pszMsg, nMsg);
			}*/
		}  
	}
   
   
	if (m_ShowKind == ITEM_DESC_TPEY_HAVE_EQ)//dang dc trang bi
	{
		char szpMsg[128] = { 0 };
		t_sprintf(szpMsg, "%s%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_HAVE_EQ"),pszMsg);
		ptitleLabel = Label::createWithTTF(szpMsg, _language_FontPath, __FontSize+2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
	}
	else
	{
		ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize+2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
	}


	if (ptitleLabel->getContentSize().width > _nTempOffY)
		_nTempOffY = ptitleLabel->getContentSize().width;

	ptitleLabel->setDimensions(nDsize);

	ptitleLabel->setColor(nItemColor);
	ptitleLabel->setAnchorPoint(ccp(0, 0));
	ptitleLabel->setPosition(ccp(0, offSet));
	ptitleLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
	ParentNode_Team->addChild(ptitleLabel, 1);

	m_size.height = offSet + ptitleLabel->getContentSize().height + 1;


	if (_nTempOffY >= nDsize.width)
		m_size.width = nDsize.width + 10;
	else
		m_size.width = _nTempOffY + 10;

	nDsize.width = m_size.width;

	if (m_ShowKind == ITEM_DESC_TPEY_LINK) //װ�����Ӵ���
	{//���������Ʒ��ͼ��?�����Ⱥ����� ����˵��λ��
		char nItemSprPath[256];
		ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
		if (Item[m_ItemData.uId].GetImagePath())
			t_sprintf(nItemSprPath, "%s", Item[m_ItemData.uId].GetImagePath());
		else
			t_sprintf(nItemSprPath, "%s", "\\spr\\others\\�ʺ�.spr");

		g_StrLower(nItemSprPath);
		int m_nWidth, m_nHeight, nFrams;
		CCTexture2D* bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo, sizeof(nSprInfo));
		CCSize IcoSize = CCSizeMake(56, 56);
		bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur)
		{//56*56
			IcoSor = CCSprite::createWithTexture(bgCur);
			IcoSor->setAnchorPoint(ccp(0, 0));
			IcoSor->setPosition(ccp(2, m_size.height - bgCur->getContentSize().height - 5));
			ParentNode_Team->addChild(IcoSor, 1);

			CCDrawNode* drawNode = NULL;
			CCPoint point[4];
			ccColor4F  m_sColor; //������?
			ccColor4F  m_sColor_; //�߿���ɫ
			m_sColor = ccc4f(0.0, 0.0, 0.0, 0.0); //������?
			m_sColor_ = ccc4f(1.0 * 140 / 255, 1.0, 1.0, 0.5); //�߿���ɫ  140,255,255
															   //m_sColor_ = ccc4f(0.0, 1.0, 0.0, 0.5);
			CCSize _sprSize = IcoSor->getContentSize();
			CCPoint _sprPos = IcoSor->getPosition();

			point[0] = ccp(_sprPos.x, _sprPos.y/*/2 - _sprSize.height / 2 - origin.y / 2*/); //���?
			point[1] = ccp(_sprPos.x + _sprSize.width, _sprPos.y/* / 2 - _sprSize.height / 2 - origin.y / 2*/); //����
			point[2] = ccp(_sprPos.x + _sprSize.width, _sprPos.y + _sprSize.height/* / 2 - origin.y / 2*/); //����
			point[3] = ccp(_sprPos.x, _sprPos.y + _sprSize.height/* / 2 - origin.y / 2*/); //���һ����?

			drawNode = CCDrawNode::create();
			if (drawNode)
			{
				ParentNode_Team->addChild(drawNode, 2);
				drawNode->drawPolygon(point, 4, m_sColor, 0.5, m_sColor_);
			}
		}

		float offsetX = bgCur->getContentSize().width + 10;
		m_size.width += offsetX;

		if (ptitleLabel)
			ptitleLabel->setPositionX(offsetX);
		if (pbaseLabel)
			pbaseLabel->setPositionX(offsetX);
		if (pdescRichText)
			pdescRichText->setPositionX(offsetX);

		if (pdescLabel_2)
			pdescLabel_2->setPositionX(offsetX);

		if (pdescLabel_1)
			pdescLabel_1->setPositionX(offsetX);

		if (pHaveLabel)
			pHaveLabel->setPositionX(offsetX);
		if (potherLabel)
			potherLabel->setPositionX(offsetX);

		if (potherLabel)
			potherLabel->setPositionX(offsetX);

		for (i = 0; i < 6; i++)
		{
			if (magicLabel[i])
				magicLabel[i]->setPositionX(offsetX);

			if (ReqLabel[i])
				ReqLabel[i]->setPositionX(offsetX);
		}

		if (nItemKind == 1)
		{
			for (i = 0; i < 10; i++)
			{
				if (goldSetLabel[i])
					goldSetLabel[i]->setPositionX(offsetX);
			}
		}

	}

	if (nItemGenre == item_equip && nDetailType == equip_mask)
	{//���?
		int nNpcTemplateId = Item[m_ItemData.uId].GetBaseMagic(); //�����к�
		int nNpcTempRow = nNpcTemplateId + 2;
		char ncParam1Key[32];
		g_NpcSetting.GetString(nNpcTempRow, "NpcResType", "", ncParam1Key, sizeof(ncParam1Key));

		KTabFile _npcTpye;
		if (ncParam1Key[0] && _npcTpye.Load("\\settings\\npcres\\��������.txt", TYPE_CONVER_ALL))
		{
			char sprName[64], picTempPath[128];
			_npcTpye.GetString(ncParam1Key, 3, "", picTempPath, sizeof(picTempPath));
			KTabFile _npcRes;
			if (picTempPath[0] && _npcRes.Load("\\settings\\npcres\\��ͨnpc��Դ.txt", TYPE_CONVER_ALL))
			{//"NormalStand2"
				_npcRes.GetString(ncParam1Key, 4, "", sprName, sizeof(sprName));
				_npcRes.Clear();
				t_sprintf(picPath, "\\%s\\%s", picTempPath, sprName);
			}

			if (strstr(picPath, ".spr"))
			{
				g_StrLower(picPath);
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				FramText2D = _getinidata.findinidata_one(picPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (FramText2D)
				{
					_nInterval = nSprInfo.nInterval;
					IR_UpdateTime();
					_nFlipTime = IR_GetCurrentTime();

					picSprite = CCSprite::createWithTexture(FramText2D);
					picSprite->setAnchorPoint(ccp(0, 0));
					picSprite->setPosition(ccp(5, 0));
					ParentNode_Team->addChild(picSprite, 2);

					float offsetX = FramText2D->getContentSize().width + 10;
					m_size.width += offsetX;

					if (ptitleLabel)
						ptitleLabel->setPositionX(offsetX);
					if (pbaseLabel)
						pbaseLabel->setPositionX(offsetX);
					if (pdescRichText)
						pdescRichText->setPositionX(offsetX);

					if (pdescLabel_1)
						pdescLabel_1->setPositionX(offsetX);

					if (pdescLabel_2)
						pdescLabel_2->setPositionX(offsetX);

					if (pHaveLabel)
						pHaveLabel->setPositionX(offsetX);
					if (potherLabel)
						potherLabel->setPositionX(offsetX);

					if (potherLabel)
						potherLabel->setPositionX(offsetX);

					for (i = 0; i < 6; i++)
					{
						if (magicLabel[i])
							magicLabel[i]->setPositionX(offsetX);

						if (ReqLabel[i])
							ReqLabel[i]->setPositionX(offsetX);
					}

				}
			}
		}
		_npcTpye.Clear();

	}


	if (ptitleLabel)
		ptitleLabel->setDimensions(nDsize);
	if (pbaseLabel)
		pbaseLabel->setDimensions(nDsize);

	if (pdescLabel_2)
		pdescLabel_2->setDimensions(nDsize);

	if (pdescLabel_1)
		pdescLabel_1->setDimensions(nDsize);

	if (pHaveLabel)
		pHaveLabel->setDimensions(nDsize);
	if (potherLabel)
		potherLabel->setDimensions(nDsize);

	if (potherLabel)
		potherLabel->setDimensions(nDsize);

	for (i = 0; i < 6; i++)
	{
		if (magicLabel[i])
			magicLabel[i]->setDimensions(nDsize);

		if (ReqLabel[i])
			ReqLabel[i]->setDimensions(nDsize);
	}

	if (nItemKind == 1)
	{
		for (i = 0; i < 10; i++)
		{
			if (goldSetLabel[i])
				goldSetLabel[i]->setDimensions(nDsize);
		}
	}

	ParentNode_Team->setContentSize(m_size);
	
	if (m_ItemData.nRect.origin.y + m_size.height > visibleSize.height)
	{
		m_ItemData.nRect.origin.y = visibleSize.height - m_size.height - 10;
	}

	float x = m_ItemData.nRect.origin.x - m_size.width;
	bak_x = x;

	if (x < origin.x)
	{
		x = m_ItemData.nRect.origin.x/*+m_size.width*/ + m_ItemData.DataW * 28;
		if (m_ShowKind == ITEM_DESC_TPEY_HAVE_EQ)
			x = m_ItemData.nRect.origin.x + m_size.width + 10 + m_ItemData.DataW * 28;
	}

	if (m_ShowKind == ITEM_DESC_TPEY_LINK)
		ParentNode_Team->setPosition(ccp(visibleSize.width / 2, (visibleSize.height - m_size.height) / 2));
	else
		ParentNode_Team->setPosition(ccp(x, m_ItemData.nRect.origin.y));
	
	bool isHaveDurability = false;
	int nGoldID = Item[m_ItemData.uId].GetGoldId();
	bool canStack = Item[m_ItemData.uId].IsStack();
	bool nisKuaiJie = Item[m_ItemData.uId].GetIsKuaiJie();
		char nSprName[128];

		if (nGenKind == 0 || ((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_VIEW))
			return;

		CCPoint nStartPos;
		nStartPos.x = m_size.width + 30;//-m_size.width / 2 + 18;
		nStartPos.y = m_size.height + 1;// -64;

		offsetBtn.x = m_size.width + 30;
		offsetBtn.y = nStartPos.y;

		Vector<MenuItem*> items;

		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_GIVE))
		{
			if (nGenKind == UOC_ITEM_GIVE)
			{
                //ccMessageBox_new("UOC_ITEM_GIVE 1087");
				CCMenuItemImage* ItemThaoConfirm = NULL;
				t_sprintf(nSprName, "\\ui\\btn_equip\\remove.spr");
				g_StrLower(nSprName);
				CCTexture2D* pThaoTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
				if (pThaoTexture)
				{
					char nSprFilePath[64] = { 0 };
					DWORD nFielpahtdwid = g_FileName2Id(nSprName);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
					CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
					CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

					ItemThaoConfirm = CCMenuItemImage::createWithTexture(
						pNormalTexture,
						pSelectedTexture,
						NULL, this, menu_selector(KuiItemdescVN::ThaoDaTauCallBackFunc));
					//ItemThaoConfirm->setPosition(ccp(nStartPos.x+(ItemThaoConfirm->getContentSize().width+2)*0,nStartPos.y));
				}
				items.pushBack(ItemThaoConfirm);
				CCMenu* menu = CCMenu::createWithArray(items);
				menu->alignItemsVerticallyWithPadding(0);

				if (items.size())
					offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
				menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
				this->addChild(menu, 3, 1001);
				return;
			}
			else
			{
                //ccMessageBox_new("!UOC_ITEM_GIVE 1119");
				CCMenuItemImage* ItemThemConfirm = NULL;
				t_sprintf(nSprName, "\\ui\\btn_equip\\add_in.spr");//them vao
				g_StrLower(nSprName);
				CCTexture2D* pThemTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
				if (pThemTexture)
				{
					char nSprFilePath[64] = { 0 };
					DWORD nFielpahtdwid = g_FileName2Id(nSprName);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
					CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
					CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

					ItemThemConfirm = CCMenuItemImage::createWithTexture(
						pNormalTexture,
						pSelectedTexture,
						NULL, this, menu_selector(KuiItemdescVN::ThemDaTauCallBackFunc));
					//ItemThemConfirm->setPosition(ccp(nStartPos.x+(ItemThemConfirm->getContentSize().width+2)*0,nStartPos.y));
				}
				items.pushBack(ItemThemConfirm);
				CCMenu* menu = CCMenu::createWithArray(items);
				menu->alignItemsVerticallyWithPadding(0);

				if (items.size())
					offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
				menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
				this->addChild(menu, 3, 1001);
				return;
			}
		}

		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCSHOP) || ((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_PLAYERSHOP))
		{
			if (m_ItemData.uGenre == UOC_EX_BOX1 || nGenKind == UOC_NPC_SHOP)
			{
                //mua vat pham nguoi choi khac
				CCMenuItemImage* ItemMuaConfirm = NULL;
				t_sprintf(nSprName, "\\ui\\btn_equip\\buy.spr");//mua
				g_StrLower(nSprName);
				CCTexture2D* pBuyTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
				if (pBuyTexture)
				{
					char nSprFilePath[64] = { 0 };
					DWORD nFielpahtdwid = g_FileName2Id(nSprName);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
					CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
					CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

					ItemMuaConfirm = CCMenuItemImage::createWithTexture(
						pNormalTexture,
						pSelectedTexture,
						NULL, this, menu_selector(KuiItemdescVN::BuyPlayerCallBackFunc));
				}

				items.pushBack(ItemMuaConfirm);
				CCMenu* menu = CCMenu::createWithArray(items);
				menu->alignItemsVerticallyWithPadding(0);

				if (items.size())
					offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
				menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
				this->addChild(menu, 3, 1001);
				return;
			}

			if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_PLAYERSHOP))
				return;

			CCMenuItemImage* itemmaiConfirm = NULL;
			t_sprintf(nSprName, "\\ui\\btn_equip\\sell.spr");
			g_StrLower(nSprName);
			CCTexture2D* pMaiTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pMaiTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				itemmaiConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::maiCallBackFunc));
			}

			CCMenuItemImage* itemxiuConfirm = NULL;
			t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\fix.spr");
			g_StrLower(nSprName);
			CCTexture2D* pXiuTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pXiuTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				itemxiuConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::xiuCallBackFunc));
			}
			if (isHaveDurability)
				items.pushBack(itemxiuConfirm);

			items.pushBack(itemmaiConfirm);
			
			CCMenu* menu = CCMenu::createWithArray(items);
			menu->alignItemsVerticallyWithPadding(0);

			if (items.size())
				offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
			menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
			this->addChild(menu, 3, 1001);
			return;
		}

		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_TRADE))
		{
			int bLock = g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_LOCKED, 0);
	   
			/*
				if (Item[handNode->getCustomTag()].GetLockItem()->IsLockItem())
				{
					char str[128] = { 0 };
					t_sprintf(str, "%s", translate(strCoreInfo["ThrowError1"].c_str()).c_str());
					ccMessageBox_new(str, "", true);
				}
				else if (Item[handNode->getCustomTag()].IsGold() || Item[handNode->getCustomTag()].IsPlatina())
				{
					char str[128] = { 0 };
					t_sprintf(str, "%s", translate(strCoreInfo["ThrowError2"].c_str()).c_str());
					ccMessageBox_new(str, "", true);
				}
			*/
			
			if (nGenKind == UOC_TO_BE_TRADE && !bLock)
			{
				CCMenuItemImage* ItemThaoConfirm = NULL;
				t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\remove.spr");
				g_StrLower(nSprName);
				CCTexture2D* pThaoTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
				if (pThaoTexture)
				{
					char nSprFilePath[64] = { 0 };
					DWORD nFielpahtdwid = g_FileName2Id(nSprName);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
					CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
					CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

					ItemThaoConfirm = CCMenuItemImage::createWithTexture(
						pNormalTexture,
						pSelectedTexture,
						NULL, this, menu_selector(KuiItemdescVN::ThaoTradeCallBackFunc));
				}
				items.pushBack(ItemThaoConfirm);
				CCMenu* menu = CCMenu::createWithArray(items);
				menu->alignItemsVerticallyWithPadding(0);

				if (items.size())
					offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
				menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
				this->addChild(menu, 3, 1001);
				return;
			}
			else if ((nGenKind == UOC_ITEM_TAKE_WITH || UOC_STORE_BOX) && !bLock && pLockItem->nState == 0)//fix giao dich nut bi an 
			{
				CCMenuItemImage* ItemThemConfirm = NULL;
				t_sprintf(nSprName, "\\ui\\btn_equip\\add_in.spr");//them vao
				g_StrLower(nSprName);
				CCTexture2D* pThemTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
				if (pThemTexture)
				{
					char nSprFilePath[64] = { 0 };
					DWORD nFielpahtdwid = g_FileName2Id(nSprName);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
					CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
					CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

					ItemThemConfirm = CCMenuItemImage::createWithTexture(
						pNormalTexture,
						pSelectedTexture,
						NULL, this, menu_selector(KuiItemdescVN::ThemTradeCallBackFunc));
				}
				items.pushBack(ItemThemConfirm);
				CCMenu* menu = CCMenu::createWithArray(items);
				menu->alignItemsVerticallyWithPadding(0);

				if (items.size())
					offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
				menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
				this->addChild(menu, 3, 1001);
				return;
			}
			return;
		}
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_ITEMBOX_EX) && nGenKind == UOC_ITEM_EX)
		{
			CCMenuItemImage* ItemLayRaConfirm = NULL;
			t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\get.spr");
			g_StrLower(nSprName);
			CCTexture2D* pLayraTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pLayraTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				ItemLayRaConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::GetCallBackFunc));
				ItemLayRaConfirm->setTag(nGenKind);
			}
			items.pushBack(ItemLayRaConfirm);
			CCMenu* menu = CCMenu::createWithArray(items);
			menu->alignItemsVerticallyWithPadding(0);

			if (items.size())
				offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
			menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
			this->addChild(menu, 3, 1001);
			return;
		}
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_STORE))
		{
			if (nGenKind != UOC_ITEM_TAKE_WITH)
			{
				CCMenuItemImage* ItemLayRaConfirm = NULL;
				t_sprintf(nSprName, "\\ui\\btn_equip\\get.spr");
				g_StrLower(nSprName);
				CCTexture2D* pLayraTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
				if (pLayraTexture)
				{
					char nSprFilePath[64] = { 0 };
					DWORD nFielpahtdwid = g_FileName2Id(nSprName);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
					CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
					CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

					ItemLayRaConfirm = CCMenuItemImage::createWithTexture(
						pNormalTexture,
						pSelectedTexture,
						NULL, this, menu_selector(KuiItemdescVN::GetCallBackFunc));
					ItemLayRaConfirm->setTag(nGenKind);
				}
				items.pushBack(ItemLayRaConfirm);
				CCMenu* menu = CCMenu::createWithArray(items);
				menu->alignItemsVerticallyWithPadding(0);

				if (items.size())
					offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
				menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
				this->addChild(menu, 3, 1001);
				return;
			}
			else
			{
				CCMenuItemImage* itemcunConfirm = NULL;
				t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\store.spr");
				g_StrLower(nSprName);
				CCTexture2D* pStoreTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
				if (pStoreTexture)
				{
					char nSprFilePath[64] = { 0 };
					DWORD nFielpahtdwid = g_FileName2Id(nSprName);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
					CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
					t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
					CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

					itemcunConfirm = CCMenuItemImage::createWithTexture(
						pNormalTexture,
						pSelectedTexture,
						NULL, this, menu_selector(KuiItemdescVN::kuoExCallBackFunc));//chuCallBackFunc));

				}

				items.pushBack(itemcunConfirm);
				CCMenu* menu = CCMenu::createWithArray(items);
				menu->alignItemsVerticallyWithPadding(0);

				if (items.size())
					offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
				menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
				this->addChild(menu, 3, 1001);

				//int exStore = (int)Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExBoxId;

				//for(int j = 0; j < exStore; j++)
				//{
				//	CCMenuItemImage *itemExConfirm = NULL;
				//	t_sprintf(nSprName,"\\ui\\btn_equip\\store%d.spr",j+1);
				//	g_StrLower(nSprName);
				//	CCTexture2D *pStoreTexture = _getinidata.getinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
				//	if (pStoreTexture)
				//	{
				//		char nSprFilePath[64]={0};
				//		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				//		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
				//		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				//		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
				//		CCTexture2D * pSelectedTexture= CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				//		//room_exbox1
				//		itemExConfirm = CCMenuItemImage::createWithTexture(
				//			pNormalTexture,
				//			pSelectedTexture,
				//			NULL,this,menu_selector(KuiItemdesc::kuoExCallBackFunc));
				//		itemExConfirm->setPosition(ccp(nStartPos.x+(itemExConfirm->getContentSize().width+2)*(j+1),nStartPos.y));
				//		
				//		if(j==0)
				//			itemExConfirm->setTag(room_exbox1);
				//		else if(j==1)
				//			itemExConfirm->setTag(room_exbox2);
				//		else
				//			itemExConfirm->setTag(room_exbox3);

				//		menu->addChild(itemExConfirm);
				//	}
				//}


				return;
			}
		}


		if (nGenKind == UOC_EQUIPTMENT)
		{
			CCMenuItemImage* ItemThaoConfirm = NULL;
			t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\remove.spr");
			g_StrLower(nSprName);
			CCTexture2D* pThaoTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pThaoTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				ItemThaoConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::ThaoCallBackFunc));
			}

			CCMenuItemImage* itemLianConfirm = NULL;
			t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\ad.spr");
			g_StrLower(nSprName);
			CCTexture2D* pLianTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pLianTexture)
			{
				//ccMessageBox_new("pLianTexture 1522");
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				itemLianConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::lianCallBackFunc));
			}

			CCMenuItemImage* itemxiuConfirm = NULL;
			t_sprintf(nSprName, "\\ui\\btn_equip\\fix.spr");
			g_StrLower(nSprName);
			CCTexture2D* pXiuTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pXiuTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				itemxiuConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::xiuCallBackFunc));
			}

			//if (isHaveDurability)
			if (Item[m_ItemData.uId].GetDurability() > 0)
				items.pushBack(itemxiuConfirm);

			items.pushBack(ItemThaoConfirm);
			items.pushBack(itemLianConfirm);//rao
			
			CCMenu* menu = CCMenu::createWithArray(items);
			menu->alignItemsVerticallyWithPadding(0);

			if (items.size())
				offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
			menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
			this->addChild(menu, 3, 1001);
			return;
		}

		CCMenuItemImage* itemchuanConfirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_equip\\use.spr");
		g_StrLower(nSprName);
		CCTexture2D* pChuanTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pChuanTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			itemchuanConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::chuanCallBackFunc));
		}

		CCSize bgCurSize = itemchuanConfirm->getContentSize();

		CCMenuItemImage* itemLianConfirm = NULL;
		t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\ad.spr");
		g_StrLower(nSprName);
		CCTexture2D* pLianTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pLianTexture)
		{
            //ccMessageBox_new("pLianTexture 1522");
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			itemLianConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::lianCallBackFunc));
		}

		CCMenuItemImage* itemdiuConfirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_equip\\throw.spr");//vut nem
		g_StrLower(nSprName);
		CCTexture2D* pThrowTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pThrowTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			itemdiuConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::diuCallBackFunc));
		}

			CCMenuItemImage* ItemDinh = NULL;
			t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\dinh.spr");
			g_StrLower(nSprName);
			CCTexture2D* pDinhTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pDinhTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				ItemDinh = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::DinhItemCallBackFunc));
			}

			CCMenuItemImage* ItemDinhThao = NULL;
			t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\dinhthao.spr");
			g_StrLower(nSprName);
			CCTexture2D* pDinhThaoTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pDinhThaoTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				ItemDinhThao = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::DinhThaoItemCallBackFunc));
			}


		CCMenuItemImage* itemchaiConfirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_equip\\separate.spr");//tach vat pham
		g_StrLower(nSprName);
		CCTexture2D* pChaiTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pChaiTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			itemchaiConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::BreakItemBackFunc));
		}

		CCMenuItemImage* key_1Confirm = NULL;
		t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\key_1.spr");
		g_StrLower(nSprName);
		CCTexture2D* pKey_1Texture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pKey_1Texture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			key_1Confirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::kuaiCallBackFunc));
			key_1Confirm->setTag(0);
		}

		CCMenuItemImage* key_2Confirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_equip\\key_2.spr");
		g_StrLower(nSprName);
		CCTexture2D* pKey_2Texture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pKey_2Texture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			key_2Confirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::kuaiCallBackFunc));
			key_2Confirm->setTag(1);
		}

		CCMenuItemImage* key_3Confirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_equip\\key_3.spr");
		g_StrLower(nSprName);
		CCTexture2D* pKey_3Texture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pKey_3Texture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			key_3Confirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::kuaiCallBackFunc));
			key_3Confirm->setTag(2);
		}

		//Gop
		CCMenuItemImage* ItemGopConfirm = NULL;
		t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\join.spr");
		g_StrLower(nSprName);
		CCTexture2D* pJoinTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pJoinTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			ItemGopConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::GopCallBackFunc));
		}
		
		
		CCMenuItemImage* DinhGiaConfirm = NULL;
		t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\dinhgia.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDinhGiaTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pDinhGiaTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			DinhGiaConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::DinhGiaCallBackFunc));
		}
		
		
		CCMenuItemImage* ItemHandBagConfirm = NULL;
		t_sprintf(nSprName,"%s", "\\ui\\btn_equip\\handbag.spr");
		g_StrLower(nSprName);
		CCTexture2D* pHandBagTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pHandBagTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			ItemHandBagConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiItemdescVN::kuoExCallBackFunc));
		}
		
		
			CCMenuItemImage* itemxiuConfirm = NULL;
			t_sprintf(nSprName, "\\ui\\btn_equip\\fix.spr");
			g_StrLower(nSprName);
			CCTexture2D* pXiuTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pXiuTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				itemxiuConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiItemdescVN::xiuCallBackFunc));
			}


		

		
		ItemHandBagConfirm->setTag(room_equipmentex);

		items.pushBack(itemchuanConfirm);//su dung
		items.pushBack(itemLianConfirm);//rao
		
		if (Item[m_ItemData.uId].GetDurability() > 0)
			items.pushBack(itemxiuConfirm);
		
		if (pLockItem->nState == 0)
			items.pushBack(DinhGiaConfirm);//dinh gia ban
		if (nItemKind != 1 && pLockItem->nState == 0)
			items.pushBack(itemdiuConfirm); //vut item
		if (nItemGenre == item_equip)
		{
			if (pLockItem->nState == 0 || pLockItem->nState == 1)
				items.pushBack(ItemDinh);//Bind Item
			if (pLockItem->nState == -1)
				items.pushBack(ItemDinhThao);//UnBindItem
		}
		else if (nItemGenre == item_medicine || nItemGenre == item_mine)
		{
			if (canStack)
			{
				items.pushBack(itemchaiConfirm);//tach
				items.pushBack(ItemGopConfirm);//gop
			}
			if (nisKuaiJie) // config trong file txt co cho dc len phim hay khong
			{
				items.pushBack(key_1Confirm);
				items.pushBack(key_2Confirm);
				items.pushBack(key_3Confirm);
			}
		}
		else if (nItemGenre == item_townportal)
		{
			items.pushBack(key_1Confirm);
			items.pushBack(key_2Confirm);
			items.pushBack(key_3Confirm);
		}
		else
		{
			if (nItemGenre == item_task)
				items.eraseObject(itemchuanConfirm);
			if (canStack)
			{
				items.pushBack(ItemGopConfirm);
				items.pushBack(itemchaiConfirm);
			}

		}
		if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExItemId)
		{
			items.pushBack(ItemHandBagConfirm);
		}

		CCMenu* menu = CCMenu::createWithArray(items);
		menu->alignItemsVerticallyWithPadding(0);

		if (m_ItemData.nRect.origin.y + m_size.height - ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() < 0)
			ParentNode_Team->setPositionY(ParentNode_Team->getPositionY() - (m_ItemData.nRect.origin.y + m_size.height - ((CCMenuItemImage*)items.back())->getContentSize().height * items.size()));

		if (items.size())
			offsetBtn.y -= ((CCMenuItemImage*)items.back())->getContentSize().height * items.size() / 2;
		menu->setPosition(ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y);
		this->addChild(menu, 3, 1001);
	
}




void       KuiItemdescVN::setLayerPosY(float y)
{
	CCMenu* menu = (CCMenu*)this->getChildByTag(1001);
	if (menu)
		menu->setPositionY(y + offsetBtn.y);
	if (ParentNode_Team)
		return ParentNode_Team->setPositionY(y);
	
}
void       KuiItemdescVN::setLayerPosX(float x)
{
	CCMenu* menu = (CCMenu*)this->getChildByTag(1001);
	if (menu)
		menu->setPositionX(x + offsetBtn.x);
	if (ParentNode_Team)
		return ParentNode_Team->setPositionX(x);
}

void       KuiItemdescVN::setLayerPos(Point _pos)
{
	CCMenu* menu = (CCMenu*)this->getChildByTag(1001);
	if (menu)
		menu->setPosition(ccp(_pos.x + offsetBtn.x, _pos.y + offsetBtn.y));
	if (ParentNode_Team)
		return ParentNode_Team->setPosition(_pos);
}




void KuiItemdescVN::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
		if (ptitleLabel)
		{

		}

		if (needOff)
			{
			if (m_callfun && m_callbackListener)
				(m_callbackListener->*m_callfun)(NULL);
			this->removeFromParentAndCleanup(true);
			}
	}
}


void KuiItemdescVN::ThemDaTauCallBackFunc(CCObject* pSender)
{
	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}

    bool test1 = Player[CLIENT_PLAYER_INDEX].m_CUnlocked;
    bool test2 = Player[CLIENT_PLAYER_INDEX].m_nChestPW;

	if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
		return;
	}

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_give);

	needOff = true;
}


void KuiItemdescVN::ThaoDaTauCallBackFunc(CCObject* pSender)
{
	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_GIVE;

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_equipment);

	needOff = true;
}

void KuiItemdescVN::ThemTradeCallBackFunc(CCObject* pSender)
{
    //goi su kien them vat pham vao giao dich
    //ccMessageBox_new("them vao giao dich");
	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}

	char str[256];
	int bLock = g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_LOCKED, 0);
	int bOtherLock = g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_OTHER_LOCKED, 0);
	if (bLock)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Trade_Player_Locked"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	if (bOtherLock)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Trade_Other_Player_Locked"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	
    //ccMessageBox_new("them vao giao dich");
	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
    //CCLOG("uGenre 1844: %d-%d-%d-%d", m_ItemData.uGenre, m_ItemData.uId, m_ItemData.DataX, m_ItemData.DataY);
    //t_sprintf(str, "1844: %d-%d-%d-%d", m_ItemData.uGenre, m_ItemData.uId, m_ItemData.DataX, m_ItemData.DataY);
    //ccMessageBox_new(str);
    if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_trade);

	needOff = true;
}

void KuiItemdescVN::ThaoTradeCallBackFunc(CCObject* pSender)
{
	//thao item ra
	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}

	char str[256];
	int bLock = g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_LOCKED, 0);
	int bOtherLock = g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_OTHER_LOCKED, 0);
	if (bLock)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Trade_Player_Locked"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	if (bOtherLock)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Trade_Other_Player_Locked"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_TO_BE_TRADE;

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_equipment);

	needOff = true;
}
void KuiItemdescVN::chuanCallBackFunc(CCObject* pSender)//su dung
{
	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}


	if (m_ItemData.uId > 0 && m_ItemData.uId < MAX_ITEM)
	{
		/*if (Item[m_ItemData.uId].GetGenre() == item_equip && g_pCoreShell->GetAutoplayid())
		{
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Khong the su dung vat pham khi auto!!");
			return;
		}*/
//        char str[256];
//        t_sprintf(str, "m_CUnlocked: %s-%d", Player[CLIENT_PLAYER_INDEX].m_CUnlocked, Player[CLIENT_PLAYER_INDEX].m_nChestPW);
//        ccMessageBox_new(str);
        if (Player[CLIENT_PLAYER_INDEX].m_CUnlocked == '\0') {
            // G�n gi?tr? cho m_CUnlocked n?u n?l?null
            //Player[CLIENT_PLAYER_INDEX].m_CUnlocked = '1';
        }
        else
        {
            if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
            {
                if (Item[m_ItemData.uId].GetGenre() == item_equip)
                {
                    Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
                    return;
                }
            }
        }

	}
	else
		return;

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;

	int  nItemGenre = Item[m_ItemData.uId].GetGenre();
	if (nItemGenre != item_equip && Item[m_ItemData.uId].GetStackNum() == 1)
		needOff = true;

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_USE_ITEM, (long)(&Obj), UOC_ITEM_TAKE_WITH);


	needOff = true;
}

void KuiItemdescVN::diuCallBackFunc(CCObject* pSender)// nem
{
	
	char pTemp[128];
	if (Item[m_ItemData.uId].GetLockItem()->IsLockItem())
	{
		t_sprintf(pTemp, "%d",translate(strCoreInfo["ThrowError1"].c_str()).c_str());
		ccMessageBox_new(pTemp);
		return;
	}
	if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
	{
		t_sprintf(pTemp, "%s",translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
		ccMessageBox_new(pTemp);
		return;
	}

	bool isYes = false;
	if (g_pCoreShell && g_pCoreShell->GetAutoplayid())
		isYes = true;
	
	if (Item[m_ItemData.uId].IsGold() || Item[m_ItemData.uId].IsPlatina())
	{
		t_sprintf(pTemp, "%s",translate(strCoreInfo["ThrowError2"].c_str()).c_str());
		ccMessageBox_new(pTemp);
	}
	else
	{
		Player[CLIENT_PLAYER_INDEX].AutoAwayItem(Item[m_ItemData.uId].GetID(), isYes);
	}

	needOff = true;

}
void KuiItemdescVN::maiCallBackFunc(CCObject* pSender)//ban
{
	if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
		return;
	}
	
	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_TRADE_NPC_SELL, (long)(&Obj), 0);
	needOff = true;
}

void KuiItemdescVN::kuaiCallBackFunc(CCObject* pSender) // phim tat
{
	if (!pSender)
		return;

	CCMenuItemImage* pTemp = (CCMenuItemImage*)pSender;

	/*if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_immediacy);*/

	for (int i = 0; i < MAX_IMMEDIACY_ITEM; i++)
	{
		if (g_FileName2Id(Item[m_ItemData.uId].GetName()) == Player[CLIENT_PLAYER_INDEX].m_ItemList.m_refItem[i].nameID)
			return;
	}
	Player[CLIENT_PLAYER_INDEX].ApplyCreateItemRef(m_ItemData.uId, pTemp->getTag());
	needOff = true;
}


void KuiItemdescVN::kuoExCallBackFunc(CCObject* pSender)
{
	CCMenuItemImage* itemExConfirm = (CCMenuItemImage*)pSender;

	int exBox = room_repository;
	/*if(itemExConfirm)
		exBox = itemExConfirm->getTag();*/

	if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
		return;
	}

	if (((KgameWorldVN*) g_GameWorld)->CheckOpenUI(UOC_STORE_BOX))
	{
		exBox = 1;//g_KuistoreBox->GetCurRoom();
		if (!exBox)
			exBox = room_repository;

		if (!exBox || exBox == UOC_STORE_BOX)
			exBox = room_repository;

		if (exBox == UOC_EX_BOX1)
			exBox = room_exbox1;
		if (exBox == UOC_EX_BOX2)
			exBox = room_exbox2;
		if (exBox == UOC_EX_BOX3)
			exBox = room_exbox3;
	}
	else
	{
		if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExItemId)
		{
			exBox = itemExConfirm->getTag();
			if (exBox != room_equipmentex)
				return;
		}
	}

	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), exBox);

	needOff = true;
}

void KuiItemdescVN::GetCallBackFunc(CCObject* pSender)//hanh trang
{
	if (!pSender)
		return;

	CCMenuItemImage* ItemLayRaConfirm = (CCMenuItemImage*)pSender;

	int nkind = 0;
	if (ItemLayRaConfirm)
		nkind = ItemLayRaConfirm->getTag();

	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}
	
	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = static_cast<UIOBJECT_CONTAINER>(nkind);
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_equipment);
	needOff = true;
}
 
//BreakItem 1
void KuiItemdescVN::BreakItemBackFunc(CCObject* pSender)
{
	if(this->getChildByTag(1005))
		return;
	
	if (m_ItemData.uId > 0 && m_ItemData.uId < MAX_ITEM)
	{
		if (Item[m_ItemData.uId].GetGenre() == 0)
		{
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["SplitError"].c_str()).c_str());
			return;
		}
	}
	
	char temp[1024];
	t_sprintf(temp, "%s", translate(strCoreInfo["ITEM_DESC_QUANTITY"].c_str()).c_str() );
	CCLayer* saveBreakLayer = KuigetStringVN::create(temp, 1, 99, NULL, NULL, 1, this, callfuncN_selector(KuiItemdescVN::closeBreakItemBackFunc), 1);
	m_BreakPadIsOpen = true;

	saveBreakLayer->setPosition( this->getPositionX() - 120, saveBreakLayer->getPositionY());
	//ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y
	this->addChild(saveBreakLayer, ORDER_COUNT, 1005);

}

//BreakItem 2 tach item
void KuiItemdescVN::closeBreakItemBackFunc(CCNode* pNode)
{
	if (pNode)
	{
		int  nCount = 1;
		
		KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre = m_ItemData.uGenre;
		Obj.Obj.uId = m_ItemData.uId;
		Obj.Region.h = m_ItemData.DataX;
		Obj.Region.v = m_ItemData.DataY;
		Obj.Region.Width = m_ItemData.DataW;
		Obj.Region.Height = m_ItemData.DataH;
		Obj.eContainer = UOC_ITEM_TAKE_WITH;

		char nTempStr[64];
		t_sprintf(nTempStr,"%s", pNode->GetTagbyKey().c_str());
		nCount = g_Atoui(nTempStr);

		if (nCount <= 0)
			nCount = 1;

		if (g_pCoreShell)
		{
			g_pCoreShell->OperationRequest(GOI_NPC_ITEM_BREAK, (long)(&Obj), nCount);
		}
	}
	m_BreakPadIsOpen = false;
	needOff = true;
}

//mua item 1
void KuiItemdescVN::BuyCallBackFunc(CCObject* pSender)
{
	if(this->getChildByTag(1005))
		return;
	if (m_ItemData.uId < 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}
	char temp[1024];
	t_sprintf(temp, "%s", translate(strCoreInfo["ITEM_DESC_QUANTITY"].c_str()).c_str() );
	CCLayer* savemonyLayer = KuigetStringVN::create(temp, 1, 999, NULL, NULL, 2, this, callfuncN_selector(KuiItemdescVN::closesavemonybiaoPadCallback), 1);
	m_buyPadIsOpen = true;
 
	savemonyLayer->setPosition( this->getPositionX() - 120, savemonyLayer->getPositionY());
	//ParentNode_Team->getPositionX() + offsetBtn.x, ParentNode_Team->getPositionY() + offsetBtn.y
	this->addChild(savemonyLayer, ORDER_COUNT, 1005);

}

void KuiItemdescVN::BuyPlayerCallBackFunc(CCObject* pSender)
{
	if (m_ItemData.uId < 0 || m_ItemData.uId >= MAX_ITEM)
	{
	    char str[256];
	    t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
	    ccMessageBox_new(str);
		return;
	}
	
	int  nCount = 1;
/*    CCLOG("MUA VAT PHAM uID: %d-uGenre: %d-m_ShowKind: %d", m_ItemData.uId, m_ItemData.uGenre, m_ShowKind);*/

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer    = UOC_PLAYERSHOP;
	if  (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_TRADE_PLAYER_BUY,(unsigned long)(&Obj), g_GameWorld->m_PlayerShopUID);
	
	needOff = true;
}
//mua item so luong 2
void KuiItemdescVN::closesavemonybiaoPadCallback(CCNode* pNode)
{
	if (pNode)
	{
		int  nCount = 1;

		KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre = m_ItemData.uGenre;
		Obj.Obj.uId = m_ItemData.uId;
		Obj.Region.h = m_ItemData.DataX;
		Obj.Region.v = m_ItemData.DataY;
		Obj.Region.Width = m_ItemData.DataW;
		Obj.Region.Height = m_ItemData.DataH;
		Obj.eContainer = UOC_NPC_SHOP;

		char nTempStr[64];
		t_sprintf(nTempStr,"%s", pNode->GetTagbyKey().c_str());
		nCount = g_Atoui(nTempStr);

		if (nCount <= 0)
			nCount = 1;


		if (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_TRADE_NPC_BUY, (long)(&Obj), nCount);
	}
	m_buyPadIsOpen = false;
	needOff = true;
}

void KuiItemdescVN::xiuCallBackFunc(CCObject* pSender) // sua
{
	if (m_ItemData.uId > 0 && m_ItemData.uId < MAX_ITEM)
	{
		if (Item[m_ItemData.uId].GetGenre() != item_equip)
		{
			char str[256];
			t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		}
	}
	else
		return;

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData.uGenre;
	Obj.Obj.uId = m_ItemData.uId;
	Obj.Region.h = m_ItemData.DataX;
	Obj.Region.v = m_ItemData.DataY;
	Obj.Region.Width = m_ItemData.DataW;
	Obj.Region.Height = m_ItemData.DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_TRADE_NPC_REPAIR, (long)(&Obj), 0);
	needOff = true;
}

void KuiItemdescVN::lianCallBackFunc(CCObject* pSender)//rao
{
	if (g_GameWorld)
	{
		char nTempStrVer[80];
		ZeroMemory(nTempStrVer, sizeof(nTempStrVer));
		t_sprintf(nTempStrVer, "<%s>", Item[m_ItemData.uId].GetName());
		g_GameWorld->setInputMsg(nTempStrVer);
		int fkItemId = Item[m_ItemData.uId].GetID();	//add by tuanln
		Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = fkItemId;
		nlinkItemData.setID(fkItemId);
		nlinkItemData.setName(translate(Item[m_ItemData.uId].GetName()).c_str());//fix by tuanln viet hoa ten itemchat
		nlinkItemData.setColor(Item[m_ItemData.uId].GetColor());
	}
	needOff = true;
}
void KuiItemdescVN::GopCallBackFunc(CCObject* pSender)// gop combineitem by tuanln
{
	if (!g_pCoreShell) return;
	
	//limit time nut bam
	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime; 

	if (nBakChickTime>0 && nCurChicktime-nBakChickTime<=5)
	{
		MessageBox("Thao tác quá nhanh, thử lại sau vài giây","Thông báo");
		return;
	}
	
	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}
	
	if (Item[m_ItemData.uId].GetStackNum() >= 200)
	{
		ccMessageBox_new("Vật phẩm đã xếp chồng tối đa!");
		return;
	}
	
	if ((Item[m_ItemData.uId].GetGenre() != 0) && Item[m_ItemData.uId].IsStack())
	{
		PLAYER_COMBINE_ITEM cmdCombine; //fix by tuanln gop item
		cmdCombine.ProtocolType = c2s_player_combine_item;
		cmdCombine.m_ID = Item[m_ItemData.uId].GetID();
		cmdCombine.nPlace = pos_equiproom;
		if (g_pClient)
			g_pClient->SendPackToServer((BYTE*)&cmdCombine, sizeof(PLAYER_COMBINE_ITEM));

		/*PLAYER_SELL_ITEM_COMMAND PlayerSell;
		PlayerSell.ProtocolType = c2s_npctalk;
		PlayerSell.m_ID = Item[m_ItemData.uId].GetID();
		PlayerSell.m_ClinetKind = pos_equiproom;
		if (g_pClient)
			g_pClient->SendPackToServer((BYTE*)&PlayerSell, sizeof(PLAYER_SELL_ITEM_COMMAND));*/
	}
	needOff = true;
}
void KuiItemdescVN::ThaoCallBackFunc(CCObject* pSender)
{
	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
		return;
	}
//    char str[256];
//    t_sprintf(str, "m_CUnlocked: %s-%d", Player[CLIENT_PLAYER_INDEX].m_CUnlocked, Player[CLIENT_PLAYER_INDEX].m_nChestPW);
//    ccMessageBox_new(str);
    if (Player[CLIENT_PLAYER_INDEX].m_CUnlocked == '\0') {
        // G�n gi?tr? cho m_CUnlocked n?u n?l?null
        //Player[CLIENT_PLAYER_INDEX].m_CUnlocked = '1';
    }
    else {
        if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW) {
            Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
            return;
        }
    }

	if (g_pCoreShell)
	{
	/*	if (g_pCoreShell->GetAutoplayid())
		{
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("khong the nem vat pham khi auto!!!");
			return;
		}*/
		g_pCoreShell->AutoChangeItem(m_ItemData.uId);
	}
	needOff = true;
}

void KuiItemdescVN::BuyItemCallBackFunc(int p_dwNpcID, char p_playername[64], char p_shopname[64])//add by khanh
{
    // Create a JSON object
    Document document;
    document.SetObject();
    char buf_npcID[64];
    sprintf(buf_npcID, "%d", p_dwNpcID);
    INT intValue = p_dwNpcID;
    UINT uintValue = static_cast<UINT>(intValue);
    // Add data to the JSON object
    
    char strAcc[32];
    char strPas[64];
    char c_psWd[64];
    ZeroMemory(strAcc, sizeof(strAcc));
    ZeroMemory(strPas, sizeof(strPas));
    ZeroMemory(c_psWd, sizeof(c_psWd));
    std::string psWd;
    KIniFile accinfo;
    if (accinfo.Load(ACC_FILE_PATH, true))
    {
        accinfo.GetString("info", "acc", "", strAcc, sizeof(strAcc));
        accinfo.GetString("info", "pas", "", c_psWd, sizeof(c_psWd));
        accinfo.Clear();
    }
    //CCLOG("c_psWd: %s", c_psWd);
    KSG_StringToMD5String(strPas, c_psWd);
    //CCLOG("strPas: %s", strPas);
    
    rapidjson::Value UsName(strAcc, document.GetAllocator());
    rapidjson::Value PsWord(strPas, document.GetAllocator());
    //rapidjson::Value PlayerName(p_playername);
    rapidjson::Value PlayerName(p_playername, document.GetAllocator());
    //rapidjson::Value PlayerShopId("46338");
    rapidjson::Value PlayerShopId(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerShopName(p_shopname, document.GetAllocator());
    rapidjson::Value puintValue(buf_npcID, document.GetAllocator());
    document.AddMember("UsName", UsName, document.GetAllocator());
    document.AddMember("PsWord", PsWord, document.GetAllocator());
    document.AddMember("PlayerName", PlayerName, document.GetAllocator());
    document.AddMember("PlayerShopId", PlayerShopId, document.GetAllocator());
    document.AddMember("PlayerShopName", PlayerShopName, document.GetAllocator());
    document.AddMember("nIdx", puintValue, document.GetAllocator());
    
    // Convert the JSON object to a string
    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);
    document.Accept(writer);
    
    std::string jsonString = buffer.GetString();
    
    HttpRequest* request = new HttpRequest();
    request->setUrl("https://volam1ctcmobile.com/api/buy-item-player-shop");
    request->setRequestType(HttpRequest::Type::POST);
    request->setRequestData(jsonString.c_str(), jsonString.length());
    CCLOG("buy item: %s", jsonString.c_str());
    // Set headers if needed
    request->setHeaders({ "Content-Type: application/json" });
    
    // Set the callback function to handle the API response
    request->setResponseCallback([this, uintValue](HttpClient* client, HttpResponse* response) {
        if (!response) {
            // Handle error
            return;
        }
        
        if (!response->isSucceed()) {
            // Handle API error
            return;
        }
        
        // Process the API response
        std::vector<char>* buffer = response->getResponseData();
        std::string responseString(buffer->begin(), buffer->end());
        
        // Parse the response JSON
        Document responseJson;
        responseJson.Parse(responseString.c_str());
        CCLOG("responseString: %s" ,responseString.c_str());
        rapidjson::Document documentres;
        documentres.Parse(responseString.c_str());
        if(documentres.HasMember("Data"))
        {
            
        }
        
        // Handle the response data
        // ...
    });
    
    // Send the API request
    HttpClient::getInstance()->send(request);
    request->release();

}
//dinh gia
void KuiItemdescVN::DinhGiaCallBackFunc(CCObject* pSender)//Dinh gia
{
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
		return;

	char str[128] = { 0 };

	if (m_ItemData.uId < 0 || m_ItemData.uId >= MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	if (m_DinhGiaPadIsOpen)
	{
		m_DinhGiaPadIsOpen = false;
		this->removeChildByTag(1005, true);
	}

	t_sprintf(str, "%s", translate(strCoreInfo["InputMoney"].c_str()).c_str());
	
	
	int  nPrice = Item[m_ItemData.uId].GetTradePrice();
	
	char szPrice[64] = {0}; 
	t_sprintf(szPrice, "%d", nPrice);
	CCLayer* savemonyLayer = KuigetStringVN::create(str, 1, 9, szPrice, NULL, 4, this, callfuncN_selector(KuiItemdescVN::closeDinhGiaPadCallback), 2);
	this->addChild(savemonyLayer, 2, 1005);

	m_DinhGiaPadIsOpen = true;
}

void KuiItemdescVN::closeDinhGiaPadCallback(CCNode* pNode)
{
    //them vat pham len server khi dinh gia
	if (pNode)
	{
		KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre = m_ItemData.uGenre;
		Obj.Obj.uId = m_ItemData.uId;
		Obj.Region.h = m_ItemData.DataX;
		Obj.Region.v = m_ItemData.DataY;
		Obj.Region.Width = m_ItemData.DataW;
		Obj.Region.Height = m_ItemData.DataH;
		Obj.eContainer = UOC_ITEM_TAKE_WITH;

		int nModel = 0;

		if(pNode->getTag() == 0)
			nModel=0;
		else if (pNode->getTag() == 1)
			nModel=2; 
		
		char nTempStr[64];
		//t_sprintf(nTempStr, pNode->GetTagbyKey().c_str());
		
		auto tagStr = dynamic_cast<cocos2d::String*>(pNode->getUserObject());
		if (tagStr)
		{
			t_sprintf(nTempStr, tagStr->getCString());
			int nPrice = g_Atoui(nTempStr);
			CCLOG("closeBiaoPadCallback GDI_SET_TRADE_ITEM 574 uGenre: %d nModel: %d", Obj.Obj.uGenre, nModel);
			g_pCoreShell->OperationRequest(GDI_SET_TRADE_ITEM, (long)(&Obj), nPrice, nModel);
			//1. call api set price item (ins & up)
			
			g_GameWorld->itemPlayerShop.m_sInfo[0].m_uPrice = nPrice; //lay ben KuiItemVN.cpp
			g_GameWorld->itemPlayerShop.m_sInfo[0].m_btX = m_ItemData.DataX;// lay ben KuiItemVN.cpp
			g_GameWorld->itemPlayerShop.m_sInfo[0].m_btY = m_ItemData.DataY;// lay ben KuiItemVN.cpp
			g_GameWorld->itemPlayerShop.m_sInfo[0].m_nIdx = m_ItemData.uId;
			int intValue = m_ItemData.uGenre; // The int value you want to convert
			BYTE byteValue = static_cast<BYTE>(intValue);
			g_GameWorld->itemPlayerShop.m_sInfo[0].m_Genre = byteValue;
			//postplayershopCallback(g_GameWorld->mPlayerShopIndex, g_GameWorld->mPlayerShopName, g_GameWorld->mPlayerShopName);
			
			g_GameWorld->setPaintDinhGia(true);
			
			//2. set status = Y when start trade player shop and = N when cancel
			//==>
			//3. when start game DELETE all item sell
			//==>login thanh cong vo nhan vat se clear sach item dang buon ban
		}
	}
	m_DinhGiaPadIsOpen = false;
	needOff = true;
}

void KuiItemdescVN::DinhItemCallBackFunc(CCObject* pSender)
{
	if (!pSender)
		return;
	
	if (!g_pCoreShell) return;

		if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
		{
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
			return;
		}
		
		PLAYER_COMMAND sLI;
		sLI.ProtocolType = c2s_playercommand;
		sLI.m_wMsgID = enumC2S_PLAYERCOMMAND_ID_LOCKITEM;
		sLI.m_lpBuf = MAKELONG(Item[m_ItemData.uId].GetID(), 1);
		sLI.m_wLength = sizeof(PLAYER_COMMAND);
		//CCLOG("DEBUG ITEM: MsgID = %d, ProtocolType = %d, Length = %d", sLI.m_wMsgID, sLI.ProtocolType, sLI.m_wLength);
		//CCLOG("DEBUG ITEM: Size of PLAYER_COMMAND: %d", sizeof(PLAYER_COMMAND));
		//CCLOG("DEBUG ITEM: sLI.m_lpBuf: %u", sLI.m_lpBuf);
		if (g_pClient)
		{
			/// Gửi gói tin tới server
			//CCLOG("DEBUG ITEM: MsgID = %d, ProtocolType = %d, Length = %d", sLI.m_wMsgID, sLI.ProtocolType, sLI.m_wLength);
			g_pClient->SendPackToServer((BYTE*)&sLI, sLI.m_wLength);
		}
	needOff = true;
}
void KuiItemdescVN::DinhThaoItemCallBackFunc(CCObject* pSender)
{
	if (!pSender) return;

		if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM)
		{
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_Error"].c_str()).c_str());
			return;
		}
	
		PLAYER_COMMAND sLI;
		sLI.ProtocolType = c2s_playercommand;
		sLI.m_wMsgID = enumC2S_PLAYERCOMMAND_ID_LOCKITEM;
		sLI.m_lpBuf = MAKELONG(Item[m_ItemData.uId].GetID(), 0);
		sLI.m_wLength = sizeof(PLAYER_COMMAND);
		//CCLOG("DEBUG ITEM: MsgID = %d, ProtocolType = %d, Length = %d", sLI.m_wMsgID, sLI.ProtocolType, sLI.m_wLength);
		//CCLOG("DEBUG ITEM: Size of PLAYER_COMMAND: %d", sizeof(PLAYER_COMMAND));
		//CCLOG("DEBUG ITEM: sLI.m_lpBuf: %u", sLI.m_lpBuf);
		if (g_pClient)
		{
			// Gửi gói tin tới server
			//CCLOG("DEBUG ITEM: MsgID = %d, ProtocolType = %d, Length = %d", sLI.m_wMsgID, sLI.ProtocolType, sLI.m_wLength);
			g_pClient->SendPackToServer((BYTE*)&sLI, sLI.m_wLength);
		}		
	needOff = true;	
}

// Tra lai ngu hanh tuong sinh
void KuiItemdescVN::ReturnSupportSeries(int nSeries, LPSTR lpRString)
{
	ZeroMemory(lpRString,sizeof(lpRString));
	if(nSeries == 0)
	strcpy(lpRString, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_EARTH"));
	else if (nSeries == 1)
	strcpy(lpRString, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_WATER"));
	else if (nSeries == 2)
	strcpy(lpRString, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_METAL"));
	else if (nSeries == 3)
	strcpy(lpRString, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_MOOD"));
	else if (nSeries == 4)
	strcpy(lpRString, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SUPPORT_FIRE"));
}

