/*****************************************************************************************
//	Íâ½ç·ÃÎÊCore½Ó¿Ú·½·¨
//	Copyright : Kingsoft 2002
//	Author	:   
//	CreateTime:	2002-9-12
------------------------------------------------------------------------------------------
*****************************************************************************************/
#include "KCore.h"
#include "CoreShell.h"
#include "KPlayer.h"
#include "KPlayerSet.h"
#include "KPlayerTask.h"
#include "KTaskFuns.h"
#include "KItem.h"
#include "KItemList.h"
#include "KSubWorldSet.h"
#include "KBuySell.h"
/////////ºóÀ´¼ÓµÄ////////////////
#include "../gamecore/KNpcAI.h"
#include "../gamescene/KScenePlaceC.h"
#include "../gamecore/KViewItem.h"
#include "../gamecore/KSellItem.h"
#include "../gameui/GameSpaceChangedNotify.h"
#include "../engine/Text.h"
#include "../engine/KTabFileCtrl.h"
#include "../engine/CXmlStream.h"
//#endif

#define	NPC_TRADE_BOX_WIDTH		6
#define	NPC_TRADE_BOX_HEIGHT	10
#define	MAX_TRADE_ITEM_WIDTH	2
#define	MAX_TRADE_ITEM_HEIGHT	4

IClientCallback* l_pDataChangedNotifyFunc = 0;

class KCoreShell : public iCoreShell/*,protected CThread*/
{
public:
	/*using CThread::Start;
	int  StartUp();
	int  ClearUp();*/
	int	 GetProtocolSize(BYTE byProtocol);
	void NetMsgCallbackFunc(void* pMsgData);
	//void Run();
	int  Breathe();
	unsigned long  GetSubGameTime();
	int	 OperationRequest(unsigned long uOper, unsigned long uParam, int nParam,int nIsMianBan=0,char* strVal=NULL);
	void GotoWhere(int x, int y, int mode, bool _findPath = false);
	void Goto(int nDir, int mode);
	void setNpcDir(int x, int y);
	void setSand();
	int	 FindSelectNPC(int x, int y, int nRelation, bool bSelect, void* pReturn, int& nKind);
	int  FindSelectObject(int x, int y, bool bSelect, int& nObjectIdx, int& nKind);
	int  FindSpecialNPC(char* Name, void* pReturn, int& nKind);
	int  LockSomeoneAction(int nTargetIndex);
	int  LockObjectAction(int nTargetIndex);
	int  LockSomeoneUseSkill(int nTargetIndex, int nSkillID);
	void SetRepresentAreaSize(int nWidth, int nHeight);
	int	 GetGameData(unsigned int uDataId, unsigned long uParam, int nParam,int inParam=0);
	int	 SetCallDataChangedNofify(IClientCallback* pNotifyFunc);
	void SendNewDataToServer(void* pData, int nLength);
	int  GetDataNpcShop(int nSaleId, unsigned long uParam, int nParam);
	int  UseSkill(int x, int y, int nSkillID,int m_Kind);
	void MainAttack(int m_Kind);
	void clientPickItem();
	void AutoChangeItem(int nItemIdx);
	int  TeamOperation(unsigned long uOper, unsigned long uParam, int nParam);
	//ÓëµØÍ¼Ïà¹ØµÄ²Ù×÷,uOperµÄÈ¡ÖµÀ´×Ô GAME_SCENE_MAP_OPERATION_INDEX
	int  SceneMapOperation(unsigned long uOper, unsigned long uParam, int nParam);
	//Óë°ï»áÏà¹ØµÄ²Ù×÷, uOperµÄÈ¡ÖµÀ´×Ô GAME_TONG_OPERATION_INDEX
	int	 TongOperation(unsigned long uOper, unsigned long uParam, int nParam,int vnParam=0,char *strParam=NULL);
	int  GetAutoplayid(bool checkAuto = false);//»ñÈ¡¹Ò»ú×´Ì¬²ÎÊý
	void Setpos(int x,int y);
	void SetNpcCurPos();
	void GetNpcCurPos(int& nX, int& nY);
	
	void YaBiao();
	void Guaji(int x, int y, int mode);
	void Activate_Ai(int m_Index);
	int  AutoUseSkill();
	int  GetSkillLiveTime(int nSkillId);
	void __ApplyAddTeam(int nTarIndex);
	int  ClearClientRoom(int nRoomKind);
	void __opensysui(int nKind,int ver);
	void TradeApplyStart(int nIndex);
    void ViewPlayerShopApplyStart(int nIndex);
	bool getTradeState();
	int  GetDataDynamicShop(int nSaleId, unsigned long uParam, int nParam);
	void setPadCanMove(int _PadIndex,bool ver);
	int  ChatSpecialPlayer(void* pPlayer, const char* pMsgBuff, unsigned short nMsgLength);
	void resetPeopledx();
};

static KCoreShell g_CoreShell;

void g_InitCore();

iCoreShell* CoreGetShell()
{
	g_InitCore();
	return &g_CoreShell;
}

void KCoreShell::SendNewDataToServer(void* pData, int nLength)
{
	if (g_pClient)
		g_pClient->SendPackToServer(pData, nLength);
}
//--------------------------------------------------------------------------
//	¹¦ÄÜ£ºÉèÖÃÓÎÏ·ÊÀ½çÊý¾Ý¸Ä±äµÄÍ¨Öªº¯Êý
//	²ÎÊý£ºfnCoreDataChangedCallback pNotifyFunc --> Í¨Öªº¯ÊýµÄÖ¸Õë¡£
//	·µ»Ø£º·µ»ØÖµÎª·Ç0Öµ±íÊ¾×¢²á³É¹¦£¬·ñÔò±íÊ¾Ê§°Ü¡£
//--------------------------------------------------------------------------
int	KCoreShell::SetCallDataChangedNofify(IClientCallback* pNotifyFunc)
{
	l_pDataChangedNotifyFunc = pNotifyFunc;
	return true;
}


void KCoreShell::setPadCanMove(int _PadIndex,bool ver)
{
	if (g_GameWorld)
		g_GameWorld->setPadCanMove(_PadIndex,ver);
}

int KCoreShell::GetDataDynamicShop(int nSaleId, unsigned long uParam, int nParam)
{
	int nRet = 0;
	int	nBuyIdx = nSaleId;//Player[CLIENT_PLAYER_INDEX].m_BuyInfo.m_nShopIdx[nSaleId];
	if (nBuyIdx == -1)
		return 0;
	if (nBuyIdx >= BuySell.GetHeight())
		return 0;
	Player[CLIENT_PLAYER_INDEX].m_BuyInfo.m_nBuyIdx = nSaleId;
	int nIndex = 0;
	int nCount = 0;
	if (uParam)
	{
		int nPage = 0;
		KUiObjAtContRegion* pInfo = (KUiObjAtContRegion *)uParam;
		if (!BuySell.m_pSShopRoom)
			return 0;
		BuySell.m_pSShopRoom->Clear();
		for (int i = 0; i < BuySell.GetWidth(); i++)
		{
			nIndex = BuySell.GetItemIndex(nBuyIdx, i);
			KItem* pItem = BuySell.GetItemidx(nIndex);

			if (nIndex >= 0 && pItem)
			{
				pInfo->Obj.uGenre = CGOG_NPCSELLITEM;
				pInfo->Obj.uId = i;
				POINT	Pos;
				if (BuySell.m_pSShopRoom->FindRoom(pItem->GetWidth(), pItem->GetHeight(), &Pos))
				{
					BuySell.m_pSShopRoom->PlaceItem(Pos.x, Pos.y, nIndex + 1, pItem->GetWidth(), pItem->GetHeight());
				}
				else
				{
					nPage++;
					BuySell.m_pSShopRoom->Clear();
					BuySell.m_pSShopRoom->FindRoom(pItem->GetWidth(), pItem->GetHeight(), &Pos);
					BuySell.m_pSShopRoom->PlaceItem(Pos.x, Pos.y, nIndex + 1, pItem->GetWidth(), pItem->GetHeight());
				}

				if (strstr(pItem->GetItmeInfo(),".lua"))
				{
					ItemXinXi SynItem;
					ZeroStruct(SynItem);
					//SynItem.nIdx  = nIndex; //Ë÷Òý
					SynItem.nX = nBuyIdx;
					SynItem.nY = i;
					SynItem.nIsRongqi = 1;
					SendClientAddItem(&SynItem);
				}

				pInfo->Region.h = Pos.x;
				pInfo->Region.v = Pos.y;
				pInfo->Region.Width = pItem->GetWidth();
				pInfo->Region.Height = pItem->GetHeight();
				pInfo->nContainer = nPage;
				nCount++;
				pInfo++;
			}
		}			
		nRet = nPage;
	}
	else
	{
		for (int i = 0; i < BuySell.GetWidth(); i++)
		{
			nIndex = BuySell.GetItemIndex(nBuyIdx, i);
			KItem* pItem = BuySell.GetItemidx(nIndex);

			if (nIndex >= 0 && pItem)
			{
				nCount++;
			}
		}
		nRet = nCount;
	}
	return nRet;
}



void KCoreShell::resetPeopledx()
{
	int tagNpcIndex = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx;

	if (tagNpcIndex > 0 && Npc[tagNpcIndex].m_Kind != kind_dialoger)
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx = 0;
	//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nObjectIdx = 0;
}


bool KCoreShell::getTradeState()
{
	return Player[CLIENT_PLAYER_INDEX].CheckTrading();
}

void KCoreShell::TradeApplyStart(int nIndex)
{
	if (nIndex >0 && nIndex < MAX_NPC && !Player[CLIENT_PLAYER_INDEX].CheckTrading())
	{
		if (Npc[nIndex].GetMenuState() == PLAYER_MENU_STATE_TRADEOPEN)
		   Player[CLIENT_PLAYER_INDEX].TradeApplyStart(nIndex);
		else
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Lỗi chưa bật giao dịch!");
	}

}

void KCoreShell::ViewPlayerShopApplyStart(int nIndex)//add by khanh
{
    if (nIndex >0 && nIndex < MAX_NPC && Npc[nIndex].m_BaiTan)//&& !Player[CLIENT_PLAYER_INDEX].
    {
        Player[CLIENT_PLAYER_INDEX].TradeApplyStart(nIndex);
    }
    else
    {
        Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Lỗi nhân vật không bán vật phẩm nữa!");
    }
}

void KCoreShell::__opensysui(int nKind,int ver)
{
	SendClientRunScript(nKind,ver,0,0);
}
int  KCoreShell::ClearClientRoom(int nRoomKind)
{
	Player[CLIENT_PLAYER_INDEX].m_ItemList.ClearRoom(nRoomKind);//room_give
	return TRUE;
}


void KCoreShell::__ApplyAddTeam(int nTarIndex)
{
	if (nTarIndex >= 0 && nTarIndex < MAX_NPC && !Player[CLIENT_PLAYER_INDEX].CheckTrading())
	{
		Player[CLIENT_PLAYER_INDEX].ApplyAddTeam(nTarIndex);
	}
}

int  KCoreShell::GetSkillLiveTime(int nSkillId)
{
	return Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetSkillLeftTime(nSkillId);
}


int KCoreShell::AutoUseSkill()
{
	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return 0;

/*	int nX = x;
	int nY = y;
	int nZ = 0;
	g_ScenePlace.ViewPortCoordToSpaceCoord(nX, nY, nZ);*/

	int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

    if (!Npc[nIndex].m_AutoplayId || Npc[nIndex].m_FightMode==0)  //Ö÷ÈËÎª·ÇÕ½¶·Ä£Ê½ 
      return 0;

	int mcActiveSkillID=0;

	if (Npc[nIndex].IsCanInput()) //ÈËÎïAI¿ªÆôµÄ»°
	{
		int nLoop=Player[CLIENT_PLAYER_INDEX].m_Autoplay.nSkilloop++;
		
		if  (nLoop>200000)
			Player[CLIENT_PLAYER_INDEX].m_Autoplay.nSkilloop=0;

		//int nCostTimes= 3*18;//Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoSkill[i].nCostTime;

		if (Player[CLIENT_PLAYER_INDEX].m_Autoplay._firstOpenAuto || (nLoop > 54 && nLoop % 54 == 0))  //Æô¶¯ÖúÊÖÊ±  ¾ÍÓÅÏÈÊÍ·ÅÒ»´Î¼¼ÄÜ
		{
			    Player[CLIENT_PLAYER_INDEX].m_Autoplay._firstOpenAuto = false;

				for (int i = 0; i<4; ++i)
				{
					int mIsoPen = Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoSkill[i].nIsOpen;
					int mSkillId = Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoSkill[i].nsKillId;

					if (mSkillId <= 0)
						continue;

					if (mIsoPen == 1)
					{//Èç¹ûÊÇ¿ªÆôµÄ 
						int nLevel = Npc[nIndex].m_SkillList.GetLevel(mSkillId);
						if (nLevel <= 0)
							continue;

						KSkill * pISkill = (KSkill *)g_SkillManager.GetSkill(mSkillId, nLevel);
						if (!pISkill)
							continue;

						if (pISkill->IsAura())
							continue;

						int nLeftime = Npc[nIndex].GetSkillLeftTime(mSkillId);

						if (nLeftime>0)
							continue;

						if (pISkill->IsTargetSelf())
						{//Èç¹ûÊÇ¶Ô×Ô¼ºÓÐÓÃµÄ ²¢ÇÒ ÊÇÊ±¼äµ½ÁËµÄ

							if (!Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsUseSkill)
							{//¿ªÊ¼Ê¹ÓÃ¼¼ÄÜ
							 //====================¿Í»§¶Ë¼ì²âÊÇ·ñÄÜ·¢¼¼ÄÜ==============================
								Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsUseSkill = TRUE;

								int nIdx = 0;
								nIdx = Npc[nIndex].m_SkillList.FindSame(mSkillId);

								if (nIdx <= 0 || nIdx >= MAX_NPCSKILL)
									continue;
								//----------------------------------------È¡Ïû  ¸ÄÎª·þÎñÆ÷½Å±¾ºóÌ¨ÊÍ·Å
								/* Npc[nIndex].SetActiveSkill(nIdx);
								Npc[nIndex].SendSerCommand(do_skill,mSkillId,-1,nIndex);
								SendClientCmdSkill(mSkillId,-1,Npc[nIndex].m_dwID);*/
								SendClientRunScript(0, nIdx, mSkillId, Npc[nIndex].m_dwID);
								//------------------------------------------------------
								Npc[nIndex].m_nPeopleIdx = 0;
								Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
								Player[CLIENT_PLAYER_INDEX].m_Autoplay.nSkilloop = 0;

								Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsUseSkill = FALSE;
								//	break;
							}
						}
					}
				}//end for
		}  //end if
			
	} //end ai
	else
	{
		return 0;
	}

	return 1;
}
void KCoreShell::YaBiao()
{ 

	NpcAI.MoveYaBiao(Player[CLIENT_PLAYER_INDEX].m_nIndex);

}


void KCoreShell::Activate_Ai(int m_Index)
{
	//int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
	if (Npc[m_Index].getNpcAi())
		NpcAI.Activate_New(m_Index); 
}

void KCoreShell::Guaji(int x, int y, int mode)
{ 

	if (Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn)
		return;
	
	NpcAI.FollowCharacter(Player[CLIENT_PLAYER_INDEX].m_nIndex,x,y,mode);

}

void KCoreShell::SetNpcCurPos()
{
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
	{
		if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing != do_sit)
		{
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_sit);
			SendClientCmdSit(TRUE);
		}
		return;
	}

	int nDesX,nDesY,nDmap;
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nDesX, &nDesY,&nDmap);
    //g_ScenePlace.GetSceneFocus(nDmap,nDesX,nDesY);
	
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_run, nDesX, nDesY);
	SendClientCmdRun(nDesX, nDesY);
	
	//Player[CLIENT_PLAYER_INDEX].m_nSendMoveFrames = 63;
	
	//setNpcDir(nDesX,nDesY);
	//SendClientSetPos(nDesX,nDesY);
	//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_stand);
	//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].ProcCommand(do_stand);
		

}

void KCoreShell::GetNpcCurPos(int& nX, int& nY)
{
    int id;
    g_ScenePlace.GetSceneFocus(id, nX, nY);
}


void KCoreShell::Setpos(int x,int y)
{
	NpcAI.Setscpos(Player[CLIENT_PLAYER_INDEX].m_nIndex,x,y);
}

//»ñÈ¡¹Ò»ú×´Ì¬²ÎÊý
int KCoreShell::GetAutoplayid(bool checkAuto)
{
	if (checkAuto)
	{
		if ((int)Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_AutoplayId && __open_autoact)
			return 1; //Õâ¸ö²ÅÊÇ¹Ò»ú
		else
			return 0; //Õâ¸ö²»ÊÇ¹Ò»ú
	}
	else
	   return (int)Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_AutoplayId;
}

void KCoreShell::AutoChangeItem(int nItemIdx)
{
	Player[CLIENT_PLAYER_INDEX].m_ItemList.AutoChangeItem(nItemIdx);
}

void KCoreShell::clientPickItem()
{
	NpcAI.mainPickItem(Player[CLIENT_PLAYER_INDEX].m_nIndex);
}

void KCoreShell::MainAttack(int m_Kind)
{
	NpcAI.mainSkillattack(Player[CLIENT_PLAYER_INDEX].m_nIndex,m_Kind);
}
//ÉèÖÃ´óÐ¡ //zomcamera 
void KCoreShell::SetRepresentAreaSize(int nWidth, int nHeight)
{
	g_ScenePlace.RepresentShellReset();
	g_ScenePlace.SetRepresentAreaSize(nWidth, nHeight);
/*
    if (__scaleFactor < 0.5f) __scaleFactor = 0.5f;
    if (__scaleFactor > 2.0f) __scaleFactor = 2.0f;

    // ? Nhan l¨ºn ?? m? r?ng c?nh nh¨¬n (ti¨ºu c? d¨¤i ra)
    int scaledWidth  = static_cast<int>(nWidth  * __scaleFactor);
    int scaledHeight = static_cast<int>(nHeight * __scaleFactor);

     // Reset v¨´ng v?
    g_ScenePlace.RepresentShellReset();
    g_ScenePlace.SetRepresentAreaSize(scaledWidth, scaledHeight);
    g_ScenePlace.FocusToPlayer();
    g_ScenePlace.setIsPaint(true);*/
}
//Óë°ï»áÏà¹ØµÄ²Ù×÷, uOperµÄÈ¡ÖµÀ´×Ô GAME_TONG_OPERATION_INDEX
int	KCoreShell::TongOperation(unsigned long uOper, unsigned long uParam, int nParam,int vnParam,char *strParam)
{
    CCLOG("TongOperation 436");
	int nRet = 0;
	switch(uOper)
	{
	case GTOI_TONG_ACTION:         //¶Ô°ïÄÚ³ÉÔ±×öµÄ¶¯×÷£¬»ò×Ô¼ºÓë°ï»áµÄ¹ØÏµµÄ¸Ä±ä
		//uParam = (KTongOperationParam*) pOperParam ¶¯×÷Ê±µÄ²ÎÊý
		//nParam = (KTongMemberItem*) pMember Ö¸³öÁË²Ù×÷£¨°ï»á³ÉÔ±£©¶ÔÏó£¬
		{
			KTongOperationParam *Oper = (KTongOperationParam *)uParam;
			KTongMemberItem *TargetInfo = (KTongMemberItem *)nParam;
			KUiPlayerItem TargetPlayer;
			int nKind;

			switch(Oper->eOper)
			{
			case TONG_ACTION_DISMISS:  //ÌßÈË
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyKick(Oper->nData[0], Oper->nData[1], TargetInfo->Name);
				break;
			case TONG_ACTION_ASSIGN:   //ÈÎÃü
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInstate(Oper->nData[0], Oper->nData[1], Oper->nData[2], Oper->nData[3], TargetInfo->Name);
				break;
			case TONG_ACTION_DEMISE:   //´«Î»
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyChangeMaster(Oper->nData[0], Oper->nData[1], TargetInfo->Name);
				break;
			case TONG_ACTION_LEAVE:    //Àë¿ª°ï»á
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyLeave();
				break;
			case TONG_ACTION_RECRUIT:  //Í¬ÒâÕÐÈË
				break;
			case TONG_ACTION_APPLY:    //ÉêÇë¼ÓÈë°ïÅÉ
				if(!FindSpecialNPC(TargetInfo->Name, &TargetPlayer, nKind))
				{
					break;
				}
				//
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyAddTong(TargetPlayer.uId);
				break;
			case TONG_ACTION_INVITE:    //ÉêÇë¼ÓÈë°ïÅÉ
				if (!FindSpecialNPC(TargetInfo->Name, &TargetPlayer, nKind))
				{
					break;
				}
				Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyInviteTong(TargetPlayer.uId);
				break;
			}
		}
		break;

		//¶ÔÉêÇë¼ÓÈëµÄ´ð¸´
		//uPAram = (KUiPlayerItem *) pTarget   ÉêÇë·½
		//nParam : != 0  Í¬Òâ   ==0  ¾Ü¾ø
	case GTOI_TONG_JOIN_REPLY:
		if (uParam && strParam)
		{
			///KUiPlayerItem	*pItem = (KUiPlayerItem*)uParam;
			char nTempChar[NAME_LENGHT];
			t_sprintf(nTempChar, "%s", strParam);
			//t_sprintf(nTempChar,translate(nTempChar).c_str());
			Player[CLIENT_PLAYER_INDEX].m_cTong.AcceptMember(uParam, g_FileName2Id(nTempChar), nParam);
		}
		break;
	case GTOI_TONG_INVITE_JOIN_REPLY:
		if (uParam && strParam)
		{
			char nTempChar[NAME_LENGHT];
			t_sprintf(nTempChar, "%s", strParam);
			Player[CLIENT_PLAYER_INDEX].m_cTong.AcceptInvite(uParam, g_FileName2Id(nTempChar), nParam);
		}
		break;
	case GTOI_TONG_BZName:  //»ñÈ¡°ïÖ÷Ãû
		if (uParam)
		{
			KUiPlayerItem	*pItem = (KUiPlayerItem*)uParam;

			sprintf(pItem->BZname,"%s",Player[CLIENT_PLAYER_INDEX].m_cTong.m_BMasterName);

		}
		break;
	case GTOI_TONG_CREATE:		//´´½¨°ï»á
		//uParam = (const char*) pszTongName °ï»áµÄÃû×Ö
		//nParam = (NPCCAMP)enFaction °ï»áÕóÓª
		if (strParam)
			nRet = Player[CLIENT_PLAYER_INDEX].m_cTong.ApplyCreateTong(nParam,strParam);
		break;
	default:
		break;
	}
	return nRet;
}
//Óë×é¶ÓÏà¹ØµÄ²Ù×÷£¬uOperµÄÈ¡ÖµÀ´×Ô GAME_TEAM_OPERATION_INDEX
int KCoreShell::TeamOperation(unsigned long uOper, unsigned long uParam, int nParam)
{
	int nRet = 0;
	switch(uOper)
	{
	case TEAM_OI_APPOINT:		//ÈÎÃü¶Ó³¤£¬Ö»ÓÐ¶Ó³¤µ÷ÓÃ²ÅÓÐÐ§¹û
		Player[CLIENT_PLAYER_INDEX].ApplyTeamChangeCaptain(((KUiPlayerItem*)uParam)->uId);		
		break;
	case TEAM_OI_KICK:			//Ìß³ý¶ÓÀïµÄÒ»¸ö¶ÓÔ±£¬Ö»ÓÐ¶Ó³¤µ÷ÓÃ²ÅÓÐÐ§¹û
		Player[CLIENT_PLAYER_INDEX].TeamKickMember(((KUiPlayerItem*)uParam)->uId);
		break;
	case TEAM_OI_LEAVE:			//Àë¿ª¶ÓÎé
		Player[CLIENT_PLAYER_INDEX].LeaveTeam();
		break;
	case TEAM_OI_CLOSE:			//¹Ø±Õ×é¶Ó£¬Ö»ÓÐ¶Ó³¤µ÷ÓÃ²ÅÓÐÐ§¹û
		nRet = Player[CLIENT_PLAYER_INDEX].ApplyTeamOpenClose(nParam);
		break;
	case TEAM_OI_INVITE_RESPONSE://¶Ô×é¶ÓÑûÇëµÄ»Ø¸´ ((KUiPlayerItem*)uParam)->nIndex
		if (uParam)
			Player[CLIENT_PLAYER_INDEX].m_cTeam.ReplyInvite(uParam, nParam);
		break;
	case TEAM_OI_APPLY_RESPONSE://Åú×¼ËûÈË¼ÓÈë¶ÓÎé£¬Ö»ÓÐ¶Ó³¤µ÷ÓÃ²ÅÓÐÐ§¹û
		if (uParam)
		{
			if (nParam)
			{//Í¬Òâ
				Player[CLIENT_PLAYER_INDEX].AcceptTeamMember(uParam);
			}
			else
			{
				Player[CLIENT_PLAYER_INDEX].m_cTeam.DeleteOneFromApplyList(uParam);
			}
		}
		break;
	case TEAM_OI_INVITE:		//ÑûÇë±ðÈË¼ÓÈë¶ÓÎé£¬Ö»ÓÐ¶Ó³¤µ÷ÓÃ²ÅÓÐÐ§¹û
		if (uParam)
		{
			Player[CLIENT_PLAYER_INDEX].TeamInviteAdd(((KUiPlayerItem*)uParam)->uId);
			KSystemMessage	sMsg;
			char tmpPlayerName[NAME_LENGHT] = {0};	//fix by tuanln viet hoa ten nhan vat
			t_sprintf(tmpPlayerName, "%s", ((KUiPlayerItem*)uParam)->Name);
			t_sprintf(sMsg.szMessage, translate(strCoreInfo[MSG_TEAM_SEND_INVITE].c_str()).c_str(), translate(tmpPlayerName).c_str());
			sMsg.eType = SMT_NORMAL;
			sMsg.byConfirmType = SMCT_NONE;
			sMsg.byPriority = 0;
			sMsg.byParamSize = 0;
			sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
			CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
		}
		break;
	case TEAM_OI_CREATE:		//ÐÂ×é¶ÓÎé
		Player[CLIENT_PLAYER_INDEX].ApplyCreateTeam();//(char*)uParam);
		break;
	case TEAM_OI_GD_MEMBER_LIST://»ñÈ¡Ö÷½ÇËùÔÚ¶ÓÎé³ÉÔ±ÁÐ±í
		nRet = g_Team[0].GetMemberInfo((KUiPlayerItem *)uParam, nParam);
		break;
	case TEAM_OI_GD_INFO:		//Ö÷½ÇËùÔÚµÄ¶ÓÎéÐÅÏ¢
		if (uParam)
		{
			KUiPlayerTeam* pTeam = (KUiPlayerTeam*)uParam;
			nRet = Player[CLIENT_PLAYER_INDEX].m_cTeam.GetInfo(pTeam);
		}
		break;
	default:
		break;
	}
	return nRet;
}

