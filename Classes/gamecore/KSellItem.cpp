//---------------------------------------------------------------------------
// Sword3 Engine (c) 2003 by Kingsoft
//
// File:	KViewItem.cpp
// Date:	2003.07.28
// Code:	边城浪子---摆摊系统
// Desc:	KViewItem Class
//---------------------------------------------------------------------------

#include	"KCore.h"

#include	"CoreShell.h"
#include    "KPlayer.h"
#include    "KPlayerSet.h"
#include	"KItemSet.h"
#include	"KItem.h"
#include	"KSellItem.h"
#include    "../engine/Text.h"
KSellItem	g_cSellItem;

KSellItem::KSellItem()
{
	Init();
}

void	KSellItem::Init()
{
	m_nId=0;
	m_dwNpcID	= 0;
	m_szName[0]	= 0;
	m_nProcess=0;
    m_nLProcess=0;
	nMum=0;
	memset(this->m_sItem, 0, sizeof(this->m_sItem));
	memset(this->m_sLItem, 0, sizeof(this->m_sLItem));
}

void	KSellItem::ApplyViewItem(unsigned long dwNpcID )//
{
	_pendingItems.clear();
	DeleteAll();
	DeleteAll(1);
	
    //nParam
	VIEW_EQUIP_COMMAND	sView;
    sView.ProtocolType = c2s_viewitem;//c2s_viewitem;
    sView.m_dwNpcID    = dwNpcID;
	sView.m_bPrcess    = 0;
    CCLOG("KSellItem ProtocolType: %d", c2s_viewitem);
    CCLOG("KSellItem NPC ID: %u", dwNpcID);
    //    ProtocolType: 145
    //    NPC ID: 46338
	if (g_pClient)
		g_pClient->SendPackToServer(&sView, sizeof(sView));
	m_nProcess = 0;
    
}
//结束摆摊  删除物品
void	KSellItem::DeleteAll(int nUpdate)
{
	m_dwNpcID	= 0;
	m_szName[0]	= 0;
	m_nProcess = 0;
	m_nId = 0;
	ZeroMemory(m_nIdx,sizeof(m_nIdx));

	for (int i = 0; i < 60; i++)
	{
		if (!nUpdate)
		{
			if (m_sItem[i].nIdx > 0)
				ItemSet.Remove(m_sItem[i].nIdx);  //删除里面的东西
			m_nDorp[i] = 0;
		}
		else
		{
			if (m_nDorp[i])
				ItemSet.Remove(m_nDorp[i]);
			m_nDorp[i] = m_sItem[i].nIdx;
		}
		m_sItem[i].nIdx = 0;
		m_sItem[i].nPrice = 0;
		m_sItem[i].nX = 0;
		m_sItem[i].nY = 0;
		//m_sItem[i].nLianJieFlg = 0;
	}
}

//结束摆摊  删除物品
void	KSellItem::DeleteLAll(int nUpdate)
{
	m_dwNpcID	= 0;
	m_szName[0]	= 0;
	m_nLProcess = 0;
	m_nLId = 0;
	ZeroMemory(m_nLIdx,sizeof(m_nLIdx));
	
	for (int i = 0; i < 60; i++)
	{
		if (!nUpdate)
		{
			if (m_sLItem[i].nIdx > 0)
				ItemSet.Remove(m_sLItem[i].nIdx);  //删除里面的东西

			m_nLDorp[i] = 0;
		}
		else
		{
			if (m_nLDorp[i])
				ItemSet.Remove(m_nLDorp[i]);

			m_nLDorp[i] = m_sLItem[i].nIdx;
		}

		m_sLItem[i].nIdx = 0;
		m_sLItem[i].nPrice = 0;
		m_sLItem[i].nX = 0;
		m_sLItem[i].nY = 0;
		m_sLItem[i].nLianJieFlg = 0;
		m_sLItem[i].nModel = 0;
	}
}

int		KSellItem::FindIdx_lian(int uId)
{
	for (int i = 0; i < 60; i++)
	{
		if (m_sLItem[i].nIdx == uId)
		{
			return m_nLIdx[i];
		}
	}
	return 0;
}

