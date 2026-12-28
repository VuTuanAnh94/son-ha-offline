#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiWarnInfo.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
//#include "../engine/KPalette.h"
#include "../engine/KCodec.h"
#include "../engine/KCodecLzo.h"
#include "../engine/KFile.h"
#include "../engine/KFilePath.h"
#include "../engine/KList.h"
#include "../engine/KMemBase.h"
#include "../engine/KMemClass.h"
#include "../engine/KMemStack.h"
#include "../engine/KNode.h"
#include "../engine/KPakFile.h"
#include "../engine/KStrBase.h"
#include "../engine/KPakList.h"
#include "../engine/XPackFile.h"
#include "../gamecore/KSkillManager.h"
#include "../gamecore/KItem.h"
#include "../gameui/KuiOptions.h"
#include "../engine/dataChecksum.h"
#include "../gamescene/AutoPathFinder.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
KuiWarnInfo::KuiWarnInfo()
{
	isOpen = false;
	__isCanMove=true;
	m_bScrolling=false;
	ParentNode_Task   = NULL;
	spriteBox         = NULL;
	__nShowKind       = 0;
    __ver = 0;
	__nType = 0;
	m_callbackListener = NULL;
	m_callfun          = NULL;
	isStart = false;
	pInformationLabel = NULL;
	pnetCountLabel = NULL;
	m_Status = LL_S_IDLE,					//空闲
	m_Result = LL_R_NOTHING;
	__count = 0;
}

KuiWarnInfo::~KuiWarnInfo()
{
	isOpen = false;
	if  (isStart)
		Terminate(1);
}


KuiWarnInfo * KuiWarnInfo::ccMessageBox_new(char * title,char *nWarnText,int nShowKind, int nType, int ver)
{
	KuiWarnInfo * popLayer = KuiWarnInfo::create();

	if  (popLayer)
	{
	 popLayer->__nShowKind  = nShowKind;
	 popLayer->__ver = ver;
	 popLayer->__nType = nType;

	 popLayer->addDialogData(title);
	//设置按钮
	 popLayer->setcoloseButton(NULL,NULL);
	 popLayer->isOpen = true;
	}
	return popLayer;
}


//创建确定弹出框
KuiWarnInfo * KuiWarnInfo::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun,int nShowKind)
{
	KuiWarnInfo * popLayer = KuiWarnInfo::create();
	if  (popLayer)
	{
	  popLayer->__nShowKind  = nShowKind;
	  popLayer->addDialogData(title);
	  //设置按钮
	  popLayer->setcoloseButton(callbackListener,callfun);
	  popLayer->isOpen = true;
	}
	return popLayer;
}

