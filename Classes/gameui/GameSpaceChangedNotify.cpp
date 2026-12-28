#include "../gamecore/KCore.h"
#include "../gamecore/coreshell.h"
#include "../gamecore/GameDataDef.h"
#include "../gamecore/CoreObjGenreDef.h"
#include "../engine/KEngine.h"
#include "../gamecore/KTongProtocol.h"
#include "../engine/Text.h"

#include <vn/gameui/KuiTongInfoVN.h>
extern KuiTongInfoVN* g_TongInfo;
#include <vn/gamecore/KCoreVN.h>
#include <vn/gameui/KuiTongListVN.h>
extern KuiTongListVN* g_TongList;

extern iCoreShell*	g_pCoreShell;

enum WAIT_OTHER_WND_OPER_PARAM
{
	UIITEM_WAIT_GETNAME,
};

//--------------------------------------------------------------------------
//	功能：接受游戏世界数据改变通知的函数   ---收到服务器通知打开响应窗口
//--------------------------------------------------------------------------
void CoreDataChangedCallback(unsigned int uDataId, unsigned long uParam, long nParam, int inVal)
{
	if (!g_GameWorld || !nisgetinfo) return;
    CCLOG("CoreDataChangedCallback: uDataId-%d uParam-%d nParam-%d inVal-%d ", uDataId, uParam, nParam, inVal);
    //33 la nhan message tu server
	switch(uDataId)
	{
	case GDCNI_MISSION_RECORD:
		if (uParam)
		{
			KMissionRecord* pRecord = (KMissionRecord*)uParam;
			//KUiTaskNote::WakeUp(pRecord->sContent, pRecord->nContentLen, pRecord->uValue);
		}
        CCLOG("uParam: %d GDCNI_MISSION_RECORD: %d", uParam, GDCNI_MISSION_RECORD);
		break;
	case GDCNI_OPEN_DUANZHAO:
		{
			if (uParam>=0)
				g_GameWorld->OpenWindow_DuanZhao(uParam);
			else
				g_GameWorld->OpenWindow_DuanZhao(-1);
		}
        CCLOG("uParam: %d GDCNI_OPEN_DUANZHAO: %d", uParam, GDCNI_OPEN_DUANZHAO);
		break;
	case GDCNII_RANK_INFORMATION_ARRIVE:
		   g_GameWorld->NewRankArrive(uParam, (KRankMessage *)nParam);
        CCLOG("uParam: %d GDCNII_RANK_INFORMATION_ARRIVE: %d", uParam, GDCNII_RANK_INFORMATION_ARRIVE);
		break;
	case GDCNI_VIEW_RONGLIANEITEM:
		{
			g_GameWorld->OpenWenItemDialog();
            CCLOG("uParam: %d GDCNI_VIEW_RONGLIANEITEM: %d", uParam, GDCNI_VIEW_RONGLIANEITEM);
		}
		break;
	case GDCNI_VIEW_TREMBLEITEM: //打开合成镶嵌界面
		{
			g_GameWorld->OpenComItemDialog();
            CCLOG("uParam: %d GDCNI_VIEW_TREMBLEITEM: %d", uParam, GDCNI_VIEW_TREMBLEITEM);
		}
		break;
	case GDCNI_OPEN_TONG_CREATE_SHEET: //打开建帮UI
		g_GameWorld->OpenCreatTongSheet();
        CCLOG("uParam: %d GDCNI_OPEN_TONG_CREATE_SHEET: %d", uParam, GDCNI_OPEN_TONG_CREATE_SHEET);
		break;
	case GDCNI_TASK_TRACE:
	{
        CCLOG("uParam: %d, nParam: %d, inVal: %d GDCNI_TASK_TRACE: %d", uParam, GDCNI_TASK_TRACE);
	}
	break;
	case GDCNI_TASK_TRACE_TEXT:
	{
        CCLOG("uParam: %d, nParam: %d, inVal: %d GDCNI_TASK_TRACE_TEXT: %d", uParam, GDCNI_TASK_TRACE_TEXT);
		if (uParam)
		{
			if (nParam == 0)
				g_GameWorld->taskTraceMsgArrival((KNewsMessage*)uParam, nParam, inVal);
			else if (nParam == 1)
				g_GameWorld->taskTraceFindPathArrival((KTaskPathInfo*)uParam, nParam, inVal);
		}
	}
	break;
	case GDCNI_TASK_INFO:           //任务系统
		{
            CCLOG("uParam: %d, nParam: %d, inVal: %d GDCNI_TASK_INFO: %d", uParam, GDCNI_TASK_INFO);
			if (uParam)
			{ 
				if  (nParam==0)
					g_GameWorld->taskCilentMsgArrival((KNewsMessage*)uParam, nParam,inVal);
					//KUiTask::MessageArrival((KNewsMessage*)uParam, nParam);
				else if (nParam==1)
					g_GameWorld->taskCilentFindPathArrival((KTaskPathInfo*)uParam, nParam,inVal);
					//KUiTask::MsgFindPathArrival((KTaskPathInfo*)uParam, nParam);
			}      
		}
		break;
	case GDCNI_NEWS_MESSAGE:	 //飞滚动新闻消息
        //nhan message notification tu server
		if (uParam)
			g_GameWorld->OpenFlyNewsDialog_a((KNewsMessage*)uParam, (SYSTEMTIME*)nParam);
        CCLOG("uParam: %d GDCNI_NEWS_MESSAGE: %d", uParam, GDCNI_NEWS_MESSAGE);
		break;
	case GDCNI_SHUIJI_MESSAGE:	 //顶部飞滚信息显示
		if (uParam)
			g_GameWorld->OpenFlyNewsDialog_b((KNewsMessage*)uParam, (SYSTEMTIME*)nParam);
        CCLOG("uParam: %d GDCNI_SHUIJI_MESSAGE: %d", uParam, GDCNI_SHUIJI_MESSAGE);
		break;
	case GDCNI_VIEW_LIAN_LITEM:  //查看装备链接
		g_GameWorld->OpenItenLinkDialog((KUiLianItem*)uParam);
        CCLOG("uParam: %d GDCNI_VIEW_LIAN_LITEM: %d", uParam, GDCNI_VIEW_LIAN_LITEM);
		break;

	case GDCNI_GAME_QUIT:
		{
		    nisgetinfo = false;
			//g_GameWorld->_quitGame();
            CCLOG("uParam: %d GDCNI_GAME_QUIT: %d", uParam, GDCNI_GAME_QUIT);
		}
	case GDCNI_GAME_START:
		{
			//g_GameWorld->QueryAllChannel();
			//UIMessageBox2("提示:登录成功..!");
            CCLOG("uParam: %d GDCNI_GAME_START: %d", uParam, GDCNI_GAME_START);
		}
		break;
	case GDCNI_PLAYER_BASE_INFO:	//主角的一些不易变的数据  收到服务器发来的请求
	{
/*			UiNewStatus* pBar = UiNewStatus::GetIfVisible(); //如果状态栏打开的话
		if (pBar)
			pBar->UpdateBaseData(); //更新基本信息
*/
        CCLOG("uParam: %d GDCNI_PLAYER_BASE_INFO: %d", uParam, GDCNI_PLAYER_BASE_INFO);
		KUiPlayerBaseInfo	Info;
		memset(&Info, 0, sizeof(KUiPlayerBaseInfo));
		g_pCoreShell->GetGameData(GDI_PLAYER_BASE_INFO, (long)&Info, 0);

		/*if (Info.nCurFaction>= 0 ) //加入门派了
		{
			KUiMsgCentrePad::QueryAllChannel();//查询全部频道？
		}
		else if (Info.nCurTong!=0) //已经加入帮派
		{
			KUiMsgCentrePad::CloseSelfChannel(KUiMsgCentrePad::ch_Faction); //关闭门派频道
			KUiMsgCentrePad::QueryAllChannel(); //查询全部频道？
		}
		else
		{
			KUiMsgCentrePad::QueryAllChannel(); //查询全部频道？
			//KUiMsgCentrePad::CloseSelfChannel(KUiMsgCentrePad::ch_Tong); //关闭帮派频道
		} */
			// KUiMsgCentrePad::SetMissGroupIdx(Info.nMissionGroup);

		/*if ((Info.nCurFaction >= 0) || 
		(Info.nCurTong != 0) || 
		(Info.nMissionGroup >= 0)
		)*/
		g_GameWorld->QueryAllChannel();
				
		if (Info.nCurFaction < 0)
			//KUiMsgCentrePad::CloseSelfChannel(KUiMsgCentrePad::ch_Faction);
			
		if (Info.nCurTong == 0)
			//KUiMsgCentrePad::CloseSelfChannel(KUiMsgCentrePad::ch_Tong);
			
		if (Info.nMissionGroup < 0)
		{
			//KUiMsgCentrePad::CloseSelfChannel(KUiMsgCentrePad::ch_Msgr);
		}
			
		//if (Info.nRoomId < 0)
		//	KUiMsgCentrePad::CloseSelfChannel(KUiMsgCentrePad::ch_Cr);
	}
	break;
	case GDCNI_TRADE_OPER_DATA:		//交易状态变化
		//pTradeBar = KUiTrade::GetIfVisible();
		//if (pTradeBar)
        CCLOG("uParam: %d GDCNI_TRADE_OPER_DATA: %d", uParam, GDCNI_TRADE_OPER_DATA);
		g_GameWorld->UpdateTradeOperData();
		break;
	case GDCNI_TRADE_END:			//交易结束
		//pTradeBar = KUiTrade::GetIfVisible();
		//if (pTradeBar)
        CCLOG("uParam: %d GDCNI_TRADE_END: %d", uParam, GDCNI_TRADE_END);
		g_GameWorld->UpdateTradeEnd();
		break;
	case GDCNI_TRADE_DESIRE_ITEM:	//对方增减想交易的物品
		{
            //nguoi choi se thay dc vat pham bang cai nay
            //nguoi choi khac them vat pham va se tra ve tai day
            CCLOG("uParam: %d GDCNI_TRADE_DESIRE_ITEM: %d", uParam, GDCNI_TRADE_DESIRE_ITEM);
			g_GameWorld->OnTarChangedItem((KUiObjAtRegion*)uParam, nParam);
		}
		break;
	case GDCNI_TRADE_START:
		if (uParam)
		{
            CCLOG("uParam: %d GDCNI_TRADE_START: %d", uParam, GDCNI_TRADE_START);
			g_GameWorld->OpenPlayerTradeDialog((KUiPlayerItem*)uParam);
		}
		break;
	case GDCNI_GIVE:  //打开给予界面？
		{
            CCLOG("uParam: %d GDCNI_GIVE: %d", uParam, GDCNI_GIVE);
			PLAYER_GIVEUI* pObject = (PLAYER_GIVEUI*)uParam; //   
			if (pObject->m_szTitle==NULL)
				t_sprintf(pObject->m_szTitle,"%s",translate(strCoreInfo["G_GAMESPACE_CHANGED_GIVE_UI"].c_str()).c_str());
				//t_sprintf(pObject->m_szTitle,"%s","给予(怀旧剑侠)界面");

			g_GameWorld->openGive(pObject->m_szTitle,pObject->m_szName,nParam,pObject->m_Callback,pObject->m_Error);
		}
		break;	
	case GDCNI_CLOSE_BAITAN:
		{
            CCLOG("uParam: %d GDCNI_CLOSE_BAITAN: %d", uParam, GDCNI_CLOSE_BAITAN);
			if (nParam==0)
			    g_GameWorld->ClosePlayerShop();
		}
		break;
	case GDCNI_VIEW_PLAYERSELLITEM: 
		{//打开摆摊面板
            //Notify 235 uParam: 1870398164 GDCNI_VIEW_PLAYERITEM: 49
            //uParam = 1799355672
            CCLOG("Nhan Data tu server ve va show len");
            CCLOG("uParam: %d GDCNI_VIEW_SELLITEM: %d", uParam, GDCNI_VIEW_PLAYERSELLITEM);
            g_GameWorld->OpenPlayerShopDialog((KUiPlayerItem*)uParam);
		}
		break;	
	case GDCNI_VIEW_PLAYERUPDATEITEM:
		{//更新摆摊面板信息
            CCLOG("uParam: %d GDCNI_VIEW_PLAYERUPDATEITEM: %d", uParam, GDCNI_VIEW_PLAYERUPDATEITEM);
			if (nParam==0)
		      g_GameWorld->UpPlayerShopData();
		}
		break;
	case GDCNI_VIEW_PLAYERITEM:  //查看玩家装备
            CCLOG("Nhan Data tu server ve va show Trang bi");
            CCLOG("Notify 235 uParam: %d GDCNI_VIEW_PLAYERITEM: %d", uParam, GDCNI_VIEW_PLAYERITEM);
		    g_GameWorld->OpenViewStateDialog((KUiPlayerItem*)uParam);
		break;
	case GDCNI_TEAM_UI:
		{
            CCLOG("uParam: %d GDCNI_TEAM_UI: %d", uParam, GDCNI_TEAM_UI);
			if  (uParam)
				g_GameWorld->UpDataToTeamInfo((KUiPlayerTeam*)uParam);
			else
			    g_GameWorld->UpDataToTeamInfo();
		}
		break;
	case GDCNI_TEAM:
		{
            CCLOG("uParam: %d GDCNI_TEAM: %d", uParam, GDCNI_TEAM);
			//KuiTeamManage* pPad = KuiTeamManage::GetIfVisible();  //打开窗口的时候才更新
			g_GameWorld->UpdateDataTeam((KUiPlayerTeam*)uParam);   //更新队伍信息
			if (uParam)
				g_GameWorld->QueryAllChannel();
			//else
			//	KUiMsgCentrePad::CloseSelfChannel(KUiMsgCentrePad::ch_Team);*/
		}
		break;
	case GDCNI_OPEN_DATAU_BOX: //老头任务奖励 //add by tuanln
		{
            CCLOG("uParam: %d GDCNI_OPEN_DATAU_BOX: %d", uParam, GDCNI_OPEN_DATAU_BOX);
			if(uParam)
			{
				g_GameWorld->openlaotou(uParam);
			}
		}
		break;
	case GDCNI_OPEN_JINDUTIAO:
		{
            CCLOG("uParam: %d GDCNI_OPEN_JINDUTIAO: %d", uParam, GDCNI_OPEN_JINDUTIAO);
		    g_GameWorld->openProgressbar((KUiJinDuTiaoInfo*)uParam);	
		}
		break;
	case GDCNI_SKILL_CHANGE:			//新掌握了一个技能
		if (uParam)
		{//有可能有错误 调试
            CCLOG("uParam: %d GDCNI_SKILL_CHANGE: %d", uParam, GDCNI_SKILL_CHANGE);
			g_GameWorld->UpdateSkill((KUiSkillData*)uParam, nParam);
		}
		break;
	case GDCNI_NPC_TRADE:           //客户端打开NPC商店
		{
            CCLOG("uParam: %d GDCNI_NPC_TRADE: %d", uParam, GDCNI_NPC_TRADE);
			if (nParam)
				g_GameWorld->openNpcshop(uParam);
		}
		break;
	case GDCNI_OPEN_STRING_BOX: //打开字符串输入界面
		{//脚本打开 对话框
            CCLOG("uParam: %d GDCNI_OPEN_STRING_BOX: %d", uParam, GDCNI_OPEN_STRING_BOX);
			PLAYER_STRINGUI* pStr = (PLAYER_STRINGUI*)uParam;
			if (nParam<=5)
				nParam=512;
			g_GameWorld->openstringBox(pStr->m_szTitle,1,nParam,pStr->m_SCallback,pStr->m_SError,pStr->m_nNum);
			//KUiGetStringInUI::OpenWindow(pStr->m_szTitle,"",UIITEM_WAIT_GETNAME,1,nParam,pStr->m_SCallback,pStr->m_SError,pStr->m_nNum); //打开字符窜输入界面
		}
		break;
	case GDCNI_OPEN_STORE_BOX://打开储物箱
        CCLOG("uParam: %d GDCNI_OPEN_STORE_BOX: %d", uParam, GDCNI_OPEN_STORE_BOX);
		g_GameWorld->openStorebox();
		break;
	case GDCNI_SYSTEM_MESSAGE: 
		{//发送系统公告消息！
            CCLOG("uParam: %d GDCNI_SYSTEM_MESSAGE: %d", uParam, GDCNI_SYSTEM_MESSAGE);
			if (uParam)
            {
                //kinh nghiem la nParam = 0 them dang moi ko can add vao kenh chat
                if(nParam == 1)
                {
                    //danh chet quai nhan kinh nghiem tren man hinh
                    CCLOG("uParam.szMessage 309: %s", uParam);
                    g_GameWorld->addExpLabel((KSystemMessage*)uParam);
                }
//                else if(nParam == 3)
//                {
//                    //SMCT_UI_PLAYER_SELL_ITEM
//                    //xin phep giao dich o day
//                    CCLOG("uParam.szMessage 316: %s-nParam: %d", uParam, nParam);
//                    g_GameWorld->AMessageArrival((KSystemMessage*)uParam, (void*)nParam);
//                }
                else // = 0
                {
                    
                    CCLOG("uParam.szMessage 316: %s-nParam: %d", uParam, nParam);
                    //SMCT_UI_PLAYER_SELL_ITEM
                    g_GameWorld->AMessageArrival((KSystemMessage*)uParam, (void*)nParam);
                }
            }
		}
		break;
	case GDCNI_SPEAK_WORDS:			//npc说话内容  talk
		//uParam = (KUiInformationParam*) pWordDataList 指向KUiInformationParam数组
		//nParam = pWordDataList包含KUiInformationParam元素的数目
        CCLOG("uParam: %d GDCNI_SPEAK_WORDS: %d", uParam, GDCNI_SPEAK_WORDS);
		if (uParam && nParam)
			g_GameWorld->CreatTalkDialog((KUiInformationParam*)uParam, nParam);
			//g_UiInformation2.SpeakWords((KUiInformationParam*)uParam, nParam);
		break;
	case GDCNI_QUESTION_CHOOSE:
		{
            CCLOG("uParam: %d GDCNI_QUESTION_CHOOSE: %d", uParam, GDCNI_QUESTION_CHOOSE);
			if (nParam)
				g_GameWorld->CreatNpcDialog((KUiQuestionAndAnswer*)uParam, (KUiNpcSpr*)nParam,inVal);//是否定时关闭
			else
				g_GameWorld->CreatNpcDialog((KUiQuestionAndAnswer*)uParam);//是否定时关闭
		}
		break; 
	case GDCNI_OBJECT_CHANGED:
		{//增加删除物品
            CCLOG("uParam: %d GDCNI_OBJECT_CHANGED: %d", uParam, GDCNI_OBJECT_CHANGED);
			if (!g_GameWorld) break;
			if (uParam)
			{
				KUiObjAtContRegion* pObject = (KUiObjAtContRegion*)uParam;
                //CCLOG("uParam: %d pObject->eContainer: %d", uParam, pObject->eContainer);
				switch(pObject->eContainer)
				{
				case UOC_EQUIPTMENT: //装备着的
                    {
                        CCLOG("uParam: %d UOC_EQUIPTMENT: %d", uParam, UOC_EQUIPTMENT);
                    }
					break;
				case UOC_ITEM_TAKE_WITH://包袱
					{
                        CCLOG("uParam: %d UOC_ITEM_TAKE_WITH: %d", uParam, UOC_ITEM_TAKE_WITH);
						//if (g_GameWorld->GetuiItemIfVisible())//打开的 就更新
						g_GameWorld->UpdateItem((KUiObjAtRegion*)uParam, nParam);
					}
					break;
				case UOC_ITEM_EX:
					{
                        CCLOG("uParam: %d UOC_ITEM_EX: %d", uParam, UOC_ITEM_EX);
						//字母袋
						//if (g_GameWorld->GetuiItemExIfVisible())//打开的 就更新
							g_GameWorld->UpdateItemEx((KUiObjAtRegion*)uParam, nParam);
					}
					break;
				case UOC_EX_BOX1:           //扩展箱1
					{
                        CCLOG("uParam: %d UOC_EX_BOX1: %d", uParam, UOC_EX_BOX1);
                      // if (g_GameWorld->GetuistoreIfVisible())//打开的 就更新
						   g_GameWorld->UpdateExBox((KUiObjAtRegion*)uParam, nParam,UOC_EX_BOX1);
					} 
					break;
				case UOC_EX_BOX2:
					{
                        CCLOG("uParam: %d UOC_EX_BOX2: %d", uParam, UOC_EX_BOX2);
						//if (g_GameWorld->GetuistoreIfVisible())//打开的 就更新
							g_GameWorld->UpdateExBox((KUiObjAtRegion*)uParam, nParam,UOC_EX_BOX2);
					}
					break;
				case UOC_EX_BOX3:
					{
                        CCLOG("uParam: %d UOC_EX_BOX3: %d", uParam, UOC_EX_BOX3);
						//if (g_GameWorld->GetuistoreIfVisible())//打开的 就更新
							g_GameWorld->UpdateExBox((KUiObjAtRegion*)uParam, nParam,UOC_EX_BOX3);
					}
					break;
				case UOC_STORE_BOX:
					{//储物箱
                        CCLOG("uParam: %d UOC_STORE_BOX: %d", uParam, UOC_STORE_BOX);
						//if (g_GameWorld->GetuistoreIfVisible())//打开的 就更新
							g_GameWorld->UpdateStoreBox((KUiObjAtRegion*)uParam, nParam);
					}
					break;
				case UOC_IMMEDIA_ITEM:
					{
                        CCLOG("uParam: %d UOC_IMMEDIA_ITEM: %d", uParam, UOC_IMMEDIA_ITEM);
						if (g_GameWorld)
						{
							if (nParam) //增加
								g_GameWorld->UpdateImmediaItem(pObject->Region.h,pObject->Obj.uGenre,pObject->Obj.uId);
							else//删除
								g_GameWorld->UpdateImmediaItem(pObject->Region.h,CGOG_NOTHING,0);
						}
					}
					break;
				case UOC_ITEM_GIVE:
					{
                        CCLOG("uParam: %d UOC_ITEM_GIVE: %d", uParam, UOC_ITEM_GIVE);
						g_GameWorld->UpdateGiveItem((KUiObjAtRegion*)uParam, nParam);
					}
					break;
				case UOC_ITEM_DAZAO:
                {
                    CCLOG("uParam: %d UOC_ITEM_DAZAO: %d", uParam, UOC_ITEM_DAZAO);
                }
			    case UOC_ITEM_CAILIAO: //材料栏更新物品
			    {//一般打造
                    CCLOG("uParam: %d UOC_ITEM_CAILIAO: %d", uParam, UOC_ITEM_CAILIAO);
					  g_GameWorld->UpdateComItem((KUiObjAtRegion*)uParam,nParam,pObject->eContainer);
			    }
				break;
				case UOC_TO_BE_TRADE:
					{//自己的增加图标
                        CCLOG("uParam: %d UOC_TO_BE_TRADE: %d", uParam, UOC_TO_BE_TRADE);
						//ccMessageBox_new("开始增加物品","TEST");
						g_GameWorld->OnSelfChangedItem(pObject, nParam);
					}
				default:
					break;
				}

				/*if (pObject->eContainer == UOC_ITEM_TAKE_WITH)
				{
					pTradeBar = KUiTrade::GetIfVisible();
					if (pTradeBar)
					{//交易栏
						pTradeBar->OnChangedTakewithItem((KUiObjAtRegion*)uParam, nParam);
					}
					else
					{//包袱
						//KUiItem* pItemsBar = KUiItem::GetIfVisible();
						if (g_GameWorld->GetuiItemIfVisible())//包袱是打开的 就更新
							g_GameWorld->UpdateItem((KUiObjAtRegion*)uParam, nParam);
					}
				}
				if (pObject->eContainer == UOC_ITEM_EX)
				{//字母袋
						if (g_GameWorld->GetuiItemExIfVisible())//包袱是打开的 就更新
							g_GameWorld->UpdateItemEx((KUiObjAtRegion*)uParam, nParam);
				}  
				if (pObject->eContainer == UOC_STORE_BOX)
				{
					if (g_GameWorld->GetuistoreIfVisible())//包袱是打开的 就更新
						g_GameWorld->UpdateStoreBox((KUiObjAtRegion*)uParam, nParam);
				}*/
			}
		}
		break;
		case GDCNI_TONG_INFO:
		{
            CCLOG("uParam: %d GDCNI_TONG_INFO: %d", uParam, GDCNI_TONG_INFO);
			//KUiPlayerRelationWithOther* sUi = (KUiPlayerRelationWithOther*)uParam;
			KClientTongInfo* sInfo = (KClientTongInfo*)nParam;

			if (g_TongInfo) g_TongInfo->UpdateInfo(sInfo);
		}
		break;
		case GDCNI_TONG_MEMBER_LIST:
		{
            CCLOG("uParam: %d GDCNI_TONG_MEMBER_LIST: %d", uParam, GDCNI_TONG_MEMBER_LIST);
			KUiGameObjectWithName* sObj = (KUiGameObjectWithName*)uParam;
			KTongMemberItem* sItem = (KTongMemberItem*)nParam;

			if (g_TongInfo) g_TongInfo->UpdateMemberList(sObj->nParam, sObj->uParam, sItem, sObj->nData);
		}
		break;
		case GDCNI_TONG_MEMBER_SEARCH:
		{
            CCLOG("uParam: %d GDCNI_TONG_MEMBER_SEARCH: %d", uParam, GDCNI_TONG_MEMBER_SEARCH);
			KUiGameObjectWithName* sObj = (KUiGameObjectWithName*)uParam;
			KTongMemberItem* sItem = (KTongMemberItem*)nParam;

			if (g_TongInfo) g_TongInfo->UpdateMemberList(sObj->nParam, sObj->uParam, sItem, enumTONG_FIGURE_MEMBER, sObj->nData);
		}
		break;
		case GDCNI_TONG_LIST:
		{
            CCLOG("uParam: %d GDCNI_TONG_LIST: %d", uParam, GDCNI_TONG_LIST);
			KUiGameObjectWithName* sObj = (KUiGameObjectWithName*)uParam;
			KTongMemberItem* sItem = (KTongMemberItem*)nParam;

			if (g_TongList) g_TongList->UpdateMemberList(sObj->nParam, sObj->uParam, sItem);
		}
		break;
		case GDCNI_TONG_ANNOUNCE:
		{
            CCLOG("uParam: %d GDCNI_TONG_ANNOUNCE: %d", uParam, GDCNI_TONG_ANNOUNCE);
			KTongAnnounceParam* sAnnounce = (KTongAnnounceParam*)uParam;
			if (g_TongInfo) g_TongInfo->UpdateTongAnnounce(sAnnounce->m_szAnnounce);
		}
		break;
		case GDCNI_TONG_MEMBER_POWER:
		{
            CCLOG("uParam: %d GDCNI_TONG_MEMBER_POWER: %d", uParam, GDCNI_TONG_MEMBER_POWER);
			KTongPowerParam* sPower = (KTongPowerParam*)uParam;
			if (g_TongInfo) g_TongInfo->UpdateMemberPower(sPower->m_szPower);
		}
		break;
		case GDCNI_TONG_SYNC_POWER:
		{
            CCLOG("uParam: %d GDCNI_TONG_SYNC_POWER: %d", uParam, GDCNI_TONG_SYNC_POWER);
			KTongPowerParam* sPower = (KTongPowerParam*)uParam;
			if (g_TongInfo) g_TongInfo->UpdatePlayerPower(sPower->m_szPower);

		}
		break;
		case GDCNI_TONG_ACTION_RESULT:
		{
			if (!nParam)
				return;
            CCLOG("uParam: %d GDCNI_TONG_ACTION_RESULT: %d", uParam, GDCNI_TONG_ACTION_RESULT);
			if (g_TongInfo) g_TongInfo->RefeshTongInfo();
		}
		break;
	default:
		break;
	}
}