//ÓëµØÍ¼Ïà¹ØµÄ²Ù×÷
int	KCoreShell::SceneMapOperation(unsigned long uOper, unsigned long uParam, int nParam)
{
	int nRet = 0;
	switch (uOper)
	{
	case GSMOI_SCENE_TIME_INFO:
		if (uParam)
		{
			KUiSceneTimeInfo* pInfo = (KUiSceneTimeInfo*)uParam;
			g_ScenePlace.GetSceneNameAndFocus(pInfo->szSceneName, pInfo->nSceneId,
				pInfo->nScenePos0, pInfo->nScenePos1, pInfo->nMapType); //µÃµ½³¡¾°µÄ¸ñ×Ó×ø±ê
			pInfo->nGameSpaceTime = (SubWorld[0].m_dwCurrentTime / 100) % 1440; //³¡¾°µØÍ¼µÄÃû³Æ id ×ø±ê Ê±¼ä

			for (int i = 0; i < 7; ++i)
			{
				char nTongInfo[NAME_LENGHT] = { 0 };

				if (strstr(Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[i + 1].m_szMapName.c_str(), pInfo->szSceneName))
				{
					t_sprintf(pInfo->nWarMaster,"%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[i + 1].m_Mastername.c_str());
					t_sprintf(pInfo->nWarTong, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[i + 1].m_Tongmaster.c_str());
					pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[i + 1].m_shushou;  // Ë°ÊÕ
					pInfo->nWarZhi = 0;
					break;
				}
				else
				{
					t_sprintf(pInfo->nWarMaster, "%s", "ÔÝÎÞ");
					t_sprintf(pInfo->nWarTong, "%s", "ÔÝÎÞ");
					pInfo->nWarShui = 0;  // Ë°ÊÕ
					pInfo->nWarZhi = 0;
				}
			}

			t_sprintf(pInfo->nPlayerName, "%s", Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name);
			t_sprintf(pInfo->nTongMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.m_BMasterName);

			pInfo->nIsHideNuQi = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bIsHideNuqi;

			pInfo->nIsWarCity = SubWorld[0].m_IswarCity;

			t_sprintf(pInfo->nWarGTong, "%s", SubWorld[0].nWorldMapInfo[STR_MAP_TGONGNAME].c_str());//¹¥·½°ïÅÉ  »ò °ïÅÉµØÍ¼-- ¹²ÓÃ
			t_sprintf(pInfo->nWarSTong, "%s", SubWorld[0].nWorldMapInfo[STR_MAP_TSHOUNAME].c_str());//ÊØ·½°ïÅÉ  »ò °ïÅÉµØÍ¼--¹²ÓÃ
			pInfo->nIsWhos = SubWorld[0].m_WarIsWho;                        //ÊôÓÚÄÄ·½µÄ »ò °ïÅÉµØÍ¼--¹²ÓÃ  1 Îª¹¥·½ 2 ÎªÊØ·½

			pInfo->nTaskVal = Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(130); //ÃÅÅÉµÄÎ¨Ò»±êÊ¶
		}
		break;
	case GSMOI_SCENE_MAP_INFO:
		nRet = g_ScenePlace.GetMapInfo((KSceneMapInfo*)uParam);
		break;
	case GSMOI_IS_SCENE_MAP_SHOWING:
		g_ScenePlace.SetMapParam(uParam, nParam);
		break;
	case GSMOI_PAINT_SCENE_MAP:
		g_ScenePlace.PaintMap(uParam, nParam);
		break;
	case GSMOI_SCENE_MAP_FOCUS_OFFSET:
		g_ScenePlace.SetMapFocusPositionOffset((int)uParam, nParam);
		break;
	case GSMOI_SCENE_FOLLOW_WITH_MAP:	//ÉèÖÃ³¡¾°ÊÇ·ñËæ×ÅµØÍ¼µÄÒÆ¶¯¶øÒÆ¶¯
		g_ScenePlace.FollowMapMove(nParam);
		break;
	case GSMOI_DRAW_GREEN_LINE:	 //µã»÷µØÍ¼Ñ°Â·µÄ
		g_ScenePlace.DrawGreenLine((int)uParam, nParam, false);
		break;
	case GSMOI_DEL_GREEN_LINE:	//È¡Ïû»­»ÆÏß
		g_ScenePlace.DelGreenLine();
		break;
	case GSMOI_FIND_POS:	    //ÊäÈë×ø±êÑ°Â·
		g_ScenePlace.FindPos((int)uParam, nParam, true);
		break;
	case GSMOI_MAP1_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{//·ïÏè
			KUiCityMapInfoA * pInfo = (KUiCityMapInfoA*)uParam;
			//int nMapIndex=g_SubWorldSet.SearchWorld(nParam);
			t_sprintf(pInfo->nWarMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[1].m_Mastername.c_str());
			strcpy(pInfo->nWarTong, Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[1].m_Tongmaster.c_str());
			pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[1].m_shushou;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;
		}
		break;
	case GSMOI_MAP2_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{//ãê¾©
			KUiCityMapInfoB * pInfo = (KUiCityMapInfoB*)uParam;
			t_sprintf(pInfo->nWarMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[4].m_Mastername.c_str());
			strcpy(pInfo->nWarTong, Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[4].m_Tongmaster.c_str());
			pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[4].m_shushou;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;

		}
		break;
	case GSMOI_MAP3_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{//ÏåÑô
			KUiCityMapInfoC * pInfo = (KUiCityMapInfoC*)uParam;
			t_sprintf(pInfo->nWarMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[5].m_Mastername.c_str());
			strcpy(pInfo->nWarTong, Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[5].m_Tongmaster.c_str());
			pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[5].m_shushou;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;

		}
		break;
	case GSMOI_MAP4_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{
			KUiCityMapInfoD * pInfo = (KUiCityMapInfoD*)uParam;
			t_sprintf(pInfo->nWarMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[6].m_Mastername.c_str());
			strcpy(pInfo->nWarTong, Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[6].m_Tongmaster.c_str());
			pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[6].m_shushou;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;
		}
		break;
	case GSMOI_MAP5_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{
			KUiCityMapInfoE * pInfo = (KUiCityMapInfoE*)uParam;
			t_sprintf(pInfo->nWarMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[3].m_Mastername.c_str());
			strcpy(pInfo->nWarTong, Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[3].m_Tongmaster.c_str());
			pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[3].m_shushou;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;
		}
		break;
	case GSMOI_MAP6_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{//³É¶¼
			KUiCityMapInfoF * pInfo = (KUiCityMapInfoF*)uParam;
			t_sprintf(pInfo->nWarMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[2].m_Mastername.c_str());
			strcpy(pInfo->nWarTong, Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[2].m_Tongmaster.c_str());
			pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[2].m_shushou;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;
		}
		break;
	case GSMOI_MAP7_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{//ÁÙ°²
			KUiCityMapInfoG * pInfo = (KUiCityMapInfoG*)uParam;
			t_sprintf(pInfo->nWarMaster, "%s", Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[7].m_Mastername.c_str());
			strcpy(pInfo->nWarTong, Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[7].m_Tongmaster.c_str());
			pInfo->nWarShui = Player[CLIENT_PLAYER_INDEX].m_cTong.nAttAckInfo[7].m_shushou;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;
		}
		break;
	case GSMOI_MAP8_INFO:	//¸üÐÂ°ïÕ½µØÍ¼ÐÅÏ¢
		if (uParam)
		{//°ÍÁê
			KUiCityMapInfoH * pInfo = (KUiCityMapInfoH*)uParam;
			t_sprintf(pInfo->nWarMaster, "%s", "ÔÝÎÞ");
			strcpy(pInfo->nWarTong, "ÔÝÎÞ");
			pInfo->nWarShui = 0;
			pInfo->nWarZhi = 0;
			pInfo->nIsWarCity = 1;

		}
		break;
	}
	return nRet;
}



//--------------------------------------------------------------------------
//	¹¦ÄÜ£º´ÓÓÎÏ·ÊÀ½ç»ñÈ¡Êý¾Ý
//	²ÎÊý£ºunsigned int uDataId --> ±íÊ¾»ñÈ¡ÓÎÏ·Êý¾ÝµÄÊý¾ÝÏîÄÚÈÝË÷Òý£¬ÆäÖµÎªÃ·¾ÙÀàÐÍ
//							GAMEDATA_INDEXµÄÈ¡ÖµÖ®Ò»¡£
//		  unsigned int uParam  --> ÒÀ¾ÝuDataIdµÄÈ¡ÖµÇé¿ö¶ø¶¨
//		  int nParam --> ÒÀ¾ÝuDataIdµÄÈ¡ÖµÇé¿ö¶ø¶¨
//	·µ»Ø£ºÒÀ¾ÝuDataIdµÄÈ¡ÖµÇé¿ö¶ø¶¨¡£
//--------------------------------------------------------------------------
int	KCoreShell::GetGameData(unsigned int uDataId, unsigned long uParam, int nParam,int inParam)
{
	int nRet = 0;
	switch(uDataId)
	{
            CCLOG("KCoreShell GetGameData uDataId: %d", uDataId);
	case GDI_JINGMAI_INFO:
		if (uParam)
		{
			KUiJinMaiInfo* JpInfo = (KUiJinMaiInfo*)uParam;
			JpInfo->nBingJia = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_JinMaiBingJia;
			JpInfo->nZhenYuan = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ZhenYuan;
		}
		break;
	case GDI_JMLEVEL_INFO:
		if (uParam)
		{
			KUiJinMaiLevel* JpInfo = (KUiJinMaiLevel*)uParam;
			/*
			int vala,valb,valc,vald;
			vala=EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3501),1);
			valb=EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3501),2);
			valc=EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3501),3);
			vald=EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3501),4);
			*/
			if (nParam == 1)
			{//¶½Âö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3501), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3501), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else if (nParam == 2)
			{//ÈÎÂö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3502), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3502), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else if (nParam == 3)
			{//³åÂö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3503), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3503), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else if (nParam == 4)
			{//´øÂö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3504), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3504), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else if (nParam == 5)
			{//ÒõÎ¬Âö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3505), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3505), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else if (nParam == 6)
			{//ÑôÎ¬Âö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3506), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3506), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else if (nParam == 7)
			{//ÒõõÎÂö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3507), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3507), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else if (nParam == 8)
			{//ÑôõÎÂö
				JpInfo->nJinMai[nParam].nLeVel[0] = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3508), 1);
				int nCurLevel = EGetByte(Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(3508), 2);
				if (nCurLevel>0)
					for (int i = 1; i<18; ++i)
					{
						if (i>nCurLevel)
						{
							JpInfo->nJinMai[nParam].nLeVel[i] = 0;
							continue;
						}

						JpInfo->nJinMai[nParam].nLeVel[i] = 1;   //ÉèÖÃÒÑ¾­ÊÇ³åÑ¨ÁË	   
					}
			}
			else
			{//µ¤Ìï

			}
			JpInfo->nZhenYuan = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ZhenYuan;
			JpInfo->nBinJia = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_JinMaiBingJia;
		}
		break;
	case GDI_JMDESC_INFO:
		if (uParam)
		{
			if (nParam == 0) //¶½Âö
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 1, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 1, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 1, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 1, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 1, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);

					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}
			else if (nParam == 1)
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 17, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 17, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 17, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 17, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 17, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);
					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}
			else if (nParam == 2)
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 33, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 33, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 33, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 33, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 33, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);
					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}
			else if (nParam == 3)
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 49, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 49, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 49, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 49, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 49, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);
					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}
			else if (nParam == 4)
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 65, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 65, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 65, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 65, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 65, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);
					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}
			else if (nParam == 5)
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 81, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 81, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 81, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 81, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 81, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);
					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}
			else if (nParam == 6)
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 97, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 97, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 97, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 97, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 97, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);
					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}
			else if (nParam == 7)
			{
				KUiJinMaiDesc* JpInfo = (KUiJinMaiDesc*)uParam;
				for (int i = 1; i < 17; ++i)
				{
					g_Meridian.GetString(i + 113, 1, "", JpInfo->nJinMaiDesc[i].nXueNane, sizeof(JpInfo->nJinMaiDesc[i].nXueNane));
					g_Meridian.GetInteger(i + 113, 10, 0, &JpInfo->nJinMaiDesc[i].ncZhenYuan);
					//g_Meridian.GetInteger(i+1,3,0,&JpInfo->nJinMaiDesc[i].ncRaTe);
					JpInfo->nJinMaiDesc[i].ncRaTe = 100;
					g_Meridian.GetInteger(i + 113, 11, 0, &JpInfo->nJinMaiDesc[i].ncHuMaiDan);
					//g_Meridian.GetInteger(i+1,6,0,&JpInfo->nJinMaiDesc[i].ncMgcid);	
					char nDesc[64];
					g_Meridian.GetString(i + 113, 6, "", nDesc, sizeof(nDesc));
					g_Meridian.GetInteger(i + 113, 10, 0, &JpInfo->nJinMaiDesc[i].ncBinjia);
					t_sprintf(JpInfo->nJinMaiDesc[i].ncMiaoShu,
						"%s\n%s%d%s\n%s%d%s\n%s%d\n%s%d%s",
						//CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1),
						nDesc,
						"ÏûºÄÕæÔª:",
						JpInfo->nJinMaiDesc[i].ncZhenYuan,
						"µã",
						"ÏûºÄ»¤Âöµ¤:",
						JpInfo->nJinMaiDesc[i].ncHuMaiDan,
						"¸ö",
						"ÐèÒª±ø¼×Öµ´ï:",
						JpInfo->nJinMaiDesc[i].ncBinjia,
						"³É¹¦ÂÊ:",
						JpInfo->nJinMaiDesc[i].ncRaTe, "%");
				}
			}

		}
		break;
	case GDI_MISSION_SELFDATA:
		if (uParam)
		{//¸öÈËÊý¾Ý
			TMissionLadderSelfInfo *pRankData = (TMissionLadderSelfInfo *)uParam;
			*pRankData = Player[CLIENT_PLAYER_INDEX].m_MissionData;
		}
		break;

	case GDI_MISSION_RANKDATA:
