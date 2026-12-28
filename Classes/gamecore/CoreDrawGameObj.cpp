#include "KCore.h"
#include "KNpc.h"
#include "KMissle.h"
#include "KItem.h"
#include "KBuySell.h"
#include "KPlayer.h"
//#include "../../Represent/iRepresent/iRepresentshell.h"
#include "KSubWorldSet.h"
#include "../gamescene/KScenePlaceC.h"
#include "ImgRef.h"
#include "GameDataDef.h"
#include "KObjSet.h"
//=========================
#include "../engine/Text.h"
#include "CoreShell.h"
#include "CoreDrawGameObj.h"
//=========================
#define  PHYSICSSKILLICON "\\spr\\Ui\\技能图标\\icon_sk_ty_ap.spr"
#define  ADDSKILLPIONT    "\\spr\\Ui4\\common\\加点按钮.spr"
#define  SHOW_SPACE_HEIGHT 5
//=========================

void	CoreGetGameObjLightInfo(unsigned int uObjGenre, unsigned int uId, KLightInfo *pLightInfo)
{
	return;

	switch (uObjGenre)
	{
	case CGOG_NPC:   //NPC颜色加亮
		if (uId > 0 && uId < MAX_NPC)
		{
			int uMap=0;
			Npc[uId].GetMpsPos(&pLightInfo->oPosition.nX, &pLightInfo->oPosition.nY,&uMap);
			pLightInfo->oPosition.nZ = Npc[uId].m_Height;
			pLightInfo->dwColor = 0;
			if (Npc[uId].m_RedLum > 255)
			{
				Npc[uId].m_RedLum = 255;
			}
			if (Npc[uId].m_GreenLum > 255)
			{
				Npc[uId].m_GreenLum = 255;
			}
			if (Npc[uId].m_BlueLum > 255)
			{
				Npc[uId].m_BlueLum = 255;
			}
			pLightInfo->dwColor = 0xff000000 | Npc[uId].m_RedLum << 16 | Npc[uId].m_GreenLum << 8 | Npc[uId].m_BlueLum;
			pLightInfo->nRadius = Npc[uId].m_CurrentVisionRadius;
		}
		break;
	case CGOG_OBJECT:
		break;
	case CGOG_MISSLE:
		if (uId > 0 && uId < MAX_MISSLE)
		{
			if (Missle[uId].m_nMissleId > 0)
			{
				Missle[uId].GetLightInfo(pLightInfo);
			}
		} 
		break;
	default:
		break;
	}
}

