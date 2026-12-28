//有按钮的　ｔａｌｋ　对话框
//
#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiPlayerTrade_old.h"
#include "../engine/Text.h"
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

//#include "../gamecore/KSkillManager.h"
#include "../gamecore/KPlayer.h"
#include "../gamecore/KItem.h"
#include "../gameui/KuiItemdesc.h"
#include "../gameui/KuiBtnControl.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

#define	STR_WAIT_TRADING "等待交易执行"
#define	STR_OTHER_OK	 "对方已锁定"
#define	STR_OTHER_NOT_OK "等待对方锁定"
#define	SEND_MONEY_CHANGE_MSG_DELAY		16

KuiPlayerTrade_old::KuiPlayerTrade_old()
{
	isOpen = false;

	ParentNode_Item   = NULL;
	ParentNode_Give   = NULL; 
	ParentNode_tarGive= NULL;
	ptradeInfo        = NULL;
	m_StartPos.x=0;
	m_StartPos.y=0;
	m_StartPos_g.x = 0;
	m_StartPos_g.y = 0;
	m_StartPos_t.x = 0;
	m_StartPos_t.y = 0;

	m_ItemData.clear();
	m_giveItemData.clear();
	m_targiveItemData.clear();
	m_nIstrue = false;
	nstrCurSelItemKey = "";
	inCurSelItemKey   = -1;
	m_descPadIsOpen = false;
	m_targiveNum = 0;
	m_giveNum = 0;
	m_itemNum = 0;
	m_nNeed   = 0;
	nBakChickTime = 0;
	m_nMoney =0;
	//m_nXu    =0;
	m_bAdjustingMoney= 0;
	m_nTakewithMoney= 0;
	m_nSelfTradeMoney = 0;
	m_OtherMoney = NULL;
	m_SelfMoneyBox = NULL;
	okConfirm = NULL;
	tradeConfirm= NULL;
	__IsLock = false;
	bOtherLock = false;
}

KuiPlayerTrade_old::~KuiPlayerTrade_old()
{
	isOpen = false;

	m_ItemData.clear();
	m_giveItemData.clear();
	m_targiveItemData.clear();
}

//创建确定弹出框
KuiPlayerTrade_old * KuiPlayerTrade_old::create(KUiPlayerItem* pOther,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiPlayerTrade_old * popLayer = KuiPlayerTrade_old::create();

	if (pOther)
	   popLayer->m_OtherData = *pOther;

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;

	//popLayer->m_nNeed = nNum;  //是执行脚本类型 kind  还是不执行脚本
	//t_sprintf(popLayer->m_Callback,"%s",pszCallback);
	//t_sprintf(popLayer->m_Error,"%s",pszError);
	return popLayer;
}


//初始化
bool KuiPlayerTrade_old::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\交易\\玩家交易.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size   = contentSize;
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2,origin.y+visibleSize.height/2+20)); //-m_size.width/2+50
	m_origin = spriteBox->getPosition();
	this->addChild(spriteBox);
	
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiPlayerTrade_old::addDialogData()
{
	if  (!g_pCoreShell) return;
	CCSize nSize;
	nSize.width =150;
	nSize.height=100;

	m_StartPos.x =m_size.width-28*6-10;    //+ITEM_CELL_SIZE/2;
	m_StartPos.y =40;//+ITEM_CELL_SIZE/2;

	m_StartPos_g.x =9;
	m_StartPos_g.y =210;

	m_StartPos_t.x =9;
	m_StartPos_t.y =55;
	
	char nTempStr[64];
	ParentNode_Give =CCNode::create();
	ParentNode_Item =CCNode::create();
	ParentNode_tarGive =CCNode::create();
	ParentNode_ItemEx->addChild(ParentNode_Item);

	ParentNode_ItemEx->addChild(ParentNode_Give);

	ParentNode_ItemEx->addChild(ParentNode_tarGive);
	
	t_sprintf(nTempStr, "%s", m_OtherData.Name);
	LabelTTF *ptextLabel = LabelTTF::create(translate(nTempStr).c_str(),_language_FontPath,__FontSize);//Arial
	ptextLabel->setColor(Color3B::YELLOW);
	ptextLabel->setPosition(ccp(50,m_size.height-48));
	ParentNode_ItemEx->addChild(ptextLabel);

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	pMoneyLabel = LabelTTF::create("", _language_FontPath, __FontSize);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	pMoneyLabel->setPosition(ccp(m_size.width/2+70,43));
	ParentNode_ItemEx->addChild(pMoneyLabel,1);

	char nPointCount[32];
	m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
	m_nTakewithMoney = m_nMoney;
	//m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
	if (pMoneyLabel)
	{
		t_sprintf(nPointCount,"%d",m_nMoney);
		pMoneyLabel->setString(nPointCount);
	}

	m_ItemSize = Size(50, 50);

	ItemlistView = ListView::create();
	ItemlistView->setTouchEnabled(true);
	ItemlistView->setBounceEnabled(true);
	ItemlistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	ItemlistView->setSize(Size(185, m_size.height - 105)); //m_size.width - 40
	ItemlistView->setPosition(Size(254, 62));

	ItemlistView->setPropagateTouchEvents(true);//设置拖动不执行回调
	ItemlistView->addEventListenerListView(this, listvieweventselector(KuiPlayerTrade_old::selectedItemEvent));
	ParentNode_Item->addChild(ItemlistView);

	ccColor4B _ccColor = ccc4(0, 93, 57, 120);
	int nTempColor = 0;

	for (int i = 0; i < CELL_ITEM_COUNT_E; i++)
	{
		Layout *custom_item = Layout::create();
		custom_item->setSize(Size(m_size.width - 40, 55));
		custom_item->setAnchorPoint(ccp(0, 0));

		KuiEffect *ncolorLayer_1 = KuiEffect::create(Vec2(0, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTrade_old::layerCallBakc));
		ncolorLayer_1->setDialogTagKey("color_1");
		ncolorLayer_1->setVisible_e(false);

		KuiEffect *ncolorLayer_2 = KuiEffect::create(Vec2(56, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTrade_old::layerCallBakc));
		ncolorLayer_2->setDialogTagKey("color_2");
		ncolorLayer_2->setVisible_e(false);

		KuiEffect *ncolorLayer_3 = KuiEffect::create(Vec2(112, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTrade_old::layerCallBakc));
		ncolorLayer_3->setDialogTagKey("color_3");
		ncolorLayer_3->setVisible_e(false);
		custom_item->addChild(ncolorLayer_1, 1, 1);
		custom_item->addChild(ncolorLayer_2, 1, 2);
		custom_item->addChild(ncolorLayer_3, 1, 3);
		custom_item->setTouchEnabled(true);

		ItemlistView->pushBackCustomItem(custom_item);
	}//end for

	UpdateData();
}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiPlayerTrade_old::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\交易\\玩家交易－锁定交易.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	CCPoint nStartPos;
	nStartPos.x = m_size.width/2+20;
	nStartPos.y = m_size.height/2;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_ok_confirm_normal =  CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_ok_confirm_select =  CCSprite::createWithTexture(bgCur);
	okConfirm = CCMenuItemSprite::create(sprite_ok_confirm_normal, sprite_ok_confirm_select, this, menu_selector(KuiPlayerTrade_old::okCallBackFunc_));
	okConfirm->setPosition(ccp(-140,0));
	okConfirm->setTagbyKey("box");
	//最终确认
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\交易\\玩家交易－最终确认.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_trade_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_trade_select = CCSprite::createWithTexture(bgCur);
	tradeConfirm = CCMenuItemSprite::create(sprite_trade_normal, sprite_trade_select, this, menu_selector(KuiPlayerTrade_old::tradeCallBackFunc));
	tradeConfirm->setPosition(ccp(-15,0));
	tradeConfirm->setTagbyKey("box");
	//关闭
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\交易\\玩家交易－取消交易.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiPlayerTrade_old::buttonCallBackFunc));
	//closeConfirm->setTagbyKey("box");
	closeConfirm->setPosition(ccp(120,0));

	//开始增加操作按钮
	CCSprite * sprite_fanzhi_normal =  CCSprite::create("ui/btn/fz01.png");
	CCSprite * sprite_fanzhi_select = CCSprite::create("ui/btn/fz02.png");
	CCMenuItemSprite * fanzhiConfirm = CCMenuItemSprite::create(sprite_fanzhi_normal, sprite_fanzhi_select, this, menu_selector(KuiPlayerTrade_old::btnCallBackFunc_fangzhi));
	fanzhiConfirm->setPosition(ccp(38,-30));

	CCSprite * sprite_quxia_normal =  CCSprite::create("ui/btn/qx01.png");
	CCSprite * sprite_quxia_select = CCSprite::create("ui/btn/qx02.png");
	CCMenuItemSprite * quxiaConfirm = CCMenuItemSprite::create(sprite_quxia_normal, sprite_quxia_select, this, menu_selector(KuiPlayerTrade_old::btnCallBackFunc_quxia));
	quxiaConfirm->setPosition(ccp(38+sprite_quxia_normal->getContentSize().width,-30));
	//CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\zenglibtn.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * zhengliConfirm = CCMenuItemSprite::create(sprite_zhengli_normal, sprite_zhengli_select, this, menu_selector(KuiPlayerTrade_old::zhengCallBackFunc));
	zhengliConfirm->setPosition(ccp(35+sprite_quxia_normal->getContentSize().width*2,-30));
	
	tradeConfirm->setEnabled(false);
	CCMenu * menu = CCMenu::create(okConfirm,tradeConfirm,closeConfirm,fanzhiConfirm,quxiaConfirm,zhengliConfirm,NULL);
	menu->setisCheckBox(true);
	menu->setPosition(ccp(m_size.width/2,20)); //菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里

	ui::Scale9Sprite *pBg = ui::Scale9Sprite::create(); 
	m_SelfMoneyBox = ui::EditBox::create(CCSize(112,24),pBg);
	const ccColor3B nfcolor ={255,255,255};
	if (m_SelfMoneyBox)
	{
		//pEditBox->setContentSize()
		//pMoneyEditBox->setText("your money");
		m_SelfMoneyBox->setFontName(_language_FontPath.c_str());
		m_SelfMoneyBox->setPlaceHolder("input money");
		m_SelfMoneyBox->setFontColor(nfcolor);
		m_SelfMoneyBox->setFontSize(16);
		m_SelfMoneyBox->setMaxLength(9);
		m_SelfMoneyBox->setPosition(ccp(90,45));
		m_SelfMoneyBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		m_SelfMoneyBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		ParentNode_ItemEx->addChild(m_SelfMoneyBox,1,500);
	}

	m_OtherMoney = LabelTTF::create("money",_language_FontPath,12);//Arial
	m_OtherMoney->setColor(Color3B::YELLOW);
	m_OtherMoney->setPosition(ccp(90,m_size.height-170));
	ParentNode_ItemEx->addChild(m_OtherMoney);
}