int		KSellItem::FindIdx(int uId)
{
	for (int i = 0; i < 60; i++)
	{
		if (m_sItem[i].nIdx == uId)
		{
			return m_nIdx[i];
		}
	}
	return 0;
}

//客户端链接面板处理
int  KSellItem::GetDataL(BYTE* pMsg ,int nUpdate)
{
	if (!pMsg)
		return FALSE;
	if (!nUpdate)
		DeleteLAll();
	else if (nUpdate)
		DeleteLAll(1);

	int	i,nItemIdx;
	VIEW_LIAN_ITEM_SYNC		*pItemSync = (VIEW_LIAN_ITEM_SYNC*)pMsg;
	KUiLianItem	             sLPlayer;
	memset(&sLPlayer, 0, sizeof(KUiLianItem));
	

	if (pItemSync->m_ID == 0)
		return FALSE;

	int pnMagicParam[6],pnRMagicParam[6],pnJBParam[7],pnBMagicParam[6];
		
	for (i = 0; i < 6; i++)
	{
		pnMagicParam[i]  = pItemSync->m_MagicLevel[i];
		pnRMagicParam[i] = pItemSync->m_RongMagicLev[i];
		pnBMagicParam[i] = 0;//pItemSync->m_BaoMagicLev[i];
			
	}
	for (i = 0; i < 7; i++)
	{
		pnJBParam[i]     = pItemSync->m_JBLevel[i];
	}
		
	if (pItemSync->m_GoldId<=0)
		nItemIdx = ItemSet.AddCilentItem(\
		pItemSync->m_Genre,\
		pItemSync->m_Series,\
		pItemSync->m_Level,\
		pItemSync->m_Luck,\
		pItemSync->m_Detail,\
		pItemSync->m_Particur,\
		pnMagicParam,\
		pItemSync->m_Version,\
		pItemSync->m_RandomSeed,\
		pItemSync->m_StackNum,\
		pItemSync->m_EnChance,\
		pItemSync->m_Point,\
		pItemSync->m_Time.bYear,\
		pItemSync->m_Time.bMonth,\
		pItemSync->m_Time.bDay,\
		pItemSync->m_Time.bHour,\
		pItemSync->m_Time.bMin,\
		pItemSync->m_Rongpiont,\
		pnRMagicParam,\
		pnJBParam,\
		NULL,\
		NULL,\
		NULL,\
		NULL,pItemSync->m_IsWhere);
	else if (pItemSync->m_GoldId>0)
	{
		if (pItemSync->m_Point==8)
			nItemIdx = ItemSet.AddRondomGold(
			pItemSync->m_GoldId,\
			pnMagicParam,\
			pItemSync->m_Series,\
			pItemSync->m_EnChance,\
			pItemSync->m_Rongpiont,\
			pItemSync->m_Time.bYear,\
			pItemSync->m_Time.bMonth,\
			pItemSync->m_Time.bDay,\
			pItemSync->m_Time.bHour,\
			pItemSync->m_Time.bMin,\
			pnRMagicParam,\
			pItemSync->m_Level,pItemSync->m_Luck,pItemSync->m_Detail,\
			-1,1,0,pItemSync->m_IsBaijin,FALSE,pItemSync->m_RandomSeed);
		else

		nItemIdx = ItemSet.AddGold(\
		pItemSync->m_GoldId,\
		pnMagicParam,\
		pItemSync->m_Series,\
		pItemSync->m_EnChance,\
		pItemSync->m_Rongpiont,\
		pItemSync->m_Time.bYear,\
		pItemSync->m_Time.bMonth,\
		pItemSync->m_Time.bDay,\
		pItemSync->m_Time.bHour,\
		pItemSync->m_Time.bMin,\
		pnRMagicParam,\
		pnBMagicParam,pItemSync->m_Level,1,-1,-1,1,pItemSync->m_Version,pItemSync->m_IsBaijin,FALSE,pItemSync->m_RandomSeed);
	}   
	if (nItemIdx <= 0)
		return FALSE;

	if (nItemIdx > 0)
	{//设置客户端各种信息
		Item[nItemIdx].SetStackNum(pItemSync->m_StackNum);         //捡起东西 并设置可叠数量
		/*pItemSync->m_IsBang     = Item[nItemIdx].GetIsBang();    //是否绑定
		pItemSync->m_IsKuaiJie  = Item[nItemIdx].GetIsKuaiJie();   //是否快捷栏
		pItemSync->m_IsMagic    = Item[nItemIdx].GetIsMagic();
		pItemSync->m_SkillType  = Item[nItemIdx].GetSkillType();   //
		pItemSync->m_MagicID    = Item[nItemIdx].GetMagicID(); */
		Item[nItemIdx].SetUseMapIdx(pItemSync->m_UseMap);

		Item[nItemIdx].SetUseKind(pItemSync->m_UseKind);

		Item[nItemIdx].SetBang(pItemSync->m_IsBang);
		Item[nItemIdx].SetIsCanUse(pItemSync->m_IsCanUse); //客户端设置是否可以使用
		if (pItemSync->m_ItmeInfo[0])
		{   
			Item[nItemIdx].SetItmeInfo(pItemSync->m_ItmeInfo);
		}

		Item[nItemIdx].SetWonName(pItemSync->m_WonName);//pItemSync->m_WonName
		Item[nItemIdx].SetID(pItemSync->m_ID);  //设置DwID

		sLPlayer.nIndex = nItemIdx;
		sLPlayer.uId    = pItemSync->m_ID;
		sLPlayer.w      = Item[nItemIdx].GetWidth();
		sLPlayer.h      = Item[nItemIdx].GetHeight();
		t_sprintf(sLPlayer.Name, "%s", Item[nItemIdx].GetName());

		Item[nItemIdx].SetDurability((short)pItemSync->m_Durability);  // 同步持久度
		Item[nItemIdx].SetLianjieFlg(pItemSync->m_LianJieFlg);         //设置价格
        Item[nItemIdx].SetPrice(0);                                    //设置价格
		m_sLItem[0].nIdx   = nItemIdx;
		m_sLItem[0].nLianJieFlg = pItemSync->m_LianJieFlg;
		m_sLItem[0].nX     = 0;//pItemSync->m_btX;
		m_sLItem[0].nY     = 0;//pItemSync->m_btY;
        m_sLItem[0].nPrice = 0;
	}
    //ccMessageBox_new("GDCNI_VIEW_LIAN_LITEM !", "Thong Bao");
	CoreDataChanged(GDCNI_VIEW_LIAN_LITEM,(unsigned long)&sLPlayer, 0);  //打开链接物品面板
    return TRUE;
}
//客户端
/*
void KSellItem::GetData(BYTE* pMsg ,int nUpdate)
{
    //ccMessageBox_new("GetData 274", "Thong Bao");
	if (!pMsg)
		return; 

    CCLOG("KSellItem::GetData 276 open Player Shop: %d - nUpdate: %d ", m_nProcess, nUpdate);

	int	i, j;
	int	nNpcIdx, nItemIdx;
	PLAYER_TRADE_ITEM_SYNC	*pItemSync = (PLAYER_TRADE_ITEM_SYNC*)pMsg;
	KUiPlayerItem	sPlayer;
    
	m_dwNpcID = pItemSync->m_dwNpcID;
	sPlayer.uId = m_dwNpcID;
	nNpcIdx = NpcSet.SearchID(m_dwNpcID);
    CCLOG("KSellItem::GetData 303 m_dwNpcID: %d-nNpcIdx: %d", m_dwNpcID, nNpcIdx);
	if (nNpcIdx > 0)
	{
		strcpy(m_szName, Npc[nNpcIdx].Name);
		sPlayer.nIndex = nNpcIdx;
		strcpy(sPlayer.Name, m_szName);
		sPlayer.nShopType=0;
		sPlayer.nData = Npc[nNpcIdx].GetMenuState();
	}
	else
	{
		sPlayer.nIndex = 0;
		sPlayer.Name[0] = 0;
		sPlayer.nData = 0;
	}
	
	for (int i = 0; i < pItemSync->nItemCount; i++) 
	{
		const SViewSellItemInfo& pInfo = pItemSync->m_sInfo[i];
	
		if (pInfo.m_ID == 0)
			continue;
		
		CCLOG("m_nProcess: %d - m_nId: %d", m_nProcess, m_nId);
		CCLOG("Checking item slot ID = %d, Genre = %d", pInfo.m_ID, pInfo.m_Genre);
		
        //-------------------------------------------------------------
		int pnMagicParam[6],pnRMagicParam[6],pnBMagicParam[6],pnJBParam[7];
		
		for (j = 0; j < 6; j++)
		{
			pnMagicParam[j]  = pInfo.m_MagicLevel[j];
			pnRMagicParam[j] = pInfo.m_RongMagicLev[j];
			pnBMagicParam[j] = 0;//pItemSync->m_sInfo[i].m_BaoMagicLev[j];
			
		}
		for (j = 0; j < 7; j++)
		{
			pnJBParam[j] = 0;//pItemSync->m_sInfo[i].m_JBLevel[j];
		}
        CCLOG("KSellItem m_GoldId : %d", pInfo.m_GoldId);
		if (pInfo.m_GoldId<=0)//add do xanh va do trang,...
        {
            CCLOG("KSellItem m_Genre 233: i: %d",  pInfo.m_Genre);
            CCLOG("KSellItem %02X ", pInfo.m_Series);
            
			CCLOG("KSellItem UID : %d-m_nProcess:%d",pInfo.m_ID, m_nProcess);
			
            CCLOG("KSellItem m_Series: %02X", pInfo.m_Series);
            CCLOG("KSellItem m_Level: %02X", pInfo.m_Level);
            CCLOG("KSellItem m_Luck: %d", pInfo.m_Luck);
            CCLOG("KSellItem m_Detail: %02X", pInfo.m_Detail);
            CCLOG("KSellItem sizeof m_Detail: %d", sizeof(pInfo.m_Detail));
            CCLOG("KSellItem m_Particur: %d", pInfo.m_Particur);
            //CCLOG("pnMagicParam: %d", pnMagicParam);
            CCLOG("KSellItem m_Version: %d", pInfo.m_Version);
            CCLOG("KSellItem m_RandomSeed: %d", pInfo.m_RandomSeed);

            CCLOG("KSellItem m_EnChance: %02X", pInfo.m_EnChance);
            CCLOG("KSellItem m_Point: %02X", pInfo.m_Point);
            CCLOG("KSellItem m_Time.bYear: %d", pInfo.m_Time.bYear);
            CCLOG("KSellItem m_Time.bMonth: %d", pInfo.m_Time.bMonth);
            CCLOG("KSellItem m_Time.bDay: %d", pInfo.m_Time.bDay);
            CCLOG("KSellItem m_Time.bHour: %d",pInfo.m_Time.bHour);
            CCLOG("KSellItem m_Time.bMin: %d", pInfo.m_Time.bMin);
            CCLOG("KSellItem m_Rongpiont: %02X", pInfo.m_Rongpiont);
            //m_IsBaiJin
            CCLOG("KSellItem m_IsBaiJin: %02X", pInfo.m_IsBaiJin);
            
            nItemIdx = ItemSet.AddCilentItem(\
                                             pInfo.m_Genre,\
                                             pInfo.m_Series,\
                                             pInfo.m_Level,\
                                             pInfo.m_Luck,\
                                             pInfo.m_Detail,\
                                             pInfo.m_Particur,\
                                             pnMagicParam,\
                                             pInfo.m_Version,\
                                             pInfo.m_RandomSeed,\
                                             pInfo.m_StackNum,\
                                             pInfo.m_EnChance,\
                                             pInfo.m_Point,\
                                             pInfo.m_Time.bYear,\
                                             pInfo.m_Time.bMonth,\
                                             pInfo.m_Time.bDay,\
                                             pInfo.m_Time.bHour,\
                                             pInfo.m_Time.bMin,\
                                             pInfo.m_Rongpiont,\
                                             pnRMagicParam,\
                                             pnJBParam,\
                                             NULL,\
                                             NULL,\
                                             NULL,\
                                             NULL,pInfo.m_IsWhere);
        }
		else if (pInfo.m_GoldId>0)
		{
			if (pInfo.m_Point==8)
				nItemIdx = ItemSet.AddRondomGold(
				pInfo.m_GoldId,\
				pnMagicParam,\
				pInfo.m_Series,\
				pInfo.m_EnChance,\
				pInfo.m_Rongpiont,\
				pInfo.m_Time.bYear,\
				pInfo.m_Time.bMonth,\
				pInfo.m_Time.bDay,\
				pInfo.m_Time.bHour,\
				pInfo.m_Time.bMin,\
				pnRMagicParam,\
	            pInfo.m_Level,pInfo.m_Luck,pInfo.m_Detail,\
				-1,1,0,pInfo.m_IsBaiJin,FALSE,pInfo.m_RandomSeed);
			else
			nItemIdx = ItemSet.AddGold(\
			pInfo.m_GoldId,\
			pnMagicParam,\
			pInfo.m_Series,\
			pInfo.m_EnChance,\
			pInfo.m_Rongpiont,\
			pInfo.m_Time.bYear,\
			pInfo.m_Time.bMonth,\
			pInfo.m_Time.bDay,\
			pInfo.m_Time.bHour,\
			pInfo.m_Time.bMin,\
			pnRMagicParam,\
			pnBMagicParam,pInfo.m_Level,1,-1,-1,1,0,pInfo.m_IsBaiJin,FALSE,pInfo.m_RandomSeed);
		}
		if (nItemIdx <= 0)
			continue;
		
		if (nItemIdx > 0)
		{
			//设置客户端各种信息
			Item[nItemIdx].SetStackNum(pInfo.m_StackNum);         //捡起东西 并设置可叠数量
			Item[nItemIdx].SetIsCanUse(pInfo.m_IsCanUse); //客户端设置是否可以使用
		    Item[nItemIdx].SetModel(pInfo.m_Model);
			Item[nItemIdx].SetWonName("系统");//pItemSync->m_sInfo[i].m_WonName
             
			Item[nItemIdx].SetID(pInfo.m_ID);
			Item[nItemIdx].SetPrice(pInfo.m_uPrice);
			
//			KItemNormalAttrib    sMA[6];  //魔法
//			ZeroMemory(sMA,sizeof(sMA)); //分配内存
//			for (int k = 0; k< 6; ++k)
//			{
//				KItemNormalAttrib* pDst;
//				pDst = &(sMA[k]);
//				pDst->nAttribType = pItemSync->m_sInfo.nAttribType[k];
//				pDst->nValue[0] =  pItemSync->m_sInfo.nValue0[k];
//				pDst->nValue[1] =  pItemSync->m_sInfo.nValue1[k];
//				pDst->nValue[2] = pItemSync->m_sInfo.nValue2[k];
//			}
//			Item[nItemIdx].SetAttrib_MA(sMA);
		
            //-----------------------------------------------------------记录物品的索引，价格，容器中的位置
				m_sItem[m_nId].nIdx   = nItemIdx;
				m_sItem[m_nId].nPrice = pInfo.m_uPrice;
				m_sItem[m_nId].nX     = pInfo.m_btX;
				m_sItem[m_nId].nY     = pInfo.m_btY;
                m_sItem[m_nId].nModel = pInfo.m_Model;
				m_nIdx[m_nId]         = pInfo.m_nIdx; 
				m_nId++;
		}
	}
		// 通知界面
		if (!nUpdate)//call open player shop
			CoreDataChanged(GDCNI_VIEW_PLAYERSELLITEM, (unsigned long)&sPlayer,0);  //打开摆摊物品面板
		else
			CoreDataChanged(GDCNI_VIEW_PLAYERUPDATEITEM, 0,0);
}
*/


