//---------------------------------------------------------------------------
// Sword3 Engine (c) 2003 by Kingsoft
//
// File:	KViewItem.cpp
// Date:	2003.07.28
// Code:	边城浪子---查看别人装备
// Desc:	KViewItem Class
//---------------------------------------------------------------------------

#include	"KCore.h"
#include	"CoreShell.h"
#include	"KNpc.h"
#include	"KNpcSet.h"
#include	"KItemSet.h"
#include	"KItem.h"
#include	"KViewItem.h"

KViewItem	g_cViewItem;

KViewItem::KViewItem()
{
	Init();
}

void	KViewItem::Init()
{
	m_dwNpcID	= 0;
	m_nLevel	= 1;
	m_szName[0]	= 0;
	m_nProcess  = 0;
	memset(this->m_sItem, 0, sizeof(this->m_sItem));
}

void	KViewItem::ApplyViewEquip(int npcIndex)
{
	if  (npcIndex<=0 || npcIndex>=MAX_NPC) return;

	VIEW_EQUIP_COMMAND	sView;
	sView.ProtocolType = c2s_viewequip;
	sView.m_dwNpcID    = Npc[npcIndex].m_dwID;
    sView.m_bPrcess    = 0;
	 if (g_pClient)
		g_pClient->SendPackToServer(&sView, sizeof(sView));
	 m_nProcess  = 0;
    
//        VIEW_EQUIP_COMMAND    sView;
//        sView.ProtocolType = c2s_viewitem;
//        sView.m_dwNpcID    = dwNpcID;
//        sView.m_bPrcess    = 0;
//        if (g_pClient)
//            g_pClient->SendPackToServer(&sView, sizeof(sView));
//        m_nProcess = 0;
}

void	KViewItem::DeleteAll()
{
	m_dwNpcID	= 0;
	m_nLevel	= 1;
	m_szName[0]	= 0;
	m_nProcess  = 0;
    m_nId       = 0;
	for (int i = 0; i < itempart_num; ++i)
	{
		if (m_sItem[i].nIdx > 0)
			ItemSet.Remove(m_sItem[i].nIdx);
		m_sItem[i].nIdx = 0;
	}
}


void	KViewItem::DeleteNewAll(int nUpdate)
{
	m_dwNpcID	= 0;
	m_szName[0]	= 0;
	m_nProcess = 0;
	m_nId = 0;
	ZeroMemory(m_nIdx,sizeof(m_nIdx));

	for (int i = 0; i < 16; ++i)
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
		//m_sItem[i].nPrice = 0;
		//m_sItem[i].nX = 0;
		//m_sItem[i].nY = 0;
		//m_sItem[i].nLianJieFlg = 0;
	}
}

int		KViewItem::FindIdx(int uId)
{
	for (int i = 0; i < 16; ++i)
	{
		if (m_sItem[i].nIdx == uId)
		{
			return m_nIdx[i];
		}
	}
	return 0;
}