void KuiPlayerTrade_old::zhengCallBackFunc(CCObject * pSender)
{

	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo, sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

	unsigned int nBakChickTime = nBtnNode->getCustomTag();

	if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
		return;

	nBtnNode->setCustomTag(nCurChicktime);

	UpdateData();
}
//最终确认 开始交易
void KuiPlayerTrade_old::tradeCallBackFunc(CCObject * pSender)
{
	g_pCoreShell->OperationRequest(GOI_TRADE,0,0);
	UpdateTradeOperData();
}
//锁定交易
void KuiPlayerTrade_old::okCallBackFunc_(CCObject * pSender)
{
	//ccMessageBox_new("okCallBackFunc：pSender"); 
	if (pSender)
	{
		CCNode *  nCurSelNode = ((CCMenuItemImage *)pSender)->getSelectedSprite();
		if (nCurSelNode)
		{
			OnAdjustedMoney();
			if  (nCurSelNode->isVisible()) 
			{//已经是选择状态 未选择---选择
				g_pCoreShell->OperationRequest(GOI_TRADE_LOCK,0,1);
				__IsLock = true;
				//ccMessageBox_new("锁定");
			}
			else
			{//设置为选择状态 :选择---未选择
				g_pCoreShell->OperationRequest(GOI_TRADE_LOCK,0,0);
				__IsLock = false;
				//ccMessageBox_new("解锁");
			}

			UpdateTradeOperData();
		}
		//else
			//ccMessageBox_new("无效");
	}
//	else
//		ccMessageBox_new("NULL：pSender");
}

void KuiPlayerTrade_old::btnCallBackFunc_fangzhi(CCObject * pSender)
{//放置自己的东西
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	char str[128] = { 0 };

	if (nstrCurSelItemKey.empty() || m_ItemData.count(nstrCurSelItemKey) <= 0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	if (__IsLock)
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

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

	unsigned int nBakChickTime = nBtnNode->getCustomTag();

	if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
		return;

	nBtnNode->setCustomTag(nCurChicktime);


	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_TAKE_WITH;
	nstrCurSelItemKey="";

	if (Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(Obj.Obj.uId))
		return;

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_trade); 
	//g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_immediacy); 
}

