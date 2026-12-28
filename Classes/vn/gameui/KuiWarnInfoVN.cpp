#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuiWarnInfoVN.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
#include <engine/dataChecksum.h>
#include <vn/gamecore/ConnectionStatus.h>

USING_NS_CC;


KuiWarnInfoVN * KuiWarnInfoVN::ccMessageBox_new(char * title,char *nWarnText,int nShowKind, int nType, int ver)
{
	KuiWarnInfoVN* popLayer = KuiWarnInfoVN::create();

	if  (popLayer)
	{
	 popLayer->__nShowKind  = nShowKind;
	 popLayer->__ver = ver;
	 popLayer->__nType = nType;
	 popLayer->delay = 5;
	 popLayer->addDialogData(title);
	//设置按钮
	 popLayer->setcoloseButton(NULL,NULL);
	 popLayer->isOpen = true;
	}
	return popLayer;
}

void KuiWarnInfoVN::addDialogData(char* title)
{
	//if  (!g_pCoreShell) return;

	if (title)
	{
		CCSize nSize = CCSizeMake(spriteBox->getContentSize().width, 36.0f);
		char nNewInformation[256];
		t_sprintf(nNewInformation, "%s", title);

		//#ifdef WIN32				
		pInformationLabel = Label::createWithTTF(nNewInformation, _language_FontPath, 14, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		pInformationLabel->setAnchorPoint(ccp(0, 0));
		pInformationLabel->setColor(Color3B::YELLOW);
		pInformationLabel->enableOutline(Color4B::BLACK, 1);
		pInformationLabel->setPosition(ccp(nSize.width / 2 /*- pInformationLabel->getContentSize().width / 2*/,
                                           spriteBox->getContentSize().height / 2 - pInformationLabel->getContentSize().height / 2));   //fix by tuanln
		ParentNode_Task->addChild(pInformationLabel, 1);
	}
	//断线重连提示
	if (__nShowKind == 2)
	{// 增加两个按钮

		//Start(); //开始 重连线程

		pnetCountLabel = Label::createWithTTF("", _language_FontPath, 14, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		pnetCountLabel->setAnchorPoint(ccp(0, 0));
		pnetCountLabel->setColor(Color3B::YELLOW);
		pnetCountLabel->enableOutline(Color4B::BLACK, 1);
		pnetCountLabel->setPosition(ccp(50, m_size.height - 50)); //fix by tuanln ket noi lan thu khi bi rot mang mac dinh 20
		ParentNode_Task->addChild(pnetCountLabel, 1);

		/*m_pUiLayer = Layer::create();
		ParentNode_Task->addChild(m_pUiLayer);*/
		//同意
		Button* button = Button::create();
		button->setTouchEnabled(true);
		button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		button->setTitleText(translate(strCoreInfo["G_TEXT_EXIT"].c_str()).c_str());
		button->setPosition(ccp(m_size.width / 2 , 40));
		button->setTagbyKey("outgame");
		button->addTouchEventListener(this, toucheventselector(KuiWarnInfoVN::touchEvent));
		//m_pUiLayer->addChild(button);
		ParentNode_Task->addChild(button);

		if (pInformationLabel)
			pInformationLabel->setPosition(Vec2(20, pInformationLabel->getPositionY() + 20));

		//开始重连
		sendAccInfoToRelink();
	}

	if (__nShowKind == 3)
	{// 经脉冲穴
		//__nType;//筋脉大类
		//__ver     ;//第几个筋脉点
		CCSize nTempSize = CCSizeMake(80, 60);

		Button* _button = Button::create();
		_button->setTouchEnabled(true);

		_button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		_button->setSize(nTempSize);
		_button->setTitleText(translate(strCoreInfo["G_TEXT_RETRY"].c_str()).c_str());
		_button->setPosition(ccp(m_size.width - _button->getContentSize().width / 2 - 30, spriteBox->getContentSize().height / 2));
		_button->setTagbyKey("jinmai");
		_button->addTouchEventListener(this, toucheventselector(KuiWarnInfoVN::touchEvent));
		//m_pUiLayer->addChild(_button);
		ParentNode_Task->addChild(_button);
	}
	if (__nShowKind == 4)
	{// Limit game
		pInformationLabel->setPositionX(m_size.width/2 - pInformationLabel->getContentSize().width / 2);	
		
		Button* _button = Button::create();
		_button->setTouchEnabled(true); 
		_button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		_button->setTitleText("Thoat Game");
		_button->setPosition(ccp(m_size.width / 2 , 40));
		_button->setTagbyKey("LimitGame");
		_button->addTouchEventListener(this, toucheventselector(KuiWarnInfoVN::touchEvent));
		ParentNode_Task->addChild(_button);
	}


}



void KuiWarnInfoVN::sendAccInfoToRelink()
{
	__count++;
	if (pnetCountLabel)
	{
		char zRetry[128];
		t_sprintf(zRetry,translate(strCoreInfo["WARM_INFO_RECONNECT"].c_str()).c_str(),__count,delay);
		pnetCountLabel->setString(zRetry);
		pnetCountLabel->setPositionX(m_size.width/2 - pnetCountLabel->getContentSize().width / 2);
		/*if (__count >= 10 && g_GameWorld)
		{//退出游戏
			nisgetinfo = false;
			buttonCallBackFunc(NULL);
			return;
		}*/
	}

	//kiem tra mang lan da co mang hay khong
	//bool connected = InternetStatus::hasInternetConnection();
	//if (!connected)
	//{
		//this->addChild(KuiWarnInfo::ccMessageBox_new("请选择正确的服务器登录！"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
	//	if (pInformationLabel)
	//		pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_NO_NETWORK"].c_str()).c_str());
	//	return;
	//}



	if (m_ClientChoices.nServerRegionIndex <= 0)
	{
		//this->addChild(KuiWarnInfo::ccMessageBox_new("请选择正确的服务器登录！"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		if (pInformationLabel)
		{
			pInformationLabel->setString("Vui long thoat ra va chon lai may chu dang nhap");
			pInformationLabel->setPositionX(m_size.width/2 - pInformationLabel->getContentSize().width / 2);	
			return;
		}
	}

	g_fp.reSet();

	char downUrlmask[64];
	ZeroMemory(downUrlmask, sizeof(downUrlmask));


	KIniFile accinfo;
	accinfo.Load(ACC_FILE_PATH, true);
	accinfo.GetString("info", "reginfoip", "", downUrlmask, sizeof(downUrlmask));


	dataChecksum nurlMask;
	char donwPath[64] = { 0 };
	ZeroMemory(donwPath, sizeof(donwPath));
	nurlMask.SimplyDecrypt(donwPath, downUrlmask);
	//t_sprintf(donwPath, "%s", downUrlmask);

	if (pInformationLabel)
	{
		pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_CONNECTING"].c_str()).c_str());
		pInformationLabel->setPositionX(m_size.width/2 - pInformationLabel->getContentSize().width / 2);	
	}
	
	if (nAcclient->FsGameServerConnectTo(donwPath, 56722 ))//56722 6666
	{//连接帐号服务器
	 //创建接收数据线程
		nAcclient->setBreakTheead(false);
		nAcclient->Startup();//启动接收数据线程
		m_bIsClientConnecting = true;
		m_bIsHasCheckedAutoPlay = false;

	}
	else
	{
		nAcclient->Cleanup();
		m_bIsClientConnecting = false;
		nAcclient->setBreakTheead(true);
		if (pInformationLabel)
		{
			pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_CONNECT_FAIL"].c_str()).c_str());
			pInformationLabel->setPositionX(m_size.width/2 - pInformationLabel->getContentSize().width / 2);	
			return;
		}
	}

	//m_nNumRole = 0;
	//memset(&m_RoleList, 0, sizeof(m_RoleList));

	BYTE Buff[sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE];
	RandMemSet(sizeof(Buff), (BYTE*)Buff);

	char pszAccount[32] = { 0 };
	accinfo.GetString("info", "acc", "accinfo", pszAccount, sizeof(pszAccount));

	char szPassword[KSG_PASSWORD_MAX_SIZE] = { 0 };
	accinfo.GetString("info", "pas", "pasinfo", szPassword, sizeof(szPassword));

	accinfo.Clear();

    (*(PROTOCOL_MSG_TYPE*)Buff) = c2s_login; //c2s_login_fhgyrinhkmvnsheypo;
	KLoginAccountInfo* pInfo = (KLoginAccountInfo*)&Buff[PROTOCOL_MSG_SIZE];
	pInfo->Size = sizeof(KLoginAccountInfo);
	pInfo->Param = LOGIN_A_LOGIN | LOGIN_R_REQUEST;
	strncpy(pInfo->Account, pszAccount, sizeof(pInfo->Account));
	pInfo->Account[sizeof(pInfo->Account) - 1] = '\0';

	KSG_StringToMD5String(pInfo->Password.szPassword, szPassword);
	pInfo->nSelSererIdx = m_ClientChoices.nServerRegionIndex;
	pInfo->nEnterMapIdx = m_ClientChoices.nMapidx;
	pInfo->ProtocolVersion = KPROTOCOL_VERSION;
	m_Status = LL_S_ACCOUNT_CONFIRMING;
	if (pInformationLabel)
	{
		pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_LOGIN"].c_str()).c_str());
		pInformationLabel->setPositionX(m_size.width/2 - pInformationLabel->getContentSize().width / 2);	
		if (!nAcclient->SendPackToServer(Buff, sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE))  //sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE
		{
			if (nAcclient)
			{
				nAcclient->Cleanup();
				nAcclient->setBreakTheead(true);
				m_bIsClientConnecting = false;
			}
			if (pInformationLabel)
			{
				pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_LOGIN_FAIL"].c_str()).c_str());
				pInformationLabel->setPositionX(m_size.width/2 - pInformationLabel->getContentSize().width / 2);	
			}
		}
	}

}


void KuiWarnInfoVN::EnterGame()
{
	if (m_bIsClientConnecting && nAcclient)
	{//帐号服务器如果是可以用的
		int m_CurSelIndex = 0;

		KIniFile accinfo;
		char roleName[NAME_LENGHT];
		if (accinfo.Load(ACC_FILE_PATH, true))
		{
			accinfo.GetInteger("info", "selno", 0, &m_CurSelIndex);
			accinfo.GetString("info", "role", "", roleName, sizeof(roleName));
			accinfo.Clear();
		}
		if (pInformationLabel)
			pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_ENTER_GAME"].c_str()).c_str());
		for (int i = 0; i < m_nNumRole; ++i)
		{
			if (g_StrCmp(m_RoleList[i].Name, roleName))
			{
				m_CurSelIndex = i;
				break;
			}
		}

		if (m_Status == LL_S_ROLE_LIST_READY && m_CurSelIndex >= 0 && m_CurSelIndex < m_nNumRole)
		{
			tagDBSelPlayer	NetCommand;
			NetCommand.cProtocol = c2s_dbplayerselect;
#ifdef WINX86 //模拟器
			t_sprintf(NetCommand.szRoleName, "%s", UTEXT(nCurRoleList[m_CurSelIndex].Name, 1).c_str());
			t_sprintf(m_ClientChoices.szProcessingRoleName, "%s", UTEXT(nCurRoleList[m_CurSelIndex].Name, 1).c_str());
#else 
			t_sprintf(NetCommand.szRoleName, "%s", m_RoleList[m_CurSelIndex].Name);
			t_sprintf(m_ClientChoices.szProcessingRoleName, "%s", m_RoleList[m_CurSelIndex].Name);
#endif
			nAcclient->SendPackToServer(&NetCommand, sizeof(tagDBSelPlayer));
			m_Status = LL_S_WAIT_TO_LOGIN_GAMESERVER;	 //链接服务器
			m_Result = LL_R_NOTHING;

			/*KIniFile accinfo;
			if (accinfo.Load(ACC_FILE_PATH, true))
			{
				accinfo.WriteInteger("info", "selno", m_CurSelIndex);
				accinfo.WriteString("info", "role", m_RoleList[m_CurSelIndex].Name);
				accinfo.Save(ACC_FILE_PATH);
				accinfo.Clear();
			}*/
		}
	}
}