/*		if (uParam)
		{//Ê®´óÅÅÃû
			TMissionLadderInfo *pRankData = (TMissionLadderInfo *)uParam;
			*pRankData = Player[CLIENT_PLAYER_INDEX].m_MissionRank[nParam];
		}
		break;*/
    if (uParam) 
	{
        if (CLIENT_PLAYER_INDEX < 0 || CLIENT_PLAYER_INDEX >= MAX_PLAYER) {
            //CCLOG("GDI_MISSION_RANKDATA Error: CLIENT_PLAYER_INDEX is out of range.\n");
            break;
        }

        if (nParam < 0 || nParam >= MISSION_STATNUM) {
            //CCLOG("GDI_MISSION_RANKDATA Error: nParam is out of range.\n");
            break;
        }

        // lay du lieu MissionRank tu mang
        TMissionLadderInfo* pRankData = (TMissionLadderInfo*)uParam;
        *pRankData = Player[CLIENT_PLAYER_INDEX].m_MissionRank[nParam];

        // Log thong tin da xy ly thanh cong
        //CCLOG("GDI_MISSION_RANKDATA: Successfully retrieved MissionRank[%d] for CLIENT_PLAYER_INDEX %d.\n", nParam, CLIENT_PLAYER_INDEX);
    } 
	else 
	{
        //CCLOG("GDI_MISSION_RANKDATA Error: uParam is NULL.\n");
    }
    break;
		
	case GDI_SCRIPT_VAL_WITH:
		{//¿Í»§¶ËÖ´ÐÐ½Å±¾£¡
			if (uParam)
			{
				KUiScrptinfo* pInfo = (KUiScrptinfo*)uParam;
				//char *nVal;
				if (nParam==0)
				{
				}   //sprintf(pInfo->szContent,Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\test.lua","GetItemDescription","",0,""));
				else if (nParam==1)  //Ãæ°åÐòºÅ
				{
						ZeroMemory(Player[CLIENT_PLAYER_INDEX].m_cTask.nTaskInfo,sizeof(Player[CLIENT_PLAYER_INDEX].m_cTask.nTaskInfo));

						if (inParam==0)  
						{
							if (Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\FsNewTaskWindow.lua","newtaskmain",0,0,""))
							{
								for (int i=0;i<20;++i)
								{
									pInfo->nTaskInfo[i].nTaskidx = Player[CLIENT_PLAYER_INDEX].m_cTask.nTaskInfo[i].nTaskidx;
									pInfo->nTaskInfo[i].nTaskType = Player[CLIENT_PLAYER_INDEX].m_cTask.nTaskInfo[i].nTaskType;
									t_sprintf(pInfo->nTaskInfo[i].szContent, "%s", Player[CLIENT_PLAYER_INDEX].m_cTask.nTaskInfo[i].nTaskIconPath);
									t_sprintf(pInfo->nTaskInfo[i].nTaskName, "%s", Player[CLIENT_PLAYER_INDEX].m_cTask.nTaskInfo[i].nTaskName);

								}
							}
						}
						else
						{//ÏÔÊ¾½Å±¾ÄÚÈÝ

							Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\FsNewTaskWindow.lua","newtaskrequestinfo",inParam,0,"") ;
						}

				}
				else if (nParam==2)
				{
					//RoomMain
				}
				else if (nParam==4)
				{
					//RoomMain
					Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\roomreset.lua","RoomMain",inParam,0,"") ;

				}
			}  
		}
		break;
	case GDI_PLAYER_SETTIME_INFO:
		{
			KUiPlayerSetTimeInfo *Time = (KUiPlayerSetTimeInfo *)uParam;
			KUiPlyerDoscript nDoscript;
			switch(nParam)
			{
			case 0:
				{//¾­ÑéÒøÁ½
					nDoscript.inCurTime  = Time->nYinLiangTime - Player[CLIENT_PLAYER_INDEX].m_YinLiangTime;
					Player[CLIENT_PLAYER_INDEX].m_YinLiangTime = Time->nYinLiangTime;
					nDoscript.inKind=0;
				}
				break;
			case 1:
				{//¸£Ôµ ÉùÍû
					nDoscript.inCurTime  = Time->nExpTime - Player[CLIENT_PLAYER_INDEX].m_ExpTime;
					Player[CLIENT_PLAYER_INDEX].m_ExpTime      = Time->nExpTime;
					nDoscript.inKind=1;
				}
				break;
			case 2:
				{//½ð±Ò
					nDoscript.inCurTime  = Time->nJinBiTime - Player[CLIENT_PLAYER_INDEX].m_JinBiTime;
					Player[CLIENT_PLAYER_INDEX].m_JinBiTime = Time->nJinBiTime;
					nDoscript.inKind=2;

				}
				break;
			case 3:
				{//»ý·Ö
					nDoscript.inCurTime = Time->nExpPiontTime - Player[CLIENT_PLAYER_INDEX].m_ExpPiontTime;
					Player[CLIENT_PLAYER_INDEX].m_ExpPiontTime = Time->nExpPiontTime;
					nDoscript.inKind=3;
				}
				break;
			default:
				break;
			}

			SendClientDoScipt(&nDoscript);
		}
		break;
	case GDI_PLAYER_TIME_INFO:	
		{
			int nMin=0,nHour=0;
			if  (uParam)
			{ 
				KUiPlayerActivityInfo *Time = (KUiPlayerActivityInfo *)uParam;

				char nTimeInfo[64];

				nMin  = (g_SubWorldSet.m_nLoopRate)/(18*60);//µ±Ç°µÄÑ­»·Ê±¼ä   - (int)Player[CLIENT_PLAYER_INDEX].m_dwLoginTime
				nHour = 0;

				if (nMin>60)
				{ 
					nHour = nMin/60;  //Ð¡Ê±
					nMin -=60*nHour;
				} 

				Time->nHour     = nHour;
				Time->nMin      = nMin;
				Time->nNpcLevel = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Level;

				Time->nExpTime       = Player[CLIENT_PLAYER_INDEX].m_ExpTime;
				Time->nExpPiontTime  = Player[CLIENT_PLAYER_INDEX].m_ExpPiontTime;
				Time->nYinLiangTime  = Player[CLIENT_PLAYER_INDEX].m_YinLiangTime;
				Time->nJinBiTime     = Player[CLIENT_PLAYER_INDEX].m_JinBiTime;
				t_sprintf(Time->nTimeInfo, "%s %02d:%02d", strCoreInfo["Label_TimeInfo"].c_str(), nHour, nMin);
			} 

		}
		break;
	case GDI_TRADE_OPER_DATA:
		if (uParam == UTOD_IS_LOCKED)
			nRet = Player[CLIENT_PLAYER_INDEX].m_cTrade.m_nTradeLock;
		else if (uParam == UTOD_IS_TRADING)
			nRet = Player[CLIENT_PLAYER_INDEX].m_cTrade.m_nTradeState;
		else if (uParam == UTOD_IS_OTHER_LOCKED)
			nRet = Player[CLIENT_PLAYER_INDEX].m_cTrade.m_nTradeDestLock;
		else if (uParam == UTOD_IS_WILLING)
		{
			nRet =(int)(Player[CLIENT_PLAYER_INDEX].m_cMenuState.m_nState == PLAYER_MENU_STATE_TRADEOPEN);
		}
		break;
	case GDI_TRADE_PLAYER_ITEM_COUNT:
		nRet = 0;
		if (nParam==0)
			SendClientCmdGetCount(uParam);   //»ñÈ¡°ÚÌ¯ÕßµÄÎïÆ·ÊýÁ¿
		else
			SendClientCmdLianCount(uParam);  //»ñÈ¡Á´½ÓµÄÎïÆ·ÊýÁ¿
		break;
	case GDI_TRADE_PLAYER_ITEM:
		nRet = 0;
		if (uParam)//=0
		{
			int nCount = 0;
			KUiObjAtContRegion* pInfo = (KUiObjAtContRegion*)uParam;
            
			for (int i = 0; i < 60; ++i)//60
			{
                //CCLOG("GDI_TRADE_PLAYER_ITEM 1345 uParam: %d-nParam: %d", uParam, nParam);
				if (nCount>=nParam)
					break;
                CCLOG("g_cSellItem.m_sItem[i].nIdx 1347: i:%d-->nIdx:%d-nPrice: %d-nPlace: %d", i, g_cSellItem.m_sItem[i].nIdx, g_cSellItem.m_sItem[i].nPrice, g_cSellItem.m_sItem[i].nPlace);
                
                //g_cSellItem.m_sItem[i].nIdx = 1 + i;
				if (g_cSellItem.m_sItem[i].nIdx)
				{
                    CCLOG("g_cSellItem.m_sItem[i].nIdx 1352: %d", g_cSellItem.m_sItem[i].nIdx);
					pInfo->Obj.uGenre    = CGOG_PLAYERSELLITEM;//==12;
                    pInfo->Obj.uId       = g_cSellItem.m_sItem[i].nIdx;  //ÎïÆ·µÄË÷Òý

                    pInfo->Region.Width  = Item[pInfo->Obj.uId].GetWidth();
                    pInfo->Region.Height = Item[pInfo->Obj.uId].GetHeight();
                    pInfo->Region.h      = g_cSellItem.m_sItem[i].nX;
                    pInfo->Region.v      = g_cSellItem.m_sItem[i].nY;
                    pInfo->nContainer    = g_cSellItem.m_sItem[i].nPrice;
					++nCount;
					++pInfo; //ÏÂÒ»¸ö
				}
                else
                {
                    CCLOG("else 1365: %d", g_cSellItem.m_sItem[i].nIdx);
                }
			}
            CCLOG("nCount 1368: %d", nCount);
			nRet = nCount;
		} 
		else
		{
			nRet = g_cSellItem.GetCount();  //°ÚÌ¯ÊýÁ¿
            CCLOG("nCount 1369: %d", nRet);
		}
		break;
	case GDI_PARADE_EQUIPMENT:
		nRet = 0;
		if (uParam)
		{
			// TODO£ºÔÝÊ±Ã»ÓÐ×öµÚ¶þÌ××°±¸
			if (nParam == 1)
				break;

			int PartConvert[itempart_num] = 
			{
				UIEP_HEAD,		//Í·´÷
				UIEP_BODY,		//Éí´©
				UIEP_BELT,	//Ñü²¿
				UIEP_WEAPON,//ÎäÆ÷
				UIEP_FOOT,	//Ñ¥×Ó
				UIEP_CUFF, //ÊÖïí»ò»¤Íó
				UIEP_AMULET, //ÏîÁ´
				UIEP_RING1,	//½ä×Ó1
				UIEP_RING2,	//½ä×Ó2
				UIEP_PENDANT, //ÏãÄÒ»òÓñÅå
				UIEP_HORSE,	//ÂíÆ¥
				UIEP_MASK,		//Ãæ¾ß
				UIEP_PIFENG,	    //Åû·ç
				UIEP_YINJIAN,    //Ó¡¼ø
				UIEP_SHIPING,	//ÊÎÆ·
			};

			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;

			for (int i = 0; i < itempart_num; ++i)
			{
				pInfo->Obj.uId = g_cViewItem.m_sItem[i].nIdx;
				if (pInfo->Obj.uId)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;

					pInfo->Region.Width  = Item[pInfo->Obj.uId].GetWidth();
					pInfo->Region.Height = Item[pInfo->Obj.uId].GetHeight();
					pInfo->Region.v      = PartConvert[i];
					pInfo->Region.h      = 0;
				}
				else
				{
					pInfo->Obj.uGenre    = CGOG_NOTHING;
					pInfo->Region.v      = PartConvert[i];
					pInfo->Region.h      = 0;
				}
				nCount++;
				pInfo++;
			}
			nRet = nCount;
		}
		break;
		//Ö÷½ÇÍ³Ë§ÄÜÁ¦Ïà¹ØµÄÊý¾Ý
		//uParam = (KUiPlayerLeaderShip*) -> Ö÷½ÇÍ³Ë§ÄÜÁ¦Ïà¹ØµÄÊý¾Ý½á¹¹Ö¸Õë
	case GDI_PLAYER_LEADERSHIP:
		if (uParam)
		{
			KUiPlayerLeaderShip* pInfo = (KUiPlayerLeaderShip*)uParam ;
			pInfo->nLeaderShipExperience = Player[CLIENT_PLAYER_INDEX].m_dwLeadExp ;		//Í³Ë§Á¦¾­ÑéÖµ
			//to do: waiting for...;
			pInfo->nLeaderShipExperienceFull = Player[CLIENT_PLAYER_INDEX].m_dwNextLevelLeadExp;//Í³Ë§Á¦¾­ÑéÖµ
			pInfo->nLeaderShipLevel = Player[CLIENT_PLAYER_INDEX].m_dwLeadLevel ;			//Í³Ë§Á¦µÈ¼¶
		}
		break;
	case GDI_NEARBY_PLAYER_LIST:
		nRet = NpcSet.GetAroundPlayer((KUiPlayerItem*)uParam, nParam);
		break;
		//»ñÈ¡ÖÜÎ§¹Âµ¥¿ÉÊÜÑûÇëµÄÍæ¼ÒµÄÁÐ±í
		//²ÎÊýº¬ÒåÍ¬GDI_NEARBY_PLAYER_LIST
	case GDI_NEARBY_IDLE_PLAYER_LIST:
		nRet = NpcSet.GetAroundPlayerForTeamInvite((KUiPlayerItem*)uParam,nParam);
		break;
	case GDI_LAOHUJI_INFO:
	{
		if (uParam>0)
		   SendClientSetTaskVal(uParam); //ÉèÖÃ¿Í»§¶ËµÄ ÃÅÅÉÎ¨Ò»ÐòºÅ
	}
	break;
	case GDI_CHESSMENT:
		{
			SendClientCPLockCmd();
		}
		break;
	case GDI_LEFT_ENABLE_SKILLS:
		{
			KUiSkillData * pSkills = (KUiSkillData*)uParam;
			int nCount = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetLeftSkillSortList(pSkills);
			return nCount;
		}
		break;
		//ÏÔÊ¾ÓÒ¼ü¼¼ÄÜÁÐ±í
		//uParam = (KUiSkillData*) pSkills -> °üº¬65¸öKUiSkillDataµÄÊý×éÓÃÓÚ´æ´¢¸÷¼¼ÄÜµÄÊý¾Ý¡£
		//								KUiSkillData::nLevelÓÃÀ´±íÊö¼¼ÄÜÏÔÊ¾ÔÚµÚ¼¸ÐÐ
		//Return = ·µ»ØÓÐÐ§Êý¾ÝµÄSkillsµÄÊýÄ¿
	case GDI_RIGHT_ENABLE_SKILLS:
		{
			KUiSkillData * pSkills = (KUiSkillData*)uParam;
			int nCount = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetRightSkillSortList(pSkills);
			return nCount;
		}
		break;
	case GDI_PLAYER_TIMEINFO:
		{
			if  (uParam)
			{ 
				KUiPlayerGameTime *pTime = (KUiPlayerGameTime *)uParam;
				pTime->npTime = (g_SubWorldSet.m_nLoopRate)/18;  //Ãë
			}
		}
		break;
		//Ö÷½ÇµÄÒ»Ð©Ò×±äµÄÊôÐÔÊý¾Ý
	//uParam = (KUiPlayerAttribute*)pInfo
	case GDI_PLAYER_RT_ATTRIBUTE:
		if (uParam)
		{
			KUiPlayerAttribute* pInfo = (KUiPlayerAttribute*)uParam;
			KNpc*	pNpc = &Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex];
			pInfo->nMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_equipment);				//ÒøÁ½
			pInfo->nXu = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetxLient(room_equipment);
			pInfo->nBARemainPoint = Player[CLIENT_PLAYER_INDEX].m_nAttributePoint;						//»ù±¾ÊôÐÔÊ£ÓàµãÊý
			pInfo->nStrength = Player[CLIENT_PLAYER_INDEX].m_nCurStrength;								//Á¦Á¿
			pInfo->nDexterity = Player[CLIENT_PLAYER_INDEX].m_nCurDexterity;//Éí·¨							//Éí·¨
			pInfo->nVitality = Player[CLIENT_PLAYER_INDEX].m_nCurVitality;								//»îÁ¦
			pInfo->nEnergy = Player[CLIENT_PLAYER_INDEX].m_nCurEngergy;	//¾«Á¦
			pInfo->nPKValue = Player[CLIENT_PLAYER_INDEX].m_cPK.GetPKValue();	//tnpk
			pInfo->nRepute = Player[CLIENT_PLAYER_INDEX].m_cRepute.GetReputeValue(); //ÉùÍû
			pInfo->nFuYuan = Player[CLIENT_PLAYER_INDEX].m_cFuYuan.GetFuYuanValue(); //¸»Ô´
			pInfo->nReBorn = Player[CLIENT_PLAYER_INDEX].m_cReBorn.GetReBornCount();   //×ªÉú´ÎÊý
			pInfo->nRankInWorld = Player[CLIENT_PLAYER_INDEX].m_nWorldStat;
            pInfo->nLuky=Player[CLIENT_PLAYER_INDEX].m_nCurLucky*Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].IsLuKey*Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_GoldLucky; //µ±Ç°ÐÒÔËÖµ
            pInfo->nZhonji=pNpc->m_CurrentzhongjiRate;  //µ±Ç°ÖØ»÷m_nCurLucky
            pInfo->nDangge=pNpc->m_CurrentdanggeRate;   //µ±Ç°µµ¸ñm_nUpExp
            pInfo->nSprRankId  = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_btRankFFId; //³ÆºÅID

			Player[CLIENT_PLAYER_INDEX].GetEchoDamage(&pInfo->nRightKillMin,&pInfo->nRightKillMax,1);
			Player[CLIENT_PLAYER_INDEX].GetEchoDamage(&pInfo->nKillMIN,&pInfo->nKillMAX,0);				//×î´ó×îÐ¡É±ÉËÁ¦
			pInfo->nAttack      = pNpc->m_CurrentSkillMingZhong+(pNpc->m_CurrentAttackRating+pNpc->m_CurrentAttackRatingEnhancev)*(100+pNpc->m_CurrentAttackRatingEnhancep)/100;				//ÃüÖÐÁ¦
			pInfo->nDefence     = pNpc->m_CurrentDefend;				//ÉÁ±ÜÂÊ
			pInfo->nMoveSpeed   = pNpc->m_CurrentRunSpeed;				//ÒÆ¶¯ËÙ¶È
			pInfo->nAttackSpeed = pNpc->m_CurrentAttackSpeed;			//Íâ¹¥»÷ËÙ¶È
			pInfo->nCastSpeed   = pNpc->m_CurrentCastSpeed;             //ÄÚ¹¥»÷ËÙ¶È

			pInfo->nForBitChat  = Player[CLIENT_PLAYER_INDEX].m_nForbiddenFlag;
			////ÎïÀí·ÀÓù
			//if (pNpc->m_CurrentPhysicsResistMax >= pNpc->m_CurrentPhysicsResist)
			//	t_sprintf(pInfo->nPhyDef,"%d/%d/%d", pNpc->m_CurrentPhysicsResist,pNpc->m_CurrentPhysicsResistMax,pNpc->m_PhysicsResistMax);
			//else
			//	t_sprintf(pInfo->nPhyDef,"%d/%d/%d", pNpc->m_CurrentPhysicsResistMax,pNpc->m_CurrentPhysicsResistMax,pNpc->m_PhysicsResistMax);
			////±ù¶³·ÀÓù
			//if (pNpc->m_CurrentColdResistMax >= pNpc->m_CurrentColdResist)
   //             t_sprintf(pInfo->nCoolDef,"%d/%d/%d", pNpc->m_CurrentColdResist,pNpc->m_CurrentColdResistMax,pNpc->m_ColdResistMax);
			//else
			//	t_sprintf(pInfo->nCoolDef,"%d/%d/%d", pNpc->m_CurrentColdResistMax,pNpc->m_CurrentColdResistMax,pNpc->m_ColdResistMax);
			////ÉÁµç·ÀÓù
			//if (pNpc->m_CurrentLightResistMax >= pNpc->m_CurrentLightResist)
			//	t_sprintf(pInfo->nLightDef,"%d/%d/%d", pNpc->m_CurrentLightResist,pNpc->m_CurrentLightResistMax,pNpc->m_LightResistMax);
			//else
			//	t_sprintf(pInfo->nLightDef,"%d/%d/%d", pNpc->m_CurrentLightResistMax,pNpc->m_CurrentLightResistMax,pNpc->m_LightResistMax);
			////»ðÑæ·ÀÓù
			//if (pNpc->m_CurrentFireResistMax >= pNpc->m_CurrentFireResist)
			//	t_sprintf(pInfo->nFireDef,"%d/%d/%d", pNpc->m_CurrentFireResist,pNpc->m_CurrentFireResistMax,pNpc->m_FireResistMax);
			//else
			//	t_sprintf(pInfo->nFireDef,"%d/%d/%d", pNpc->m_CurrentFireResistMax,pNpc->m_CurrentFireResistMax,pNpc->m_FireResistMax);
			////¶¾ËØ·ÀÓù
			//if (pNpc->m_CurrentPoisonResistMax >= pNpc->m_CurrentPoisonResist)
			//	t_sprintf(pInfo->nPoisonDef,"%d/%d/%d", pNpc->m_CurrentPoisonResist,pNpc->m_CurrentPoisonResistMax,pNpc->m_PoisonResistMax);
			//else
			//	t_sprintf(pInfo->nPoisonDef,"%d/%d/%d", pNpc->m_CurrentPoisonResistMax,pNpc->m_CurrentPoisonResistMax,pNpc->m_PoisonResistMax);

			int divideMax = 0;
			g_GameSetTing.GetInteger("SYSTEM", "BASE_RESIST_DIVIDE_AFTER_MAX", 15, &divideMax);

			//Phong thu
			if (pNpc->m_CurrentPhysicsResistMax >= pNpc->m_CurrentPhysicsResist)
				t_sprintf(pInfo->nPhyDef, "%d%%", pNpc->m_CurrentPhysicsResist);
			else
			{
				int currentPoint = (pNpc->m_CurrentPhysicsResist - pNpc->m_CurrentPhysicsResistMax) / divideMax;
				t_sprintf(pInfo->nPhyDef, "%d%% + %d%%", pNpc->m_CurrentPhysicsResistMax, currentPoint);
			}
			//Khang bang
			if (pNpc->m_CurrentColdResistMax >= pNpc->m_CurrentColdResist)
				t_sprintf(pInfo->nCoolDef, "%d%%", pNpc->m_CurrentColdResist);
			else
			{
				int currentPoint = (pNpc->m_CurrentColdResist - pNpc->m_CurrentColdResist) / divideMax;
				t_sprintf(pInfo->nCoolDef, "%d%% + %d%%", pNpc->m_CurrentColdResistMax, currentPoint);
			}
			//Khang loi
			if (pNpc->m_CurrentLightResistMax >= pNpc->m_CurrentLightResist)
				t_sprintf(pInfo->nLightDef, "%d%%", pNpc->m_CurrentLightResist);
			else
			{
				int currentPoint = (pNpc->m_CurrentLightResist - pNpc->m_CurrentLightResistMax) / divideMax;
				t_sprintf(pInfo->nLightDef, "%d%% + %d%%", pNpc->m_CurrentLightResistMax, currentPoint);
			}
			//Khang hoa
			if (pNpc->m_CurrentFireResistMax >= pNpc->m_CurrentFireResist)
				t_sprintf(pInfo->nFireDef, "%d%%", pNpc->m_CurrentFireResist);
			else
			{
				int currentPoint = (pNpc->m_CurrentFireResist - pNpc->m_CurrentFireResistMax) / divideMax;
				t_sprintf(pInfo->nFireDef, "%d%% + %d%%", pNpc->m_CurrentFireResistMax, currentPoint);
			}
			//Khang doc
			if (pNpc->m_CurrentPoisonResistMax >= pNpc->m_CurrentPoisonResist)
				t_sprintf(pInfo->nPoisonDef, "%d%%", pNpc->m_CurrentPoisonResist);
			else
			{
				int currentPoint = (pNpc->m_CurrentPoisonResist - pNpc->m_CurrentPoisonResistMax) / divideMax;
				t_sprintf(pInfo->nPoisonDef, "%d%% + %d%%", pNpc->m_CurrentPoisonResistMax, currentPoint);
			}

			pInfo->nLevel = pNpc->m_Level;
			memset(pInfo->StatusDesc, 0, sizeof(pInfo->StatusDesc));
			switch(pNpc->m_Series)
			{
            CCLOG("pNpc->m_Series: %d", pNpc->m_Series);
			case series_water:
				strcpy(pInfo->StatusDesc, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_WATER));
				break;
			case series_wood:
				strcpy(pInfo->StatusDesc, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_MOOD));
				break;
			case series_metal:
				strcpy(pInfo->StatusDesc, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_METAL));
				break;
			case series_fire:
				strcpy(pInfo->StatusDesc, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_FIRE));
				break;
			case series_earth:
				strcpy(pInfo->StatusDesc, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_EARTH));
				break;
			}
		}
		break;
	case GDI_PLAYER_RT_INFO:
		if (uParam)
		{
			KUiPlayerRuntimeInfo* pInfo = (KUiPlayerRuntimeInfo*)uParam;
			pInfo->nLifeFull = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLifeMax;		//ÉúÃüÂúÖµ
			pInfo->nLife = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentLife;				//ÉúÃü
			pInfo->nManaFull = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentManaMax;		//ÄÚÁ¦ÂúÖµ
			pInfo->nMana = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentMana;				//ÄÚÁ¦
			pInfo->nStaminaFull = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentStaminaMax;//ÌåÁ¦ÂúÖµ
			pInfo->nStamina = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentStamina;		//ÌåÁ¦

			pInfo->nAngryFull = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentNuQiMax;		//Å­ÂúÖµ
			//pInfo->nAngry = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentNuQi;			//Å­

			pInfo->nExperienceFull = Player[CLIENT_PLAYER_INDEX].m_nNextLevelExp;		        //¾­ÑéÂúÖµ
			pInfo->nExperience = Player[CLIENT_PLAYER_INDEX].m_nExp;					        //¾­Ñé
			pInfo->nCurLevelExperience = Player[CLIENT_PLAYER_INDEX].m_nNextLevelExp;
			pInfo->nIsGetSkill = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_IsgetSkill;        //ÊÇ·ñÊ°È¡¼¼ÄÜ×´Ì¬
			//	pInfo->nIsGetChaqi = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BtnFlag;           //ÊÇ·ñ²åÆì×´Ì¬
			pInfo->byActionDisable = 0;
			//to do	¸øpInfo->bActionDisable¡¢¸³ÓèºÏÊÊµÄÖµ
			pInfo->nVipType = Player[CLIENT_PLAYER_INDEX].m_nVipType; //»áÔ±ÀàÐÍ
			pInfo->byAction = PA_NONE;

			if (Player[CLIENT_PLAYER_INDEX].m_RunStatus)
				pInfo->byAction |= PA_RUN;

			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_sit)
				pInfo->byAction |= PA_SIT;
			pInfo->wReserved = 0;
			pInfo->nGameLeftTime=Player[CLIENT_PLAYER_INDEX].m_GameLeftTime;
			pInfo->nIsTranse = Player[CLIENT_PLAYER_INDEX].m_IsTranse;
		}
		break;
	case GDI_PLAYER_BASE_INFO:
		if (uParam)
		{
			KUiPlayerBaseInfo* pInfo = (KUiPlayerBaseInfo*)uParam;
			int nIndex = 0,nPlayerIdx=0;
			if (nParam == 0)
			{
				nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;  //dwid
				pInfo->nCurFaction = Player[CLIENT_PLAYER_INDEX].m_cFaction.m_nCurFaction;
				pInfo->nCurTong = Player[CLIENT_PLAYER_INDEX].m_cTong.GetTongNameID();
				pInfo->nCurPinDao =	Player[CLIENT_PLAYER_INDEX].m_nCurPinDao;
				//pInfo->nCurFaction = -1; //ÉèÖÃÃ»ÃÅÅÉ
				nPlayerIdx=CLIENT_PLAYER_INDEX;
				pInfo->nMissionGroup  = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nMissionGroup;
			}
			else
			{
				nIndex = NpcSet.SearchID(nParam);
				pInfo->nCurFaction = -1;
				pInfo->nMissionGroup = -1;
				pInfo->nCurTong = 0;
				if (nIndex)
					nPlayerIdx= Npc[nIndex].GetNpcPepoleID();
			}
			if (nIndex)
			{
				strcpy(pInfo->Name, Npc[nIndex].Name);
				//to do:no implements in this version
				pInfo->Agname[0] = 0;
				pInfo->Title[0] = 0;
				if (Npc[nIndex].m_btRankId)
				{
					char szRankId[5];
					 t_sprintf(szRankId,"%d",Npc[nIndex].m_btRankId);
					//itoa(Npc[nIndex].m_btRankId, szRankId, 10);
					g_RankTabSetting.GetString(szRankId, "RANKSTR", "", pInfo->Title, sizeof(pInfo->Title));//fix by tuanln

				}

				pInfo->nRankInWorld = Player[nPlayerIdx].m_nWorldStat; //¸öÈËÅÅÃû
				pInfo->nRankInWorld = Npc[nIndex].nRankInWorld;		   //ÊÀ½çÅÅÃû
				pInfo->nRepute = Npc[nIndex].nRepute;                  //ÉùÍû
				pInfo->nPKValue = Npc[nIndex].nPKValue;                // PK
				pInfo->nReBorn = Npc[nIndex].nReBorn;                  //×ªÉú´ÎÊý

				if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_TongBanNum)
				{//ÒÑ¾­ÕÙ»½ÁË³èÎïµÄ

					int nNpcIdx=0;
					nNpcIdx =NpcSet.SearchID(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_TongBanNum);
					if (nNpcIdx>0)
						pInfo->nTonLuky=Npc[nNpcIdx].m_nCurNpcLucky;
					else
						pInfo->nTonLuky=0;
				}
				else
					pInfo->nTonLuky=0;

				pInfo->nLucky  = Player[nPlayerIdx].m_nCurLucky*Npc[nIndex].IsLuKey*Npc[nIndex].m_GoldLucky; //µ±Ç°ÐÒÔËÖµ
				pInfo->nReBornLevel	= Player[nPlayerIdx].m_cReBorn.GetReBornCurLevel();
				if (nParam == 0)
					SendClientSetTaskVal(130); //ÉèÖÃ¿Í»§¶ËµÄ ÃÅÅÉÎ¨Ò»ÐòºÅ
			}
		}
		break;
	case GDI_PK_SETTING:					//»ñÈ¡pkÉèÖÃ
		nRet = Player[CLIENT_PLAYER_INDEX].m_cPK.GetNormalPKState();
		break;
	case GDI_IMMEDIATEITEM_NUM:  //»ñÈ¡¿ì½ÝÃæ°åµÄÎïÆ·ÔÚ×Üµþ¼ÓÊýÁ¿
		if (uParam >= 0 && uParam < 9)
			nRet = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetSameEquipmentItemNum(nParam);
			//nRet = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetSameDetailItemNum(uParam);
		break;
	case GDI_ITEM_LIMIT_NUM:  
			nRet = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetLimitItemCountID(nParam);
		break;
	case GDI_PLAYER_SKILL_ADDPOINT:
		{//»ñÈ¡¶îÍâµÄÔö¼ÓµÄ¼¼ÄÜµÈ¼¶
			if (uParam)
			{ 
				int nList = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(uParam);
				nRet = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetAddPoint(nList);//---¶îÍâ¼¼ÄÜµã
			} 
		}
		break;
	case GDI_ITEM_IN_STORE_BOX:
		nRet = 0;
		if (uParam)
		{
			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;
			pInfo->Obj.uGenre = CGOG_MONEY;
			pInfo->Obj.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
			nCount++;
			pInfo++;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_repositoryroom)
			{
				pInfo->Obj.uGenre = CGOG_ITEM;
				pInfo->Obj.uId = pItem->nIdx;
				pInfo->Region.h = pItem->nX;
				pInfo->Region.v = pItem->nY;
				pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
				pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
				nCount++;
				pInfo++;
			}
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_repositoryroom)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;
					pInfo->Obj.uId = pItem->nIdx;		
					pInfo->Region.h = pItem->nX;
					pInfo->Region.v = pItem->nY;
					pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
					pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
					nCount++;
					pInfo++;
				}
				if (nCount > nParam)
					break;
			}
			nRet = nCount;
		}
		else
		{
			int nCount = 0;
			// µÚÒ»¸öÊÇÇ®
			nCount++;
			// ºóÃæÊÇ×°±¸
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_repositoryroom)
				nCount++;
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_repositoryroom)
					nCount++;
			}
			nRet = nCount;
		}
		break;
	case GDI_ITEM_IN_EX_BOX1:	// mo rong ruong 1
		nRet = 0;
		if (uParam)
		{
			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;
			pInfo->Obj.uGenre = CGOG_MONEY;
			pInfo->Obj.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_exbox1);
			nCount++;
			pInfo++;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_exbox1room)
			{
				pInfo->Obj.uGenre = CGOG_ITEM;
				pInfo->Obj.uId = pItem->nIdx;
				pInfo->Region.h = pItem->nX;
				pInfo->Region.v = pItem->nY;
				pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
				pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
				nCount++;
				pInfo++;
			}
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_exbox1room)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;
					pInfo->Obj.uId = pItem->nIdx;		
					pInfo->Region.h = pItem->nX;
					pInfo->Region.v = pItem->nY;
					pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
					pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
					nCount++;
					pInfo++;
				}
				if (nCount > nParam)
					break;
			}
			nRet = nCount;
		}
		else
		{
			int nCount = 0;
			// µÚÒ»¸öÊÇÇ®
			nCount++;
			// ºóÃæÊÇ×°±¸
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_exbox1room)
				nCount++;
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_exbox1room)
					nCount++;
			}
			nRet = nCount;
		}
		break;
	case GDI_ITEM_IN_EX_BOX2:	// mo rong ruong 2
		nRet = 0;
		if (uParam)
		{
			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;
			pInfo->Obj.uGenre = CGOG_MONEY;
			pInfo->Obj.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_exbox2);
			nCount++;
			pInfo++;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_exbox2room)
			{
				pInfo->Obj.uGenre = CGOG_ITEM;
				pInfo->Obj.uId = pItem->nIdx;
				pInfo->Region.h = pItem->nX;
				pInfo->Region.v = pItem->nY;
				pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
				pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
				nCount++;
				pInfo++;
			}
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_exbox2room)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;
					pInfo->Obj.uId = pItem->nIdx;		
					pInfo->Region.h = pItem->nX;
					pInfo->Region.v = pItem->nY;
					pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
					pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
					nCount++;
					pInfo++;
				}
				if (nCount > nParam)
					break;
			}
			nRet = nCount;
		}
		else
		{
			int nCount = 0;
			// µÚÒ»¸öÊÇÇ®
			nCount++;
			// ºóÃæÊÇ×°±¸
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_exbox2room)
				nCount++;
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_exbox2room)
					nCount++;
			}
			nRet = nCount;
		}
		break;
	case GDI_ITEM_IN_EX_BOX3:	// mo rong ruong 3
		nRet = 0;
		if (uParam)
		{
			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;
			pInfo->Obj.uGenre = CGOG_MONEY;
			pInfo->Obj.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_exbox3);
			nCount++;
			pInfo++;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_exbox3room)
			{
				pInfo->Obj.uGenre = CGOG_ITEM;
				pInfo->Obj.uId = pItem->nIdx;
				pInfo->Region.h = pItem->nX;
				pInfo->Region.v = pItem->nY;
				pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
				pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
				nCount++;
				pInfo++;
			}
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_exbox3room)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;
					pInfo->Obj.uId = pItem->nIdx;		
					pInfo->Region.h = pItem->nX;
					pInfo->Region.v = pItem->nY;
					pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
					pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
					nCount++;
					pInfo++;
				}
				if (nCount > nParam)
					break;
			}
			nRet = nCount;
		}
		else
		{
			int nCount = 0;
			// µÚÒ»¸öÊÇÇ®
			nCount++;
			// ºóÃæÊÇ×°±¸
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_exbox3room)
				nCount++;
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_exbox3room)
					nCount++;
			}
			nRet = nCount;
		}
		break;
	case GDI_ITEM_EX:	// Í¬°é°ü¸¤
		nRet = 0;
		if (uParam)
		{
			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;
			pInfo->Obj.uGenre     = CGOG_MONEY;
			pInfo->Obj.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_equipmentex);
			nCount++;
			pInfo++;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_equiproomex)
			{
				pInfo->Obj.uGenre = CGOG_ITEM;
				pInfo->Obj.uId = pItem->nIdx;
				pInfo->Region.h = pItem->nX;
				pInfo->Region.v = pItem->nY;
				pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
				pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
				nCount++;
				pInfo++;
			}
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_equiproomex)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;
					pInfo->Obj.uId = pItem->nIdx;		
					pInfo->Region.h = pItem->nX;
					pInfo->Region.v = pItem->nY;
					pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
					pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
					nCount++;
					pInfo++;
				}
				if (nCount > nParam)
					break;
			}
			nRet = nCount;
		}
		else
		{
			int nCount = 0;
			// µÚÒ»¸öÊÇÇ®
			nCount++;
			// ºóÃæÊÇ×°±¸
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_equiproomex)
				nCount++;
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_equiproomex)
					nCount++;
			}
			nRet = nCount;
		}
		break;
		//Ö÷½Ç×°±¸ÎïÆ·
		//uParam = (KUiObjAtRegion*)pInfo -> °üº¬10¸öÔªËØµÄKUiObjAtRegion½á¹¹Êý×éÖ¸Õë£¬
		//			KUiObjAtRegion½á¹¹ÓÃÓÚ´æ´¢×°±¸µÄÊý¾ÝºÍ·ÅÖÃÎ»ÖÃÐÅÏ¢¡£
		//			KUiObjAtRegion::Region::h ±íÊ¾ÊôÓÚµÚ¼¸Ì××°±¸
		//			KUiObjAtRegion::Region::v ±íÊ¾ÊôÓÚÄÄ¸öÎ»ÖÃµÄ×°±¸,ÆäÖµÎªÃ·¾ÙÀàÐÍ
		//			UI_EQUIPMENT_POSITIONµÄÈ¡ÖµÖ®Ò»¡£Çë²Î¿´UI_EQUIPMENT_POSITIONµÄ×¢ÊÍ¡£
		//nParam =	Òª»ñÈ¡µÄÊÇµÚ¼¸Ì××°±¸ÐÅÏ¢
		//Return =  ÆäÖµ±íÊ¾pInfoÊý×éÖÐµÄÇ°¶àÉÙ¸öKUiObjAtRegion½á¹¹±»Ìî³äÁËÓÐÐ§µÄÊý¾Ý¡£
	case GDI_EQUIPMENT:
		nRet = 0;
		if (uParam)
		{
			// TODO£ºÔÝÊ±Ã»ÓÐ×öµÚ¶þÌ××°±¸
			if (nParam == 1)
				break;

			int PartConvert[itempart_num] = 
			{
				UIEP_HEAD,		//Í·´÷
				UIEP_BODY,		//Éí´©
				UIEP_BELT,	//Ñü²¿
				UIEP_WEAPON,//ÎäÆ÷
				UIEP_FOOT,	//Ñ¥×Ó
				UIEP_CUFF, //ÊÖïí»ò»¤Íó
				UIEP_AMULET, //ÏîÁ´
				UIEP_RING1,	//½ä×Ó1
				UIEP_RING2,	//½ä×Ó2
				UIEP_PENDANT, //ÏãÄÒ»òÓñÅå
				UIEP_HORSE,	//ÂíÆ¥
				UIEP_MASK,		//Ãæ¾ß
				UIEP_PIFENG,	    //Åû·ç
				UIEP_YINJIAN,    //Ó¡¼ø
				UIEP_SHIPING,	//ÊÎÆ·
			};

			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;

			for (int i = 0; i < itempart_num; ++i)
			{
				pInfo->Obj.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(i);//»ñÈ¡Õâ¸öBOXµÄÀïµÄË÷Òý
				if (pInfo->Obj.uId)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;
					pInfo->Region.Width  = Item[pInfo->Obj.uId].GetWidth();
					pInfo->Region.Height = Item[pInfo->Obj.uId].GetHeight();
					pInfo->Region.v      = PartConvert[i];
					pInfo->Region.h      = 0;
				}
				else
				{//Õâ¸öÎ»ÖÃÃ»ÓÐ¶«Î÷
					pInfo->Obj.uGenre    = CGOG_NOTHING;
					pInfo->Region.v      = PartConvert[i];
					pInfo->Region.h      = 0;
				}
				nCount++;
				pInfo++;
			}
			nRet = nCount;
		}
		break;
		//»ñµÃÎïÆ·ÔÚÄ³¸ö»·¾³Î»ÖÃµÄÊôÐÔ×´Ì¬
		//uParam = (KUiGameObject*)pObj£¨µ±nParam==0Ê±£©ÎïÆ·µÄÐÅÏ¢
		//uParam = (KUiObjAtContRegion*)pObj£¨µ±nParam!=0Ê±£©ÎïÆ·µÄÐÅÏ¢
		//nParam = (int)(bool)bJustTry  ÊÇ·ñÖ»ÊÇ³¢ÊÔ·ÅÖÃ
		//Return = (ITEM_IN_ENVIRO_PROP)eProp ÎïÆ·µÄÊôÐÔ×´Ì¬
	case GDI_ITEM_IN_ENVIRO_PROP:
		{
            CCLOG("GDI_ITEM_IN_ENVIRO_PROP 2109: %d-%d", uParam, nParam);
			if (!nParam)
			{
				KUiGameObject *pObj = (KUiGameObject *)uParam;
				if (pObj->uGenre != CGOG_ITEM && pObj->uGenre != CGOG_NPCSELLITEM && pObj->uGenre != CGOG_NPCSELLITEM_PAI)
					break;

				KItem* pItem = NULL;

				if (pObj->uGenre == CGOG_ITEM && pObj->uId > 0 && pObj->uId < MAX_ITEM)
				{
					pItem = &Item[pObj->uId];
                    
				}
				else if (pObj->uGenre == CGOG_NPCSELLITEM)
				{
					int nIdx = BuySell.GetItemIndex(Player[CLIENT_PLAYER_INDEX].m_BuyInfo.m_nBuyIdx, pObj->uId);
					pItem = BuySell.GetItemidx(nIdx);
				}
				else if (pObj->uGenre == CGOG_NPCSELLITEM_PAI)
				{
					//int nIdx = BuySell.GetItemIndex(Player[CLIENT_PLAYER_INDEX].m_BuyInfo.m_nBuyIdx, pObj->uId);
					pItem = BuySell.GetItemDataByidx(pObj->uId);
				}

				//_ASSERT(pItem);
				if (!pItem || pItem->GetGenre() != item_equip)
					break;

				if (Player[CLIENT_PLAYER_INDEX].m_ItemList.CanEquip(pItem))
				{
					if (Item[pObj->uId].GetDurability() == 0 || Item[pObj->uId].GetDurability() == 1)
						nRet = IIEP_NOT_USEABLE;
					else
						nRet = IIEP_NORMAL;
				}
				else
				{
					nRet = IIEP_NOT_USEABLE;
				}
			}
			else
			{
				KUiObjAtContRegion *pObj = (KUiObjAtContRegion *)uParam;
				if (pObj->Obj.uGenre != CGOG_ITEM || pObj->Obj.uId >= MAX_ITEM)
					break;

				int PartConvert[itempart_num] = 
				{ 
					//itempart_head,
					//itempart_weapon,
					//itempart_amulet,
					//itempart_cuff,
					//itempart_body,	
					//itempart_belt,
					//itempart_ring1,	
					//itempart_ring2,
					//itempart_pendant,
					//itempart_foot,
					//itempart_horse,
					//itempart_mask,//   Ãæ¾ß
					//itempart_pifeng,
					//itempart_yinjian,
					//itempart_shiping	//Åû·ç		
					itempart_head,	// Í·
					itempart_body,		// ÉíÌå
					itempart_belt,		// Ñü´ø
					itempart_weapon,	// ÎäÆ÷
					itempart_foot,	    //Ñ¥×Ó
					itempart_cuff,		//ÊÖïí»ò»¤Íó
					itempart_amulet,    //ÏîÁ´
					itempart_ring1,	    //½ä×Ó
					itempart_ring2,		//½ä×Ó
					itempart_pendant,	//ÏãÄÒ»òÓñÅå
					itempart_horse,	    //Âí
					itempart_mask,	    //Ãæ¾ß
					itempart_pifeng,
					itempart_yinjian,
					itempart_shiping,
				};

				//_ASSERT(pObj->eContainer < itempart_num);

				if (pObj->eContainer >= itempart_num || pObj->eContainer < 0)
					break;

				if (Item[pObj->Obj.uId].GetGenre() != item_equip)
					break;

				int nPlace = PartConvert[pObj->eContainer];

				if (Player[CLIENT_PLAYER_INDEX].m_ItemList.CanEquip(pObj->Obj.uId, nPlace)) 
				{
					if (Item[pObj->Obj.uId].GetDurability() == 0 || Item[pObj->Obj.uId].GetDurability() == 1)
						nRet = IIEP_NOT_USEABLE;
					else
						nRet = IIEP_NORMAL;
				}	
				else
				{
					nRet = IIEP_NOT_USEABLE;
				}
			}
		}
		break;
	case GDI_ITEM_TAKEN_WITH: //Íæ¼ÒËæÉíËù´øµÄÎïÆ·ÐÅÏ¢£¡
		nRet = 0;
		if (uParam)
		{
			int nCount = 0;
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*)uParam;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_equiproom)
			{
				pInfo->Obj.uGenre = CGOG_ITEM;
				pInfo->Obj.uId  = pItem->nIdx;
				pInfo->Region.h = pItem->nX;
				pInfo->Region.v = pItem->nY;
				pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
				pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
				nCount++;
				pInfo++;
			}
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_equiproom)
				{
					pInfo->Obj.uGenre = CGOG_ITEM;
					pInfo->Obj.uId = pItem->nIdx;		
					pInfo->Region.h = pItem->nX;
					pInfo->Region.v = pItem->nY;
					pInfo->Region.Width = Item[pItem->nIdx].GetWidth();
					pInfo->Region.Height = Item[pItem->nIdx].GetHeight();
					nCount++;
					pInfo++;
				}
				if (nCount > nParam)
					break;
			}
			nRet = nCount;
		}
		else if (nParam==0)
		{
			int nCount = 0;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_equiproom)
				nCount++;
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_equiproom)
					nCount++;
			}
			nRet = nCount;
		}
		else if (nParam==1)
		{
			int nCount = 0;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			if (pItem && pItem->nPlace == pos_equiproom && Item[pItem->nIdx].GetTradePrice()>0)  //°ÚÌ¯¼Û¸ñ´óÓÚÁãµÄ
				nCount++;
			while(pItem)
			{
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem && pItem->nPlace == pos_equiproom && Item[pItem->nIdx].GetTradePrice()>0)
					nCount++;
			}

			nRet = nCount;
		}
		break;
	case GDI_PLAYER_HOLD_XU:	
		    nRet = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetxLient(room_equipment); //µÃµ½½ð±Ò
	    break;
	case GDI_PLAYER_HOLD_MONEY:
	    {
			if (nParam==0)
				nRet = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_equipment);  //µÃµ½½£ÏÀ±Ò
			else if (nParam==1)
				nRet = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetxLient(room_equipment); //µÃµ½½ð±Ò
			else if (nParam==2)
				nRet = Player[CLIENT_PLAYER_INDEX].m_cFuYuan.GetFuYuanValue(); //µÃµ½¸»Ô´
			else if (nParam==3)
				nRet = Player[CLIENT_PLAYER_INDEX].m_cRepute.GetReputeValue(); //µÃµ½ÉùÍû
			else if (nParam==5)
			{
					PLAYER_GET_TASKVAL_COMMAND GetTaskval;
					GetTaskval.ProtocolType = c2s_gettaskval;
					GetTaskval.m_TaskId     = 192;
					GetTaskval.m_pDwid      = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_dwID;	
					if (g_pClient)
					g_pClient->SendPackToServer((BYTE*)&GetTaskval, sizeof(PLAYER_GET_TASKVAL_COMMAND));

					nRet = Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(192);    //µÃµ½»ý·Ö
			}
			break; 
	    }
	    break;
	case GDI_FIGHT_SKILL_POINT:
		nRet = Player[CLIENT_PLAYER_INDEX].m_nSkillPoint;
		break;
	case GDI_FIGHT_SKILLS:
		if (uParam)
		{
			KUiSkillData* pSkills = (KUiSkillData*)uParam;
			nRet = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetSkillSortList(pSkills);
		}
		break;
	case GDI_PLAYER_IS_MALE:
		{
			int nIndex = 0;
			if (nParam == 0)
				nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
			else
				nIndex = NpcSet.SearchID(nParam);

			if (nIndex)
				nRet = (Npc[nIndex].m_NpcSettingIdx == PLAYER_MALE_NPCTEMPLATEID);
			else
				nRet = 1;	//³ö´íÊ±ÊÇÄÐÐÔ
		}
		 break;
		 //Ö÷½ÇµÄÁ¢¼´Ê¹ÓÃÎïÆ·ÓëÎä¹¦
		 //uParam = (KUiPlayerImmedItemSkill*)pInfo
	case GDI_PLAYER_IMMED_ITEMSKILL:
		if (uParam)
		{
			KUiPlayerImmedItemSkill* pInfo = (KUiPlayerImmedItemSkill*)uParam;
			memset(pInfo,0,sizeof(KUiPlayerImmedItemSkill));
			pInfo->IMmediaSkill[0].uGenre	= CGOG_SKILL_SHORTCUT;
			pInfo->IMmediaSkill[0].uId		= Player[CLIENT_PLAYER_INDEX].GetLeftSkill(); //×ó¼ü¼¼ÄÜ
			pInfo->IMmediaSkill[1].uGenre	= CGOG_SKILL_SHORTCUT;
			pInfo->IMmediaSkill[1].uId		= Player[CLIENT_PLAYER_INDEX].GetRightSkill();//ÓÒ¼ü¼¼ÄÜ

			for (int i = 0; i < MAX_IMMEDIACY_ITEM; ++i)
			{//¿ì½ÝÀ¸ÎïÆ·
				pInfo->ImmediaItem[i].uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_Room[room_immediacy].FindItem(i, 0);
				if (pInfo->ImmediaItem[i].uId > 0)
				{
					pInfo->ImmediaItem[i].uGenre = CGOG_ITEM;
				}
				else
				{
					pInfo->ImmediaItem[i].uGenre = CGOG_NOTHING;
				}
			}
		}
		break;
	default:
		break;
	}
	return nRet;
}