void KuiPlayerTrade_old::btnCallBackFunc_quxia(CCObject * pSender)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	char str[128] = { 0 };

	if (nstrCurSelItemKey.empty() || m_ItemData.count(nstrCurSelItemKey) <= 0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	if  (m_giveItemData[inCurSelItemKey].uId<=0 || m_giveItemData[inCurSelItemKey].uId>=MAX_ITEM)
	{
			t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	if (__IsLock)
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

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

	unsigned int nBakChickTime = nBtnNode->getCustomTag();

	if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
		return;

	nBtnNode->setCustomTag(nCurChicktime);

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_giveItemData[inCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_giveItemData[inCurSelItemKey].uId;
	Obj.Region.h      = m_giveItemData[inCurSelItemKey].DataX;
	Obj.Region.v      = m_giveItemData[inCurSelItemKey].DataY;
	Obj.Region.Width  = m_giveItemData[inCurSelItemKey].DataW;
	Obj.Region.Height = m_giveItemData[inCurSelItemKey].DataH;
	Obj.eContainer    = UOC_TO_BE_TRADE;
	inCurSelItemKey=-1;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_equipment);
}

void KuiPlayerTrade_old::__ClosePad()
{
	CCNode * node = NULL;
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}
//关闭面板
void KuiPlayerTrade_old::buttonCallBackFunc(CCObject * pSender)
{
	//交易取消
	g_pCoreShell->OperationRequest(GOI_TRADE_CANCEL,0,0);
	
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void KuiPlayerTrade_old::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

void KuiPlayerTrade_old::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
}

CCRect KuiPlayerTrade_old::gettarGiveItem(KuiEffect* pNode)
{
	CCRect  rc;
	//rc.origin     = pNode->getPosition();                      //这个因该是图内偏移
	//rc.size       = pNode->getContentSize();                   //这个物品的宽度和高度
	rc.origin     = pNode->getDialogPosition();                //这个因该是图内偏移
	rc.size       = pNode->getDialogSize();                    //这个物品的宽度和高度
	return rc;
}

CCRect KuiPlayerTrade_old::getGiveItem(KuiEffect* pNode)
{
	CCRect  rc;
	//rc.origin     = pNode->getPosition();                      //这个因该是图内偏移
	//rc.size       = pNode->getContentSize();                   //这个物品的宽度和高度
	rc.origin     = pNode->getDialogPosition();                //这个因该是图内偏移
	rc.size       = pNode->getDialogSize();                    //这个物品的宽度和高度
	return rc;
}


CCRect KuiPlayerTrade_old::getRectItem(KuiEffect* pNode)
{
	CCRect  rc;
	//rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//rc.size       = pNode->getContentSize();
	rc.origin     = pNode->getDialogPosition();                //这个因该是图内偏移
	rc.size       = pNode->getDialogSize();                    //这个物品的宽度和高度
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiPlayerTrade_old::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCSprite * SkillNode =NULL;
	KuiEffect *nCurColorlayer = NULL;
	bool isthis = false;
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	
	clearAllColor();
	nstrCurSelItemKey.clear();
	
	//give点击
	isthis = false;
	_giveItemData::iterator its;
	for( its = m_giveItemData.begin(); its != m_giveItemData.end(); ++its)
	{
		if (its->second.uId>0 && its->second.uId<MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[its->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect *)ParentNode_Give->getChildByTagKey(nColorKey);
			t_sprintf(nKey,"item_%u",Item[its->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_Give->getChildByTagKey(nItemKey);
			if  (nCurColorlayer)
			{
				//ccMessageBox_new("开始点击","开始点击");
				if (getGiveItem(nCurColorlayer).containsPoint(point))
				{//点中了
					//ccMessageBox_new("点中了","点中了");
					if (SkillNode)
					{
						//SkillNode->runAction(red);
						SkillNode->setColor(Color3B::RED);
						its->second.nRect  = getGiveItem(nCurColorlayer);
						//its->second.nRect.origin.x   = m_origin.x + m_size.width/2-28+its->second.nRect.origin.x;      //起点最左边 + m_size.width-30
						//its->second.nRect.origin.y   = m_origin.y+ its->second.nRect.origin.y + 70;   

						inCurSelItemKey    = its->second.nindex;
						//its->second.nindex = -1;
						CCLayer * sDescLayer = KuiItemdesc::create(its->second,this,callfuncN_selector(KuiPlayerTrade_old::closeItemPadCallback),ITEM_DESC_TPEY_SHOWMONEY);
						m_descPadIsOpen = true;
						//m_CurSelItemIndex = -1;//m_ItemData[i].uId;
						//nstrCurSelItemKey =nItemKey;
						isthis = true;
						ParentNode_Give->addChild(sDescLayer,2,1001);
					}
				}
				else
				{
					if (!isthis) //点中了,就不归零
					{
						//nstrCurSelItemKey ="";
						inCurSelItemKey   = -1;
						//m_CurSelItemIndex = -1;
					}
					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //默认颜色
				}
			}
		}
	}

	//targive点击
	isthis = false;
	_targiveItemData::iterator itt;
	for( itt = m_targiveItemData.begin(); itt != m_targiveItemData.end(); ++itt)
	{
		if (itt->second.uId>0 && itt->second.uId<MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[itt->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect *)ParentNode_tarGive->getChildByTagKey(nColorKey);
			t_sprintf(nKey,"item_%u",Item[itt->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_tarGive->getChildByTagKey(nItemKey);
			if  (nCurColorlayer)
			{
				//ccMessageBox_new("开始点击","开始点击");
				if (gettarGiveItem(nCurColorlayer).containsPoint(point))
				{//点中了
					//ccMessageBox_new("点中了","点中了");
					if (SkillNode)
					{
						//SkillNode->runAction(red);
						SkillNode->setColor(Color3B::RED);
						itt->second.nRect  = gettarGiveItem(nCurColorlayer);
						//itt->second.nRect.origin.x   = m_origin.x + m_size.width/2-28+itt->second.nRect.origin.x;      //起点最左边 + m_size.width-30
						//itt->second.nRect.origin.y   = m_origin.y+itt->second.nRect.origin.y+m_size.height/2-115;      //最上边    //- rc.origin.y
						CCLayer * sDescLayer = KuiItemdesc::create(itt->second,this,callfuncN_selector(KuiPlayerTrade_old::closeItemPadCallback),ITEM_DESC_TPEY_SHOWMONEY);
						m_descPadIsOpen = true;
						//m_CurSelItemIndex = -1;//m_ItemData[i].uId;
						//nstrCurSelItemKey =nItemKey;

						isthis = true;
						ParentNode_tarGive->addChild(sDescLayer,2,1001);
					}
				}
				else
				{
					if (!isthis) //点中了,就不归零
					{
						//nstrCurSelItemKey ="";
						//inCurSelItemKey   = -1;
						//m_CurSelItemIndex = -1;
					}
					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //默认颜色
				}
			}
		}
	}
	return true;
}

void KuiPlayerTrade_old::UpdateTradeOperData()
{
	int bLock = g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_LOCKED, 0);
	//m_Ok.CheckButton(bLock);
	if(okConfirm)
	{
		if (bLock)
	       okConfirm->selected();
		else
			okConfirm->unselected();
	}
	if (!ptradeInfo)
	{
		ptradeInfo = LabelTTF::create("",_language_FontPath,12);//Arial
		ptradeInfo->setColor(Color3B::YELLOW);
		ptradeInfo->setPosition(ccp(120,m_size.height-190));
		ParentNode_ItemEx->addChild(ptradeInfo);
	}

	char nTempStr[64];
	ZeroMemory(nTempStr,sizeof(nTempStr));
	if (g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_TRADING, 0))
	{//等待对方锁定
		if (tradeConfirm)
		{
			tradeConfirm->selected();
			tradeConfirm->setEnabled(true);
		}
		//m_Trade.Enable(true);
		//m_Trade.CheckButton(true);
		//m_Info.SetText(STR_WAIT_TRADING, strlen(STR_WAIT_TRADING));
		//m_Info.SetTextColor(m_uWaitTradeMsgColor);
		t_sprintf(nTempStr, "%s", strCoreInfo["Trade_Wait_Trading"].c_str());
		if (ptradeInfo)
			ptradeInfo->setString(translate(nTempStr).c_str());
	}
	else
	{
		bOtherLock = g_pCoreShell->GetGameData(GDI_TRADE_OPER_DATA, UTOD_IS_OTHER_LOCKED, 0);
		//m_Trade.CheckButton(false);
		//m_Trade.Enable(bLock && bOtherLock);
		if (tradeConfirm)
		{
			tradeConfirm->unselected();
			tradeConfirm->setEnabled(bLock && bOtherLock);
		}
		//对方是否锁定
		t_sprintf(nTempStr, "%s", bOtherLock ? strCoreInfo["Trade_Other_OK"].c_str() : strCoreInfo["Trade_Other_Not_OK"].c_str());
		if (ptradeInfo)
			ptradeInfo->setString(translate(nTempStr).c_str());
		//m_Info.SetText(bOtherLock ? STR_OTHER_OK : STR_OTHER_NOT_OK, -1);
		//m_Info.SetTextColor(bOtherLock ? m_uOtherLockMsgColor : m_uOtherNotLockMsgColor);
	}
	if (m_SelfMoneyBox)
	   m_SelfMoneyBox->setEnabled(!bLock);

}

//对方的东西
void KuiPlayerTrade_old::UpdateTarGiveItem(KUiObjAtRegion* pObj, int bAdd)
{
	if (!pObj) return;
	if (pObj->Obj.uGenre == CGOG_MONEY)
	{//对方的钱改变了
		if (m_OtherMoney)
		{
		  char nTempStr[64];
		  ZeroMemory(nTempStr,sizeof(nTempStr));
		  t_sprintf(nTempStr,"%u",pObj->Obj.uId);
		  m_OtherMoney->setString(nTempStr);
		}
	}
	else
	{//物品
			KUiDraggedObject Obj;
			Obj.uGenre = pObj->Obj.uGenre;
			Obj.uId    = pObj->Obj.uId;
			Obj.DataX  = pObj->Region.h;
			Obj.DataY  = pObj->Region.v;
			Obj.DataW  = pObj->Region.Width;
			Obj.DataH  = pObj->Region.Height;

			if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
				return;

			if (bAdd) //增加
			{
				if (pObj->Obj.uId)
					m_targiveNum++;
				AddtarGiveObject(&Obj,m_targiveNum);

			}
			else      //减少
			{
				if (pObj->Obj.uId)
					m_targiveNum--;

				char nKey[64];
				t_sprintf(nKey,"item_%u_color",Item[Obj.uId].GetID());
				std::string nColorKey = nKey;
				ParentNode_tarGive->removeChildByTagKey(nColorKey,true);
				t_sprintf(nKey,"item_%u",Item[Obj.uId].GetID());
				std::string nItemKey = nKey;
				ParentNode_tarGive->removeChildByTagKey(nItemKey,true);
				_targiveItemData::iterator it;
				for( it = m_targiveItemData.begin(); it != m_targiveItemData.end(); it++)
				{
					if (it->second.uId>0 && it->second.uId<MAX_ITEM && it->second.uId ==Obj.uId)
					{
						m_targiveItemData.erase(it->second.nindex);//
						break;
					}
				}
			}
	}
}

//本人的东西
void KuiPlayerTrade_old::UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd)
{
	if (pItem)
	{

		if (pItem->Obj.uGenre == CGOG_MONEY)
		{//自己的钱
			m_nSelfTradeMoney = pItem->Obj.uId;
			//m_SelfMoney.SetIntText(pObj->Obj.uId);
			if (m_SelfMoneyBox)
			{
				char nTempStr[64];
				ZeroMemory(nTempStr,sizeof(nTempStr));
				t_sprintf(nTempStr,"%u",pItem->Obj.uId);
				m_SelfMoneyBox->setText(nTempStr);
			}
			return;
		}

		KUiDraggedObject Obj;
		Obj.uGenre = pItem->Obj.uGenre;
		Obj.uId    = pItem->Obj.uId;
		Obj.DataX  = pItem->Region.h;
		Obj.DataY  = pItem->Region.v;
		Obj.DataW  = pItem->Region.Width;
		Obj.DataH  = pItem->Region.Height;

		if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
			return;

		if (bAdd) //增加
		{
			if (pItem->Obj.uId)
				m_giveNum++;

			AddGiveObject(&Obj,m_giveNum);
		}
		else      //减少
		{
			if (pItem->Obj.uId)
				m_giveNum--;
			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[Obj.uId].GetID());
			std::string nColorKey = nKey;
			ParentNode_Give->removeChildByTagKey(nColorKey,true);
			t_sprintf(nKey,"item_%u",Item[Obj.uId].GetID());
			std::string nItemKey = nKey;
			ParentNode_Give->removeChildByTagKey(nItemKey,true);
			_giveItemData::iterator it;
			for( it = m_giveItemData.begin(); it != m_giveItemData.end(); it++)
			{
				if (it->second.uId>0 && it->second.uId<MAX_ITEM && it->second.uId ==Obj.uId)
				{
					m_giveItemData.erase(it->second.nindex);
					break;
				}
			}

		}
	}
}
//包袱的操作
void KuiPlayerTrade_old::UpdateItem(KUiObjAtRegion* pItem, int bAdd)
{

	if (pItem)
	{
		KUiDraggedObject Obj;
		Obj.uGenre = pItem->Obj.uGenre;
		Obj.uId    = pItem->Obj.uId;
		Obj.DataX  = pItem->Region.h;
		Obj.DataY  = pItem->Region.v;
		Obj.DataW  = pItem->Region.Width;
		Obj.DataH  = pItem->Region.Height;

		if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
			return;

		if (bAdd) //增加
		{
			if (pItem->Obj.uId)
				m_itemNum ++;

			AddObject(&Obj);

		}
		else      //减少
		{
			if (pItem->Obj.uId)
				m_itemNum--;
	
			char nItemDataKey_[64];
			t_sprintf(nItemDataKey_, "item_%u_spr", Item[Obj.uId].GetID());
			if (m_ItemData.count(nItemDataKey_))
			{
				Widget* cell = ItemlistView->getItem(m_ItemData[nItemDataKey_].nCellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
				if (cell)
				{
					KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(m_ItemData[nItemDataKey_].nItemIndex);
					if (itemBgColor)
					{
						itemBgColor->upItemColor(0);
						itemBgColor->removeAllChildren_e();
						itemBgColor->setVisible_e(false);
					}
				}
				m_ItemData.erase(nItemDataKey_);
			}
		}

	}
	else //更新全部的物品
		UpdateData();
}

//void KuiPlayerTrade_old::UpdateItemData()
//{
//	char nTempStr[64];
//	ZeroMemory(nTempStr,sizeof(nTempStr));
//	m_nTakewithMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
//	t_sprintf(nTempStr,"&d",m_nTakewithMoney);
//	pMoneyLabel->setString(nTempStr);
//// m_CurSelItemIndex = -1;
//   nstrCurSelItemKey ="";
//  // memset(m_ItemData,0,sizeof(KuiSellItemdObject) * 60);
//   _ItemData::iterator it;
//   for( it = m_ItemData.begin(); it != m_ItemData.end(); it++)
//   {
//	   if (it->second.uId>0 && it->second.uId<MAX_ITEM)
//	   {////重置某技能的加成
//		   char nKey[64];
//		   t_sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID());
//		   std::string nColorKey = nKey;
//		   ParentNode_Item->removeChildByTagKey(nColorKey,true);
//		   //nCurColorlayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nItemKey);
//		   t_sprintf(nKey,"item_%u",Item[it->second.uId].GetID());
//		   std::string nItemKey = nKey;
//		   //SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
//		   ParentNode_Item->removeChildByTagKey(nItemKey,true);
//	   }
//   }
//   m_ItemData.clear();
//
//	KUiObjAtRegion* pObjs = NULL;
//	int nCount    = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量
//
//	m_nItemNumObjects = nCount;
//
//	if (nCount == 0)
//		return;
//
//	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
//	{
//		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变
//		for (int i = 0; i < nCount; ++i)
//		{
//			KUiDraggedObject no;
//			no.uGenre = pObjs[i].Obj.uGenre;
//			no.uId    = pObjs[i].Obj.uId;
//			no.DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
//			no.DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
//			no.DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
//			no.DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
//			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
//			{
//				int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObjs[i].Obj.uId);
//				char nItemSprPath[256];
//				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
//				if  (Item[pObjs[i].Obj.uId].GetImagePath())
//					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
//				else
//					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
//
//				if  (nItemSprPath[0])
//				{
//					//t_sprintf(nItemSprPath,Item[pObjs[i].Obj.uId].GetImagePath());
//					g_StrLower(nItemSprPath);
//					int m_nWidth,m_nHeight,nFrams;
//					CCTexture2D *bgCur = NULL;
//					SPRFRAMSINFO nSprInfo;
//					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
//					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
//					if (bgCur==NULL)
//						return;
//					char nItemKey[64];
//					ZeroMemory(&nItemKey,sizeof(nItemKey));
//					t_sprintf(nItemKey,"item_%u",Item[pObjs[i].Obj.uId].GetID());
//					std::string nKey =nItemKey;
//					CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
//					if (!nItemSpr)
//					{
//						nItemSpr = CCSprite::createWithTexture(bgCur);
//						//nItemSpr->setAnchorPoint(ccp(0,0));
//						nItemSpr->setTagbyKey(nKey);
//						ParentNode_Item->addChild(nItemSpr,1);
//
//						if  (Item[pObjs[i].Obj.uId].GetGenre()!=item_equip && Item[pObjs[i].Obj.uId].IsStack())
//						{//不是装备 可叠加物品
//							char stack[32];
//							t_sprintf(stack,"%d",Item[pObjs[i].Obj.uId].GetStackNum());
//							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
//							stuckCountlabel->setColor(Color3B::YELLOW);
//							stuckCountlabel->setAnchorPoint(ccp(0,0));
//							stuckCountlabel->setPosition(ccp(0,0));
//							stuckCountlabel->setTagbyKey("stack");
//							nItemSpr->addChild(stuckCountlabel,1);
//						}
//					}
//					//开始填充书库
//					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
//					m_ItemData[nKey].uId    = pObjs[i].Obj.uId;
//					m_ItemData[nKey].nindex = i;
//					m_ItemData[nKey].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
//					m_ItemData[nKey].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
//					m_ItemData[nKey].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
//					m_ItemData[nKey].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
//					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带
//
//					ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
//					//t_sprintf(nItemKey,"color_%d",i+1);
//					strcat(nItemKey,"_color");
//					std::string nColorKey =nItemKey;
//					
//					//CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nColorKey);
//					//if (!bgcolorLayer)
//					//{
//					//	bgcolorLayer = CCLayerColor::create(color);//颜色层
//					//    //bgcolorLayer->setPosition(CCPointMake(0,0));
//					//	bgcolorLayer->setAnchorPoint(ccp(0,0));
//					//	CCSize bgsize;
//					//	bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
//					//	bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
//					//    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
//					//	bgcolorLayer->setTagbyKey(nColorKey);
//					//	ParentNode_Item->addChild(bgcolorLayer,0);
//					//}
//					KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
//					if  (!ncolorLayer)
//					{
//						CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
//						ccColor4B _ccColor= ccc4(112, 128, 144, 150);
//						CCSize _ccPointOffset= CCSizeMake(0,0);
//
//						int nTempColor=0;
//						if (Item[pObjs[i].Obj.uId].GetGenre()==item_equip)
//						{
//							if (Item[pObjs[i].Obj.uId].GetGoldId()>0)
//							{
//								if (Item[pObjs[i].Obj.uId].IsPlatina())
//									nTempColor=3;//白金
//								else
//									nTempColor=2;//黄金
//							}
//							if (Item[pObjs[i].Obj.uId].IsPurple()) //紫装
//								nTempColor=1;
//						}
//
//						ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiPlayerTrade_old::layerCallBakc));
//						ncolorLayer->setTagbyKey(nColorKey);
//						ncolorLayer->setAnchorPoint(ccp(0,0));
//
//						if (nIsLock)
//							ParentNode_Item->addChild(ncolorLayer,1);
//						else
//							ParentNode_Item->addChild(ncolorLayer,0);
//					}
//
//					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
//					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
//					
//					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
//					//颜色层
//					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
//					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
//					//bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));
//					ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));
//
//					KUiObjAtContRegion	Obj;
//					Obj.Obj.uGenre = no.uGenre;
//					Obj.Obj.uId    = no.uId;
//					Obj.Region.h   = Obj.Region.v = 0;
//					Obj.Region.Width = Obj.Region.Height = 0;
//					Obj.nContainer = UOC_ITEM_TAKE_WITH;
//
//					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
//					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
//					//if (eProp == IIEP_NORMAL) //可用
//					//else 
//					if (eProp == IIEP_NOT_USEABLE)  //不可用
//					{
//						ccColor4B color_ = ccc4(128, 0, 0,125);
//						ncolorLayer->setDialogColor(color_);
//					}
//					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
//					if (nIsLock)
//						ncolorLayer->setDialogColor(ccc4(0,0,140,125));
//				}
//			}
//		}
//		free(pObjs); //释放内存
//		pObjs = NULL; //清空
//	}
//}

void KuiPlayerTrade_old::OnModififyMoney()
{
	m_bAdjustingMoney = 1;
	char nTempStr[64];
	ZeroMemory(nTempStr,sizeof(nTempStr));
	t_sprintf(nTempStr, "%s", m_SelfMoneyBox->getText());
	
	int nNewSelfTradeMoney = g_Atoui(nTempStr);//m_SelfMoney.GetIntNumber();
	if (nNewSelfTradeMoney < 0)
		nNewSelfTradeMoney = 0;
	if (nNewSelfTradeMoney > m_nTakewithMoney + m_nSelfTradeMoney)
	{
		nNewSelfTradeMoney = m_nTakewithMoney + m_nSelfTradeMoney;
		//m_SelfMoney.SetIntText(nNewSelfTradeMoney);
		t_sprintf(nTempStr,"%u",nNewSelfTradeMoney);
		m_SelfMoneyBox->setText(nTempStr);
	}

	m_nTakewithMoney -= nNewSelfTradeMoney - m_nSelfTradeMoney;
	m_nSelfTradeMoney = nNewSelfTradeMoney;
	//m_TakewithMoney.SetMoneyText(m_nTakewithMoney);
	t_sprintf(nTempStr,"%u",m_nTakewithMoney);
	pMoneyLabel->setString(nTempStr);
}

void KuiPlayerTrade_old::OnAdjustedMoney()
{
	OnModififyMoney();
	m_bAdjustingMoney = 0;
	if (g_pCoreShell)
	{
		KUiObjAtRegion	Obj = {0};
		Obj.Obj.uGenre = CGOG_MONEY;
		Obj.Obj.uId = m_nSelfTradeMoney;
		g_pCoreShell->OperationRequest(GOI_TRADE_DESIRE_ITEM,(unsigned long)&Obj, 0);
	}
}

void KuiPlayerTrade_old::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
		if (m_bAdjustingMoney)
		{
			if ((++m_bAdjustingMoney) == SEND_MONEY_CHANGE_MSG_DELAY)
				OnAdjustedMoney();
		}

	   if (g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOXEX_OPEN, 0))
		   m_nIstrue = true;
	  else
		   m_nIstrue = false;

	   //更新叠加数量
	   _ItemData::iterator it;
	   for (it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	   {
		   if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
		   {
			   if (Item[it->second.uId].GetGenre() == 0)
				   continue;

			   Widget* cell = ItemlistView->getItem(it->second.nCellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
			   if (cell)
			   {
				   KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(it->second.nItemIndex);
				   if (itemBgColor && itemBgColor->isVisible_e())
				   {
					   char nstackKey[64];
					   t_sprintf(nstackKey, "stack_%d", it->second.nItemIndex);
					   LabelTTF *stuckCountlabel = (LabelTTF *)itemBgColor->findChildByKey(nstackKey);
					   if (stuckCountlabel)
					   {
						   char nCount[32];
						   t_sprintf(nCount, "%d", Item[it->second.uId].GetStackNum());
						   stuckCountlabel->setString(nCount);
					   }
				   }
			   }
		   }
	   }//end for
	}
}

void KuiPlayerTrade_old::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}
//对方的面板
int KuiPlayerTrade_old::AddtarGiveObject(KUiDraggedObject* pObject, int nindex)
{
	if (!pObject) return false;
	for (int i = 0; i < 1; ++i)
	{
		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId    = pObject->uId;
		no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
		no.DataY  = pObject->DataY;     //包袱中的起点Y位置
		no.DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
		no.DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
		if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
		{
			int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObject->uId);

			char nItemSprPath[256];
			ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
			if  (Item[pObject->uId].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
			if (nItemSprPath[0])
			{
				//t_sprintf(nItemSprPath,Item[pObject->uId].GetImagePath());
				g_StrLower(nItemSprPath);
				int m_nWidth,m_nHeight,nFrams;
				CCTexture2D *bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo,sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
				if (bgCur==NULL)
					return false;
				char nItemKey[64];
				ZeroMemory(&nItemKey,sizeof(nItemKey));
				t_sprintf(nItemKey,"item_%u",Item[pObject->uId].GetID());
				std::string nKey =nItemKey;
				CCSprite *nItemSpr = (CCSprite *)ParentNode_tarGive->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					//nItemSpr->setAnchorPoint(ccp(0,0));
					nItemSpr->setTagbyKey(nKey);
					ParentNode_tarGive->addChild(nItemSpr,1);

					if  (Item[pObject->uId].GetGenre()!=item_equip && Item[pObject->uId].IsStack())
					{//不是装备 可叠加物品
						char stack[32];
						t_sprintf(stack,"%d",Item[pObject->uId].GetStackNum());
						LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
						stuckCountlabel->setColor(Color3B::YELLOW);
						stuckCountlabel->setAnchorPoint(ccp(0,0));
						stuckCountlabel->setPosition(ccp(0,0));
						stuckCountlabel->setTagbyKey("stack");
						nItemSpr->addChild(stuckCountlabel,1);
					}
				}
				//开始填充书库
				m_targiveItemData[nindex].uGenre = pObject->uGenre;
				m_targiveItemData[nindex].uId    = pObject->uId;
				m_targiveItemData[nindex].nindex = nindex;
				m_targiveItemData[nindex].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
				m_targiveItemData[nindex].DataY  = pObject->DataY;     //包袱中的起点Y位置
				m_targiveItemData[nindex].DataW  = pObject->DataW;     //物品的高度(占用了多少个格子)
				m_targiveItemData[nindex].DataH  = pObject->DataH;     //物品的宽度(占用了多少个格子)
				m_targiveItemData[nindex].nGenkind = UOC_OTHER_TO_BE_TRADE;  //自己面板

				ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
				//t_sprintf(nItemKey,"color_%d",i+1);
				strcat(nItemKey,"_color");
				std::string nColorKey =nItemKey;

				//CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_tarGive->getChildByTagKey(nColorKey);
				//if (!bgcolorLayer)
				//{
				//	bgcolorLayer = CCLayerColor::create(color);//颜色层
				//	//bgcolorLayer->setPosition(CCPointMake(0,0));
				//	bgcolorLayer->setAnchorPoint(ccp(0,0));
				//	CCSize bgsize;
				//	bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
				//	bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
				//	bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
				//	bgcolorLayer->setTagbyKey(nColorKey);
				//	ParentNode_tarGive->addChild(bgcolorLayer,0);
				//}
				KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_tarGive->getChildByTagKey(nColorKey);
				if  (!ncolorLayer)
				{
					CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
					ccColor4B _ccColor= ccc4(112, 128, 144, 150);
					CCSize _ccPointOffset= CCSizeMake(0,0);
					int nTempColor=0;
					if (Item[pObject->uId].GetGenre()==item_equip)
					{
						if (Item[pObject->uId].GetGoldId()>0)
						{
							if (Item[pObject->uId].IsPlatina())
								nTempColor=3;//白金
							else
								nTempColor=2;//黄金
						}
						if (Item[pObject->uId].IsPurple()) //紫装
							nTempColor=1;
					}

					ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiPlayerTrade_old::layerCallBakc));
					ncolorLayer->setTagbyKey(nColorKey);
					ncolorLayer->setAnchorPoint(ccp(0,0));

					if (nIsLock)
						ParentNode_tarGive->addChild(ncolorLayer,1);
					else
						ParentNode_tarGive->addChild(ncolorLayer,0);
					//ParentNode_Item->addChild(ncolorLayer,0);
				}

				int nCurX = m_StartPos_t.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
				int nCurY = m_StartPos_t.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;

				nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
				//颜色层
				nCurX = m_StartPos_t.x+no.DataX*ITEM_CELL_SIZE+1;
				nCurY = m_StartPos_t.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
				//bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));
				ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId    = no.uId;
				Obj.Region.h   = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_GIVE;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor4B color_ = ccc4(128, 0, 0,125);
					ncolorLayer->setDialogColor(color_);
				}
				if (nIsLock)
					ncolorLayer->setDialogColor(ccc4(0,0,140,125));
			}
		}
	}
	return true;
}

