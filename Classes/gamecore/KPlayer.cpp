#include "KCore.h"
#ifndef WM_MOUSEHOVER
#define WM_MOUSEHOVER 0x02A1
#endif
#include "../engine/KEngine.h"
//#include "../engine/KGbktoUtf8.h"
//#include "../../Headers/IClient.h"
//#include "Scene/KScenePlaceC.h"
//#include "KIme.h"
#include <vn/gamecore/KCoreVN.h>
#include "KNpcAI.h"
#include "KNpc.h"
#include "KObj.h"
#include "KNpcSet.h"
#include "KSubWorld.h"
#include "KPlayer.h"
#include "../engine/Text.h"
#include "LuaFuns.h"
#include "KSortScript.h"
//#include "KScriptValueSet.h"
#include "KObjSet.h"
#include "KSkills.h"
#include "KPlayerSet.h"
#include "KSubWorldSet.h"
#include "../engine/KFile.h"
#include "GameDataDef.h"
#include "KBuySell.h"
//#include "MyAssert.h"
#include "MsgGenreDef.h"
#include "KItemSet.h"
#include "KTaskFuns.h"
#include "../engine/Text.h"
#include "KSellItem.h"
//#include "KForBitGua.h"
#include  <map>
#include  "CoreShell.h"
extern iCoreShell* g_pCoreShell;
#include "vn/gamescence/KgameWorldVN.h"
#include "gamecore/KTongProtocol.h"
//#include "autofindpath/AutoRobotMgr.h"
extern int LuaGetNpcTalk(Lua_State *L);
#define		defPLAYER_LOGIN_TIMEOUT			20 * 20   // 10 sec
#define		PLAYER_LEVEL_1_EXP				48
#define		PLAYER_LEVEL_ADD_ATTRIBUTE		5
#define		PLAYER_LEVEL_ADD_SKILL			1
#define		PLAYER_SHARE_EXP_DISTANCE		768
#define		PLAYER_TEAM_EXP_ADD				50

#define		MAX_APPLY_TEAM_TIME				500

#define		BASE_WALK_SPEED					5    //锟斤拷锟斤拷	//tuanln
#define		BASE_RUN_SPEED					10   //锟斤拷锟斤拷

#define		BASE_ATTACK_SPEED				0       //锟斤拷锟斤拷锟侥癸拷锟斤拷锟劫讹拷
#define		BASE_CAST_SPEED					0       //锟斤拷锟斤拷锟侥筹拷锟斤拷锟劫讹拷
#define		BASE_VISION_RADIUS				120     //
#define		BASE_HIT_RECOVER				6

#define		TOWN_PORTAL_TIME				1800    //锟截筹拷时锟斤拷


KPlayer	*Player = NULL;//Player[MAX_PLAYER];
int		g_nLastNetMsgLoop;

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟届函锟斤拷
//-------------------------------------------------------------------------
KPlayer::KPlayer()
{
	Release();
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
KPlayer::~KPlayer()
{
	Release();
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟?  锟剿筹拷锟斤拷戏时锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::Release()
{
	m_isGm = 0;
	m_IsInfindPathState = false;
	m_isopenjuli   = false;
	m_nLeftSkillID = 0;
	m_nLeftListidx = 0;
	m_nLeftSkillLevel = 0;
	m_nRightSkillID = 0;
	m_nRightListidx = 0;
	m_nRightSkillLevel = 0;

	m_DebugMode=FALSE;
	m_RunStatus = 0;
	m_dwNextLevelLeadExp = 0;
	/*m_nLeftSkillID = 0;
	m_nLeftSkillLevel = 0;
	m_nRightSkillID = 0;
	m_nRightSkillLevel = 0;*/
	m_nSendMoveFrames = defMAX_PLAYER_SEND_MOVE_FRAME;
	m_MouseDown[0] = FALSE;
	m_MouseDown[1] = FALSE;
	m_nImageNpcID  =0;
	m_ItemLinkDwid =0;
	//ZeroMemory(szClienResult,sizeof(szClienResult));

	m_MissionData.Clear();
	memset(m_MissionRank, 0, sizeof(m_MissionRank));
	memset(&m_Autoplay, 0, sizeof(KplayerAuto));
	m_Autoplay.nFullRoomCount = 0;
	m_nCurPinDao=-1;

	m_GameLeftTime = 0;
	m_Isinvalid=FALSE;
	m_dwID = 0;
	m_nIndex = 0;
	m_nNetConnectIdx = -1;
	m_cMenuState.Release();
	m_cTrade.Release();
	m_nAttributePoint = 0;
	m_nSkillPoint = 0;

	m_nStrength = 0;
	m_nDexterity = 0;
	m_nVitality = 0;
	m_nEngergy = 0;
	m_nLucky = 0;
	m_nCurStrength = 0;
	m_nCurDexterity = 0;
	m_nCurVitality = 0;
	m_nCurEngergy = 0;
	m_nCurLucky = 0;
	m_nTempLucky_p=0;
	m_btChatSpecialChannel = 0;
	m_nUpExp = 0;
	
	m_nExp = 0;
	m_nNextLevelExp = PLAYER_LEVEL_1_EXP;
	m_bExchangeServer = FALSE;
	m_CUnlocked = 0;  //默锟较斤拷锟斤拷
	
	m_dwLeadExp = 0;
	m_dwLeadLevel = 1;
	
	m_nPeapleIdx = 0;
	m_nObjectIdx = 0;
//	m_bWaitingPlayerFeedBack = false;
//	m_btTryExecuteScriptTimes = 0;	//
    m_nForbiddenFlag = 0; //默锟斤拷锟角斤拷锟斤拷锟斤拷锟?
	m_nExtPoint = 0;

	m_ExpTime= (g_SubWorldSet.m_nLoopRate)/(18*60);
	m_ExpPiontTime= (g_SubWorldSet.m_nLoopRate)/(18*60);
	m_YinLiangTime= (g_SubWorldSet.m_nLoopRate)/(18*60);
	m_JinBiTime= (g_SubWorldSet.m_nLoopRate)/(18*60);

}
//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟借定 m_nPlayerIndex (锟斤拷锟斤拷锟斤拷只锟斤拷锟斤拷锟斤拷PlayerSet锟斤拷Init锟叫碉拷锟斤拷)
//-------------------------------------------------------------------------
void	KPlayer::SetPlayerIndex(int nNo)
{
	if (nNo < 0)
		m_nPlayerIndex = 0;
	else
		m_nPlayerIndex = nNo;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷帽锟绞碉拷锟斤拷锟? Player 锟斤拷锟斤拷锟叫碉拷位锟斤拷
//-------------------------------------------------------------------------
int		KPlayer::GetPlayerIndex()
{
	return m_nPlayerIndex;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟矫匡拷锟斤拷锟较费拷锟斤拷锟斤拷锟揭拷锟斤拷锟侥讹拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::Active()
{
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟剿的达拷锟斤拷
	if ( !m_cTeam.m_nFlag )
	{
		if (m_cTeam.m_nApplyCaptainID > 0)
		{
			if ( m_cTeam.m_dwApplyTimer == 0 )
			{
				m_cTeam.m_nApplyCaptainID = 0;	
			}
			else
			{
				m_cTeam.m_dwApplyTimer--;
				if ( !NpcSet.SearchID(m_cTeam.m_nApplyCaptainID) )
				{
					m_cTeam.m_nApplyCaptainID = 0;
					m_cTeam.m_dwApplyTimer = 0;
				}
			}
		}
	}
	// 锟接筹拷锟侥达拷锟斤拷
	else if (m_cTeam.m_nFigure == TEAM_CAPTAIN)
	{
		for (int i = 0; i < MAX_TEAM_APPLY_LIST; ++i)
		{
			if (m_cTeam.m_sApplyList[i].m_dwNpcID > 0)
			{
				if (m_cTeam.m_sApplyList[i].m_dwTimer == 0)
				{
					m_cTeam.m_sApplyList[i].m_dwNpcID = 0;
					m_cTeam.UpdateInterface();
					m_cTeam.UpdateamUI(); //锟斤拷示锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟较?
				}
				else
				{
					m_cTeam.m_sApplyList[i].m_dwTimer--;
					if ( !Npc[this->m_nIndex].SearchAroundID(m_cTeam.m_sApplyList[i].m_dwNpcID) )
					{
						m_cTeam.m_sApplyList[i].m_dwNpcID = 0;
						m_cTeam.m_sApplyList[i].m_dwTimer = 0;
						m_cTeam.UpdateInterface();
						m_cTeam.UpdateamUI(); //锟斤拷示锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟较?
					}
				}
			}
		}
	}
	

	++m_nSendMoveFrames;

	this->m_cPK.Active();
	//this->m_cTong.Active(); 
//	AutoRobotMgr::Singleton().Activate();
}

/*
void	KPlayer::ProcessMsg(KWorldMsgNode *lpMsg)
{
	switch (lpMsg->m_dwMsgType)
	{
	case GWM_PLAYER_SKILL:
		break;
	case GWM_PLAYER_RUNTO:
		break;
	case GWM_PLAYER_WALKTO:
		break;
	case GWM_PLAYER_JUMPTO:
		break;
	default:
		break;
	}	
}
*/

void KPlayer::ProcessInputMsg(UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	/*switch(uMsg)
	{
	case WM_MOUSEMOVE:   //锟斤拷锟斤拷肟?
	case WM_MOUSEHOVER:  //锟斤拷昃拷锟?
		if (wParam & MK_LBUTTON)
			OnButtonMove(LOWORD(lParam), HIWORD(lParam),
			(wParam & ~(MK_LBUTTON | MK_MBUTTON | MK_RBUTTON)), button_left);
		else if (wParam & MK_RBUTTON)
			OnButtonMove(LOWORD(lParam), HIWORD(lParam),
			(wParam & ~(MK_LBUTTON | MK_MBUTTON | MK_RBUTTON)), button_right);
		else
			OnMouseMove(LOWORD(lParam), HIWORD(lParam));
		break;
		
	case WM_LBUTTONUP:   //锟斤拷锟斤拷锟?
		OnButtonUp(LOWORD(lParam), HIWORD(lParam), button_left);
		break;
		
	case WM_LBUTTONDOWN: //锟斤拷锟斤拷锟斤拷锟?
		OnButtonDown(LOWORD(lParam), HIWORD(lParam), 
			(wParam & ~(MK_LBUTTON | MK_MBUTTON | MK_RBUTTON)), button_left);
		break;
		
	case WM_RBUTTONUP:   //锟揭硷拷锟斤拷
		OnButtonUp(LOWORD(lParam), HIWORD(lParam), button_right);
		break;	
		
	case WM_RBUTTONDOWN: //锟揭硷拷锟斤拷锟斤拷
		OnButtonDown(LOWORD(lParam), HIWORD(lParam),
			(wParam & ~(MK_LBUTTON | MK_MBUTTON | MK_RBUTTON)), button_right);
		break;
	}*/
}
//锟斤拷锟斤拷锟斤拷锟斤拷时锟斤拷
void KPlayer::OnButtonDown(int x,int y, int Key, MOUSE_BUTTON nButton)
{
	m_MouseDown[(int)nButton] = TRUE;

	FindSelectNpc(x, y, relation_all);	 //锟斤拷值锟斤拷锟斤拷 NPC 
	FindSelectObject(x, y);	             //锟斤拷值锟斤拷锟斤拷 锟斤拷品
	//	Npc[m_nIndex].m_nPeopleIdx = m_nPeapleIdx;
	ProcessMouse(x, y, Key, nButton);
}

void KPlayer::OnButtonMove(int x,int y,int Key, MOUSE_BUTTON nButton)
{
	if (m_MouseDown[(int)nButton])
	{
		ProcessMouse(x, y, Key, nButton);
	}
}

void KPlayer::OnButtonUp(int x,int y,MOUSE_BUTTON nButton)
{
	m_MouseDown[(int)nButton] = 0;
}
//锟酵伙拷锟斤拷锟斤拷昃拷锟斤拷锟绞撅拷锟酵硷拷锟?
void KPlayer::OnMouseMove(int x,int y)
{
	m_nPeapleIdx = 0;
	m_nObjectIdx = 0;
	FindSelectNpc(x, y, relation_all);
	FindSelectObject(x, y);

	if (m_nPeapleIdx) //m_nPeapleIdx
	{
		if (Npc[m_nPeapleIdx].m_Kind == kind_dialoger)
		{
			//char nMsg[64];
			//t_sprintf(nMsg,"锟斤拷示: %s 锟斤拷锟斤拷锟?..", Npc[m_nPeapleIdx].Name);
			//m_ItemList.ClientShowMsg(nMsg);
			CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_DIALOG);
		}
		else if (Npc[m_nPeapleIdx].m_Kind == kind_player && Npc[m_nPeapleIdx].m_BaiTan)
		{
			//char nMsg[64];
			//t_sprintf(nMsg,"锟斤拷示: %s 锟斤拷摊锟斤拷..", Npc[m_nPeapleIdx].Name);
			//m_ItemList.ClientShowMsg(nMsg);
			CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_DIALOG);  //锟斤拷锟斤拷锟斤拷锟街革拷锟酵硷拷锟?
		}
		else if (NpcSet.GetRelation(m_nIndex, m_nPeapleIdx) == relation_enemy)
			CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_FIGHT);
		else
			CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_NORMAL);
	}
	else if (m_nObjectIdx)
	{
		if (Object_[m_nObjectIdx].m_nKind == Obj_Kind_MapObj)
			CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_DIALOG);
		else if (Object_[m_nObjectIdx].m_nKind == Obj_Kind_Item || Object_[m_nObjectIdx].m_nKind == Obj_Kind_Money)
			CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_PICK);
		else if (Object_[m_nObjectIdx].m_nKind == Obj_Kind_Prop)
			CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_USE);
	}
	else
		CoreDataChanged(GDCNI_SWITCH_CURSOR, NULL, MOUSE_CURSOR_NORMAL);
}
//锟斤拷锟斤拷锟轿? 锟斤拷锟斤拷叱锟?
void KPlayer::ProcessMouse(int x, int y, int Key, MOUSE_BUTTON nButton)
{

	if (CheckTrading())
		return;

	if (m_ItemList.m_Hand > 0)
	{
		if (nButton == button_left) //锟斤拷锟?
		{
			ThrowAwayItem();  //锟斤拷锟斤拷锟斤拷品 锟斤拷锟斤拷锟斤拷品
			return;
		}
	}

	int nX = x;
	int nY = y;
	int nZ = 0;
	//g_ScenePlace.ViewPortCoordToSpaceCoord(nX, nY, nZ);
	
	/*	if (Key & MK_SHIFT)
	{
	Npc[m_nIndex].SendCommand(do_jump, nX, nY);
	SendClientCmdJump(nX, nY);
	return;
}*/
	
	if (Npc[m_nIndex].IsCanInput())
	{

		int nIdx = 0;
		
		if (nButton == button_right)
		{
			nIdx = Npc[m_nIndex].m_SkillList.FindSame(m_nRightSkillID);
			//g_DebugLog("[skill]right");
		}
		else
		{
			nIdx = Npc[m_nIndex].m_SkillList.FindSame(m_nLeftSkillID);
			//g_DebugLog("[skill]left");
		}
		Npc[m_nIndex].SetActiveSkill(nIdx);
	}
	else
	{
		//g_DebugLog("[skill]return");
		Npc[m_nIndex].m_nPeopleIdx = 0;
		return;
	}
	
	//if ((Key & MK_SHIFT) || (nButton == button_right))  //强锟狡癸拷锟斤拷
	{
		if (Npc[m_nIndex].m_ActiveSkillID > 0)
		{
			ISkill * pISkill = (KSkill *) g_SkillManager.GetSkill(Npc[m_nIndex].m_ActiveSkillID, 1);
			if (!pISkill) 
                return;
			
			if (pISkill->IsAura())
				return;
			int nAttackRange = pISkill->GetAttackRadius();
			
			int nTargetIdx = 0;
			//m_nPeapleIdx = 0;
			//锟斤拷锟斤拷Object / Enemy / Ally 锟斤拷锟斤拷锟饺硷拷锟揭碉拷锟斤拷要锟斤拷亩锟斤拷锟絠d
			
			
			if (pISkill->IsTargetAlly())
			{
				FindSelectNpc(x, y, relation_ally);
				if (m_nPeapleIdx)
				{
					nTargetIdx = m_nPeapleIdx;
				}
			}
			
			if (pISkill->IsTargetEnemy())
			{
				FindSelectNpc(x, y, relation_enemy);

				if (m_nPeapleIdx)
				{
					nTargetIdx = m_nPeapleIdx;
				}
			}
			
			if (pISkill->IsTargetObj())
			{
				FindSelectObject(x, y);
				if (m_nObjectIdx)
				{
					nTargetIdx = m_nObjectIdx;
				}
			}
			//锟斤拷锟斤拷锟斤拷鼙锟斤拷锟街革拷锟斤拷锟斤拷螅锟斤拷锟角拔伙拷锟斤拷薅锟斤拷锟侥伙拷锟斤拷直锟斤拷锟剿筹拷
			if (pISkill->IsTargetOnly() && !nTargetIdx)
            {
				Npc[m_nIndex].m_nPeopleIdx = 0;
				m_nPeapleIdx = 0;
				return;
			}
			
			if (m_nIndex == nTargetIdx)
			{
				Npc[m_nIndex].m_nPeopleIdx = 0;
				m_nPeapleIdx = 0;
				return;
			}
		  /*
			if (Npc[m_nIndex].m_SkillList.GetNextCastTime(Npc[m_nIndex].m_ActiveSkillID)>0 && (Npc[m_nIndex].m_SkillList.GetNextCastTime(Npc[m_nIndex].m_ActiveSkillID)>SubWorld[Npc[m_nIndex].m_SubWorldIndex].m_dwCurrentTime))
			{//锟斤拷没锟解冻
				return;
			}
			
			if (Npc[m_nIndex].m_HorseType)
			{//锟斤拷锟斤拷时锟斤拷锟斤拷锟斤拷
				if (Npc[m_nIndex].m_SkillList.GetHorseNextCastTime(Npc[m_nIndex].m_ActiveSkillID)>0 && (Npc[m_nIndex].m_SkillList.GetHorseNextCastTime(Npc[m_nIndex].m_ActiveSkillID)>SubWorld[Npc[m_nIndex].m_SubWorldIndex].m_dwCurrentTime))
				return;
			} */
		
			if ((!Npc[m_nIndex].m_SkillList.CanCast(Npc[m_nIndex].m_ActiveSkillID, SubWorld[Npc[m_nIndex].m_SubWorldIndex].m_dwCurrentTime))
				||(!Npc[m_nIndex].Cost(pISkill->GetSkillCostType() , pISkill->GetSkillCost(&Npc[m_nIndex]), TRUE)))
			{
				Npc[m_nIndex].m_nPeopleIdx = 0;
				m_nPeapleIdx = 0;
				return ;
			}
			
			//锟睫讹拷锟斤拷直锟接凤拷锟斤拷锟斤拷
			if (!nTargetIdx)
			{
				Npc[m_nIndex].SendSerCommand(do_skill, Npc[m_nIndex].m_ActiveSkillID, nX, nY);		
				SendClientCmdSkill(Npc[m_nIndex].m_ActiveSkillID, nX, nY);
                return ;   //锟睫讹拷锟斤拷直锟斤拷锟剿筹拷 锟斤拷锟斤拷锟斤拷锟斤拷
			}
			else
			{
				if (pISkill->IsTargetOnly())
				{
					int distance = NpcSet.GetDistance(m_nIndex , nTargetIdx);
					if (distance > pISkill->GetAttackRadius())
					{
						m_nPeapleIdx = nTargetIdx;
						return ;
					}
				}
				// 
				if (m_nIndex == nTargetIdx && pISkill->GetSkillStyle() == SKILL_SS_Missles) 
					return ;
				Npc[m_nIndex].SendSerCommand(do_skill, Npc[m_nIndex].m_ActiveSkillID, -1, nTargetIdx);
				// Send to Server		
				SendClientCmdSkill(Npc[m_nIndex].m_ActiveSkillID, -1, Npc[nTargetIdx].m_dwID);
			}
		}

		Npc[m_nIndex].m_nPeopleIdx = 0;
		return;
	}
	
	if (Key == 0 )
	{//没锟叫硷拷锟教硷拷时
		int nRelation = NpcSet.GetRelation(m_nIndex, m_nPeapleIdx);
		if(nRelation == relation_enemy || nRelation == relation_dialog ||(Npc[m_nPeapleIdx].m_Kind==kind_player && Npc[m_nPeapleIdx].m_BaiTan==1))
		{
			Npc[m_nIndex].m_nPeopleIdx = m_nPeapleIdx;
		}
		
		if (m_nSendMoveFrames >= defMAX_PLAYER_SEND_MOVE_FRAME)
		{
			m_nPickObjectIdx = m_nObjectIdx;
			Npc[m_nIndex].m_nObjectIdx = m_nPickObjectIdx;

			if (!m_RunStatus)
			{
				Npc[m_nIndex].SendSerCommand(do_walk, nX, nY);
				// Send to Server
				SendClientCmdWalk(nX, nY);
			}
			else
			{
				Npc[m_nIndex].SendSerCommand(do_run, nX, nY);
				// Send to Server
				SendClientCmdRun(nX, nY);
			}
			m_nSendMoveFrames = 0;
		}
		return;
	}
	
	/*	if (Key & MK_ALT)
	{
	Npc[m_nIndex].SendCommand(do_jump, nX, nY);
	SendClientCmdJump(nX, nY);
	}*/
}
/*
void KPlayer::Walk(int nDir, int nSpeed)
{
	int	nMapX = Npc[m_nIndex].m_MapX;
	int nMapY = Npc[m_nIndex].m_MapY;
	int	nOffX = Npc[m_nIndex].m_OffX;
	int	nOffY = Npc[m_nIndex].m_OffY;
	int	nSubWorld = Npc[m_nIndex].m_SubWorldIndex;
	int	nRegion = Npc[m_nIndex].m_RegionIndex;
	int	nX, nY;
	
	SubWorld[nSubWorld].NewMap2Mps(nRegion, nMapX, nMapY, nOffX, nOffY, &nX, &nY);

	SubWorld[nSubWorld].GetMps(&nX, &nY, nSpeed * 2, nDir);
	
	if (m_RunStatus)
	{
		Npc[m_nIndex].SendSerCommand(do_run, nX, nY);
		// Send to Server
		if ( !CheckTrading() )
			SendClientCmdRun(nX, nY);
	}
	else
	{
		Npc[m_nIndex].SendSerCommand(do_walk, nX, nY);
		// Send to Server
		if (!CheckTrading())
			SendClientCmdWalk(nX, nY);
	}
}
*/
#include "../gamescene/KScenePlaceC.h"
void KPlayer::Walk(int nDir, int nSpeed)
{
	int	nMapX = Npc[m_nIndex].m_MapX;
	int nMapY = Npc[m_nIndex].m_MapY;
	int	nOffX = Npc[m_nIndex].m_OffX;
	int	nOffY = Npc[m_nIndex].m_OffY;
	int	nSubWorld = Npc[m_nIndex].m_SubWorldIndex;
	int	nRegion = Npc[m_nIndex].m_RegionIndex;
	int nX;
	int nY; //实际位置 是向下移动了 所以要把提升位置..
	
	SubWorld[nSubWorld].NewMap2Mps(nRegion, nMapX, nMapY, nOffX, nOffY, &nX, &nY);
	SubWorld[nSubWorld].GetMps(&nX, &nY, nSpeed * 4, nDir); 
 	
//	int nXX = nX-origin.x;
//	int nYY = nY-origin.y; //实际位置 是向下移动了 所以要把提升位置..


	//han che di chuyen
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_randmove.nTime > 0)                          //混乱状态不能发招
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

	if (g_fp.getFaceBookState())
	{
		SubWorld[0].GetLocalPositionByMps(nX, nY,0);
	
		int nIndex = Player[CLIENT_PLAYER_INDEX].m_nIndex;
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

		if (path.size()>1)              //如果找到了路径
		{
			g_fp.setFaceBookState(true,true);// findPathState = true; //点下  就重新寻路
			g_fp.setFaceBookStep(0);
			g_fp.setFaceBooktime(0);
		}
	}
	//else if (Player[CLIENT_PLAYER_INDEX].m_nSendMoveFrames >= defMAX_PLAYER_SEND_MOVE_FRAME)
	//{
	
	
	if (m_RunStatus)
	{
		if (Npc[m_nIndex].m_CurrentStamina > 0 || m_cPK.GetNormalPKState() != 2)
		{
		Npc[m_nIndex].SendSerCommand(do_run, nX, nY);
		// Send to Server
		if ( !CheckTrading() )
			SendClientCmdRun(nX, nY);
		}
		else
		{

	    Npc[m_nIndex].SendSerCommand(do_walk, nX, nY);
		// Send to Server
		if (!CheckTrading())
			SendClientCmdWalk(nX, nY);
		}
	}
	else
	{
		Npc[m_nIndex].SendSerCommand(do_walk, nX, nY);
		// Send to Server
		if (!CheckTrading())
			SendClientCmdWalk(nX, nY);
	}
}

void KPlayer::TurnLeft()
{
	if (Npc[m_nIndex].m_Doing != do_stand &&
		Npc[m_nIndex].m_Doing != do_sit)
		return;
	
	if (Npc[m_nIndex].m_Dir > 8)
		Npc[m_nIndex].m_Dir -= 8;
	else
		Npc[m_nIndex].m_Dir = MAX_NPC_DIR - 1;
}

void KPlayer::TurnRight()
{
	if (Npc[m_nIndex].m_Doing != do_stand &&
		Npc[m_nIndex].m_Doing != do_sit)
		return;
	
	if (Npc[m_nIndex].m_Dir < MAX_NPC_DIR - 9)
		Npc[m_nIndex].m_Dir += 8;
	else
		Npc[m_nIndex].m_Dir = 0;
}

void KPlayer::TurnBack()
{
	if (Npc[m_nIndex].m_Doing != do_stand &&
		Npc[m_nIndex].m_Doing != do_sit)
		return;
	
	if (Npc[m_nIndex].m_Dir < MAX_NPC_DIR / 2)
		Npc[m_nIndex].m_Dir += MAX_NPC_DIR / 2;
	else
		Npc[m_nIndex].m_Dir -= MAX_NPC_DIR / 2;
}

void KPlayer::FindSelectNpc(int x, int y, int nRelation)
{
	int	nNpcIdx = 0;
	
	    nNpcIdx = NpcSet.SearchNpcAt(x, y, nRelation, 32);

	if  (nNpcIdx>0)
	{
		if (Npc[nNpcIdx].m_Hide.nTime > 0 && NpcSet.GetRelation(m_nIndex,nNpcIdx) == relation_enemy)
			m_nPeapleIdx = 0; 
		else
		{
			m_nPeapleIdx  = nNpcIdx;
			m_nImageNpcID = nNpcIdx;
		} 
	}
	else
		m_nPeapleIdx = 0;
}

void KPlayer::FindSelectObject(int x, int y)
{
	int	nObjIdx = 0;
	
	nObjIdx = ObjSet.SearchObjAt(x, y, 40);
	if (nObjIdx)
		m_nObjectIdx = nObjIdx;
	else
		m_nObjectIdx = 0;
}
// need change
int	KPlayer::NetCommandPlayerTalk(BYTE * pProtocol)
{
/*	DWORD	dwNpcID;
int		nSize;
dwNpcID = *(DWORD *) &pProtocol[1];
nSize = pProtocol[5];
int nIdx = NpcSet.SearchID(dwNpcID);

  if (ConformIdx(nIdx))
  {
		strcpy(Npc[nIdx].m_szChatBuffer, (char *)(pProtocol+6));
		Npc[nIdx].m_nCurChatTime = NPC_SHOW_CHAT_TIME_LENGTH;
		}
		
		  return (7 + nSize);	// need test
	*/
	return 0;
}


BOOL KPlayer::ConformIdx(int nIdx)
{
	if (nIdx == m_nIndex || nIdx == 0)
		return FALSE;
	return TRUE;
}