//Ëø¶¨Ä³ÈË²¢Ê¹ÓÃ¼¼ÄÜ
int KCoreShell::LockSomeoneUseSkill(int nTargetIndex, int nSkillID)  //Ëø¶¨Ä³ÈËÊ¹ÓÃ¼¼ÄÜ
{
	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return 0;

	int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

	if (nTargetIndex == nIndex)  //µÈÓÚ×Ô¼º ¾Í·µ»Ø
		return 0;

	if (Npc[nIndex].IsCanInput())
	{
		int nIdx = 0;
		nIdx = Npc[nIndex].m_SkillList.FindSame(nSkillID);
		Npc[nIndex].SetActiveSkill(nIdx);
	}
	else
	{
		return 0;
	}

	int nRelation = NpcSet.GetRelation(nIndex, nTargetIndex);
	if (nRelation == relation_enemy)
	{
		Npc[nIndex].m_nPeopleIdx = nTargetIndex;
		return 1;
	}

	return 0;
}

//target
int KCoreShell::LockSomeoneAction(int nTargetIndex)
{
	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return 0;

//	Player[CLIENT_PLAYER_INDEX].m_AutoplayId;
	int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
    CCLOG("KCoreShell 2374: nIndex: %d-MAX_NPC: %d-CLIENT_PLAYER_INDEX: %d", nIndex, MAX_NPC, CLIENT_PLAYER_INDEX);
	if (nTargetIndex == nIndex)
		return 0; 
 
	if (nTargetIndex <= 0 || nTargetIndex >= MAX_NPC)	//È¡ÏûLock
	{
		Npc[nIndex].m_nPeopleIdx = 0;
		return 1;
	}

	int nRelation = NpcSet.GetRelation(nIndex, nTargetIndex);
	//if (nRelation != relation_enemy)
	//{
	//	Npc[nIndex].m_nPeopleIdx = nTargetIndex;
	//	return 1;
	//}
//    for (int i = 0; i < MAX_NPC; ++i) {
//            CCLOG("Npc[%d].m_BaiTan: %d", i, Npc[i].m_BaiTan);//Npc[nIndex].m_nPeopleIdx
//        CCLOG("Npc[%d].m_nPeopleIdx: %d", i, Npc[i].m_nPeopleIdx);
//    }

//    CCLOG("KCoreShell nRelation 2390 : %d", nRelation);
//    CCLOG("KCoreShell relation_enemy 2390 : %d", relation_enemy);
//    CCLOG("KCoreShell relation_dialog 2390 : %d", relation_dialog);
    
	if (nRelation == relation_enemy && Npc[nTargetIndex].m_BaiTan==0)
	{//µÐÈË
        CCLOG("KCoreShell Npc[nTargetIndex].m_BaiTan 2390 : %d", Npc[nTargetIndex].m_BaiTan);
		KUiPlayerImmedItemSkill immedItemSkillInfo; //»ñÈ¡¿ì½ÝµÄ¼¼ÄÜ
		memset(&immedItemSkillInfo, 0, sizeof(KUiPlayerImmedItemSkill));
		GetGameData(GDI_PLAYER_IMMED_ITEMSKILL, (long)&immedItemSkillInfo, 0);	
		if (!LockSomeoneUseSkill(nTargetIndex, immedItemSkillInfo.IMmediaSkill[0].uId))	//Ëø¶¨Ê§°Ü
		{
			Npc[nIndex].m_nPeopleIdx = 0;
			return 1;
		}
	}
	else if (nRelation == relation_dialog)
	{//¶Ô»°NPC
        CCLOG("KCoreShell relation_dialog : %d", relation_dialog);
		Npc[nIndex].m_nPeopleIdx = nTargetIndex;
		return 1;
	}
	else //( Npc[nTargetIndex].m_Kind==kind_player && Npc[nTargetIndex].m_BaiTan==1)
	{//ÊÇÍæ¼Ò ²¢ ÊÇ°ÚÌ¯µÄ
        //CCLOG("KCoreShell nTargetIndex 2419: %d", nTargetIndex);
        //CCLOG("KCoreShell Npc[nIndex].m_nPeopleIdx 2419: %d", Npc[nIndex].m_nPeopleIdx);
        if(nTargetIndex >= 0 && nIndex < MAX_NPC)
        {
            CCLOG("KCoreShell 2425 nIndex: %d-nTargetIndex: %d-MAX_NPC: %d", nIndex, nTargetIndex, MAX_NPC);
            //Npc[nIndex].m_nPeopleIdx = nTargetIndex;
            Npc[nIndex].m_nPeopleIdx = nTargetIndex;
        }
        CCLOG("KCoreShell nTargetIndex 2426: %d", nTargetIndex);
	   return 1;
	}

	return 0;
}

//target
int KCoreShell::LockObjectAction(int nTargetIndex)
{
	if (Player[CLIENT_PLAYER_INDEX].CheckTrading())
		return 0;
	
	int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

	if (nTargetIndex <= 0)	//È¡ÏûLock
		Npc[nIndex].m_nObjectIdx = 0;
	else
		Npc[nIndex].m_nObjectIdx = nTargetIndex;

	return 1;
}


//×Ô¼ºÍ·¶¥ÁÄÌìÐÅÏ¢ÏÔÊ¾
int KCoreShell::ChatSpecialPlayer(void* pPlayer, const char* pMsgBuff, unsigned short nMsgLength) //×Ô¼ºÍ·¶¥ÁÄÌì
{
	KUiPlayerItem* p = (KUiPlayerItem*)pPlayer;
	if (p)
	{
		if (p->nIndex >= 0 && p->nIndex < MAX_NPC)
		{
			int nTalker = p->nIndex;
			if (Npc[nTalker].m_Kind == kind_player &&
				Npc[nTalker].m_dwID == p->uId)
			{
				Npc[nTalker].SetChatInfo(p->Name, pMsgBuff, nMsgLength); //ÉèÖÃ
				return true;
			}
		}
	}

	return false;
}

int KCoreShell::FindSpecialNPC(char* Name, void* pReturn, int& nKind)
{
	if (!Name)
		return false;
	//for (int nT = 0; nT <MAX_NPC; nT++)
	//{
	//	if	(strcmp(Npc[nT].Name, Name) == 0)  //¶Ô±ÈÃû×Ö ÊÇ·ñÏàÍ¬ 
	//	{
	//		if (pReturn)
	//		{
	//			KUiPlayerItem* p = (KUiPlayerItem*)pReturn;
	//			/*strncpy(p->Name, Npc[nT].Name, 32);*/
	//			t_sprintf(p->Name, "%s", Npc[nT].Name);
	//			p->nIndex = Npc[nT].m_Index;
	//			p->uId    = Npc[nT].m_dwID;
	//			p->nData  = Npc[nT].GetMenuState();
	//		}
	//		nKind = Npc[nT].m_Kind;
	//		return true;
	//	}
	//}
	if  (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_RegionIndex<0) return false;

	int	 nNpcIdx;
	nNpcIdx = NpcSet.SearchName(Name);
	//nNpcIdx = SubWorld[0].m_Region[Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_RegionIndex].SearchNpc(Name);
	if (nNpcIdx <= 0 || nNpcIdx>=MAX_NPC)
		return false;

	if (pReturn)
	{
		KUiPlayerItem* p = (KUiPlayerItem*)pReturn;
		/*strncpy(p->Name, Npc[nT].Name, 32);*/
		t_sprintf(p->Name, "%s", Npc[nNpcIdx].Name);
		p->nIndex = Npc[nNpcIdx].m_Index;
		p->uId    = Npc[nNpcIdx].m_dwID;
		p->nData  = Npc[nNpcIdx].GetMenuState();
	}
	nKind = Npc[nNpcIdx].m_Kind;
	return true;
}

int KCoreShell::FindSelectObject(int x, int y, bool bSelect, int& nObjectIdx, int& nKind)
{
	Player[CLIENT_PLAYER_INDEX].FindSelectObject(x, y);
	int nT = Player[CLIENT_PLAYER_INDEX].GetTargetObj();

	if (!bSelect)
		Player[CLIENT_PLAYER_INDEX].SetTargetObj(0);

	if (nT > 0)
	{
		nObjectIdx = nT;
		nKind = Object_[nT].m_nKind;
		return true;
	}
	return false;
}
int KCoreShell::FindSelectNPC(int x, int y, int nRelation, bool bSelect, void* pReturn, int& nKind)
{
	Player[CLIENT_PLAYER_INDEX].FindSelectNpc(x, y, nRelation);

	int nT = Player[CLIENT_PLAYER_INDEX].GetTargetNpc();

	if (!bSelect)
		Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);

	if (nT > 0)
	{
		if (pReturn)
		{
			KUiPlayerItem* p = (KUiPlayerItem*)pReturn;
			strncpy(p->Name, Npc[nT].Name, 32);
			p->nIndex = Npc[nT].m_Index;
			p->uId = Npc[nT].m_dwID;
			p->nData = Npc[nT].GetMenuState();
		}
		nKind = Npc[nT].m_Kind;
		return true;
	}
	return false;
}