//自己面板
int KuiPlayerTrade_old::AddGiveObject(KUiDraggedObject* pObject, int nindex)
{
	if (!pObject) return false;
	for (int i = 0; i < 1; ++i)
	{
		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId    = pObject->uId;
		no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
		no.DataY  = pObject->DataY;     //包袱中的起点Y位置
		no.DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
		no.DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
		if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
		{
			int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObject->uId);

			char nItemSprPath[256];
			ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
			if  (Item[pObject->uId].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
			if (nItemSprPath[0])
			{
				//t_sprintf(nItemSprPath,Item[pObject->uId].GetImagePath());
				g_StrLower(nItemSprPath);
				int m_nWidth,m_nHeight,nFrams;
				CCTexture2D *bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo,sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
				if (bgCur==NULL)
					return false;
				char nItemKey[64];
				ZeroMemory(&nItemKey,sizeof(nItemKey));
				t_sprintf(nItemKey,"item_%u",Item[pObject->uId].GetID());
				std::string nKey =nItemKey;
				CCSprite *nItemSpr = (CCSprite *)ParentNode_Give->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					//nItemSpr->setAnchorPoint(ccp(0,0));
					nItemSpr->setTagbyKey(nKey);
					ParentNode_Give->addChild(nItemSpr,1);

					if  (Item[pObject->uId].GetGenre()!=item_equip && Item[pObject->uId].IsStack())
					{//不是装备 可叠加物品
						char stack[32];
						t_sprintf(stack,"%d",Item[pObject->uId].GetStackNum());
						LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
						stuckCountlabel->setColor(Color3B::YELLOW);
						stuckCountlabel->setAnchorPoint(ccp(0,0));
						stuckCountlabel->setPosition(ccp(0,0));
						stuckCountlabel->setTagbyKey("stack");
						nItemSpr->addChild(stuckCountlabel,1);
					}
				}
				//开始填充书库
				m_giveItemData[nindex].uGenre = pObject->uGenre;
				m_giveItemData[nindex].uId    = pObject->uId;
				m_giveItemData[nindex].nindex = nindex;
				m_giveItemData[nindex].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
				m_giveItemData[nindex].DataY  = pObject->DataY;     //包袱中的起点Y位置
				m_giveItemData[nindex].DataW  = pObject->DataW;     //物品的高度(占用了多少个格子)
				m_giveItemData[nindex].DataH  = pObject->DataH;     //物品的宽度(占用了多少个格子)
				m_giveItemData[nindex].nGenkind = UOC_TO_BE_TRADE;  //自己面板

				ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
				//t_sprintf(nItemKey,"color_%d",i+1);
				strcat(nItemKey,"_color");
				std::string nColorKey =nItemKey;
				
				//CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Give->getChildByTagKey(nColorKey);
				//if (!bgcolorLayer)
				//{
				//	bgcolorLayer = CCLayerColor::create(color);//颜色层
				//	//bgcolorLayer->setPosition(CCPointMake(0,0));
				//	bgcolorLayer->setAnchorPoint(ccp(0,0));
				//	CCSize bgsize;
				//	bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
				//	bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
				//	bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
				//	bgcolorLayer->setTagbyKey(nColorKey);
				//	ParentNode_Give->addChild(bgcolorLayer,0);
				//}

				KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_Give->getChildByTagKey(nColorKey);
				if  (!ncolorLayer)
				{
					CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
					ccColor4B _ccColor= ccc4(112, 128, 144, 150);
					CCSize _ccPointOffset=CCSizeMake(0,0);
					int nTempColor=0;
					if (Item[pObject->uId].GetGenre()==item_equip)
					{
						if (Item[pObject->uId].GetGoldId()>0)
						{
							if (Item[pObject->uId].IsPlatina())
								nTempColor=3;//白金
							else
								nTempColor=2;//黄金
						}
						if (Item[pObject->uId].IsPurple()) //紫装
							nTempColor=1;
					}

					ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiPlayerTrade_old::layerCallBakc));
					ncolorLayer->setTagbyKey(nColorKey);
					ncolorLayer->setAnchorPoint(ccp(0,0));

					if (nIsLock)
						ParentNode_Give->addChild(ncolorLayer,1);
					else
						ParentNode_Give->addChild(ncolorLayer,0);
					//ParentNode_Item->addChild(ncolorLayer,0);
				}

				int nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
				int nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;

				nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
				//颜色层
				nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+1;
				nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
				//bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));
				ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId    = no.uId;
				Obj.Region.h   = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_GIVE;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor4B color_ = ccc4(128, 0, 0,125);
					ncolorLayer->setDialogColor(color_);
				}
				if (nIsLock)
					ncolorLayer->setDialogColor(ccc4(0,0,140,125));
			}
		}
	}
	return true;
}