//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷业锟铰绞憋拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷圆锟斤拷锟? 锟斤拷锟斤拷 锟斤拷锟斤拷 锟斤拷锟斤拷 锟斤拷锟斤拷 锟斤拷锟斤拷锟斤拷值   ----没锟叫碉拷锟斤拷
//-------------------------------------------------------------------------
BOOL	KPlayer::NewPlayerGetBaseAttribute(int Series)
{
	if (Series < series_metal || Series > series_earth)
		return FALSE;
	
	Npc[m_nIndex].SetSeries(Series);
	
	m_nStrength = PlayerSet.m_cNewPlayerAttribute.m_nStrength[Series];
	m_nDexterity = PlayerSet.m_cNewPlayerAttribute.m_nDexterity[Series];
	m_nVitality = PlayerSet.m_cNewPlayerAttribute.m_nVitality[Series];
	m_nEngergy = PlayerSet.m_cNewPlayerAttribute.m_nEngergy[Series];
	m_nLucky = PlayerSet.m_cNewPlayerAttribute.m_nLucky[Series]; //锟斤拷锟斤拷值
	m_nUpExp = 0;  //杀锟斤拷锟斤拷锟剿伙拷镁锟斤拷锟斤拷锟斤拷锟?
	
	m_nCurStrength = m_nStrength;
	m_nCurDexterity = m_nDexterity;
	m_nCurVitality = m_nVitality;
	m_nCurEngergy = m_nEngergy;
	CalcCurLucky();
	
	m_cFaction.SetSeries(Series);
	
	return TRUE;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟姐当前锟斤拷锟斤拷
//-------------------------------------------------------------------------
//void	KPlayer::CalcCurStrength()
//{	// 锟斤拷锟斤拷要锟斤拷锟斤拷 装锟斤拷锟斤拷锟斤拷锟杰★拷状态 锟斤拷影锟斤拷
//	m_nCurStrength = m_nStrength;
//}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟姐当前锟斤拷锟斤拷
//-------------------------------------------------------------------------
//void	KPlayer::CalcCurDexterity()
//{	// 锟斤拷锟斤拷要锟斤拷锟斤拷 装锟斤拷锟斤拷锟斤拷锟杰★拷状态 锟斤拷影锟斤拷
//	m_nCurDexterity = m_nDexterity;
//}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟姐当前锟斤拷锟斤拷
//-------------------------------------------------------------------------
//void	KPlayer::CalcCurVitality()
//{	// 锟斤拷锟斤拷要锟斤拷锟斤拷 装锟斤拷锟斤拷锟斤拷锟杰★拷状态 锟斤拷影锟斤拷
//	m_nCurVitality = m_nVitality;
//}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟姐当前锟斤拷锟斤拷
//-------------------------------------------------------------------------
//void	KPlayer::CalcCurEngergy()
//{	// 锟斤拷锟斤拷要锟斤拷锟斤拷 装锟斤拷锟斤拷锟斤拷锟杰★拷状态 锟斤拷影锟斤拷
//	m_nCurEngergy = m_nEngergy;
//}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟姐当前锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::CalcCurLucky()
{	// 锟斤拷锟斤拷要锟斤拷锟斤拷 装锟斤拷锟斤拷锟斤拷锟杰★拷状态 锟斤拷影锟斤拷
	m_nCurLucky = m_nLucky;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟侥变当前锟斤拷锟斤拷(锟斤拷 nData 小锟斤拷 0 时锟斤拷锟斤拷锟斤拷)
//-------------------------------------------------------------------------
void	KPlayer::ChangeCurStrength(int nData)
{

	m_nCurStrength +=nData;

	SetNpcPhysicsDamage();  //锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
	// 锟窖碉拷前锟斤拷锟斤拷锟斤拷锟斤拷锟酵伙拷锟斤拷
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟侥变当前锟斤拷锟斤拷(锟斤拷 nData 小锟斤拷 0 时锟斤拷锟斤拷锟斤拷)
//-------------------------------------------------------------------------
void	KPlayer::ChangeCurDexterity(int nData)
{
/*	if (m_nCurDexterity + nData < 0)
return;
	*/
	m_nCurDexterity += nData;
	
	int nRating = nData * 4;
	Npc[m_nIndex].m_CurrentAttackRating += nRating;
	
	int nDefence = nData / 4;
	Npc[m_nIndex].m_CurrentDefend += nDefence;
	
	SetNpcPhysicsDamage();
	
}


//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟侥变当前锟斤拷锟斤拷(锟斤拷 nData 小锟斤拷 0 时锟斤拷锟斤拷锟斤拷)  锟斤拷//锟斤拷锟接碉拷前锟斤拷锟斤拷 锟斤拷锟斤拷锟斤拷值
//-------------------------------------------------------------------------
void	KPlayer::ChangeCurVitality(int nData)	    //状态
{
/*	if (nData + m_nAttributePoint < 0)
return;
	*/
	m_nCurVitality += nData;  //锟解功锟斤拷锟接讹拷锟劫碉拷
	
	Npc[m_nIndex].AddCurLifeMax(PlayerSet.m_cLevelAdd.GetLifePerVitality(Npc[m_nIndex].m_Series) * nData);
	Npc[m_nIndex].AddCurStaminaMax(PlayerSet.m_cLevelAdd.GetStaminaPerVitality(Npc[m_nIndex].m_Series) * nData);	//锟斤拷锟斤拷
	
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟侥变当前锟斤拷锟斤拷(锟斤拷 nData 小锟斤拷 0 时锟斤拷锟斤拷锟斤拷) 锟节癸拷
//-------------------------------------------------------------------------
void	KPlayer::ChangeCurEngergy(int nData)
{
/*	if (m_nAttributePoint + nData < 0)
return;
	*/
	m_nCurEngergy += nData;
	
	Npc[m_nIndex].AddCurManaMax(PlayerSet.m_cLevelAdd.GetManaPerEnergy(Npc[m_nIndex].m_Series) * nData);

	SetNpcPhysicsDamage();
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟接伙拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::AddBaseLucky(int nData)
{
	m_nLucky += nData;
	CalcCurLucky();
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟缴碉拷前锟斤拷锟斤拷锟斤拷锟斤拷锟接pc锟斤拷锟斤拷锟斤拷锟剿猴拷(PhysicsDamage)---锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟剿猴拷为锟斤拷锟斤拷---锟斤拷装锟角碉拷锟斤拷
//-------------------------------------------------------------------------
//Cong thuc tinh dame tang noi cong len luc tay
/*void	KPlayer::SetNpcPhysicsDamage()
{
	int		nMinDamage=0, nMaxDamage=0,mLeftskillidex=0;

	        m_ItemList.GetWeaponDamage(&nMinDamage, &nMaxDamage);  //锟斤拷取锟斤拷锟斤拷锟侥伙拷锟斤拷锟剿猴拷

	        mLeftskillidex=GetLeftSkill();                         //锟斤拷锟斤拷锟斤拷锟?

		KSkill * pOrdinSkill = (KSkill *) g_SkillManager.GetSkill(mLeftskillidex,1);

		if (!pOrdinSkill) 
            return;

	if (m_ItemList.GetWeaponType() == equip_meleeweapon)	
	{// (锟斤拷前装锟斤拷锟角斤拷锟斤拷锟斤拷锟斤拷)锟斤拷锟斤拷锟斤拷锟斤拷
	  //nMinDamage = nMinDamage * (m_nCurStrength + STRENGTH_SET_DAMAGE_VALUE) / STRENGTH_SET_DAMAGE_VALUE;
	  //  nMaxDamage = nMaxDamage * (m_nCurStrength + STRENGTH_SET_DAMAGE_VALUE) / STRENGTH_SET_DAMAGE_VALUE;
	  //
		if (Npc[m_nIndex].m_Series==0)
		{//锟斤拷系
		   nMinDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
		   nMaxDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
		}
		else if (Npc[m_nIndex].m_Series==1) 
		{//木系
			if (m_ItemList.GetWeaponParticular()==1 && !pOrdinSkill->IsMagic())
			{//锟斤拷锟斤拷锟斤拷锟斤拷堑锟斤拷锟斤拷幕锟? 锟斤拷锟角硷拷锟斤拷锟斤拷
			   
			   nMinDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
		       nMaxDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
			}
			else
			{//锟斤拷锟节癸拷 锟斤拷锟接癸拷锟斤拷
				nMinDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
		        nMaxDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
			}
		}
		else if (Npc[m_nIndex].m_Series==2)
		{//水系
			if ((m_ItemList.GetWeaponParticular()==1 || m_ItemList.GetWeaponParticular()==0) && !pOrdinSkill->IsMagic())
			{//锟斤拷锟斤拷锟斤拷锟斤拷堑锟斤拷锟? 锟斤拷 锟斤拷锟侥伙拷 锟斤拷锟角硷拷锟斤拷锟斤拷
				nMinDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
				nMaxDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
			}
			else
			{//锟斤拷锟节癸拷 锟斤拷锟接癸拷锟斤拷
				nMinDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
				nMaxDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
			}
		}
		else if (Npc[m_nIndex].m_Series==3)
		{//锟斤拷系
			if ((m_ItemList.GetWeaponParticular()==2 || m_ItemList.GetWeaponParticular()==3) && !pOrdinSkill->IsMagic())
			{//锟斤拷锟斤拷锟斤拷锟斤拷枪锟斤拷锟? 锟斤拷 枪锟侥伙拷 锟斤拷锟角硷拷锟斤拷锟斤拷
				nMinDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
				nMaxDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
			}
			else
			{//锟斤拷锟节癸拷 锟斤拷锟接癸拷锟斤拷
				nMinDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
				nMaxDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
			}
		}
		else if (Npc[m_nIndex].m_Series==4)
		{//锟斤拷系
			if ((m_ItemList.GetWeaponParticular()==0 || m_ItemList.GetWeaponParticular()==1) && !pOrdinSkill->IsMagic())
			{//锟斤拷锟斤拷锟斤拷锟斤拷墙锟? 锟斤拷 锟斤拷锟斤拷锟侥伙拷 锟斤拷锟角硷拷锟斤拷锟斤拷
				nMinDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
				nMaxDamage += m_nCurStrength/STRENGTH_SET_DAMAGE_VALUE;
			}
			else
			{//锟斤拷锟节癸拷 锟斤拷锟接癸拷锟斤拷
				nMinDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
				nMaxDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
			}
		}

		Npc[m_nIndex].SetPhysicsDamage(nMinDamage,nMaxDamage);
	}
	else if (m_ItemList.GetWeaponType() == equip_rangeweapon)	
	{// (锟斤拷前装锟斤拷锟斤拷远锟斤拷锟斤拷锟斤拷)锟斤拷锟斤拷(锟斤拷)
	     //nMinDamage = nMinDamage * (m_nCurDexterity + DEXTERITY_SET_DAMAGE_VALUE) / DEXTERITY_SET_DAMAGE_VALUE;
	     // nMaxDamage = nMaxDamage * (m_nCurDexterity + DEXTERITY_SET_DAMAGE_VALUE) / DEXTERITY_SET_DAMAGE_VALUE;
		 //
		if (!pOrdinSkill->IsMagic())
		{//锟斤拷锟斤拷锟斤拷夤?
			nMinDamage += m_nCurDexterity/DEXTERITY_SET_DAMAGE_VALUE;
			nMaxDamage += m_nCurDexterity/DEXTERITY_SET_DAMAGE_VALUE;
		}
		else
		{//锟节癸拷锟斤拷锟节癸拷
			nMinDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
			nMaxDamage += m_nCurEngergy/STRENGTH_SET_DAMAGE_VALUE;
		}

		Npc[m_nIndex].SetPhysicsDamage(nMinDamage,nMaxDamage);
	
	}
	else
	{//锟斤拷锟斤拷 
		Npc[m_nIndex].SetPhysicsDamage(nMinDamage,nMaxDamage);
	}
}
*/
/*
void	KPlayer::SetNpcPhysicsDamage()
{
	int		nMinDamage = 0, nMaxDamage = 0, mLeftskillidex = 0;

	mLeftskillidex = GetLeftSkill();                         //×ó¼ü¼¼ÄÜ
	KSkill* pOrdinSkill = (KSkill*)g_SkillManager.GetSkill(mLeftskillidex, 1);
	if (!pOrdinSkill)
		return;

	if (pOrdinSkill->IsMagic())
	{// noi cong
		if (Npc[m_nIndex].m_Series == 1)
		{// he moc
			//if (m_cFaction.m_nCurFaction == 2)
			if (m_ItemList.GetWeaponType() == equip_rangeweapon)	//vu khi danh xa
			{ // duong mon
				nMinDamage += (6 * m_nCurEngergy);
				nMaxDamage += (6 * m_nCurEngergy);
			}
		}
		else
		{// he khac
			nMinDamage += m_nCurEngergy;
			nMaxDamage += m_nCurEngergy;
		} 
	}
	else
	{ // ngoai cong
		m_ItemList.GetWeaponDamage(&nMinDamage, &nMaxDamage); // STVL(min/max) cua vu khi
		int nPoint = m_ItemList.GetWeaponPhysicDamagePoint(); // STVL diem cua vu khi
		nMinDamage += nPoint;
		nMaxDamage += nPoint;

		//if (m_cFaction.m_nCurFaction == 2)
		if (m_ItemList.GetWeaponType() == equip_rangeweapon)	//vu khi danh xa
		{ // duong mon -> Than Phap / 5
			nMinDamage += m_nCurDexterity / DEXTERITY_SET_DAMAGE_VALUE;
			nMaxDamage += m_nCurDexterity / DEXTERITY_SET_DAMAGE_VALUE;
		}
		else
		{ // suc manh / 5
			nMinDamage += m_nCurStrength / STRENGTH_SET_DAMAGE_VALUE;
			nMaxDamage += m_nCurStrength / STRENGTH_SET_DAMAGE_VALUE;
		}
	}
	Npc[m_nIndex].SetPhysicsDamage(nMinDamage, nMaxDamage);
}
*/

void	KPlayer::SetNpcPhysicsDamage()
{
	int		nMinDamage = 0, nMaxDamage = 0, mLeftskillidex = 0;

	mLeftskillidex = GetLeftSkill();                         //×ó¼ü¼¼ÄÜ
	KSkill* pOrdinSkill = (KSkill*)g_SkillManager.GetSkill(mLeftskillidex, 1);
	if (!pOrdinSkill)
		return;

	if (pOrdinSkill->IsMagic())
	{// noi cong
		if (Npc[m_nIndex].m_Series == 1)
		{// he moc
			//if (m_cFaction.m_nCurFaction == 2)
			if (m_ItemList.GetWeaponType() == equip_rangeweapon)	//vu khi danh xa
			{ // duong mon
				nMinDamage += (6 * m_nCurEngergy);
				nMaxDamage += (6 * m_nCurEngergy);
			}
		}
		else
		{// he khac
			nMinDamage += m_nCurEngergy;
			nMaxDamage += m_nCurEngergy;
		} 
		Npc[m_nIndex].SetPhysicsDamage(nMinDamage, nMaxDamage);		
	}
	else
	{ // ngoai cong
		m_ItemList.GetWeaponDamage(&nMinDamage, &nMaxDamage); // STVL(min/max) cua vu khi
		if (m_ItemList.GetWeaponType() == equip_meleeweapon)	// vu khi danh gan
		{
			nMinDamage += m_nCurStrength / STRENGTH_SET_DAMAGE_VALUE;
			nMaxDamage += m_nCurStrength / STRENGTH_SET_DAMAGE_VALUE;
			Npc[m_nIndex].SetPhysicsDamage(nMinDamage, nMaxDamage);
		}
		//if (m_cFaction.m_nCurFaction == 2)
		else if (m_ItemList.GetWeaponType() == equip_rangeweapon)	//vu khi danh xa 
		{ // duong mon -> Than Phap / 5
			nMinDamage += m_nCurDexterity / DEXTERITY_SET_DAMAGE_VALUE;
			nMaxDamage += m_nCurDexterity / DEXTERITY_SET_DAMAGE_VALUE;
			Npc[m_nIndex].SetPhysicsDamage(nMinDamage, nMaxDamage);
		}
		else
			Npc[m_nIndex].SetPhysicsDamage(nMinDamage, nMaxDamage);
	}
}










//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟缴碉拷前锟斤拷锟捷硷拷锟斤拷锟接pc锟侥癸拷锟斤拷锟斤拷锟斤拷锟斤拷(AttackRating)
//-------------------------------------------------------------------------
void	KPlayer::SetNpcAttackRating()
{
	int		nRating;
	
	nRating = m_nDexterity * 4 - 28;
	Npc[m_nIndex].SetBaseAttackRating(nRating);
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟缴碉拷前锟斤拷锟捷硷拷锟斤拷锟接pc锟侥凤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::SetNpcDefence()
{
	int		nDefence;
	
	nDefence = m_nDexterity / 4;
	Npc[m_nIndex].SetBaseDefence(nDefence);
}

/*
#ifdef _SERVER
//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟缴碉拷前锟斤拷锟捷硷拷锟斤拷锟接pc锟斤拷锟斤拷锟斤拷锟劫讹拷
//-------------------------------------------------------------------------
void	KPlayer::SetNpcWalkSpeed()
{
int		nSpeed;
nSpeed = BASE_WALK_SPEED * (m_nCurDexterity + 320) / 320;
Npc[m_nIndex].SetBaseWalkSpeed(nSpeed);
}
#endif
*/

/*
#ifdef _SERVER
//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟缴碉拷前锟斤拷锟捷硷拷锟斤拷锟接pc锟斤拷锟杰诧拷锟劫讹拷
//-------------------------------------------------------------------------
void	KPlayer::SetNpcRunSpeed()
{
int		nSpeed;
nSpeed = BASE_RUN_SPEED * (m_nCurDexterity + 320) / 320;
Npc[m_nIndex].SetBaseRunSpeed(nSpeed);
}
#endif
*/

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷直锟斤拷锟斤拷锟接撅拷锟斤拷值锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::DirectAddExp(int nExp)
{

	if (nExp == 0 || Npc[m_nIndex].m_Level >= MAX_LEVEL)
		return;
	
    int nMaxLevel=1000;
       g_GameSetTing.GetInteger("ServerConfig","PlayerMaxLevel",1000,&nMaxLevel);

     if (Npc[m_nIndex].m_Level>=nMaxLevel)
		 return;

	m_nExp += nExp;
 
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟揭伙拷锟?
//-------------------------------------------------------------------------
void	KPlayer::LevelUp()
{
	m_nExp = 0;

	if (Npc[m_nIndex].m_Level >= MAX_LEVEL)
		return;

	Npc[m_nIndex].m_Level++;

	m_nNextLevelExp = PlayerSet.m_cLevelAdd.GetLevelExp(Npc[m_nIndex].m_Level);
	
	// -------------------------- 锟饺硷拷锟斤拷锟斤拷时锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷 ----------------------
	// 锟斤拷锟斤拷未锟斤拷锟斤拷锟斤拷锟皆碉拷
	m_nAttributePoint += PLAYER_LEVEL_ADD_ATTRIBUTE;   //一锟斤拷锟斤拷锟斤拷5锟斤拷锟斤拷锟斤拷
	// 锟斤拷锟斤拷未锟斤拷锟戒技锟杰碉拷
	m_nSkillPoint     += PLAYER_LEVEL_ADD_SKILL;       //一锟斤拷锟斤拷锟斤拷1锟姐技锟杰碉拷
	
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷影锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷锟斤拷锟截ｏ拷锟饺硷拷锟斤拷锟斤拷锟皆点，影锟届当前锟斤拷锟斤拷锟斤拷锟街碉拷锟斤拷锟斤拷兀锟阶帮拷锟斤拷锟斤拷锟斤拷堋锟揭╋拷铮拷锟绞憋拷锟斤拷锟?
	LevelAddBaseLifeMax();
	LevelAddBaseStaminaMax();
	LevelAddBaseManaMax();
	// Npc[m_nIndex].ResetLifeReplenish();
	
	// 锟斤拷锟斤拷锟斤拷挚锟斤拷缘谋浠? 锟金、憋拷锟斤拷锟斤拷锟斤拷锟界、锟斤拷锟斤拷  原始
	Npc[m_nIndex].m_FireResist				= PlayerSet.m_cLevelAdd.GetFireResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentFireResist		= Npc[m_nIndex].m_FireResist;
	Npc[m_nIndex].m_ColdResist				= PlayerSet.m_cLevelAdd.GetColdResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentColdResist		= Npc[m_nIndex].m_ColdResist;
	Npc[m_nIndex].m_PoisonResist			= PlayerSet.m_cLevelAdd.GetPoisonResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentPoisonResist		= Npc[m_nIndex].m_PoisonResist;
	Npc[m_nIndex].m_LightResist				= PlayerSet.m_cLevelAdd.GetLightResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentLightResist		= Npc[m_nIndex].m_LightResist;
	Npc[m_nIndex].m_PhysicsResist			= PlayerSet.m_cLevelAdd.GetPhysicsResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentPhysicsResist	= Npc[m_nIndex].m_PhysicsResist;

	/*Npc[m_nIndex].m_FireResistMax			= BASE_FIRE_RESIST_MAX;
	Npc[m_nIndex].m_ColdResistMax			= BASE_COLD_RESIST_MAX;
	Npc[m_nIndex].m_PoisonResistMax			= BASE_POISON_RESIST_MAX;
	Npc[m_nIndex].m_LightResistMax			= BASE_LIGHT_RESIST_MAX;
	Npc[m_nIndex].m_PhysicsResistMax		= BASE_PHYSICS_RESIST_MAX;*///Old code

	//-------New code read from config
	int resistMax = 0;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_FIRE_RESIST_MAX", BASE_FIRE_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_FireResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_COLD_RESIST_MAX", BASE_COLD_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_ColdResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_POISON_RESIST_MAX", BASE_POISON_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_PoisonResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_LIGHT_RESIST_MAX", BASE_LIGHT_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_LightResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_PHYSICS_RESIST_MAX", BASE_PHYSICS_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_PhysicsResistMax = resistMax;
	//-------
/*
	Npc[m_nIndex].m_CurrentFireResistMax	= Npc[m_nIndex].m_FireResistMax;
	Npc[m_nIndex].m_CurrentColdResistMax	= Npc[m_nIndex].m_ColdResistMax;
	Npc[m_nIndex].m_CurrentPoisonResistMax	= Npc[m_nIndex].m_PoisonResistMax;
	Npc[m_nIndex].m_CurrentLightResistMax	= Npc[m_nIndex].m_LightResistMax;
	Npc[m_nIndex].m_CurrentPhysicsResistMax	= Npc[m_nIndex].m_PhysicsResistMax;
*/
	int nOldCurCamp = Npc[m_nIndex].m_CurrentCamp;
	// 锟斤拷锟斤拷装锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷息锟斤拷锟铰碉拷前锟斤拷锟斤拷
	this->UpdataCurData();
	SetNpcPhysicsDamage();
	Npc[m_nIndex].m_CurrentCamp = nOldCurCamp;
	
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷锟斤拷
	Npc[m_nIndex].m_CurrentLife = Npc[m_nIndex].m_CurrentLifeMax;
	Npc[m_nIndex].m_CurrentStamina = Npc[m_nIndex].m_CurrentStaminaMax;
	Npc[m_nIndex].m_CurrentMana = Npc[m_nIndex].m_CurrentManaMax;
}

// 同锟斤拷锟酵伙拷锟斤拷锟斤拷锟斤拷状态锟斤拷锟杰碉拷锟斤拷锟斤拷
void	KPlayer::UpdataCurData(int nIsLoign,int nUnEquip) //锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷圆锟斤拷锟?
{
	if (m_nIndex <= 0 || m_nIndex >= MAX_NPC)
		return;

	for (int j = 0 ; j< MAX_NPCSKILL;j++)
	{
		int nAdd = 	Npc[m_nIndex].m_SkillList.GetAddPoint(j); //锟斤拷取锟斤拷位锟矫的讹拷锟解技锟杰碉拷
		if (nAdd > 0)
		{
			nAdd = -nAdd;  //锟斤拷锟节革拷锟斤拷
			Npc[m_nIndex].m_SkillList.QeuipAddPoint(j,nAdd); //锟斤拷锟矫革拷位锟矫硷拷锟杰碉拷为实锟绞硷拷锟杰碉拷
		}

		Npc[m_nIndex].m_SkillList.m_Skills[j].mAddPoint = 0;
		Npc[m_nIndex].m_SkillList.m_Skills[j].EnChance = 0;  // 锟斤拷锟杰的加筹拷
		Npc[m_nIndex].m_SkillList.m_Skills[j].nTempEnChance = 0;  // 锟斤拷锟杰的加筹拷
	}

	ZeroMemory(&Npc[m_nIndex].m_CurrentPhysicsMagicDamageP, sizeof(KMagicAttrib));
	ZeroMemory(&Npc[m_nIndex].m_CurrentPhysicsMagicDamageV, sizeof(KMagicAttrib));

	int nCurbei=0; //,nFomoidx=Npc[m_nIndex].GetCurFuMoIdx()
	
	/*if 	(nFomoidx>-1)
	{
		if (Npc[m_nIndex].GetCurFoMoSkllLevel(nFomoidx)>=5) //锟斤拷取锟今将碉拷前锟侥等硷拷
		{
			nCurbei=Npc[m_nIndex].GetCurFoMoSkllLevel(nFomoidx)/5;
		}
	} */

	Npc[m_nIndex].m_CurrentLifeMax		= Npc[m_nIndex].m_LifeMax*(100+/*m_cReBorn.GetReBornNum()**/m_cReBorn.GetReBornLifeMaxVal()+nCurbei*50)/100;
	//;Npc[m_nIndex].TakeTrader(Npc[m_nIndex].m_LifeMax*(100+m_cReBorn.GetReBornNum()*50+nCurbei*50),100);
	//Npc[m_nIndex].m_LifeMax*(100+m_cReBorn.GetReBornNum()*50+nCurbei*50)/100;
	Npc[m_nIndex].m_CurrentManaMax		= Npc[m_nIndex].m_ManaMax*(100+/*m_cReBorn.GetReBornNum()**/m_cReBorn.GetReBornLifeMaxVal()+nCurbei*50)/100;
	//Npc[m_nIndex].TakeTrader(Npc[m_nIndex].m_ManaMax*(100+m_cReBorn.GetReBornNum()*50+nCurbei*50),100);
	//Npc[m_nIndex].m_ManaMax*(100+m_cReBorn.GetReBornNum()*50+nCurbei*50)/100;
	Npc[m_nIndex].m_CurrentStaminaMax	= Npc[m_nIndex].m_StaminaMax;
	Npc[m_nIndex].m_CurrentAttackRating	= Npc[m_nIndex].m_AttackRating;
	Npc[m_nIndex].m_CurrentAttackSpeed	= Npc[m_nIndex].m_AttackSpeed;
	Npc[m_nIndex].m_CurrentCastSpeed	= Npc[m_nIndex].m_CastSpeed;
    Npc[m_nIndex].m_CurrentRunSpeed	    = Npc[m_nIndex].m_RunSpeed; 
	Npc[m_nIndex].m_CurrentJumpSpeed	= Npc[m_nIndex].m_JumpSpeed;
	Npc[m_nIndex].m_CurrentVisionRadius	= Npc[m_nIndex].m_VisionRadius;
	Npc[m_nIndex].m_CurrentWalkSpeed	= Npc[m_nIndex].m_WalkSpeed;
	Npc[m_nIndex].m_CurrentNuQiMax		= Npc[m_nIndex].m_NuqiMax;//怒锟斤拷
	m_nCurStrength						= m_nStrength;
	m_nCurDexterity						= m_nDexterity;
	m_nCurVitality						= m_nVitality;
	m_nCurEngergy						= m_nEngergy;
	m_nCurLucky							= m_nLucky;

	m_nTempLucky_p                      = 0;

	Npc[m_nIndex].m_TempFireResist = 0;	        // Npc锟侥碉拷前锟斤拷锟斤拷
	Npc[m_nIndex].m_TempColdResist = 0;	        // Npc锟侥碉拷前锟斤拷锟斤拷锟斤拷
	Npc[m_nIndex].m_TempPoisonResist = 0;	    // Npc锟侥碉拷前锟斤拷锟斤拷锟斤拷
	Npc[m_nIndex].m_TempLightResist = 0;	    // Npc锟侥碉拷前锟界抗锟斤拷
	Npc[m_nIndex].m_TempPhysicsResist = 0;	    // Npc锟侥碉拷前锟斤拷锟斤拷锟斤拷
	Npc[m_nIndex].m_CurrentHitNpcRecover = 0;
	Npc[m_nIndex].m_CurrentHitRank       = 0;

	Npc[m_nIndex].m_CurrentColdResist	= Npc[m_nIndex].m_ColdResist;  //原始锟侥凤拷锟斤拷
	Npc[m_nIndex].m_CurrentDefend		= Npc[m_nIndex].m_Defend;

	Npc[m_nIndex].m_CurrentFireResist	= Npc[m_nIndex].m_FireResist;
	Npc[m_nIndex].m_CurrentLifeReplenish= Npc[m_nIndex].m_LifeReplenish;
	Npc[m_nIndex].m_CurrentLifeReplenish_p	= 0;
	Npc[m_nIndex].m_CurrentManaReplenish_p  = 0;
	Npc[m_nIndex].m_CurrentHitRecover	= Npc[m_nIndex].m_HitRecover;  //Npc锟斤拷锟斤拷锟剿讹拷锟斤拷时锟斤拷
	Npc[m_nIndex].m_CurrentLightResist	= Npc[m_nIndex].m_LightResist;
	Npc[m_nIndex].m_CurrentManaReplenish= Npc[m_nIndex].m_ManaReplenish;
	Npc[m_nIndex].m_CurrentPhysicsResist= Npc[m_nIndex].m_PhysicsResist;
	Npc[m_nIndex].m_CurrentPoisonResist	= Npc[m_nIndex].m_PoisonResist;
	Npc[m_nIndex].m_CurrentStaminaGain	= Npc[m_nIndex].m_StaminaGain;
	Npc[m_nIndex].m_CurrentStaminaLoss	= Npc[m_nIndex].m_StaminaLoss;

	//SetBaseSpeedAndRadius();
	ZeroMemory(&Npc[m_nIndex].m_CurrentMagicColdDamage, sizeof(KMagicAttrib));
//	ZeroMemory(&Npc[m_nIndex].m_CurrentColdDamage, sizeof(KMagicAttrib));
	Npc[m_nIndex].m_CurrentColdEnhance	= 0;

	Npc[m_nIndex].m_CurrentColdResistMax	= BASE_FANGYU_ALL_MAX+/*m_cReBorn.GetReBornNum()**/m_cReBorn.GetReBornFanYuMaxVal();//Npc[m_nIndex].m_ColdResistMax;
	Npc[m_nIndex].m_CurrentFireResistMax    = BASE_FANGYU_ALL_MAX+/*m_cReBorn.GetReBornNum()**/m_cReBorn.GetReBornFanYuMaxVal();
	Npc[m_nIndex].m_CurrentLightResistMax   = BASE_FANGYU_ALL_MAX+/*m_cReBorn.GetReBornNum()**/m_cReBorn.GetReBornFanYuMaxVal();//Npc[m_nIndex].m_LightResistMax;
	Npc[m_nIndex].m_CurrentPhysicsResistMax	= BASE_FANGYU_ALL_MAX+/*m_cReBorn.GetReBornNum()**/m_cReBorn.GetReBornFanYuMaxVal();//Npc[m_nIndex].m_PhysicsResistMax;
	Npc[m_nIndex].m_CurrentPoisonResistMax	= BASE_FANGYU_ALL_MAX+/*m_cReBorn.GetReBornNum()**/m_cReBorn.GetReBornFanYuMaxVal();//Npc[m_nIndex].m_PoisonResistMax;

	Npc[m_nIndex].m_CurrentDamage2Mana	= 0;
	Npc[m_nIndex].m_CurrentDamageReduce	= 0;
	Npc[m_nIndex].m_CurrentDeadlyStrike	= 0;
//	Npc[m_nIndex].m_CurrentElementDamageReduce = 0;
	ZeroMemory(&Npc[m_nIndex].m_CurrentMagicFireDamage, sizeof(KMagicAttrib));
//	ZeroMemory(&Npc[m_nIndex].m_CurrentFireDamage, sizeof(KMagicAttrib));
	Npc[m_nIndex].m_CurrentFireEnhance	= 0;
	
	Npc[m_nIndex].m_CurrentHandEnhance	= 0;
	Npc[m_nIndex].m_CurrentKnockBack	= 0;
	Npc[m_nIndex].m_CurrentLifeStolen	= 0;
	ZeroMemory(&Npc[m_nIndex].m_CurrentMagicLightDamage, sizeof(KMagicAttrib));
//	ZeroMemory(&Npc[m_nIndex].m_CurrentLightDamage, sizeof(KMagicAttrib));
//	ZeroMemory(&Npc[m_nIndex].m_WaiPhysicsDamage, sizeof(KMagicAttrib));
	Npc[m_nIndex].m_CurrentLightEnhance	= 0;
	Npc[m_nIndex].m_CurrentPoisonTime=0;

//	Npc[m_nIndex].m_CurrentManaPerEnemy	= 0;
	Npc[m_nIndex].m_CurrentManaStolen	= 0;
	Npc[m_nIndex].m_CurrentMeleeDmgRet	= 0;        // 锟斤拷锟教凤拷锟斤拷
	Npc[m_nIndex].m_CurrentHulueMeleeDmgRet=0;      // 锟斤拷锟皆斤拷锟教凤拷锟斤拷锟斤拷锟劫点、
   	Npc[m_nIndex].m_CurrentHulueRangeDmgRet=0;      // 锟斤拷锟斤拷远锟教程凤拷锟斤拷锟斤拷锟劫点、
	Npc[m_nIndex].m_CurrentMeleeDmgRetPercent = 0;  // 锟斤拷锟教凤拷锟斤拷锟劫分憋拷
	Npc[m_nIndex].m_CurrentTempSpeed=0;
	ZeroMemory(&Npc[m_nIndex].m_CurrentMeleeEnhance, sizeof(Npc[m_nIndex].m_CurrentMeleeEnhance));

//	Npc[m_nIndex].m_CurrentPiercePercent	= 0;
	ZeroMemory(&Npc[m_nIndex].m_CurrentMagicPoisonDamage, sizeof(KMagicAttrib));
//	ZeroMemory(&Npc[m_nIndex].m_CurrentPoisonDamage, sizeof(KMagicAttrib));
	Npc[m_nIndex].m_CurrentPoisonEnhance	= 0;

	Npc[m_nIndex].m_CurrentRangeDmgRet	= 0;         //远锟教凤拷锟斤拷
	Npc[m_nIndex].m_CurrentRangeDmgRetPercent	= 0; //远锟教凤拷锟斤拷锟劫分憋拷
	Npc[m_nIndex].m_CurrentRangeEnhance	= 0;
	Npc[m_nIndex].m_CurrentSlowMissle	= 0;         //锟接碉拷锟斤拷锟斤拷
	Npc[m_nIndex].m_CurrentStaminaStolen	= 0;
	Npc[m_nIndex].m_CurrentAddPhysicsDamage = 0;      //锟解功锟秸碉拷
	m_nUpExp							= 0;
	Npc[m_nIndex].m_CurrentUpExp        = 0;
	Npc[m_nIndex].m_CurrentFreezeTimeReducePercent = 0;
	Npc[m_nIndex].m_CurrentPoisonTimeReducePercent = 0;
	Npc[m_nIndex].m_EnemyPoisonTimeReducePercent   = 0;
	Npc[m_nIndex].m_CurrentStunTimeReducePercent = 0;
	Npc[m_nIndex].m_EnemyStunTimeReducePercent   = 0;
	Npc[m_nIndex].m_CurrentSerisesEnhance = 0;
	Npc[m_nIndex].m_CurrentDamageReduce = 0;
	Npc[m_nIndex].m_CurrentdanggeRate = 0;  //锟斤拷锟斤拷
	Npc[m_nIndex].m_CurrentzhongjiRate = 0; //锟截伙拷
	 Npc[m_nIndex].m_CurrentcjdanggeRate	= 0;               //锟斤拷獾碉拷锟?
	 Npc[m_nIndex].m_CurrentcjzhongjiRate	= 0;               //锟斤拷锟斤拷鼗锟?
	 Npc[m_nIndex].m_Currentsorbdamage	= 0;                   //锟斤拷锟斤拷锟剿猴拷
	 Npc[m_nIndex].m_Currentsorbdamage_v=0;
	 Npc[m_nIndex].m_Currenadddamagev   = 0;
	 Npc[m_nIndex].m_Currenadddamagep   = 0;
	 Npc[m_nIndex].m_Currentpoisonres	= 0;                   //=锟斤拷锟皆对凤拷锟斤拷锟斤拷:#d1-%
	 Npc[m_nIndex].m_Currentfireres	= 0;                       //=锟斤拷锟皆对凤拷锟斤拷锟?:#d1-%
	 Npc[m_nIndex].m_Currentlightingres	= 0;                   //=锟斤拷锟皆对凤拷锟阶凤拷:#d1-%
	 Npc[m_nIndex].m_Currentphysicsres	= 0;                   //=锟斤拷锟皆对凤拷锟秸凤拷:#d1-%
	 Npc[m_nIndex].m_Currentcoldres	= 0;                       //=锟斤拷锟皆对凤拷锟斤拷锟斤拷:#d1-%
	 Npc[m_nIndex].m_Currentallres	= 0; 
	 Npc[m_nIndex].m_Currentnopkvalue	= 0;                   //=锟斤拷锟斤拷锟斤拷PK值锟斤拷锟斤拷:#d1+%
	 Npc[m_nIndex].m_Currentbossdamage	= 0;                   //=锟皆黄斤拷boss锟斤拷锟斤拷锟剿猴拷<color=orange>#d1+%<color>
	 Npc[m_nIndex].m_Currentelementsenhance	= 0;               //=锟斤拷锟斤拷强锟斤拷值锟斤拷#d1-锟姐。强锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷械目锟斤拷锟叫э拷锟?
     Npc[m_nIndex].m_Currentelementsresist	= 0;               //=锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷#d1-锟姐。锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷械目锟斤拷锟叫э拷锟?
	 Npc[m_nIndex].m_Currentskillenhance=0;                    //锟斤拷锟杰的加筹拷
	  //ZeroMemory(Npc[m_nIndex].m_CurrentSkillEnhance,sizeof(Npc[m_nIndex].m_CurrentSkillEnhance));

	 //std::_EnhanceInfo::iterator it;
	 /*typedef std::map<INT, CEnhanceInfo>::iterator it;
	 for( it = Npc[m_nIndex].nEnhanceInfo.begin(); it != Npc[m_nIndex].nEnhanceInfo.end(); ++it)
	 {
		 it->second.nSkillIdx = 0;
		 it->second.nEnhance = 0;
	 }*/
	 Npc[m_nIndex].nEnhanceInfo.clear();
	 Npc[m_nIndex].m_CurrentFullManaskillenhance=0;
	 Npc[m_nIndex].m_CurrentautoReviverate=0;                  //锟斤拷锟斤拷锟斤拷锟?
	 Npc[m_nIndex].m_CurrentAddPhysicsDamageP= 0;     // 锟斤拷前锟斤拷锟斤拷锟斤拷锟秸百分憋拷
	 Npc[m_nIndex].m_CurrentAddFireDamagev= 0;        // 锟斤拷前锟斤拷锟斤拷锟斤拷锟斤拷
	 Npc[m_nIndex].m_CurrentAddColdDamagev= 0;        // 锟斤拷前锟斤拷锟斤拷锟斤拷锟斤拷锟? 
	 Npc[m_nIndex].m_CurrentAddLighDamagev= 0;        // 锟斤拷前锟斤拷锟斤拷锟斤拷锟阶碉拷
	 Npc[m_nIndex].m_CurrentAddPoisonDamagev= 0;      // 锟斤拷前锟斤拷锟斤拷锟解毒锟斤拷
	 Npc[m_nIndex].m_CurrentAddmagicphysicsDamage= 0; // 锟斤拷前锟斤拷锟斤拷锟斤拷锟秸碉拷
	 Npc[m_nIndex].m_CurrentAddmagicphysicsDamageP= 0;// 锟斤拷前锟斤拷锟斤拷锟斤拷锟秸百分憋拷
	 Npc[m_nIndex].m_CurrentAddmagicColdDamagicv= 0;  // 锟斤拷前锟斤拷锟斤拷锟节憋拷锟斤拷
	 Npc[m_nIndex].m_CurrentAddmagicFireDamagicv= 0;  // 锟斤拷前锟斤拷锟斤拷锟节伙拷锟?  
	 Npc[m_nIndex].m_CurrentAddmagicLightDamagicv= 0; // 锟斤拷前锟斤拷锟斤拷锟斤拷锟阶碉拷
     Npc[m_nIndex].m_CurrentAddmagicPoisonDamagicv= 0;// 锟斤拷前锟斤拷锟斤拷锟节讹拷锟斤拷
	 Npc[m_nIndex].m_CurrentPoisondamagereturnV=0;
	 Npc[m_nIndex].m_CurrentPoisondamagereturnP=0;
	 Npc[m_nIndex].m_Currentbaopoisondmax_p=0;
	 Npc[m_nIndex].m_CurrentReturnskillp=0;
	 Npc[m_nIndex].m_CurrentIgnoreskillp=0;
	 Npc[m_nIndex].m_CurrentReturnresp=0;
	 Npc[m_nIndex].m_CurrentCreatnpcv=0;
	 Npc[m_nIndex].m_CurrentAllJiHuo=0; //锟角凤拷全锟斤拷锟斤拷
	 Npc[m_nIndex].m_CurrentCreatStatus=0;
	 Npc[m_nIndex].m_CurrentAttackRatingEnhancep=0;
	 Npc[m_nIndex].m_CurrentAttackRatingEnhancev=0;
	 Npc[m_nIndex].m_CurrentIgnorenAttacRating  =0;
	 Npc[m_nIndex].m_Me2metaldamage_p=0;              //=锟皆斤拷系锟剿猴拷锟斤拷锟接ｏ拷#d1+%
	 Npc[m_nIndex].m_Metal2medamage_p=0;              //=锟斤拷锟斤拷锟斤拷锟皆斤拷系锟斤拷锟剿猴拷锟斤拷#d1-%
	 Npc[m_nIndex].m_Me2wooddamage_p=0;              //=锟斤拷木系锟剿猴拷锟斤拷锟接ｏ拷#d1+%
	 Npc[m_nIndex].m_Wood2medamage_p=0;              //=锟斤拷锟斤拷锟斤拷锟斤拷木系锟斤拷锟剿猴拷锟斤拷#d1-%
	 Npc[m_nIndex].m_Me2waterdamage_p=0;              //=锟斤拷水系锟剿猴拷锟斤拷锟接ｏ拷#d1+%
	 Npc[m_nIndex].m_Water2medamage_p=0;              //=锟斤拷锟斤拷锟斤拷锟斤拷水系锟斤拷锟剿猴拷锟斤拷#d1-%
	 Npc[m_nIndex].m_Me2firedamage_p=0;              //=锟皆伙拷系锟剿猴拷锟斤拷锟接ｏ拷#d1+%
	 Npc[m_nIndex].m_Fire2medamage_p=0;              //=锟斤拷锟斤拷锟斤拷锟皆伙拷系锟斤拷锟剿猴拷锟斤拷#d1-%
	 Npc[m_nIndex].m_Me2earthdamage_p=0;              //=锟斤拷锟斤拷系锟剿猴拷锟斤拷锟接ｏ拷#d1+%
	 Npc[m_nIndex].m_Earth2medamage_p=0;              //=锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷系锟斤拷锟剿猴拷锟斤拷#d1-%
     Npc[m_nIndex].m_CurrentStunRank_p=0;
	 Npc[m_nIndex].m_Staticmagicshield_p=0;
	 Npc[m_nIndex].m_CurrentPiercePercent=0;
	 ReCalcEquip();         //锟斤拷锟铰硷拷锟斤拷锟斤拷锟较碉拷装锟斤拷
	 ReCalcState(nIsLoign); //锟斤拷锟铰硷拷锟姐技锟杰碉拷状态
}

void KPlayer::ReCalcEquip()
{
	//CCAssert(m_nIndex > 0 && m_nIndex < MAX_NPC,"");
	if (m_nIndex <=0 || m_nIndex >= MAX_NPC)
		return;
	
	for (int i = 0; i < itempart_num; ++i)
	{
		int nIdx = m_ItemList.m_EquipItem[i];
		if (!nIdx)
			continue;

		if (Item[nIdx].GetIsCanUse()==0)  //锟斤拷锟斤拷锟矫碉拷
		    continue;

		int nActive = m_ItemList.GetEquipEnhance(i);  //锟斤拷取锟斤拷锟斤拷锟斤拷锟斤拷锟?

		if (m_ItemList.m_bActiveSet)  //锟斤拷锟斤拷腔平锟斤拷锟阶帮拷锟斤拷锟斤拷 锟斤拷锟斤拷 全锟斤拷锟斤拷
		{
			nActive = 3;              //默锟较的黄斤拷锟斤拷锟斤拷锟斤拷
		}
//锟斤拷锟斤拷匹
		if (i != itempart_horse || Npc[m_nIndex].m_bRideHorse)  //锟斤拷锟斤拷锟斤拷牟锟轿? 锟斤拷 锟斤拷锟斤拷锟斤拷
		{
			int nActiveInfo[2];
			
			ZeroMemory(nActiveInfo,sizeof(nActiveInfo));
			
			if (Item[nIdx].IsBlue())
			{//锟斤拷锟斤拷锟斤拷锟阶?
				nActiveInfo[0] = 1;
				nActiveInfo[1] = Item[nIdx].GetIsWhere();
				
			} 
			else if  (Item[nIdx].IsPurple())
			{//锟斤拷锟斤拷锟斤拷锟阶?
				nActiveInfo[0] = 2;
				nActiveInfo[1] = Item[nIdx].GetIsWhere();
			} 
			else if  (Item[nIdx].IsGold())
			{//锟斤拷锟斤拷腔锟阶?
				nActiveInfo[0] = 3;
				nActiveInfo[1] = Item[nIdx].GetLevel();//锟饺硷拷
			} 
			else
			{
				nActiveInfo[0] = 0;
				nActiveInfo[1] = 0;
			}
			
			if (Item[nIdx].GetIsCanUse()==1)   //锟角匡拷锟斤拷使锟矫碉拷
			{     
			   Item[nIdx].ApplyMagicAttribToNPC(&Npc[m_nIndex], nActive,nActiveInfo);
			}
			else if (Item[nIdx].GetIsCanUse()==0 && Item[nIdx].GetGenre()==item_equip && Item[nIdx].GetDetailType()==equip_mask) 
			{//锟斤拷锟?
               Item[nIdx].ApplyMagicAttribToNPC(&Npc[m_nIndex], nActive,nActiveInfo);
			}

		}
	}
}

void KPlayer::ReCalcState(int nIsLoign)
{
	if (m_nIndex <=0 || m_nIndex >= MAX_NPC)
		return;
	
	Npc[m_nIndex].ReCalcStateEffect();        //锟斤拷锟斤拷状态效锟斤拷

	Npc[m_nIndex].m_SkillList.ReEnChance();   //锟斤拷锟矫加筹拷
	
	if (!nIsLoign)
	   Npc[m_nIndex].NpcNewInitJinMaiVal();   //锟斤拷锟矫撅拷锟斤拷状态  
	       
	Npc[m_nIndex].ReSkillEnhance(m_nLeftSkillID,1); //锟斤拷锟矫对癸拷锟斤拷锟斤拷锟杰的加筹拷!
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷统锟斤拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::AddLeadExp(int nExp)
{
	if (m_dwLeadLevel >= MAX_LEAD_LEVEL)
		return;
	if (Npc[m_nIndex].m_Doing == do_death || Npc[m_nIndex].m_Doing == do_revive)
		return;
	m_dwLeadExp += nExp;
	if (m_dwLeadExp >= (DWORD)PlayerSet.m_cLeadExp.GetLevelExp(m_dwLeadLevel))
	{
		// 锟斤拷锟斤拷
		m_dwLeadLevel = PlayerSet.m_cLeadExp.GetLevel(m_dwLeadExp, m_dwLeadLevel);
		m_dwNextLevelLeadExp = PlayerSet.m_cLeadExp.GetLevelExp(m_dwLeadLevel);
	}	
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷原始锟斤拷锟斤拷锟揭伙拷锟斤拷锟斤拷锟斤拷锟?
//-------------------------------------------------------------------------
void KPlayer::LevelAddBaseLifeMax()
{
	Npc[m_nIndex].m_LifeMax += PlayerSet.m_cLevelAdd.GetLifePerLevel(Npc[m_nIndex].m_Series);
	Npc[m_nIndex].m_CurrentLifeMax = Npc[m_nIndex].m_LifeMax;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟揭伙拷锟斤拷锟斤拷锟斤拷锟?
//-------------------------------------------------------------------------
void KPlayer::LevelAddBaseStaminaMax()
{
	Npc[m_nIndex].m_StaminaMax += PlayerSet.m_cLevelAdd.GetStaminaPerLevel(Npc[m_nIndex].m_Series);
	Npc[m_nIndex].m_CurrentStaminaMax = Npc[m_nIndex].m_StaminaMax;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟揭伙拷锟斤拷锟斤拷锟斤拷锟?
//-------------------------------------------------------------------------
void KPlayer::LevelAddBaseManaMax()
{
	Npc[m_nIndex].m_ManaMax += PlayerSet.m_cLevelAdd.GetManaPerLevel(Npc[m_nIndex].m_Series);
	Npc[m_nIndex].m_CurrentManaMax = Npc[m_nIndex].m_ManaMax;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟侥憋拷锟斤拷锟斤拷锟接?
//-------------------------------------------------------------------------
void	KPlayer::ChangePlayerCamp(int nCamp)
{
	if (nCamp < camp_begin || nCamp >= camp_num)
		return;
	Npc[m_nIndex].m_Camp = (NPCCAMP)nCamp;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷询某锟斤拷npc锟斤拷锟节讹拷锟斤拷锟斤拷锟较?
//-------------------------------------------------------------------------
void	KPlayer::ApplyTeamInfo(DWORD dwNpcID)
{
	if (dwNpcID <= 0)
		return;
	PLAYER_APPLY_TEAM_INFO	sApplyInfo;
	sApplyInfo.ProtocolType = (BYTE)c2s_teamapplyinfo;
	sApplyInfo.m_dwTarNpcID = dwNpcID;
	if (g_pClient)
		g_pClient->SendPackToServer(&sApplyInfo, sizeof(PLAYER_APPLY_TEAM_INFO));
}

//-------------------------------------------------------------------------
//	同步给服务器 包袱已经满 不再掉落装备
//-------------------------------------------------------------------------
void	KPlayer::ApplyRoomInfo(int nIsFull)
{
	if (nIsFull < 0)
		return;
	PLAYER_NO_ROOM_INFO	sApplyInfo;
	sApplyInfo.ProtocolType = (BYTE)c2s_roomisfull;
	sApplyInfo.m_IsNoRoom = nIsFull;
	m_nRoomFull           = nIsFull;
	if (g_pClient)
		g_pClient->SendPackToServer(&sApplyInfo, sizeof(PLAYER_NO_ROOM_INFO));
}


//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷询锟斤拷锟斤拷锟斤拷锟侥讹拷锟斤拷锟斤拷锟?
//-------------------------------------------------------------------------
void	KPlayer::ApplySelfTeamInfo()
{
	ApplyTeamInfo(Npc[m_nIndex].m_dwID);
}



//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟诫创锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
BOOL	KPlayer::ApplyCreateTeam()//char *lpszTeamName)
{
	return m_cTeam.ApplyCreate();//lpszTeamName);
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟接筹拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷肟拷拧锟斤拷乇斩锟斤拷锟斤拷欠锟斤拷锟斤拷锟斤拷锟斤拷锟皆弊刺?
//-------------------------------------------------------------------------
BOOL	KPlayer::ApplyTeamOpenClose(BOOL bFlag)
{
	if (!m_cTeam.m_nFlag )
		return FALSE;
	if (m_cTeam.m_nFigure != TEAM_CAPTAIN)	
		return FALSE;
	if (this->CheckTrading())	
		return FALSE;
	
	if (bFlag)
	{
		//如果当前统帅下的任务等于实际人数 就不能开启了。
		if (PlayerSet.m_cLeadExp.GetMemNumFromLevel(m_dwLeadLevel) <= g_Team[0].m_nMemNum)
			return FALSE;
	}
	
	PLAYER_TEAM_OPEN_CLOSE	sTeamState;
	sTeamState.ProtocolType = c2s_teamapplyopenclose;
	sTeamState.m_btOpenClose = bFlag;//0 关闭 1 开启
	if (g_pClient)
		g_pClient->SendPackToServer(&sTeamState, sizeof(PLAYER_TEAM_OPEN_CLOSE));
	return TRUE;
}

void 	KPlayer::setFindPathState(bool ver, bool synServer) {
	m_IsInfindPathState = ver;
	if (synServer)
	{//是否同步到服务器	
		PLAYER_FINDPATH_STATE	sFindState;
		sFindState.ProtocolType = c2s_findpath_state;
		sFindState.m_btstate      = m_IsInfindPathState;
		if (g_pClient)
			g_pClient->SendPackToServer(&sFindState, sizeof(PLAYER_FINDPATH_STATE));
	}
}
//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟侥筹拷锟斤拷锟斤拷锟?
//	锟斤拷锟斤拷锟斤拷int nNpcIndex 目锟斤拷锟斤拷锟接筹拷锟节客伙拷锟斤拷Npc锟斤拷锟斤拷锟叫碉拷位锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::ApplyAddTeam(int nNpcIndex)
{
	if (this->CheckTrading())
		return;

	if (m_cTeam.m_nFlag)					// 锟窖撅拷锟斤拷樱锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟侥讹拷锟斤拷
		return;
	
	// 锟斤拷同锟斤拷营锟斤拷锟节匡拷锟斤拷锟斤拷樱锟斤拷锟斤拷植锟斤拷芗锟斤拷锟斤拷锟斤拷硕锟斤拷椋拷锟斤拷丝锟斤拷约锟斤拷锟斤拷锟斤拷侄锟斤拷锟?
	if (Npc[nNpcIndex].m_Camp == camp_begin && Npc[m_nIndex].m_Camp != camp_begin)
		return;
	//	if (Npc[nNpcIndex].m_Camp != Npc[m_nIndex].m_Camp)	// 锟斤拷营锟斤拷同
	//		return;
	
	// 锟叫讹拷目锟斤拷锟斤拷锟接筹拷锟角诧拷锟角达拷锟节讹拷锟介开锟斤拷状态
	if (Npc[nNpcIndex].GetMenuState() != PLAYER_MENU_STATE_TEAMOPEN)
	{
		m_ItemList.ClientShowMsg("Đối phương đã đóng nhóm, không cho phép thêm thành viên!");
		return;
	}
	
	m_cTeam.m_nApplyCaptainID = Npc[nNpcIndex].m_dwID;
	m_cTeam.m_dwApplyTimer = MAX_APPLY_TEAM_TIME;
	PLAYER_APPLY_ADD_TEAM	sAddTeam;
	sAddTeam.ProtocolType = c2s_teamapplyadd;
	sAddTeam.m_dwTarNpcID = Npc[nNpcIndex].m_dwID;
	if (g_pClient)
		g_pClient->SendPackToServer(&sAddTeam, sizeof(PLAYER_APPLY_ADD_TEAM));
	
	KSystemMessage	sMsg;
	t_sprintf(sMsg.szMessage, translate(strCoreInfo[MSG_TEAM_APPLY_ADD_SELF_MSG].c_str()).c_str(), translate(Npc[nNpcIndex].Name).c_str());//fix by tuanln
	sMsg.eType = SMT_NORMAL;
	sMsg.byConfirmType = SMCT_NONE;
	sMsg.byPriority = 0;
	sMsg.byParamSize = 0;
	//t_sprintf(sMsg.szMessage,"%s", translate(sMsg.szMessage).c_str());
	sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
	CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟酵ㄖ拷锟斤拷锟斤拷锟斤拷锟斤拷锟侥筹拷锟絥pc为锟斤拷锟斤拷锟皆?
//-------------------------------------------------------------------------
void	KPlayer::AcceptTeamMember(DWORD dwNpcID)
{
	// 锟叫讹拷状态 锟斤拷缺锟劫讹拷npc锟斤拷锟介开锟斤拷状态锟侥硷拷锟? not end锟斤拷
	if ( !m_cTeam.m_nFlag || m_cTeam.m_nFigure != TEAM_CAPTAIN)
	{
		//ccMessageBox_new("锟斤拷锟角队筹拷","error");
		ApplySelfTeamInfo();
		return;
	}
	if (dwNpcID == 0)
	{
		// ccMessageBox_new("dwNpcID = 0","同锟斤拷锟斤拷锟?");
		return;
	}
	
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟叫憋拷
	int		i;
	for (i = 0; i < MAX_TEAM_APPLY_LIST; ++i)
	{
		if (m_cTeam.m_sApplyList[i].m_dwNpcID == dwNpcID)
		{
			m_cTeam.m_sApplyList[i].m_dwNpcID = 0;
			m_cTeam.UpdateInterface();
			break;
		}
	}
	// 锟斤拷锟矫伙拷业锟?
//	if (i >= MAX_TEAM_APPLY_LIST)
//		return;
	//char msg[64];
	/*int  nindex = NpcSet.SearchID(dwNpcID);
	if  (nindex>0)
	   ccMessageBox_new(Npc[nindex].Name,"同锟斤拷锟斤拷锟?");*/
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟?
	PLAYER_ACCEPT_TEAM_MEMBER	sAcceptTeam;
	sAcceptTeam.ProtocolType = c2s_teamacceptmember;
	sAcceptTeam.m_dwNpcID    = dwNpcID;
	if (g_pClient)
		g_pClient->SendPackToServer(&sAcceptTeam, sizeof(PLAYER_ACCEPT_TEAM_MEMBER));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟接筹拷删锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷斜锟斤拷械锟侥筹拷锟絥pc
//-------------------------------------------------------------------------
void	KPlayer::TeamDropApplyOne(unsigned int dwNpcID)
{
	if (dwNpcID == 0)
		return;
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟叫憋拷
	int		i;
	for (i = 0; i < MAX_TEAM_APPLY_LIST; ++i)
	{
		if (m_cTeam.m_sApplyList[i].m_dwNpcID == dwNpcID)
		{
			m_cTeam.m_sApplyList[i].m_dwNpcID = 0;
			m_cTeam.m_sApplyList[i].m_dwTimer = 0;
			m_cTeam.m_sApplyList[i].m_nLevel = 0;
			m_cTeam.m_sApplyList[i].m_szName[0] = 0;
			break;
		}
	}
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷通知锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷肟拷锟斤拷锟?
//-------------------------------------------------------------------------
void	KPlayer::LeaveTeam()
{
	PLAYER_APPLY_LEAVE_TEAM	sLeaveTeam;
	sLeaveTeam.ProtocolType = c2s_teamapplyleave;
	if (g_pClient)
		g_pClient->SendPackToServer(&sLeaveTeam, sizeof(PLAYER_APPLY_LEAVE_TEAM));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟接筹拷通知锟斤拷锟斤拷锟斤拷锟竭筹拷某锟斤拷锟斤拷员
//-------------------------------------------------------------------------
void	KPlayer::TeamKickMember(DWORD dwNpcID)
{
	if ( !m_cTeam.m_nFlag || m_cTeam.m_nFigure != TEAM_CAPTAIN)
		return;
	
	PLAYER_TEAM_KICK_MEMBER	sKickOne;
	sKickOne.ProtocolType = c2s_teamapplykickmember;
	sKickOne.m_dwNpcID = dwNpcID;
	if (g_pClient)
		g_pClient->SendPackToServer(&sKickOne, sizeof(PLAYER_TEAM_KICK_MEMBER));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟接筹拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟皆硷拷锟侥队筹拷锟斤拷萁锟斤拷锟斤拷锟侥讹拷员
//-------------------------------------------------------------------------
void	KPlayer::ApplyTeamChangeCaptain(DWORD dwNpcID)
{
	if ( !m_cTeam.m_nFlag || m_cTeam.m_nFigure != TEAM_CAPTAIN)
		return;
	
	PLAYER_APPLY_TEAM_CHANGE_CAPTAIN	sTeamChange;
	sTeamChange.ProtocolType = c2s_teamapplychangecaptain;
	sTeamChange.m_dwNpcID = dwNpcID;
	if (g_pClient)
		g_pClient->SendPackToServer(&sTeamChange, sizeof(PLAYER_APPLY_TEAM_CHANGE_CAPTAIN));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟接筹拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷散锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::ApplyTeamDismiss()
{
	if ( !m_cTeam.m_nFlag || m_cTeam.m_nFigure != TEAM_CAPTAIN)
		return;
	
	PLAYER_APPLY_TEAM_DISMISS	sTeamDismiss;
	sTeamDismiss.ProtocolType = c2s_teamapplydismiss;
	if (g_pClient)
		g_pClient->SendPackToServer(&sTeamDismiss, sizeof(PLAYER_APPLY_TEAM_DISMISS));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷蚩锟斤拷乇锟絧k锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::ApplySetPK(BOOL bPK)
{
	PLAYER_SET_PK	sPK;
	sPK.ProtocolType = c2s_playerapplysetpk;
	sPK.m_btPKFlag = bPK;
	if (g_pClient)
		g_pClient->SendPackToServer(&sPK, sizeof(PLAYER_SET_PK));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::ApplyFactionData()
{
	PLAYER_APPLY_FACTION_DATA	sFaction;
	sFaction.ProtocolType = c2s_playerapplyfactiondata;
	if (g_pClient)
		g_pClient->SendPackToServer(&sFaction, sizeof(PLAYER_APPLY_FACTION_DATA));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟酵伙拷锟剿凤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::SendChat(KUiMsgParam *pMsg, char *lpszSentence)
{
	if (!lpszSentence || !pMsg || pMsg->nMsgLength <= 0)
		return;
	int nLength = pMsg->nMsgLength;
	if (nLength >= MAX_SENTENCE_LENGTH)
		nLength = MAX_SENTENCE_LENGTH - 1;
	
	if (pMsg->eGenre == MSG_G_CHAT)
	{
		Npc[m_nIndex].SetChatInfo(pMsg->szName, lpszSentence, nLength);  //锟斤拷锟斤拷锟皆硷拷锟斤拷锟斤拷锟斤拷锟斤拷 锟斤拷值锟斤拷 m_szChatBuffer
		//char m_szChatBuffer[256]={0};
		//Npc[m_nIndex].GetstrInfo(STR_CHATBUFF_CLIENT,m_szChatBuffer);
//		m_cChat.SendSentence(pMsg,Npc[m_nIndex].m_szChatBuffer);        //锟斤拷锟酵革拷锟斤拷锟斤拷锟斤拷
	}
	else if (pMsg->eGenre == MSG_G_CMD)	// not end
	{

	}
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟接筹拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟侥骋伙拷锟侥碉拷锟斤拷(0=Strength 1=Dexterity 2=Vitality 3=Engergy)
//-------------------------------------------------------------------------
void	KPlayer::ApplyAddBaseAttribute(int nAttribute, int nNo)
{
	if (nAttribute < 0 || nAttribute > 3)
		return;
	if (nNo <= 0 || nNo >= 255)
		return;
	PLAYER_ADD_BASE_ATTRIBUTE_COMMAND	sAdd;
	sAdd.ProtocolType = c2s_playeraddbaseattribute;
	sAdd.m_btAttribute = nAttribute;
	sAdd.m_nAddNo = nNo;
	if (g_pClient)
		g_pClient->SendPackToServer(&sAdd, sizeof(PLAYER_ADD_BASE_ATTRIBUTE_COMMAND));
}


BOOL	KPlayer::ApplyAddSkillLevel(int nSkillID, int nAddPoint)
{
	if ( !Npc[m_nIndex].m_SkillList.FindSame(nSkillID))
		return FALSE;
	int level = Npc[m_nIndex].m_SkillList.GetLevel(nSkillID) - Npc[m_nIndex].m_SkillList.GetAddPoint(nSkillID);
	if (m_nSkillPoint < nAddPoint || nAddPoint + level >=MAX_SKILLLEVEL)
		return FALSE;
	
	PLAYER_ADD_SKILL_POINT_COMMAND	sSkill;
	sSkill.ProtocolType = c2s_playerapplyaddskillpoint;
	sSkill.m_nSkillID = nSkillID;
	sSkill.m_nAddPoint= nAddPoint;
	
	if (g_pClient)
		g_pClient->SendPackToServer(&sSkill, sizeof(PLAYER_ADD_SKILL_POINT_COMMAND));
	
	return TRUE;
}
//锟皆讹拷锟斤拷锟芥交锟斤拷锟斤拷锟斤拷,锟斤拷锟斤拷锟斤拷锟斤拷
BOOL	KPlayer::AutoChangeItem(int nItemID, ItemPos SrcPos,ItemPos DestPos)
{
	return true;
}
//-------------------------------------------------------------------------
//
//-------------------------------------------------------------------------
BOOL	KPlayer::ApplyUseItem(int nItemID, ItemPos SrcPos)
{
	int genre = Item[nItemID].GetGenre();
	int particular = Item[nItemID].GetParticular();

	bool isBlockedItem = false;

	if (genre == item_townportal)
		isBlockedItem = true;
	else if (genre == item_mine && (particular == 162 || particular == 163 || particular == 164 || particular == 165))
		isBlockedItem = true;
	else
	{
		isBlockedItem = false;
	}

	if (isBlockedItem && g_fp.getFaceBookState() == 1) {
		m_ItemList.ClientShowMsg("Tìm đường đang chạy, không thể sử dụng item này");
		g_pCoreShell->SetNpcCurPos();
		return FALSE;
	}

	
	if (this->CheckTrading())
		return FALSE;

	int nRet = m_ItemList.UseItem(nItemID,SrcPos);
	if (nRet == 0)
		return FALSE;
	
	if (nRet == REQUEST_EQUIP_ITEM)  
	{
	}
	else if (nRet == REQUEST_EAT_MEDICINE)  // 药品
	{
		PLAYER_EAT_ITEM_COMMAND	sEat;
		sEat.ProtocolType = c2s_playereatitem;
		sEat.m_nItemID    = nItemID;
		sEat.m_btPlace    = SrcPos.nPlace;
		sEat.m_btX        = SrcPos.nX;
		sEat.m_btY        = SrcPos.nY;
		//ccMessageBox_new("111111");
		if (g_pClient)
			g_pClient->SendPackToServer(&sEat, sizeof(PLAYER_EAT_ITEM_COMMAND));
	}
	
	return TRUE;
}

//锟酵伙拷锟斤拷要锟斤拷锟狡讹拷锟斤拷品
BOOL KPlayer::ApplyLockItem(int nItemID,int nLock)
{
	PLAYER_AUTOMUVE_ITEM_COMMAND	sMoveItem;
	sMoveItem.ProtocolType = c2s_lockitem;
	sMoveItem.m_nItemID    = Item[nItemID].GetID();//nItemdwid;
	sMoveItem.m_btPlace    = nLock;
	sMoveItem.m_btX        = 0;
	sMoveItem.m_btY        = 0;
	sMoveItem.m_destRoom   = 0;
	sMoveItem.m_ItemWidth  = Item[nItemID].GetWidth();
	sMoveItem.m_ItemHigth  = Item[nItemID].GetHeight();

	if (g_pClient)
		g_pClient->SendPackToServer(&sMoveItem, sizeof(PLAYER_AUTOMUVE_ITEM_COMMAND));

	return TRUE;
}


BOOL KPlayer::ApplyAutoMoveItem(int nItemID, ItemPos SrcPos,int destRoom)
{
	   //if (this->CheckTrading())
	  //	return FALSE;
	if (Player[CLIENT_PLAYER_INDEX].m_ItemList.IsLockOperation())
		return false;

		PLAYER_AUTOMUVE_ITEM_COMMAND	sMoveItem;
		sMoveItem.ProtocolType = c2s_playerAutoMoveitem;
		sMoveItem.m_nItemID    = Item[nItemID].GetID();//nItemdwid;
		sMoveItem.m_btPlace    = SrcPos.nPlace;
		sMoveItem.m_btX           = SrcPos.nX;
		sMoveItem.m_btY           = SrcPos.nY;
        sMoveItem.m_destRoom  = destRoom;
		sMoveItem.m_ItemWidth  = Item[nItemID].GetWidth();
        sMoveItem.m_ItemHigth  = Item[nItemID].GetHeight();

		if (g_pClient)
			g_pClient->SendPackToServer(&sMoveItem, sizeof(PLAYER_AUTOMUVE_ITEM_COMMAND));

	    Player[CLIENT_PLAYER_INDEX].m_ItemList.IsLockOperation();

	return TRUE;
}


void	KPlayer::PickUpObj(int nObjIndex)
{
	CCLOG("DrawPrimitives_obj 7492 PickUpObj return  m_nKind: %d nObjIndex: %d", Object_[nObjIndex].m_nKind, nObjIndex);
	if (this->CheckTrading())
		return;
	
	if (nObjIndex <= 0)
		return;
		
	if (Object_[nObjIndex].m_nKind != Obj_Kind_Item && Object_[nObjIndex].m_nKind != Obj_Kind_Money)
	{
		return;
	}
	
	PLAYER_PICKUP_ITEM_COMMAND	sPickUp;
	if (Object_[nObjIndex].m_nKind == Obj_Kind_Money)
	{//钱
		sPickUp.ProtocolType = c2s_playerpickupitem;
		sPickUp.m_nObjID = Object_[nObjIndex].m_nID;
		sPickUp.m_btPosType = 0;
		sPickUp.m_btPosX = 0;
		sPickUp.m_btPosY = 0;

		 if (Npc[m_nIndex].m_AutoplayId==1 && __open_autoact)
		 {		
			if (m_Autoplay.nShiQuNum>m_Autoplay.nVal && m_Autoplay.nShiQuNum%m_Autoplay.nVal==0)
			{
				Object_[nObjIndex].m_AttackerDwid=Npc[m_nIndex].m_dwID;
				Object_[nObjIndex].m_IsHaveAttack=1;
				Object_[nObjIndex].m_AttackerTime=18*60*10;
				m_Autoplay.nShiQuNum=0;
				m_ItemList.ClientShowMsg("Auto: Nhặt quá thời gian!");
				return;
			}
			  m_Autoplay.nShiQuNum++;
		 }
		 else
		 {
		      m_Autoplay.nShiQuNum=0;
		 }
	}
	else
	{
        //m_ItemList.ClientShowMsg("PickUpObj nhat do no auto 1874");
		ItemPos	sItemPos;
		ZeroMemory(&sItemPos, sizeof(sItemPos));
		//bool isEx = false;
		if (FALSE == m_ItemList.SearchPosition(Object_[nObjIndex].m_nItemWidth, Object_[nObjIndex].m_nItemHeight, &sItemPos))
		{//包袱满了 检测 字母袋
            int nItemEX = Npc[m_nIndex].m_ExItemId;
			if (nItemEX == 0)
			{//还没有开启
				if (Npc[m_nIndex].m_AutoplayId == 1 && __open_autoact)
				{//如果是挂机的话
					Object_[nObjIndex].m_AttackerDwid = Npc[m_nIndex].m_dwID;
					Object_[nObjIndex].m_IsHaveAttack = 1;
					Object_[nObjIndex].m_AttackerTime = 18 * 60 * 10;
					m_Autoplay.nFullRoomCount++;
					if (m_Autoplay.nFullRoomCount >= 30)
					{
						m_Autoplay.nFullRoomCount = 0;
						ApplyRoomInfo(1);
						m_ItemList.ClientShowMsg("<c=pink>m_ExItemId: Hành trang đã đầy, không thể nhặt thêm!<c>");
					}
				}

				m_ItemList.ClientShowMsg("Hành trang hết chỗ trống");
				return;
			}

			if (FALSE == m_ItemList.SearchItemPosition(Object_[nObjIndex].m_nItemWidth, Object_[nObjIndex].m_nItemHeight, &sItemPos,room_equipmentex))
			{//子母袋满了
				if (Npc[m_nIndex].m_AutoplayId==1 && __open_autoact)
				{//如果是挂机的话
					Object_[nObjIndex].m_AttackerDwid=Npc[m_nIndex].m_dwID;
					Object_[nObjIndex].m_IsHaveAttack=1;
					Object_[nObjIndex].m_AttackerTime=18*60*10;
					//通知没有空间 包袱已经满了
					m_Autoplay.nFullRoomCount++;
					if (m_Autoplay.nFullRoomCount >= 30)
					{
						m_Autoplay.nFullRoomCount = 0;
						ApplyRoomInfo(1);
						m_ItemList.ClientShowMsg("<c=pink>m_ExItemId: Không đủ chỗ!<c>");
					}
				}
				
				m_ItemList.ClientShowMsg("m_ExItemId: Không đủ chỗ");
				return;
			}
			
			//m_ItemList.ClientShowMsg("包袱空间不足");
			//return;
		}
	     //如果挂机
		 if (Npc[m_nIndex].m_AutoplayId==1 && __open_autoact)
		 {
			if (m_Autoplay.nShiQuNum>m_Autoplay.nVal && m_Autoplay.nShiQuNum%m_Autoplay.nVal==0)
			{
				Object_[nObjIndex].m_AttackerDwid=Npc[m_nIndex].m_dwID;
				Object_[nObjIndex].m_IsHaveAttack=1;
				Object_[nObjIndex].m_AttackerTime=18*60*10;
				m_Autoplay.nShiQuNum=0;
				m_ItemList.ClientShowMsg("Auto: Nhặt quá thời gian!!");
				return;
			}
			  m_Autoplay.nShiQuNum++;
		 }
		 else
		      m_Autoplay.nShiQuNum=0;

		sPickUp.ProtocolType = c2s_playerpickupitem;
		sPickUp.m_nObjID = Object_[nObjIndex].m_nID;
		sPickUp.m_btPosType = sItemPos.nPlace;
        CCLOG("sItemPos.nPlace 1945: %d", sItemPos.nPlace);
		sPickUp.m_btPosX = sItemPos.nX;
		sPickUp.m_btPosY = sItemPos.nY;
	}
	
	if (g_pClient)
		g_pClient->SendPackToServer(&sPickUp, sizeof(PLAYER_PICKUP_ITEM_COMMAND));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟酵伙拷锟斤拷锟斤拷锟斤拷锟給bj锟斤拷锟斤拷某锟斤拷钱锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟较?
//-------------------------------------------------------------------------
void	KPlayer::PickUpMoney(int nObjIndex,int rid)
{
	CCLOG("DrawPrimitives_obj 7492 PickUpMoney return  m_nKind: %d nObjIndex: %d", Object_[nObjIndex].m_nKind, nObjIndex);
		
	if (this->CheckTrading())
		return;
	if (nObjIndex <= 0)
		return;
	if (Object_[nObjIndex].m_nKind != Obj_Kind_Money)
	{
		
	  //CCLOG("KPlayer::PickUpMoney da chay qua m_nKind: %d m_nIndex: %d ",Object_[nObjIndex].m_nKind, nObjIndex);
      Npc[rid].m_nObjectIdx=0;
	  return;
	}
	//m_ItemList.ClientShowMsg("锟斤拷锟皆癸拷锟斤拷锟角拷锟斤拷锟?");
	PLAYER_PICKUP_ITEM_COMMAND	sPickUp; //锟斤拷锟斤拷
	if (Object_[nObjIndex].m_nKind == Obj_Kind_Money) //锟斤拷锟节碉拷锟较的讹拷锟斤拷锟斤拷锟斤拷为==钱
	{
		sPickUp.ProtocolType = c2s_playerpickupitem; //锟斤拷锟斤拷协锟斤拷锟绞?
		sPickUp.m_nObjID = Object_[nObjIndex].m_nID;
		sPickUp.m_btPosType = 0;
		sPickUp.m_btPosX = 0;
		sPickUp.m_btPosY = 0;

		m_Autoplay.nShiQuNum=0;
	}
	
	if (g_pClient)
		g_pClient->SendPackToServer(&sPickUp, sizeof(PLAYER_PICKUP_ITEM_COMMAND));
}


void	KPlayer::PickUpItem(int nObjIndex,int rid)
{
    //m_ItemList.ClientShowMsg("PickUpItem 1986");
	if (this->CheckTrading())
		return;
	if (nObjIndex <= 0)
		return;
	if (Object_[nObjIndex].m_nKind != Obj_Kind_Item)
	{
		Npc[rid].m_nObjectIdx=0;
		return;
	}
	PLAYER_PICKUP_ITEM_COMMAND	sPickUp; //锟斤拷锟斤拷
	if (Object_[nObjIndex].m_nKind == Obj_Kind_Item) //锟斤拷锟节碉拷锟较的讹拷锟斤拷锟斤拷锟斤拷为==装锟斤拷
	{
		ItemPos	sItemPos;

		if (FALSE == m_ItemList.SearchPosition(Object_[nObjIndex].m_nItemWidth, Object_[nObjIndex].m_nItemHeight, &sItemPos) )
		{

			int nItemEX = Npc[m_nIndex].m_ExItemId; 
			if (nItemEX == 0)
			{
				if (Npc[m_nIndex].m_AutoplayId == 1 && __open_autoact)
				{ //锟揭伙拷状态
					Object_[nObjIndex].m_AttackerDwid = Npc[m_nIndex].m_dwID;
					Object_[nObjIndex].m_IsHaveAttack = 1;
					Object_[nObjIndex].m_AttackerTime = 18 * 60 * 10;

					m_Autoplay.nFullRoomCount++;
					if (m_Autoplay.nFullRoomCount >= 30)
					{
						m_Autoplay.nFullRoomCount = 0;
						ApplyRoomInfo(1);
						m_ItemList.ClientShowMsg("<c=pink>Túi m_ExItemId chưa được mở, đã cấm rơi vật phẩm!<c>");
					}
				}

				m_ItemList.ClientShowMsg("Túi máu chưa được mở.");
				return;
			}

			if (FALSE == m_ItemList.SearchItemPosition(Object_[nObjIndex].m_nItemWidth, Object_[nObjIndex].m_nItemHeight, &sItemPos,room_equipmentex))
			{
				if (Npc[m_nIndex].m_AutoplayId==1 && __open_autoact)
				{ //锟揭伙拷状态
					Object_[nObjIndex].m_AttackerDwid=Npc[m_nIndex].m_dwID;
					Object_[nObjIndex].m_IsHaveAttack=1;
					Object_[nObjIndex].m_AttackerTime=18*60*10;

					m_Autoplay.nFullRoomCount++;
					if (m_Autoplay.nFullRoomCount >= 30)
					{
						m_Autoplay.nFullRoomCount = 0;
						ApplyRoomInfo(1);
						m_ItemList.ClientShowMsg("<c=pink>Túi m_ExItemId chưa được mở, đã cấm rơi vật phẩm<c>");
					}
					   
				}

				m_ItemList.ClientShowMsg("Túi m_ExItemId không đủ chỗ trống.");
				return;
			}

			

			//m_ItemList.ClientShowMsg("包袱空间不足");
			//return;
		}

         if (Npc[m_nIndex].m_AutoplayId==1 && __open_autoact)
		 {			
			if (m_Autoplay.nShiQuNum>m_Autoplay.nVal && m_Autoplay.nShiQuNum%m_Autoplay.nVal==0)
			{
                Object_[nObjIndex].m_AttackerDwid=Npc[m_nIndex].m_dwID;
                Object_[nObjIndex].m_IsHaveAttack=1;
			    Object_[nObjIndex].m_AttackerTime=18*60*10;
				m_Autoplay.nShiQuNum=0;
				m_ItemList.ClientShowMsg("Auto: Thu gom quá thời gian!!");
				return;
			}
			  m_Autoplay.nShiQuNum++;
		 }
		 else
		 {
		      m_Autoplay.nShiQuNum=0;
		 }

		sPickUp.ProtocolType = c2s_playerpickupitem;
		sPickUp.m_nObjID = Object_[nObjIndex].m_nID;
		sPickUp.m_btPosType = sItemPos.nPlace;  //目锟斤拷锟斤拷锟斤拷
        CCLOG("sItemPos.nPlace 2077: %d", sItemPos.nPlace);
		sPickUp.m_btPosX = sItemPos.nX;         //目锟斤拷位锟斤拷
		sPickUp.m_btPosY = sItemPos.nY;
	}
	
	if (g_pClient)
		g_pClient->SendPackToServer(&sPickUp, sizeof(PLAYER_PICKUP_ITEM_COMMAND));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟酵伙拷锟斤拷锟斤拷锟斤拷锟給bj锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟较?   执锟叫脚憋拷
//-------------------------------------------------------------------------
void	KPlayer::ObjMouseClick(int nObjIndex)
{
	if (this->CheckTrading())
		return;
	if (nObjIndex <= 0)
		return;
	if (Object_[nObjIndex].m_nKind != Obj_Kind_Box && Object_[nObjIndex].m_nKind != Obj_Kind_Prop)
		return;
	if (Object_[nObjIndex].m_nRegionIdx<0)
		return;

	SendObjMouseClick(Object_[nObjIndex].m_nID, SubWorld[0].m_Region[Object_[nObjIndex].m_nRegionIdx].m_RegionID);
}

// DownPos 锟斤拷锟斤拷锟斤拷系锟斤拷锟狡凤拷牡锟角帮拷锟斤拷辏琔pPos 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷品锟脚碉拷锟斤拷锟斤拷系锟斤拷锟斤拷锟?
/*void	KPlayer::MoveItem(ItemPos DownPos, ItemPos UpPos,int nIsComp)
{
	return;
	if (this->CheckTrading() && DownPos.nPlace == pos_traderoom)  //锟斤拷锟斤拷锟斤拷
	{
		if (this->m_cTrade.m_nTradeLock)
			return;
	}
	
	if (!CheckTrading() && DownPos.nPlace == pos_immediacy)//锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟?  目锟斤拷锟斤拷锟斤拷锟斤拷锟?
	{
		int nHandIdx = m_ItemList.Hand();
		if (nHandIdx)
		{
			if (m_ItemList.m_Room[room_immediacy].CheckSameDetailType(Item[nHandIdx].GetGenre(), Item[nHandIdx].GetDetailType(),Item[nHandIdx].GetParticular()))
			{
				KSystemMessage	sMsg;
				sMsg.eType = SMT_NORMAL;
				sMsg.byConfirmType = SMCT_NONE;
				sMsg.byPriority = 0;
				sMsg.byParamSize = 0;
				t_sprintf(sMsg.szMessage, strCoreInfo[MSG_ITEM_SAME_DETAIL_IN_IMMEDIATE].c_str());
				sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
				return;
			}
		}
	}
	else if (!CheckTrading() && DownPos.nPlace == pos_dazao)  //锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟窖撅拷锟斤拷同锟斤拷锟斤拷品锟斤拷
	{
		int nHandIdx = m_ItemList.Hand();
		if (nHandIdx)
		{//锟斤拷锟斤拷锟斤拷锟斤拷锟较硷拷饪?
			//g_CompEquip.
			if (nIsComp==-1) //锟斤拷锟斤拷锟斤拷锟?
			{
				//m_ItemList.ClientShowMsg("锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷石锟斤拷锟较硷拷锟?");
				//return;
			 }
			else if (nIsComp==-2) //锟斤拷锟斤拷锟斤拷锟?
			{
				//m_ItemList.ClientShowMsg("锟斤拷锟斤拷锟斤拷锟皆匡拷石锟斤拷锟较硷拷锟?");
				//return;
			 }
		    else if (nIsComp==1) //锟斤拷锟斤拷锟斤拷锟?
			 {
				 //m_ItemList.ClientShowMsg("锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷石锟斤拷锟较硷拷锟?");
				 //return;
			 }
			else if (nIsComp==2) //锟斤拷取锟斤拷锟?
			{
				 int nGenre=Item[nHandIdx].GetGenre();                //锟斤拷锟?
                 int nPart=Item[nHandIdx].GetDetailType();            //锟斤拷细锟斤拷锟?
				 int nParticular= Item[nHandIdx].GetParticular();    //锟斤拷锟斤拷锟斤拷锟?
              //   return;
			 }
			 else if (nIsComp==3) //锟斤拷锟斤拷锟斤拷装
			 {
				 //m_ItemList.ClientShowMsg("锟斤拷锟斤拷锟斤拷霞锟斤拷");
				 //return;
			 }
			 else if (nIsComp==4) //锟斤拷锟斤拷锟斤拷装
			 {
				 //m_ItemList.ClientShowMsg("锟斤拷锟阶诧拷锟较硷拷锟?");
				 //return;
			 }
			 else if (nIsComp==5) //图锟斤拷
			 {
				 //m_ItemList.ClientShowMsg("图锟阶诧拷锟较硷拷锟?");
				 //return;
			 }
			 else if (nIsComp==12) //锟斤拷
			 {
				 //m_ItemList.ClientShowMsg("锟斤拷锟斤拷锟?");

			   if (DownPos.nX>=53 && DownPos.nX<=77)
			   {
				 char nMsg[64];  
				 if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_TongBanNum)
				 {//锟窖撅拷锟劫伙拷锟剿筹拷锟斤拷锟?	 
					 int nNpcIdx=0;
					     nNpcIdx =NpcSet.SearchID(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_TongBanNum);
					 if (nNpcIdx>0)
					 {
					 }
					 else
					 {
						 t_sprintf(nMsg,"<color=yellow>锟斤拷<color>:同锟斤拷没锟斤拷锟劫伙拷,锟斤拷锟斤拷装锟斤拷!");
						 m_ItemList.ClientShowMsg(nMsg);
						 return;
					 }
				 }
				 else
				 {
					 t_sprintf(nMsg,"<color=yellow>锟斤拷<color>:同锟斤拷没锟斤拷锟劫伙拷,锟斤拷锟斤拷装锟斤拷!");
					 m_ItemList.ClientShowMsg(nMsg);
					 return;
				 }
			   }
			 } 
		}
	}
	else if (!CheckTrading() && DownPos.nPlace == pos_cailiao)  //锟斤拷锟? 锟斤拷锟斤拷锟斤拷
	{
		int nHandIdx = m_ItemList.Hand();
		if (nHandIdx)
		{//锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷霞锟解开始,锟节凤拷锟斤拷私锟斤拷屑锟斤拷
             if (nIsComp==1) //锟斤拷锟斤拷
			 {
				// m_ItemList.ClientShowMsg("锟斤拷锟斤拷锟斤拷锟较硷拷锟?");
				// return;
			 }
			 else if (nIsComp==2) //锟斤拷取
			 {
				// m_ItemList.ClientShowMsg("锟斤拷取锟斤拷锟较硷拷锟?");
				// return;
			 }
			 else if (nIsComp==3) //锟斤拷锟斤拷锟斤拷装
			 {
				 //m_ItemList.ClientShowMsg("锟斤拷锟斤拷锟斤拷霞锟斤拷");
				 //return;
			 }
			 else if (nIsComp==4) //锟斤拷锟斤拷锟斤拷装
			 {
				 //m_ItemList.ClientShowMsg("锟斤拷锟阶诧拷锟较硷拷锟?");
				//return;
			 }
			 else if (nIsComp==5) //图锟斤拷
			 {
				 //m_ItemList.ClientShowMsg("图锟阶诧拷锟较硷拷锟?");
				 //return;
			 }
			 else if (nIsComp==8) //锟节猴拷
			 {
				 //m_ItemList.ClientShowMsg("锟斤拷示:锟斤拷锟截憋拷锟斤拷...");
				 //return;
			 }
		}
	}
	
	SendClientCmdMoveItem(&DownPos,&UpPos,nIsComp); //DownPos 目锟斤拷锟斤拷锟斤拷
}
*/
// DownPos 锟斤拷锟斤拷锟斤拷系锟斤拷锟狡凤拷牡锟角帮拷锟斤拷辏琔pPos 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷品锟脚碉拷锟斤拷锟斤拷系锟斤拷锟斤拷锟?
void	KPlayer::MoveSkill(ItemPos DownPos, ItemPos UpPos)
{
	if (!CheckTrading() && DownPos.nPlace == pos_immediacy)
	{
		int nHandIdx = m_ItemList.Hand();
		if (nHandIdx)
		{
			if (m_ItemList.m_Room[room_immediacy].CheckSameDetailType(Item[nHandIdx].GetGenre(), Item[nHandIdx].GetDetailType(),Item[nHandIdx].GetParticular()))
			{
				KSystemMessage	sMsg;
				sMsg.eType = SMT_NORMAL;
				sMsg.byConfirmType = SMCT_NONE;
				sMsg.byPriority = 0;
				sMsg.byParamSize = 0;
				t_sprintf(sMsg.szMessage, "%s", "Da ton tai ky nang giong nhau.");
				sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
				return;
			}
		}
	}
	
//	SendClientCmdMoveItem(&DownPos, &UpPos);
}

//锟斤拷锟斤拷锟斤拷品 锟斤拷锟斤拷锟斤拷品
int	KPlayer::ThrowAwayItem()
{

	if (Player[CLIENT_PLAYER_INDEX].m_ItemList.IsLockOperation())
		return 0;

	if (this->CheckTrading())
	{
	    Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Dang giao dich, cam vut bo!");
		return 0;
	}

	if (!m_ItemList.Hand())
		return 0;


	int	nIdx =m_ItemList.Hand();

	if (Item[nIdx].GetIsBang())
	{
       int nReg=0;
	       //g_GameSetTing.GetInteger("SYSTEM","ThrowAwayItem",1,&nReg);	//锟斤拷锟斤拷锟角凤拷锟斤拷锟矫讹拷锟斤拷锟斤拷锟斤拷
     nReg = _gameGlobalSet.PlayerInfo.isThrowAwayItem;
	 
		if (!nReg)
		{ 
			KSystemMessage	sMsg;
			t_sprintf(sMsg.szMessage, "%s", "Thong bao: (Gioi han thoi gian/Rang buoc) Cam vut bo!");
			sMsg.eType = SMT_NORMAL;
			sMsg.byConfirmType = SMCT_NONE;
			sMsg.byPriority = 0;
			sMsg.byParamSize = 0;
			sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
			CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
			return 0;
		} 
	}

	KLockItem* pLockItem = Item[nIdx].GetLockItem();
	if (pLockItem->nState != 0)
	{
		KSystemMessage	sMsg;
		t_sprintf(sMsg.szMessage, "%s", "Trang bị đính bảo hiểm không thể ném ra ngoài !");
		sMsg.eType = SMT_NORMAL;
		sMsg.byConfirmType = SMCT_NONE;
		sMsg.byPriority = 0;
		sMsg.byParamSize = 0;
		sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
		return 0;
	}

	PLAYER_THROW_AWAY_ITEM_COMMAND	sThrow;
	
  sThrow.ProtocolType = c2s_playerthrowawayitem;
  sThrow.m_Kind=0;
  sThrow.m_isAttack =0;
  if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_AutoplayId==1 && __open_autoact)
  {
    sThrow.m_ItemDwidx=Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_dwID;
	sThrow.m_IsAuToFenJie=m_Autoplay.nIsAuToFenJie;
  }
  else
  {
    sThrow.m_ItemDwidx=0;
	sThrow.m_IsAuToFenJie=0;
  }
	if (g_pClient)
		g_pClient->SendPackToServer(&sThrow, sizeof(PLAYER_THROW_AWAY_ITEM_COMMAND));
	
	Player[CLIENT_PLAYER_INDEX].m_ItemList.LockOperation();

	return 1;
}


int	 KPlayer::AutoAwayItem(DWORD nItmeDwIdx,bool isAttack,int nIsAuToFenJie)
{
	if (Player[CLIENT_PLAYER_INDEX].m_ItemList.IsLockOperation())
		return 0;

    PLAYER_THROW_AWAY_ITEM_COMMAND	sThrow;
	
	sThrow.ProtocolType = c2s_playerthrowawayitem;
	sThrow.m_Kind = 1;
    sThrow.m_ItemDwidx=nItmeDwIdx;
	sThrow.m_IsAuToFenJie=nIsAuToFenJie;
	sThrow.m_isAttack =isAttack;

    if  (nItmeDwIdx>0)
	{
		int nListIndex=m_ItemList.SearchItemsIdx(nItmeDwIdx);
		if (nListIndex>0 && !m_ItemList.m_Items[nListIndex].isDel)
		{//只有存在了 再发送
			sThrow.m_nPlace=m_ItemList.m_Items[nListIndex].nPlace;
			sThrow.m_X=m_ItemList.m_Items[nListIndex].nX;
			sThrow.m_Y=m_ItemList.m_Items[nListIndex].nY;
			m_ItemList.m_Items[nListIndex].isDel = true;
			if (g_pClient)
				g_pClient->SendPackToServer(&sThrow, sizeof(PLAYER_THROW_AWAY_ITEM_COMMAND));
		}
	}

	Player[CLIENT_PLAYER_INDEX].m_ItemList.LockOperation();
	
	return 1;
}

void	KPlayer::ChatAddFriend(int nPlayerIdx)
{
	// old add friend request
	CHAT_ADD_FRIEND_COMMAND	sAdd;
	sAdd.ProtocolType = c2s_chataddfriend;
	sAdd.m_nTargetPlayerIdx = nPlayerIdx;
	if (g_pClient)
		g_pClient->SendPackToServer(&sAdd, sizeof(CHAT_ADD_FRIEND_COMMAND));
}

void	KPlayer::ChatAddFriendNew(char* playerName)
{
	//New Add friend request
	size_t asksize = sizeof(ASK_ADDFRIEND_CMD);
	size_t pckgsize = sizeof(tagExtendProtoHeader) + asksize;

	tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)new char[pckgsize];
	pExHeader->ProtocolType = c2s_extendfriend;
	pExHeader->wLength = pckgsize - 1;

	ASK_ADDFRIEND_CMD* pCccCmd = (ASK_ADDFRIEND_CMD*)(pExHeader + 1);
	pCccCmd->ProtocolFamily = pf_friend;
	pCccCmd->ProtocolID = friend_c2c_askaddfriend;
	pCccCmd->pckgid = -1;
	strcpy(pCccCmd->dstrole, playerName);
	g_pCoreShell->SendNewDataToServer(pExHeader, pckgsize);
}

void	KPlayer::ChatRepFriendNew(char* playerName, bool answer)
{
	//New Add friend reply
	size_t asksize = sizeof(REP_ADDFRIEND_SYNC);
	size_t pckgsize = sizeof(tagExtendProtoHeader) + asksize;

	tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)new char[pckgsize];
	pExHeader->ProtocolType = c2s_extendfriend;
	pExHeader->wLength = pckgsize - 1;

	REP_ADDFRIEND_SYNC* pCccCmd = (REP_ADDFRIEND_SYNC*)(pExHeader + 1);
	pCccCmd->ProtocolFamily = pf_friend;
	pCccCmd->ProtocolID = friend_c2c_repaddfriend;
	pCccCmd->pckgid = -1;
	strcpy(pCccCmd->srcrole, playerName);

	if (playerName)
	{
		if (answer)
			pCccCmd->answer = answerAgree;
		else
			pCccCmd->answer = answerDisagree;
	}
	else
		pCccCmd->answer = answerUnable;
	

	g_pCoreShell->SendNewDataToServer(pExHeader, pckgsize);
}
void	KPlayer::ChatEraseFriendNew(char* playerName)
{
	//New Erase friend reply
	size_t asksize = sizeof(ERASE_FRIEND);
	size_t pckgsize = sizeof(tagExtendProtoHeader) + asksize;

	tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)new char[pckgsize];
	pExHeader->ProtocolType = c2s_extendfriend;
	pExHeader->wLength = pckgsize - 1;

	ERASE_FRIEND* pCccCmd = (ERASE_FRIEND*)(pExHeader + 1);
	pCccCmd->ProtocolFamily = pf_friend;
	pCccCmd->ProtocolID = friend_c2s_erasefriend;

	char fkNameTmp[NAME_LENGHT]={0}; //fix by tuanln chuyen playername thanh TCVN3
	int fkNameLengt = strlen(playerName);
	if(playerName[fkNameLengt-1] == ' ')
	{
		strncpy(fkNameTmp, playerName, fkNameLengt-1);
	}
	t_sprintf(fkNameTmp, U2V(fkNameTmp).c_str());

	strncpy(pCccCmd->friendrole, fkNameTmp, NAME_LENGHT);
	g_pCoreShell->SendNewDataToServer(pExHeader, pckgsize);
}

void	KPlayer::ChatAddBlackList(char* playerName, char* group)
{
	size_t asksize = sizeof(ASK_ADDFRIEND_CMD);
	size_t pckgsize = sizeof(tagExtendProtoHeader) + asksize;

	tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)new char[pckgsize];
	pExHeader->ProtocolType = c2s_extendfriend;
	pExHeader->wLength = pckgsize - 1;

	ASK_ADDFRIEND_CMD* pCccCmd = (ASK_ADDFRIEND_CMD*)(pExHeader + 1);
	pCccCmd->ProtocolFamily = pf_friend;
	pCccCmd->ProtocolID = friend_c2c_addblacklist;
	pCccCmd->pckgid = -1;
	strcpy(pCccCmd->dstrole, playerName);
	g_pCoreShell->SendNewDataToServer(pExHeader, pckgsize);

	//New Add blacklist request //close by tuanln
	/*char buffer[(1024 - 32)];
	size_t groupsize = sizeof(GROUP_FRIEND);
	size_t pckgsize = sizeof(tagExtendProtoHeader) + groupsize;

	tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)buffer;
	pExHeader->ProtocolType = c2s_extendfriend;
	pExHeader->wLength = pckgsize - 1;

	GROUP_FRIEND* pCccCmd = (GROUP_FRIEND*)(pExHeader + 1);
	pCccCmd->ProtocolFamily = pf_friend;
	pCccCmd->ProtocolID = friend_c2s_groupfriend;

	size_t basecursor = pckgsize;

	buffer[basecursor++] = specGroup;
	strcpy(buffer + basecursor, group);
	basecursor += strlen(group) + 1;

	buffer[basecursor + 0] = specRole;
	strcpy(buffer + basecursor + 1, playerName);

	size_t appendsize = 1 + strlen(playerName) + 1;

	basecursor += appendsize;

	buffer[basecursor++] = specOver;
	g_pCoreShell->SendNewDataToServer(buffer, basecursor);*/
}

void	KPlayer::ChatRefuseFriend(int nPlayerIdx)
{
	CHAT_REFUSE_FRIEND_COMMAND	sRefuse;
	sRefuse.ProtocolType = c2s_chatrefusefriend;
	sRefuse.m_nTargetPlayerIdx = nPlayerIdx;
	if (g_pClient)
		g_pClient->SendPackToServer(&sRefuse, sizeof(CHAT_REFUSE_FRIEND_COMMAND));
}


void	KPlayer::TradeApplyOpen(char *lpszSentence, int nLength)
{
	if (this->CheckTrading())
		return;

	if (!lpszSentence)
		nLength = 0;

	TRADE_APPLY_OPEN_COMMAND	sOpen;
	sOpen.ProtocolType = c2s_tradeapplystateopen;
	if (nLength >= MAX_SENTENCE_LENGTH)
		nLength = MAX_SENTENCE_LENGTH - 1;
	sOpen.m_wLength = sizeof(TRADE_APPLY_OPEN_COMMAND) - 1 - sizeof(sOpen.m_szSentence) + nLength;
	memset(m_cMenuState.m_szSentence, 0, sizeof(m_cMenuState.m_szSentence));
	if (lpszSentence)
		memcpy(m_cMenuState.m_szSentence, lpszSentence, nLength);

	memset(sOpen.m_szSentence, 0, sizeof(sOpen.m_szSentence));
	memcpy(sOpen.m_szSentence, m_cMenuState.m_szSentence, nLength);
	if (g_pClient)
		g_pClient->SendPackToServer(&sOpen, sOpen.m_wLength + 1);
}

void	KPlayer::TradeApplyClose()
{
	TRADE_APPLY_CLOSE_COMMAND	sApply;
	sApply.ProtocolType = c2s_tradeapplystateclose;
	if (g_pClient)
		g_pClient->SendPackToServer(&sApply, sizeof(TRADE_APPLY_CLOSE_COMMAND));
}

void	KPlayer::TradeApplyStart(int nNpcIdx)
{
	if (nNpcIdx <= 0 || nNpcIdx >= MAX_NPC)
		return;
	//chan gd
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan == 1)
	{
		ccMessageBox_new("Ban khong the giao dich khi dang bay ban!");
		return;
	}
	
	TRADE_APPLY_START_COMMAND	sStart;
	sStart.ProtocolType = c2s_tradeapplystart;
	sStart.m_dwID       = Npc[nNpcIdx].m_dwID;
	if (g_pClient)
		g_pClient->SendPackToServer(&sStart, sizeof(TRADE_APPLY_START_COMMAND));
	
	KSystemMessage	sMsg;
	t_sprintf(sMsg.szMessage, "%s - %s", strCoreInfo[MSG_TRADE_SEND_APPLY].c_str(), (Npc[nNpcIdx].Name));//fix by tuanln
	sMsg.eType = SMT_NORMAL;
	sMsg.byConfirmType = SMCT_NONE;
	sMsg.byPriority = 0;
	sMsg.byParamSize = 0;

	t_sprintf(sMsg.szMessage,"%s",translate(sMsg.szMessage).c_str());

	sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
    //xin phep giao dich
	CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 3);//3
}

BOOL	KPlayer::TradeMoveMoney(int nMoney)
{
	if (!CheckTrading())
		return FALSE;
	if (this->m_cTrade.m_nTradeLock)
		return FALSE;
	// 钱锟斤拷锟斤拷锟斤拷锟斤拷
	if (nMoney < 0 || nMoney > m_ItemList.GetEquipmentMoney())
		return FALSE;
	
	TRADE_MOVE_MONEY_COMMAND	sMoney;
	
	sMoney.ProtocolType = c2s_trademovemoney;
	sMoney.m_nMoney = nMoney;
	if (g_pClient)
		g_pClient->SendPackToServer(&sMoney, sizeof(TRADE_MOVE_MONEY_COMMAND));
	
	return TRUE;
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷确锟斤拷锟斤拷取锟斤拷
//	if nDecision == 0 锟狡筹拷锟斤拷锟斤拷  if nDecision == 1 确锟斤拷锟斤拷锟斤拷  if nDecision == 2 取锟斤拷锟斤拷锟斤拷确锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::TradeDecision(int nDecision)//2
{
	if ( !CheckTrading() )
		return;
	TRADE_DECISION_COMMAND	sDecision;
	sDecision.ProtocolType = c2s_tradedecision;
	if (nDecision == 1)
	{
		sDecision.m_btDecision = 1;
	}
	else if (nDecision == 0)
	{
		sDecision.m_btDecision = 0;
	}
	else if (nDecision == 2)
	{
		sDecision.m_btDecision = 4;
	}
	if (g_pClient)
		g_pClient->SendPackToServer(&sDecision, sizeof(TRADE_DECISION_COMMAND));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷取锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::TradeApplyLock(int nLockOrNot)
{
	if (!CheckTrading())
		return;

	TRADE_DECISION_COMMAND	sDecision;
	sDecision.ProtocolType =(BYTE)c2s_tradedecision;

	if (nLockOrNot)
		sDecision.m_btDecision = 2;
	else
		sDecision.m_btDecision = 3;

	if (g_pClient)
		g_pClient->SendPackToServer(&sDecision, sizeof(TRADE_DECISION_COMMAND));
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟秸碉拷锟斤拷锟斤拷锟斤拷通知锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::s2cApplyAddTeam(BYTE* pProtocol)
{
	// 状态锟斤拷锟? (锟斤拷锟斤拷要锟斤拷锟? npc 锟侥讹拷锟介开锟斤拷状态 not end)
	if ( !m_cTeam.m_nFlag || m_cTeam.m_nFigure != TEAM_CAPTAIN)
	{
		ApplySelfTeamInfo();
		return;
	}
	
	// 寻锟斤拷 npc
	PLAYER_APPLY_ADD_TEAM	*pAddTeam = (PLAYER_APPLY_ADD_TEAM*)pProtocol;
	int nNpcNo = NpcSet.SearchID(pAddTeam->m_dwTarNpcID);
	if (nNpcNo == 0)
		return;
	
	int i, nFreeListNo;
	// 锟斤拷锟斤拷丫锟斤拷锟斤拷冢锟斤拷锟斤拷锟?
	for (i = 0; i < MAX_TEAM_APPLY_LIST; ++i)
	{
		if (m_cTeam.m_sApplyList[i].m_dwNpcID == pAddTeam->m_dwTarNpcID)
		{
			m_cTeam.m_sApplyList[i].m_nLevel = Npc[nNpcNo].m_Level;
			m_cTeam.m_sApplyList[i].m_dwTimer = MAX_APPLY_TEAM_TIME;
			strcpy(m_cTeam.m_sApplyList[i].m_szName, Npc[nNpcNo].Name);
			m_cTeam.UpdateInterface();
			m_cTeam.UpdateamUI(); //锟斤拷示锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟较?
			return;
		}
	}
	// 寻锟斤拷锟斤拷锟斤拷锟斤拷list锟斤拷位
	for (i = 0; i < MAX_TEAM_APPLY_LIST; ++i)
	{
		if (m_cTeam.m_sApplyList[i].m_dwNpcID == 0)
		{
			nFreeListNo = i;
			break;
		}
	}
	if (i >= MAX_TEAM_APPLY_LIST)	// 没锟揭碉拷锟斤拷锟斤拷锟剿匡拷位
		return;
	
	m_cTeam.m_sApplyList[nFreeListNo].m_dwNpcID = pAddTeam->m_dwTarNpcID;
	m_cTeam.m_sApplyList[nFreeListNo].m_nLevel = Npc[nNpcNo].m_Level;
	m_cTeam.m_sApplyList[nFreeListNo].m_dwTimer = MAX_APPLY_TEAM_TIME;
	strcpy(m_cTeam.m_sApplyList[nFreeListNo].m_szName, Npc[nNpcNo].Name);
	
	m_cTeam.UpdateInterface();
	m_cTeam.UpdateamUI(); //锟斤拷示锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟较?
//-------------------------------------------------//锟皆讹拷应锟斤拷
    //pPlayer = (KUiPlayerItem*)(&m_pHandlingMsg[1]);
			//g_pCoreShell->TeamOperation(TEAM_OI_APPLY_RESPONSE,(unsigned long)pPlayer, (nSelAction == 0));	//nSelAction=0锟斤拷锟斤拷应, nSelAction=1锟斤拷锟杰撅拷
   if (Player[CLIENT_PLAYER_INDEX].m_Autoplay.nCteam.nIsHuiDa==1 && Player[CLIENT_PLAYER_INDEX].m_Autoplay.nCteam.nIsDuiZhang==1)
   {
      Player[CLIENT_PLAYER_INDEX].AcceptTeamMember(pAddTeam->m_dwTarNpcID);
	  return;
   }
//-------------------------------------------------

	KSystemMessage	sMsg;
	t_sprintf(sMsg.szMessage, translate(strCoreInfo[MSG_TEAM_APPLY_ADD].c_str()).c_str(), translate(Npc[nNpcNo].Name).c_str());//fix by tuanln
	sMsg.eType = SMT_TEAM;
	sMsg.byConfirmType = SMCT_UI_TEAM_APPLY;
	sMsg.byPriority = 3;   
	sMsg.byParamSize = sizeof(KUiPlayerItem);
	//t_sprintf(sMsg.szMessage,"%s", translate(sMsg.szMessage).c_str());
    sMsg.nMsgLen=TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
	KUiPlayerItem	player;
	strcpy(player.Name, Npc[nNpcNo].Name);
	player.nIndex = 0;
	player.uId = pAddTeam->m_dwTarNpcID;
	
	CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, (long)&player);
	
	return;
}

//锟斤拷锟矫匡拷菁锟斤拷锟? --默锟斤拷
void	KPlayer::SetDefaultImmedSkill()  
{
	//锟斤拷取锟斤拷锟斤拷锟斤拷壹锟斤拷锟斤拷锟轿拷锟斤拷锟斤拷锟斤拷锟?
	int nDetailType = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetWeaponType();
	int nParticularType = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetWeaponParticular();
	
	//锟斤拷锟斤拷锟斤拷锟斤拷
	if (nDetailType == 0)
	{
		Player[CLIENT_PLAYER_INDEX].SetLeftSkill(g_nMeleeWeaponSkill[nParticularType]);
		Player[CLIENT_PLAYER_INDEX].SetRightSkill(g_nMeleeWeaponSkill[nParticularType]);
	}//远锟斤拷锟斤拷锟斤拷
	else if (nDetailType == 1)
	{
		Player[CLIENT_PLAYER_INDEX].SetLeftSkill(g_nRangeWeaponSkill[nParticularType]);
		Player[CLIENT_PLAYER_INDEX].SetRightSkill(g_nRangeWeaponSkill[nParticularType]);
	}//锟斤拷锟斤拷
	else if (nDetailType == -1)
	{
		Player[CLIENT_PLAYER_INDEX].SetLeftSkill(g_nHandSkill);
		Player[CLIENT_PLAYER_INDEX].SetRightSkill(g_nHandSkill);
	}
	//edit by tuanln set skill khi Player login game chuyen gs
	if (g_GameWorld)
	{
		auxiliarySkillData *auxiliaryData = ((KgameWorldVN *) g_GameWorld)->GetAuxiliaryData();
		for (int i = 0; i < MAX_FUZHUSKILL_COUNT; i++)
		{
			ISkill *pOrdinSkill = g_SkillManager.GetSkill(auxiliaryData[i].m_skillidx, 1);
			if (pOrdinSkill)
			{
				if (pOrdinSkill->IsAura())
				{
					g_GameWorld->auxiliaryskillCallback(auxiliaryData[i].auxiliaryskillSpr);
					//break;
				}
			}
		}
	}
}

void	KPlayer::SetShiquSkill(int nSkillID)
{

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetCurrentLevel(nSkillID) <= 0) 
		return;

	KUiGameObject Info;
	Info.uGenre = CGOG_SKILL_SHORTCUT;
	Info.uId = nSkillID;
	CoreDataChanged(GDCNI_PLAYER_IMMED_ITEMSKILL, (unsigned long)&Info, -1);

}

void KPlayer::SetLeftSkill(int nSkillID,BOOL nIsNoLogin)
{
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetCurrentLevel(nSkillID) < 0) 
		return;

    Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].ReSkillEnhance(m_nLeftSkillID,0);


	if (nIsNoLogin)
	{
		 //Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("锟斤拷锟斤拷:执锟叫憋拷锟斤拷锟皆讹拷锟揭伙拷锟斤拷锟杰成癸拷!");
		 KIniFile nAutoConfig;
		 char nConfig[128]={0};	   
		 t_sprintf(nConfig,"jx50ai/autoset/%u_set.ini",g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name));
					   
		 if  (nAutoConfig.Load(nConfig))
		 { 
			 nAutoConfig.WriteInteger("AAAA","LeftSkill_0",nSkillID); 
		 }
		 /*else
		 {
			 Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("锟斤拷锟斤拷:锟斤拷色锟斤拷锟矫诧拷锟斤拷锟斤拷!");

		 }*/
		 nAutoConfig.Save(nConfig);
		 nAutoConfig.Clear();
	}

	m_nLeftSkillID = nSkillID;	
	m_nLeftListidx = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(m_nLeftSkillID);

	SKILL_LEFT_SYNC	sLeftSkill;
	sLeftSkill.ProtocolType = c2s_skillsync;
	sLeftSkill.m_nLeftskill = nSkillID;
    sLeftSkill.m_Type=0;

	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].ReSkillEnhance(nSkillID,1);
	
	if (g_pClient)
		g_pClient->SendPackToServer(&sLeftSkill, sizeof(SKILL_LEFT_SYNC));
    
	//锟斤拷锟芥处锟斤拷
	//KUiGameObject Info;
	//Info.uGenre = CGOG_SKILL_SHORTCUT;
	//Info.uId = m_nLeftSkillID;
	//CoreDataChanged(GDCNI_PLAYER_IMMED_ITEMSKILL, (unsigned long)&Info, -1);
}


void	KPlayer::SetRightSkill(int nSkillID)
{
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetCurrentLevel(nSkillID) < 0) 
		return;

	m_nRightSkillID = nSkillID;
	m_nRightListidx = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(m_nRightSkillID);
	// 锟斤拷锟斤拷欠锟斤拷枪饣凤拷锟斤拷锟?
	ISkill * pOrdinSkill = g_SkillManager.GetSkill(nSkillID, 1);

	if (!pOrdinSkill) 
        return;
	
	if (pOrdinSkill->IsAura())
	{//锟斤拷锟斤拷枪饣凤拷锟斤拷锟? 锟斤拷锟斤拷锟斤拷使锟斤拷
		Npc[m_nIndex].SetAuraSkill(nSkillID);
	}
	//else
	//{//锟斤拷锟斤拷锟斤拷锟斤拷为锟斤拷锟角光环锟斤拷锟斤拷
	//	Npc[m_nIndex].SetAuraSkill(0);
	//}
    //锟斤拷锟芥处锟斤拷
	/*KUiGameObject Info;
	Info.uGenre = CGOG_SKILL_SHORTCUT;
	Info.uId = m_nRightSkillID;
	CoreDataChanged(GDCNI_PLAYER_IMMED_ITEMSKILL, (unsigned long)&Info, -2);
	(*/
}
//锟斤拷装 锟斤拷锟铰匡拷锟斤拷锟斤拷锟斤拷锟斤拷锟狡硷拷锟斤拷锟斤拷锟斤拷
void KPlayer::UpdateWeaponSkill()
{
	if (m_nLeftSkillID > 0)
	{
		ISkill * pISkill = g_SkillManager.GetSkill(m_nLeftSkillID, 1);
		if (!pISkill) 
            return;
		
		if (m_nLeftSkillID==1 || m_nLeftSkillID==2 || m_nLeftSkillID==53)
		{//锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟? id
			SetLeftSkill(Npc[m_nIndex].GetCurActiveWeaponSkill());
		}
		
	}
	if (m_nRightSkillID > 0)
	{//锟斤拷锟斤拷锟揭硷拷锟斤拷锟斤拷 id
		ISkill * pISkill = (KSkill *) g_SkillManager.GetSkill(m_nRightSkillID, 1);
		if (!pISkill) 
            return;
		
		//if (pISkill->IsPhysical()) //锟解功系锟斤拷锟斤拷
		if (m_nRightSkillID==1 || m_nRightSkillID==2 || m_nRightSkillID==53)
		{
			SetRightSkill(Npc[m_nIndex].GetCurActiveWeaponSkill());
		}
	}
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟借定锟斤拷前锟斤拷锟斤拷频锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::SetChatCurChannel(int nChannelNo)
{
//	m_cChat.SetCurChannel(nChannelNo);
}

//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
//-------------------------------------------------------------------------
void	KPlayer::TeamInviteAdd(DWORD dwNpcID)
{
	m_cTeam.InviteAdd(dwNpcID);
}


#define MAX_ORDINSKILL_LEVEL_ALWAYS  20//锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷约锟斤拷艿燃锟斤拷谋涠拷锟侥ｏ拷一锟斤拷锟斤拷锟斤拷艿燃锟?
//锟斤拷锟斤拷锟斤拷品 锟斤拷 锟斤拷锟斤拷锟斤拷品锟斤拷锟斤拷一锟斤拷锟斤拷锟斤拷

BOOL KPlayer::CheckThisItem(int nSetings,char *nKey)
{
     
	int nRow = g_ForbitMap.GetHeight()+1,nReg=FALSE;
	
	for (int i=2;i<nRow;++i)
	{
		int nSkilid =0;
		g_ForbitMap.GetInteger(i,nKey,0,&nSkilid);
		if (nSkilid==nSetings)
		{
			nReg =TRUE;
			break;
		}
	}
	return nReg;   
}

BOOL	KPlayer::ExecuteScriptA(char * ScriptFileName, char * szFunName, int nParam,char * szCanshu,BOOL nIsGive)
{
	if (!ScriptFileName || !ScriptFileName[0] || !szFunName  || !szFunName[0]) return FALSE;
	char nCurFileName[128]={0};
	t_sprintf(nCurFileName,"%s",ScriptFileName);
	//g_StrLower(ScriptFileName);
	g_StrLower(nCurFileName);

	KLuaScript * pScript = (KLuaScript* )g_GetScript(g_CheckFileExist(nCurFileName));
	
	if (pScript==NULL)
	{
		//printf("-------锟脚憋拷锟斤拷锟斤拷锟斤拷,执锟斤拷[%s][%s]失锟斤拷!-------- \n",ScriptFileName,szFunName);
		return FALSE;
	}

	pScript=NULL;


	return ExecuteScriptB(g_CheckFileExist(nCurFileName), szFunName, nParam,szCanshu,nIsGive);	
}
//锟酵伙拷锟斤拷锟斤拷执锟叫脚憋拷锟斤拷锟斤拷
#define MAX_TRYEXECUTESCRIPT_COUNT 5
BOOL	KPlayer::ExecuteScriptB(DWORD dwScriptId, char * szFunName, int nParam,char * szCanshu,BOOL nIsGive)
{
		int nTopIndex = 0;
//		m_btTryExecuteScriptTimes = 0;
		bool bExecuteScriptMistake = true;
		KLuaScript * pScript = (KLuaScript* )g_GetScript(dwScriptId);

		if (pScript==NULL)
		{
			printf("-------锟脚憋拷锟斤拷锟斤拷锟斤拷,执锟斤拷[%s]失锟斤拷!-------- \n",szFunName);
			return FALSE;
		}

     try
	 {
		if (pScript)
		{
			if (nIsGive)
			    Npc[m_nIndex].m_ActionScriptID = dwScriptId;

			Lua_PushNumber(pScript->m_LuaState, m_nPlayerIndex);  //锟斤拷锟斤拷锟斤拷锟斤拷
			pScript->SetGlobalName(SCRIPT_PLAYERINDEX);
			
			Lua_PushNumber(pScript->m_LuaState, m_dwID);
			pScript->SetGlobalName(SCRIPT_PLAYERID);
			
			Lua_PushNumber(pScript->m_LuaState, Npc[m_nIndex].m_SubWorldIndex);
			pScript->SetGlobalName(SCRIPT_SUBWORLDINDEX);

			nTopIndex=pScript->SafeCallBegin();

			if (!szCanshu ||!szCanshu[0])
			{
				if (pScript->CallFunction(szFunName,0,"")) 
				{
					bExecuteScriptMistake = false;
				}
			}
			else if (pScript->CallFunction(szFunName,0,"ds",nParam,szCanshu)) 
			{
				bExecuteScriptMistake = false;
			}
			nTopIndex=pScript->SafeCallBegin();
			pScript->SafeCallEnd(nTopIndex);
			//lua_pop(pScript->m_LuaState, -1); //锟斤拷栈锟斤拷锟斤拷锟斤拷1锟斤拷元锟斤拷 -1锟斤拷锟秸?
		}
		
		if (bExecuteScriptMistake)
		{
//			m_bWaitingPlayerFeedBack = false;
//			m_btTryExecuteScriptTimes = 0;
			Npc[m_nIndex].m_ActionScriptID = 0;
			return FALSE;
		}
		
		return TRUE;
	}
	catch(...)
	{
		if (pScript)
		{
			nTopIndex=pScript->SafeCallBegin();	
			pScript->SafeCallEnd(nTopIndex);
		}
		
		printf("执锟叫脚憋拷锟斤拷锟斤拷锟斤拷锟斤拷B,Script[%s]!\n",szFunName);
	//	printf("Exception Have Caught When Execute Script[%d],[%s]!!!!!", dwScriptId,szFunName);
//		m_bWaitingPlayerFeedBack = false;
//		m_btTryExecuteScriptTimes = 0;
		Npc[m_nIndex].m_ActionScriptID = 0;
		return FALSE;
	}

	return TRUE;
}

BOOL KPlayer::ExecuteScriptD(DWORD dwScriptId, char * szFunName, char *  szParams,char * snParams,int inParams,int njb,int njxb,int inval,int invala,BOOL nIsGive)
{

//		m_btTryExecuteScriptTimes = 0;
		bool bExecuteScriptMistake = true;
		KLuaScript * pScript = (KLuaScript* )g_GetScript(dwScriptId);
		int nTopIndex = 0;

		if (pScript==NULL)
		{
			printf("-------锟脚憋拷锟斤拷锟斤拷锟斤拷,D执锟斤拷[%s]失锟斤拷!-------- \n",szFunName);
			return FALSE;
		}

	try
	{
		if (pScript)
		{
			if (nIsGive)
			   Npc[m_nIndex].m_ActionScriptID = dwScriptId;  //锟斤拷值锟斤拷锟斤拷锟斤拷锟街达拷薪疟锟?

			Lua_PushNumber(pScript->m_LuaState, m_nPlayerIndex);
			pScript->SetGlobalName(SCRIPT_PLAYERINDEX);
			
			Lua_PushNumber(pScript->m_LuaState, m_dwID);
			pScript->SetGlobalName(SCRIPT_PLAYERID);
			
			Lua_PushNumber(pScript->m_LuaState, Npc[m_nIndex].m_SubWorldIndex);
			pScript->SetGlobalName(SCRIPT_SUBWORLDINDEX);
			
			nTopIndex=pScript->SafeCallBegin();
			
			if (!szParams || !szParams[0]) 
			{
				if (pScript->CallFunction(szFunName,0,"%d",0))  //一锟斤拷锟斤拷锟斤拷
				{
					bExecuteScriptMistake = false;
				}
			}
			else if (pScript->CallFunction(szFunName,0,"ssddddd",szParams,snParams,inParams,njb,njxb,inval,invala))  //锟叫诧拷锟斤拷
			{
					bExecuteScriptMistake = false;
			}
		  nTopIndex=pScript->SafeCallBegin();	
		  pScript->SafeCallEnd(nTopIndex); 
		  //lua_pop(pScript->m_LuaState, -1); //锟斤拷栈锟斤拷锟斤拷锟斤拷1锟斤拷元锟斤拷 -1锟斤拷锟秸?
		}
		
		if (bExecuteScriptMistake)
		{
//			m_bWaitingPlayerFeedBack = false;
//			m_btTryExecuteScriptTimes = 0;
			Npc[m_nIndex].m_ActionScriptID = 0;
			return FALSE;
		}
		 return TRUE;
	}
	catch(...)
	{

		if (pScript)
		{
			nTopIndex=pScript->SafeCallBegin();	
		    pScript->SafeCallEnd(nTopIndex);
			printf("执锟叫脚憋拷锟斤拷锟斤拷锟斤拷锟斤拷C,Script[%s],[%s]!\n", pScript->m_szScriptName,szFunName);

			//pScript->Exit(); //锟酵放脚憋拷锟斤拷源
		}
		//printf("Exception Have Caught When Execute Script[%d],[%s]", dwScriptId,szFunName);
//		m_bWaitingPlayerFeedBack = false;
//		m_btTryExecuteScriptTimes = 0;
		Npc[m_nIndex].m_ActionScriptID = 0;
		return FALSE;
	}

	return TRUE;
}

BOOL KPlayer::ExeNoBackScript(char * ScriptFileName, char * szFunName,int nKind,int nParama,int nParamb,int nParamc)
{
	if (!ScriptFileName || !ScriptFileName[0] || !szFunName  || !szFunName[0]) return FALSE;  
	char nCurFileName[128]={0};
	t_sprintf(nCurFileName, "%s", ScriptFileName);
	g_StrLower(nCurFileName);
	DWORD dwScriptId = g_CheckFileExist(nCurFileName);

	KLuaScript * pScript=NULL;
	pScript = (KLuaScript* )g_GetScript(dwScriptId);
	if (pScript==NULL)
	{
		printf("-------Script error,[%s][%s]!-------- \n",ScriptFileName,szFunName);
		return FALSE;
	}
    //锟斤拷始执锟叫脚憋拷
	bool bExecuteScriptMistake = true;
	int nSafeIndex = 0;
	int bResult=1;
	try
	{
		if (pScript)
		{
			Lua_PushNumber(pScript->m_LuaState, m_nPlayerIndex);
			pScript->SetGlobalName(SCRIPT_PLAYERINDEX);  //PlayerIndex
			Lua_PushNumber(pScript->m_LuaState, m_dwID);
			pScript->SetGlobalName(SCRIPT_PLAYERID);
			Lua_PushNumber(pScript->m_LuaState, Npc[m_nIndex].m_SubWorldIndex);
			pScript->SetGlobalName(SCRIPT_SUBWORLDINDEX);
			nSafeIndex=pScript->SafeCallBegin();

		    if (pScript->CallFunction(szFunName,1, "dddd", nKind,nParama,nParamb,nParamc))  //锟叫诧拷锟斤拷
			{
				bExecuteScriptMistake = false;
			}

			if (bExecuteScriptMistake == false)
			{
				char *bResultchar=NULL; 
				if (Lua_IsNumber(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState)) == 1)
				{//Lua_PushNumber
					bResult = (int)Lua_ValueToNumber(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
				}
				else if (Lua_IsString(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState)) == 1)  // 锟街凤拷锟斤拷锟斤拷锟斤拷
				{//Lua_PushSting
					bResultchar = (char *)Lua_ValueToString(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
					bResult     = atoi(bResultchar);
				}
			}
			nSafeIndex=pScript->SafeCallBegin();
			pScript->SafeCallEnd(nSafeIndex); 
			return bResult;
		}

		if (bExecuteScriptMistake)
		{
			printf("script error,Script[%s][%s]!\n",ScriptFileName,szFunName);
		}
		return TRUE;
	}
	catch(...)
	{
		if (pScript)
		{
			nSafeIndex=pScript->SafeCallBegin();	
			pScript->SafeCallEnd(nSafeIndex);
		}
		printf("script error,Script[%s]!\n",ScriptFileName);
		return TRUE;
	}
}

BOOL KPlayer::ExecuteScriptC(char * ScriptFileName, char * szFunName, char *  szParams,char *  snParams, int inParams,int njb,int njxb,int inval,int invala,BOOL nIsGive)
{

	//if  (Npc[m_nIndex].m_nPeopleIdx >0)
	//	return FALSE;
	if (!ScriptFileName || !ScriptFileName[0] || !szFunName  || !szFunName[0]) return FALSE;  
	char nCurFileName[128]={0};
	t_sprintf(nCurFileName, "%s", ScriptFileName);
	g_StrLower(nCurFileName);
	//g_StrLower(ScriptFileName);
	DWORD dwScriptId = g_CheckFileExist(nCurFileName);

	KLuaScript * pScript=NULL;
			       pScript = (KLuaScript* )g_GetScript(dwScriptId);
	if (pScript==NULL)
	{
		printf("-------Script error,[%s][%s]!-------- \n",ScriptFileName,szFunName);
		return FALSE;
	}
	pScript=NULL;

	return ExecuteScriptD(dwScriptId, szFunName, szParams,snParams,inParams,njb,njxb,inval,invala,nIsGive);
}
////////////////////////锟斤拷品锟揭硷拷执锟叫脚憋拷/////////////////////////////////////////////////
BOOL	KPlayer::ExeItemScriptA(char * ScriptFileName, char * szFunName, char *  szParams,char *  snParams, int inParams,int njb,int njxb,int inGenre,int inDetail,int inParticular,int inStackNum,int inItemX,int inItemY)
{
	if (!ScriptFileName || !ScriptFileName[0] || !szFunName  || !szFunName[0]) return FALSE;
	char nCurFileName[128]={0};
	t_sprintf(nCurFileName, "%s", ScriptFileName);
	//g_StrLower(ScriptFileName);
	g_StrLower(nCurFileName);
	DWORD dwScriptId = g_CheckFileExist(nCurFileName);
	return ExeItemScript(dwScriptId, szFunName, szParams,snParams,inParams,njb,njxb,inGenre,inDetail,inParticular,inStackNum,inItemX,inItemY);
}

BOOL KPlayer::ExeItemScript(DWORD dwScriptId, char * szFunName, char *  szParams,char * snParams,int inParams,int njb,int njxb,int inGenre,int inDetail,int inParticular,int inStackNum,int inItemX,int inItemY)
{
//		m_btTryExecuteScriptTimes = 0;
		bool bExecuteScriptMistake = true;
		KLuaScript * pScript=NULL;
			       pScript = (KLuaScript* )g_GetScript(dwScriptId);
		int nSafeIndex = 0;
		int bResult=1; 

		if (pScript==NULL)
		{
			DWORD dwScriptIdx = g_CheckFileExist("\\script\\item\\noscript.lua");
			pScript = (KLuaScript* )g_GetScript(dwScriptIdx);
			if (pScript)
			{
			//printf("-------锟斤拷品锟脚憋拷锟斤拷锟斤拷锟斤拷,锟芥换:\\script\\item\\noscript.lua 锟缴癸拷!-------- \n");
			}
			else
			{
			  printf("-------锟斤拷品锟脚憋拷锟斤拷锟斤拷锟斤拷!-------- \n");
			  return TRUE;
			} 
		}

  try
  {
		if (pScript)
		{
			//锟斤拷栈

			Npc[m_nIndex].m_ActionScriptID = dwScriptId;
			Lua_PushNumber(pScript->m_LuaState, m_nPlayerIndex);
			pScript->SetGlobalName(SCRIPT_PLAYERINDEX);
			
			Lua_PushNumber(pScript->m_LuaState, m_dwID);
			pScript->SetGlobalName(SCRIPT_PLAYERID);
			
			Lua_PushNumber(pScript->m_LuaState, Npc[m_nIndex].m_SubWorldIndex);
			pScript->SetGlobalName(SCRIPT_SUBWORLDINDEX);
			
			//myPrintLuaStackA(pScript->m_LuaState);

			nSafeIndex=pScript->SafeCallBegin();
			
			//printf("-------使锟斤拷锟斤拷品前:栈锟斤拷原锟斤拷元锟斤拷锟斤拷:%d 锟斤拷--------\n",nSafeIndex);


			if ( (!szParams) || !szParams[0]) 
			{
				if (pScript->CallFunction(szFunName,1,""))  //锟秸诧拷锟斤拷
				{
					bExecuteScriptMistake = false;
				}
			}
			else
			{
				if (( (!snParams) || !snParams[0]) )
                     snParams="";
				if (( (!szParams) || !szParams[0]) )
					 szParams="";

				if (pScript->CallFunction(szFunName,1, "ssdddddddddd", szParams,snParams,inParams,njb,njxb,inGenre,inDetail,inParticular,inStackNum,inItemX,inItemY,0))  //锟叫诧拷锟斤拷
				{
					bExecuteScriptMistake = false;
				}
			}
		  ///////////////////锟脚憋拷锟斤拷锟斤拷值////////////////////////
          if (bExecuteScriptMistake == false)
		  {
			char *bResultchar=NULL; 
			//const char * szType = lua_typename(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
			if (Lua_IsNumber(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState)) == 1)
			{//Lua_PushNumber
				bResult = (int)Lua_ValueToNumber(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
			}
			else if (Lua_IsString(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState)) == 1)  // 锟街凤拷锟斤拷锟斤拷锟斤拷
			{//Lua_PushSting
				bResultchar = (char *)Lua_ValueToString(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
			    bResult     = atoi(bResultchar);
			}
		  }
		  //myPrintLuaStackA(pScript->m_LuaState);
         /////////////////////////////////////////////////
		  nSafeIndex=pScript->SafeCallBegin();
		  //printf("-------使锟斤拷锟斤拷品锟斤拷:栈锟斤拷原锟斤拷元锟斤拷锟斤拷:%d 锟斤拷--------\n",nSafeIndex);
		  pScript->SafeCallEnd(nSafeIndex); 
		  //lua_pop(pScript->m_LuaState, -1); //锟斤拷栈锟斤拷锟斤拷锟斤拷1锟斤拷元锟斤拷 -1锟斤拷锟秸?
		  return bResult;

		}

		if (bExecuteScriptMistake)
		{
//			m_bWaitingPlayerFeedBack = false;
//			m_btTryExecuteScriptTimes = 0;
			Npc[m_nIndex].m_ActionScriptID = 0;
			printf("执锟斤拷锟揭硷拷锟斤拷品锟脚憋拷失锟斤拷,Script[%s]!\n",szFunName);
		}
		 return TRUE;
}
catch(...)
{
	if (pScript)
	{
		nSafeIndex=pScript->SafeCallBegin();	
		pScript->SafeCallEnd(nSafeIndex);
	}
	printf("执锟斤拷锟揭硷拷锟斤拷品锟脚憋拷失锟斤拷,Script[%s]!\n",szFunName);
	//	printf("Exception Have Caught When Execute Script[%d],[%s]!!!!!", dwScriptId,szFunName);
//	m_bWaitingPlayerFeedBack = false;
//	m_btTryExecuteScriptTimes = 0;
	Npc[m_nIndex].m_ActionScriptID = 0;
	return TRUE;
}

}
//锟酵伙拷锟斤拷执锟叫脚憋拷
int  KPlayer::ClientExeItemScript(char *nScriptPath,char *nFunName,int nPaparm,int ninVal,char *nstrVala)
{  
	    if (!nScriptPath)
			return 0;
		char nScriptNewPath[128]={0};
		t_sprintf(nScriptNewPath,"%s",nScriptPath);
		bool bExecuteScriptMistake = true;
		KLuaScript * pScript=NULL;
		g_StrLower(nScriptNewPath);   //锟斤拷写转小写  g_StrLower
		DWORD dwScriptId   = g_CheckFileExist(nScriptNewPath);
			       pScript = (KLuaScript* )g_GetScript(dwScriptId);
		int nSafeIndex = 0;
		int bResult=1; 
 
		if (pScript==NULL)
		{
			DWORD dwScriptIdx = g_CheckFileExist("script\\item\\noscript.lua");
			pScript = (KLuaScript* )g_GetScript(dwScriptIdx);

			if (!pScript)
			{
				char nMsg[128]={0};
				t_sprintf(nMsg,"---%s.lua khong ton tai--",nScriptNewPath);
			    m_ItemList.ClientShowMsg(nMsg);
			    return FALSE;
			} 
		}

  try
  {
		if (pScript)
		{
			//锟斤拷栈

			Npc[m_nIndex].m_ActionScriptID = dwScriptId;
			Lua_PushNumber(pScript->m_LuaState, m_nPlayerIndex);
			pScript->SetGlobalName(SCRIPT_PLAYERINDEX);
			
			Lua_PushNumber(pScript->m_LuaState, m_dwID);
			pScript->SetGlobalName(SCRIPT_PLAYERID);
			
			Lua_PushNumber(pScript->m_LuaState, Npc[m_nIndex].m_SubWorldIndex);
			pScript->SetGlobalName(SCRIPT_SUBWORLDINDEX);
			
			//myPrintLuaStackA(pScript->m_LuaState);

			nSafeIndex=pScript->SafeCallBegin();
			
			//printf("-------使锟斤拷锟斤拷品前:栈锟斤拷原锟斤拷元锟斤拷锟斤拷:%d 锟斤拷--------\n",nSafeIndex);
		 if (pScript->CallFunction(nFunName,1, "dds",nPaparm,ninVal,nstrVala))  //锟叫凤拷锟斤拷值
  //锟叫诧拷锟斤拷
		 {
			 bExecuteScriptMistake = false;
		 }
		  ///////////////////锟脚憋拷锟斤拷锟斤拷值////////////////////////
          if (bExecuteScriptMistake == false)
		  {
			char *bResultchar=NULL; 
			//const char * szType = lua_typename(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
			if (Lua_IsNumber(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState)) == 1)
			{//Lua_PushNumber
				bResult = (int)Lua_ValueToNumber(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
			}
			else if (Lua_IsString(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState)) == 1)  // 锟街凤拷锟斤拷锟斤拷锟斤拷
			{//Lua_PushSting
				bResultchar = (char *)Lua_ValueToString(pScript->m_LuaState, Lua_GetTopIndex(pScript->m_LuaState));
			    bResult     = atoi(bResultchar);
			}
		  }
		  nSafeIndex=pScript->SafeCallBegin();
		  pScript->SafeCallEnd(nSafeIndex); 
		  return bResult;

		}

		if (bExecuteScriptMistake)
		{
//			m_bWaitingPlayerFeedBack = false;
//			m_btTryExecuteScriptTimes = 0;
			Npc[m_nIndex].m_ActionScriptID = 0;
			m_ItemList.ClientShowMsg("----------Script thuc thi loi!-------- ");
		}
		 return TRUE;
}
catch(...)
{
	if (pScript)
	{
		nSafeIndex=pScript->SafeCallBegin();	
		pScript->SafeCallEnd(nSafeIndex);
	}
	m_ItemList.ClientShowMsg("----------Script thuc thi loi!-------- ");
//	m_bWaitingPlayerFeedBack = false;
//	m_btTryExecuteScriptTimes = 0;
	Npc[m_nIndex].m_ActionScriptID = 0;
	return TRUE;
}

	   /* ZeroMemory(szClienResult,sizeof(szClienResult));
	    KLuaScript nClentLua;
	    nClentLua.Init();                                                    //锟斤拷始锟斤拷 注锟斤拷锟阶硷拷锟斤拷锟斤拷锟?
		nClentLua.RegisterFunctions(GameScriptFuns,g_GetGameScriptFunNum()); //锟斤拷C锟脚憋拷锟斤拷锟斤拷注锟结到锟脚憋拷锟斤拷

		if (nClentLua.Load(nScriptPath))
		{
			//m_ItemList.ClientShowMsg("锟脚憋拷执锟叫成癸拷C");
			t_sprintf(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ScriptPicPath,nScriptPath);
			//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActionScriptID =g_FileName2Id(nScriptPath);
			int nSafeIndex = 0;
			nSafeIndex=nClentLua.SafeCallBegin();
			//执锟斤拷锟斤拷锟斤拷疟锟斤拷暮锟斤拷锟?				
			nClentLua.CallFunction(nFunName,1, "dds",nPaparm,ninVal,nstrVala);  //锟叫凤拷锟斤拷值
			const char * szType = lua_typename(nClentLua.m_LuaState, Lua_GetTopIndex(nClentLua.m_LuaState));
			if (Lua_IsNumber(nClentLua.m_LuaState, Lua_GetTopIndex(nClentLua.m_LuaState)) == 1)
			{//Lua_PushNumber
				int nResult = (int)Lua_ValueToNumber(nClentLua.m_LuaState, Lua_GetTopIndex(nClentLua.m_LuaState));
				t_sprintf(szClienResult, "%d", nResult);  //int锟斤拷锟斤拷
			}
			else if (Lua_IsString(nClentLua.m_LuaState, Lua_GetTopIndex(nClentLua.m_LuaState)) ==1)//锟街凤拷锟斤拷锟斤拷锟斤拷
			{
				t_sprintf(szClienResult, (char *)Lua_ValueToString(nClentLua.m_LuaState, Lua_GetTopIndex(nClentLua.m_LuaState)));
			}
			else
				t_sprintf(szClienResult,"<color=Red>锟脚憋拷锟斤拷锟捷达拷锟斤拷GC,锟斤拷锟斤拷系GM锟斤拷锟斤拷!<color>");  
			    //m_ItemList.ClientShowMsg("执锟叫脚憋拷锟缴癸拷GC!");
			    nSafeIndex=nClentLua.SafeCallBegin();
			    nClentLua.SafeCallEnd(nSafeIndex);
		}
		else
		{
		  ZeroMemory(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ScriptPicPath,sizeof(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ScriptPicPath));
		  //Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActionScriptID=0;
		  m_ItemList.ClientShowMsg("执锟叫脚憋拷失锟斤拷GC,锟斤拷锟斤拷系GM锟斤拷锟斤拷!");
		}
		//m_ItemList.ClientShowMsg("锟脚憋拷执锟叫成癸拷");
		nClentLua.Exit();
		return atoi(szClienResult);*/ 
}

//锟斤拷示栈锟斤拷息锟侥猴拷锟斤拷
void KPlayer::myPrintLuaStackA(lua_State *L)
{
    int stackTop=lua_gettop(L);//锟斤拷取栈锟斤拷锟斤拷锟斤拷锟斤拷值
    int index,t;
    printf("--栈锟斤拷(v)(%d)--\n",stackTop);
    //锟斤拷示栈锟叫碉拷元锟斤拷
    for(index=stackTop;index>0;--index)
	{  t=lua_type(L,index);
	    printf("(i:%d) %s(%s)\n",index,lua_typename(L,t),lua_tostring(L,index));	     
	}
    printf("--栈锟斤拷--\n");
}
/////////////////////////////////////////////////////////////////
//GM执锟叫脚憋拷
BOOL	KPlayer::DoScript(char * ScriptCommand)
{

	return TRUE;
/*	if (NULL == ScriptCommand) return FALSE;
	KLuaScript *Script = new KLuaScript;
	Script->Init();
	Script->RegisterFunctions(GameScriptFuns, g_GetGameScriptFunNum());
	
	//GM Standand Script Functions 
//	Script->Load("\\script\\system\\startserver--.lua.lua");  //GM执锟叫匡拷始锟斤拷戏锟脚憋拷
	
	
	Lua_PushNumber(Script->m_LuaState, m_nPlayerIndex);
	Script->SetGlobalName(SCRIPT_PLAYERINDEX);
	Lua_PushNumber(Script->m_LuaState, m_dwID);
	Script->SetGlobalName(SCRIPT_PLAYERID);	
	Lua_PushNumber(Script->m_LuaState, Npc[m_nIndex].m_SubWorldIndex);
	Script->SetGlobalName(SCRIPT_SUBWORLDINDEX);
	
	if (Script->LoadBuffer((PBYTE)ScriptCommand, strlen(ScriptCommand))) 
	{
		BOOL bResult = Script->ExecuteCode();	
		delete Script; //Question!
         Script=NULL;
		return bResult;
	}
	delete Script; //Question!
	Script=NULL;
	return FALSE;*/
}


void	KPlayer::DoScriptAction(PLAYER_SCRIPTACTION_SYNC * pUIInfo) //要锟斤拷锟斤拷示某锟斤拷UI锟斤拷锟斤拷
{
	if (!pUIInfo) return;
	
	//锟斤拷锟斤拷锟斤拷锟剿脚憋拷时
	if (pUIInfo->m_bParam2 < 1)
	{//锟酵伙拷锟剿脚憋拷要锟斤拷锟斤拷示锟脚憋拷 直锟斤拷锟斤拷锟斤拷
		OnScriptAction((PLAYER_SCRIPTACTION_SYNC *)pUIInfo);
	}
	
}

//锟斤拷锟斤拷锟斤拷锟剿伙拷知锟斤拷医锟斤拷锟経I选锟斤拷锟斤拷某锟斤拷螅锟斤拷锟街达拷薪疟锟斤拷锟斤拷锟絶~
void KPlayer::ProcessPlayerSelectFromUI(BYTE* pProtocol)			// 锟斤拷锟斤拷锟斤拷掖锟窖★拷锟剿碉拷选锟斤拷某锟斤拷时锟侥诧拷锟斤拷	
{
	PLAYER_SELECTUI_COMMAND * pSelUI = (PLAYER_SELECTUI_COMMAND*) pProtocol;
//	m_bWaitingPlayerFeedBack = false;
	//锟斤拷锟斤拷锟斤拷馗锟斤拷锟斤拷锟斤拷锟绞撅拷顺锟斤拷媒疟锟街达拷谢锟斤拷锟?
	if (pSelUI->nSelectIndex < 0) 
		m_nAvailableAnswerNum = 0;

	if (m_nAvailableAnswerNum > pSelUI->nSelectIndex)
	{
		if (m_szTaskAnswerFun[pSelUI->nSelectIndex][0])
		{
			//g_SetFilePath("\\script");
			if (m_nIndex)
			{
			      //m_ItemList.ClientShowMsg(Npc[m_nIndex].m_ScriptPicPath);
				  //m_ItemList.ClientShowMsg(m_szTaskAnswerFun[pSelUI->nSelectIndex]);
				  char nstrPath[256]={0};
				  Npc[m_nIndex].GetstrInfo(STR_SCRIPTTATH_CLIENT,nstrPath);
				  ClientExeItemScript(nstrPath,m_szTaskAnswerFun[pSelUI->nSelectIndex],pSelUI->nSelectIndex,0,m_szTaskAnswerCanshu[pSelUI->nSelectIndex]) ;
			}
			/*else
			{//锟酵伙拷锟斤拷执锟斤拷
			     Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\Fs_NewTaskWindow.lua","newtaskrequestinfo",0,0,"") ;
			} */
		}
	}
}
//锟酵伙拷锟斤拷

void	KPlayer::OnSelectFromUI(PLAYER_SELECTUI_COMMAND * pSelectUI, UIInfo eUIInfo)
{
	if (!pSelectUI) return;
	
	switch(eUIInfo)
	{
	case UI_SELECTDIALOG:
		{
			if (g_bUISelIntelActiveWithServer)
			{
				pSelectUI->ProtocolType = (BYTE)c2s_playerselui;
			    if (g_pClient)
					g_pClient->SendPackToServer((BYTE*)pSelectUI, sizeof(PLAYER_SELECTUI_COMMAND));
			}
			else
			{
				ProcessPlayerSelectFromUI((BYTE *)pSelectUI);
			}
		}
		break;
	case UI_TALKDIALOG:
		{
			if (g_bUISpeakActiveWithServer)
			{
				pSelectUI->ProtocolType = (BYTE)c2s_playerselui;
				if (g_pClient)
     				g_pClient->SendPackToServer((BYTE*)pSelectUI, sizeof(PLAYER_SELECTUI_COMMAND));
			}
			else
			{
				ProcessPlayerSelectFromUI((BYTE *)pSelectUI);
			}
			
		}break;
	}
}


//-------------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟斤拷锟酵ㄖ筹拷锟斤拷锟斤拷锟斤拷锟斤拷锟?
//-------------------------------------------------------------------------
void	KPlayer::ChatFriendOnLine(DWORD dwID, int nFriendIdx)
{
	/*if (nFriendIdx <= 0)
		return;
	for (int i = 0; i < MAX_FRIEND_TEAM; ++i)
	{
		if (m_cChat.m_cFriendTeam[i].m_nFriendNo == 0)
			continue;
		CChatFriend	*pFriend;
		pFriend = (CChatFriend*)m_cChat.m_cFriendTeam[i].m_cEveryOne.GetHead();
		while (pFriend)
		{
			if (pFriend->m_dwID == dwID)
			{
				pFriend->m_nPlayerIdx = nFriendIdx;
				// 通知锟斤拷锟斤拷锟叫猴拷锟斤拷锟斤拷锟斤拷
				KUiPlayerItem	sPlayer;
				strcpy(sPlayer.Name, pFriend->m_szName);
				sPlayer.uId = dwID;
				sPlayer.nIndex = nFriendIdx;
				sPlayer.nData = CHAT_S_ONLINE;

				CoreDataChanged(GDCNI_CHAT_FRIEND_STATUS, (unsigned long)&sPlayer, i);
				
				KSystemMessage	sMsg;
				t_sprintf(sMsg.szMessage, MSG_CHAT_FRIEND_ONLINE, pFriend->m_szName);
				sMsg.eType = SMT_NORMAL;
				sMsg.byConfirmType = SMCT_NONE;
				sMsg.byPriority = 0;
				sMsg.byParamSize = 0;
				sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
				CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
				return;
			}
			pFriend = (CChatFriend*)pFriend->GetNext();
		}
	}*/
}

// 锟斤拷玫锟角帮拷锟斤拷锟斤拷锟斤拷锟?
void	KPlayer::GetFactionName(char *lpszName, int nSize)
{
	this->m_cFaction.GetCurFactionName(lpszName);
	return;
}


void	KPlayer::OnScriptAction(PLAYER_SCRIPTACTION_SYNC * pMsg)
{
	if (!g_GameWorld) return;

	PLAYER_SCRIPTACTION_SYNC * pScriptAction = (PLAYER_SCRIPTACTION_SYNC *)pMsg;

	char szString[1024]={0};
	ZeroMemory(szString,sizeof(szString));
	//ccMessageBox_new("锟津开对伙拷锟斤拷","锟津开对伙拷锟斤拷...");
	switch(pScriptAction->m_nOperateType)
	{
	case SCRIPTACTION_UISHOW:
		{
			switch(pScriptAction->m_bUIId)
			{
			case UI_SELECTDIALOG://通知锟酵伙拷锟斤拷锟斤拷示选锟今窗匡拷
				{
					KUiQuestionAndAnswer	*pQuest = NULL;
					KUiNpcSpr               *pImage = NULL;
					if (pScriptAction->m_nBufferLen <= 0 || pScriptAction->m_nBufferLen>=1024) break;
					
					if (pScriptAction->m_bOptionNum <= 0)
						pQuest = (KUiQuestionAndAnswer *)malloc(sizeof(KUiQuestionAndAnswer));
					else
						pQuest = (KUiQuestionAndAnswer *)malloc(sizeof(KUiQuestionAndAnswer) + sizeof(KUiAnswer) * (pScriptAction->m_bOptionNum - 1));
					
					if (pQuest==NULL)
						break;
					pImage = (KUiNpcSpr *)malloc(sizeof(KUiNpcSpr));
					if (pImage==NULL)
						break;
					memset(pQuest,0,sizeof(KUiQuestionAndAnswer));
					memset(pImage,0,sizeof(KUiNpcSpr));

					char *strContent=NULL;
					      strContent=(char *)malloc(1024);
				    if (strContent==NULL)
					    break;	 
					ZeroMemory(strContent,sizeof(strContent));
					char * pAnswer = NULL;
					pQuest->AnswerCount = 0;
					//锟斤拷锟斤拷息为锟街凤拷锟斤拷
					int nCurAnswerLen = 0;//strlen(pScriptAction->m_pContent)-pScriptAction->m_nBufferLen -1;
					if (pScriptAction->m_bParam1 == 0)
					{
						//g_StrCpyLen(strContent, pScriptAction->m_pContent, pScriptAction->m_nBufferLen + 1); //锟斤拷锟斤拷锟斤拷锟斤拷
						memcpy(&strContent[0],pScriptAction->m_pContent, pScriptAction->m_nBufferLen);
						strContent[pScriptAction->m_nBufferLen]='\0';
						pAnswer = strstr(strContent,"|"); 

						if (!pAnswer)
						{
							pScriptAction->m_bOptionNum = 0;
							pQuest->AnswerCount = 0;
						}
						else
							*pAnswer++ = 0;

						//g_StrCpyLen(pQuest->Question, strContent, sizeof(pQuest->Question));  //锟斤拷锟斤拷锟斤拷锟斤拷
						memcpy(&pQuest->Question[0],strContent,sizeof(pQuest->Question));
						pQuest->QuestionLen = TEncodeText_(pQuest->Question, strlen(pQuest->Question));
						pQuest->Question[pQuest->QuestionLen]='\0';
					}
	
					else 
					{
						g_StrCpyLen(pQuest->Question, g_GetStringRes(*(int *)pScriptAction->m_pContent, szString, sizeof(szString)), sizeof(pQuest->Question));
						pQuest->QuestionLen = TEncodeText_(pQuest->Question, strlen(pQuest->Question));
						g_StrCpyLen(strContent, pScriptAction->m_pContent + sizeof(int), pScriptAction->m_nBufferLen - sizeof(int) + 1);
						pAnswer = strContent + 1;
					}
					// 锟斤拷锟斤拷为选锟斤拷锟斤拷锟斤拷锟?
					for (int i = 0; i < pScriptAction->m_bOptionNum; ++i)   //选锟斤拷母锟斤拷锟?
					{
						char * pNewAnswer = strstr(pAnswer,"|");
						//pAnswer 前锟斤拷锟斤拷锟斤拷锟? pNewAnswer 锟斤拷锟斤拷锟斤拷锟斤拷锟?(锟斤拷锟斤拷 | )
						if (pNewAnswer)                                     //锟斤拷锟斤拷锟斤拷
						{
							*pNewAnswer = 0;                                //去锟斤拷 | 锟斤拷锟斤拷
							strcpy(pQuest->Answer[i].AnswerText,pAnswer);  // 锟斤拷锟斤拷锟斤拷
							pQuest->Answer[i].AnswerLen = -1;
                            pAnswer = pNewAnswer+1; //去锟斤拷一锟斤拷 |
						}
						else
						{//锟斤拷锟揭伙拷锟窖★拷锟?
#ifdef WIN32
							strcpy(pQuest->Answer[i].AnswerText,pAnswer);
							pQuest->Answer[i].AnswerLen = -1;
                            pQuest->AnswerCount = i + 1;	
#else
							strcpy(pQuest->Answer[i].AnswerText,pAnswer);
							pQuest->Answer[i].AnswerLen = -1;
							pQuest->AnswerCount = i + 1;
#endif
		     				break;
						}
					}//end for

					if (pScriptAction->m_bParam2>=1)
					   g_bUISelIntelActiveWithServer =TRUE;

					//g_bUISelIntelActiveWithServer = pScriptAction->m_bParam2;
					g_bUISelLastSelCount = pQuest->AnswerCount;
                    /*******************************************Code by thienthanden2*******************************************************/ 
                    char szBuffer[256]={0}; 
					ZeroMemory(szBuffer,sizeof(szBuffer));

					if  (pScriptAction->m_szSprPath[0] && strstr(pScriptAction->m_szSprPath,".spr"))
					{
						strcpy(pImage->ImageFile, pScriptAction->m_szSprPath);
						pImage->MaxFrame = 1;
						goto Next;
					}
					else if (!pScriptAction->m_szSprPath[0] && m_nImageNpcID)  //spr 锟斤拷锟斤拷 NPC锟斤拷锟斤拷
                    { //m_NpcSettingIdx

						 // for (int i = 0; i < 16; ++i) 
						 // { 
							//Npc[m_nImageNpcID].GetNpcRes()->m_pcResNode->GetFileName(i, 3, 0, "", szBuffer, sizeof(szBuffer)); 
							//if (szBuffer[0]) 
							//	{ 
							//		strcpy(pImage->ImageFile, szBuffer); 
							//		//每个方向多少帧
							//		pImage->MaxFrame = (Npc[m_nImageNpcID].GetNpcRes()->m_pcResNode->GetTotalFrames(i, 3, 0, 16))/ 
							//		(Npc[m_nImageNpcID].GetNpcRes()->m_pcResNode->GetTotalDirs(i, 3, 0, 16)); goto Next; 
							//	} 
						 // } 
						int nNpcTempRow = Npc[m_nImageNpcID].m_NpcSettingIdx + 2;
						char ncParam1Key[32];
						g_NpcSetting.GetString(nNpcTempRow, "NpcResType", "", ncParam1Key, sizeof(ncParam1Key));

						KTabFile _npcTpye;
						if (ncParam1Key[0] && _npcTpye.Load("\\settings\\npcres\\人物类型.txt", TYPE_CONVER_ALL))
						{
							char sprName[64], picTempPath[128];
							_npcTpye.GetString(ncParam1Key, 3, "", picTempPath, sizeof(picTempPath));
							KTabFile _npcRes;
							if (picTempPath[0] && _npcRes.Load("\\settings\\npcres\\普通npc资源.txt", TYPE_CONVER_ALL))
							{
								_npcRes.GetString(ncParam1Key, 3, "", sprName, sizeof(sprName));
								_npcRes.Clear();
								t_sprintf(pImage->ImageFile, "\\%s\\%s", picTempPath, sprName);
								pImage->MaxFrame = 7;
							}

							/*if (strstr(pImage->ImageFile, ".spr"))
							{
							}*/
							_npcTpye.Clear();
						}
						 // ccMessageBox_new(pImage->ImageFile);
						 // for (int j = 0; j < 16; ++j) 
						 // {  
							// Npc[m_nImageNpcID].GetNpcRes()->m_pcResNode->GetFileName(j, 0, 0, "", szBuffer, sizeof(szBuffer)); 
							//if (szBuffer[0]) 
							//	{ 
							//	  strcpy(pImage->ImageFile, szBuffer);
							//	  //每个方向多少帧
							//	  pImage->MaxFrame = (Npc[m_nImageNpcID].GetNpcRes()->m_pcResNode->GetTotalFrames(j, 0, 0, 16))/ 
							//	  (Npc[m_nImageNpcID].GetNpcRes()->m_pcResNode->GetTotalDirs(j, 0, 0, 16)); goto Next; 
							//	} 
						 // } 
                     
                    } 
                    Next: 
                    if (pScriptAction->m_Select == 1 /*&& m_nImageNpcID*/) 
                          CoreDataChanged(GDCNI_QUESTION_CHOOSE,(unsigned long)pQuest,(long)pImage,pScriptAction->m_bParam2);
                    else
						  CoreDataChanged(GDCNI_QUESTION_CHOOSE,(unsigned long)pQuest, 0);

                    free(pImage); 
                    pImage = NULL; 
					
                    free(pQuest); 
                    pQuest = NULL;
					
					free(strContent); 
                    strContent = NULL;
                } 
                break;  
				
			case UI_TALKDIALOG: 
				{//talk
					if  (pScriptAction->m_nBufferLen>=1024 || pScriptAction->m_nBufferLen<=0)
						return;

					BOOL bUsingSpeakId = pScriptAction->m_bParam1;
					int	 nSentenceCount = pScriptAction->m_bOptionNum;
					if (nSentenceCount <= 0) return ;
					KUiInformationParam *pSpeakList  = new KUiInformationParam[nSentenceCount];
					memset(pSpeakList, 0, sizeof(KUiInformationParam) * nSentenceCount);
					
					char * pAnswer = new char [1024];//pScriptAction->m_nBufferLen + 1
					//char *pAnswer=NULL
					//   pAnswer=(char *)malloc(pScriptAction->m_nBufferLen + 1);
					if (pAnswer==NULL)
						break;

					ZeroMemory(pAnswer,sizeof(pAnswer));
					g_StrCpyLen(pAnswer, pScriptAction->m_pContent, pScriptAction->m_nBufferLen + 1);
					char * pBackupAnswer = pAnswer;

					int nCount = 0;
					for (int i = 0; i < pScriptAction->m_bOptionNum; ++i)
					{
						char * pNewAnswer = strstr(pAnswer, "|");
						
						if (pNewAnswer)
						{
							*pNewAnswer = 0;
							if (!bUsingSpeakId)
								strcpy(pSpeakList[i].sInformation, pAnswer);
							else
								strcpy(pSpeakList[i].sInformation, g_GetStringRes(atoi(pAnswer), szString, sizeof(szString)));

							if (i < pScriptAction->m_bOptionNum - 1)
								strcpy(pSpeakList[i].sConfirmText, "Kplayer so 1");
							else 
							{
								strcpy(pSpeakList[i].sConfirmText, "Kplayer so 2");
								if (pScriptAction->m_nParam == 1)						
									pSpeakList[i].bNeedConfirmNotify = TRUE;
							}
//#ifndef WIN32
//							t_sprintf (pSpeakList[i].sInformation,UTEXT(pSpeakList[i].sInformation,1).c_str());
//#endif
							pSpeakList[i].nInforLen = TEncodeText_(pSpeakList[i].sInformation, strlen(pSpeakList[i].sInformation));
							pAnswer = pNewAnswer + 1;
						}
						else
						{
							if (!bUsingSpeakId)
								strcpy(pSpeakList[i].sInformation, pAnswer);
							else
								strcpy(pSpeakList[i].sInformation,g_GetStringRes(atoi(pAnswer), szString ,sizeof(szString)));
							
							strcpy(pSpeakList[i].sConfirmText, "Kplayer so 3");
							
							if (pScriptAction->m_nParam == 1)						
								pSpeakList[i].bNeedConfirmNotify = TRUE;
//#ifndef WIN32
//							t_sprintf (pSpeakList[i].sInformation,UTEXT(pSpeakList[i].sInformation,1).c_str());
//#endif
							pSpeakList[i].nInforLen = TEncodeText_(pSpeakList[i].sInformation, strlen(pSpeakList[i].sInformation));
							nCount++;
							break;
						}
						nCount ++;
					} //END FOR

					if (pScriptAction->m_bParam2>=1)
					   g_bUISpeakActiveWithServer =TRUE;

					//g_bUISpeakActiveWithServer = pScriptAction->m_bParam2;

					CoreDataChanged(GDCNI_SPEAK_WORDS,(unsigned long)pSpeakList, nCount);
					
					if (pBackupAnswer)
					{
						delete [] pBackupAnswer;
						pBackupAnswer = NULL;
					}
					
					if (pSpeakList)
					{
						delete pSpeakList;	
						pSpeakList = NULL;
					}
				}
				break;
			case UI_NOTEINFO:   //任务记录窗口
			{
				if (pScriptAction->m_nBufferLen <= 0)
					break;
				KMissionRecord Record;
				//主信息为字符串
				if (pScriptAction->m_bParam1 == 0)
				{
					g_StrCpyLen(Record.sContent, pScriptAction->m_pContent, pScriptAction->m_nBufferLen - sizeof(int) - 1);
					Record.uValue = *(unsigned int*)(pScriptAction->m_pContent + pScriptAction->m_nBufferLen - sizeof(int));
				}
				else
				{
					g_GetStringRes(*(int *)pScriptAction->m_pContent, Record.sContent, sizeof(Record.sContent));
					Record.uValue = *(unsigned int*)(Record.sContent + sizeof(int));
				}


				Record.nContentLen = TEncodeText_(Record.sContent, strlen(Record.sContent));

				CoreDataChanged(GDCNI_MISSION_RECORD, (unsigned long)&Record, 0);

			}
			break;
			case UI_MSGINFO:
				{
					if (pScriptAction->m_nBufferLen <= 0) 
						break;

					char strContent[1024];
					//锟斤拷锟斤拷息为锟街凤拷锟斤拷
					if (pScriptAction->m_bParam1 == 0)
					{
						//g_StrCpyLen(strContent, pScriptAction->m_pContent,  pScriptAction->m_nBufferLen + 1);
						memcpy(&strContent[0],pScriptAction->m_pContent, pScriptAction->m_nBufferLen);
						strContent[pScriptAction->m_nBufferLen]='\0';
					}
					else
					{
						g_GetStringRes(*(int *)pScriptAction->m_pContent, strContent ,sizeof(strContent));
					}

					KSystemMessage	sMsg;
					sMsg.eType = SMT_PLAYER;
					sMsg.byConfirmType = SMCT_MSG_BOX;
					sMsg.byPriority = 0;
					sMsg.byParamSize = 0;
					g_StrCpyLen(sMsg.szMessage, strContent, sizeof(sMsg.szMessage));
					sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage)); //锟斤拷锟斤拷锟接碉拷
					CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
					//CoreDataChanged(GDCNI_MISSION_RECORD, (unsigned long)strContent, strlen(strContent));

				}break;
			case UI_NEWSINFO:  //锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷息
				{
					if (pScriptAction->m_nBufferLen <= 0) 
						break;
					switch(pScriptAction->m_bOptionNum) //OPtionNum锟斤拷锟斤拷锟斤拷锟斤拷一锟斤拷News锟斤拷锟斤拷
					{
					//case NEWSMESSAGE_COUNTING: //锟斤拷锟斤拷时锟斤拷
					//case NEWSMESSAGE_TIMEEND:  //锟斤拷时锟斤拷息
					case NEWSMESSAGE_NORMAL:   //锟斤拷示锟斤拷锟斤拷锟斤拷
						{
							KNewsMessage News;
							News.nType = NEWSMESSAGE_NORMAL;
							char strContent[1024];
							//锟斤拷锟斤拷息为锟街凤拷锟斤拷
							if (pScriptAction->m_bParam1 == 0)
							{
								memcpy(&strContent[0],pScriptAction->m_pContent, pScriptAction->m_nBufferLen);
								strContent[pScriptAction->m_nBufferLen]='\0';
								//g_StrCpyLen(strContent, pScriptAction->m_pContent,  pScriptAction->m_nBufferLen + 1);
							}
							else
							{
								g_GetStringRes(*(int *)pScriptAction->m_pContent, strContent ,sizeof(strContent));
							}
							//g_StrCpyLen(News.sMsg,  strContent, sizeof(News.sMsg));
							t_sprintf(News.sMsg,"%s",strContent);
							News.nMsgLen = TEncodeText_(News.sMsg, strlen(News.sMsg));
							News.nMsgLen = FilterTextColor(News.sMsg,News.nMsgLen);
							News.sMsg[News.nMsgLen]='\0';

							CoreDataChanged(GDCNI_NEWS_MESSAGE, (unsigned long)&News, 0);
						}
						break;
					case NEWSMESSAGE_SHUIJI:  //系统锟斤拷锟? 锟斤拷示锟斤拷锟斤拷锟斤拷
						{		
							//ccMessageBox_new("222222","2222222222");
							KNewsMessage News;
							News.nType = NEWSMESSAGE_SHUIJI;
							
							char strContent[512];
							//锟斤拷锟斤拷息为锟街凤拷锟斤拷
							if (pScriptAction->m_bParam1 == 0)
							{//锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷 锟斤拷息id
								//g_StrCpyLen(strContent, pScriptAction->m_pContent,  pScriptAction->m_nBufferLen + 1);
								memcpy(&strContent[0],pScriptAction->m_pContent, pScriptAction->m_nBufferLen);
								strContent[pScriptAction->m_nBufferLen]='\0';
							}
							else
							{//锟街凤拷锟斤拷
								g_GetStringRes(*(int *)pScriptAction->m_pContent, strContent ,sizeof(strContent));
							}
							//g_StrCpyLen(News.sMsg,strContent, sizeof(News.sMsg));
							t_sprintf(News.sMsg,"%s",strContent);
							News.nMsgLen = TEncodeText_(News.sMsg, strlen(News.sMsg));
							News.nMsgLen = FilterTextColor(News.sMsg,News.nMsgLen);
							News.sMsg[News.nMsgLen ]='\0';

							CoreDataChanged(GDCNI_SHUIJI_MESSAGE, (unsigned long)&News, 0);
						}
						break;
						//STRING|STRINGID + TIME(INT)
					case NEWSMESSAGE_COUNTING:  //锟斤拷时锟斤拷息锟斤拷时锟戒到锟斤拷锟斤拷锟斤拷
						{
							KNewsMessage News;
							News.nType = NEWSMESSAGE_NORMAL;//pScriptAction->m_bOptionNum;
							
							char strContent[1024];
							int nTime = 0;
							//锟斤拷锟斤拷息为锟街凤拷锟斤拷
							if (pScriptAction->m_bParam1 == 0)
							{
								//g_StrCpyLen(strContent, pScriptAction->m_pContent,  pScriptAction->m_nBufferLen - sizeof(int) + 1);
								memcpy(&strContent[0],pScriptAction->m_pContent, pScriptAction->m_nBufferLen - sizeof(int));
								strContent[pScriptAction->m_nBufferLen-sizeof(int)]='\0';
							}
							else
							{
								g_GetStringRes(*(int *)pScriptAction->m_pContent, strContent ,sizeof(strContent));
							}
							
							g_StrCpyLen(News.sMsg,  strContent, sizeof(News.sMsg));
							News.nMsgLen = TEncodeText_(News.sMsg, strlen(News.sMsg));
							//ccMessageBox_new(News.sMsg,"",true);
							SYSTEMTIME systime;
							memset(&systime, 0, sizeof(SYSTEMTIME));
							systime.wSecond = *(int *)((pScriptAction->m_pContent + pScriptAction->m_nBufferLen - sizeof(int)));
							CoreDataChanged(GDCNI_NEWS_MESSAGE, (unsigned long)&News, (unsigned long)&systime);

						}break;

					case NEWSMESSAGE_TIMEEND:  //锟斤拷时锟斤拷息
						{
							KNewsMessage News;
							News.nType = NEWSMESSAGE_NORMAL;//pScriptAction->m_bOptionNum;
							
							char strContent[1024];
							int nTime = 0;
							//锟斤拷锟斤拷息为锟街凤拷锟斤拷
							if (pScriptAction->m_bParam1 == 0)
							{
								//g_StrCpyLen(strContent, pScriptAction->m_pContent,  pScriptAction->m_nBufferLen - sizeof(SYSTEMTIME) + 1);
								memcpy(&strContent[0],pScriptAction->m_pContent, pScriptAction->m_nBufferLen - sizeof(SYSTEMTIME));
								strContent[pScriptAction->m_nBufferLen-sizeof(SYSTEMTIME)]='\0';
							}
							else
							{
								g_GetStringRes(*(int *)pScriptAction->m_pContent, strContent ,sizeof(strContent));
							}
							
							g_StrCpyLen(News.sMsg,  strContent, sizeof(News.sMsg));
							News.nMsgLen = TEncodeText_(News.sMsg, strlen(News.sMsg));

							SYSTEMTIME systime;
							systime = *(SYSTEMTIME*)((pScriptAction->m_pContent + pScriptAction->m_nBufferLen - sizeof(SYSTEMTIME)));
							CoreDataChanged(GDCNI_NEWS_MESSAGE, (unsigned long)&News, (unsigned long)&systime);
						}break;
					
					}
					
				}break;
			case UI_PLAYMUSIC:
				{
					char szMusicFile[MAX_PATH];
					memcpy(szMusicFile, pScriptAction->m_pContent, pScriptAction->m_nBufferLen);
					szMusicFile[pScriptAction->m_nBufferLen] = 0;
//					g_SubWorldSet.m_cMusic.ScriptPlay(szMusicFile);
				}break;
			
			case UI_OPENTONGUI:		  //锟津开斤拷锟斤拷UI		
				{
					Player[CLIENT_PLAYER_INDEX].m_cTong.OpenCreateInterface();
					break;
				}
			}
	} break;
	case SCRIPTACTION_EXESCRIPT://要锟斤拷突锟斤拷说锟斤拷锟侥筹拷锟斤拷疟锟?
		{
			if (pScriptAction->m_nBufferLen <= 0 ) break;
			char szScriptInfo[1000];
			g_StrCpyLen(szScriptInfo, pScriptAction->m_pContent,pScriptAction->m_nBufferLen + 1);
			char * pDivPos = strstr(szScriptInfo, "/");  // 斜锟杰猴拷锟斤拷锟斤拷锟斤拷锟? 锟斤拷锟角脚憋拷锟斤拷锟斤拷锟斤拷
			if (pDivPos)	
				*pDivPos++ = 0; 
			if (pDivPos)
				ExecuteScriptC(szScriptInfo, "OnCall", pDivPos,"");
			else
				ExecuteScriptC(szScriptInfo, "OnCall", "","");
		}
		break;
	}	
}


void  KPlayer::ReSkillEnhance()
{
	int nActiveSkillID;
	
	nActiveSkillID=Player[CLIENT_PLAYER_INDEX].GetLeftSkill();	
	
	if (Npc[m_nIndex].m_Currentskillenhance!= 0)
	{
		int nlistIndex = Npc[m_nIndex].m_SkillList.FindSame(nActiveSkillID);
		if (nlistIndex)                 //锟斤拷锟揭硷拷锟斤拷牡锟角帮拷锟斤拷锟斤拷锟斤拷锟絀D
		{
			if (Npc[m_nIndex].m_SkillList.GetCurrentLevelByIdx(nlistIndex) > 0)  //锟饺硷拷锟斤拷锟斤拷0锟侥诧拷 锟斤拷锟斤拷
			{
				Npc[m_nIndex].m_SkillList.AddEnChance(nlistIndex,Npc[m_nIndex].m_Currentskillenhance);
			}			
		}
	}
	
//#ifdef _SERVER
	//char msg[64];
	//t_sprintf(msg,"PS锟斤拷锟斤拷锟接筹拷:%d",Npc[m_nIndex].m_Currentskillenhance);
	//m_ItemList.msgshow(msg);
//#else
	//char msg[64];
	//t_sprintf(msg,"PC锟斤拷锟斤拷锟接筹拷:%d",Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Currentskillenhance);
	//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(msg);	
//#endif

}

void	KPlayer::s2cTradeChangeState(BYTE* pMsg)
{

	TRADE_CHANGE_STATE_SYNC	*pTrade = (TRADE_CHANGE_STATE_SYNC*)pMsg;
	
	switch (m_cMenuState.m_nState)
	{
	case PLAYER_MENU_STATE_NORMAL:		// 锟斤拷前锟酵伙拷锟斤拷 NORMAL
	case PLAYER_MENU_STATE_TRADEOPEN:	// 锟斤拷前锟酵伙拷锟斤拷 TRADEOPEN
		if (pTrade->m_btState == 0)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_NORMAL);
			CoreDataChanged(GDCNI_TRADE_OPER_DATA, 0, 0);
		}
		else if (pTrade->m_btState == 1)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_TRADEOPEN);
			CoreDataChanged(GDCNI_TRADE_OPER_DATA, 0, 0);
		}
		else if (pTrade->m_btState == 2)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_TRADING);
			m_cTrade.StartTrade(pTrade->m_dwNpcID);
			m_ItemList.StartTrade();
			
			// 通知锟斤拷锟斤拷锟斤拷虢伙拷捉锟斤拷锟?
			KUiPlayerItem	sTradePlayer;
			int	nIdx;
			
			nIdx = NpcSet.SearchID(pTrade->m_dwNpcID);
			if (nIdx > 0)
				strcpy(sTradePlayer.Name, Npc[nIdx].Name);
			else
				sTradePlayer.Name[0] = 0;

			sTradePlayer.nIndex = 0;
			sTradePlayer.uId = 0;
			sTradePlayer.nData = 0;
			CoreDataChanged(GDCNI_TRADE_START, (unsigned long)(&sTradePlayer), 0);
			
			if (Npc[m_nIndex].m_Doing == do_sit)
			{
				Npc[m_nIndex].SendSerCommand(do_stand);
			}
		}
		break;
	case PLAYER_MENU_STATE_TEAMOPEN:	// 锟斤拷前锟酵伙拷锟斤拷 TEAMOPEN
		g_Team[0].SetTeamClose();
		if (pTrade->m_btState == 0)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_NORMAL);
			CoreDataChanged(GDCNI_TRADE_OPER_DATA, 0, 0);
		}
		else if (pTrade->m_btState == 1)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_TRADEOPEN);
			CoreDataChanged(GDCNI_TRADE_OPER_DATA, 0, 0);
		}
		else if (pTrade->m_btState == 2)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_TRADING);
			m_cTrade.StartTrade(pTrade->m_dwNpcID);
			m_ItemList.StartTrade();
			
			KUiPlayerItem	sTradePlayer;
			int	nIdx;
			
			nIdx = NpcSet.SearchID(pTrade->m_dwNpcID);
			if (nIdx > 0)
				strcpy(sTradePlayer.Name, Npc[nIdx].Name);
			else
				sTradePlayer.Name[0] = 0;

			sTradePlayer.Name[0] = 0;
			sTradePlayer.nIndex = 0;
			sTradePlayer.uId = 0;
			sTradePlayer.nData = 0;
			CoreDataChanged(GDCNI_TRADE_START, (unsigned long)(&sTradePlayer), 0);
			
			if (Npc[m_nIndex].m_Doing == do_sit)
			{
				Npc[m_nIndex].SendSerCommand(do_stand);
			}
		}
		break;
	case PLAYER_MENU_STATE_TRADING:	
		if (pTrade->m_btState == 0)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_NORMAL);
			CoreDataChanged(GDCNI_TRADE_OPER_DATA, 0, 0);
		}
		else if (pTrade->m_btState == 1)
		{
			m_cMenuState.SetState(PLAYER_MENU_STATE_TRADEOPEN);
			CoreDataChanged(GDCNI_TRADE_OPER_DATA, 0, 0);
		}
		else if (pTrade->m_btState == 2)	
		{
			m_cMenuState.m_nState = PLAYER_MENU_STATE_TRADING;
			m_cMenuState.m_nTradeDest = pTrade->m_dwNpcID;
			m_cMenuState.m_nTradeState = 0;
			m_cMenuState.m_nTradeDestState = 0;
			this->m_ItemList.RecoverTrade();
			this->m_ItemList.BackupTrade();
			this->m_ItemList.ClearRoom(room_trade);
			this->m_ItemList.ClearRoom(room_trade1);
			
			// 通知锟斤拷锟斤拷锟斤拷虢伙拷捉锟斤拷锟?
			KUiPlayerItem	sTradePlayer;
			int	nIdx;
			
			nIdx = NpcSet.SearchID(pTrade->m_dwNpcID);
			if (nIdx > 0)
				strcpy(sTradePlayer.Name, Npc[nIdx].Name);
			else
				sTradePlayer.Name[0] = 0;

			sTradePlayer.Name[0] = 0;
			sTradePlayer.nIndex = 0;
			sTradePlayer.uId = 0;
			sTradePlayer.nData = 0;
			CoreDataChanged(GDCNI_TRADE_START, (unsigned long)(&sTradePlayer), 0);
			
			if (Npc[m_nIndex].m_Doing == do_sit)
			{
				Npc[m_nIndex].SendSerCommand(do_stand);
			}
		}
		break;
	}
}