int KCoreShell::GetDataNpcShop(int nSaleId, unsigned long uParam, int nParam)
{
	int nRet = 0;
	int	nBuyIdx = nSaleId;//Player[CLIENT_PLAYER_INDEX].m_BuyInfo.m_nShopIdx[nSaleId];
	if (nBuyIdx == -1)
		return 0;
	if (nBuyIdx >= BuySell.GetHeight())
		return 0;
	Player[CLIENT_PLAYER_INDEX].m_BuyInfo.m_nBuyIdx = nSaleId;
	int nIndex = 0;
	int nCount = 0;
	if (uParam)
	{
		int nPage = 0;
		KUiObjAtContRegion* pInfo = (KUiObjAtContRegion *)uParam;
		if (!BuySell.m_pShopRoom)
			return 0;
		BuySell.m_pShopRoom->Clear();
		for (int i = 0; i < BuySell.GetWidth(); i++)
		{
			nIndex = BuySell.GetItemIndex(nBuyIdx, i);
			KItem* pItem = BuySell.GetItemidx(nIndex);

			if (nIndex >= 0 && pItem)
			{
				pInfo->Obj.uGenre = CGOG_NPCSELLITEM;
				pInfo->Obj.uId = i;
				POINT	Pos;
				if (BuySell.m_pShopRoom->FindRoom(pItem->GetWidth(), pItem->GetHeight(), &Pos))
				{
					BuySell.m_pShopRoom->PlaceItem(Pos.x, Pos.y, nIndex + 1, pItem->GetWidth(), pItem->GetHeight());
				}
				else
				{
					nPage++;  //Ò³Êý ¼Ó1 
					BuySell.m_pShopRoom->Clear();
					BuySell.m_pShopRoom->FindRoom(pItem->GetWidth(), pItem->GetHeight(), &Pos);

					if (strstr(pItem->GetItmeInfo(),".lua"))
					{//Èç¹ûÊÇ½Å±¾ ÔòÒªÇó·þÎñÆ÷Í¬²½¹ýÀ´

						ItemXinXi SynItem;
						ZeroStruct(SynItem);
						//SynItem.nIdx  = nIndex; //Ë÷Òý
						SynItem.nX = nBuyIdx;
						SynItem.nY = i;
						SynItem.nIsRongqi = 1;
						SendClientAddItem(&SynItem);

					}

					BuySell.m_pShopRoom->PlaceItem(Pos.x, Pos.y, nIndex + 1, pItem->GetWidth(), pItem->GetHeight());
				}

				pInfo->Region.h = Pos.x;
				pInfo->Region.v = Pos.y;
				pInfo->Region.Width  = pItem->GetWidth();
				pInfo->Region.Height = pItem->GetHeight();
				pInfo->nContainer = nPage;
				nCount++;
				pInfo++;
			}
		}			
		nRet = nPage;
	}
	else
	{
		for (int i = 0; i < BuySell.GetWidth(); i++)
		{
			nIndex = BuySell.GetItemIndex(nBuyIdx, i);
			KItem* pItem = BuySell.GetItemidx(nIndex);

			if (nIndex >= 0 && pItem)
			{
				nCount++;
			}
		}
		nRet = nCount;
	}
	return nRet;
}
//--------------------------------------------------------------------------
//	¹¦ÄÜ£º·¢³öÓÎÏ·ÊÀ½çÊý¾Ý¸Ä±äµÄÍ¨Öªº¯Êý
//	·µ»Ø£ºÈçÎ´±»×¢²áÍ¨Öªº¯Êý£¬ÔòÖ±½Ó·µ»Ø0£¬·ñÔò·µ»ØÍ¨Öªº¯ÊýÖ´ÐÐ½á¹û¡£
//--------------------------------------------------------------------------
void CoreDataChanged(unsigned int uDataId, unsigned long uParam, long nParam,int inVal)
{
	if (l_pDataChangedNotifyFunc)
		l_pDataChangedNotifyFunc->CoreDataChanged(uDataId, uParam, nParam,inVal);
}
//--------------------------------------------------------------------------
//	¹¦ÄÜ£º¿Í»§¶Ë½ÓÊÜ´¦Àí·þÎñÆ÷·ÖÅÉµÄÍøÂçÏûÏ¢
//--------------------------------------------------------------------------
void KCoreShell::NetMsgCallbackFunc(void* pMsgData)
{
	g_ProtocolProcess.ProcessNetMsg((BYTE *)pMsgData);
}

int KCoreShell::GetProtocolSize(BYTE byProtocol)
{
	if (byProtocol <= s2c_clientbegin || byProtocol >= s2c_end)
		return -1;
	return g_nProtocolSize[byProtocol - s2c_clientbegin - 1];  
}

//int KCoreShell::StartUp()
//{//¿ªÆôÒ»¸öÏß³ÌÑ­»·ÓÎÏ·ÊÀ½ç
//	Start();
//	return 1;
//}

//int KCoreShell::ClearUp()
//{
//#ifdef WIN32
//		Terminate();
//#else
//	    Terminate(1);
//#endif
//		return true;
//}

//void KCoreShell::Run()
//{
///*	int nLoopCount = 0;
//
//	while(true)
//	{   
//	   //g_NetConnectAgent.Breathe(); //Ñ­»·´¦Àí·þÎñÆ÷ËÍÀ´µÄÐ­Òéº¯Êý
//	   if  (nLoopCount>2000000)
//	   {//ÖØÆð ¼ÆÊ±Æ÷
//		   nLoopCount = 0 ;
//		   timerStart.Passed(1);
//	   }
//	   if (nLoopCount*1000 <= timerStart.GetElapse()*18)
//	   {
//		   Breathe();
//		//if (UiHeartBeat())  //½ÓÈëÎÞÏÞÑ­»·
//		//{
//			++nLoopCount;                           //Ã¿ÃëÔö¼Ó 18Ö¡
//		//}
//	   }
//	   if (nLoopCount*1000 >=timerStart.GetElapse()*18)
//	   {
//#ifdef WIN32
//		 Sleep(1);                 //Ì«¿ì¾ÍÔÝÍ£Ò»Ãë
//#endif
//	   }
//	   else if ((nLoopCount >> 3))   //Ã¿°ëÖ¡¾ÍÍ£
//	   {//·ñÔòÍ£Ö¹»æ»­ÓÎÏ·ÊÀ½ç£¬¾Í¿¨×¡
//#ifdef WIN32
//		   Sleep(1);               //Ì«¿ì¾ÍÔÝÍ£Ò»Ãë
//#endif
//	   }
//	}
//*/
//	return;
//}

int  KCoreShell::Breathe()
{
	//g_SubWorldSet.MessageLoop();
	g_SubWorldSet.MainLoop();    //µØÍ¼Ñ­»·
	g_ScenePlace.Breathe();      //¿Í»§¶Ë³¡¾°Ñ­»·
	return true;
}

unsigned long  KCoreShell::GetSubGameTime()
{
	return g_SubWorldSet.GetGameTime();
}