BOOL CoreDrawGameObj(unsigned int uObjGenre, unsigned int uId, int x, int y, int Width, int Height, int nParam,int inParam)
{
	switch(uObjGenre)
	{
	case CGOG_NPC:
		{
		  if (uId > 0 && uId<MAX_NPC)
		  {
			    int nX=x,nY=y,nMap;
			    Npc[uId].GetMpsPos(&nX,&nY,&nMap);
				//开始检测是否在可见的屏幕范围内,如果在就绘画否则就 不绘画
			    SubWorld[0].GetLocalPositionByMps(nX, nY,0);

				if  (nX>visibleSize.width || nX<0 || nY<0 ||nY > visibleSize.height) 
				{
					if (g_GameWorld) //界面开始增加节点
						g_GameWorld->ClearOtherNode(1,Npc[uId].m_Index);

				    break;
				}

					Npc[uId].m_isDo = false;

				int nHeight = Npc[uId].GetNpcPate();

				Npc[uId].PaintBlood(0);	  //绘制冒血

				if ((nParam & IPOT_RL_INFRONTOF_ALL) == IPOT_RL_INFRONTOF_ALL)
				{
					//xu ly npc tang hinh
					if (Npc[uId].m_Hide.nTime <= 0 || uId == Player[CLIENT_PLAYER_INDEX].m_nIndex)
						Npc[uId].PaintOther();//ve ten npc mau vv
					else if (Npc[uId].m_Hide.nTime > 0 && Npc[uId].m_Kind == kind_player && uId != Player[CLIENT_PLAYER_INDEX].m_nIndex)
					{
						if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag && ((DWORD)g_Team[0].m_nCaptain == Npc[uId].m_dwID || g_Team[0].FindMemberID(Npc[uId].m_dwID) >= 0))
						{
							Npc[uId].PaintOther();//ve ten npc mau vv
						}
					}
					
					if (Npc[uId].m_Hide.nTime <= 0 || Player[CLIENT_PLAYER_INDEX].m_nIndex == uId)
					{//本人
						char *nPath=NULL;
						int nMpsX, nMpsY,nmMap; //Npc[uId].m_Kind==kind_player
						Npc[uId].GetMpsPos(&nMpsX, &nMpsY,&nmMap);

						if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx &&  Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_nPeopleIdx==uId)
						{//在怪物的位置显示
							
							if (Npc[uId].m_Kind == kind_player || Npc[uId].m_Kind == kind_normal)
								nPath="\\spr\\npcres\\targetdo.spr";
								//nPath="\\spr\\skill\\task\\randomtask.spr"; //感叹号
							else
								nPath="\\spr\\npcres\\targetxanh.spr";
							
								Npc[uId].SetClientSpr(nPath,nMpsX,nMpsY-nHeight,0,0);
						}
					}	//cham than npc
				}
				else if ((nParam & IPOT_RL_OBJECT) == IPOT_RL_OBJECT)
				{
					//if (Npc[uId].m_Hide.nTime >= 0 ||  Player[CLIENT_PLAYER_INDEX].m_nIndex == uId)
					//{ 
						 //Npc[uId].Paint();//ve ngoai hinh npc  //绘画 NPC 外观												 
					//}
					/*Npc[uId].Paint();
					if ((int)uId == Player[CLIENT_PLAYER_INDEX].GetTargetNpc())
					{
						Npc[uId].DrawBorder();
					}*/
					
					//ve nhan vat va npc
					if (Npc[uId].m_Hide.nTime <= 0 || uId == Player[CLIENT_PLAYER_INDEX].m_nIndex)
						Npc[uId].Paint(); 
					else if (Npc[uId].m_Hide.nTime > 0 && Npc[uId].m_Kind == kind_player && uId != Player[CLIENT_PLAYER_INDEX].m_nIndex)
					{
						if (Player[CLIENT_PLAYER_INDEX].m_cTeam.m_nFlag && ((DWORD)g_Team[0].m_nCaptain == Npc[uId].m_dwID || g_Team[0].FindMemberID(Npc[uId].m_dwID) >= 0))
						{
							Npc[uId].Paint();
						}
					}
				}			
		 }
	   }
		break;
	case CGOG_MISSLE:
		{
			if (uId > 0 && uId < MAX_MISSLE)
			{
				int nRefPX,nRefPY;
				SubWorld[0].NewMap2Mps(Missle[uId].m_nRegionId, Missle[uId].m_nCurrentMapX,Missle[uId].m_nCurrentMapY , Missle[uId].m_nXOffset, Missle[uId].m_nYOffset, &nRefPX, &nRefPY);
				SubWorld[0].GetLocalPositionByMps(nRefPX, nRefPY,0);

				if  (nRefPX>visibleSize.width||nRefPX<0 || nRefPY<0 || nRefPY>visibleSize.height) 
					break;

				if (nIsHideMis && Missle[uId].m_nLauncher!=Player[CLIENT_PLAYER_INDEX].m_nIndex)
					break;

				if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bIsHideMissle)
				{//绘画 玫瑰花 崩溃(已经修复)
					Missle[uId].Paint();  //绘制子弹图
				}
			}
		}
		break;
	case CGOG_OBJECT:
		{
			if (uId && uId<MAX_OBJECT)
		    {
				int x,y;
				SubWorld[0].NewMap2Mps(Object_[uId].m_nRegionIdx, Object_[uId].m_nMapX, Object_[uId].m_nMapY, Object_[uId].m_nOffX, Object_[uId].m_nOffY, &x, &y);
				SubWorld[0].GetLocalPositionByMps(x,y,0);
				if  (x>visibleSize.width||x<0 || y<0 ||y>visibleSize.height) 
				{
					if (g_GameWorld)
						g_GameWorld->ClearObjNode(1,uId);
					break;
				}

				Object_[uId].m_isDo = false;

				if ((nParam & IPOT_RL_INFRONTOF_ALL) == IPOT_RL_INFRONTOF_ALL) 
				{
					//CCLOG("DrawPrimitives_obj 7492 CoreDrawGameObj da chay qua uObjGenre: %d, uId: %d, x: %d, y: %d, Width: %d, Height: %d, nParam: %d, inParam: %d", uObjGenre, uId, x, y, Width, Height, nParam, inParam);
					
					Object_[uId].DrawInfo();	  //绘画名字
				}
				else {
					Object_[uId].Draw();
					//Object_[0].Draw();
				}
					
		     }
		}
		break;
	case CGOG_NPC_BLUR_DETAIL(0):
	{
		if (uId > 0 && uId < MAX_NPC/* && Npc[uId].m_Kind==kind_player*/)
			Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(0); // 绘画残影
	}
	break;
	case CGOG_NPC_BLUR_DETAIL(1):
	{
		if (uId > 0 && uId<MAX_NPC/* && Npc[uId].m_Kind == kind_player*/)
			Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(1); // 绘画残影
	}
	break;
	case CGOG_NPC_BLUR_DETAIL(2):
	{
		if (uId > 0 && uId<MAX_NPC/* && Npc[uId].m_Kind == kind_player*/)
			Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(2); // 绘画残影
	}
	break;
	case CGOG_NPC_BLUR_DETAIL(3):
	{
		if (uId > 0 && uId<MAX_NPC/* && Npc[uId].m_Kind == kind_player*/)
			Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(3); // 绘画残影
	}
	break;
	case CGOG_NPC_BLUR_DETAIL(4):
	{
		if (uId > 0 && uId<MAX_NPC /*&& Npc[uId].m_Kind == kind_player*/)
			Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(4); // 绘画残影
	}
	break;
	case CGOG_NPC_BLUR_DETAIL(5):
	{
		if (uId > 0 && uId<MAX_NPC/* && Npc[uId].m_Kind == kind_player*/)
			Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(5); // 绘画残影
	}
	break;
	case CGOG_NPC_BLUR_DETAIL(6):
	{
		if (uId > 0 && uId<MAX_NPC /*&& Npc[uId].m_Kind == kind_player*/)
			Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(6); // 绘画残影
	}
	break;
	//case CGOG_NPC_BLUR_DETAIL(7):
	//{
	//	if (uId > 0 && uId<MAX_NPC)
	//		Npc[uId].GetNpcRes()->m_cNpcBlur.Draw(7); // 绘画残影
	//}
	//break;
	default:
		break;
	}

	return true;
}