void KSellItem::GetData(BYTE* pMsg ,int nUpdate)
{
    //ccMessageBox_new("GetData 274", "Thong Bao");
	if (!pMsg)
		return; 

    CCLOG("KSellItem::GetData 276 open Player Shop: %d - nUpdate: %d ", m_nProcess, nUpdate);

	int	i, j;
	int	nNpcIdx, nItemIdx;
	PLAYER_TRADE_ITEM_SYNC	*pItemSync = (PLAYER_TRADE_ITEM_SYNC*)pMsg;
	KUiPlayerItem	sPlayer;
    
	m_dwNpcID = pItemSync->m_dwNpcID;
	sPlayer.uId = m_dwNpcID;
	nNpcIdx = NpcSet.SearchID(m_dwNpcID);
    CCLOG("KSellItem::GetData 303 m_dwNpcID: %d-nNpcIdx: %d", m_dwNpcID, nNpcIdx);
	if (nNpcIdx > 0)
	{
		strcpy(m_szName, Npc[nNpcIdx].Name);
		sPlayer.nIndex = nNpcIdx;
		strcpy(sPlayer.Name, m_szName);
		sPlayer.nShopType=0;
		sPlayer.nData = Npc[nNpcIdx].GetMenuState();
	}
	else
	{
		sPlayer.nIndex = 0;
		sPlayer.Name[0] = 0;
		sPlayer.nData = 0;
	}
	

	if (_pendingItems.empty())
    {
        _pendingItems.clear();
    }

	int itemCount = pItemSync->nItemCount;
	if (itemCount < 0 || itemCount > 30) 
	{
		ccMessageBox_new("Cua Hang Nay Bi Loi vui long lien He GM!");
		return; // B?o v? an toàn
	}
    // dac tat ca item trong chunk 
    for (int i = 0; i < itemCount; ++i)
    {
        _pendingItems.push_back(pItemSync->m_sInfo[i]);
    }
	
    // Neu chunk nh? h?n CHUNK_SIZE thì hay là chunk cuoi
    // (hoac neu vua nhan dúng CHUNK_SIZE và server khong goi thêm)
	CCLOG("KSellItem::GetData 1nItemCount: %d - %d", pItemSync->nItemCount, CHUNK_SIZE);
	
    if (pItemSync->nItemCount <= CHUNK_SIZE)
    {
        // T?t c? item ?? ???c nh?n trong _pendingItems
        // X? ly toàn b? _pendingItems
        for (auto& pInfo : _pendingItems)
        {
			if (!pInfo.m_ID) 
				continue;
			
			CCLOG("m_nProcess: %d - m_nId: %d", m_nProcess, m_nId);
			CCLOG("Checking item slot ID = %d, Genre = %d", pInfo.m_ID, pInfo.m_Genre);
			
			//-------------------------------------------------------------
			int pnMagicParam[6],pnRMagicParam[6],pnBMagicParam[6],pnJBParam[7];
			
			for (j = 0; j < 6; j++)
			{
				pnMagicParam[j]  = pInfo.m_MagicLevel[j];
				pnRMagicParam[j] = pInfo.m_RongMagicLev[j];
				pnBMagicParam[j] = 0;//pItemSync->m_sInfo[i].m_BaoMagicLev[j];
				
			}
			for (j = 0; j < 7; j++)
			{
				pnJBParam[j] = 0;//pItemSync->m_sInfo[i].m_JBLevel[j];
			}
			CCLOG("KSellItem m_GoldId : %d", pInfo.m_GoldId);
			if (pInfo.m_GoldId<=0)//add do xanh va do trang,...
			{
				CCLOG("KSellItem m_Genre 233: i: %d",  pInfo.m_Genre);
				CCLOG("KSellItem %02X ", pInfo.m_Series);
				
				CCLOG("KSellItem UID : %d-m_nProcess:%d",pInfo.m_ID, m_nProcess);
				
				CCLOG("KSellItem m_Series: %02X", pInfo.m_Series);
				CCLOG("KSellItem m_Level: %02X", pInfo.m_Level);
				CCLOG("KSellItem m_Luck: %d", pInfo.m_Luck);
				CCLOG("KSellItem m_Detail: %02X", pInfo.m_Detail);
				CCLOG("KSellItem sizeof m_Detail: %d", sizeof(pInfo.m_Detail));
				CCLOG("KSellItem m_Particur: %d", pInfo.m_Particur);
				//CCLOG("pnMagicParam: %d", pnMagicParam);
				CCLOG("KSellItem m_Version: %d", pInfo.m_Version);
				CCLOG("KSellItem m_RandomSeed: %d", pInfo.m_RandomSeed);

				CCLOG("KSellItem m_EnChance: %02X", pInfo.m_EnChance);
				CCLOG("KSellItem m_Point: %02X", pInfo.m_Point);
				CCLOG("KSellItem m_Time.bYear: %d", pInfo.m_Time.bYear);
				CCLOG("KSellItem m_Time.bMonth: %d", pInfo.m_Time.bMonth);
				CCLOG("KSellItem m_Time.bDay: %d", pInfo.m_Time.bDay);
				CCLOG("KSellItem m_Time.bHour: %d",pInfo.m_Time.bHour);
				CCLOG("KSellItem m_Time.bMin: %d", pInfo.m_Time.bMin);
				CCLOG("KSellItem m_Rongpiont: %02X", pInfo.m_Rongpiont);

				CCLOG("KSellItem m_IsBaiJin: %02X, Item Count: %d", pInfo.m_IsBaiJin, m_nId);
				
				nItemIdx = ItemSet.AddCilentItem(\
												 pInfo.m_Genre,\
												 pInfo.m_Series,\
												 pInfo.m_Level,\
												 pInfo.m_Luck,\
												 pInfo.m_Detail,\
												 pInfo.m_Particur,\
												 pnMagicParam,\
												 pInfo.m_Version,\
												 pInfo.m_RandomSeed,\
												 pInfo.m_StackNum,\
												 pInfo.m_EnChance,\
												 pInfo.m_Point,\
												 pInfo.m_Time.bYear,\
												 pInfo.m_Time.bMonth,\
												 pInfo.m_Time.bDay,\
												 pInfo.m_Time.bHour,\
												 pInfo.m_Time.bMin,\
												 pInfo.m_Rongpiont,\
												 pnRMagicParam,\
												 pnJBParam,\
												 NULL,\
												 NULL,\
												 NULL,\
												 NULL,pInfo.m_IsWhere);
			}
			else if (pInfo.m_GoldId>0)
			{
				if (pInfo.m_Point==8)
					nItemIdx = ItemSet.AddRondomGold(
					pInfo.m_GoldId,\
					pnMagicParam,\
					pInfo.m_Series,\
					pInfo.m_EnChance,\
					pInfo.m_Rongpiont,\
					pInfo.m_Time.bYear,\
					pInfo.m_Time.bMonth,\
					pInfo.m_Time.bDay,\
					pInfo.m_Time.bHour,\
					pInfo.m_Time.bMin,\
					pnRMagicParam,\
					pInfo.m_Level,pInfo.m_Luck,pInfo.m_Detail,\
					-1,1,0,pInfo.m_IsBaiJin,FALSE,pInfo.m_RandomSeed);
				else
				nItemIdx = ItemSet.AddGold(\
				pInfo.m_GoldId,\
				pnMagicParam,\
				pInfo.m_Series,\
				pInfo.m_EnChance,\
				pInfo.m_Rongpiont,\
				pInfo.m_Time.bYear,\
				pInfo.m_Time.bMonth,\
				pInfo.m_Time.bDay,\
				pInfo.m_Time.bHour,\
				pInfo.m_Time.bMin,\
				pnRMagicParam,\
				pnBMagicParam,pInfo.m_Level,1,-1,-1,1,0,pInfo.m_IsBaiJin,FALSE,pInfo.m_RandomSeed);
			}
			if (nItemIdx <= 0)
				continue;
			
			if (nItemIdx > 0)
			{
				//设置客户端各种信息
				Item[nItemIdx].SetStackNum(pInfo.m_StackNum);         //捡起东西 并设置可叠数量
				Item[nItemIdx].SetIsCanUse(pInfo.m_IsCanUse); //客户端设置是否可以使用
				Item[nItemIdx].SetModel(pInfo.m_Model);
				Item[nItemIdx].SetWonName("系统");//pItemSync->m_sInfo[i].m_WonName
				 
				Item[nItemIdx].SetID(pInfo.m_ID);
				//Item[nItemIdx].SetPrice(pInfo.m_uPrice);
				Item[nItemIdx].SetTradePrice(pInfo.m_uPrice);
				
				//-----------------------------------------------------------记录物品的索引，价格，容器中的位置
					m_sItem[m_nId].nIdx   = nItemIdx;
					m_sItem[m_nId].nPrice = pInfo.m_uPrice;
					m_sItem[m_nId].nX     = pInfo.m_btX;
					m_sItem[m_nId].nY     = pInfo.m_btY;
					m_sItem[m_nId].nModel = pInfo.m_Model;
					m_nIdx[m_nId]         = pInfo.m_nIdx; 
					m_nId++;
					
			}
		}


		// 通知界面
		if (!nUpdate)//call open player shop
		{ 
			CoreDataChanged(GDCNI_VIEW_PLAYERSELLITEM, (unsigned long)&sPlayer,0);  //打开摆摊物品面板
			CCLOG("KSellItem Update GDCNI_VIEW_PLAYERSELLITEM  Item Count: %d ",m_nId);
		}
		else
		{
			CoreDataChanged(GDCNI_VIEW_PLAYERUPDATEITEM, 0,0);
			CCLOG("KSellItem Update  GDCNI_VIEW_PLAYERUPDATEITEM  Item Count: %d ",m_nId);
		}
		
	     // Xóa buffer lan sau mo shop khac
        _pendingItems.clear();
	}
}