int	KCoreShell::OperationRequest(unsigned long uOper, unsigned long uParam, int nParam,int nIsMianBan,char* strVal)
{
    //CCLOG("KCoreShell OperationRequest 2708 uOper: %d-uParam:%d-nParam:%d-nIsMianBan:%d-strVal:%s", uOper, uParam, nParam, nIsMianBan, strVal);
    //Kiem tra tat ca cac ham goi tu day de tim ra buon ban
	int nRet = 1;
    
	switch(uOper)
	{
	case GOI_GENGXIN_CURDATA:
	{//¸üÐÂ¾­Âö
        CCLOG("GOI_GENGXIN_CURDATA uOper: %d", uOper);
		SendClientUpData();
	}
	break;
	case GOI_JINMAI_ECX:// ¾­Âö
            CCLOG("GOI_JINMAI_ECX uOper: %d", uOper);
		SendClientCmdJinMai(uParam, nParam);  //·¢ËÍÃüÁîÖ´ÐÐ½Å±¾
		break;
	case GOI_COMPITEM_COM: //ÌáÁ¶
		if (uParam)
		{
            CCLOG("GOI_COMPITEM_COM uOper: %d", uOper);
			//KUiObjAtContRegion* pInfo = (KUiObjAtContRegion*) uParam;
			switch(nParam)
			{
			case 1://ÌáÁ¶Ðþ¾§¿óÊ¯
				//				SendClientCmdComp(uParam,nParam,1);
				SendClientCmdComp((ItemCounmd *)uParam,nParam,1);
				break;
			case 2://Éý¼¶Ðþ¾§¿óÊ¯
				//				SendClientCmdComp(uParam,nParam,2);
				SendClientCmdComp((ItemCounmd *)uParam,nParam,2);
				break;
			case 3://Éý¼¶ÊôÐÔ¿óÊ¯
				//				SendClientCmdComp(uParam,nParam,3);
				SendClientCmdComp((ItemCounmd *)uParam,nParam,3);
				break;
			}
		}
		break;
	case GOI_COMPITEM_DISTILL://ÌáÈ¡
		if (uParam)
		{
            CCLOG("GOI_COMPITEM_DISTILL uOper: %d", uOper);
			SendClientCmdComp((ItemCounmd *)uParam,nParam,4);
		}
		break;
	case GOI_COMPITEM_FORGE://´òÔì
		if (uParam)
		{
            CCLOG("GOI_COMPITEM_FORGE uOper: %d", uOper);
			SendClientCmdComp((ItemCounmd *)uParam,nParam,5);
		}
		break;
	case GOI_COMPITEM_ENCHASE: //ÏâÇ¶
		if (uParam)
		{
            CCLOG("GOI_COMPITEM_ENCHASE uOper: %d", uOper);
			SendClientCmdComp((ItemCounmd *)uParam,nParam,6);
		}
		break;
	case GOI_COMPITEM_ALTAL:  // Í¼Æ×
		if (uParam)
		{
            CCLOG("GOI_COMPITEM_ALTAL uOper: %d", uOper);
			SendClientCmdComp((ItemCounmd *)uParam,nParam,7,nIsMianBan);
		}
		break;
	case GOI_ITEM_FENJIE:
		{
            CCLOG("GOI_ITEM_FENJIE uOper: %d", uOper);
			if (uParam && nParam==-1)
			{//·Ö½â
				KUiObjAtContRegion* pObject1 = (KUiObjAtContRegion*)uParam;
				if (CGOG_ITEM != pObject1->Obj.uGenre)
					break;
				//·ÅÏÂÈ¥µÄ¶«Î÷²»Îª¿Õ£¬ËùÒÔÊÇÂô¶«Î÷
				int nIdx = pObject1->Obj.uId;	//Player[CLIENT_PLAYER_INDEX].m_ItemList.Hand();
				if (nIdx > 0 && nIdx < MAX_ITEM)
				{
					if (Item[nIdx].GetGenre() == item_equip && Item[nIdx].GetLevel() >=3 && Item[nIdx].IsBlue())
					{//Ö´ÐÐ½Å±¾

						//SendDuanZhaoDoScipt(&nscript);
						KUiPlyerDoscript nscript;
						memset(&nscript, 0, sizeof(nscript));
						nscript.inKind        = nParam;
						nscript.inCurTime  = Item[nIdx].GetID();
						nscript.inCurTimeb=0;
						nscript.inCurTimec=0;
						nscript.inCurTimed=0;
						SendClientDoScipt(&nscript);

					}
					else
					{
						KSystemMessage	sMsg;
						t_sprintf(sMsg.szMessage,"%s","<c=yellow>Chi co trang bi xanh tren cap 3 moi co the phan giai!<c>");//MSG_TRADE_TASK_ITEM
						sMsg.eType = SMT_NORMAL;
						sMsg.byConfirmType = SMCT_NONE;
						sMsg.byPriority = 0;
						sMsg.byParamSize = 0;
						sMsg.nMsgLen=TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
						CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
						return 0;
					}
				}
			}
			else if (uParam && nParam == -2)
			{//¶ÍÔìÀ¶×°
				KUiPlyerDuanZao* pObject1 = (KUiPlyerDuanZao*)uParam;
				ItemPos Pos;
				if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchPosition(3,4,&Pos))
				{//²éÕÒÎ»ÖÃ
					nRet = 0;
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Đang tháo phải đảm bảo có 12 ô trống trong tay nải.");
					break;
				}
				KTabFile nCduanzhao;
				if (!nCduanzhao.Load("\\Settings\\duanzhao.txt"))
				{
					nRet = 0;
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Bản update không tương thích vui lòng cập nhật bản mới nhất.");
					break;
				}

				if (pObject1==NULL)
				{
					nRet = 0;
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("pObject1 Dữ liệu có lỗi, vui lòng liên hệ với admin.");
					nCduanzhao.Clear();
					break;
				}

				int nCaiLiapCount[2];
				nCaiLiapCount[0] = 0;
				nCaiLiapCount[1] = 0;

				nCduanzhao.GetInt2(pObject1->inCurTimea+2,pObject1->inCurTimec+4,nCaiLiapCount);
				nCduanzhao.Clear();

				if (Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentMoney() < nCaiLiapCount[1])
				{//ÒøÁ½¼ì²â
					nRet = 0;
					char nTempStr[128];
					t_sprintf(nTempStr,"%s%d","Tien bac khong du:",nCaiLiapCount[1]);
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(nTempStr);
					break;
				}

				int nCount=0;
				PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem(); 
				if (pItem && pItem->nPlace == pos_equiproom &&\
					Item[pItem->nIdx].GetGenre() == item_task &&\
					Item[pItem->nIdx].GetDetailType() == 425) 
				{ 
					nCount += Item[pItem->nIdx].GetStackNum();
				} 
				while(pItem) 
				{ 
					pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem(); 
					if (pItem && pItem->nPlace == pos_equiproom &&\
						Item[pItem->nIdx].GetGenre() == item_task &&\
						Item[pItem->nIdx].GetDetailType() == 425)
					{ 
						nCount += Item[pItem->nIdx].GetStackNum();
					} 
				} 

				if (nCount<nCaiLiapCount[0])
				{
					nRet = 0;
					char nTempStr[128];
					t_sprintf(nTempStr,"%s%d","Trang bi menh vuot khong du:",nCaiLiapCount[0]);
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(nTempStr);
					break;
				}

				KUiPlyerDoscript nscript;
				memset(&nscript, 0, sizeof(nscript));
				nscript.inKind     = nParam;
				nscript.inCurTime  = pObject1->inCurTimea;  //×°±¸ÀàÐÍ
				nscript.inCurTimeb = pObject1->inCurTimeb; //ÎåÐÐ
				nscript.inCurTimec = pObject1->inCurTimec; //µÈ¼¶
				nscript.inCurTimed = 0;
				SendClientDoScipt(&nscript);
				nRet = 1;
			}
		}
		break;
	case GOI_QUERY_RANK_INFORMATION:  //»ñÈ¡ÅÅÃûÊý¾Ý
        CCLOG("GOI_QUERY_RANK_INFORMATION uOper: %d", uOper);
		SendClientCmdQueryLadder(uParam);
		break;
	case GOI_MAP_SUNYI:
		{
            CCLOG("GOI_MAP_SUNYI uOper: %d", uOper);
			int nMapID,nX,nY;
			char nMapName[64]={0},nType[32]={0};
			if (nParam==0)
			{//BB
				g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapID,nX, nY,nType); //µÃµ½µ±Ç°³¡¾°µÄ¸ñ×Ó×ø±ê
				int nNpcID= NpcSet.SearchGSName(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name);
				if (nNpcID>0)
				{  
					SendClientCmdSunyi(nMapID,nX*32,nY*64,Npc[nNpcID].m_dwID);  //·¢ËÍË²ÒÆÃüÁî	
				} 
			}
			else if (nParam==1)
			{//µã»÷µØÍ¼Ë²ÒÆ¶¯ »ò Ö´ÐÐ½Å±¾
				if (uParam>0)
				   SendClientCmdSysShop(4,uParam);   //Ö´ÐÐ½Å±¾
			}
			else if (nParam==2)
			{//µã»÷µØÍ¼Ë²ÒÆ¶¯ »ò Ö´ÐÐ½Å±¾  »î¶¯´«ËÍ
				if (uParam>0)
					SendClientCmdSysShop(5,uParam);   //Ö´ÐÐ½Å±¾
			}
		}
		break;
	case GOI_ITEM_LIANJIE:// ·¢ËÍÁ´½ÓÐÅÏ¢
		{
            CCLOG("GOI_ITEM_LIANJIE uOper: %d", uOper);
			KUiItemLian* pInfo = (KUiItemLian*)uParam;  
			SendClientLianJie(pInfo->nPlayerName,pInfo->nItemDWID);  //·¢ËÍÁ´½ÓÐÅÏ¢
		}		
		break;
	case GOI_SYN_SHOPIDX:
        CCLOG("GOI_SYN_SHOPIDX uOper: %d", uOper);
		SendClientOpenMarket(nParam,uParam);
		break;
	case GOI_TRADE_DESIRE_ITEM:
		if (uParam)
		{
            CCLOG("GOI_TRADE_DESIRE_ITEM uOper: %d", uOper);
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*) uParam;
			if (pInfo->Obj.uGenre != CGOG_MONEY)
				break;
			Player[CLIENT_PLAYER_INDEX].TradeMoveMoney(pInfo->Obj.uId);
		}
		break;
	case GOI_TRADE_WILLING:
        CCLOG("GOI_TRADE_WILLING uOper: %d", uOper);
		if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMenuState() == PLAYER_MENU_STATE_TRADEOPEN)
		{
			Player[CLIENT_PLAYER_INDEX].TradeApplyClose();
		}
		else
		{
			Player[CLIENT_PLAYER_INDEX].TradeApplyOpen((char*)uParam, nParam);
		}
		break;
		//Ëø¶¨½»Ò×
		//nParam = (int)(book)bLock ÊÇ·ñËø¶¨
	case GOI_TRADE_LOCK:
            CCLOG("GOI_TRADE_LOCK uOper: %d", uOper);
		if (!Player[CLIENT_PLAYER_INDEX].CheckTrading())
			break;
		//if (Player[CLIENT_PLAYER_INDEX].m_cTrade.m_nTradeLock)
			Player[CLIENT_PLAYER_INDEX].TradeApplyLock(nParam);
		//else
			//Player[CLIENT_PLAYER_INDEX].TradeApplyLock(1);
		break;
		//½»Ò×
	case GOI_TRADE:
            CCLOG("GOI_TRADE uOper: %d", uOper);
		if ( !Player[CLIENT_PLAYER_INDEX].CheckTrading() )
			break;
		if (Player[CLIENT_PLAYER_INDEX].m_cTrade.m_nTradeLock != 1 || Player[CLIENT_PLAYER_INDEX].m_cTrade.m_nTradeDestLock != 1)
			break;
		if (Player[CLIENT_PLAYER_INDEX].m_cTrade.m_nTradeState == 0)
		{
			Player[CLIENT_PLAYER_INDEX].TradeDecision(1);		// ½»Ò×È·¶¨
            CCLOG(" GOI_TRADE 2965");
		}
		else
		{
			Player[CLIENT_PLAYER_INDEX].TradeDecision(2);		// ½»Ò×È·¶¨È¡Ïû
            CCLOG(" GOI_TRADE 2967");
		}
		break;
		//½»Ò×È¡Ïû
	case GOI_TRADE_CANCEL:
            CCLOG("GOI_TRADE_CANCEL uOper: %d", uOper);
		if ( !Player[CLIENT_PLAYER_INDEX].CheckTrading() )
			break;
		Player[CLIENT_PLAYER_INDEX].TradeDecision(0);		// ½»Ò×È¡Ïû
		break;
	case GOI_TRADE_INVITE_RESPONSE:
		{
            CCLOG("GOI_TRADE_INVITE_RESPONSE uOper: %d", uOper);
			KTrade::ReplyInvite(uParam,nParam);
		}
		break;
	case GOI_CHAT_FRIEND_ADD:
		{
			// Old reply add friend
			/*if (nParam)
				Player[CLIENT_PLAYER_INDEX].ChatAddFriend(uParam);
			else
				Player[CLIENT_PLAYER_INDEX].ChatRefuseFriend(uParam);*/
            CCLOG("GOI_CHAT_FRIEND_ADD uOper: %d", uOper);
			Player[CLIENT_PLAYER_INDEX].ChatRepFriendNew((char*)uParam, nParam);
		}
		break;
	case GOI_CHAT_FRIEND_DELETE:
	{
        CCLOG("GOI_CHAT_FRIEND_DELETE uOper: %d", uOper);
		Player[CLIENT_PLAYER_INDEX].ChatEraseFriendNew((char*)uParam);
	}
	break;
	case GOI_CHAT_FRIEND_INVITE:
	{
        CCLOG("GOI_CHAT_FRIEND_INVITE uOper: %d", uOper);
		Player[CLIENT_PLAYER_INDEX].ChatAddFriendNew((char*)uParam);
	}
	break;
	case GOI_CHAT_FRIEND_BLACKLIST:
	{
        CCLOG("GOI_CHAT_FRIEND_BLACKLIST uOper: %d", uOper);
		Player[CLIENT_PLAYER_INDEX].ChatAddBlackList((char*)uParam, (char*)nParam);
	}
	break;
	case GOI_CHAT_FRIEND_MOVE:
	{
        CCLOG("GOI_CHAT_FRIEND_MOVE uOper: %d", uOper);
	}
	break;
	case GOI_GIVE_ITEM_FAIL:
		{
            CCLOG("GOI_GIVE_ITEM_FAIL uOper: %d", uOper);
			PLAYER_GIVEUI* pcui = (PLAYER_GIVEUI*)uParam;
			long npid;
			npid=(long)(pcui->uId);
			SendClientCmdGive(npid,nParam,0,pcui->m_Callback,pcui->m_Error);
		}
		break;
	case GOI_GIVE_ITEM_NOBACK:  //´íÎóÌáÊ¾
		{
            CCLOG("GOI_GIVE_ITEM_NOBACK uOper: %d", uOper);
			PLAYER_GIVEUI* pcui = (PLAYER_GIVEUI*)uParam;
			long npid;
			npid=(long)(pcui->uId);

			SendClientCmdGive(npid,nParam,2,pcui->m_Callback,pcui->m_Error);
		}
		break;
	case GOI_GIVE_ITEM_BACK:
		{
            CCLOG("GOI_GIVE_ITEM_BACK uOper: %d", uOper);
			PLAYER_GIVEUI* pcui = (PLAYER_GIVEUI*)uParam;
			long npid;
			npid=(long)(pcui->uId);
			SendClientCmdGive(npid,nParam,1,pcui->m_Callback,pcui->m_Error);  //nParam Îª nItemNum²ÎÊý£¬1 Îªkind ²ÎÊý
		}
		break;
	case GOI_GIVE_ITEM_QIANG:  //Ç¿»¯
		{
            CCLOG("GOI_GIVE_ITEM_QIANG uOper: %d", uOper);
			PLAYER_GIVEUI* pcui = (PLAYER_GIVEUI*)uParam;
			long npid;
			npid=(long)(pcui->uId);
			SendClientCmdGive(npid,nParam,3,pcui->m_Callback,pcui->m_Error);  //nParam Îª nItemNum²ÎÊý£¬1 Îªkind ²ÎÊý
		}
		break;
	case GOI_LIXIAN: //ÀëÏß½Å±¾
            CCLOG("GOI_LIXIAN uOper: %d", uOper);
		SendClientCmdLiXian();
		break;
	case GOI_TRADE_PLAYER_BUY:  //Âò¶«Î÷-°ÚÌ¯  ---Ö±½Ó¹ºÂò Ã»ÓÐÌø³öÖ§¸¶´°¿Ú
		{
			KUiObjAtContRegion* pObject1 = (KUiObjAtContRegion*)uParam;
            CCLOG("GOI_TRADE_PLAYER_BUY uOper: %d", uOper);
			if (CGOG_PLAYERSELLITEM != pObject1->Obj.uGenre)
				break;			

			int nWidth, nHeight;
			ItemPos	Pos;
			///////////////////////////////////°ÚÌ¯Ë°ÊÕ/////////////////////////////////////////
			int nMapID,nX,nY,nShuiShou,nIsTong=0;
			char nMapName[64]={0},nType[32]={0},nMasterName[32]={0},str[128]={0};
			g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapID,nX, nY,nType); //µÃµ½³¡¾°µÄ¸ñ×Ó×ø±ê
			//			int nIdx = 0;
			//			KItem* pItem = NULL;
			t_sprintf(nMasterName, "%s", SubWorld[0].nWorldMapInfo[STR_MAP_MASTER].c_str());
			nIsTong=0;
			nShuiShou=0;//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_WarShuishou;
			///////////////////////////////////////////////////////////////////////////////
			nWidth  = Item[pObject1->Obj.uId].GetWidth();
			nHeight = Item[pObject1->Obj.uId].GetHeight();

			if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchPosition(nWidth, nHeight, &Pos))
			{
				nRet = 0;
				t_sprintf(str, "%s", translate(strCoreInfo[MSG_SHOP_NO_ROOM].c_str()).c_str());
				ccMessageBox_new(str);
				break;
			}
			if (Pos.nPlace != pos_equiproom)
			{
				nRet = 0;

				KSystemMessage	sMsg;			
				strcpy(sMsg.szMessage,strCoreInfo[MSG_SHOP_NO_ROOM].c_str());
				sMsg.eType = SMT_SYSTEM;
				sMsg.byConfirmType = SMCT_CLICK;
				sMsg.byPriority = 1;
				sMsg.byParamSize = 0;
				t_sprintf(sMsg.szMessage, "%s", translate(sMsg.szMessage).c_str());
				sMsg.nMsgLen=TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
				break;
			}

			BYTE nModelval=0;
			nModelval=Item[pObject1->Obj.uId].GetcModel();

			if ((nModelval==0 || nModelval==1) && Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentMoney() < Item[pObject1->Obj.uId].GetTradePrice())
			{//Ä¬ÈÏÊÇÒøÁ½£¿
				nRet = 0;
				KSystemMessage	sMsg;				
				t_sprintf(sMsg.szMessage,strCoreInfo[MSG_SHOP_NO_MONEY].c_str(),nShuiShou,"%%");
				sMsg.eType = SMT_SYSTEM;
				sMsg.byConfirmType = SMCT_CLICK;
				sMsg.byPriority = 1;
				sMsg.byParamSize = 0;
				t_sprintf(sMsg.szMessage, "%s", translate(sMsg.szMessage).c_str());
				sMsg.nMsgLen=TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
				break;

			}
			else if (nModelval==2 && Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentXu() < Item[pObject1->Obj.uId].GetTradePrice())
			{
				KSystemMessage	sMsg;				
				t_sprintf(sMsg.szMessage, "%s%d%s%s","Thue Bang(",nShuiShou,"%","), Ban khong du Xu de mua vat pham!");
				sMsg.eType = SMT_SYSTEM;
				sMsg.byConfirmType = SMCT_CLICK;
				sMsg.byPriority = 1;
				sMsg.byParamSize = 0;
				sMsg.nMsgLen=TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
				break;
			}

			nRet = 1;
			//g_cSellItem.FindIdx(pObject1->Obj.uId)
            CCLOG("PLAYER BUY ITEM: uId: %d- ID: %d", pObject1->Obj.uId, Item[pObject1->Obj.uId].GetID());
			SendClientCmdPlayerBuy(Item[pObject1->Obj.uId].GetID() ,nParam, pos_equiproom,Pos.nX,Pos.nY,nIsTong,nShuiShou,nMapID,nModelval);
            
            //AddObject(&pObject1);
            //them vat pham khi bam mua
            
		}
		break;
	case GDI_PLAYER_TRADE:
		{
            //CCLOG("GDI_PLAYER_TRADE VIEW Player shop 3153");
			char* sShopName = (char *)uParam;
            //CCLOG("3251 uOper: %d-uParam:%d-nParam:%d-nIsMianBan:%d-strVal:%s", uOper, uParam, nParam, nIsMianBan, strVal);
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse)
			{
                //CCLOG("GDI_PLAYER_TRADE VIEW m_bRideHorse");
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Vui lòng xuống ngựa để bày bán!");
				
				nRet = 0;
				break;
			}

			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode)
			{
                //CCLOG("GDI_PLAYER_TRADE VIEW m_FightMode");
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Trạng thái chiến đấu không thể bày bán!");
				nRet = 0;
				break;
			}

			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing != do_sit)
			{
                CCLOG("GDI_PLAYER_TRADE VIEW m_Doing != do_sit");
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_sit);
				SendClientCmdSit(TRUE);
			}

			if (nParam && Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan == 0)
            {
                CCLOG("GDI_PLAYER_TRADE VIEW m_BaiTan == 0 nParam: %d", nParam);
                SendClientCmdStartTrade(1, sShopName);      //¿ªÊ¼°ÚÌ¯ÉÌ³ÇÃû
//                char nSprName[128] = { 0 };
//                ZeroMemory(nSprName, sizeof(nSprName));
//
//                sprintf(nSprName, "Send StartTrade 3230 sShopName: %s", sShopName);
//                ccMessageBox_new(nSprName, "Thông báo");
            }
			else
			{
                CCLOG("GDI_PLAYER_TRADE VIEW else: %d", nParam);
				SendClientCmdStartTrade(0,"ÏµÍ³ÉÌ³Ç");       //¹Ø±Õ°ÚÌ¯
				nRet=0;
			}
		}
		break;
	case GDI_SET_TRADE_ITEM:
		{
            //CCLOG("dinh gia vat pham");
			KUiObjAtContRegion* pObject1 = (KUiObjAtContRegion*)uParam;
			//·ÅÏÂÈ¥µÄ¶«Î÷²»Îª¿Õ£¬ËùÒÔÊÇÂô¶«Î÷
			int nIdx = pObject1->Obj.uId;	//Player[CLIENT_PLAYER_INDEX].m_ItemList.Hand();
            CCLOG("pObject1 uId: %d-GetID: %d-uGenre: %d-uParam: %d", nIdx, Item[nIdx].GetID(), pObject1->Obj.uGenre, uParam);
            //uID 44 uGenre 5 getid 974
            //uID 41 uGenre 5 getid 971
			if (nIdx > 0 && nIdx < MAX_ITEM)
			{
                
				if (!Item[nIdx].GetIsBang() && Item[nIdx].GetUseMapIdx() <= 0)
				{
                    
					//Item[nIdx].SetPrice(nParam);                                 //ÉèÖÃ¿Í»§¶Ë°ÚÌ¯±ê¼Û¸ñ
					Item[nIdx].SetTradePrice(nParam);
					Item[nIdx].SetModel(nIsMianBan);
                    
					SendClientCmdSetPrice(Item[nIdx].GetID(), nParam, nIsMianBan); //ÉèÖÃ·þÎñÆ÷¶Ë°ÚÌ¯±ê¼Û
                    //CCLOG("SendClientCmdSetPrice 3254 Item[nIdx].GetID(): %d-%d-%d", Item[nIdx].GetID(), nParam, nIsMianBan);
                    
				}
				else
				{
                    CCLOG("dinh gia vat pham ClientShowMsg 3258");
					//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Dinh gia vat pham that bai!")	;
				}
			}
		}
		break;
	case GOI_VIEW_PLAYERSELLITEM_END:  //½áÊø°ÚÌ¯
            CCLOG("GOI_VIEW_PLAYERSELLITEM_END uOper: %d", uOper);
		if (nParam==0)
			g_cSellItem.DeleteAll();
		else
			g_cSellItem.DeleteLAll();
		break;
	case GOI_VIEW_PLAYERSELLITEM:  //¿´°ÚÌ¯ÎïÆ·Ãæ°å
		{
            //xem trang bi nhan vat buon ban
            CCLOG("GOI_VIEW_PLAYERSELLITEM uOper: %d-nParam: %d", uOper, nParam);
			if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
			{
				if (nParam<=0 || nParam>=MAX_NPC) break;
				unsigned int dwid = Npc[nParam].m_dwID;
                CCLOG("dwid: %d-_npcSelectIdx: %d", dwid, nParam);
                //send len server da bi loi
				g_cSellItem.ApplyViewItem(dwid);
                
                
			}
            else
            {
                ccMessageBox_new("Lỗi xem vật phẩm","Thông báo");
            }
		}
		break;
	case GOI_REVENGE_SOMEONE: //³ðÉ±Ä³ÈË£¿
		if (nParam)
		{
            CCLOG("GOI_REVENGE_SOMEONE uOper: %d", uOper);
			if (nParam<=0 || nParam>=MAX_NPC) break;

			unsigned int dwid = Npc[nParam].m_dwID;
			Player[CLIENT_PLAYER_INDEX].m_cPK.ApplyEnmityPK(dwid);
		}
		break;
	case GOI_VIEW_PLAYERITEM: //·¢ËÍÍæ¼Ò²é¿´×°±¸ÐÅÏ¢Ð­Òé
		{
            //XEM TRANG BI NHAN VAT nParam la id nhan vat
            CCLOG("GOI_VIEW_PLAYERITEM uOper: %d", uOper);
			g_cViewItem.ApplyViewEquip(nParam);
		}
		break;

	case GOI_AUTO_COMMAND:   //Íâ¹Ò
		{
            CCLOG("GOI_AUTO_COMMAND uOper: %d-uParam: %d", uOper, uParam);
			switch(uParam) 
			{ 
			case 0:{ //Ñª
				ItemPos    Pos; 
				PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem(); 

				if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && 
					(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_blood 
					|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both))) 
				{ 
					Pos.nPlace = pItem->nPlace; 
					Pos.nX = pItem->nX; 
					Pos.nY = pItem->nY; 
					Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos); 
					return 1; 
				} 
				while(pItem) 
				{ 
					pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem(); 
					if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && 
						(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_blood 
						|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both))) 
					{ 
						Pos.nPlace = pItem->nPlace; 
						Pos.nX = pItem->nX; 
						Pos.nY = pItem->nY; 
						Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx,Pos); 
						return 1; 
					} 
				} 
				   }break; 
			case 1:{//À¶
				ItemPos    Pos; 
				PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem(); 
				if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && 
					(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_mana 
					|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both))) 
				{ 
					Pos.nPlace = pItem->nPlace; 
					Pos.nX = pItem->nX; 
					Pos.nY = pItem->nY; 
					Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos); 
					return 1; 
				} 
				while(pItem) 
				{ 
					pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem(); 
					if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && 
						(Item[pItem->nIdx].GetGenre() == item_medicine && (Item[pItem->nIdx].GetDetailType() == medicine_mana 
						|| Item[pItem->nIdx].GetDetailType() >= medicine_allboth || Item[pItem->nIdx].GetDetailType() == medicine_both))) 
					{ 
						Pos.nPlace = pItem->nPlace; 
						Pos.nX = pItem->nX; 
						Pos.nY = pItem->nY; 
						Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos); 
						return 1; 
					} 
				}                
				   }break; 
			case 2:
				{//  Ê¹ÓÃ»Ø³Ç¾í£¿
					if (!nParam)
					{
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn =nParam;
						break;
					}

					if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode==0)
						break;	//·ÇÕ½¶·Ä£Ê½ÍË³ö
					ItemPos    Pos; 
					PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem(); 
					if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && 
						((Item[pItem->nIdx].GetGenre()==item_task && Item[pItem->nIdx].GetDetailType()==35) || Item[pItem->nIdx].GetGenre() == item_townportal))
					{ 
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn =nParam;
						Pos.nPlace = pItem->nPlace; 
						Pos.nX = pItem->nX; 
						Pos.nY = pItem->nY; 
						Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx,Pos); 
						return 1; 
					} 

					while(pItem) 
					{ 
						pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem(); 
						if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && 
							((Item[pItem->nIdx].GetGenre()==item_task && Item[pItem->nIdx].GetDetailType()==35) || Item[pItem->nIdx].GetGenre() == item_townportal))
						{ 
							Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn =nParam;
							Pos.nPlace = pItem->nPlace; 
							Pos.nX = pItem->nX; 
							Pos.nY = pItem->nY; 
							Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
							return 1; 
						} 
					} 
					Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn =FALSE;
				}
				break; 
			case 3:{  //×Ô¶¯¼ñÇ®
				//	Player[CLIENT_PLAYER_INDEX].m_cTask.SetSaveVal(166, 1);
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoMoney=nParam;
				   }break;
			case 4:{  //×Ô¶¯¼ñ×°±¸
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoEques=nParam;
				if (nIsMianBan>6)
					nIsMianBan=6;
				if (nIsMianBan<0)
					nIsMianBan=0;

				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nShuXingNum=nIsMianBan;

				   }break;
			case 5:{  //×Ô¶¯Ç®ºÍ×°±¸
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoMoneyAndEques=nParam;
				if (nIsMianBan>6)
					nIsMianBan=6;
				if (nIsMianBan<0)
					nIsMianBan=0;
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nShuXingNum=nIsMianBan;
				   }break;
			case 6:{  //×Ô¶¯Í¼Æ×
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoTuPu=nParam;
				   }break;
			case 7:{  //×Ô¶¯ÑºËÍ
				    Player[CLIENT_PLAYER_INDEX].m_Autoplay.nCurNum=nParam;
				    Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsHaveDo=nParam;
				    Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsJiaoBen=0;
				   }break;
			case 8:{  //Â¼ÖÆ½Å±¾
				char nFiledPath[128];
				t_sprintf(nFiledPath,"jx50ai/%u_Pos.txt",g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
				if  (nParam==TRUE)
				{
					//KTabFileCtrl nDel;
					//Çå¿ÕÎÄ¼þ
					Player[CLIENT_PLAYER_INDEX].nMapPos.CreatFile(nFiledPath);
					if (Player[CLIENT_PLAYER_INDEX].nMapPos.Load(nFiledPath))
					{
						Player[CLIENT_PLAYER_INDEX].nMapPos.isload = true;
						/*while(Player[CLIENT_PLAYER_INDEX].nMapPos.GetHeight()>0)
							Player[CLIENT_PLAYER_INDEX].nMapPos.Remove(Player[CLIENT_PLAYER_INDEX].nMapPos.GetHeight());//BUG
						Player[CLIENT_PLAYER_INDEX].nMapPos.Save(nFiledPath);*/
						//nDel.Clear();
					}
					//nDel.Clear();
				}
				//Í£Ö¹
				//if (Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsJiaoBen)
				{//Èç¹ûÊÇÒÑ¾­¼ÓÔØµÄ¾ÍÉ¾³ý
				Player[CLIENT_PLAYER_INDEX].nMapPos.Save(nFiledPath);
				Player[CLIENT_PLAYER_INDEX].nMapPos.Clear();
				Player[CLIENT_PLAYER_INDEX].nMapPos.isload = false;
				}
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsJiaoBen=nParam;

				   }break;
			case 9:{  //¹Ò»úÄ£Ê½
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoModel=nParam;
				   }break;
			case 10:{ //×Ô¶¯Ó¦´ð×é¶Ó
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nCteam.nIsHuiDa=nParam;
					}break;

			case 11:{ //ÎÒÊÇ¶Ó³¤
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nCteam.nIsDuiZhang=nParam;
					}break;
			case 12:{ //ÎÒÊÇ¶ÓÔ±
				Player[CLIENT_PLAYER_INDEX].m_Autoplay.nCteam.nIsDuiYuan=nParam;
					}break;
			case 14:
				{  //µÀ¾ßÊ°È¡
					Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoTool=nParam; //nAutoTool
				}
				break;
			case 17:
				{  //Éè¶¨Ê°È¡´ÎÊý
					Player[CLIENT_PLAYER_INDEX].m_Autoplay.nVal=nParam;
				}
				break;
			case 20:
				{  //ÅÜµ½Ö¸¶¨µØµãµÄÊ±¼ä
					Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoTime=nParam;
				}
				break;
			case 21:
				{  //¼¼ÄÜ
					if (nParam>0)
					{
						int nRows=Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(130);
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoSkill[nParam-1].nIsOpen=nIsMianBan;
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoSkill[nParam-1].nsFactionTaskVal=nRows;
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoSkill[nParam-1].nCostTime=5;
						if  (nRows>0)
						{
							char nKillKey[32];
							t_sprintf(nKillKey,"skill_%d",nParam-1);
							Player[CLIENT_PLAYER_INDEX].nGuaSkill.GetInteger(nRows+1,nKillKey,0,&Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoSkill[nParam-1].nsKillId);
						}					    
					}
				}
				break;
			case 26:
				{  //×Ô¶¯Ê¹ÓÃÎïÆ·
				//Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoModel=nParam;
				    Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsAutoUseItem=nParam;
					if (nParam)
					{
						ItemPos    Pos; 
						PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem(); 

				        int mItemInfo[3],mprg=0,nprg=0;
						while(pItem) 
						{ 
							ZeroMemory(mItemInfo,sizeof(mItemInfo));
							mItemInfo[0]=Item[pItem->nIdx].GetGenre();
							mItemInfo[1]=Item[pItem->nIdx].GetDetailType();
							mItemInfo[2]=Item[pItem->nIdx].GetParticular();
			                mprg=NpcSet.CheckForBit(mItemInfo,"IsUseStack",3);//ÊÇ·ñ¿ÉÒÔµþ¼ÓÊ¹ÓÃ
							nprg=0;	 
							if (pItem && mprg==1 && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && 
							(mItemInfo[0] == item_mine || mItemInfo[0] == item_task)) 
							{ 
								char nItemName[32],nTempItemName[64];
								for (int i=0;i<16;++i)
								{	
									Player[CLIENT_PLAYER_INDEX].nCheckName.GetString(i+1,1,"·âÉñÔÝÎÞ",nItemName,sizeof(nItemName));
									t_sprintf(nTempItemName, "%s", translate(Item[pItem->nIdx].GetName()).c_str());
									if (strstr(nTempItemName,nItemName))
									{//Ãû³ÆÏàÍ¬ ¾ÍÊ¹ÓÃ
										if ((mItemInfo[0] == item_task && (mItemInfo[1]==95 || mItemInfo[1]==96 || mItemInfo[1]==97)) || (mItemInfo[0] == item_mine && (mItemInfo[2]==72 || mItemInfo[2]==73||mItemInfo[2]==74)))
										{//Èç¹ûÊÇÌìÉ½ÓñÂ¶ µÈ¶«Î÷ ¾Í¼ì²â×´Ì¬
										  if ((mItemInfo[0] == item_task && mItemInfo[1]==95)  || (mItemInfo[0] == item_mine && mItemInfo[2]==72))
										  {//ÏÉ²ÝÂ¶
											   if(GetSkillLiveTime(440)<=0)
											   {
												   nprg=1;
												   break;
											   }
										  }
										  else if ((mItemInfo[0] == item_task && mItemInfo[1]==96)  || (mItemInfo[0] == item_mine && mItemInfo[2]==73))
										  {//ÌìÉ½

											  if(GetSkillLiveTime(441)<=0)
											  {
												  nprg=1;
												  break;
											   }

										  }
										  else if ((mItemInfo[0] == item_task && mItemInfo[1]==97)  || (mItemInfo[0] == item_mine && mItemInfo[2]==74))
										  {//°×¹û
											  
											  if(GetSkillLiveTime(442)<=0)
											  {
												  nprg=1;
												  break;
											  }	  
										  }
										}
										else
										{//ÆäËû¶«Î÷,Ö±½ÓÊ¹ÓÃÁË
											nprg=1;
										    break;
										}	
									}
								} 

							   if (nprg)
							   {//ÊÇ¿ÉÒÔÊ¹ÓÃµÄ
								 Pos.nPlace = pItem->nPlace; 
								 Pos.nX = pItem->nX; 
								 Pos.nY = pItem->nY; 
								 Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx,Pos);
							   }
								//return 1; 
							}
							
						  pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();	//ÏÂÒ»¸öÎïÆ·
						} 
					}
				}													
				break;
            case 27:
				{  //ÉèÖÃ×ó¼ü¼¼ÄÜ
					if (nParam>0)
					{
					   if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode==0)
						break;	//·ÇÕ½¶·Ä£Ê½ÍË³ö

					   /*if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Level<90)
					   {
						   Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("<color=yellow>ÖúÊÖ<color>:µÈ¼¶Ð¡ÓÚ90¼¶,ÆôÓÃÖØÁ¬×Ô¶¯¹Ò»úÊ§°Ü!");
						   break;	//·ÇÕ½¶·Ä£Ê½ÍË³ö
					   }*/
					   
					    //if (Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nIsOpen==1)
					    ///	 break;//ÒÑ¾­ÉèÖÃ¹ýÁË

						int nRows=Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(130);
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nsFactionTaskVal=nRows;
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nCostTime=5;
						Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nsRightKillId=0;
					   KIniFile nAutoConfig;
					   char nConfig[128]={0};
					   sprintf(nConfig,"jx50ai/autoset/%u_set.ini",g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
					   if  (!nAutoConfig.Load(nConfig))
					   { 
						  Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("File jx50ai/autoset/%u_set.ini cấu hình tên nhân vật không tồn  tại!");
						  break;
					   }	 
					    nAutoConfig.GetInteger("AAAA","LeftSkill_0",0,&Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nsLeftKillId);	
						nAutoConfig.Clear();

						if (Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nsLeftKillId<=0)
						{
							nRet=0;
							Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Vui lòng đặt kỹ năng nhấp chuột trái và nhấp vào thanh kỹ năng phím tắt!");
							break;
						}

						if (Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nsLeftKillId!=Player[CLIENT_PLAYER_INDEX].GetLeftSkill())//»ñÈ¡µ±Ç°µÄ×ó¼ü¼¼ÄÜ
						{//×ó¼ü¼¼ÄÜ²»ÏàÍ¬
							if  (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetLevel(Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nsLeftKillId)<=0)
								break;
							    Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nIsOpen=1;
								Player[CLIENT_PLAYER_INDEX].SetLeftSkill(Player[CLIENT_PLAYER_INDEX].m_Autoplay.nAutoLRskill.nsLeftKillId,TRUE);  //ÉèÖÃ×ó¼ü¼¼ÄÜÍ¬²½µ½·þÎñÆ÷
						}
						else
						 nRet=0;		
					}
                }
			break;
			case 28:
				{  //ÃëÉ±À¶ÂÌ¹Ö
					Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsNoBlue=nParam;
                }
				break;
			case 29:
				{  //¸úËæ¶Ó³¤
					Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsFollow=nParam;
					/*KUiPlayerTeam* pTeam ;
					memset(&pTeam, 0, sizeof(KUiPlayerTeam)); //	¹¦ÄÜ£º³õÊ¼»¯½á¹¹Êý¾Ý
					nRet = Player[CLIENT_PLAYER_INDEX].m_cTeam.GetInfo(pTeam); //»ñÈ¡¶ÓÎé¶Ó³¤µÄÐÅÏ¢
					*/
					if (nParam && Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag && Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFigure ==TEAM_MEMBER)
					{//ÒÑ¾­Èë¶Ó ²¢ÇÒÊÇ¶ÓÔ±
						  if (g_Team[0].m_nCaptain>-1)
						  {
							  int nNpcIdx=NpcSet.SearchID((DWORD)g_Team[0].m_nCaptain);
							  if (nNpcIdx>0)
							  {//¶Ó³¤ÔÚÏßµÄ
								  if (Npc[nNpcIdx].m_bLockNpcDwID>0)
								  {
									   int nSkillMagic = 0;
									       nSkillMagic = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(Player[CLIENT_PLAYER_INDEX].GetLeftSkill());
									   Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SetActiveSkill(nSkillMagic); 
									   Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx   =  NpcSet.SearchID(Npc[nNpcIdx].m_bLockNpcDwID);
								  
								  }
								  else
								       Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx	= nNpcIdx;

								   if (Npc[nNpcIdx].m_Doing == do_sit)
								   {
									   if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse)
									   {
									      if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing != do_sit)
										  { 
									         Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_sit);
                                             SendClientCmdSit(TRUE);
										  }   
									   }
								   } 
							  }
						  }
					}
                }
				break;
			case 31:
				{  //Ñ°¹Ò·¶Î§
					Player[CLIENT_PLAYER_INDEX].m_Autoplay.nNpcDis=nParam;
				}
				break;
			default:
				break;
			}
		}
		break;
	case GOI_AUTOPALYOPEN:  
		{// ¹Ò»ú¿ªÊ¼
            CCLOG("GOI_AUTOPALYOPEN uOper: %d-uParam: %d", uOper, uParam);
		  NpcAI.setPickStateNone();
		  SendClientAutoPlay(uParam,nParam,nIsMianBan);  //·¢ËÍÃüÁîÖ´ÐÐ½Å±¾
		}
		break;
		//ÔöÇ¿Ò»Ð©ÊôÐÔµÄÖµ£¬Ò»´Î¼ÓÒ»µã
		//uParam = ±íÊ¾ÒªÔöÇ¿µÄÊÇÄÄ¸öÊôÐÔ£¬È¡ÖµÎªUI_PLAYER_ATTRIBUTEµÄÃ·¾ÙÖµÖ®Ò»
	case GOI_TONE_UP_ATTRIBUTE:
            CCLOG("GOI_TONE_UP_ATTRIBUTE uOper: %d", uOper);
		if (nParam>0 && nParam<=250)
		{
			switch (uParam)
			{ 
			case UIPA_STRENGTH:		//Á¦Á¿
				Player[CLIENT_PLAYER_INDEX].ApplyAddBaseAttribute(0, nParam);
				break;
			case UIPA_DEXTERITY:	//Ãô½Ý
				Player[CLIENT_PLAYER_INDEX].ApplyAddBaseAttribute(1, nParam);
				break;		
			case UIPA_VITALITY:		//»îÁ¦
				Player[CLIENT_PLAYER_INDEX].ApplyAddBaseAttribute(2, nParam);
				break;
			case UIPA_ENERGY:		//¾«Á¦
				Player[CLIENT_PLAYER_INDEX].ApplyAddBaseAttribute(3, nParam);
				break;		
			} 
		}
		else
		{
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Đặt số điểm được thêm mỗi lần (1-250)!");	   
		}
		break;
	case GOI_DATAU:// ÀÏÍ·ÈÎÎñ ³é½±
            CCLOG("GOI_DATAU uOper: %d", uOper);
		SendClientDaTau(uParam,-1);
		break;
	case GOI_PLAYER_SYSSHOP:    //Í¨ÓÃµ÷ÓÃ½Å±¾
		{
            CCLOG("1 uOper: %d", uOper);
			if (uParam)
			{//ÈÎÎñ×Ô¶¯Ñ°Â·ÓÃµÄ
				KUiTongYong *nTy = (KUiTongYong*)uParam;
				if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SubWorldIndex==g_SubWorldSet.SearchWorld(nTy->inParma))
				{//ÏàÍ¬µØÍ¼
					int nSrcMpsX,nSrcMpsY,nDmap,nDistance;
					Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nSrcMpsX,&nSrcMpsY,&nDmap);
					nDistance = SubWorld[0].GetDistance(nSrcMpsX,nSrcMpsY,nTy->inParmb*32,nTy->inParmc*32);
					
					if (!g_ScenePlace.IsInitFindPath)
						break;
					//if (nDistance>=2000)
					//{//ÏàÍ¬ÇøÓò ¾ÍÓÃÅÜµÄ	
					//	SendClientCmdSysShop(nTy->inKind,nTy->inParma,nTy->inParmb,nTy->inParmc,nTy->inParmd);
					//}
					//else
					//{//²»Í¬ÇøÓò¾Í·É               
					//	g_ScenePlace.FindPos(nTy->inParmb/8, nTy->inParmc/16, true);
					//}
					POINT rolePosIndex = { 0,0 };
					POINT destPosIndex = { -1,-1};

					rolePosIndex = g_ScenePlace.checkPos(nSrcMpsX, nSrcMpsY);
					destPosIndex = g_ScenePlace.checkPos(nTy->inParmb*32, nTy->inParmc*32);

					if (destPosIndex.x == -1 && destPosIndex.y == -1)
					{
						//MessageBox("not find dest pos", "pos");
						ccMessageBox_new("not find dest pos");
						break;
					}

					g_fp.reSet();
					vector<pair<int, int>>   path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));

					if (path.size()>1)              //Èç¹ûÕÒµ½ÁËÂ·¾¶
					{
						g_fp.setFaceBookState(true,true);// findPathState = true; //µãÏÂ  ¾ÍÖØÐÂÑ°Â·
						g_fp.setFaceBookStep(0);
						g_fp.setFaceBooktime(0);
					}
				}
				else
				{//²»Í¬µØÍ¼£¬Ö±½Ó·É .. khac ban do bay truoc tiep
					//inKind: 1,inParma: 78,inParmb: 1536,inParmc: 3248,inParmd: 0
					//SendClientCmdSysShop(nTy->inKind,nTy->inParma,nTy->inParmb,nTy->inParmc,nTy->inParmd);
					//CCLOG("inKind: %d,inParma: %d,inParmb: %d,inParmc: %d,inParmd: %d",nTy->inKind,nTy->inParma,nTy->inParmb,nTy->inParmc,nTy->inParmd);
					
					int IdMap = nTy->inParma;
					int nPosX = nTy->inParmb; 
					int nPosY = nTy->inParmc;
					char szIdMap[10];
					sprintf(szIdMap, "%d", IdMap);
					Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\FsNewTaskWindow.lua", "Player_NewWorldTask", nPosX, nPosY, szIdMap);
					//Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Script\\ui\\Player_NewWorldTask.lua", "MainNewWorld", nPosX, 0, "");
					//Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Script\\ui\\task\\fresh\\fresh_trace.lua","ShowReducedTaskInfo",10,0,"");
				}                
			} 
			else
			{
				if (nIsMianBan==0)
				{ //Å­Æø
					SendClientCmdSysShop(0,nParam);
					Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_CurrentNuQi=0;
				}
				else
				{//ÆäËûÀàÐÍ
					SendClientCmdSysShop(nIsMianBan,nParam);
				}
			}	
		}
		break;
		case GOI_MONEY_INOUT_STORE_BOX:
		{
            CCLOG("GOI_MONEY_INOUT_STORE_BOX uOper: %d", uOper);
			BOOL	bIn = (BOOL)uParam;
			int		nMoney  = nParam;
			int		nSrcRoom, nDesRoom;
			if (nMoney<0)
				break;
			int nCurMoney = 0;
			if (bIn)
			{//´æÇ®
				nSrcRoom = room_equipment;
				nDesRoom = room_repository;
				nCurMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_equipment);
			  if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_AutoplayId)
			  {//¹Ò»úÖÐ
				  Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Auto: Gửi tiền thành công!");
			  } 
			}
			else
			{//È¡Ç®
				nCurMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
				nDesRoom = room_equipment;
				nSrcRoom = room_repository;
			}

			if (nMoney>nCurMoney)
				nMoney = nCurMoney;

			Player[CLIENT_PLAYER_INDEX].m_ItemList.ExchangeMoney(nSrcRoom,nDesRoom,nMoney);
		}
		break;
	case GOI_JINDUTIAO_CALLBACK:
		{
            CCLOG("GOI_JINDUTIAO_CALLBACK uOper: %d", uOper);
			if (uParam)
			{
				nJinDuClient *nJd = (nJinDuClient*)uParam;
				SendClientJdCallBack(nJd);
			}
		}
		break;
		//Íæ¼ÒµãÍê¶Ô»°¿ò
	case GOI_INFORMATION_CONFIRM_NOTIFY:
		{
            CCLOG("GOI_INFORMATION_CONFIRM_NOTIFY uOper: %d", uOper);
			PLAYER_SELECTUI_COMMAND command;
			command.nSelectIndex = 0;//Ñ¡ÔñµÚÒ»Ìõ?
			Player[CLIENT_PLAYER_INDEX].OnSelectFromUI(&command, UI_TALKDIALOG);
			break;
		}
	case GOI_PLAYER_RENASCENCE:  //ÖØÉúÑ¡Ôñ
		{
            CCLOG("GOI_PLAYER_RENASCENCE uOper: %d", uOper);
			if (nParam>=0)
				SendClientCmdRevive(nParam);
		}
		break;
	case GOI_PK_SETTING: //PKÉèÖÃ
            CCLOG("GOI_PK_SETTING uOper: %d", uOper);
		Player[CLIENT_PLAYER_INDEX].m_cPK.ApplySetNormalPKState(nParam);
		break;
	case GOI_TONE_UP_SKILL:
		{
            CCLOG("GOI_TONE_UP_SKILL uOper: %d", uOper);
			Player[CLIENT_PLAYER_INDEX].ApplyAddSkillLevel((int)nParam, 1);
		}
		break;
	case GOI_TRADE_NPC_BUY:  //NPCÂò¶«Î÷ ÉÌ³Ç
		{
            CCLOG("GOI_TRADE_NPC_BUY 3779 CoreShell.cpp mua KTC");
            //ccMessageBox_new("3952","Thông báo");
			KUiObjAtContRegion* pObject1 = (KUiObjAtContRegion*)uParam;
			char strMsg[128]={0}; //add by tuanln
			if (CGOG_NPCSELLITEM != pObject1->Obj.uGenre)
			{//Èç¹û²»ÊÇNPCÉÌµê¾ÍÌø³ö
				break;
			}
			int nIdx = 0;
			KItem* pItem = NULL;
			nIdx      = BuySell.GetItemIndex(Player[CLIENT_PLAYER_INDEX].m_BuyInfo.m_nBuyIdx, pObject1->Obj.uId);
			pItem     = BuySell.GetItemidx(nIdx);

			if (pItem==NULL)
			{
				ccMessageBox_new("Vật phẩm không tồn tại","Thông báo");
				//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Thông BáoÎïÆ·Êý¾ÝÓÐÎó,ÇëÁªÏµGM´¦Àí!");
				break;
			}
			int nWidth, nHeight;
			ItemPos	Pos;
			nWidth = pItem->GetWidth();
			nHeight = pItem->GetHeight();

			if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchPosition(nWidth, nHeight, &Pos))
			{//²éÕÒÎ»ÖÃ
				nRet = 0;
				ccMessageBox_new("Hành trang không đủ chỗ trống","Thông báo");;
				break;
			}
			if (Pos.nPlace != pos_equiproom)
			{
				nRet = 0;
				ccMessageBox_new("Hành trang không đủ chỗ trống !pos_equiproom","Thông báo");;
				break;
			}
			int nPrice = pItem->GetPrice();
			//int nJB  = pItem->GetPriceXu();
			int  nSellModel = pItem->GetcModel();
			int nBei = 1;
			if (nParam>1)
			{
				if (!pItem->IsStack())
				{
                    t_sprintf(strMsg, translate(strCoreInfo["MSG_SHOP_NO_MONEY_COUNT"].c_str()).c_str());
                    ccMessageBox_new(strMsg, "Thông báo");
					break;	
				}
				nBei =nParam;					
			}
			
			//gioi han so luong mua vat pham
			if (nBei >= 100)
			{
				ccMessageBox_new("Chỉ có thể mua tối đa 100 vật phẩm!","Thông báo");
				break;	
			}
			//gioi han mua duoc pham
			//them tinh nang gioi han duoc pham.
			if (pItem->GetGenre() == 1)
			{
				int LitmitItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetLimitItemCountID(1);
				if (LitmitItem >= 50)
				{ 
					t_sprintf(strMsg, "Hanh trang co qua nhieu binh duoc pham: %d/50 khong the mua them!",LitmitItem); 
					ccMessageBox_new(strMsg,"Thông báo");
					break;
				}
			}

			if (nPrice >0)/// && Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentMoney() >= nJXB*nBei /*&& pObject1->eContainer==UOC_NPC_SHOP*/)
			{
                CCLOG("nSellModel :%d", nSellModel);//2
				if (nSellModel == moneyunit_money || nSellModel == moneyunit_moneya)
				{//ÒøÁ½²»×ã
                    CCLOG("moneyunit_money 3834 :%d", moneyunit_money);
                    CCLOG("moneyunit_moneya 3834 :%d", moneyunit_moneya);
					if  (Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentMoney() < nPrice*nBei)
					{
						t_sprintf(strMsg, translate(strCoreInfo["MSG_TONG_ERROR_NO_MONEY"].c_str()).c_str()); 
						ccMessageBox_new(strMsg,"Thông báo");
						break;
					}
				}
				else if (nSellModel == moneyunit_xu)
				{//½ð±Ò²»×ã //vh by tuanln
                    CCLOG("moneyunit_xu 3841 :%d", moneyunit_xu);
                    CCLOG("Player GetEquipmentXu() 3841 :%d", Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentXu());
                    CCLOG("nPrice*nBei 3841 :%d", nPrice*nBei);
					if  (Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentXu() < nPrice*nBei)
					{
						t_sprintf(strMsg, translate(strCoreInfo["MSG_SHOP_NO_MONEY"].c_str()).c_str()); //fix by tuanln khong mua duoc vat pham KTC
						ccMessageBox_new(strMsg,"Thông báo");
					}
                    else
                    {
                        int nMapID,nX,nY;
                        char nMapName[64]={0},nType[32]={0},nMasterName[32]={0};
                        CCLOG("CoreShell.cpp 3853");
                        g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapID,nX, nY,nType); //µÃµ½³¡¾°µÄ¸ñ×Ó×ø±ê
                        CCLOG("MUA KTC 2-2");
                        SendClientCmdBuy(pObject1->Obj.uId,pos_equiproom,Pos.nX, Pos.nY,0,0,nMapID,nParam);
                    }
                    CCLOG("moneyunit_xu break 3850");
					break;
				}
				else if (nSellModel == moneyunit_fuyuan)
				{//¸»Ô´²»×ã
                    CCLOG("moneyunit_fuyuan 3851 :%d", moneyunit_fuyuan);
					if  (Player[CLIENT_PLAYER_INDEX].m_cFuYuan.GetFuYuanValue() < nPrice*nBei)
					{
						t_sprintf(strMsg, translate(strCoreInfo["MSG_SHOP_NO_MONEY"].c_str()).c_str());
						ccMessageBox_new(strMsg,"Thông báo");
					}
					break;
				}
				else if (nSellModel == moneyunit_repute)
				{//ÉùÍû²»×ã
                    CCLOG("moneyunit_repute 3861 :%d", moneyunit_repute);
					if  (Player[CLIENT_PLAYER_INDEX].m_cRepute.GetReputeValue() < nPrice*nBei)
					{
						t_sprintf(strMsg, translate(strCoreInfo["MSG_SHOP_NO_MONEY"].c_str()).c_str());
						ccMessageBox_new(strMsg,"Thông báo");
					}
					break;
				}
				else if (nSellModel == moneyunit_expoint)
				{//µã¿¨²»×ã	Player[nPlayerIdx].GetExtPoint() //== 5 shop Vinh du
                    CCLOG("GetSaveVal(2051) :%d", Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(2051));
					if  (Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(2051) < nPrice*nBei)
					{
						t_sprintf(strMsg, translate(strCoreInfo["MSG_SHOP_NO_POINT_VD"].c_str()).c_str());
						ccMessageBox_new(strMsg,"Thông báo");
					}
					break;
				}
				else if (nSellModel == moneyunit_jifen)
				{//»ý·Ö
                    CCLOG("moneyunit_jifen 3882 :%d", moneyunit_jifen); //== 6 shop TK
                    CCLOG("GetSaveVal(192) :%d", Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(192));
					if  (Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(192) < nPrice*nBei)
					{
						t_sprintf(strMsg, translate(strCoreInfo["MSG_SHOP_NO_POINT_TK"].c_str()).c_str());
						ccMessageBox_new(strMsg,"Thông báo");
					}
                    else
                    {
                        int nMapID,nX,nY, pointTK;
                        char nMapName[64]={0},nType[32]={0},nMasterName[32]={0};
                        
                        g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapID,nX, nY,nType); //µÃµ½³¡¾°µÄ¸ñ×Ó×ø±ê
                        CCLOG("MUA TK: %d", pObject1->Obj.uId);
                        //0 den 22 la item TK
                        //pointTK = Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(192);
                        //pointTK -= (nPrice*nBei);
                        //CCLOG("pointTK: %d", pointTK);
                        //ccMessageBox_new("4037","Thông báo");
                        SendClientCmdBuy(pObject1->Obj.uId,pos_equiproom,Pos.nX, Pos.nY,1,1,nMapID,nParam);
                    }
					break;
				}
				int nMapID,nX,nY;
				char nMapName[64]={0},nType[32]={0},nMasterName[32]={0};
                CCLOG("CoreShell.cpp 3880");
				g_ScenePlace.GetSceneNameAndFocus(nMapName, nMapID,nX, nY,nType); //µÃµ½³¡¾°µÄ¸ñ×Ó×ø±ê
                CCLOG("MUA KTC 2");
                //ccMessageBox_new("4047","Thông báo");
				SendClientCmdBuy(pObject1->Obj.uId,pos_equiproom,Pos.nX, Pos.nY,0,0,nMapID,nParam); //·¢ËÍÂòÂôµÄÐÅÏ¢¸ø·þÎñÆ÷
				break;
			} //¼ì²âÉíÉÏµÄÒøÁ½
            CCLOG("MUA KTC 3902");
		}
        CCLOG("MUA KTC 3904");
		break;
	case GOI_STRINGBOX:// ×Ö·û´®ÊäÈë½çÃæ
		{
            CCLOG("GOI_STRINGBOX uOper: %d", uOper);
			PLAYER_STRINGUI* psui = (PLAYER_STRINGUI*)uParam;
			SendClientString(psui->m_Content,psui->m_SCallback,psui->m_SError,nParam);
		}
		break;
	case GOI_NEW_CHANGE_ITEM:
		{
            CCLOG("GOI_NEW_CHANGE_ITEM uOper: %d", uOper);
			if (!g_GameWorld) break;

			if (nParam<room_equipment || nParam>room_num)
				break;
			KUiObjAtContRegion *pObj=(KUiObjAtContRegion *)uParam;
			int nIndex=pObj->Obj.uId;
			if (nIndex)
			{
				ItemPos	sItemPos;
				if (nParam!=room_dazao && nParam!=room_cailiao && FALSE == Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemPosition(Item[nIndex].GetWidth(), Item[nIndex].GetHeight(),&sItemPos,nParam))
				{
					ccMessageBox_new("¿Õ¼ä²»×ã!","Thông Báo");
					break;
				}

				switch(nParam) //Ô´ÈÝÆ÷ÐÅÏ¢
				{
				case room_equipment:
				case room_repository:   // ÖüÎïÏä
				case room_exbox1:       // À©Õ¹Ïä1
				case room_exbox2:		// À©Õ¹Ïä2
				case room_exbox3:		// À©Õ¹Ïä3
				case room_equipmentex:	// Í¬°é°ü¸¤
				case room_trade:	    // ½»Ò×À¸
				case room_tradeback:	// ½»Ò×¹ý³ÌÖÐ×°±¸À¸µÄ±¸·Ý
				case room_trade1:		// ½»Ò×¹ý³ÌÖÐ¶Ô·½µÄ½»Ò×À¸
				case room_immediacy:	// ¿ì½ÝÎïÆ·
				case room_giveback:       
				case room_dazao:        // ´òÔì¿ò
					{
						Player[CLIENT_PLAYER_INDEX].m_ItemList.setLock(nIndex,pos_dazao);

						//Í¬²½µ½·þÎñÆ÷
						//Player[CLIENT_PLAYER_INDEX].ApplyLockItem(nIndex,pos_give);
						//ÉèÖÃ¿Í»§¶ËÎïÆ·²»ÄÜÊ¹ÓÃ
						KUiObjAtRegion pItem;
						pItem.Obj.uGenre = pObj->Obj.uGenre;
						pItem.Obj.uId    = pObj->Obj.uId;
						pItem.Region.h   = pObj->Region.h;
						pItem.Region.v   = pObj->Region.v;
						pItem.Region.Width   = pObj->Region.Width;
						pItem.Region.Height  = pObj->Region.Height;

						//¸øÓë½çÃæÔö¼ÓÍ¼±ê
						//Player[CLIENT_PLAYER_INDEX].m_ItemList.PlaceItem(sItemPos.nX,sItemPos.nY,pObj->Obj.uId,pObj->Region.Width,pObj->Region.Height,nParam);
						KUiObjAtRegion pdescItem;
						pdescItem.Obj.uGenre    = pObj->Obj.uGenre;
						pdescItem.Obj.uId       = pObj->Obj.uId;
						pdescItem.Region.h      = pObj->Region.h;
						pdescItem.Region.v      = pObj->Region.v;
						pdescItem.Region.Width  = pObj->Region.Width;
						pdescItem.Region.Height = pObj->Region.Height;

						g_GameWorld->upItemDataUi(&pItem,&pdescItem,pos_dazao);
					}
					break;
				case room_cailiao:      // ²ÄÁÏ¿ò
                     break;
                case room_give:         // ¸øÓè¿Õ¼ä
					{//¿ªÊ¼Í¬²½µ½·þÎñÆ÷,Ö±½ÓÔÚ¿Í»§¶ËÔö¼Ó Í¼±êÐÅÏ¢
						Player[CLIENT_PLAYER_INDEX].m_ItemList.setLock(nIndex,pos_give);

						//Í¬²½µ½·þÎñÆ÷
						Player[CLIENT_PLAYER_INDEX].ApplyLockItem(nIndex,pos_give);

						//ÉèÖÃ¿Í»§¶ËÎïÆ·²»ÄÜÊ¹ÓÃ
						KUiObjAtRegion pItem;
						pItem.Obj.uGenre = pObj->Obj.uGenre;
						pItem.Obj.uId    = pObj->Obj.uId;
						pItem.Region.h   = pObj->Region.h;
						pItem.Region.v   = pObj->Region.v;
						pItem.Region.Width   = pObj->Region.Width;
						pItem.Region.Height  = pObj->Region.Height;

						//¸øÓë½çÃæÔö¼ÓÍ¼±ê
						Player[CLIENT_PLAYER_INDEX].m_ItemList.PlaceItem(sItemPos.nX,sItemPos.nY,pObj->Obj.uId,pObj->Region.Width,pObj->Region.Height,nParam);
						KUiObjAtRegion pdescItem;
						pdescItem.Obj.uGenre    = pObj->Obj.uGenre;
						pdescItem.Obj.uId       = pObj->Obj.uId;
						pdescItem.Region.h      = sItemPos.nX;
						pdescItem.Region.v      = sItemPos.nY;
						pdescItem.Region.Width  = pObj->Region.Width;
						pdescItem.Region.Height = pObj->Region.Height;

						g_GameWorld->upItemDataUi(&pItem,&pdescItem,pos_give);
					}
				}
			}

		}
		break;
	case GOI_ADDITEM_CLIENT: //°ü¸¤Ôö¼ÓÎïÆ·
            CCLOG("GOI_ADDITEM_CLIENT uOper: %d-room_trade==nParam: %d", uOper, nParam);
		if (uParam)
		{	
			if (!g_GameWorld) break;

			if (nParam<room_equipment || nParam>room_num)
				break;

			KUiObjAtContRegion *pObj=(KUiObjAtContRegion *)uParam;
			int nIndex=pObj->Obj.uId;
			if (nIndex)
			{
				ItemPos	sItemPos;
				if (nParam==room_immediacy)
				{//Èç¹ûÄ¿±êÎª¿ì½ÝÀ¸
					if (g_GameWorld->CheckImmediacyBox(Item[nIndex].GetGenre(),Item[nIndex].GetDetailType(), Item[nIndex].GetParticular()))
					{
						ccMessageBox_new("¿ì½ÝÀ¸ÒÑ¾­´æÔÚ¸ÃÎïÆ·!", "Thông báo");
					    break;
					}

					if (!Item[nIndex].GetIsKuaiJie())
					{
						ccMessageBox_new("Vật phẩm không thể thêm vào phím tắt","Thông báo");
						break;
					}
					int nGenre = Item[nIndex].GetGenre();
					if  (nGenre==item_equip ||  nGenre ==item_materials || nGenre ==item_fusion)
					{
						ccMessageBox_new("Vật phẩm không thể thêm vào phím tắt!","Thông báo");
						break;
					}

					if  (nGenre<=item_equip && nGenre >=item_number)
					{
						ccMessageBox_new("Vật phẩm không thể thêm vào phím tắt!!","Thông báo");
						break;
					}
				}

				if (FALSE == Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemPosition(Item[nIndex].GetWidth(), Item[nIndex].GetHeight(),&sItemPos,nParam))
				{
					ccMessageBox_new("Không tìm thấy vị trí phù hợp!","Thông báo");
					break;
				}  
				switch(pObj->eContainer) //Ô´ÈÝÆ÷ÐÅÏ¢
				{
				case UOC_IMMEDIA_ITEM:		//¿ì½ÝÀ¸
					sItemPos.nPlace  = pos_immediacy;         //Ô´ÈÝÆ÷
					break;
				case UOC_STORE_BOX:		//´¢ÎïÏä
					sItemPos.nPlace  = pos_repositoryroom;    //Ô´ÈÝÆ÷
					break;
				case UOC_EX_BOX1:            //À©Õ¹Ïä1
					sItemPos.nPlace  = pos_exbox1room;    //Ô´ÈÝÆ÷
					break;
				case UOC_EX_BOX2:
					sItemPos.nPlace  = pos_exbox2room;    //Ô´ÈÝÆ÷
					break;
				case UOC_EX_BOX3:
					sItemPos.nPlace  = pos_exbox3room;    //Ô´ÈÝÆ÷
					break;
				case UOC_ITEM_EX:          //Í¬°é°ü¸¤
					sItemPos.nPlace  = pos_equiproomex;    //Ô´ÈÝÆ÷
					break;
				case UOC_ITEM_TAKE_WITH:
					sItemPos.nPlace  = pos_equiproom;      //Ô´ÈÝÆ÷
					break;
				case UOC_EQUIPTMENT:
					sItemPos.nPlace  = pos_equip;          //Ô´ÈÝÆ÷
					break;
				case UOC_ITEM_DAZAO://µ¥¶ÔÏóÈÝÆ÷
					sItemPos.nPlace  = pos_dazao;          //Ô´ÈÝÆ÷
					break;
				case UOC_ITEM_CAILIAO://¶à¶ÔÏóÈÝÆ÷
					sItemPos.nPlace  = pos_cailiao;        //Ô´ÈÝÆ÷
					break;
				case UOC_ITEM_GIVE:
					sItemPos.nPlace  = pos_give;           //Ô´ÈÝÆ÷
					break;
				case UOC_TO_BE_TRADE:
					sItemPos.nPlace  = pos_traderoom;      //Ô´ÈÝÆ÷
				default:
					break;
				}
				sItemPos.nX      = pObj->Region.h; //Ô´Î»ÖÃ
				sItemPos.nY      = pObj->Region.v; //Ô´Î»ÖÃ
				//nParam ÎªÄ¿±êÈÝÆ÷ÀàÐÍ£ò£ï£ï£íÀàÐÍ
				Player[CLIENT_PLAYER_INDEX].ApplyAutoMoveItem(nIndex,sItemPos,nParam);
			}
		}
		break;
	case GOI_TRADE_NPC_SELL:
		{
            CCLOG("GOI_TRADE_NPC_SELL uOper: %d", uOper);
			KUiObjAtContRegion* pObject1 = (KUiObjAtContRegion*)uParam;
			if (CGOG_ITEM != pObject1->Obj.uGenre)
				break;
			//·ÅÏÂÈ¥µÄ¶«Î÷²»Îª¿Õ£¬ËùÒÔÊÇÂô¶«Î÷
			int nIdx = pObject1->Obj.uId;	//Player[CLIENT_PLAYER_INDEX].m_ItemList.Hand();
			if (nIdx > 0 && nIdx < MAX_ITEM)
			{
				if (Item[nIdx].GetGenre() == item_task /*|| Item[nIdx].GetGenre() ==item_equip || Item[nIdx].GetGenre() ==item_mine*/)
				{
					if (Item[nIdx].GetIsSell() == 1)
					{//ÊÇ¿ÉÒÔÂòÂôµÄ	
						SendClientCmdSell(Item[nIdx].GetID());
						return 1;
					}
					else 
					{
						ccMessageBox_new("Vật phẩm nhiệm vụ không thể bán được", "");
						return 0;
					}
				}

				if (Item[nIdx].GetLockItem()->IsLockItem())
				{
					char str[128] = { 0 };
					t_sprintf(str, "%s", translate(strCoreInfo["Item_Sell_Error"].c_str()).c_str());
					ccMessageBox_new(str, "", true);
					return 0;
				}

				SendClientCmdSell(Item[nIdx].GetID());
				return 1;
			}
			else
			{
				return 0;
			}
		}
		break;
	case GOI_TRADE_NPC_REPAIR:
		{//ÐÞÀí
			KUiObjAtContRegion* pObject1 = (KUiObjAtContRegion*)uParam;
            CCLOG("GOI_TRADE_NPC_REPAIR uOper: %d", uOper);
			if (CGOG_ITEM != pObject1->Obj.uGenre)
				break;
			//·ÅÏÂÈ¥µÄ¶«Î÷²»Îª¿Õ£¬ËùÒÔÊÇÂô¶«Î÷
			int nIdx = pObject1->Obj.uId;	//Player[CLIENT_PLAYER_INDEX].m_ItemList.Hand();
			if (nIdx > 0 && nIdx < MAX_ITEM)
			{		
				if (Item[nIdx].GetGenre() != item_equip)
				{//Èç¹û²»ÊÇ×°±¸µÄ ²»ÄÜÐÞÀí
					ccMessageBox_new("Trang bị này không thể sửa chữa thông thường được!", "", true);
					return 0;
				}
				else if (Item[nIdx].GetDurability() == -1 || Item[nIdx].GetDurability() == Item[nIdx].GetMaxDurability())
				{//ÓÀ²»Ä¥Ëð »ò ³Ö¾Ã ÊÇÂúµÄ ²»ÐèÒªÐÞÀí
					ccMessageBox_new("Không thể sửa chữa, hãy đến Thợ Rèn Thần Bí để sửa.!", "", true);	
					return 0;
				}
				else if (Item[nIdx].GetDurability() <= 1)
				{
					ccMessageBox_new("Không thể sửa chữa, hãy đến Thợ Rèn Thần Bí để sửa.!");
					return 0;
				}
				else if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode)
				{
					ccMessageBox_new("Trạng thái chiến đấu không thể sửa chữa trang bị.!");
					return 0;
				}
				else if (Item[nIdx].GetRepairPrice() <= Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipmentMoney())
				{//ÐÞÀíµÄ¼Û¸ñ Ð¡ÓÚ°ü¸¤µÄ¼Û¸ñ ¾Í¿ÉÒÔÐÞÀíÁË
					SendClientCmdRepair(Item[nIdx].GetID());
				}
				else
				{
					char str[128] = { 0 };
					t_sprintf(str, "Ban can %d luong de sua chua!",Item[nIdx].GetRepairPrice());
					ccMessageBox_new(str, "", true);

					return 0;
				}

				return 1;
			}
			else
			{
				return 0;
			}
		}
		break;
	case GOI_NPC_ITEM_BREAK:   
		{//²ð·Ö¿ÉµþÎïÆ·
			KUiObjAtContRegion* pObject1 = (KUiObjAtContRegion*)uParam;
            CCLOG("GOI_NPC_ITEM_BREAK uOper: %d", uOper);
			if (CGOG_ITEM != pObject1->Obj.uGenre)
			{
				nRet = 0;
				break;
			}
			//·ÅÏÂÈ¥µÄ¶«Î÷²»Îª¿Õ£¬ËùÒÔÊÇÂô¶«Î÷
			int nIdx = pObject1->Obj.uId;	//Player[CLIENT_PLAYER_INDEX].m_ItemList.Hand();
			if (nIdx < MAX_ITEM && nIdx != 0)
			{		

				if (Player[CLIENT_PLAYER_INDEX].m_ItemList.Hand())
				{
					ccMessageBox_new("Đang trên tay không tách được!","Thông báo:");
					nRet = 0;
					break;
				}

				if (Item[nIdx].GetStackNum() > nParam)
				{
					/*int ncount = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFreePositionCount(Item[nIdx].GetWidth(),Item[nIdx].GetHeight(),room_equipment);
					if (ncount < nParam)
					{
						ccMessageBox_new("Không đủ khoảng trống !","Thông báo");
						nRet = 0;
						break;
					}

					if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.CheckCanPlaceInEquipment(Item[Object[nObjIndex].m_nItemDataID].GetWidth(),Item[Object[nObjIndex].m_nItemDataID].GetHeight(),&xPos,&yPos,n_TempRoom))
					{
						return FALSE;
					}*/

					/*ItemPos sItemPos;
					if (FALSE == Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemPosition(Item[nIdx].GetWidth(),Item[nIdx].GetHeight(),&sItemPos,room_equipment))
					{//Ã»ÓÐ¿Õ¼ä ²ð·ÖÊ§°Ü
						ccMessageBox_new("Không đủ khoảng trống 2 !","Thông báo");
					}*/
					//check box con trong khong.
					ItemPos	sItemPosCheck;
					if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchPosition(Item[nIdx].GetWidth(),Item[nIdx].GetHeight(), &sItemPosCheck) )
					{
						ccMessageBox_new("Không đủ khoảng trống !","Thông báo");
						return FALSE;
					}
					
					//Item[nIdx].SetStackNum(Item[nIdx].GetStackNum() - nParam);
					SendClientCmdBreak(Item[nIdx].GetID(),nParam);
				}
				else
				{
					ccMessageBox_new("Không đủ Vật Phẩm Tách!","Thông báo:");
					return 0;
				}

				return 1;
			}
			else
			{
				return 0;
			}
		}
		break;
	//×Ô¶¯ÒÆ¶¯µ½ÈÝÆ÷
	case GOI_CHANGE_ITEM:
            CCLOG("GOI_CHANGE_ITEM uOper: %d", uOper);
		break;
		//Ê¹ÓÃÎïÆ·
		//uParam = (KUiObjAtRegion*)pInfo -> ÎïÆ·µÄÊý¾ÝÒÔ¼°ÎïÆ·Ô­À´°Ú·ÅµÄÎ»ÖÃ
		//nParam = ÎïÆ·Ê¹ÓÃÇ°·ÅÖÃµÄÎ»ÖÃ£¬È¡ÖµÎªÃ¶¾ÙÀàÐÍUIOBJECT_CONTAINER¡£
	case GOI_USE_ITEM:
            CCLOG("GOI_USE_ITEM uOper: %d", uOper);
		if (uParam)
		{
			KUiObjAtRegion* pInfo = (KUiObjAtRegion*) uParam;
			int nPlace = nParam;
			ItemPos	Pos;
			switch(nPlace)
			{
			case UOC_EX_BOX1:           //À©Õ¹Ïä1
				Pos.nPlace = pos_exbox1room;
				break;
			case UOC_EX_BOX2:
				Pos.nPlace = pos_exbox2room;
				break;
			case UOC_EX_BOX3:
				Pos.nPlace = pos_exbox3room;
				break;
			case UOC_ITEM_EX:           //Í¬°é°ü¸¤
				Pos.nPlace = pos_equiproomex;
				break;
			case UOC_STORE_BOX:        //´¢ÎïÏä
				Pos.nPlace = pos_repositoryroom;
				break;
			case UOC_ITEM_TAKE_WITH:   // ËæÉíÎïÆ·
				Pos.nPlace = pos_equiproom;
				break;
			case UOC_IMMEDIA_ITEM:     //Á¢¼´ÎïÆ·¿ì½Ý
				Pos.nPlace = pos_immediacy;
				break;
			default:
				Pos.nPlace = -1;
				break;
			}
			Pos.nX = pInfo->Region.h;
			Pos.nY = pInfo->Region.v;
			if (pInfo->Obj.uGenre == CGOG_ITEM && pInfo->Obj.uId > 0 && Pos.nPlace != -1)
				Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pInfo->Obj.uId,Pos);
		}
		break;
		//nParma = nAnswerIndex
	    case GOI_QUESTION_CHOOSE:
			{
                CCLOG("GOI_QUESTION_CHOOSE uOper: %d", uOper);
			  if (g_bUISelLastSelCount == 0 )
				 break;	
			  PLAYER_SELECTUI_COMMAND command;
			  command.nSelectIndex = nParam;
			  Player[CLIENT_PLAYER_INDEX].OnSelectFromUI(&command,UI_SELECTDIALOG);
			}
		break;
      case GOI_PLAYER_ACTION:
	  {
          //CCLOG("GOI_PLAYER_ACTION uOper: %d", uOper);
		switch(uParam)
		{
                CCLOG("GOI_PLAYER_ACTION uOper uParam: %d", uParam);
		case PA_RUN:
			Player[CLIENT_PLAYER_INDEX].m_RunStatus = !Player[CLIENT_PLAYER_INDEX].m_RunStatus;
			break;
		case PA_SIT:
			if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse)
			{
				if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing != do_sit)
				{
					Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_sit);
					SendClientCmdSit(TRUE);
				}
				else
				{
					Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_stand);
					SendClientCmdSit(FALSE);
				}
			}
			else
			{
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Đang cưỡi ngựa, không thể ngồi thiền!");
			}
			break;
		case PA_RIDE://ÆïÂíµÄÐÅÏ¢£¿
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_sit)
			{
				Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_stand);
				SendClientCmdSit(FALSE);
			}//	×ø×Å--Ê×ÏÈÒªÕ¾ÆðÀ´²Å¿ÉÒÔ ÆïÂí£¡£¡£¡

			SendClientCmdRide(); //ÆïÂí·¢ËÍº¯Êý

			break;
		case PW_NOT_SAME: // ²»ÄÜÏàÍ¬£¿
			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông BáoÃÜÂë²»ÄÜÏàÍ¬");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}
			break;
		case PW_NOT_LONG: // mat khau ko du do dai
			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông BáoÁ½´ÎÃÜÂë³¤¶È²»Í¬£¡");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}
			break;
		case PW_ACCEPTED: // mat khau dc chap nhan
			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông BáoÃÜÂëÍ¨¹ý");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}
			break;
		case HT_CN:
			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông Báo<color=yellow>¹¦ÄÜÍêÉÆÖÐC£¡<color>");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}
			break;
		case KD_VP:
			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông Báo²ÄÁÏ²»×ã£¡");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}
			break;
		case CN_GH:
			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông Báo<color=yellow>ËøÆµÇé¿öÏÂ£¬²»ÄÜÊ¹ÓÃ½çÃæ£¡Çë½âËø£¡<color>");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}
			break;
		case HAVE_SKILL:
			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông Báo<color=yellow>¿ì½ÝÀ¸ÒÑÓÐÍ¬Àà¼¼ÄÜ!<color>");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}
			break;	
		case MO_AUTO:
			{ 

				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông Báo¹¦ÄÜÍêÉÆÖÐA");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/

			}
			break;
		case TAT_AUTO:

			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông Báo¹¦ÄÜÍêÉÆÖÐB");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}

			break;
		case CESHI_AUTO:

			{
				/*KSystemMessage	Msg;
				Msg.byConfirmType = SMCT_NONE;
				Msg.eType = SMT_NORMAL;
				Msg.byPriority = 1;
				Msg.byParamSize = 0;
				strcpy(Msg.szMessage, "Thông Báo×Ô¶¯¹Ò»ú²âÊÔ¿ªÊ¼£¡");
				Msg.nMsgLen=TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, 0);*/
			}

			break;
		case ERORR_AUTO:
			{
			}
			break;
		case EX_BOX:
			{	
				int nExbox = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExBoxId;
				if(nExbox == 0)
				{
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Chức năng mở rộng hộp m_ExBoxId chưa được mở, hãy đến Ba Lăng Huyện (Thẩm cửu) để mở!");
				}
				//else 
				//CoreDataChanged(GDCNI_OPEN_EX_BOX, nExbox, NULL);


			}
			break;
		case EX_BOX2:
			{		
				int nExbox = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExBoxId;
				if(nExbox == 1)
				{
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Chức năng mở rộng hộp 2 chưa được mở!");
				}
				//else if(nExbox == 1 || nExbox == 2 || nExbox == 3)
				//CoreDataChanged(GDCNI_OPEN_EX_BOX2, nExbox, NULL);

			}
			break;
		case EX_BOX3:
			{	

				int nExbox = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExBoxId;
				if(nExbox == 2 || nExbox == 1)
				{
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Chức năng mở rộng hộp 3 chưa được mở!");
				}
				//else if(nExbox == 1 || nExbox == 2 || nExbox == 3)
				//CoreDataChanged(GDCNI_OPEN_EX_BOX3, nExbox, NULL);


			}
			break;
		case ITEMEX:
			{	
				int nItemEX = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExItemId;

				if(nItemEX == 0)
				{
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Túi m_ExItemId chưa được mở, hãy đến gặp Thẩm Cửu level 80 !");
				}
				//else if(nItemEX >= 1) 
				//CoreDataChanged(GDCNI_OPEN_ITEMEX, nItemEX, NULL);//´ò¿ª×ÓÄ¸´ü¹¦ÄÜ
			}
			break;
		case GET_BOX_OPEN:
			{
				nRet = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExBoxId;
			}
			break;
		case GET_BOXEX_OPEN:
			{
				nRet = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ExItemId;
			}
			break;
		case OPEN_MARKET://´ò¿ªÆæÕä¸ó
			if(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode == 0)
			{
				break;
			}
			else
			{	
				nRet=0;
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Sảnh chính cần được mở trng khu vực an toàn!");
			}
			break;
		}
	}
	break;