//初始化
bool KuiWarnInfo::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName,"\\spr\\Ui3\\系统\\系统2.spr");
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\NPC对话条\\对话条2.spr");
	t_sprintf(nSprName,"%s","\\update10\\spr\\Ui3\\UiTalkDialog\\main_talk.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur)
	   spriteBox = CCSprite::createWithTexture(bgCur);
	else
	   spriteBox = CCSprite::create("show.png");

	spriteBox->setPosition(ccp(winSize.width/2,winSize.height/2));
	this->addChild(spriteBox);
	ParentNode_Task = spriteBox;
	//获得背景图片的大小
	m_size   = spriteBox->getContentSize();
	m_origin_bak=m_origin = spriteBox->getPosition();
	
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiWarnInfo::addDialogData(char *title)
{
	//if  (!g_pCoreShell) return;
	
	if  (title)
	{  
		CCSize nSize =CCSizeMake(spriteBox->getContentSize().width,36.0f);
		char nNewInformation[256];
		t_sprintf(nNewInformation, "%s", title);
		
//#ifdef WIN32				
		pInformationLabel = Label::createWithTTF(nNewInformation, _language_FontPath, 16, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		pInformationLabel->setAnchorPoint(ccp(0,0));
		pInformationLabel->setColor(Color3B::YELLOW);
		pInformationLabel->enableOutline(Color4B::BLACK, 1);
        pInformationLabel->setPosition(ccp(nSize.width / 2 - pInformationLabel->getContentSize().width / 2,
                                           spriteBox->getContentSize().height / 2 - pInformationLabel->getContentSize().height / 2));
		ParentNode_Task->addChild(pInformationLabel,1);
	}
	//断线重连提示
	if (__nShowKind==2)
	{// 增加两个按钮

		//Start(); //开始 重连线程

		pnetCountLabel = Label::createWithTTF("0", _language_FontPath, 16, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		pnetCountLabel->setAnchorPoint(ccp(0, 0));
		pnetCountLabel->setColor(Color3B::YELLOW);
		pnetCountLabel->enableOutline(Color4B::BLACK, 1);
		pnetCountLabel->setPosition(ccp(m_size.width/2, m_size.height/2));
		ParentNode_Task->addChild(pnetCountLabel, 1);

		/*m_pUiLayer = Layer::create();
		ParentNode_Task->addChild(m_pUiLayer);*/
		//同意
		Button* button = Button::create();
		button->setTouchEnabled(true);
		button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		button->setTitleText(translate(strCoreInfo["G_TEXT_EXIT"].c_str()).c_str());
		button->setPosition(ccp(m_size.width/2-70,m_size.height/2 -100));
		button->setTagbyKey("outgame");
		button->addTouchEventListener(this,toucheventselector(KuiWarnInfo::touchEvent));
		//m_pUiLayer->addChild(button);
		ParentNode_Task->addChild(button);
		//取消
		Button* _button = Button::create();
		_button->setTouchEnabled(true);
		_button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		_button->setTitleText(translate(strCoreInfo["G_TEXT_RETRY"].c_str()).c_str());
		_button->setPosition(ccp(m_size.width/2+70,m_size.height/2 - 100));
		_button->setTagbyKey("relink");
		_button->addTouchEventListener(this,toucheventselector(KuiWarnInfo::touchEvent));
		_button->setEnabled(false);
		ParentNode_Task->addChild(_button);
		if (pInformationLabel)
			pInformationLabel->setPosition(Vec2(m_size.width / 2 - pInformationLabel->getContentSize().width / 2, pInformationLabel->getPositionY() + 20));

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
		_button->setTitleText(translate(strCoreInfo["G_TEXT_MERIDIAN"].c_str()).c_str());
		_button->setPosition(ccp(m_size.width-_button->getContentSize().width/2-30, spriteBox->getContentSize().height / 2));
		_button->setTagbyKey("jinmai");
		_button->addTouchEventListener(this, toucheventselector(KuiWarnInfo::touchEvent));
		//m_pUiLayer->addChild(_button);
		ParentNode_Task->addChild(_button);
	}

}

void KuiWarnInfo::touchEvent(CCObject *pSender, TouchEventType type)
{
	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::YELLOW);
				if (nTbtn->GetTagbyKey()=="outgame")
				{//退出游戏
					if (g_GameWorld)
					{
						//g_GameWorld->_quitGame();
						nisgetinfo = false;
						buttonCallBackFunc(NULL);
					}
				}

				if (nTbtn->GetTagbyKey()=="relink")
				{//立即重连
					  // nisgetinfo = false;

					   if (!m_bIsClientConnecting)  //如果还没有链接 就启动链接
						  sendAccInfoToRelink();

					   nTbtn->setEnabled(false);
					  // nTbtn->e
					 //  buttonCallBackFunc(NULL);
				}
				if (nTbtn->GetTagbyKey() == "jinmai")
				{//筋脉冲穴
					g_pCoreShell->OperationRequest(GOI_JINMAI_ECX, (unsigned long)__nType, __ver);
					buttonCallBackFunc(NULL);
				}
				if (nTbtn->GetTagbyKey() == "LimitGame")
				{//筋脉冲穴
					CCDirector::sharedDirector()->end(); // Thoát ?ng d?ng
					#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
						exit(0); // iOS c?n g?i thêm exit(0) ?? ??m b?o thoát h?n
					#endif
				}
				
			}
		}
		break;
	case TOUCH_EVENT_MOVED://Touch Move
		break;
	case TOUCH_EVENT_ENDED://Touch Up
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::WHITE);					
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiWarnInfo::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	//if (__nShowKind==0)
	//   schedule(schedule_selector(KuiWarnInfo::onUpdate),2.0f);
	//else
	//{
	//      this->setTouchEnabled(true); 
	//   	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	//}

	switch(__nShowKind)
	{
	case 0:
		{
			 schedule(schedule_selector(KuiWarnInfo::onUpdate),2.0f);
		}
		break;
	default:
		{
			 this->setTouchEnabled(true); 
			 this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
		}
		break;
	}
}