//锟饺硷拷锟斤拷锟斤拷
void	KPlayer::s2cLevelUp(BYTE* pMsg)
{
	PLAYER_LEVEL_UP_SYNC	*pLevel = (PLAYER_LEVEL_UP_SYNC*)pMsg;

	UiSoundPlay_Game(GAME_SI_EQ_UP_LEVEL);

/*	if (Npc[m_nIndex].m_Level < pLevel->m_btLevel && m_nExp < PlayerSet.m_cLevelAdd.GetLevelExp(Npc[m_nIndex].m_Level))
	{
		KSystemMessage	sMsg;
		t_sprintf(sMsg.szMessage, translate(strCoreInfo[MSG_LEVEL_UP].c_str()).c_str(), PlayerSet.m_cLevelAdd.GetLevelExp(Npc[m_nIndex].m_Level) - m_nExp);//fix by tuanln
        CCLOG("KPlayer::s2cLevelUp 4271: %s", sMsg.szMessage);
		sMsg.eType = SMT_NORMAL;
		sMsg.byConfirmType = SMCT_NONE;
		sMsg.byPriority = 0;
		sMsg.byParamSize = 0;
		//t_sprintf(sMsg.szMessage, "%s", translate(sMsg.szMessage).c_str());
		sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
	}
*/	
	m_nExp = 0;
	Npc[m_nIndex].m_Level = (WORD)pLevel->m_btLevel;
	m_nNextLevelExp = PlayerSet.m_cLevelAdd.GetLevelExp(Npc[m_nIndex].m_Level);
	
	// -------------------------- 锟饺硷拷锟斤拷锟斤拷时锟斤拷锟斤拷锟斤拷锟斤拷同锟斤拷 ----------------------
	// 同锟斤拷未锟斤拷锟斤拷锟斤拷锟皆碉拷
	if (pLevel->m_nAttributePoint > m_nAttributePoint)
	{
		/*KSystemMessage Msg;
		t_sprintf(Msg.szMessage, strCoreInfo[MSG_GET_ATTRIBUTE_POINT].c_str(), pLevel->m_nAttributePoint - m_nAttributePoint);
		Msg.eType = SMT_PLAYER;
		Msg.byConfirmType = SMCT_UI_ATTRIBUTE;
		Msg.byPriority = 3;
		Msg.byParamSize = 0;
		Msg.nMsgLen = TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, NULL);*/
	}
	m_nAttributePoint = pLevel->m_nAttributePoint;
	
	// 同锟斤拷未锟斤拷锟戒技锟杰碉拷
	if (m_nSkillPoint < pLevel->m_nSkillPoint)
	{
		/*KSystemMessage Msg;
		t_sprintf(Msg.szMessage, strCoreInfo[MSG_GET_SKILL_POINT].c_str(), pLevel->m_nSkillPoint - m_nSkillPoint);
		Msg.eType = SMT_PLAYER;
		Msg.byConfirmType = SMCT_UI_SKILLS;
		Msg.byPriority = 3;
		Msg.byParamSize = 0;
		Msg.nMsgLen = TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, NULL);*/
	}
	m_nSkillPoint = pLevel->m_nSkillPoint;
	
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷影锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷锟斤拷锟截ｏ拷锟饺硷拷锟斤拷锟斤拷锟皆点，影锟届当前锟斤拷锟斤拷锟斤拷锟街碉拷锟斤拷锟斤拷兀锟阶帮拷锟斤拷锟斤拷锟斤拷堋锟揭╋拷铮拷锟绞憋拷锟斤拷锟?
	Npc[m_nIndex].m_LifeMax           = pLevel->m_nBaseLifeMax;
	Npc[m_nIndex].m_StaminaMax        = pLevel->m_nBaseStaminaMax;
	Npc[m_nIndex].m_ManaMax           = pLevel->m_nBaseManaMax;
	//	Npc[m_nIndex].ResetLifeReplenish();
	Npc[m_nIndex].m_CurrentLifeMax    = Npc[m_nIndex].m_LifeMax;
	Npc[m_nIndex].m_CurrentStaminaMax = Npc[m_nIndex].m_StaminaMax;
	Npc[m_nIndex].m_CurrentManaMax    = Npc[m_nIndex].m_ManaMax;
	Npc[m_nIndex].m_CurrentNuQiMax    = Npc[m_nIndex].m_NuqiMax;  //怒锟斤拷
	
	// 锟斤拷锟斤拷锟斤拷挚锟斤拷缘谋浠? 锟金、憋拷锟斤拷锟斤拷锟斤拷锟界、锟斤拷锟斤拷
	Npc[m_nIndex].m_FireResist				= PlayerSet.m_cLevelAdd.GetFireResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentFireResist		= Npc[m_nIndex].m_FireResist;
	Npc[m_nIndex].m_ColdResist				= PlayerSet.m_cLevelAdd.GetColdResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentColdResist		= Npc[m_nIndex].m_ColdResist;
	Npc[m_nIndex].m_PoisonResist			= PlayerSet.m_cLevelAdd.GetPoisonResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentPoisonResist		= Npc[m_nIndex].m_PoisonResist;
	Npc[m_nIndex].m_LightResist				= PlayerSet.m_cLevelAdd.GetLightResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentLightResist		= Npc[m_nIndex].m_LightResist;
	Npc[m_nIndex].m_PhysicsResist			= PlayerSet.m_cLevelAdd.GetPhysicsResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_CurrentPhysicsResist	= Npc[m_nIndex].m_PhysicsResist;

	/*Npc[m_nIndex].m_FireResistMax			= BASE_FIRE_RESIST_MAX;
	Npc[m_nIndex].m_ColdResistMax			= BASE_COLD_RESIST_MAX;
	Npc[m_nIndex].m_PoisonResistMax			= BASE_POISON_RESIST_MAX;
	Npc[m_nIndex].m_LightResistMax			= BASE_LIGHT_RESIST_MAX;
	Npc[m_nIndex].m_PhysicsResistMax		= BASE_PHYSICS_RESIST_MAX;*///Old Code

	//----------New code read from config
	int resistMax = 0;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_FIRE_RESIST_MAX", BASE_FIRE_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_FireResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_COLD_RESIST_MAX", BASE_COLD_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_ColdResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_POISON_RESIST_MAX", BASE_POISON_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_PoisonResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_LIGHT_RESIST_MAX", BASE_LIGHT_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_LightResistMax = resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_PHYSICS_RESIST_MAX", BASE_PHYSICS_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_PhysicsResistMax = resistMax;
	//------------

	/*
	Npc[m_nIndex].m_CurrentFireResistMax	= Npc[m_nIndex].m_FireResistMax;
	Npc[m_nIndex].m_CurrentColdResistMax	= Npc[m_nIndex].m_ColdResistMax;
	Npc[m_nIndex].m_CurrentPoisonResistMax	= Npc[m_nIndex].m_PoisonResistMax;
	Npc[m_nIndex].m_CurrentLightResistMax	= Npc[m_nIndex].m_LightResistMax;
	Npc[m_nIndex].m_CurrentPhysicsResistMax	= Npc[m_nIndex].m_PhysicsResistMax;
*/	
	int nOldCurCamp = Npc[m_nIndex].m_CurrentCamp;
	// 锟斤拷锟斤拷装锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷息锟斤拷锟铰碉拷前锟斤拷锟斤拷
	this->UpdataCurData();
	SetNpcPhysicsDamage();
	Npc[m_nIndex].m_CurrentCamp    = nOldCurCamp;
	
	// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷值锟斤拷锟斤拷
	Npc[m_nIndex].m_CurrentLife    = Npc[m_nIndex].m_CurrentLifeMax;
	Npc[m_nIndex].m_CurrentStamina = Npc[m_nIndex].m_CurrentStaminaMax;
	Npc[m_nIndex].m_CurrentMana    = Npc[m_nIndex].m_CurrentManaMax;
	
	// 锟酵伙拷锟剿讹拷锟斤拷锟斤拷锟皆硷拷锟侥等硷拷锟斤拷一
	if (this->m_cTeam.m_nFlag)
	{
		if (m_cTeam.m_nFigure == TEAM_CAPTAIN)
		{//锟接筹拷
			g_Team[0].m_nMemLevel[0] = Npc[m_nIndex].m_Level;
		}
		else
		{
			for (int i = 0; i < MAX_TEAM_MEMBER; ++i)
			{
				if ((DWORD)g_Team[0].m_nMember[i] == Npc[m_nIndex].m_dwID)
				{
					g_Team[0].m_nMemLevel[i] = Npc[m_nIndex].m_Level;
					break;
				}
			}
		}
	}
	
	/*KSystemMessage Msg;	
	Msg.byConfirmType = SMCT_CLICK;
	Msg.byParamSize = 0;
	Msg.byPriority = 1;
	Msg.eType = SMT_PLAYER;
	t_sprintf(Msg.szMessage, strCoreInfo[MSG_LEVEL_UP].c_str(), Npc[m_nIndex].m_Level);
	Msg.nMsgLen = TEncodeText(Msg.szMessage, strlen(Msg.szMessage));
	CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&Msg, NULL);*/
	
	KSystemMessage	sMsg;
	t_sprintf(sMsg.szMessage, translate(strCoreInfo[MSG_LEVEL_UP].c_str()).c_str(), Npc[m_nIndex].m_Level);//fix by tuanln
	sMsg.eType = SMT_NORMAL;
	sMsg.byConfirmType = SMCT_NONE;
	sMsg.byPriority = 0;
	sMsg.byParamSize = 0;
	sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
	CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
	
	Npc[this->m_nIndex].SetInstantSpr(enumINSTANT_STATE_LEVELUP);  //锟酵凤拷锟斤拷锟斤拷瞬锟斤拷锟斤拷效
}