//增加物品
void KuiPlayerTrade_old::AddObject(KUiDraggedObject* pObject)
{
	if (!pObject || !ItemlistView) return;

	KUiDraggedObject no;
	no.uGenre = pObject->uGenre;
	no.uId = pObject->uId;
	no.DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
	no.DataY = pObject->DataY;     //包袱中的起点Y位置
	no.DataW = pObject->DataW; //物品的高度(占用了多少个格子)
	no.DataH = pObject->DataH;//物品的宽度(占用了多少个格子)

	if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
	{
		ReturnData_E _pos;
		ZeroMemory(&_pos, sizeof(ReturnData_E));

		if (!getFreePosition(&_pos)) return;

		Widget* cell = ItemlistView->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
		if (cell)
		{//某个cell 
			KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(_pos.itemIndex);
			if (itemBgColor)
			{//某个cell中的某个精灵
				itemBgColor->setVisible_e(true);

				int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObject->uId);
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
				if (Item[pObject->uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if (nItemSprPath[0])
				{
					g_StrLower(nItemSprPath);
					int m_nWidth, m_nHeight, nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur == NULL)
						return;
					char nItemKey[64];
					sprintf(nItemKey, "item_%d", _pos.itemIndex); //第几个精灵 1 2 3
					std::string nKey = nItemKey;
					Sprite *nItemSpr = (Sprite *)itemBgColor->findChildByKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						Size n_TempS = nItemSpr->getContentSize();

						if (n_TempS.width>m_ItemSize.width || n_TempS.height>m_ItemSize.height)
							nItemSpr->setContentSize(m_ItemSize);

						//nItemSpr->setAnchorPoint(ccp(0, 0));
						nItemSpr->setPosition(ccp(m_ItemSize.width / 2, m_ItemSize.height / 2));

						if (nIsLock)
							itemBgColor->addChild_e(nItemSpr, 0);
						else
							itemBgColor->addChild_e(nItemSpr, 1);

						if (Item[pObject->uId].GetGenre() != item_equip && Item[pObject->uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack, "%d", Item[pObject->uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0, 0));
							stuckCountlabel->setPosition(ccp(0, 0));
							t_sprintf(stack, "stack_%d", _pos.itemIndex); //第几个精灵 1 2 3
							stuckCountlabel->setTagbyKey(stack);
							itemBgColor->addChild_e(stuckCountlabel, 3);
						}
					}
					char nItemKey_[64];
					t_sprintf(nItemKey_, "item_%u_spr", Item[pObject->uId].GetID());
					//KUiItemdObject itemData;
					//memset(&itemData, 0, sizeof(itemData));
					//开始填充书库
					m_ItemData[nItemKey_].nCellIndex = _pos.cellIndex;
					m_ItemData[nItemKey_].nItemIndex = _pos.itemIndex;
					m_ItemData[nItemKey_].dwIdx = Item[pObject->uId].GetID();
					m_ItemData[nItemKey_].uGenre = pObject->uGenre;
					m_ItemData[nItemKey_].uId = pObject->uId;
					m_ItemData[nItemKey_].nindex = 0;
					m_ItemData[nItemKey_].DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nItemKey_].DataY = pObject->DataY;     //包袱中的起点Y位置
					m_ItemData[nItemKey_].DataW = pObject->DataW; //物品的高度(占用了多少个格子)
					m_ItemData[nItemKey_].DataH = pObject->DataH;//物品的宽度(占用了多少个格子)
					m_ItemData[nItemKey_].nGenkind = UOC_STORE_BOX;  //随身携带

					itemBgColor->setTempString_e(nItemKey_);

					ccColor4B _ccColor = ccc4(0, 93, 57, 120);//ccc4(112, 128, 144, 150);
					CCSize _ccPointOffset = CCSizeMake(0, 0);
					int nTempColor = 0;
					if (Item[pObject->uId].GetGenre() == item_equip)
					{
						if (Item[pObject->uId].GetGoldId() > 0)
						{
							if (Item[pObject->uId].IsPlatina())
								nTempColor = 3;//白金
							else
								nTempColor = 2;//黄金
						}
						if (Item[pObject->uId].IsPurple()) //紫装
							nTempColor = 1;

						itemBgColor->upItemColor(nTempColor);
					}
				}

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId = no.uId;
				Obj.Region.h = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_STORE_BOX;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);

				/*; 各颜色的透明度
				Alpha = 120
				; 一般 / 正常 / 可用
				NormalColor = 0, 93, 57
				; 不可用 / 不可装配
				NotUseableColor = 97, 2, 0
				; 特定的不同情况
				SpecialColor = 101, 73, 21
				; 鼠标指针指向的物品
				MouseOverColor = 3, 0, 68
				; 放下物品的位置的颜色
				PutdownColor = 138, 92, 25
				; 标过价用于摆摊的物品底色
				PriceMarkedColor = 173, 181, 121*/

				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0, 125);
					itemBgColor->setDialogColor(color_);
				}
				if (nIsLock)
					itemBgColor->setDialogColor(ccc4(0, 0, 140, 125));
			}   //end colorBg
		} //end cell

	}
}