void KuiWarnInfo::onUpdate(float dt)
{
	switch(__nShowKind)
	{
	case 0:
		{
			if (g_GameWorld)
			{
				//g_GameWorld->_quitGame();
				nisgetinfo = false;
				buttonCallBackFunc(NULL);
			}
		}
		break;
	default:
		break;
	}
}

//执行上层对象的回调函数，关闭弹出框
void KuiWarnInfo::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void KuiWarnInfo::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}

CCRect KuiWarnInfo::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void KuiWarnInfo::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_Task->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Task->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void KuiWarnInfo::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	CCPoint point   = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_Task->setPosition(ccpAdd(ParentNode_Task->getPosition(),diff));
	m_origin      = ParentNode_Task->getPosition();
	m_lastPoint = point;
}
//触摸函数ccTouchBegan，返回true
bool KuiWarnInfo::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Task->getContentSize().width*/, m_size.height/* ParentNode_Task->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	if  (__nShowKind==1 || __nShowKind==3)
		buttonCallBackFunc(NULL);

	if (__nShowKind == 2)
	    return true;

	return false;
}

//从新链接线程
bool KuiWarnInfo::Run()
{
	if (__nShowKind == 2)
	{//处于重连状态

	}
	while (true)
	{

#ifndef WIN32
		sleep(0.5);
#else
		Sleep(500);
#endif
	}
}




void KuiWarnInfo::ProcessAccountLoginResponse(KLoginStructHead* pResponse)
{
	if (((pResponse->Param & LOGIN_ACTION_FILTER) == LOGIN_A_LOGIN) &&	
		pResponse->Size >= sizeof(KLoginAccountInfo))	
	{
		    KLoginAccountInfo* pInfo = (KLoginAccountInfo*)pResponse;
			if (pInfo->ProtocolVersion != KPROTOCOL_VERSION)
			{
				if (pInformationLabel)
					pInformationLabel->setString(translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());

				m_Result = LL_R_INVALID_PROTOCOLVERSION;
				return;
			}
			//----------------------------------
			int nResult = ((pResponse->Param) & ~LOGIN_ACTION_FILTER);
			if (nResult == LOGIN_R_SUCCESS)
			{
				m_Status = LL_S_WAIT_ROLE_LIST;
				m_LeftTime = pInfo->nLeftTime;
				m_VipType = pInfo->nVipType;
				m_ExtPiont = pInfo->nExtPiont;
				if (pInformationLabel)
					pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_GET_ROLE"].c_str()).c_str());
			}
			else
			{
				LOGIN_LOGIC_RESULT_INFO eResult = LL_R_NOTHING;
				switch (nResult)
				{
				case LOGIN_R_ACCOUNT_OR_PASSWORD_ERROR:
					if (pInformationLabel)
						pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_INVALID_ACCOUNT"].c_str()).c_str());
					break;
				case LOGIN_R_ACCOUNT_EXIST: 
					if (pInformationLabel)
						pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_NO_ACCOUNT"].c_str()).c_str());
					break;
				case LOGIN_R_FREEZE:
					if (pInformationLabel)
						pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_FREEZE"].c_str()).c_str());
					break;
				case LOGIN_R_INVALID_PROTOCOLVERSION:
					if (pInformationLabel)
						pInformationLabel->setString(translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
					break;

				case LOGIN_R_FAILED:
					if (pInformationLabel)
						pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_FAIL"].c_str()).c_str());
					break;
				case LOGIN_R_TIMEOUT: 
					if (pInformationLabel)
						pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_TIMEOUT"].c_str()).c_str());
					break;
				default:
					//this->addChild(KuiWarnInfo::ccMessageBox_new("其他问题", "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
					if (pInformationLabel)
						pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_SERVER_BUSY"].c_str()).c_str());
					break;
				}
				m_Status = LL_S_WAIT_INPUT_ACCOUNT;

				if (m_Status == LL_S_WAIT_INPUT_ACCOUNT)
				{
					if (nAcclient)
					{
						//m_bIsPlayerInGame = false;
						m_bIsClientConnecting = false;
						nAcclient->setBreakTheead(true);
						nAcclient->setBufferEmpty();
						nAcclient->Cleanup();

					}
				}

				m_Result = eResult;
			}
	}
}


//返回角色的数据
void KuiWarnInfo::ProcessRoleListResponse(TProcessData* pResponse)
{
	if (pResponse->nProtoId == s2c_roleserver_getrolelist_result)
	{
		m_nNumRole = pResponse->pDataBuffer[0];
		if (m_nNumRole > MAX_PLAYER_PER_ACCOUNT)
			m_nNumRole = MAX_PLAYER_PER_ACCOUNT;
		else if (m_nNumRole < 0)
			m_nNumRole = 0;

		RoleBaseInfo* pList = (RoleBaseInfo*)&pResponse->pDataBuffer[1];
		for (int i = 0; i < m_nNumRole; ++i)
		{
			if (pList->szName[0])
			{//strcpy
				t_sprintf(m_RoleList[i].Name, "%s", pList->szName);
				m_RoleList[i].Attribute = pList->Series;
				m_RoleList[i].Gender = pList->Sex;
				m_RoleList[i].nLevel = pList->Level;
				pList++;

			}
			else
			{
				m_nNumRole = i;
				break;
			}
		}
		m_Status = LL_S_ROLE_LIST_READY;

		if (pInformationLabel)
			//pInformationLabel->setString(G2U("获取角色数据完毕....").c_str());
			pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_GET_ROLE"].c_str()).c_str());
	}
}

void KuiWarnInfo::coloseAccServer()
{
	if (nAcclient)
	{
		//m_bIsPlayerInGame = false;
		m_bIsClientConnecting = false;
		nAcclient->setBreakTheead(true);
		nAcclient->setBufferEmpty();
		nAcclient->Cleanup();
	}
}

//--------------------------------------------------------------------------
//	功能：准备登陆游戏服务器的响应---无限线程接包-有问题 空包
//	状态切换：LL_S_WAIT_TO_LOGIN_GAMESERVER -> LL_S_ENTERING_GAME
//--------------------------------------------------------------------------
void KuiWarnInfo::ProcessToLoginGameServResponse(tagNotifyPlayerLogin* pResponse)
{
	//ccMessageBox_new("收包成功","提示");
	if (pResponse->cProtocol == s2c_notifypl_ayerlogin_hfkqotivbhd)  ///bishop 传过来的协议头
	{
		char pzAc[32] = { 0 };
		for (int k = 0; k < 32; k++)
		{
			pzAc[k] = ~m_ClientChoices.Account[k];
		}

		if (!pResponse->bPermit && pResponse->nIPAddr == 0 && pResponse->nPort == 3)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号
			coloseAccServer();
			if (pInformationLabel)
			{
				//pInformationLabel->setString(G2U("当前服务器处理预建立角色状态,不能登陆,或者请选择其他线路登陆").c_str());
				pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_SERVER_BUSY"].c_str()).c_str());
				pInformationLabel->setPositionX(m_size.width / 2 - pInformationLabel->getContentSize().width / 2);
			}
				
			return;
		}

		if (!pResponse->bPermit && pResponse->nIPAddr == 0 && pResponse->nPort == 1)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号
			coloseAccServer();
			if (pInformationLabel)
			{
				//pInformationLabel->setString(G2U("角色已经登陆,登陆失败!").c_str());
				pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_ACCOUNT_LOGGED"].c_str()).c_str());
				pInformationLabel->setPositionX(m_size.width / 2 - pInformationLabel->getContentSize().width / 2);
			}
				
			return;
		}

		if (!pResponse->bPermit && pResponse->nIPAddr == 0 && pResponse->nPort == 2)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号
			coloseAccServer();
			if (pInformationLabel)
			{
				//pInformationLabel->setString(G2U("服务器关闭中,请稍候登录,或者请选择其他线路登陆!").c_str());
				pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_SERVER_OFF"].c_str()).c_str());
				pInformationLabel->setPositionX(m_size.width / 2 - pInformationLabel->getContentSize().width / 2);
			}
				
			return;
		}

		if (!pResponse->bPermit)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号
			coloseAccServer();
			if (pInformationLabel)
			{
				//pInformationLabel->setString(G2U("正在尝试打开账号,或者请选择其他线路登陆..!").c_str());
				pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_ACCOUNT_LOCKED"].c_str()).c_str());
				pInformationLabel->setPositionX(m_size.width / 2 - pInformationLabel->getContentSize().width / 2);
			}
				
			return;
		}

		/*if (strcmp((const char*)pResponse->szRoleName, m_ClientChoices.szProcessingRoleName) == 0
			&& strcmp((const char*)pResponse->szAccountName, pzAc) == 0)*/
		if (g_StrCmp((const char*)pResponse->szRoleName, m_ClientChoices.szProcessingRoleName) &&
			g_StrCmp((const char*)pResponse->szAccountName, pzAc))
		{
			if (NULL == g_pClient)
			{
				const size_t bufferSize = 1024;   //Scoket决定发包的大小 分配的内存(m_bufferSize > 0) ? m_bufferSize : (1024*64);
				const size_t bufferSize_Cache = 1024 * 512; //分配的内存 读包 接包的缓存大小
				const size_t maxFreeBuffers = 1024;        //Scoket保留的数量
				const size_t maxFreeBuffers_Cache = 2;        //读包 接包的缓存 保留的数量
				g_pClient = new CGameClient(maxFreeBuffers, maxFreeBuffers_Cache, bufferSize_Cache, bufferSize, 1); //2,2   8
			}
			if (g_pClient)
			{
				const unsigned char* pIpAddress = (const unsigned char*)&pResponse->nIPAddr;
				char Address[128] = { 0 }; //IP地址
				t_sprintf(Address, "%d.%d.%d.%d", pIpAddress[0], pIpAddress[1], pIpAddress[2], pIpAddress[3]);
				if (g_pClient->FsGameServerConnectTo(Address, pResponse->nPort))
				{
					g_pClient->setBreakTheead(false);
					g_pClient->Startup();                      //
					m_bIsGameSevConnecting = true;	             //服务器已经链接
					g_pClient->setSocketStates(true);            //设置已经连接
					tagLogicLogin ll;
					ll.cProtocol = c2s__loginfs_kfjghtueodnchsf; //通知GS服务器开始登陆	  赋值我网络号号给角色	
					GUID* pGuid = &pResponse->guid;//服务器端唯一的标示
					memcpy(&ll.guid, pGuid, sizeof(GUID));

					if (!g_pClient->SendPackToServer(&ll, sizeof(tagLogicLogin)))
					{
						m_Result = LL_R_CONNECT_SERV_BUSY; //卡号 正在尝试打开账号
						g_pClient->setBreakTheead(true);
						g_pClient->setBufferEmpty();
						g_pClient->Cleanup();
						if (pInformationLabel)
							//pInformationLabel->setString(G2U("连接服务器失败!").c_str());
							pInformationLabel->setString(translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());
						return;
					}
					//开始断开网关的连接
					if (nAcclient)
					{
						m_bIsClientConnecting = false;
						nAcclient->setBreakTheead(true);
						nAcclient->setBufferEmpty();
						nAcclient->Cleanup(true); //只杀掉线程，不断开连接
						nAcclient->Shutdown();
					}
					m_Status = LL_S_ENTERING_GAME;//正在进入游戏中
					m_Result = LL_R_NOTHING;      //连接成功了
					if (pInformationLabel)
						//pInformationLabel->setString(G2U("正在进入游戏世界....").c_str());
						pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_ENTER_GAME"].c_str()).c_str());
				}
				else
				{//连接失败
					m_Result = LL_R_CONNECT_FAILED;
					coloseAccServer();
					if (pInformationLabel)
						//pInformationLabel->setString(G2U("连接服务器失败!").c_str());
						pInformationLabel->setString(translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());
				}
			}
		}
		else
		{
			m_Result = LL_R_SERVER_SHUTDOWN; //提示服务器满员或离线中
			coloseAccServer();
			if (pInformationLabel)
				//pInformationLabel->setString(G2U("连接服务器失败!").c_str());
				pInformationLabel->setString(translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());
		}
	}
}