void	KPlayer::s2cGetCurAttribute(BYTE* pMsg)
{
	PLAYER_ATTRIBUTE_SYNC	*pAttribute = (PLAYER_ATTRIBUTE_SYNC*)pMsg;
	m_nAttributePoint = pAttribute->m_nLeavePoint;
	int nData;
	switch (pAttribute->m_btAttribute)
	{
	case ATTRIBUTE_STRENGTH://锟斤拷锟斤拷
		nData = pAttribute->m_nBasePoint - m_nStrength;
		m_nStrength = pAttribute->m_nBasePoint;
		m_nCurStrength = pAttribute->m_nCurPoint;
		UpdataCurData();
		SetNpcPhysicsDamage();
		break;
	case ATTRIBUTE_DEXTERITY://锟斤拷
		nData = pAttribute->m_nBasePoint - m_nDexterity;
		m_nDexterity = pAttribute->m_nBasePoint;
		SetNpcAttackRating();
		SetNpcDefence();
		UpdataCurData();
		SetNpcPhysicsDamage();
		break;
	case ATTRIBUTE_VITALITY://锟解功
		nData = pAttribute->m_nBasePoint - m_nVitality;
		m_nVitality = pAttribute->m_nBasePoint;
		Npc[m_nIndex].AddBaseLifeMax(PlayerSet.m_cLevelAdd.GetLifePerVitality(Npc[m_nIndex].m_Series) * nData);
		Npc[m_nIndex].AddBaseStaminaMax(PlayerSet.m_cLevelAdd.GetStaminaPerVitality(Npc[m_nIndex].m_Series) * nData);
		UpdataCurData();
		break;
	case ATTRIBUTE_ENGERGY: //锟节癸拷
		nData = pAttribute->m_nBasePoint - m_nEngergy;
		m_nEngergy = pAttribute->m_nBasePoint;
		Npc[m_nIndex].AddBaseManaMax(PlayerSet.m_cLevelAdd.GetManaPerEnergy(Npc[m_nIndex].m_Series) * nData);
		UpdataCurData();
		SetNpcPhysicsDamage();
		break;
	}
	//CoreDataChanged(GDCNI_PLAYER_RT_ATTRIBUTE, 0, 0);
	//CoreDataChanged(GDCNI_PLAYER_NEW_ATTRIBUTE, 0, 0);
}