//发送更新物品
void KSellItem::UpdateItem( unsigned long dwNpcID )
{

	VIEW_EQUIP_COMMAND	sView;
	sView.ProtocolType = c2s_updateviewitem;
	sView.m_dwNpcID = dwNpcID;
	sView.m_bPrcess = 0;
	if (g_pClient)
		g_pClient->SendPackToServer(&sView, sizeof(sView));
	
	m_nProcess = 0;
}

//客户端---服务器 --更新界面
void KSellItem::UpdateLianItem( unsigned long dwNpcID,char *nName)
{

//	if ( m_nLProcess>= 60)
//	{
//		VIEW_LIANJIE_COMMAND	sView;
//		sView.ProtocolType = c2s_updatelianitem;
//		sView.m_dwNpcID = dwNpcID;
//		t_sprintf(sView.m_PLname,nName);
//		sView.m_bLPrcess = 0;
//		if (g_pClient)
//			g_pClient->SendPackToServer(&sView, sizeof(sView));
//		m_nLProcess = 0;
//		KSystemMessage	sMsg;
//		t_sprintf(sMsg.szMessage, "<color=yellow>更新链接成功:DW:%d,铺名:%s<color>",sView.m_dwNpcID,sView.m_PLname);
//		sMsg.eType = SMT_NORMAL;
//		sMsg.byConfirmType = SMCT_NONE;
//		sMsg.byPriority = 0;
//		sMsg.byParamSize = 0;
//		sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
//	    CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
//	}
}