default:
	break;
 }
 return nRet;
}

int KCoreShell::UseSkill(int x, int y, int nSkillID,int m_Kind)
{
	int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

	if (g_fp.getFaceBookState() || Player[CLIENT_PLAYER_INDEX].CheckTrading())
	{
		Npc[nIndex].m_nPeopleIdx = 0;
		Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
		return 0;
	}

	int nX = x,nY = y,nZ = 0;

	g_ScenePlace.ViewPortCoordToSpaceCoord(nX, nY, nZ);
	
	if (Npc[nIndex].m_randmove.nTime>0)   //khong the dung chieu hoang loan                       //»ìÂÒ×´Ì¬²»ÄÜ·¢ÕÐ
	{
		Npc[nIndex].m_nPeopleIdx = 0;
		Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
		return 0;
	}
	if (Npc[nIndex].IsCanInput()) //ÈËÎïAI¿ªÆôµÄ»°
	{
		int nIdx = 0;
		
		nIdx = Npc[nIndex].m_SkillList.FindSame(nSkillID);
		if  (!Npc[nIndex].SetActiveSkill(nIdx))
			return 0;
		/*int nDesX,nDesY,nDmap;
		Npc[nIndex].GetMpsPos(&nDesX, &nDesY,&nDmap);
		Npc[nIndex].SendSerCommand(do_walk, nDesX, nDesY);
		SendClientCmdWalk(nDesX, nDesY);*/
	}
	else
	{
		Npc[nIndex].m_nPeopleIdx = 0;
		Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
		return 0;
	}

	if (Npc[nIndex].m_ActiveSkillID > 0)
	{
		//ccMessageBox_new("¿ªÊ¼¹¥»÷","test");
		ISkill * pISkill =  g_SkillManager.GetSkill(Npc[nIndex].m_ActiveSkillID, 1);
		if (!pISkill) 
            return 0;

		if (pISkill->IsAura())
			return 0;

		//int nAttackRange = pISkill->GetAttackRadius();

		int nTargetIdx = 0;
		//°´ÕÕObject / Enemy / Ally µÄÓÅÏÈ¼¶ÕÒµ½ÐèÒª´òµÄ¶ÔÏóid
		
		/*if (pISkill->IsTargetAlly())
		{
			Player[CLIENT_PLAYER_INDEX].FindSelectNpc(x, y, relation_ally);
			if (Player[CLIENT_PLAYER_INDEX].GetTargetNpc())
			{
				nTargetIdx = Player[CLIENT_PLAYER_INDEX].GetTargetNpc();
			}
		}*/
		char nInfo[128];
		if (m_Kind!=-1 && pISkill->IsTargetEnemy())
		{//¹¥»÷¼¼ÄÜ ºÍ 
			/*Player[CLIENT_PLAYER_INDEX].FindSelectNpc(x, y, relation_enemy);
			if (Player[CLIENT_PLAYER_I NDEX].GetTargetNpc())
			{
				nTargetIdx = Player[CLIENT_PLAYER_INDEX].GetTargetNpc();
			}*/
			//t_sprintf(nInfo,"³É¹¦-µÐÈË-%s",pISkill->GetSkillName());
			//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(nInfo);
			MainAttack(m_Kind);
			return true;
		}

		/*if (pISkill->IsTargetObj())
		{
			Player[CLIENT_PLAYER_INDEX].FindSelectObject(x, y);
			if (Player[CLIENT_PLAYER_INDEX].GetTargetObj())
			{
				nTargetIdx = Player[CLIENT_PLAYER_INDEX].GetTargetObj();
			}
		}

		if (pISkill->IsTargetOther())
		{
			Player[CLIENT_PLAYER_INDEX].FindSelectNpc(x, y, relation_dialog);

			if (Player[CLIENT_PLAYER_INDEX].GetTargetNpc())
			{
				nTargetIdx = Player[CLIENT_PLAYER_INDEX].GetTargetNpc();
			}
		}
        
		//Èç¹û¼¼ÄÜ±ØÐëÖ¸¶¨¶ÔÏó£¬¶øµ±Ç°Î»ÖÃÎÞ¶ÔÏóµÄ»°£¬Ö±½ÓÍË³ö
		if (pISkill->IsTargetOnly() && !nTargetIdx)
        {
			Npc[nIndex].m_nPeopleIdx = 0;
			Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
			return 0;
		}
		
		if (nIndex == nTargetIdx)
		{//µÈÓÚ×Ô¼º
			//ccMessageBox_new("²»³É¹¦-×Ô¼º","skill");
			Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("²»³É¹¦-×Ô¼º");
			Npc[nIndex].m_nPeopleIdx = 0;
			Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
			return 0;
		}*/
//====================¿Í»§¶Ë¼ì²âÊÇ·ñÄÜ·¢¼¼ÄÜ==============================
		//if (!pISkill->IsTargetEnemy())
		/*{
		   if ((!Npc[nIndex].m_SkillList.CanCastByIndex(Npc[nIndex].m_ActiveSkListIndex, SubWorld[Npc[nIndex].m_SubWorldIndex].m_dwCurrentTime))
			   ||(!Npc[nIndex].Cost(pISkill->GetSkillCostType(), pISkill->GetSkillCost(&Npc[nIndex]), TRUE)))
		   {
			//ccMessageBox_new("²»³É¹¦-Ê±¼ä","skill");
			  Npc[nIndex].m_nPeopleIdx = 0;
			  Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
			  return 0;
		   }
		}*/
//=========================================================================
		Npc[nIndex].m_nPeopleIdx = 0;
		Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
		//t_sprintf(nInfo,"³É¹¦-×Ô¼º-%s",pISkill->GetSkillName());
		//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(nInfo);
		//Npc[nIndex].SendSerCommand(do_skill, Npc[nIndex].m_ActiveSkillID, -1, nIndex);
		//SendClientCmdSkill(Npc[nIndex].m_ActiveSkillID, -1, Npc[nIndex].m_dwID);
		if (pISkill->IsTargetSelf())
		{
			Npc[nIndex].SendSerCommand(do_skill, Npc[nIndex].m_ActiveSkillID, -1, nIndex);
			SendClientCmdSkill(Npc[nIndex].m_ActiveSkillID, -1, Npc[nIndex].m_dwID);
		}
		else
		{
			Npc[nIndex].SendSerCommand(do_skill, Npc[nIndex].m_ActiveSkillID, nX, nY);	
			SendClientCmdSkill(Npc[nIndex].m_ActiveSkillID, nX, nY);
		}

		Npc[nIndex].m_nPeopleIdx = 0;
		return 1;
		
		//ÎÞ¶ÔÏó£¬Ö±½Ó·¢×ø±ê
		/*if (!nTargetIdx)
		{
			//ccMessageBox_new("²»³É¹¦-Ã»¶ÔÏó","skill");
			if (pISkill->IsTargetSelf())
			{
				Npc[nIndex].m_nPeopleIdx = 0;
				Player[CLIENT_PLAYER_INDEX].SetTargetNpc(0);
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("³É¹¦-×Ô¼º");
				Npc[nIndex].SendSerCommand(do_skill, Npc[nIndex].m_ActiveSkillID, -1, nIndex);
				SendClientCmdSkill(Npc[nIndex].m_ActiveSkillID, -1, Npc[nIndex].m_dwID);
			}
			else
			{
				Npc[nIndex].SendSerCommand(do_skill, Npc[nIndex].m_ActiveSkillID, nX, nY);	
				SendClientCmdSkill(Npc[nIndex].m_ActiveSkillID, nX, nY);
			}

		//	return 0; //  ÎÞ¶ÔÏó Ö±½ÓÍË³ö
		}
		else
		{
			if (pISkill->IsTargetOnly())
			{
				int distance = NpcSet.GetDistance(nIndex , nTargetIdx);
				if (distance > pISkill->GetAttackRadius())
				{
					//ccMessageBox_new("²»³É¹¦-·¶Î§","skill");
					Player[CLIENT_PLAYER_INDEX].SetTargetNpc(nTargetIdx);
					return 0;
				}
			}
			// ×Ô¼º ²¢Ê¹×Óµ¯¼¼ÄÜ
			if (nIndex == nTargetIdx && pISkill->GetSkillStyle() == SKILL_SS_Missles)
			{
				//ccMessageBox_new("²»³É¹¦-×Ô¼º×Óµ¯","skill");
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("²»³É¹¦-×Ô¼º-×Óµ¯");
				return 0;
			}
			//ccMessageBox_new("²»³É¹¦-Õý³£","skill");
			Npc[nIndex].SendSerCommand(do_skill, Npc[nIndex].m_ActiveSkillID, -1, nTargetIdx);
			// Send to Server		
			SendClientCmdSkill(Npc[nIndex].m_ActiveSkillID, -1, Npc[nTargetIdx].m_dwID);
		}*/
	}
	//×è¶Ï¹¥»÷
	Npc[nIndex].m_nPeopleIdx = 0;
	return 1;
	
}

