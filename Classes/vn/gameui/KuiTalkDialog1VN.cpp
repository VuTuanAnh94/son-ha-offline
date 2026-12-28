#include "KuiTalkDialog1VN.h"
#include <gamecore/KCore.h>
#include <gamecore/CoreShell.h>
extern iCoreShell* g_pCoreShell;

KuiTalkDialog1VN* KuiTalkDialog1VN::createVN(char* pContent, char* OkbtnStr, char* NobtnStr, int nKind, CCObject* callbackListener, SEL_CallFuncN callfun, unsigned int nParam, char* strParam)
{
	KuiTalkDialog1VN* popLayer = KuiTalkDialog1VN::create();
	popLayer->__nParam = nParam;
	if (strParam)
		t_sprintf(popLayer->__strParam, "%s", strParam);
	//popLayer->setTitle(title);
	popLayer->addDialogData(pContent, nKind);
	//设置按钮
	popLayer->setcoloseButton(OkbtnStr, NobtnStr, callbackListener, callfun);
	//popLayer->setRegisterWithTouchDispatcher(128); //屏蔽所有底层触摸事件

	popLayer->isOpen = true;
	return popLayer;
}

void KuiTalkDialog1VN::addDialogData(char* pContent, int nKind)
{
	if (!g_pCoreShell) return;
	CCSize nSize;
	nSize.width = 256;
	nSize.height = 30;
	char nTempStr[128];
	t_sprintf(nTempStr, "%s", pContent);
	__Kind = nKind;
	LabelTTF* pstrLabel;

	
	pstrLabel = LabelTTF::create(nTempStr, _language_FontPath, 14, nSize, kCCTextAlignmentLeft);
	pstrLabel->enableStroke(ccColor3B::BLACK, 1);
	pstrLabel->setColor(Color3B::YELLOW);
	pstrLabel->setAnchorPoint(ccp(0, 0));
	pstrLabel->setString(nTempStr);
	pstrLabel->setPosition(ccp(m_size.width / 2 - pstrLabel->getContentSize().width / 2, m_size.height / 2));
	ParentNode_ItemEx->addChild(pstrLabel);

	switch (nKind)
	{
	case SMCT_UI_TONG_JOIN_APPLY://申请入帮
	case SMCT_UI_RENASCENCE:
	{
		/*CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,-128, true);
		LabelTTF *ptextLabel = LabelTTF::create(UTEXT("点击屏幕回程",1).c_str(),_language_FontPath,14,nSize,kCCTextAlignmentCenter);//Arial
		ptextLabel->setColor(Color3B::YELLOW);
		ptextLabel->setPosition(ccp(m_size.width/2,20));
		ParentNode_ItemEx->addChild(ptextLabel);*/
	}
	break;
	case SMCT_UI_TEAM_INVITE:
	{//应答入队请求

	}
	break;
	case SMCT_UI_TEAM_APPLY:
	{//同意或拒绝别人的入队申请
	}
	break;
	default:
		break;
	}
}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiTalkDialog1VN::setcoloseButton(char* OkbtnStr, char* NobtnStr, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	m_pLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pLayer);

	switch (__Kind)
	{
	case SMCT_UI_TONG_JOIN_APPLY:
	case SMCT_UI_TONG_JOIN_INVITE:
	case SMCT_UI_TRADE:
	case SMCT_UI_FRIEND_INVITE:
	case SMCT_UI_TEAM_APPLY:
	case SMCT_UI_TEAM_INVITE:
	{
		char nOkStr[64], nNoStr[64];
		t_sprintf(nOkStr, "%s", OkbtnStr);
		t_sprintf(nNoStr, "%s", NobtnStr);

		Button* button = Button::create();
		button->setTouchEnabled(true);
		button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		button->setTitleText(translate(nOkStr).c_str());
		button->setPosition(ccp(m_size.width / 2 - 70, 50));
		button->setTag(__Kind);
		button->setTagbyKey("1");
		button->addTouchEventListener(this, toucheventselector(KuiTalkDialog1VN::touchEvent));
		ParentNode_ItemEx->addChild(button);


		Button* _button = Button::create();
		_button->setTouchEnabled(true);
		_button->loadTextures("ui/textbg.png", "ui/textbg.png", "");
		_button->setTitleText(translate(NobtnStr).c_str());
		_button->setPosition(ccp(m_size.width / 2 + 70, 50));
		_button->setTag(__Kind);
		_button->setTagbyKey("0");
		_button->addTouchEventListener(this, toucheventselector(KuiTalkDialog1VN::touchEvent));
		ParentNode_ItemEx->addChild(_button);
	}
	break;
	case SMCT_UI_RENASCENCE:
	{
		if (!btnMenu)
		{
			CCMenuItemImage* okItem = CCMenuItemImage::create(
				"ui/textbg.png", "ui/textbg.png",
				"ui/textbg.png", this, menu_selector(KuiTalkDialog1VN::btnMuneallback));

			okItem->setPosition(ccp(m_size.width / 2, 50));
			okItem->setTag(BTN_STATE_OK);
			btnMenu = CCMenu::create(okItem, NULL); //maxMapConfirm,
			LabelTTF* ptitleLabel = LabelTTF::create(translate(strCoreInfo["G_TEXT_DEATH_RETURN"].c_str()).c_str(), _language_FontPath, 12);
			ptitleLabel->setPosition(ccp(okItem->getContentSize().width / 2, okItem->getContentSize().height / 2));
			ptitleLabel->enableStroke(ccColor3B::BLACK, 1);
			okItem->addChild(ptitleLabel);

			btnMenu->setPosition(ccp(0, 0));
			ParentNode_ItemEx->addChild(btnMenu, ORDER_UI_DIALOD);
		}
	}
	break;
	default:
		break;
	}

}