//同一个触摸点的响应
void KuiPlayerTrade_old::selectedItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{

	/*if (!m_nIstrue)
	{
	ccMessageBox_new("子母袋还没有开启", 0, true);
	return;
	}*/

	if (!pSender) return;

	ListView* listViewEx = static_cast<ListView*>(pSender);

	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
	{
		if (!pTouch)  break;

		if (listViewEx)
		{
			touchBeginPos = listViewEx->convertToWorldSpace(Vec2(0, 0));
			int _curSelListIndex = listViewEx->getCurSelectedIndex();
			clearAllColor();
		}

		break;
	}
	case LISTVIEW_ONSELECTEDITEM_END:
	{
		if (!pTouch)  break;

		Vec2 newPos = listViewEx->convertToWorldSpace(Vec2(0, 0));
		float dis = newPos.distance(touchBeginPos);
		if (dis > 10) {//移动中
			touchBeginPos = Vec2(0, 0);
			nstrCurSelItemKey.clear();
			break;
		}

		touchBeginPos = Vec2(0, 0);

		int nCellIndex = listViewEx->getCurSelectedIndex();
		Widget *cell = ItemlistView->getItem(nCellIndex);
		if (!cell) break;
		KuiEffect  *itemBgColor = NULL;
		float nTempOffsetWidth;
		bool isHit = false;
		char nItemKey[64];
		for (int i = 0; i < ITEM_COUNT_E; i++)
		{
			itemBgColor = (KuiEffect  *)cell->getChildByTag(i + 1);
			if (itemBgColor && itemBgColor->isVisible_e())
			{
				CCPoint point = cell->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
				CCRect rect = CCRectMake(54 * i, 0, 54, 54);
				bool m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
				if (m_bScrolling)
				{//点中了背景
					isHit = true;
					sprintf(nItemKey, "item_%d", i + 1); //第几个精灵 1 2 3
					Sprite *_itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
					if (_itemSpr)
						_itemSpr->setColor(Color3B::RED);

					break;
				}
			}
		}

		if (!isHit) return;

		nstrCurSelItemKey = itemBgColor->getTempString_e();

		Point _posCell = cell->getPosition();
		Point _itemPos = itemBgColor->getDialogPosition();

		CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
		KUiItemdObject nTempItemData;
		ZeroMemory(&nTempItemData, sizeof(nTempItemData));
		m_ItemData[nstrCurSelItemKey].nRect = getRect(itemBgColor);

		m_ItemData[nstrCurSelItemKey].nRect.origin.x = 0;// point.x;
		m_ItemData[nstrCurSelItemKey].nRect.origin.y = 0;// point.y;

		nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
		m_ItemData[nstrCurSelItemKey].nindex = -1;
		CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiPlayerTrade_old::closeItemPadCallback), 0, BTN_ITME_BAOFU);
		m_descPadIsOpen = true;

		//if (nBtnLayerNode)
		//	((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);

		Size _mainSize = ((KuiItemdesc*)sDescLayer)->getLayerSize();
		((KuiItemdesc*)sDescLayer)->setLayerPos(Vec2(point.x - _mainSize.width, point.y));
		//左边
		if (m_origin.x + point.x - _mainSize.width - m_size.width / 2 < origin.x)
			((KuiItemdesc*)sDescLayer)->setLayerPos(Vec2(point.x + 25, point.y));

		//上边
		if (m_origin.y + point.y + _mainSize.height - m_size.height / 2 > origin.y + visibleSize.height)
			((KuiItemdesc*)sDescLayer)->setLayerPosY(origin.y + visibleSize.height - _mainSize.height - 50 + m_size.height / 2 - m_origin.y);

		ParentNode_Item->addChild(sDescLayer, 2, 1001);

		break;
	}
	default:
		break;
	}
}