void KCoreShell::setSand()
{
	int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
	Npc[nIndex].SendSerCommand(do_stand); 
}

void KCoreShell::setNpcDir(int x, int y)
{
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].setNpcDir(x,y);
}

void KCoreShell::GotoWhere(int x, int y, int mode,bool _findPath) //Êó±êµã»÷µÄ×ø±ê
{

//ÂÒ×´Ì¬²»ÄÜ×ß¶¯
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_randmove.nTime > 0)                          //»ìÂÒ×´Ì¬²»ÄÜ·¢ÕÐ
		return;

	if (mode < 0 || mode > 2)
		return;

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
	{
		if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing != do_sit)
		{
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_sit);
			SendClientCmdSit(TRUE);
		}
		return;
	}


	if (Player[CLIENT_PLAYER_INDEX].m_nSendMoveFrames >= defMAX_PLAYER_SEND_MOVE_FRAME)
	{
		int bRun = false;

		if ((mode == 0 && Player[CLIENT_PLAYER_INDEX].m_RunStatus) || mode == 2)
			bRun = true;
         
		int nX = x-origin.x;
		int nY = y-origin.y; //Êµ¼ÊÎ»ÖÃ ÊÇÏòÏÂÒÆ¶¯ÁË ËùÒÔÒª°ÑÌáÉýÎ»ÖÃ..
		
		//k bi dao chieu (screenHeight)
		//fix di chuyen dao nguoc
		//float screenHeight = CCDirector::sharedDirector()->getWinSize().height;
		//int nY = (screenHeight - y) - origin.y;  //Dao y neu can thiet
		  
		int nZ = 0;


		/*if (g_fp.getFaceBookState())
			return;

		if (!g_ScenePlace.IsInitFindPath)
			return;*/

		SubWorld[0].GetMpsByLocalPosition(nX, nY, nZ);  //½«ÆÁÄ»×ø±ê »»³É ×ª³ÉÏñËØ×ø±ê
		int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

		if (_findPath)
		{
			int _mpsX, _mpsY, _mapID;
			Npc[nIndex].GetMpsPos(&_mpsX, &_mpsY, &_mapID);
			POINT rolePosIndex = { 0,0 };
			POINT destPosIndex = {-1,-1};
			rolePosIndex = g_ScenePlace.checkPos(_mpsX, _mpsY);
			destPosIndex = g_ScenePlace.checkPos(nX, nY);

			if (destPosIndex.x == -1 && destPosIndex.y == -1)
			{
				//MessageBox("not find dest pos", "pos");
				ccMessageBox_new("not find dest pos");
				return;
			}

			g_fp.reSet();

			g_fp.setFaceModel(P_MODEL_GOWHERE);
			vector<pair<int, int>> path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));

			if (path.size()>1)              //Èç¹ûÕÒµ½ÁËÂ·¾¶
			{
				g_fp.setFaceBookState(true,true);// findPathState = true; //µãÏÂ  ¾ÍÖØÐÂÑ°Â·
				g_fp.setFaceBookStep(0);
				g_fp.setFaceBooktime(0);
			}
		}
		else
		{
			if (!bRun)
			{
				Npc[nIndex].SendSerCommand(do_walk, nX, nY);
				SendClientCmdWalk(nX, nY);
			}
			else
			{
				Npc[nIndex].SendSerCommand(do_run, nX, nY);
				SendClientCmdRun(nX, nY);
			}
		}

		Player[CLIENT_PLAYER_INDEX].m_nSendMoveFrames = 0;
//---------------------------------------------------------------
		 if (Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsJiaoBen==1)
		 {//Â¼ÖÆ½Å±¾
			 char nName[NAME_LENGHT]={0},nFiledPath[128]={0},nTitleName[128]={0};
			 int  nRows=0,nCols;
			 int nMapID,ncX,ncY;
			 char nMapName[64],nType[32];
			 g_ScenePlace.GetSceneNameAndFocus(nMapName,nMapID,ncX,ncY,nType); //µÃµ½µ±Ç°³¡¾°µÄ¸ñ×Ó×ø±ê
			 t_sprintf(nFiledPath,"jx50ai/%u_Pos.txt",g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
			 nRows=Player[CLIENT_PLAYER_INDEX].nMapPos.GetHeight();
			 Player[CLIENT_PLAYER_INDEX].nMapPos.InsertAfter(nRows);
			 Player[CLIENT_PLAYER_INDEX].nMapPos.WriteInteger(nRows+1,1,nMapID);
			 Player[CLIENT_PLAYER_INDEX].nMapPos.WriteInteger(nRows+1,2,nX);
			 Player[CLIENT_PLAYER_INDEX].nMapPos.WriteInteger(nRows+1,3,nY);
			 //Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Â¼ÖÆÂ·ÏßÖÐ,È¡ÏûÑ¡Ôñ<Â¼ÖÆÂ·Ïß>¼´¿ÉÍ£Ö¹..");
			 Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Trong lộ trình ghi, bỏ chọn <Tuyen ghi> để dựng lại..");
		   }
   }
}

void KCoreShell::Goto(int nDir, int mode)
{
	if (nDir < 0 || nDir > 63)  
		return;

	if (mode < 0 || mode > 2)
		return;


		int bRun = false;

		if ((mode == 0 && Player[CLIENT_PLAYER_INDEX].m_RunStatus) ||
			mode == 2)
			bRun = true;

		int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;

		int nSpeed;
		if (bRun)
			nSpeed = Npc[nIndex].m_CurrentRunSpeed;
		else
			nSpeed = Npc[nIndex].m_CurrentWalkSpeed;

		Player[CLIENT_PLAYER_INDEX].Walk(nDir, nSpeed);

		Player[CLIENT_PLAYER_INDEX].m_nSendMoveFrames = 0;
}



////////////////////////////////ÆµµÀÏûÏ¢µ½´ï/////////////////////////////////////

void KClientCallback::ChannelMessageArrival(DWORD nChannelID, char* szSendName, const char* pMsgBuff, unsigned short nMsgLength, bool bSucc,DWORD nItemDwidx)
{

}
//Ë½ÁÄ
void KClientCallback::MSNMessageArrival(char* szSourceName, char* szSendName, const char* pMsgBuff, unsigned short nMsgLength, bool bSucc,DWORD nItemDwidx)
{
}

void KClientCallback::CoreDataChanged(unsigned int uDataId, unsigned long uParam, long nParam,int inVal)
{
    CCLOG("CoreDataChanged 4936 uDataId: %d");
	CoreDataChangedCallback(uDataId,uParam,nParam,inVal);
}