void	KPlayer::s2cSetExp(int nExp)
{
	if (nExp > m_nExp)
	{
		KSystemMessage	sMsg;
		t_sprintf(sMsg.szMessage,translate(strCoreInfo[MSG_EXP].c_str()).c_str(), nExp - m_nExp); //fix by tuanln
        CCLOG("KPlayer::s2cSetExp 4457: %s", sMsg.szMessage);
		sMsg.eType = SMT_NORMAL;
		sMsg.byConfirmType = SMCT_NONE;
		sMsg.byPriority = 0;
		sMsg.byParamSize = 0;
#ifdef WIN32
		sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
		//ccMessageBox_new(sMsg.szMessage,"锟斤拷锟接撅拷锟斤拷");
#else
		//char msg[256];
		//t_sprintf(sMsg.szMessage, "%s", translate(sMsg.szMessage).c_str());
		sMsg.nMsgLen = TEncodeText(sMsg.szMessage, strlen(sMsg.szMessage));
		//ccMessageBox_new(msg,"锟斤拷锟接撅拷锟斤拷");
#endif
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 1);
        //kinh nghiem nhan duoc khi danh quai
	}
	else if (nExp < m_nExp)
	{
		KSystemMessage	sMsg;
		sMsg.eType = SMT_NORMAL;
		sMsg.byConfirmType = SMCT_NONE;
		sMsg.byPriority = 0;
		sMsg.byParamSize = 0;
		t_sprintf(sMsg.szMessage,translate(strCoreInfo[MSG_DEC_EXP].c_str()).c_str(), m_nExp - nExp);//"锟斤拷示:锟斤拷锟斤拷失锟斤拷(%d)锟姐经锟斤拷值锟斤拷" //fix by tuanln
        CCLOG("KPlayer::s2cSetExp 4483: %s", sMsg.szMessage);
        //float exptest = m_nExp - nExp;
        //char nSprName[128] = { 0 };
        //ZeroMemory(nSprName, sizeof(nSprName));
        //t_sprintf(nSprName, "m_size.height: %.0f", exptest);
        //ccMessageBox_new(nSprName);//150206
		sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
		//ccMessageBox_new("锟斤拷锟劫撅拷锟斤拷","锟斤拷锟劫撅拷锟斤拷");
        //chet bi mat kinh nghiem
	}
	
	this->m_nExp = nExp; //锟斤拷锟介赋值
}