void KuiPlayerTrade_old::UpdateData()
{

	char nTempStr[64];
	ZeroMemory(nTempStr, sizeof(nTempStr));
	m_nTakewithMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
	t_sprintf(nTempStr, "%d", m_nTakewithMoney);

	if  (pMoneyLabel)
	    pMoneyLabel->setString(nTempStr);

	nstrCurSelItemKey.clear();

	//开始增加物品
	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		freeAllPosition(true);

		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变


		for (int i = 0; i < nCount; ++i)
		{
			KUiDraggedObject no;
			no.uGenre = pObjs[i].Obj.uGenre;
			no.uId = pObjs[i].Obj.uId;
			no.DataX = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY = pObjs[i].Region.v;     //包袱中的起点Y位置
			no.DataW = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
			no.DataH = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)

			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				ReturnData_E _pos;
				ZeroMemory(&_pos, sizeof(ReturnData_E));

				if (!getFreePosition(&_pos)) return;

				Widget* cell = ItemlistView->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
				if (cell)
				{//某个cell 
					KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(_pos.itemIndex);
					if (itemBgColor)
					{//某个cell中的某个精灵
						itemBgColor->setVisible_e(true);

						int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObjs[i].Obj.uId);
						char nItemSprPath[256];
						ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
						if (Item[pObjs[i].Obj.uId].GetImagePath())
							t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
						else
							t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

						if (nItemSprPath[0])
						{
							g_StrLower(nItemSprPath);
							int m_nWidth, m_nHeight, nFrams;
							CCTexture2D *bgCur = NULL;
							SPRFRAMSINFO nSprInfo;
							ZeroMemory(&nSprInfo, sizeof(nSprInfo));
							bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
							if (bgCur == NULL)
								return;
							char nItemKey[64];
							t_sprintf(nItemKey, "item_%d", _pos.itemIndex); //第几个精灵 1 2 3
							std::string nKey = nItemKey;
							Sprite *nItemSpr = (Sprite *)itemBgColor->findChildByKey(nKey);
							if (!nItemSpr)
							{
								nItemSpr = Sprite::createWithTexture(bgCur);
								nItemSpr->setTagbyKey(nKey);
								Size n_TempS = nItemSpr->getContentSize();

								if (n_TempS.width>m_ItemSize.width || n_TempS.height>m_ItemSize.height)
									nItemSpr->setContentSize(m_ItemSize);

								//nItemSpr->setAnchorPoint(ccp(0, 0));
								nItemSpr->setPosition(ccp(m_ItemSize.width / 2, m_ItemSize.height / 2));

								if (nIsLock)
									itemBgColor->addChild_e(nItemSpr, 0);
								else
									itemBgColor->addChild_e(nItemSpr, 1);

								if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
								{//不是装备 可叠加物品
									char stack[32];
									t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
									LabelTTF *stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
									stuckCountlabel->setColor(Color3B::YELLOW);
									stuckCountlabel->setAnchorPoint(ccp(0, 0));
									stuckCountlabel->setPosition(ccp(0, 0));
									t_sprintf(stack, "stack_%d", _pos.itemIndex); //第几个精灵 1 2 3
									stuckCountlabel->setTagbyKey(stack);
									itemBgColor->addChild_e(stuckCountlabel, 3);
								}
							}
							char nItemKey_[64];
							t_sprintf(nItemKey_, "item_%u_spr", Item[pObjs[i].Obj.uId].GetID());
							//KUiItemdObject itemData;
							//memset(&itemData, 0, sizeof(itemData));
							//开始填充书库
							m_ItemData[nItemKey_].nCellIndex = _pos.cellIndex;
							m_ItemData[nItemKey_].nItemIndex = _pos.itemIndex;
							m_ItemData[nItemKey_].dwIdx = Item[pObjs[i].Obj.uId].GetID();
							m_ItemData[nItemKey_].uGenre = pObjs[i].Obj.uGenre;
							m_ItemData[nItemKey_].uId = pObjs[i].Obj.uId;
							m_ItemData[nItemKey_].nindex = i;
							m_ItemData[nItemKey_].DataX = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
							m_ItemData[nItemKey_].DataY = pObjs[i].Region.v;     //包袱中的起点Y位置
							m_ItemData[nItemKey_].DataW = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
							m_ItemData[nItemKey_].DataH = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
							m_ItemData[nItemKey_].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

							itemBgColor->setTempString_e(nItemKey_);

							ccColor4B _ccColor = ccc4(0, 93, 57, 120);//ccc4(112, 128, 144, 150);
							CCSize _ccPointOffset = CCSizeMake(0, 0);
							int nTempColor = 0;
							if (Item[pObjs[i].Obj.uId].GetGenre() == item_equip)
							{
								if (Item[pObjs[i].Obj.uId].GetGoldId() > 0)
								{
									if (Item[pObjs[i].Obj.uId].IsPlatina())
										nTempColor = 3;//白金
									else
										nTempColor = 2;//黄金
								}
								if (Item[pObjs[i].Obj.uId].IsPurple()) //紫装
									nTempColor = 1;

								itemBgColor->upItemColor(nTempColor);
							}


						}

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre = no.uGenre;
						Obj.Obj.uId = no.uId;
						Obj.Region.h = Obj.Region.v = 0;
						Obj.Region.Width = Obj.Region.Height = 0;
						Obj.nContainer = UOC_EQUIPTMENT;

						ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
							GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);

						/*; 各颜色的透明度
						Alpha = 120
						; 一般 / 正常 / 可用
						NormalColor = 0, 93, 57
						; 不可用 / 不可装配
						NotUseableColor = 97, 2, 0
						; 特定的不同情况
						SpecialColor = 101, 73, 21
						; 鼠标指针指向的物品
						MouseOverColor = 3, 0, 68
						; 放下物品的位置的颜色
						PutdownColor = 138, 92, 25
						; 标过价用于摆摊的物品底色
						PriceMarkedColor = 173, 181, 121*/

						if (eProp == IIEP_NOT_USEABLE)  //不可用
						{
							ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0, 125);
							itemBgColor->setDialogColor(color_);
						}
						if (nIsLock)
							itemBgColor->setDialogColor(ccc4(0, 0, 140, 125));
					}   //end colorBg
				} //end cell

			}
		} //end for

		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}

}