void KuiWarnInfo::sendAccInfoToRelink()
{
	__count++;
	if (pnetCountLabel)
	{
		char nTemp[32];
		t_sprintf(nTemp,"%d", __count);
		pnetCountLabel->setString(nTemp);

		if (__count>=10 && g_GameWorld)
		{//退出游戏
				nisgetinfo = false;
				buttonCallBackFunc(NULL);
				return;
		}
	}

	if (m_ClientChoices.nServerRegionIndex <= 0)
	{
		//this->addChild(KuiWarnInfo::ccMessageBox_new("请选择正确的服务器登录！"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		if (pInformationLabel)
		{
			//pInformationLabel->setString(G2U("请选择正确的服务器登录!").c_str());
			pInformationLabel->setString(translate(strCoreInfo["G_LOGIN_INVALID_SERVER"].c_str()).c_str());
			return;
		}
	}

	g_fp.reSet();

	char downUrlmask[64];
	ZeroMemory(downUrlmask, sizeof(downUrlmask));


	KIniFile accinfo;
	accinfo.Load(ACC_FILE_PATH, true);
	accinfo.GetString("info","reginfoip","", downUrlmask,sizeof(downUrlmask));


	dataChecksum nurlMask;
	char donwPath[64] = { 0 };
	ZeroMemory(donwPath, sizeof(donwPath));
	nurlMask.SimplyDecrypt(donwPath, downUrlmask);

	if (nAcclient->FsGameServerConnectTo(donwPath, 56722 ))//56722 6666 port sv
	{//连接帐号服务器
	 //创建接收数据线程
		nAcclient->setBreakTheead(false);
		nAcclient->Startup();//启动接收数据线程
		m_bIsClientConnecting = true;
		if (pInformationLabel)
			//pInformationLabel->setString(G2U("链接账号服务器成功....").c_str());
			pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_CONNECTING"].c_str()).c_str());
	}
	else
	{
		nAcclient->Cleanup();
		m_bIsClientConnecting = false;
		nAcclient->setBreakTheead(true);
		if (pInformationLabel)
			//pInformationLabel->setString(G2U("连接服务器失败!").c_str());
			pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_CONNECT_FAIL"].c_str()).c_str());
		return;
	}

	//m_nNumRole = 0;
	//memset(&m_RoleList, 0, sizeof(m_RoleList));

	BYTE Buff[sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE];
	RandMemSet(sizeof(Buff), (BYTE*)Buff);

	char pszAccount[32] = { 0 };
	accinfo.GetString("info", "acc","accinfo", pszAccount,sizeof(pszAccount));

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
	pInfo->nSelSererIdx   = m_ClientChoices.nServerRegionIndex;
	pInfo->nEnterMapIdx = m_ClientChoices.nMapidx;
	pInfo->ProtocolVersion = KPROTOCOL_VERSION; 
	m_Status = LL_S_ACCOUNT_CONFIRMING;
	if (!nAcclient->SendPackToServer(Buff, sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE))  //sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE
	{
		if (nAcclient)
		{
			nAcclient->Cleanup();
			nAcclient->setBreakTheead(true);
			m_bIsClientConnecting = false;
		}
		if (pInformationLabel)
			//pInformationLabel->setString(G2U("链接账号服务器失败....").c_str());
			pInformationLabel->setString(translate(strCoreInfo["WARM_INFO_CONNECT_FAIL"].c_str()).c_str());
	}

}