void	KPlayer::s2cSyncMoney(BYTE* pMsg)
{
	PLAYER_FS_MONEY_SYNC	*pMoney = (PLAYER_FS_MONEY_SYNC*)pMsg;
	
	if ( CheckTrading() )
	{
		if (pMoney->m_nMoney1 >= pMoney->m_nMoney3)
		{
			m_ItemList.SetClient(pMoney->m_nMoney1 - pMoney->m_nMoney3, pMoney->m_nMoney2, pMoney->m_nMoney3);
		}
		else
		{
			m_ItemList.SetClient(0, pMoney->m_nMoney2 + pMoney->m_nMoney1 - pMoney->m_nMoney3, pMoney->m_nMoney3);
		}
		m_cTrade.m_nTradeState = 0;
		m_cTrade.m_nTradeDestState = 0;
		m_cTrade.m_nBackEquipMoney = pMoney->m_nMoney1;
		m_cTrade.m_nBackRepositoryMoney = pMoney->m_nMoney2;
	}
	else
	{
		// 锟斤拷钱一锟斤拷锟角碉拷room_equipment
		int nMoney1 = m_ItemList.GetsMon(room_equipment);
		if (pMoney->m_nMoney1 - nMoney1 > 0)
		{
			KSystemMessage	sMsg;
			sMsg.eType = SMT_NORMAL;
			sMsg.byConfirmType = SMCT_NONE;
			sMsg.byPriority = 0;
			sMsg.byParamSize = 0;
			t_sprintf(sMsg.szMessage, translate(strCoreInfo[MSG_EARN_MONEY].c_str()).c_str(), pMoney->m_nMoney1 - nMoney1);
			sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
			CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
		}
		m_ItemList.SetClient(pMoney->m_nMoney1, pMoney->m_nMoney2, pMoney->m_nMoney3);
	}
	m_Autoplay.nShiQuNum=0;
}
void	KPlayer::s2cSyncXu(BYTE* pMsg)
{
		PLAYER_FS_XU_SYNC	*pXu = (PLAYER_FS_XU_SYNC*)pMsg;
		int nXu = m_ItemList.GetxLient(room_equipment);
		if (pXu->m_nXu - nXu > 0)
		{
			KSystemMessage	sMsg;
			sMsg.eType = SMT_NORMAL;
			sMsg.byConfirmType = SMCT_NONE;
			sMsg.byPriority = 0;
			sMsg.byParamSize = 0;
			t_sprintf(sMsg.szMessage, strCoreInfo[MSG_EARN_XU].c_str(), pXu->m_nXu - nXu);
			t_sprintf(sMsg.szMessage, "%s", translate(sMsg.szMessage).c_str());
			sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
			CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
		}
		m_ItemList.SetServer(pXu->m_nXu);//锟斤拷锟矫客伙拷锟剿斤拷锟斤拷锟斤拷锟?
}