void  KuiPlayerTrade_old::freeAllPosition(bool clear)
{
	if (!ItemlistView) return;

	for (int i = 0; i < CELL_ITEM_COUNT_E; i++)
	{
		Widget* cell = ItemlistView->getItem(i);//ItemlistView->cellAtIndex(i);
		if (cell)
		{
			for (int j = 0; j < ITEM_COUNT_E; j++)
			{
				KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(j + 1);
				if (itemBgColor)
				{
					itemBgColor->upItemColor(0);
					itemBgColor->removeAllChildren_e();
					itemBgColor->setVisible_e(false);
				}
			}
		}
	}//end for

	if (clear)
		m_ItemData.clear();

	//if (nBtnLayerNode)
	//	((KuiBtnControl*)nBtnLayerNode)->UpItemData(NULL);
}
//void clearAllColor();
void KuiPlayerTrade_old::clearAllColor()
{
	if (!ItemlistView) return;
	char nItemKey[64];
	for (int i = 0; i < CELL_ITEM_COUNT_E; i++)
	{
		Widget* cell = ItemlistView->getItem(i);//ItemlistView->cellAtIndex(i);
		if (cell)
		{
			for (int j = 0; j < ITEM_COUNT_E; j++)
			{
				KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(j + 1);
				if (itemBgColor)
				{
					sprintf(nItemKey, "item_%d", j + 1); //第几个精灵 1 2 3
					Sprite *_itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
					if (_itemSpr)
						_itemSpr->setColor(Color3B::WHITE);
				}
			}
		}
	}//end for
}

//获取空闲得位置
bool  KuiPlayerTrade_old::getFreePosition(ReturnData_E *_data)
{//
 /*ReturnData _data;
 ZeroMemory(&_data, sizeof(ReturnData));*/
	bool isFind = false;
	if (ItemlistView)
	{
		for (int i = 0; i < CELL_ITEM_COUNT_E; i++)
		{
			Widget* cell = ItemlistView->getItem(i);
			if (cell)
			{//某个cell
				for (int j = 0; j < ITEM_COUNT_E; j++)
				{//每个cell中的 item
					KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(j + 1);
					if (itemBgColor)
					{
						char nKey[32];
						t_sprintf(nKey, "item_%d", j + 1);
						if (!itemBgColor->findChildByKey(nKey))
						{//如果不存在这图标 就表示这个是空位置 可以使用
							isFind = true;
							_data->cellIndex = i;
							_data->itemIndex = j + 1;
							break;
						}
					}
				}//end j
			}//end cell
			if (isFind)
				break;
		}//end i

	}//end ItemTableView

	return isFind;
}

void  KuiPlayerTrade_old::layerCallBakc(CCNode *pNode)
{

}

CCRect KuiPlayerTrade_old::getRect(KuiEffect* pNode)
{
	//m_origin 背景的相对整个屏幕的开始位置
	CCRect  rc;

	if (!pNode)  return rc;

	rc.origin = pNode->getDialogPosition();                //这个因该是图内偏移
	rc.size = Size(0, 0);//)pNode->getDialogSize();                    //这个物品的宽度和高度
	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //起点最左边
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}

//增加物品
//int KuiPlayerTrade_old::AddObject(KUiDraggedObject* pObject, int nCount)
//{
//	if (!pObject) return false;
//
//	for (int i = 0; i < nCount; ++i)
//	{
//			KUiDraggedObject no;
//			no.uGenre = pObject->uGenre;
//			no.uId    = pObject->uId;
//			no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
//			no.DataY  = pObject->DataY;     //包袱中的起点Y位置
//			no.DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
//			no.DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
//			if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
//			{
//				int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObject->uId);
//
//				char nItemSprPath[256];
//				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
//				if  (Item[pObject->uId].GetImagePath())
//					t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
//				else
//					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
//				if (nItemSprPath[0])
//				{
//					//t_sprintf(nItemSprPath,Item[pObject->uId].GetImagePath());
//					g_StrLower(nItemSprPath);
//					int m_nWidth,m_nHeight,nFrams;
//					CCTexture2D *bgCur = NULL;
//					SPRFRAMSINFO nSprInfo;
//					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
//					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
//					if (bgCur==NULL)
//						return false;
//					char nItemKey[64];
//					ZeroMemory(&nItemKey,sizeof(nItemKey));
//					t_sprintf(nItemKey,"item_%u",Item[pObject->uId].GetID());
//					std::string nKey =nItemKey;
//					CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
//					if (!nItemSpr)
//					{
//						nItemSpr = CCSprite::createWithTexture(bgCur);
//						//nItemSpr->setAnchorPoint(ccp(0,0));
//						nItemSpr->setTagbyKey(nKey);
//						ParentNode_Item->addChild(nItemSpr,1);
//
//						if  (Item[pObject->uId].GetGenre()!=item_equip && Item[pObject->uId].IsStack())
//						{//不是装备 可叠加物品
//							char stack[32];
//							t_sprintf(stack,"%d",Item[pObject->uId].GetStackNum());
//							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
//							stuckCountlabel->setColor(Color3B::YELLOW);
//							stuckCountlabel->setAnchorPoint(ccp(0,0));
//							stuckCountlabel->setPosition(ccp(0,0));
//							stuckCountlabel->setTagbyKey("stack");
//							nItemSpr->addChild(stuckCountlabel,1);
//						}
//					}
//					//开始填充书库
//					m_ItemData[nKey].uGenre = pObject->uGenre;
//					m_ItemData[nKey].uId    = pObject->uId;
//					m_ItemData[nKey].nindex = i;
//					m_ItemData[nKey].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
//					m_ItemData[nKey].DataY  = pObject->DataY;     //包袱中的起点Y位置
//					m_ItemData[nKey].DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
//					m_ItemData[nKey].DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
//					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带
//
//					ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
//					//t_sprintf(nItemKey,"color_%d",i+1);
//					strcat(nItemKey,"_color");
//					std::string nColorKey =nItemKey;
//
//					//CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nColorKey);
//					//if (!bgcolorLayer)
//					//{
//					//	bgcolorLayer = CCLayerColor::create(color);//颜色层
//					//    //bgcolorLayer->setPosition(CCPointMake(0,0));
//					//	bgcolorLayer->setAnchorPoint(ccp(0,0));
//					//	CCSize bgsize;
//					//	bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
//					//	bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
//					//    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
//					//	bgcolorLayer->setTagbyKey(nColorKey);
//					//	ParentNode_Item->addChild(bgcolorLayer,0);
//					//}
//
//					KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
//					if  (!ncolorLayer)
//					{
//						CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
//						ccColor4B _ccColor= ccc4(112, 128, 144, 150);
//						CCSize _ccPointOffset= CCSizeMake(0,0);
//						int nTempColor=0;
//						if (Item[pObject->uId].GetGenre()==item_equip)
//						{
//							if (Item[pObject->uId].GetGoldId()>0)
//							{
//								if (Item[pObject->uId].IsPlatina())
//									nTempColor=3;//白金
//								else
//									nTempColor=2;//黄金
//							}
//							if (Item[pObject->uId].IsPurple()) //紫装
//								nTempColor=1;
//						}
//
//						ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiPlayerTrade_old::layerCallBakc));
//						ncolorLayer->setTagbyKey(nColorKey);
//						ncolorLayer->setAnchorPoint(ccp(0,0));
//
//						if (nIsLock)
//							ParentNode_Item->addChild(ncolorLayer,1);
//						else
//							ParentNode_Item->addChild(ncolorLayer,0);
//						//ParentNode_Item->addChild(ncolorLayer,0);
//					}
//
//					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
//					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
//					
//					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
//					//颜色层
//					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
//					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
//					//bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));
//					ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));
//
//					KUiObjAtContRegion	Obj;
//					Obj.Obj.uGenre = no.uGenre;
//					Obj.Obj.uId    = no.uId;
//					Obj.Region.h   = Obj.Region.v = 0;
//					Obj.Region.Width = Obj.Region.Height = 0;
//					Obj.nContainer = UOC_ITEM_TAKE_WITH;
//
//					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
//					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
//					//if (eProp == IIEP_NORMAL) //可用
//					//else 
//					if (eProp == IIEP_NOT_USEABLE)  //不可用
//					{
//						ccColor4B color_ = ccc4(128, 0, 0,125);
//						ncolorLayer->setDialogColor(color_);
//					}
//					if (nIsLock)
//						ncolorLayer->setDialogColor(ccc4(0,0,140,125));
//				}
//			}
//	}
//	return true;
//}
//
//void  KuiPlayerTrade_old::layerCallBakc(CCNode *pNode)
//{
//
//}