void KuiTalkDialog1VN::touchEvent(CCObject* pSender, TouchEventType type)
{
	if (!g_pCoreShell || !g_GameWorld) return;

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
	{
		if (pSender)
		{
			Button* nTbtn = (Button*)pSender;
			//Color3B::GREEN
			nTbtn->setTitleColor(Color3B::YELLOW);
			switch (nTbtn->getTag())
			{
			case SMCT_UI_TONG_JOIN_APPLY://申请入帮
			{
				/*
				g_pCoreShell->TongOperation(GTOI_TONG_JOIN_REPLY,
				(unsigned int)pPlayer, (nSelAction == 0));	//nSelAction=0：答应, nSelAction=1：拒绝
				*/
				if (nTbtn->GetTagbyKey() == "1")
				{//同意
					g_pCoreShell->TongOperation(GTOI_TONG_JOIN_REPLY, __nParam, true, 0, __strParam);	    //nSelAction=0：答应, nSelAction=1：拒绝
				}
				else
					g_pCoreShell->TongOperation(GTOI_TONG_JOIN_REPLY, __nParam, false, 0, __strParam);	//nSelAction=0：答应, nSelAction=1：拒绝

				//char nTemp[64];
				//t_sprintf(nTemp,"%u:%s",__nParam,__strParam);
				//ccMessageBox_new(UTEXT(nTemp,1).c_str(),"test");
			}
			break;
			case SMCT_UI_TONG_JOIN_INVITE://申请入帮
			{
				if (nTbtn->GetTagbyKey() == "1")
				{
					g_pCoreShell->TongOperation(GTOI_TONG_INVITE_JOIN_REPLY, __nParam, true, 0, __strParam);
				}
				else
					g_pCoreShell->TongOperation(GTOI_TONG_INVITE_JOIN_REPLY, __nParam, false, 0, __strParam);

			}
			break;
			case SMCT_UI_TRADE:
			{//申请交易的
				if (nTbtn->GetTagbyKey() == "1")
				{//同意
					g_pCoreShell->OperationRequest(GOI_TRADE_INVITE_RESPONSE, __nParam, true);	//nSelAction=0：答应, nSelAction=1：拒绝
				}
				else
					g_pCoreShell->OperationRequest(GOI_TRADE_INVITE_RESPONSE, __nParam, false);	//nSelAction=0：答应, nSelAction=1：拒绝

			}
			break;
			case SMCT_UI_TEAM_APPLY:
			{//同意或拒绝别人的入队申请
				if (nTbtn->GetTagbyKey() == "1")
				{
					//ccMessageBox_new("dlalog","同意入队");
					g_pCoreShell->TeamOperation(TEAM_OI_APPLY_RESPONSE, __nParam, true);
				}
				else
					g_pCoreShell->TeamOperation(TEAM_OI_APPLY_RESPONSE, __nParam, false);	//nSelAction=0：答应, nSelAction=1：拒绝

			}
			break;
			case SMCT_UI_TEAM_INVITE://Touch Down
			{//自己拒绝或同意邀请入队的申请
				if (__nParam)
				{
					if (nTbtn->GetTagbyKey() == "1")
						g_pCoreShell->TeamOperation(TEAM_OI_INVITE_RESPONSE, __nParam, true);
					else
						g_pCoreShell->TeamOperation(TEAM_OI_INVITE_RESPONSE, __nParam, false);	//nSelAction=0：答应, nSelAction=1：拒绝

				}
				//(unsigned int)sPlayer
			}
			break;
			case SMCT_UI_FRIEND_INVITE:
				//old code reply add friend
				/*if (nTbtn->GetTagbyKey() == "1")
					g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_ADD, __nParam, true);
				else
					g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_ADD, __nParam, false);*/

				// new code reply add friend
				if (nTbtn->GetTagbyKey() == "1")
					g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_ADD, (unsigned long)__strParam, true);
				else
					g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_ADD, (unsigned long)__strParam, false);

				break;
			case SMCT_UI_RENASCENCE://Touch Down
			{
				if (g_pCoreShell)
					g_pCoreShell->OperationRequest(GOI_PLAYER_RENASCENCE, 0, true);//nSelAction=0：原地重生, nSelAction=1：回城	
				buttonCallBackFunc(NULL);
			}
			break;
			default:
				break;
			}
		}
	}
	//m_pDisplayValueLabel->setText(CCString::createWithFormat("Touch Down")->getCString());
	break;
	case TOUCH_EVENT_MOVED://Touch Move
		break;

	case TOUCH_EVENT_ENDED://Touch Up
	{
		if (pSender)
		{
			Button* nTbtn = (Button*)pSender;
			nTbtn->setTitleColor(Color3B::WHITE);
			switch (nTbtn->getTag())
			{
			case SMCT_UI_TONG_JOIN_APPLY://申请入帮
			case SMCT_UI_TONG_JOIN_INVITE:
			case SMCT_UI_TRADE:
			case SMCT_UI_FRIEND_INVITE:
			case SMCT_UI_TEAM_APPLY:
			case SMCT_UI_TEAM_INVITE://Touch Down
			{
				buttonCallBackFunc(NULL);
			}
			break;
			case SMCT_UI_RENASCENCE://重生
			{
			}
			break;
			default:
				break;
			}
		}
	}
	break;
	case TOUCH_EVENT_CANCELED:
		break;

	default:
		break;
	}
}