//---------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟秸碉拷锟斤拷锟斤拷锟斤拷通知锟斤拷锟斤拷锟斤拷锟诫交锟斤拷
//---------------------------------------------------------------------
void	KPlayer::s2cTradeApplyStart(BYTE* pMsg)
{
	if (!pMsg)
		return;
	TRADE_APPLY_START_SYNC	*pApply = (TRADE_APPLY_START_SYNC*)pMsg;
	int		nNpcIdx;
	nNpcIdx = NpcSet.SearchID(pApply->m_dwNpcId);
	if (nNpcIdx == 0)
		return;
	
	KSystemMessage	sMsg;
	KUiPlayerItem	sPlayer;
	char nTempName[NAME_LENGHT];
	ZeroMemory(nTempName,sizeof(nTempName));
	t_sprintf(nTempName, "%s", Npc[nNpcIdx].Name);
	strcpy(sPlayer.Name, nTempName);
	sPlayer.nIndex = pApply->m_nDestIdx;
	sPlayer.uId    = pApply->m_dwNpcId;
	sPlayer.nData  = 0;
	
	t_sprintf(sMsg.szMessage, "%s %s", nTempName, strCoreInfo[MSG_TRADE_GET_APPLY].c_str()); //fix by tuanln
	sMsg.eType = SMT_SYSTEM;
	sMsg.byConfirmType = SMCT_UI_TRADE;
	sMsg.byPriority = 3;
	sMsg.byParamSize = sizeof(KUiPlayerItem);

	t_sprintf(sMsg.szMessage,"%s",translate(sMsg.szMessage).c_str());

	sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
	CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, (long)&sPlayer);
}

void	KPlayer::s2cTradeMoneySync(BYTE* pMsg)
{
	TRADE_MONEY_SYNC	*pMoney = (TRADE_MONEY_SYNC*)pMsg;
	
	m_ItemList.SetRoomMoney(room_trade1, pMoney->m_nMoney);
	
	// 通知锟斤拷锟斤拷
	KUiObjAtRegion	sMoney;
	sMoney.Obj.uGenre = CGOG_MONEY;
	sMoney.Obj.uId = pMoney->m_nMoney;
	CoreDataChanged(GDCNI_TRADE_DESIRE_ITEM, (unsigned long)&sMoney, 0);
}

//---------------------------------------------------------------------
//	锟斤拷锟杰ｏ拷锟秸碉拷锟斤拷锟斤拷锟斤拷通知锟斤拷锟斤拷锟斤拷苫锟饺★拷锟?
//---------------------------------------------------------------------
void	KPlayer::s2cTradeDecision(BYTE* pMsg)
{
	TRADE_DECISION_SYNC	*pSync = (TRADE_DECISION_SYNC*)pMsg;
	if (pSync->m_btDecision == 1)	// 锟斤拷山锟斤拷锟?
	{
		KSystemMessage	sMsg;
		t_sprintf(sMsg.szMessage, strCoreInfo[MSG_TRADE_SUCCESS].c_str(), (m_cTrade.m_szDestName));
		sMsg.eType = SMT_NORMAL;
		sMsg.byConfirmType = SMCT_NONE;
		sMsg.byPriority = 0;
		sMsg.byParamSize = 0;

		t_sprintf(sMsg.szMessage, "%s", translate(sMsg.szMessage).c_str());

		sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
		
		// 锟斤拷锟斤拷ItemList.Remove锟斤拷锟斤拷锟? modify by spe 03/06/14
		//m_ItemList.ClearRoom(room_trade);
		m_ItemList.RemoveAllInOneRoom(room_trade1);
		//m_ItemList.ClearRoom(room_trade1);
		m_ItemList.ClearRoom(room_tradeback);
		this->m_cTrade.Release();
		m_cMenuState.SetState(PLAYER_MENU_STATE_NORMAL);
		
		// 通知锟斤拷锟芥交锟阶斤拷锟斤拷
		CoreDataChanged(GDCNI_TRADE_END, 0, 0);
		
		//m_ItemList.MenuSetMouseItem();
	}
	else if (pSync->m_btDecision == 0)	// 取锟斤拷锟斤拷锟斤拷
	{
		if (!CheckTrading())
			return;
		
		KSystemMessage	sMsg;
		t_sprintf(sMsg.szMessage, strCoreInfo[MSG_TRADE_FAIL].c_str(), (m_cTrade.m_szDestName));
		sMsg.eType = SMT_NORMAL;
		sMsg.byConfirmType = SMCT_NONE;
		sMsg.byPriority = 0;
		sMsg.byParamSize = 0;

		t_sprintf(sMsg.szMessage, "%s", translate(sMsg.szMessage).c_str());

		sMsg.nMsgLen = TEncodeText_(sMsg.szMessage, strlen(sMsg.szMessage));
		CoreDataChanged(GDCNI_SYSTEM_MESSAGE, (unsigned long)&sMsg, 0);
		
		// 取锟斤拷锟斤拷锟阶碉拷锟斤拷锟捷恢革拷
		m_ItemList.RecoverTrade();
		m_ItemList.SetClient(m_cTrade.m_nBackEquipMoney, m_cTrade.m_nBackRepositoryMoney, 0);
		m_ItemList.ClearRoom(room_trade);
		m_ItemList.RemoveAllInOneRoom(room_trade1);
		//		m_ItemList.ClearRoom(room_trade1);
		m_ItemList.ClearRoom(room_tradeback);
		m_cTrade.Release();
		m_cMenuState.SetState(PLAYER_MENU_STATE_NORMAL);
		
		// 通知锟斤拷锟芥交锟阶斤拷锟斤拷
		CoreDataChanged(GDCNI_TRADE_END, 0, 0);
		// 锟斤拷锟斤拷锟斤拷品锟斤拷锟?
		// CoreDataChanged(GDCNI_CONTAINER_OBJECT_CHANGED,UOC_ITEM_TAKE_WITH, 0);
		
		//m_ItemList.MenuSetMouseItem();
	}
}
//锟酵伙拷锟斤拷  锟斤拷锟斤拷锟斤拷也锟斤拷锟斤拷锟斤拷锟?
void	KPlayer::SyncCurPlayer(BYTE* pMsg)
{//锟斤拷锟斤拷
	m_ItemList.RemoveAll();  //原锟斤拷锟叫碉拷
	//ccMessageBox_new("锟斤拷锟斤拷同锟斤拷锟斤拷锟斤拷","SyncCurPlayer");
	CURPLAYER_SYNC* PlaySync = (CURPLAYER_SYNC *)pMsg;

	this->m_nIndex = NpcSet.SearchID(PlaySync->m_dwID); //NPC锟斤拷锟斤拷锟斤拷
	//char mgs[128]={0};
	if (this->m_nIndex<=0)
	{
		//t_sprintf(mgs,"锟斤拷锟捷达拷锟斤拷.锟斤拷锟斤拷:%d,dwid:%u,锟饺硷拷:%d",this->m_nIndex,PlaySync->m_dwID,PlaySync->m_btLevel);
		//ccMessageBox_new(mgs,"SyncCurPlayer");
		return;
	}

#ifdef WIN32			
	this->m_dwID    = g_FileName2Id(Npc[m_nIndex].Name);
#else
	this->m_dwID    = g_CheckFileExist(Npc[m_nIndex].Name);
#endif 
	//this->m_dwID          = g_FileName2Id(Npc[m_nIndex].Name); //稀锟斤拷锟斤拷
	Npc[m_nIndex].m_Kind  = kind_player;
	Npc[m_nIndex].m_Level = (WORD)PlaySync->m_btLevel;
	Npc[m_nIndex].m_nSex  = PlaySync->m_btSex;
	Npc[m_nIndex].m_Series= PlaySync->m_btSeries;
	Npc[m_nIndex].SetPlayerIdx(CLIENT_PLAYER_INDEX); //=1
	
	m_nAttributePoint = PlaySync->m_wAttributePoint;
	m_nSkillPoint     = PlaySync->m_wSkillPoint;
	m_nStrength       = PlaySync->m_wStrength;
	m_nDexterity      = PlaySync->m_wDexterity;
	m_nVitality       = PlaySync->m_wVitality;
	m_nEngergy        = PlaySync->m_wEngergy;
	m_nLucky          = PlaySync->m_wLucky;
	m_nCurStrength    = m_nStrength;
	m_nCurDexterity   = m_nDexterity;
	m_nCurVitality    = m_nVitality;
	m_nCurEngergy     = m_nEngergy;
	m_nCurLucky       = m_nLucky;
	SetFirstDamage();   //锟斤拷锟矫伙拷锟斤拷锟剿猴拷
	SetBaseAttackRating();
	SetBaseDefence();
	Npc[m_nIndex].m_ActionScriptID = 0;
	Npc[m_nIndex].m_TrapScriptID = 0;
	m_nExp               = PlaySync->m_nExp;
	m_nNextLevelExp      =PlayerSet.m_cLevelAdd.GetLevelExp(PlaySync->m_btLevel);
	m_dwLeadExp          =PlaySync->m_dwLeadExp;

	m_dwLeadLevel        =PlayerSet.m_cLeadExp.GetLevel(m_dwLeadExp);
	m_dwNextLevelLeadExp =PlayerSet.m_cLeadExp.GetLevelExp(m_dwLeadLevel);
	
	m_cFaction.m_nCurFaction = (char)PlaySync->m_btCurFaction;
	m_cFaction.m_nFirstAddFaction = (char)PlaySync->m_btFirstFaction;
	m_cFaction.m_nAddTimes = PlaySync->m_nFactionAddTimes;
	
	m_nWorldStat = (int)PlaySync->m_wWorldStat;//锟斤拷锟斤拷锟斤拷锟斤拷
	m_nSectStat = (int)PlaySync->m_wSectStat; //锟斤拷锟斤拷锟叫碉拷锟斤拷锟斤拷
	//char mgs[128]={0};
	//t_sprintf(mgs,"A锟斤拷锟斤拷:%s 锟斤拷锟斤拷:%d,dwid:%u,锟饺硷拷:%d",Npc[m_nIndex].Name,this->m_nIndex,PlaySync->m_dwID,PlaySync->m_btLevel);
	//ccMessageBox_new(mgs,"SyncCurPlayer");
	m_ItemList.Init(CLIENT_PLAYER_INDEX);
	m_ItemList.SetClient(PlaySync->m_nMoney1, PlaySync->m_nMoney2, 0);
	m_ItemList.SetServer(PlaySync->m_nXu);
	Npc[m_nIndex].m_LifeMax = PlaySync->m_wLifeMax;
	Npc[m_nIndex].m_ManaMax = PlaySync->m_wManaMax;
	Npc[m_nIndex].m_NuqiMax = PlaySync->m_wNuqiMax;  //怒锟斤拷
	Npc[m_nIndex].m_StaminaMax = PlaySync->m_wStaminaMax;

	Npc[m_nIndex].m_LifeReplenish = PLAYER_LIFE_REPLENISH;
	Npc[m_nIndex].m_ManaReplenish = PLAYER_MANA_REPLENISH;
	Npc[m_nIndex].m_StaminaGain   = PLAYER_STAMINA_GAIN;
	Npc[m_nIndex].m_StaminaLoss   = PLAYER_STAMINA_LOSS;
	SetBaseResistData();
	SetBaseSpeedAndRadius();
	Npc[m_nIndex].RestoreNpcBaseInfo();
	m_BuyInfo.Clear();
	m_cMenuState.Release();
//	m_cChat.Release();
	memset(m_szTaskAnswerFun, 0, sizeof(m_szTaskAnswerFun));
	memset(m_szTaskAnswerCanshu, 0, sizeof(m_szTaskAnswerCanshu));
	m_nAvailableAnswerNum = 0;

	Npc[m_nIndex].m_Experience = 0;
	memset(Npc[m_nIndex].m_szChatBuffer, 0, sizeof(Npc[m_nIndex].m_szChatBuffer));
	Npc[m_nIndex].m_nCurChatTime = 0;
	
	m_RunStatus = 1;
	m_nLeftSkillID = 0;
	m_nLeftSkillLevel = 0;
	m_nRightSkillID = 0;
	m_nRightSkillLevel = 0;
	m_nPeapleIdx = 0;
	m_nObjectIdx = 0;
	m_MouseDown[0] = 0;
	m_MouseDown[1] = 0;
	Npc[m_nIndex].m_SyncSignal = 0;

	//m_bIsPlayerInGame = true;//锟斤拷锟斤拷锟斤拷锟斤拷丫锟斤拷诮锟斤拷锟斤拷锟较纷刺?
	/*this->m_nIndex = NpcSet.SearchID(PlaySync->m_dwID);
	this->m_dwID = g_FileName2Id(Npc[m_nIndex].Name); //稀锟斤拷锟斤拷
	Npc[m_nIndex].m_Kind = kind_player;
	Npc[m_nIndex].m_Level = (WORD)PlaySync->m_btLevel;*/
	//char mgs[128]={0};
//	t_sprintf(mgs,"锟斤拷锟斤拷:%s 锟斤拷锟斤拷:%d,dwid:%u,锟饺硷拷:%d",Npc[m_nIndex].Name,this->m_nIndex,PlaySync->m_dwID,PlaySync->m_btLevel);
	//ccMessageBox_new(mgs,"SyncCurPlayer");
}


bool KPlayer::CheckTrading()
{
	return (m_cMenuState.m_nState == PLAYER_MENU_STATE_TRADING);
}
//锟斤拷锟矫伙拷锟斤拷锟剿猴拷
void	KPlayer::SetFirstDamage()
{
	int nDamageBase;

	nDamageBase = m_nCurStrength / STRENGTH_SET_DAMAGE_VALUE + 1;   //锟斤拷锟斤拷锟斤拷锟斤拷 6 锟斤拷 锟斤拷锟斤拷锟剿猴拷
	
	Npc[m_nIndex].m_PhysicsDamage.nValue[0] = nDamageBase;
	Npc[m_nIndex].m_PhysicsDamage.nValue[2] = nDamageBase;
	Npc[m_nIndex].m_PhysicsDamage.nValue[1] = 0;

	Npc[m_nIndex].m_CurrentPhysicsMagicDamageV.nValue[0] = 0;
	Npc[m_nIndex].m_CurrentPhysicsMagicDamageV.nValue[2] = 0;
	Npc[m_nIndex].m_CurrentPhysicsMagicDamageV.nValue[1] = 0;

	Npc[m_nIndex].m_CurrentPhysicsMagicDamageP.nValue[0] = 0;
	Npc[m_nIndex].m_CurrentPhysicsMagicDamageP.nValue[2] = 0;
	Npc[m_nIndex].m_CurrentPhysicsMagicDamageP.nValue[1] = 0;
	
	Npc[m_nIndex].m_CurrentMagicFireDamage.nValue[0] = 0;
	Npc[m_nIndex].m_CurrentMagicFireDamage.nValue[1] = 0;
	Npc[m_nIndex].m_CurrentMagicFireDamage.nValue[2] = 0;
	
	Npc[m_nIndex].m_CurrentMagicColdDamage.nValue[0] = 0;
	Npc[m_nIndex].m_CurrentMagicColdDamage.nValue[1] = 0;
	Npc[m_nIndex].m_CurrentMagicColdDamage.nValue[2] = 0;
	
	Npc[m_nIndex].m_CurrentMagicLightDamage.nValue[0] = 0;
	Npc[m_nIndex].m_CurrentMagicLightDamage.nValue[1] = 0;
	Npc[m_nIndex].m_CurrentMagicLightDamage.nValue[2] = 0;
	
	Npc[m_nIndex].m_CurrentMagicPoisonDamage.nValue[0] = 0;
	Npc[m_nIndex].m_CurrentMagicPoisonDamage.nValue[1] = 0;
	Npc[m_nIndex].m_CurrentMagicPoisonDamage.nValue[2] = 0;
	
}

void	KPlayer::SetBaseAttackRating()
{
	Npc[m_nIndex].m_AttackRating = m_nDexterity * 4 - 28;
}

void	KPlayer::SetBaseDefence()
{
	Npc[m_nIndex].m_Defend = m_nDexterity >> 2;
}
//原始锟斤拷锟斤拷锟?
void	KPlayer::SetBaseResistData()
{
	Npc[m_nIndex].m_FireResist			= PlayerSet.m_cLevelAdd.GetFireResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_ColdResist			= PlayerSet.m_cLevelAdd.GetColdResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_PoisonResist		= PlayerSet.m_cLevelAdd.GetPoisonResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_LightResist			= PlayerSet.m_cLevelAdd.GetLightResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);
	Npc[m_nIndex].m_PhysicsResist		= PlayerSet.m_cLevelAdd.GetPhysicsResist(Npc[m_nIndex].m_Series, Npc[m_nIndex].m_Level);

	/*
	Npc[m_nIndex].m_FireResistMax			= BASE_FIRE_RESIST_MAX;
	Npc[m_nIndex].m_ColdResistMax			= BASE_COLD_RESIST_MAX;
	Npc[m_nIndex].m_PoisonResistMax			= BASE_POISON_RESIST_MAX;
	Npc[m_nIndex].m_LightResistMax			= BASE_LIGHT_RESIST_MAX;
	Npc[m_nIndex].m_PhysicsResistMax		= BASE_PHYSICS_RESIST_MAX;
	*///Old code

	//-------New code read from config
	int resistMax = 0;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_FIRE_RESIST_MAX", BASE_FIRE_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_FireResistMax		= resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_COLD_RESIST_MAX", BASE_COLD_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_ColdResistMax		= resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_POISON_RESIST_MAX", BASE_POISON_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_PoisonResistMax		= resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_LIGHT_RESIST_MAX", BASE_LIGHT_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_LightResistMax		= resistMax;

	g_GameSetTing.GetInteger("SYSTEM", "BASE_PHYSICS_RESIST_MAX", BASE_PHYSICS_RESIST_MAX, &resistMax);
	Npc[m_nIndex].m_PhysicsResistMax	= resistMax;
	//-------
}

void	KPlayer::SetBaseSpeedAndRadius()
{
	Npc[m_nIndex].m_WalkSpeed    = BASE_WALK_SPEED;
	Npc[m_nIndex].m_RunSpeed     = BASE_RUN_SPEED;
	Npc[m_nIndex].m_AttackSpeed  = BASE_ATTACK_SPEED;
	Npc[m_nIndex].m_CastSpeed    = BASE_CAST_SPEED;
	Npc[m_nIndex].m_VisionRadius = BASE_VISION_RADIUS;
	Npc[m_nIndex].m_HitRecover   = BASE_HIT_RECOVER;
}