int KSellItem::GetCount()
{
	return m_nId;
}

int KSellItem::GetLCount()
{
//	if (m_nLProcess < 60)
//	{
//		return -1;
//	}
//	else
	{
		return nMum;
	}
}

void KSellItem::Check( int nCount, unsigned long dwId )
{
	if (nCount <= 0)
		CoreDataChanged(GDCNI_CLOSE_BAITAN, 0 ,0);  //关闭看摊窗口状态

	if (nCount > 0 && nCount != m_nId)
	{

		_pendingItems.clear();
		DeleteAll();
		DeleteAll(1);
		
		UpdateItem(dwId);
	}
}
//客户端
void KSellItem::CheckLian( int nCount, unsigned long dwId ,char * nName)
{
	if (nCount == 0)
	{
//		CoreDataChanged(GDCNI_CLOSE_BAITAN, 0 ,1);  // 如果没有东西 关闭 面板
		KSystemMessage	sMsg;
		t_sprintf(sMsg.szMessage, "%s", "Lien ket: Lien ket nay da het hieu luc.");
		sMsg.eType = SMT_NORMAL;
		sMsg.byConfirmType = SMCT_NONE;
		sMsg.byPriority = 0;
		sMsg.byParamSize = 0;
		sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
	    CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
	}
	if (nCount!=m_nLId)  //数量不相等 就执行更新
	{
		UpdateLianItem(dwId,nName);
	}
	else
	{

	}
}