void	KViewItem::GetData(BYTE* pMsg,int nUpdate)
{
	if (!pMsg)
		return;

	DeleteAll();
    //add by khanh
    CCLOG("Received data from server:");
    for (int i = 0; i < sizeof(VIEW_EQUIP_SYNC); ++i) {
        //CCLOG("%02X ", pMsg[i]);
    }
    
	int					i, j;
	int					nNpcIdx, nItemIdx, nMagicParam[6],nRMagicParam[6];
	VIEW_EQUIP_SYNC		*pItemSync = (VIEW_EQUIP_SYNC*)pMsg;
	KUiPlayerItem	    sPlayer;
    
//    VIEW_EQUIP_SYNC equipSync;
//    equipSync.ProtocolType = 169;  //
//    equipSync.m_dwNpcID = 46338;
//    for (int i = 0; i < 1; ++i) {
//        equipSync.m_sInfo[i].m_GoldId = 117;
//        equipSync.m_sInfo[i].m_ID = 751;
//        equipSync.m_sInfo[i].m_Series = 03;
//        equipSync.m_sInfo[i].m_Level = 01;
//        equipSync.m_sInfo[i].m_Luck = 10;
//        equipSync.m_sInfo[i].m_Detail = 02;
//        equipSync.m_sInfo[i].m_Particur = 0x0F;
//        equipSync.m_sInfo[i].m_Version = 1;
//        equipSync.m_sInfo[i].m_RandomSeed = -1186919429;
//        equipSync.m_sInfo[i].m_EnChance = 00;
//        equipSync.m_sInfo[i].m_Point = 00;
//        equipSync.m_sInfo[i].m_Time.bYear = 2023;
//        equipSync.m_sInfo[i].m_Time.bMonth = 12;
//        equipSync.m_sInfo[i].m_Time.bDay = 31;
//        equipSync.m_sInfo[i].m_Time.bHour = 00;
//        equipSync.m_sInfo[i].m_Time.bMin = 00;
//        equipSync.m_sInfo[i].m_Rongpiont = 00;
//        equipSync.m_sInfo[i].m_IsBaiJin = 0;
//        for (j = 0; j < 1; ++j)
//        {
//            equipSync.m_sInfo[i].m_MagicLevel[0] = 10;
//            equipSync.m_sInfo[i].m_MagicLevel[1] = 5;
//            equipSync.m_sInfo[i].m_MagicLevel[2] = 7;
//            equipSync.m_sInfo[i].m_MagicLevel[3] = 4;
//            equipSync.m_sInfo[i].m_MagicLevel[4] = 8;
//            equipSync.m_sInfo[i].m_MagicLevel[5] = 10;
//
//        }
//
//    }
    CCLOG("ProtocolType: %d", pItemSync->ProtocolType);
    CCLOG("NPC ID: %u", pItemSync->m_dwNpcID);
//    BYTE pMsgt[sizeof(VIEW_EQUIP_SYNC)];
//    memcpy(pMsgt, &equipSync, sizeof(VIEW_EQUIP_SYNC));
//    VIEW_EQUIP_SYNC        *pItemSync = (VIEW_EQUIP_SYNC*)pMsgt;
    
	m_dwNpcID = pItemSync->m_dwNpcID;
	sPlayer.uId = m_dwNpcID;
	nNpcIdx = NpcSet.SearchID(m_dwNpcID);
	if (nNpcIdx > 0)
	{
		m_nLevel = Npc[nNpcIdx].m_Level;
		strcpy(m_szName, Npc[nNpcIdx].Name);
		sPlayer.nIndex = nNpcIdx;
		strcpy(sPlayer.Name, m_szName);
		sPlayer.nData = Npc[nNpcIdx].GetMenuState();
	}
	else
	{
		sPlayer.nIndex = 0;
		sPlayer.Name[0] = 0;
		sPlayer.nData = 0;
	}
    CCLOG("itempart_num 158: %d");
	for (i = 0; i < itempart_num; ++i)
	{
        
		if (pItemSync->m_sInfo[i].m_ID <= 0)
			continue;
        CCLOG("pItemSync->m_sInfo[i].m_ID : %d", pItemSync->m_sInfo[i].m_ID);
		//-------------------------------------------------------------
		int pnMagicParam[6],pnRMagicParam[6],pnBMagicParam[6],pnJBParam[7];
		
		for (j = 0; j < 6; ++j)
		{
            //CCLOG("m_MagicLevel : j:%d-%d", j, pItemSync->m_sInfo[i].m_MagicLevel[j]);
            CCLOG("pnMagicParam : j:%d-%d", j, pItemSync->m_sInfo[i].m_MagicLevel[j]);
			pnMagicParam[j]  = pItemSync->m_sInfo[i].m_MagicLevel[j];//0-1-2-3-4-5
			pnRMagicParam[j] = 0;//pItemSync->m_sInfo[i].m_RongMagicLev[j];
			//pnBMagicParam[j] = 0;//pItemSync->m_sInfo[i].m_BaoMagicLev[j];
			
		}
		for (j = 0; j < 7; ++j)
		{
			pnJBParam[j]     = 0;//pItemSync->m_sInfo[i].m_JBLevel[j];
		}
        CCLOG("pItemSync->m_sInfo[i].m_GoldId : %d", pItemSync->m_sInfo[i].m_GoldId);
		if (pItemSync->m_sInfo[i].m_GoldId<=0)
        {
           
            CCLOG("m_Genre 181: i: %d-%d", i, pItemSync->m_sInfo[i].m_Genre);
//            for (int i = 0; i < sizeof(pItemSync->m_sInfo[i].m_Series); ++i) {
//                CCLOG("%02X ", pItemSync->m_sInfo[i].m_Series);
//            }
            CCLOG("m_Genre: %02X ", pItemSync->m_sInfo[i].m_Genre);
            CCLOG("m_Detail: %02X", pItemSync->m_sInfo[i].m_Detail);
            CCLOG("m_Particur: %02X", pItemSync->m_sInfo[i].m_Particur);
            
            CCLOG("m_Series: %02X", pItemSync->m_sInfo[i].m_Series);
            CCLOG("m_Level: %02X", pItemSync->m_sInfo[i].m_Level);
            CCLOG("m_Luck: %d", pItemSync->m_sInfo[i].m_Luck);
            
            //CCLOG("pnMagicParam: %d", pnMagicParam);
            CCLOG("m_Version: %d", pItemSync->m_sInfo[i].m_Version);
            CCLOG("m_RandomSeed: %d", pItemSync->m_sInfo[i].m_RandomSeed);
            CCLOG("m_GoldId: %d", pItemSync->m_sInfo[i].m_GoldId);
            CCLOG("m_IsBaiJin: %d", pItemSync->m_sInfo[i].m_IsBaiJin);
            
            CCLOG("m_EnChance: %02X", pItemSync->m_sInfo[i].m_EnChance);
            CCLOG("m_Point: %02X", pItemSync->m_sInfo[i].m_Point);
            CCLOG("m_Time.bYear: %d", pItemSync->m_sInfo[i].m_Time.bYear);
            CCLOG("m_Time.bMonth: %d", pItemSync->m_sInfo[i].m_Time.bMonth);
            CCLOG("m_Time.bDay: %d", pItemSync->m_sInfo[i].m_Time.bDay);
            CCLOG("m_Time.bHour: %d", pItemSync->m_sInfo[i].m_Time.bHour);
            CCLOG("m_Time.bMin: %d", pItemSync->m_sInfo[i].m_Time.bMin);
            CCLOG("m_Rongpiont: %02X", pItemSync->m_sInfo[i].m_Rongpiont);
            CCLOG("m_IsCanUse: %02X", pItemSync->m_sInfo[i].m_IsCanUse);
            
            
            nItemIdx = ItemSet.AddCilentItem(\
                                             pItemSync->m_sInfo[i].m_Genre,\
                                             pItemSync->m_sInfo[i].m_Series,\
                                             pItemSync->m_sInfo[i].m_Level,\
                                             pItemSync->m_sInfo[i].m_Luck,\
                                             pItemSync->m_sInfo[i].m_Detail,\
                                             pItemSync->m_sInfo[i].m_Particur,\
                                             pnMagicParam,\
                                             pItemSync->m_sInfo[i].m_Version,\
                                             pItemSync->m_sInfo[i].m_RandomSeed,\
                                             1,\
                                             pItemSync->m_sInfo[i].m_EnChance,\
                                             pItemSync->m_sInfo[i].m_Point,\
                                             pItemSync->m_sInfo[i].m_Time.bYear,\
                                             pItemSync->m_sInfo[i].m_Time.bMonth,\
                                             pItemSync->m_sInfo[i].m_Time.bDay,\
                                             pItemSync->m_sInfo[i].m_Time.bHour,\
                                             pItemSync->m_sInfo[i].m_Time.bMin,\
                                             pItemSync->m_sInfo[i].m_Rongpiont,\
                                             pnRMagicParam,\
                                             pnJBParam,\
                                             NULL,\
                                             NULL,\
                                             NULL,\
                                             NULL,-2); //pItemSync->m_sInfo[i].m_IsWhere
        }
		else if (pItemSync->m_sInfo[i].m_GoldId>0)
		{
            CCLOG("m_Genre 233: i: %d-%d", i, pItemSync->m_sInfo[i].m_Genre);
//            for (int i = 0; i < sizeof(pItemSync->m_sInfo[i].m_Series); ++i) {
//                CCLOG("%02X ", pItemSync->m_sInfo[i].m_Series);
//            }
            CCLOG("%02X ", pItemSync->m_sInfo[i].m_Series);
            
            CCLOG("m_Series: %02X", pItemSync->m_sInfo[i].m_Series);
            CCLOG("m_Level: %02X", pItemSync->m_sInfo[i].m_Level);
            CCLOG("m_Luck: %d", pItemSync->m_sInfo[i].m_Luck);
            CCLOG("m_Detail: %02X", pItemSync->m_sInfo[i].m_Detail);
            CCLOG("sizeof m_Detail: %d", sizeof(pItemSync->m_sInfo[i].m_Detail));
            CCLOG("m_Particur: %d", pItemSync->m_sInfo[i].m_Particur);
            //CCLOG("pnMagicParam: %d", pnMagicParam);
            CCLOG("m_Version: %d", pItemSync->m_sInfo[i].m_Version);
            CCLOG("m_RandomSeed: %d", pItemSync->m_sInfo[i].m_RandomSeed);

            CCLOG("m_EnChance: %02X", pItemSync->m_sInfo[i].m_EnChance);
            CCLOG("m_Point: %02X", pItemSync->m_sInfo[i].m_Point);
            CCLOG("m_Time.bYear: %d", pItemSync->m_sInfo[i].m_Time.bYear);
            CCLOG("m_Time.bMonth: %d", pItemSync->m_sInfo[i].m_Time.bMonth);
            CCLOG("m_Time.bDay: %d", pItemSync->m_sInfo[i].m_Time.bDay);
            CCLOG("m_Time.bHour: %d", pItemSync->m_sInfo[i].m_Time.bHour);
            CCLOG("m_Time.bMin: %d", pItemSync->m_sInfo[i].m_Time.bMin);
            CCLOG("m_Rongpiont: %02X", pItemSync->m_sInfo[i].m_Rongpiont);
            //m_IsBaiJin
            CCLOG("m_IsBaiJin: %02X", pItemSync->m_sInfo[i].m_IsBaiJin);
            //CCLOG("pnRMagicParam: %d", pnRMagicParam);
            //CCLOG("pnJBParam: %d", pnJBParam);
			if (pItemSync->m_sInfo[i].m_Point==8)
            {
                
                nItemIdx = ItemSet.AddRondomGold(
                                                 pItemSync->m_sInfo[i].m_GoldId,\
                                                 pnMagicParam,\
                                                 pItemSync->m_sInfo[i].m_Series,\
                                                 pItemSync->m_sInfo[i].m_EnChance,\
                                                 pItemSync->m_sInfo[i].m_Rongpiont,\
                                                 pItemSync->m_sInfo[i].m_Time.bYear,\
                                                 pItemSync->m_sInfo[i].m_Time.bMonth,\
                                                 pItemSync->m_sInfo[i].m_Time.bDay,\
                                                 pItemSync->m_sInfo[i].m_Time.bHour,\
                                                 pItemSync->m_sInfo[i].m_Time.bMin,\
                                                 pnRMagicParam,\
                                                 pItemSync->m_sInfo[i].m_Level,pItemSync->m_sInfo[i].m_Luck,pItemSync->m_sInfo[i].m_Detail,\
                                                 -1,1,0,pItemSync->m_sInfo[i].m_IsBaiJin,FALSE,pItemSync->m_sInfo[i].m_RandomSeed);
            }
			else
            {
                nItemIdx = ItemSet.AddGold(\
                                           pItemSync->m_sInfo[i].m_GoldId,\
                                           pnMagicParam,\
                                           pItemSync->m_sInfo[i].m_Series,\
                                           pItemSync->m_sInfo[i].m_EnChance,\
                                           pItemSync->m_sInfo[i].m_Rongpiont,\
                                           pItemSync->m_sInfo[i].m_Time.bYear,\
                                           pItemSync->m_sInfo[i].m_Time.bMonth,\
                                           pItemSync->m_sInfo[i].m_Time.bDay,\
                                           pItemSync->m_sInfo[i].m_Time.bHour,\
                                           pItemSync->m_sInfo[i].m_Time.bMin,\
                                           pnRMagicParam,\
                                           pnBMagicParam,pItemSync->m_sInfo[i].m_Level,1,-1,-1,1,0,pItemSync->m_sInfo[i].m_IsBaiJin,FALSE,pItemSync->m_sInfo[i].m_RandomSeed);
            }
		}
		if (nItemIdx <= 0)
			continue;
		
		//if (nItemIdx > 0) //pItemSync->m_sInfo[i].m_Time.bYear, \\pItemSync->m_sInfo[i].m_StackNum, pItemSync->m_sInfo[i].m_EnChance
		{//设置客户端各种信息
			Item[nItemIdx].SetIsCanUse(pItemSync->m_sInfo[i].m_IsCanUse); //客户端设置是否可以使用
			Item[nItemIdx].SetWonName("系统");//pItemSync->m_WonName pItemSync->m_sInfo[i].m_WonName
			//Item[nItemIdx].SetDurability((short)pItemSync->m_sInfo[i].m_Durability);  // 同步持久度		
			Item[nItemIdx].SetID(pItemSync->m_sInfo[i].m_ID);
		}
		     m_sItem[i].nIdx       = nItemIdx;
	}
	// 通知界面
    CCLOG("GDCNI_VIEW_PLAYERITEM 232");
	CoreDataChanged(GDCNI_VIEW_PLAYERITEM, (DWORD)&sPlayer, 0);
}

void KViewItem::UpdateItem( DWORD dwNpcID )
{
	if (m_nProcess >= 16)
	{
		VIEW_EQUIP_COMMAND	sView;
		sView.ProtocolType = c2s_updateviewequip;
		sView.m_dwNpcID = dwNpcID;
		sView.m_bPrcess = 0;
		if (g_pClient)
			g_pClient->SendPackToServer(&sView, sizeof(sView));
		m_nProcess = 0;
	}
}

int KViewItem::GetCount()
{
	if (m_nProcess < 16)
	{
		return -1;
	}
	else
	{
		return m_nId;
	}
}

void KViewItem::Check( int nCount, DWORD dwId )
{
	//if (nCount == 0)
	//	CoreDataChanged(GDCNI_CLOSE_BAITAN, 0 ,0); //关闭查看装备
	
	if (nCount != m_nId)
	{
		UpdateItem(dwId);
	}
}