//锟酵伙拷锟剿版本   锟皆伙拷NPC 执锟叫脚憋拷
void KPlayer::DialogNpc(int nIndex,BOOL nIsServer)
{
	if (nIndex > 0 && Npc[nIndex].m_Index > 0)
	{
		//char nMgs[256]={0};
		//if (Npc[nIndex].GetstrInfo(STR_ACTION_SCRIPT,nMgs))
		if (!nIsServer)
		{
			//ExecuteScriptD(Npc[nIndex].m_ActionScriptID,"main",Npc[nIndex].Name,"",nIndex,Npc[nIndex].m_dwID,0,0,0,TRUE);
		}
		else
		{
			PLAYER_DIALOG_NPC_COMMAND DialogNpcCmd;
			DialogNpcCmd.nNpcId = Npc[nIndex].m_dwID;
			DialogNpcCmd.ProtocolType = c2s_dialognpc;		
		if (g_pClient)
			g_pClient->SendPackToServer(&DialogNpcCmd, sizeof(PLAYER_DIALOG_NPC_COMMAND));
			
		}
	}
}

void KPlayer::OpenBaiTan(DWORD nIndwId)
{
    CCLOG("KPlayer::OpenBaiTan 4902");
	g_cSellItem.ApplyViewItem(nIndwId);
}

void KPlayer::CheckObject(int nIdx)
{
/*	enum	// 锟斤拷锟斤拷锟斤拷锟?
{
Obj_Kind_MapObj = 0,		// 锟斤拷图锟斤拷锟斤拷锟斤拷锟揭拷锟斤拷诘锟酵硷拷锟斤拷锟?
Obj_Kind_Body,				// npc 锟斤拷尸锟斤拷
Obj_Kind_Box,				// 锟斤拷锟斤拷
Obj_Kind_Item,				// 锟斤拷锟节碉拷锟较碉拷装锟斤拷
Obj_Kind_Money,				// 锟斤拷锟节碉拷锟较碉拷钱
Obj_Kind_LoopSound,			// 循锟斤拷锟斤拷效
Obj_Kind_RandSound,			// 锟斤拷锟斤拷锟叫?
Obj_Kind_Light,				// 锟斤拷源锟斤拷3D模式锟叫凤拷锟斤拷亩锟斤拷锟斤拷锟?
Obj_Kind_Door,				// 锟斤拷锟斤拷
Obj_Kind_Trap,				// 锟斤拷锟斤拷
Obj_Kind_Prop,				// 小锟斤拷锟竭ｏ拷锟斤拷锟斤拷锟斤拷 锟斤拷锟斤拷锟斤拷
Obj_Kind_Num,				// 锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟?
};*/
	
	switch(Object_[nIdx].m_nKind)
	{
//////原锟斤拷没锟叫碉拷/////////////
	case Obj_Kind_Item:
		PickUpObj(nIdx);
		Npc[m_nIndex].m_nObjectIdx = 0;
		break;
	case Obj_Kind_Money:
		PickUpObj(nIdx);
		Npc[m_nIndex].m_nObjectIdx = 0;
		break;
	case Obj_Kind_Box:
	case Obj_Kind_Door:
	case Obj_Kind_Trap:  //锟斤拷锟斤拷锟斤拷 
	case Obj_Kind_Prop:	 //锟斤拷锟斤拷锟斤拷锟?
		this->ObjMouseClick(nIdx);
		//Npc[m_nIndex].m_nIsOver=TRUE;
		Npc[m_nIndex].m_nObjectIdx = 0;
		break;
	default:
		break;
	}
	m_nObjectIdx = 0;
	m_nPickObjectIdx = 0;
}

void KPlayer::DrawSelectInfo()   //选锟斤拷锟斤拷锟斤拷锟斤拷锟? 锟斤拷锟斤拷示
{
	if (m_nIndex <= 0)
		return;

	if (m_nPeapleIdx)
	{//npc
		if (Npc[m_nPeapleIdx].m_Kind == kind_player) // 锟斤拷锟?
		{
			if (!NpcSet.CheckShowName())
			{
				Npc[m_nPeapleIdx].PaintInfo(Npc[m_nPeapleIdx].GetNpcPate(), true);
			}
		}
		else if (Npc[m_nPeapleIdx].m_Kind == kind_dialoger)  //锟皆伙拷锟斤拷
		{
			if (!NpcSet.CheckShowName())
			{
			    Npc[m_nPeapleIdx].PaintInfo(Npc[m_nPeapleIdx].GetNpcPate(), true);
			}
		}
		else if (Npc[m_nPeapleIdx].m_Kind == kind_partner)  //同锟斤拷锟斤拷
		{
			if (!NpcSet.CheckShowName())
			{
				Npc[m_nPeapleIdx].PaintInfo(Npc[m_nPeapleIdx].GetNpcPate(), true);
			}
		}
		else   //锟斤拷锟斤拷冒血锟斤拷锟斤拷
		{
			Npc[m_nPeapleIdx].DrawBlood();   //锟斤拷锟斤拷血锟斤拷  冒血锟斤拷锟斤拷
		}

		return;
	}
	if (m_nObjectIdx)
	{//锟斤拷品
		if (!ObjSet.CheckShowName())
			Object_[m_nObjectIdx].DrawInfo();
		//	Object_[m_nObjectIdx].DrawBorder();
		return;
	}
}

//dame tu trang bi code tai day
void KPlayer::GetEchoDamage(int* nMin, int* nMax, int nType)
{
	//int nSkillId;
	//*nMin = 0;
	//*nMax = 0;
	//
	//if (m_nIndex <= 0 || m_nIndex >= MAX_NPC || nType < 0 || nType > 1 || NULL == nMin || NULL == nMax)
	//	return;

	//nSkillId = (0 == nType)?m_nLeftSkillID:m_nRightSkillID;

	//int nListidx  = Npc[m_nIndex].m_SkillList.FindSame(nSkillId);
	//int nLevel    = Npc[m_nIndex].m_SkillList.GetCurrentLevelByIdx(nListidx);
	//int nEnChance = Npc[m_nIndex].m_SkillList.GetEnChance(nListidx);

	//if (nSkillId <= 0 ||nLevel <= 0 || nLevel >= MAX_SKILLLEVEL)
	//	return;
	//
	//KMagicAttrib*	pMagicData = NULL;
	//
	//KSkill * pOrdinSkill = (KSkill *) g_SkillManager.GetSkill(nSkillId, nLevel);
	//if (!pOrdinSkill) 
 //       return ;

	///*switch(pOrdinSkill->GetSkillStyle())
	//{
	//case SKILL_SS_Missles:
	//case SKILL_SS_Melee:
	//	break;
	//case SKILL_SS_InitiativeNpcState:
	//	break;
	//case SKILL_SS_PassivityNpcState:
	//default:
	//	return;
	//}*/
	//
	//BOOL	bIsPhysical = pOrdinSkill->IsPhysical();          //物理攻击
	//BOOL	bIsMagic = pOrdinSkill->IsMagic();                //1内功系 或0外攻系

	//pMagicData = pOrdinSkill->GetDamageAttribs();     //攻击技能数据

	//if (!pMagicData)
	//	return;
	////力量伤害+武器基本伤害+外普点=基本的伤害
	//int nMinNpcDamage = Npc[m_nIndex].m_PhysicsDamage.nValue[0] + Npc[m_nIndex].m_CurrentPhysicsMagicDamageV.nValue[0];
	//int nMaxNpcDamage = Npc[m_nIndex].m_PhysicsDamage.nValue[2] + Npc[m_nIndex].m_CurrentPhysicsMagicDamageV.nValue[2];

	////	nMinDamage = m_PhysicsDamage.nValue[0] + m_CurrentPhysicsMagicDamageV.nValue[0]; //基本伤害+铺点伤害
	////nMaxDamage = m_PhysicsDamage.nValue[2] + m_CurrentPhysicsMagicDamageV.nValue[2];

	//int nEnhancew = 0;
	//if (Npc[m_nIndex].IsPlayer())
	//{//是人物
	//	if (equip_meleeweapon == m_ItemList.GetWeaponType())
	//		nEnhancew = Npc[m_nIndex].m_CurrentMeleeEnhance[m_ItemList.GetWeaponParticular()];
	//	else if (equip_rangeweapon == m_ItemList.GetWeaponType())
	//		nEnhancew = Npc[m_nIndex].m_CurrentRangeEnhance;
	//	else
	//		nEnhancew = Npc[m_nIndex].m_CurrentHandEnhance;
	//}

	////基本伤害
	//nMinNpcDamage = (nMinNpcDamage*(100 + nEnhancew) / 100);//nMinNpcDamage +(nMinNpcDamage*nEnhancew)/100;
	//nMaxNpcDamage = (nMaxNpcDamage*(100 + nEnhancew) / 100);//nMaxNpcDamage +(nMinNpcDamage*nEnhancew)/100;

	////0 //命中点
	//if (magic_attackrating_v == pMagicData->nAttribType)
	//{
	//	Npc[m_nIndex].m_CurrentSkillMingZhong = Npc[m_nIndex].m_AttackRating + pMagicData->nValue[0];
	//}
	//pMagicData++; //1 命中率百分比
	//if (magic_attackrating_p == pMagicData->nAttribType)   //命中率百分比
	//{
	//	Npc[m_nIndex].m_CurrentSkillMingZhong = Npc[m_nIndex].m_AttackRating*(100 + pMagicData->nValue[0]) / 100;
	//}
	//pMagicData++; //2 //闪避率
	//if (magic_ignoredefense_p == pMagicData->nAttribType)
	//{

	//}
	//pMagicData++; //3 普点伤害
	//if (magic_physicsdamage_v == pMagicData->nAttribType) //普点伤害 点
	//{
	//	if (bIsMagic)
	//	{//脚本基本数据+内普状态(装备+技能的状态)
	//	 //pMagicData->nValue[0] = pMagicData->nValue[0]+nMaxNpcDamage;
	//		*nMin += ((pMagicData->nValue[0] + Npc[m_nIndex].m_CurrentAddmagicphysicsDamage + nMinNpcDamage)*(100 + Npc[m_nIndex].m_CurrentAddmagicphysicsDamageP) / 100);
	//		*nMax += ((pMagicData->nValue[2] + Npc[m_nIndex].m_CurrentAddmagicphysicsDamage + nMaxNpcDamage)*(100 + Npc[m_nIndex].m_CurrentAddmagicphysicsDamageP) / 100);
	//	}
	//	else
	//	{//脚本基本数据+外普状态(装备+技能的状态)
	//		*nMin += ((pMagicData->nValue[0] + Npc[m_nIndex].m_CurrentAddPhysicsDamage + nMinNpcDamage)*(100 + Npc[m_nIndex].m_CurrentAddPhysicsDamageP) / 100);
	//		*nMax += ((pMagicData->nValue[2] + Npc[m_nIndex].m_CurrentAddPhysicsDamage + nMaxNpcDamage)*(100 + Npc[m_nIndex].m_CurrentAddPhysicsDamageP) / 100);
	//	}
	//}
	//pMagicData++; // 4 冰伤害
	//if (magic_colddamage_v == pMagicData->nAttribType)
	//{
	//	*nMin += (pMagicData->nValue[0] + nMinNpcDamage);
	//	*nMax += (pMagicData->nValue[2] + nMaxNpcDamage);

	//	if (bIsMagic)  //内冰
	//	{
	//		*nMin += Npc[m_nIndex].m_CurrentMagicColdDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddmagicColdDamagicv;
	//		*nMax += Npc[m_nIndex].m_CurrentMagicColdDamage.nValue[2] + Npc[m_nIndex].m_CurrentAddmagicColdDamagicv;
	//	}
	//	else
	//	{
	//		*nMin += Npc[m_nIndex].m_CurrentMagicColdDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddColdDamagev;
	//		*nMax += Npc[m_nIndex].m_CurrentMagicColdDamage.nValue[2] + Npc[m_nIndex].m_CurrentAddColdDamagev;
	//	}
	//}
	//pMagicData++; //5  火伤害
	//if (magic_firedamage_v == pMagicData->nAttribType)
	//{
	//	*nMin += ((pMagicData->nValue[0] + nMinNpcDamage)*(100 + Npc[m_nIndex].m_CurrentFireEnhance) / 100);
	//	*nMax += ((pMagicData->nValue[2] + nMaxNpcDamage)*(100 + Npc[m_nIndex].m_CurrentFireEnhance) / 100);

	//	if (bIsMagic)
	//	{//内功
	//		*nMin += Npc[m_nIndex].m_CurrentMagicFireDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddmagicFireDamagicv;
	//		*nMax += Npc[m_nIndex].m_CurrentMagicFireDamage.nValue[2] + Npc[m_nIndex].m_CurrentAddmagicFireDamagicv;
	//	}
	//	else
	//	{//外功
	//		*nMin += Npc[m_nIndex].m_CurrentMagicFireDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddFireDamagev;
	//		*nMax += Npc[m_nIndex].m_CurrentMagicFireDamage.nValue[2] + Npc[m_nIndex].m_CurrentAddFireDamagev;
	//	}
	//}
	//pMagicData++;// 6 雷伤害
	//if (magic_lightingdamage_v == pMagicData->nAttribType)
	//{
	//	*nMin += (pMagicData->nValue[0] + nMinNpcDamage);
	//	*nMax += (pMagicData->nValue[2] + nMaxNpcDamage);

	//	if (bIsMagic)
	//	{
	//		*nMin += Npc[m_nIndex].m_CurrentMagicLightDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddmagicLightDamagicv;
	//		*nMax += Npc[m_nIndex].m_CurrentMagicLightDamage.nValue[2] + Npc[m_nIndex].m_CurrentAddmagicLightDamagicv;
	//	}
	//	else
	//	{
	//		*nMin += Npc[m_nIndex].m_CurrentMagicLightDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddLighDamagev;
	//		*nMax += Npc[m_nIndex].m_CurrentMagicLightDamage.nValue[2] + Npc[m_nIndex].m_CurrentAddLighDamagev;
	//	}
	//}
	//pMagicData++; // 7 毒伤害
	//if (magic_poisondamage_v == pMagicData->nAttribType)
	//{
	//	*nMin += (pMagicData->nValue[0] + nMinNpcDamage);//技能基本数据
	//	*nMax += (pMagicData->nValue[0] + nMaxNpcDamage);

	//	if (bIsMagic)
	//	{//内毒  
	//		*nMin += Npc[m_nIndex].m_CurrentMagicPoisonDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddmagicPoisonDamagicv;
	//		*nMax += Npc[m_nIndex].m_CurrentMagicPoisonDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddmagicPoisonDamagicv;
	//	}
	//	else
	//	{//外毒  
	//		int nPoisonDamage = Npc[m_nIndex].m_CurrentMagicPoisonDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddPoisonDamagev;
	//		*nMin += nPoisonDamage;
	//		*nMax += nPoisonDamage;
	//	}
	//}
	//pMagicData++;// 8 穿刺伤害（无视防御）
	//if (magic_magicdamage_v == pMagicData->nAttribType)
	//{
	//	*nMin += pMagicData->nValue[0];
	//	*nMax += pMagicData->nValue[2];
	//}
	//pMagicData++;//9普攻百分比
	//if (magic_physicsenhance_p == pMagicData->nAttribType)
	//{
	//	if (bIsMagic)
	//	{//脚本基本数据+内普状态(装备+技能的状态)
	//		*nMin += ((nMinNpcDamage + Npc[m_nIndex].m_CurrentAddmagicphysicsDamage)*(100 + pMagicData->nValue[0] + Npc[m_nIndex].m_CurrentAddmagicphysicsDamageP) / 100);
	//		*nMax += ((nMaxNpcDamage + Npc[m_nIndex].m_CurrentAddmagicphysicsDamage)*(100 + pMagicData->nValue[0] + Npc[m_nIndex].m_CurrentAddmagicphysicsDamageP) / 100);
	//	}
	//	else
	//	{//脚本基本数据+外普状态(装备+技能的状态)
	//		*nMin = ((nMinNpcDamage + Npc[m_nIndex].m_CurrentAddPhysicsDamage)*(100 + pMagicData->nValue[0] + Npc[m_nIndex].m_CurrentAddPhysicsDamageP) / 100);
	//		*nMax = ((nMaxNpcDamage + Npc[m_nIndex].m_CurrentAddPhysicsDamage)*(100 + pMagicData->nValue[0] + Npc[m_nIndex].m_CurrentAddPhysicsDamageP) / 100);
	//	}
	//}
	//pMagicData++;//10
	//pMagicData++;//11
	//pMagicData++;//12
	//pMagicData++;//13
	//pMagicData++;//14
	//pMagicData++;//15
	//pMagicData++;//16
	//pMagicData++;//17
	//pMagicData++;//18
	//pMagicData++;//19

	//*nMin = (*nMin*(100 + nEnChance)) / 100;
	//*nMax = (*nMax*(100 + nEnChance)) / 100;

	if (!nMin || !nMax)
	return;

	if (m_nIndex <= 0 || m_nIndex >= MAX_NPC)
	return;

	int nSkillID = 0;
	if (nType == 0)
	{
		nSkillID = m_nLeftSkillID;
	}
	else
	{
		int nActiveID = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_ActiveSkillID;
		if (((KgameWorldVN*)g_GameWorld)->InAuxiliary(nActiveID))
		{
			nSkillID = nActiveID;
		}
	}
	if (nSkillID <= 0)
	return;

	int nListidx = Npc[m_nIndex].m_SkillList.FindSame(nSkillID);
	int nLevel = Npc[m_nIndex].m_SkillList.GetCurrentLevelByIdx(nListidx);
	if (nLevel <= 0 || nLevel >= MAX_SKILLLEVEL)
	return;

	KSkill* pOrdinSkill = (KSkill*)g_SkillManager.GetSkill(nSkillID, nLevel);
	if (!pOrdinSkill)
	return;
	BOOL bIsPhysical = pOrdinSkill->IsPhysical();
	BOOL bIsMagic = pOrdinSkill->IsMagic();
	int nEnChance = Npc[m_nIndex].m_SkillList.GetEnChance(nListidx); // ho tro tu cac ki nang khac

	//=================== Cong thuc tinh luc tay Ngoai Cong===================================
	// A = STVL(min/max) cua vu khi + SucManh/5 (Duong mon: ThanPhap/5) + STVL Diem cua vu khi
	int pAMin = 0, pAMax = 0;

	// B = %STVL(Vu khi) + %STVL(Chieu dang su dung) + %STVL ho tro tu tran phai...
	int pBMin = 0, pBMax = 0;

	// C = [Bang Sat + Loi Sat + Hoa Sat] co duoc tu vu khi, chieu thuc dang dung, tran phai...
	int pCMin = 0, pCMax = 0;

	// D = DocSat*6 (co duoc tu vu khi hoac chieu ho tro, tran phai...)
	int pDMin = 0, pDMax = 0;

	// E = DocSat*6 (co duoc tu chieu thuc dang dung)
	int pEMin = 0, pEMax = 0;

	// F = Bang, Hoa, Loi cua chieu thuc dang dung
	int pFMin = 0, pFMax = 0;

	// H = (A*(1 + %STVL"Chieu dang dung") + E + F) * Enchane(%ho tro tu ki nang khac)
	int pHMin = 0, pHMax = 0;
	int pHPercent = 0; // %STVL cua chieu dang dung
	int pCurHsMin = 0, pCurHsMax = 0; // hoa sat cua chieu dang dung
	// Tong luc tay: K = [A*(1+B)] + C + D + H
	// ==============================================================================================

	// =================== Cong thuc tinh luc tay he noi cong =======================================
	// 	A = (Bang/Loi/Doc/Hoa) + STVL diem (noi cong) cua chieu dang dung
	//  B =  (Bang/Loi/Doc/Hoa) + STVL diem (noi cong) cua chieu ho tro + tran phai + vu khi
	// 	C = % them duoc tu nhung ki nang khac (Enchane)
	// 	Final = A(C+1) + B
	// ==============================================================================================
	int mAMin = 0, mAMax = 0;
	int mBMin = 0, mBMax = 0;

	mBMin += Npc[m_nIndex].m_PhysicsDamage.nValue[0];
	mBMax += Npc[m_nIndex].m_PhysicsDamage.nValue[2];

	pAMin += Npc[m_nIndex].m_PhysicsDamage.nValue[0] + Npc[m_nIndex].m_CurrentAddPhysicsDamage;//sat thuong vat ly ngoai - diem
	pAMax += Npc[m_nIndex].m_PhysicsDamage.nValue[2] + Npc[m_nIndex].m_CurrentAddPhysicsDamage;//sat thuong vat ly ngoai - diem

	KMagicAttrib* pData = pOrdinSkill->GetDamageAttribs();
	if (!pData)
	return;

	// %STVL cua vu khi va chieu ho tro, tran phai (Sat thuong vat ly: x% + Sat thuong vat ly - ngoai cong: x%)
	pBMin += Npc[m_nIndex].m_CurrentPhysicsMagicDamageP.nValue[0] + Npc[m_nIndex].m_CurrentAddPhysicsDamageP;
	pBMax += Npc[m_nIndex].m_CurrentPhysicsMagicDamageP.nValue[2] + Npc[m_nIndex].m_CurrentAddPhysicsDamageP;

	// Tong luc tay 3 loai sat thuong: bang sat, hoa sat, loi sat co duoc tu vu khi, chieu ho tro, va tran phai
	pCMin += Npc[m_nIndex].m_CurrentAddColdDamagev + Npc[m_nIndex].m_CurrentAddFireDamagev + Npc[m_nIndex].m_CurrentAddLighDamagev;
	pCMax += Npc[m_nIndex].m_CurrentAddColdDamagev + Npc[m_nIndex].m_CurrentAddFireDamagev + Npc[m_nIndex].m_CurrentAddLighDamagev;

	// Doc sat co duoc tu vu khi, chieu ho tro, tran phai
	pDMin += Npc[m_nIndex].m_CurrentAddPoisonDamagev * 6;
	pDMin += Npc[m_nIndex].m_CurrentAddPoisonDamagev * 6;

	//0 do chinh xac diem
	if (magic_attackrating_v == pData->nAttribType) //命中点
	{
		Npc[m_nIndex].m_CurrentSkillMingZhong = Npc[m_nIndex].m_AttackRating + pData->nValue[0];
	}
	else
	{
		Npc[m_nIndex].m_CurrentSkillMingZhong = 0;
	}

	pData++; //1 //闪避率 do chinh xac phan tram
	if (magic_attackrating_p == pData->nAttribType)   //命中率百分比
	{
		Npc[m_nIndex].m_CurrentSkillMingZhong = Npc[m_nIndex].m_AttackRating * (100 + pData->nValue[0]) / 100;
	}
	else
	{
		Npc[m_nIndex].m_CurrentSkillMingZhong = 0;
	}

	pData++; //2 bo qua ne tranh phan tram //add by tuanln
	if (magic_ignoredefense_p == pData->nAttribType) {}

	pData++; //3 普点伤害+普百分比伤害	//sat thuong vat ly - noi diem
	if (magic_physicsdamage_v == pData->nAttribType)//if (magic_physicsenhance_p == pData->nAttribType)
	{
		if (bIsMagic)
		{
			mAMin += pData->nValue[0];
			mAMax += pData->nValue[0];

			mBMin += Npc[m_nIndex].m_CurrentAddmagicphysicsDamage;
			mBMax += Npc[m_nIndex].m_CurrentAddmagicphysicsDamage;
		}
	}

	pData++; // 4 冰伤害 bang sat diem
	if (magic_colddamage_v == pData->nAttribType)   //  bang sat
	{
		if (bIsMagic)  //内冰
		{
			mAMin += pData->nValue[0];
			mAMax += pData->nValue[2];

			mBMin += Npc[m_nIndex].m_CurrentAddmagicColdDamagicv;
			mBMax += Npc[m_nIndex].m_CurrentAddmagicColdDamagicv;
		}
		else
		{
			// Bang sat co duoc tu chieu thuc dang su dung
			pCMin += pData->nValue[0];
			pCMax += pData->nValue[2];

			pFMin += pData->nValue[0];
			pFMax += pData->nValue[2];
		}
	}

	pData++; //5  火伤害 hoa sat diem
	if (magic_firedamage_v == pData->nAttribType)   //hoa sat
	{
		if (bIsMagic)
		{
			mAMin += pData->nValue[0];
			mAMax += pData->nValue[2];

			mBMin += Npc[m_nIndex].m_CurrentAddmagicFireDamagicv;
			mBMax += Npc[m_nIndex].m_CurrentAddmagicFireDamagicv;
		}
		else
		{
			// Hoa sat co duoc tu chieu thuc dang su dung
			pCMin += pData->nValue[0];
			pCMax += pData->nValue[2];

			pFMin += pData->nValue[0];
			pFMax += pData->nValue[2];
		}
		pCurHsMin = pData->nValue[0];
		pCurHsMax = pData->nValue[2];
	}

	pData++;// 6 雷伤害 loi sat diem
	if (magic_lightingdamage_v == pData->nAttribType)   //loi sat
	{
		if (bIsMagic)
		{
			mAMin += pData->nValue[0];
			mAMax += pData->nValue[2];

			mBMin += Npc[m_nIndex].m_CurrentAddmagicLightDamagicv;
			mBMax += Npc[m_nIndex].m_CurrentAddmagicLightDamagicv;
		}
		else
		{
			// loi sat co duoc tu chieu thuc dang su dung
			pCMin += pData->nValue[0];
			pCMax += pData->nValue[2];

			pFMin += pData->nValue[0];
			pFMax += pData->nValue[2];
		}
	}

	pData++; // 7 毒伤害 doc sat diem
	if (magic_poisondamage_v == pData->nAttribType) //doc sat
	{
		if (bIsMagic)
		{
			mAMin += pData->nValue[0] * 6;
			mAMax += pData->nValue[0] * 6;

			mBMin += Npc[m_nIndex].m_CurrentAddmagicPoisonDamagicv;
			mBMax += Npc[m_nIndex].m_CurrentAddmagicPoisonDamagicv;
		}
		else
		{
			// Doc sat co duoc tu chieu thuc dang dung
			pEMin += pData->nValue[0] * 6;
			pEMax += pData->nValue[0] * 6;
		}
	}

	pData++;// 8 穿刺伤害（无视防御） //sat thuong ngu hanh diem
	if (magic_magicdamage_v == pData->nAttribType)
	{
	}

	pData++;//9 sat thuong vat ly phan tram
    if (magic_physicsenhance_p == pData->nAttribType) //if (magic_magicdamage_v == pData->nAttribType)
	{
		if (!bIsMagic)
		{
			pBMin += pData->nValue[0]; // STVL% cua chieu dang su dung
			pBMax += pData->nValue[0];
			pHPercent += pData->nValue[0];
		}
	}
	pData++;//10
	pData++;//11
	pData++;//12
	pData++;//13
	pData++;//14
	pData++;//15
	pData++;//16
	pData++;//17
	pData++;//18
	pData++;//19

	if (bIsMagic)
	{
		*nMin = mAMin * (nEnChance / 100.0f + 1) + mBMin;
		*nMax = mAMax * (nEnChance / 100.0f + 1) + mBMax;
	}
	else
	{
		pHMin = (pAMin * (1 + pHPercent / 100.0f) + pEMin + pFMin) * nEnChance / 100.0f;
		pHMax = (pAMax * (1 + pHPercent / 100.0f) + pEMax + pFMax) * nEnChance / 100.0f;

		// final: K = [A*(1+B)] + C + D + H
		*nMin = pAMin * (1 + pBMin / 100.0f) + pCMin + pDMin + pHMin;
		*nMax = pAMax * (1 + pBMax / 100.0f) + pCMax + pDMin + pHMax;
	}

	if (Npc[m_nIndex].m_CurrentLightEnhance > 0)
	{
		*nMin += (*nMax - *nMin) * Npc[m_nIndex].m_CurrentLightEnhance / 100.0f;
	}
	if (Npc[m_nIndex].m_CurrentFireEnhance > 0)
	{
		*nMax += pCurHsMax * (1 + nEnChance / 100.0f) * Npc[m_nIndex].m_CurrentFireEnhance / 100.0f;
	}
}
//#endif

//锟斤拷装锟角碉拷锟矫猴拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟剿猴拷
void KPlayer::SetNpcDamageAttrib()
{
	SetNpcPhysicsDamage();
}
//锟斤拷锟矫匡拷锟斤拷锟? 目锟斤拷锟酵硷拷锟?

void KPlayer::SetExtGameTime(DWORD nPoint)
{
	m_GameLeftTime       = nPoint;
}

UINT KPlayer::GetExtPoint()
{
	return m_nExtPoint;  //锟斤拷展锟斤拷 锟斤拷员锟斤拷值
}

void KPlayer::ApplyCreateItemRef(int nItemID, int idx)
{
	if (!m_ItemList.FindSame(nItemID))
	{
		// ko co vat pham trong hanh trang
		return;
	}

	PLAYER_CREATE_REF_ITEM_COMMAND createRef;
	createRef.ProtocolType = c2s_create_ref_item;
	createRef.nIndex = idx;
	createRef.ndwID = Item[nItemID].GetID();

	if (g_pClient)
		g_pClient->SendPackToServer(&createRef, sizeof(PLAYER_CREATE_REF_ITEM_COMMAND));
}

void KPlayer::ApplyRemoveItemRef(int refIndex)
{
	PLAYER_REMOVE_REF_ITEM_COMMAND removeRef;
	removeRef.ProtocolType = c2s_remove_ref_item;
	removeRef.nIndex = refIndex;

	if (g_pClient)
		g_pClient->SendPackToServer(&removeRef, sizeof(PLAYER_REMOVE_REF_ITEM_COMMAND));
}

void KPlayer::s2cSyncRefItem(BYTE* pMsg)
{
	REF_ITEM_SYNC* rItemSync = (REF_ITEM_SYNC*)pMsg;

	int idx = rItemSync->nIndex;
	if (idx < 0 || idx >= IMMEDIACY_ROOM_WIDTH * IMMEDIACY_ROOM_HEIGHT)
		return;

	int itemID = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchID(rItemSync->ndwID);
	if (!itemID)
		m_ItemList.m_refItem[idx].nameID = 0;
	else
		m_ItemList.m_refItem[idx].nameID = g_FileName2Id(Item[itemID].GetName());

	if (!g_GameWorld) return;
	
	((KgameWorldVN *)g_GameWorld)->UpdateItemImmediacyBox();
	//g_UiPlayerBar->UpdateItemImmediacyBox();
}
// 锟斤拷品锟斤拷应锟侥诧拷锟斤拷锟斤拷
//     锟斤拷锟斤拷锟狡凤拷锟?1锟斤拷锟接碉拷锟较硷拷锟斤拷品 2锟斤拷锟脚憋拷锟斤拷锟斤拷直锟接革拷 3锟斤拷锟斤拷锟斤拷 4锟斤拷player 之锟斤拷锟斤拷
//               锟斤拷(通锟斤拷锟斤拷锟斤拷实锟斤拷)
//         锟酵伙拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷希锟饺伙拷锟酵伙拷锟斤拷通锟斤拷锟斤拷锟斤拷贸锟斤拷锟狡穒d锟斤拷应锟矫筹拷锟斤拷锟斤拷装锟斤拷锟斤拷锟斤拷锟斤拷
//         锟斤拷品锟斤拷锟斤拷位锟矫伙拷锟竭革拷锟斤拷锟斤拷锟侥硷拷锟姐，锟窖硷拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟秸碉拷锟斤拷锟斤拷锟斤拷锟斤拷
//         锟斤拷锟斤拷锟斤拷锟斤拷锟狡凤拷锟轿伙拷霉锟较碉拷锟饺伙拷锟斤拷锟酵伙拷锟剿的硷拷锟斤拷锟斤拷锟角凤拷锟斤拷确锟斤拷然锟斤拷锟斤拷锟斤拷锟接︼拷锟?
//         锟斤拷锟斤拷锟窖达拷锟斤拷锟斤拷锟斤拷锟斤拷锟酵伙拷锟斤拷
//     锟斤拷品锟斤拷位锟矫碉拷锟斤拷锟斤拷锟酵伙拷锟剿达拷锟斤拷锟斤拷锟狡凤拷锟皆次伙拷谩锟斤拷锟斤拷锟斤拷锟斤拷品目锟斤拷位锟矫ｏ拷然锟襟发革拷锟斤拷锟斤拷锟斤拷锟斤拷
//     锟斤拷锟斤拷锟斤拷确锟较猴拷通知锟酵伙拷锟斤拷锟斤拷锟斤拷确锟斤拷锟侥诧拷锟斤拷锟斤拷锟斤拷锟斤拷晒锟斤拷锟斤拷锟叫拷锟皆拷锟斤拷锟斤拷锟饺ワ拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷
//     值锟斤拷锟斤拷锟斤拷锟戒化锟斤拷锟斤拷锟斤拷通知锟酵伙拷锟剿ｏ拷
//     使锟斤拷锟斤拷品锟斤拷1锟斤拷锟斤拷药 2锟斤拷装锟斤拷锟斤拷锟斤拷锟斤拷壹锟斤拷锟斤拷锟斤拷
//         锟酵伙拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷什么位锟矫碉拷药锟斤拷同时锟酵伙拷锟剿碉拷锟斤拷应锟斤拷值锟斤拷锟斤拷锟斤拷应锟戒化锟斤拷锟斤拷
//         锟斤拷锟斤拷锟秸碉拷锟酵伙拷锟斤拷锟斤拷锟斤拷螅锟斤拷锟斤拷锟斤拷锟接︼拷锟斤拷荩锟酵拷锟絧layer同锟斤拷锟侥凤拷式通知锟酵伙拷锟斤拷锟斤拷锟斤拷
//         锟侥变化锟斤拷
//         装锟斤拷锟斤拷锟斤拷锟斤拷壹锟斤拷锟斤拷锟揭伙拷锟阶帮拷锟斤拷希锟斤拷远锟斤拷锟斤拷锟阶帮拷锟斤拷稀锟叫讹拷碌锟轿伙拷锟斤拷锟较拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟?
//         锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟斤拷锟皆拷锟斤拷锟斤拷锟斤拷锟斤拷锟?

//         锟斤拷锟阶的达拷锟斤拷没锟斤拷