void KuiWarnInfo::EnterGame()
{
	if (m_bIsClientConnecting && nAcclient)
	{//帐号服务器如果是可以用的
		int m_CurSelIndex = 0;

		KIniFile accinfo;
		char roleName[32];
		if (accinfo.Load(ACC_FILE_PATH, true))
		{
			accinfo.GetInteger("info","selno", 0, &m_CurSelIndex);
			accinfo.GetString("info", "role","", roleName,sizeof(roleName));
			accinfo.Clear();
		}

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



void KuiWarnInfo::AcceptNetMsg(void* pMsgData)
{
	if (pMsgData == NULL)  //???????? ????
		return;
	switch (m_Status) 
	{
	case LL_S_ACCOUNT_CONFIRMING: //账号验证
		ProcessAccountLoginResponse((KLoginStructHead*)(((char*)pMsgData) + PROTOCOL_MSG_SIZE));
		break;
	case LL_S_WAIT_ROLE_LIST: //等待获取角色数据
		ProcessRoleListResponse((TProcessData*)pMsgData);
		break; 
	case LL_S_CREATING_ROLE:  //创建角色
		//ProcessCreateRoleResponse((tagNewDelRoleResponse*)pMsgData);
		break;
	case LL_S_DELETING_ROLE: //删除角色
		//ProcessDeleteRoleResponse((tagNewDelRoleResponse*)pMsgData);
		break;
	case LL_S_WAIT_TO_DEL:      //等待删除角色
	    //ProcessGetRoleResponse((tagNotifyPlayerLogin*)pMsgData);
		break;
	case LL_S_WAIT_TO_LOGIN_GAMESERVER://等待进入游戏
		ProcessToLoginGameServResponse((tagNotifyPlayerLogin*)pMsgData);
		break;
	}
}



void KuiWarnInfo::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{

	if (__nShowKind != 2) return;

	//if (m_Result != LL_R_NOTHING)
	//{
	//	if (nAcclient)
	//	{
	//		//m_bIsPlayerInGame = false;
	//		m_bIsClientConnecting = false;
	//		nAcclient->setBreakTheead(true);
	//		nAcclient->setBufferEmpty();
	//		nAcclient->Cleanup();

	//	}

	//	//if (g_pClient)
	//	//{
	//	//	//m_bIsPlayerInGame = false;
	//	//	m_bIsGameSevConnecting = false;
	//	//	g_pClient->setBreakTheead(true);
	//	//	g_pClient->setBufferEmpty();
	//	//	g_pClient->Cleanup();

	//	//	delete g_pClient;
	//	//	g_pClient = NULL;
	//	//}
	//	return;
	//}

	if (m_Status == LL_S_ENTERING_GAME)
	{//重新链接成功。。
		//Director::getInstance()->replaceScene(KgameWorld::scene());
		if (g_GameWorld)
			g_GameWorld->setUpChatChannel();

		buttonCallBackFunc(NULL);
		return;
	}
}

//--------------------------------------------------------------------------
//	功能：更新队伍信息
//--------------------------------------------------------------------------
void KuiWarnInfo::update(float delta)
{

	   if (m_Status == LL_S_ROLE_LIST_READY)
	   {
		  EnterGame();
	   }
	   //开始 重连线程。。
	   if (__nShowKind != 2) return;

		size_t nSize = 0;
		const char* pBuffer = NULL;

		if (m_bIsClientConnecting)
		{ //账号服务器
			while (true)
			{
				if (!nAcclient)
					break;
				//无限循环从服务器获取数据小包
				nSize = 0;
				pBuffer = NULL;

				pBuffer = (const char*)nAcclient->GetPackFromServer(nSize);
				if (!(pBuffer && nSize))
					break;
				PROTOCOL_MSG_TYPE*	pMsg = (PROTOCOL_MSG_TYPE*)pBuffer;
				PROTOCOL_MSG_TYPE	Msg = *pMsg;  //协议头
				if (Msg == s2c_login || Msg == s2c_roleserver_getrolelist_result || Msg == s2c_notifypl_ayerlogin_hfkqotivbhd || Msg == s2c_rolenewdelresponse)
					AcceptNetMsg(pMsg);
			}
		}

		//----处理来自游戏服务器的数据----
		if (m_bIsGameSevConnecting && g_pClient)
		{
			while (true)
			{
				if (!g_pClient)	//GS的数据包
					break;
				//无限循环从服务器获取数据小包
				nSize = 0;
				pBuffer = NULL;
				pBuffer = (const char*)g_pClient->GetPackFromServer(nSize);

				if (!(pBuffer && nSize))
					break;
				PROTOCOL_MSG_TYPE *pMsg = (PROTOCOL_MSG_TYPE*)pBuffer; //当前包

				while (pMsg < (PROTOCOL_MSG_TYPE*)(pBuffer + nSize))
				{//帅选数据包
					PROTOCOL_MSG_TYPE Msg = *pMsg;
					// 跨服务器的协议
					if (Msg == s2c_notifyplayerexchange)
					{//转换地图或转服
					 //ProcessSwitchGameSvrMsg(pMsg);
						break;
					}
					else if (g_pCoreShell)
					{
						if (Msg <= s2c_clientbegin || Msg >= s2c_end || g_pCoreShell->GetProtocolSize(Msg) == 0)
							break;

						g_pCoreShell->NetMsgCallbackFunc(pMsg);          //接受从服务器发来的协议消息

						if (g_pCoreShell->GetProtocolSize(Msg) > 0)
							pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + g_pCoreShell->GetProtocolSize(Msg));
						else //没有限制长度的 -1
							pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + PROTOCOL_MSG_SIZE + (*(unsigned short*)(((char*)pMsg) + PROTOCOL_MSG_SIZE)));
					}
				}
			}
		}

}
