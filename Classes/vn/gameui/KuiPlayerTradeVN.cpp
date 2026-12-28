//有按钮的　ｔａｌｋ　对话框
//
#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuiPlayerTradeVN.h"
#include "engine/Text.h"
#include "engine/KIniFile.h"
#include "gamecore/CoreShell.h"
#include "engine/KCodec.h"
#include "engine/KCodecLzo.h"
#include "engine/KFile.h"
#include "engine/KFilePath.h"
#include "engine/KList.h"
#include "engine/KMemBase.h"
#include "engine/KMemClass.h"
#include "engine/KMemStack.h"
#include "engine/KNode.h"
#include "engine/KPakFile.h"
#include "engine/KStrBase.h"
#include "engine/KPakList.h"
#include "engine/XPackFile.h"

#include "gamecore/KPlayer.h"
#include "gamecore/KItem.h"
#include "vn/gameui/KuiItemdescVN.h"
#include "vn/gamecore/KCoreVN.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

#define	STR_WAIT_TRADING "等待交易执行"
#define	STR_OTHER_OK	 "对方已锁定"
#define	STR_OTHER_NOT_OK "等待对方锁定"
#define	SEND_MONEY_CHANGE_MSG_DELAY		16


//创建确定弹出框
KuiPlayerTradeVN * KuiPlayerTradeVN::create(KUiPlayerItem* pOther,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiPlayerTradeVN * popLayer = KuiPlayerTradeVN::create();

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
bool KuiPlayerTradeVN::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));

	t_sprintf(nSprName, "%s", "\\ui\\trade\\tradebox.spr");//giao dich voi nhau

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

void KuiPlayerTradeVN::addDialogData()
{
	if  (!g_pCoreShell) return;
	CCSize nSize;
	nSize.width =150;
	nSize.height=100;

	m_StartPos.x = m_size.width - 225;    //+ITEM_CELL_SIZE/2;
	m_StartPos.y = 53;//+ITEM_CELL_SIZE/2;

	m_StartPos_g.x = 22;
	m_StartPos_g.y = 228;

	m_StartPos_t.x = 22;
	m_StartPos_t.y = 74;

	char nTempStr[64];
	ParentNode_Give = CCNode::create();
	ParentNode_Item = CCNode::create();
	ParentNode_tarGive = CCNode::create();
	ParentNode_ItemEx->addChild(ParentNode_Item, 1);
	ParentNode_ItemEx->addChild(ParentNode_Give, 1);
	ParentNode_ItemEx->addChild(ParentNode_tarGive, 1);

	t_sprintf(nTempStr, translate(U2V(m_OtherData.Name).c_str()).c_str());
	LabelTTF* ptextLabel = LabelTTF::create(nTempStr, _language_FontPath, __FontSize);//Arial
	ptextLabel->setColor(ccColor3B::YELLOW);
	ptextLabel->setPosition(ccp(110, m_size.height - 57));
	ParentNode_ItemEx->addChild(ptextLabel);

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	pMoneyLabel = LabelTTF::create("", _language_FontPath, __FontSize);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0, 0));
	pMoneyLabel->setPosition(ccp(m_size.width / 2 + 110, 53));
	pMoneyLabel->setColor(ccColor3B::YELLOW);
	ParentNode_ItemEx->addChild(pMoneyLabel, 1);

	m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
	m_nTakewithMoney = m_nMoney;
	//m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
	char nPointCount[64] = { 0 };
	if (pMoneyLabel)
	{
		if (m_nMoney < 10000)//万
			t_sprintf(nPointCount, "%d %s", m_nMoney, translate(strCoreInfo["Label_Money_Van"].c_str()).c_str());
		else
		{
			int vPrice = m_nMoney / 10000;
			int lPrice = m_nMoney % 10000;
			if (lPrice == 0)
				t_sprintf(nPointCount, "%d %s %s", vPrice, translate(strCoreInfo["Label_Money_Van"].c_str()).c_str(), translate(strCoreInfo["Label_Money_Luong"].c_str()).c_str());
			else
				t_sprintf(nPointCount, "%d %s %d %s", vPrice, translate(strCoreInfo["Label_Money_Van"].c_str()).c_str(), lPrice, translate(strCoreInfo["Label_Money_Luong"].c_str()).c_str());
		}
		pMoneyLabel->setString(nPointCount);

	}

	m_ItemSize = Size(50, 50);

	ItemlistView = ListView::create();
	ItemlistView->setTouchEnabled(true);
	ItemlistView->setBounceEnabled(true);
	/*ItemlistView->setBackGroundImage("ui/btn_sel.png");
    ItemlistView->setBackGroundImageScale9Enabled(true);
    ItemlistView->setBackGroundImageOpacity(150);*/
	ItemlistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	ItemlistView->setSize(Size(287, m_size.height - 119)); //m_size.width - 40
	ItemlistView->setPosition(Size(414, 77));
	ItemlistView->setTag(101);

	ItemlistView->setPropagateTouchEvents(true);//设置拖动不执行回调
	ItemlistView->addEventListenerListView(this, listvieweventselector(KuiPlayerTradeVN::selectedItemEvent));
	ParentNode_Item->addChild(ItemlistView);

    //xem trang bi cua player khac
	ItemlistViewPlayerTrade = ListView::create();
	ItemlistViewPlayerTrade->setTouchEnabled(true);
	ItemlistViewPlayerTrade->setBounceEnabled(true);
	/*ItemlistViewPlayerTrade->setBackGroundImage("ui/btn_sel.png");
    ItemlistViewPlayerTrade->setBackGroundImageScale9Enabled(true);
    ItemlistViewPlayerTrade->setBackGroundImageOpacity(150);*/
	ItemlistViewPlayerTrade->setDirection(SCROLLVIEW_DIR_VERTICAL);
	ItemlistViewPlayerTrade->setSize(Size(345, 120));
	ItemlistViewPlayerTrade->setPosition(Size(30, 75));
	ItemlistViewPlayerTrade->setTag(102);

	ItemlistViewPlayerTrade->setPropagateTouchEvents(true);//设置拖动不执行回调
	ItemlistViewPlayerTrade->addEventListenerListView(this, listvieweventselector(KuiPlayerTradeVN::selectedItemEvent));
	ParentNode_Item->addChild(ItemlistViewPlayerTrade);

	ItemlistViewOtherTrade = ListView::create();
	ItemlistViewOtherTrade->setTouchEnabled(true);
	ItemlistViewOtherTrade->setBounceEnabled(true);
	/*ItemlistViewOtherTrade->setBackGroundImage("ui/btn_sel.png");
    ItemlistViewOtherTrade->setBackGroundImageScale9Enabled(true);
    ItemlistViewOtherTrade->setBackGroundImageOpacity(150);*/
	ItemlistViewOtherTrade->setDirection(SCROLLVIEW_DIR_VERTICAL);
	ItemlistViewOtherTrade->setSize(Size(345, 120));
	ItemlistViewOtherTrade->setPosition(Size(30, 279));
	ItemlistViewOtherTrade->setTag(103);

	ItemlistViewOtherTrade->setPropagateTouchEvents(true);//设置拖动不执行回调
	ItemlistViewOtherTrade->addEventListenerListView(this, listvieweventselector(KuiPlayerTradeVN::selectedItemEvent));
	ParentNode_Item->addChild(ItemlistViewOtherTrade);

	ccColor4B _ccColor = ccc4(0, 93, 57, 120);
	int nTempColor = 0;

	for (int i = 0; i < CELL_ITEM_COUNT_E; i++)
	{
		Layout* custom_item = Layout::create();
		custom_item->setSize(Size(m_size.width - 40, 58));
		custom_item->setAnchorPoint(ccp(0, 0));

		Layout* custom_item_player = Layout::create();
		custom_item_player->setSize(Size(m_size.width - 40, 58));
		custom_item_player->setAnchorPoint(ccp(0, 0));

		Layout* custom_item_other = Layout::create();
		custom_item_other->setSize(Size(m_size.width - 40, 58));
		custom_item_other->setAnchorPoint(ccp(0, 0));

		KuiEffect* ncolorLayer_1 = KuiEffect::create(Vec2(0, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_1->setDialogTagKey("color_1");
		ncolorLayer_1->setVisible_e(false);

		KuiEffect* ncolorLayer_2 = KuiEffect::create(Vec2(58, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_2->setDialogTagKey("color_2");
		ncolorLayer_2->setVisible_e(false);

		KuiEffect* ncolorLayer_3 = KuiEffect::create(Vec2(58 * 2, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_3->setDialogTagKey("color_3");
		ncolorLayer_3->setVisible_e(false);

		KuiEffect* ncolorLayer_4 = KuiEffect::create(Vec2(58 * 3, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_4->setDialogTagKey("color_4");
		ncolorLayer_4->setVisible_e(false);

		KuiEffect* ncolorLayer_5 = KuiEffect::create(Vec2(58 * 4, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_5->setDialogTagKey("color_5");
		ncolorLayer_5->setVisible_e(false);

		custom_item->addChild(ncolorLayer_1, 1, 1);
		custom_item->addChild(ncolorLayer_2, 1, 2);
		custom_item->addChild(ncolorLayer_3, 1, 3);
		custom_item->addChild(ncolorLayer_4, 1, 4);
		custom_item->addChild(ncolorLayer_5, 1, 5);
		custom_item->setTouchEnabled(true);

		ItemlistView->pushBackCustomItem(custom_item);

		KuiEffect* ncolorLayer_player_1 = KuiEffect::create(Vec2(0, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_player_1->setDialogTagKey("color_1");
		ncolorLayer_player_1->setVisible_e(false);

		KuiEffect* ncolorLayer_player_2 = KuiEffect::create(Vec2(58, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_player_2->setDialogTagKey("color_2");
		ncolorLayer_player_2->setVisible_e(false);

		KuiEffect* ncolorLayer_player_3 = KuiEffect::create(Vec2(58 * 2, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_player_3->setDialogTagKey("color_3");
		ncolorLayer_player_3->setVisible_e(false);

		KuiEffect* ncolorLayer_player_4 = KuiEffect::create(Vec2(58 * 3, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_player_4->setDialogTagKey("color_4");
		ncolorLayer_player_4->setVisible_e(false);

		KuiEffect* ncolorLayer_player_5 = KuiEffect::create(Vec2(58 * 4, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_player_5->setDialogTagKey("color_5");
		ncolorLayer_player_5->setVisible_e(false);

		KuiEffect* ncolorLayer_player_6 = KuiEffect::create(Vec2(58 * 5, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_player_6->setDialogTagKey("color_6");
		ncolorLayer_player_6->setVisible_e(false);

		custom_item_player->addChild(ncolorLayer_player_1, 1, 1);
		custom_item_player->addChild(ncolorLayer_player_2, 1, 2);
		custom_item_player->addChild(ncolorLayer_player_3, 1, 3);
		custom_item_player->addChild(ncolorLayer_player_4, 1, 4);
		custom_item_player->addChild(ncolorLayer_player_5, 1, 5);
		custom_item_player->addChild(ncolorLayer_player_6, 1, 6);
		custom_item_player->setTouchEnabled(true);

		ItemlistViewPlayerTrade->pushBackCustomItem(custom_item_player);

		KuiEffect* ncolorLayer_other_1 = KuiEffect::create(Vec2(0, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_other_1->setDialogTagKey("color_1");
		ncolorLayer_other_1->setVisible_e(false);

		KuiEffect* ncolorLayer_other_2 = KuiEffect::create(Vec2(58, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_other_2->setDialogTagKey("color_2");
		ncolorLayer_other_2->setVisible_e(false);

		KuiEffect* ncolorLayer_other_3 = KuiEffect::create(Vec2(58 * 2, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_other_3->setDialogTagKey("color_3");
		ncolorLayer_other_3->setVisible_e(false);

		KuiEffect* ncolorLayer_other_4 = KuiEffect::create(Vec2(58 * 3, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_other_4->setDialogTagKey("color_4");
		ncolorLayer_other_4->setVisible_e(false);

		KuiEffect* ncolorLayer_other_5 = KuiEffect::create(Vec2(58 * 4, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_other_5->setDialogTagKey("color_5");
		ncolorLayer_other_5->setVisible_e(false);

		KuiEffect* ncolorLayer_other_6 = KuiEffect::create(Vec2(58 * 5, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerTradeVN::layerCallBakc));
		ncolorLayer_other_6->setDialogTagKey("color_6");
		ncolorLayer_other_6->setVisible_e(false);

		custom_item_other->addChild(ncolorLayer_other_1, 1, 1);
		custom_item_other->addChild(ncolorLayer_other_2, 1, 2);
		custom_item_other->addChild(ncolorLayer_other_3, 1, 3);
		custom_item_other->addChild(ncolorLayer_other_4, 1, 4);
		custom_item_other->addChild(ncolorLayer_other_5, 1, 5);
		custom_item_other->addChild(ncolorLayer_other_6, 1, 6);

		custom_item_other->setTouchEnabled(true);

		ItemlistViewOtherTrade->pushBackCustomItem(custom_item_other);
	}//end for

	UpdateData();
}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiPlayerTradeVN::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\trade\\btn_agree_big.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	//CCPoint nStartPos;
	//nStartPos.x = m_size.width/2+20;
	//nStartPos.y = m_size.height/2;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_ok_btn_confirm_normal = CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_ok_btn_confirm_select = CCSprite::createWithTexture(bgCur);
	okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuiPlayerTradeVN::okCallBackFunc_));
	okConfirm->setPosition(ccp(-200, 0));
	okConfirm->setTagbyKey("box");
	//最终确认
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\trade\\btn_confirm_big.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_trade_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_trade_select = CCSprite::createWithTexture(bgCur);
	tradeConfirm = CCMenuItemSprite::create(sprite_trade_normal, sprite_trade_select, this, menu_selector(KuiPlayerTradeVN::tradeCallBackFunc));
	tradeConfirm->setPosition(ccp(-5, -3));
	tradeConfirm->setTagbyKey("box");
	//关闭
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\trade\\btn_cancel_big.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiPlayerTradeVN::buttonCallBackFunc));
	//closeConfirm->setTagbyKey("box");
	closeConfirm->setPosition(ccp(190, -3));

	tradeConfirm->setEnabled(false);
	CCMenu* menu = CCMenu::create(okConfirm, tradeConfirm, closeConfirm, NULL);//,fanzhiConfirm,quxiaConfirm,zhengliConfirm
	menu->setisCheckBox(true);
	menu->setPosition(ccp(m_size.width / 2, 21)); //菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里

	ui::Scale9Sprite* pBg = Scale9Sprite::create();
	m_SelfMoneyBox = EditBox::create(CCSize(112, 24), pBg);
    
	const ccColor3B nfcolor = { 255,255,255 };
    char nTempStrM[128] = { 0 };
    ZeroMemory(nTempStrM, sizeof(nTempStrM));
    t_sprintf(nTempStrM,"%s", translate(strCoreInfo["Label_Money_4"].c_str()).c_str());//translate("Nh鑠 s?ti駈").c_str()
    //CCLOG("nTempStrM: %s-_language_FontPath: %s", nTempStrM, _language_FontPath.c_str());
	if (m_SelfMoneyBox)
	{
		m_SelfMoneyBox->setFontName(_language_FontPath.c_str());
		m_SelfMoneyBox->setPlaceHolder(nTempStrM);
		m_SelfMoneyBox->setFontColor(nfcolor);
		m_SelfMoneyBox->setFontSize(16);
		m_SelfMoneyBox->setMaxLength(9);
		m_SelfMoneyBox->setPosition(ccp(125, 60));
		m_SelfMoneyBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		m_SelfMoneyBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		ParentNode_ItemEx->addChild(m_SelfMoneyBox, 1, 500);
	}
    t_sprintf(nTempStrM,"%s",translate(strCoreInfo["Label_Money_5"].c_str()).c_str());
    CCLOG("nTempStrM: %s", nTempStrM);
	m_OtherMoney = LabelTTF::create(nTempStrM, _language_FontPath, __FontSize);//Arial
	m_OtherMoney->setColor(ccColor3B::YELLOW);
	m_OtherMoney->setPosition(ccp(100, m_size.height - 203));
	ParentNode_ItemEx->addChild(m_OtherMoney);
}






void KuiPlayerTradeVN::UpdateTradeOperData()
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
		ptradeInfo->setPosition(ccp(120,m_size.height-235));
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
void KuiPlayerTradeVN::UpdateTarGiveItem(KUiObjAtRegion* pObj, int bAdd)
{
	if (!pObj) return;
	
	if (pObj->Obj.uGenre == CGOG_MONEY)
	{//对方的钱改变了
		if (m_OtherMoney)
		{
			char nTempStr[64];
			ZeroMemory(nTempStr, sizeof(nTempStr));
			int money = pObj->Obj.uId;

			if (money < 10000)
				t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), money, MoneyDescType(moneyunit_money).c_str());
			else
			{
				int vPrice = money / 10000;
				int lPrice = money % 10000;
				if (lPrice == 0)
					t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
				else
					t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());

				pMoneyLabel->setString(nTempStr);

			}
            m_OtherMoney->setPosition(ccp(100, m_size.height - 203));
			m_OtherMoney->setString(nTempStr);
		}
	}
	else
	{//物品
        //them vat pham khi giao dich o day
		KUiDraggedObject Obj;
		Obj.uGenre = pObj->Obj.uGenre;
		Obj.uId = pObj->Obj.uId;
		Obj.DataX = pObj->Region.h;
		Obj.DataY = pObj->Region.v;
		Obj.DataW = pObj->Region.Width;
		Obj.DataH = pObj->Region.Height;
        CCLOG("KUiDraggedObject 526 uGenre: %d-%d-%d-%d", Obj.uGenre, Obj.uId, Obj.DataX, Obj.DataY);

		if (Obj.uId <= 0 || Obj.uId >= MAX_ITEM)
			return;

		if (bAdd) //增加
		{
			if (pObj->Obj.uId)
				m_targiveNum++;

			AddtarGiveObject(&Obj, m_targiveNum);
		}
		else
		{//减少 //xoa vat pham giao dich tai day
			char nItemDataKey_[64];
			t_sprintf(nItemDataKey_, "item_%u_spr", Item[Obj.uId].GetID());
			
			if (m_ItemOtherData.count(nItemDataKey_))
			{
				if (pObj->Obj.uId)
					m_targiveNum--;
				if (m_targiveNum < 0)
					m_targiveNum = 0;

				Widget* cell = ItemlistViewOtherTrade->getItem(m_ItemOtherData[nItemDataKey_].nCellIndex);
				if (cell)
				{
					KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(m_ItemOtherData[nItemDataKey_].nItemIndex);
					if (itemBgColor)
					{
						itemBgColor->upItemColor(0);
						itemBgColor->removeAllChildren_e();
						itemBgColor->setVisible_e(false);
					}
				}
				m_ItemOtherData.erase(nItemDataKey_);
			}
		}
	}
	
}

//对方的面板
int KuiPlayerTradeVN::AddtarGiveObject(KUiDraggedObject* pObject, int nindex)
{
	if (!pObject || !ItemlistView) return false;

	KUiDraggedObject no;
	no.uGenre = pObject->uGenre;
	no.uId = pObject->uId;
	no.DataX = pObject->DataX;
	no.DataY = pObject->DataY;
	no.DataW = pObject->DataW;
	no.DataH = pObject->DataH;

	if (Item && pObject->uId > 0 && pObject->uId < MAX_ITEM)
	{
		ReturnData_E _pos;
		ZeroMemory(&_pos, sizeof(ReturnData_E));

		if (!getFreePosition(&_pos, 103)) return false;

		Widget* cell = ItemlistViewOtherTrade->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
		if (cell)
		{//某个cell
			KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(_pos.itemIndex);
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
					CCTexture2D* bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur == NULL)
						return false;
					char nItemKey[64];
					sprintf(nItemKey, "item_%d", _pos.itemIndex); //第几个精灵 1 2 3
					std::string nKey = nItemKey;
					Sprite* nItemSpr = (Sprite*)itemBgColor->findChildByKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						Size n_TempS = nItemSpr->getContentSize();

						if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
						{
							if (n_TempS.height > 50)
								if (n_TempS.width < 30)
									nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
								else if (n_TempS.width < 50)
									nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
								else
									nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
							else
								nItemSpr->setContentSize(m_ItemSize);
						}

						nItemSpr->setPosition(ccp(m_ItemSize.width / 2, m_ItemSize.height / 2));

						if (nIsLock)
							itemBgColor->addChild_e(nItemSpr, 0);
						else
							itemBgColor->addChild_e(nItemSpr, 1);

						if (Item[pObject->uId].GetGenre() != item_equip && Item[pObject->uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack, "%d", Item[pObject->uId].GetStackNum());
							LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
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

					m_ItemOtherData[nItemKey_].nCellIndex = _pos.cellIndex;
					m_ItemOtherData[nItemKey_].nItemIndex = _pos.itemIndex;
					m_ItemOtherData[nItemKey_].dwIdx = Item[pObject->uId].GetID();
					m_ItemOtherData[nItemKey_].uGenre = pObject->uGenre;
					m_ItemOtherData[nItemKey_].uId = pObject->uId;
					m_ItemOtherData[nItemKey_].nindex = 0;
					m_ItemOtherData[nItemKey_].DataX = pObject->DataX;
					m_ItemOtherData[nItemKey_].DataY = pObject->DataY;
					m_ItemOtherData[nItemKey_].DataW = pObject->DataW;
					m_ItemOtherData[nItemKey_].DataH = pObject->DataH;
					m_ItemOtherData[nItemKey_].nGenkind = UOC_OTHER_TO_BE_TRADE;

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
				Obj.nContainer = UOC_ITEM_GIVE;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);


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

	return true;
	
}

//本人的东西
void KuiPlayerTradeVN::UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd)
{
	if (pItem)
	{
		KUiDraggedObject Obj;
		Obj.uGenre = pItem->Obj.uGenre;
		Obj.uId = pItem->Obj.uId;
		Obj.DataX = pItem->Region.h;
		Obj.DataY = pItem->Region.v;
		Obj.DataW = pItem->Region.Width;
		Obj.DataH = pItem->Region.Height;
//        char nItemDataKey_Test[256];
//        t_sprintf(nItemDataKey_Test, "UpdateGiveItem: %d-%d", Obj.uGenre, Obj.uId);
//        ccMessageBox_new(nItemDataKey_Test);
        CCLOG("UpdateGiveItem: %d-%d-x:%d-y:%d-w:%d-h:%d", Obj.uGenre, Obj.uId, Obj.DataX, Obj.DataY, Obj.DataW, Obj.DataH);

		if (Obj.uId <= 0 || Obj.uId >= MAX_ITEM)
			return;

		if (bAdd) //增加
		{
			if (pItem->Obj.uId)
				m_giveNum++;

			AddGiveObject(&Obj, m_giveNum);
		}
		else
		{//减少
			char nItemDataKey_[64];
			t_sprintf(nItemDataKey_, "item_%u_spr", Item[Obj.uId].GetID());

			if (m_ItemPlayerData.count(nItemDataKey_))
			{
				if (pItem->Obj.uId)
					m_giveNum--;
				if (m_giveNum < 0)
					m_giveNum = 0;

				Widget* cell = ItemlistViewPlayerTrade->getItem(m_ItemPlayerData[nItemDataKey_].nCellIndex);
				if (cell)
				{
					KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(m_ItemPlayerData[nItemDataKey_].nItemIndex);
					if (itemBgColor)
					{
						itemBgColor->upItemColor(0);
						itemBgColor->removeAllChildren_e();
						itemBgColor->setVisible_e(false);
					}
				}
				m_ItemPlayerData.erase(nItemDataKey_);
			}
		}
	}
}


//自己面板
int KuiPlayerTradeVN::AddGiveObject(KUiDraggedObject* pObject, int nindex)
{
	if (!pObject || !ItemlistView) return false;

	KUiDraggedObject no;
	no.uGenre = pObject->uGenre;
	no.uId = pObject->uId;
	no.DataX = pObject->DataX;
	no.DataY = pObject->DataY;
	no.DataW = pObject->DataW;
	no.DataH = pObject->DataH;

	if (Item && pObject->uId > 0 && pObject->uId < MAX_ITEM)
	{
		ReturnData_E _pos;
		ZeroMemory(&_pos, sizeof(ReturnData_E));

		if (!getFreePosition(&_pos, 102)) return false;

		Widget* cell = ItemlistViewPlayerTrade->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
		if (cell)
		{//某个cell
			KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(_pos.itemIndex);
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
					CCTexture2D* bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur == NULL)
						return false;
					char nItemKey[64];
					sprintf(nItemKey, "item_%d", _pos.itemIndex); //第几个精灵 1 2 3
					std::string nKey = nItemKey;
					Sprite* nItemSpr = (Sprite*)itemBgColor->findChildByKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						Size n_TempS = nItemSpr->getContentSize();

						if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
						{
							if (n_TempS.height > 50)
								if (n_TempS.width < 30)
									nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
								else if (n_TempS.width < 50)
									nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
								else
									nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
							else
								nItemSpr->setContentSize(m_ItemSize);
						}

						nItemSpr->setPosition(ccp(m_ItemSize.width / 2, m_ItemSize.height / 2));

						if (nIsLock)
							itemBgColor->addChild_e(nItemSpr, 0);
						else
							itemBgColor->addChild_e(nItemSpr, 1);

						if (Item[pObject->uId].GetGenre() != item_equip && Item[pObject->uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack, "%d", Item[pObject->uId].GetStackNum());
							LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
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

					m_ItemPlayerData[nItemKey_].nCellIndex = _pos.cellIndex;
					m_ItemPlayerData[nItemKey_].nItemIndex = _pos.itemIndex;
					m_ItemPlayerData[nItemKey_].dwIdx = Item[pObject->uId].GetID();
					m_ItemPlayerData[nItemKey_].uGenre = pObject->uGenre;
					m_ItemPlayerData[nItemKey_].uId = pObject->uId;
					m_ItemPlayerData[nItemKey_].nindex = 0;
					m_ItemPlayerData[nItemKey_].DataX = pObject->DataX;
					m_ItemPlayerData[nItemKey_].DataY = pObject->DataY;
					m_ItemPlayerData[nItemKey_].DataW = pObject->DataW;
					m_ItemPlayerData[nItemKey_].DataH = pObject->DataH;
					m_ItemPlayerData[nItemKey_].nGenkind = UOC_TO_BE_TRADE;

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
				Obj.nContainer = UOC_ITEM_GIVE;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
						GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);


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

	
	return true;
}

//同一个触摸点的响应
void KuiPlayerTradeVN::selectedItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	if (!pSender) return;

	ListView* listViewEx = static_cast<ListView*>(pSender);

	if (!listViewEx)
		return;

	int viewType = listViewEx->getTag();

	switch (type)
	{
		case LISTVIEW_ONSELECTEDITEM_START:
		{
			if (!pTouch)  break;

			if (listViewEx)
			{
				touchBeginPos = listViewEx->convertToWorldSpace(Vec2(0, 0));
				int _curSelListIndex = listViewEx->getCurSelectedIndex();
				clearAllColor(type);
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


			Widget* cell = NULL;
			int itemCount = ITEM_COUNT_E_VN;

			switch (viewType)
			{
				case 101:
				{
					cell = ItemlistView->getItem(nCellIndex);
					break;
				}
				case 102:
				{
					cell = ItemlistViewPlayerTrade->getItem(nCellIndex);
					itemCount++;
					break;
				}
				case 103:
				{
					cell = ItemlistViewOtherTrade->getItem(nCellIndex);
					itemCount++;
					break;
				}
				default:
					break;
			}

			if (!cell) break;
			KuiEffect* itemBgColor = NULL;
			float nTempOffsetWidth;
			bool isHit = false;
			char nItemKey[64];

			for (int i = 0; i < itemCount; i++)
			{
				itemBgColor = (KuiEffect*)cell->getChildByTag(i + 1);
				if (itemBgColor && itemBgColor->isVisible_e())
				{
					CCPoint point = cell->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));

					CCRect rect;

                    rect = CCRectMake(58 * i, 0, 58, 58);

					bool m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
					if (m_bScrolling)
					{//点中了背景
						isHit = true;
						sprintf(nItemKey, "item_%d", i + 1); //第几个精灵 1 2 3
						Sprite* _itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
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

			CCLayer* sDescLayer = NULL;

			switch (viewType)
			{
				case 101:
				{
					m_ItemData[nstrCurSelItemKey].nRect = getRect(itemBgColor);

					m_ItemData[nstrCurSelItemKey].nRect.origin.x = 0;// point.x;
					m_ItemData[nstrCurSelItemKey].nRect.origin.y = 0;// point.y;

					nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
					m_ItemData[nstrCurSelItemKey].nindex = -1;
					sDescLayer = KuiItemdescVN::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiPlayerTradeVN::closeItemPadCallback), 0, BTN_ITME_BAOFU);
					m_descPadIsOpen = true;
					break;
				}
				case 102:
				{
					m_ItemPlayerData[nstrCurSelItemKey].nRect = getRect(itemBgColor);

					m_ItemPlayerData[nstrCurSelItemKey].nRect.origin.x = 0;// point.x;
					m_ItemPlayerData[nstrCurSelItemKey].nRect.origin.y = 0;// point.y;

					nTempItemData.nRect = m_ItemPlayerData[nstrCurSelItemKey].nRect;
					m_ItemPlayerData[nstrCurSelItemKey].nindex = -1;
					sDescLayer = KuiItemdescVN::create(m_ItemPlayerData[nstrCurSelItemKey], this, callfuncN_selector(KuiPlayerTradeVN::closeItemPadCallback), 0, BTN_ITME_BAOFU);
					m_descPadIsOpen = true;
					break;
				}
				case 103:
				{
					m_ItemOtherData[nstrCurSelItemKey].nRect = getRect(itemBgColor);

					m_ItemOtherData[nstrCurSelItemKey].nRect.origin.x = 0;// point.x;
					m_ItemOtherData[nstrCurSelItemKey].nRect.origin.y = 0;// point.y;

					nTempItemData.nRect = m_ItemOtherData[nstrCurSelItemKey].nRect;
					m_ItemOtherData[nstrCurSelItemKey].nindex = -1;
					sDescLayer = KuiItemdescVN::create(m_ItemOtherData[nstrCurSelItemKey], this, callfuncN_selector(KuiPlayerTradeVN::closeItemPadCallback), 0, BTN_ITME_BAOFU);
					m_descPadIsOpen = true;
					break;
				}
				default:
					break;
			}



			//if (nBtnLayerNode)
			//	((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);

			Size _mainSize = ((KuiItemdescVN*)sDescLayer)->getLayerSize();
			((KuiItemdescVN*)sDescLayer)->setLayerPos(Vec2(point.x - _mainSize.width, point.y));
			//左边
			if (m_origin.x + point.x - _mainSize.width - m_size.width / 2 < origin.x)
				((KuiItemdescVN*)sDescLayer)->setLayerPos(Vec2(point.x + 25, point.y));

			//上边
			if (m_origin.y + point.y + _mainSize.height - m_size.height / 2 > origin.y + visibleSize.height)
				((KuiItemdescVN*)sDescLayer)->setLayerPosY(origin.y + visibleSize.height - _mainSize.height - 50 + m_size.height / 2 - m_origin.y);

			ParentNode_Item->addChild(sDescLayer, 2, 1001);

			break;
		}
		default:
			break;
	}
}

void KuiPlayerTradeVN::UpdateItem(KUiObjAtRegion* pItem, int bAdd)
{
	if (pItem)
	{
		KUiDraggedObject Obj;
		Obj.uGenre = pItem->Obj.uGenre;
		Obj.uId = pItem->Obj.uId;
		Obj.DataX = pItem->Region.h;
		Obj.DataY = pItem->Region.v;
		Obj.DataW = pItem->Region.Width;
		Obj.DataH = pItem->Region.Height;

		if (Obj.uId <= 0 || Obj.uId >= MAX_ITEM)
			return;

		if (bAdd) //增加
		{
			if (pItem->Obj.uId)
				m_itemNum++;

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
					KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(m_ItemData[nItemDataKey_].nItemIndex);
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

void KuiPlayerTradeVN::AddObject(KUiDraggedObject* pObject)
{
	if (!pObject || !ItemlistView) return;

	KUiDraggedObject no;
	no.uGenre = pObject->uGenre;
	no.uId = pObject->uId;
	no.DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
	no.DataY = pObject->DataY;     //包袱中的起点Y位置
	no.DataW = pObject->DataW; //物品的高度(占用了多少个格子)
	no.DataH = pObject->DataH;//物品的宽度(占用了多少个格子)

	if (Item && pObject->uId > 0 && pObject->uId < MAX_ITEM)
	{
		ReturnData_E _pos;
		ZeroMemory(&_pos, sizeof(ReturnData_E));

		if (!getFreePosition(&_pos, 101)) return;

		Widget* cell = ItemlistView->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
		if (cell)
		{//某个cell 
			KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(_pos.itemIndex);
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
					CCTexture2D* bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur == NULL)
						return;
					char nItemKey[64];
					sprintf(nItemKey, "item_%d", _pos.itemIndex); //第几个精灵 1 2 3
					std::string nKey = nItemKey;
					Sprite* nItemSpr = (Sprite*)itemBgColor->findChildByKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						Size n_TempS = nItemSpr->getContentSize();

						if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
						{
							if (n_TempS.height > 50)
								if (n_TempS.width < 30)
									nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
								else if (n_TempS.width < 50)
									nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
								else
									nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
							else
								nItemSpr->setContentSize(m_ItemSize);
						}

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
							LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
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

void KuiPlayerTradeVN::UpdateData()
{

	char nTempStr[64];
	ZeroMemory(nTempStr, sizeof(nTempStr));
	m_nTakewithMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
	t_sprintf(nTempStr, "%d", m_nTakewithMoney);

	if (pMoneyLabel)
	{
		if (m_nTakewithMoney < 10000)
			t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nTakewithMoney, MoneyDescType(moneyunit_money).c_str());
		else
		{
			int vPrice = m_nTakewithMoney / 10000;
			int lPrice = m_nTakewithMoney % 10000;
			if (lPrice == 0)
				t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
			else
				t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());
			pMoneyLabel->setString(nTempStr);

		}
	}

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

			if (Item && pObjs[i].Obj.uId > 0 && pObjs[i].Obj.uId < MAX_ITEM)
			{
				ReturnData_E _pos;
				ZeroMemory(&_pos, sizeof(ReturnData_E));

				if (!getFreePosition(&_pos, 101)) return;

				Widget* cell = ItemlistView->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
				if (cell)
				{//某个cell 
					KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(_pos.itemIndex);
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
							CCTexture2D* bgCur = NULL;
							SPRFRAMSINFO nSprInfo;
							ZeroMemory(&nSprInfo, sizeof(nSprInfo));
							bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
							if (bgCur == NULL)
								return;
							char nItemKey[64];
							t_sprintf(nItemKey, "item_%d", _pos.itemIndex); //第几个精灵 1 2 3
							std::string nKey = nItemKey;
							Sprite* nItemSpr = (Sprite*)itemBgColor->findChildByKey(nKey);
							if (!nItemSpr)
							{
								nItemSpr = Sprite::createWithTexture(bgCur);
								nItemSpr->setTagbyKey(nKey);
								Size n_TempS = nItemSpr->getContentSize();

								if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
								{
									if (n_TempS.height > 50)
										if (n_TempS.width < 30)
											nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
										else if (n_TempS.width < 50)
											nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
										else
											nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
									else
										nItemSpr->setContentSize(m_ItemSize);
								}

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
									LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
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

void KuiPlayerTradeVN::clearAllColor(int type)
{
	switch (type)
	{
		case 101:
		{
			if (!ItemlistView) return;
			char nItemKey[64];
			for (int i = 0; i < CELL_ITEM_COUNT_E_VN; i++)
			{
				Widget* cell = ItemlistView->getItem(i);//ItemlistView->cellAtIndex(i);
				if (cell)
				{
					for (int j = 0; j < ITEM_COUNT_E_VN; j++)
					{
						KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(j + 1);
						if (itemBgColor)
						{
							sprintf(nItemKey, "item_%d", j + 1); //第几个精灵 1 2 3
							Sprite* _itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
							if (_itemSpr)
								_itemSpr->setColor(Color3B::WHITE);
						}
					}
				}
			}//end for
		}
		break;
		case 102:
		{
			if (!ItemlistViewPlayerTrade) return;
			char nItemKey[64];
			for (int i = 0; i < CELL_ITEM_COUNT_E_VN; i++)
			{
				Widget* cell = ItemlistViewPlayerTrade->getItem(i);//ItemlistView->cellAtIndex(i);
				if (cell)
				{
					for (int j = 0; j < ITEM_COUNT_E_VN + 1; j++)
					{
						KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(j + 1);
						if (itemBgColor)
						{
							sprintf(nItemKey, "item_%d", j + 1); //第几个精灵 1 2 3
							Sprite* _itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
							if (_itemSpr)
								_itemSpr->setColor(Color3B::WHITE);
						}
					}
				}
			}//end for
		}
		break;
		case 103:
		{
			if (!ItemlistViewOtherTrade) return;
			char nItemKey[64];
			for (int i = 0; i < CELL_ITEM_COUNT_E_VN; i++)
			{
				Widget* cell = ItemlistViewOtherTrade->getItem(i);//ItemlistView->cellAtIndex(i);
				if (cell)
				{
					for (int j = 0; j < ITEM_COUNT_E_VN + 1; j++)
					{
						KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(j + 1);
						if (itemBgColor)
						{
							sprintf(nItemKey, "item_%d", j + 1); //第几个精灵 1 2 3
							Sprite* _itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
							if (_itemSpr)
								_itemSpr->setColor(Color3B::WHITE);
						}
					}
				}
			}//end for
		}
		break;
		default:
			break;
	}

}

bool  KuiPlayerTradeVN::getFreePosition(ReturnData_E* _data, int type)
{
	bool isFind = false;
	if (ItemlistView || ItemlistViewPlayerTrade || ItemlistViewOtherTrade)
	{
		for (int i = 0; i < CELL_ITEM_COUNT_E; i++)
		{
			Widget* cell = NULL;
			int itemCount = ITEM_COUNT_E_VN;
			switch (type)
			{
				case 101:
					cell = ItemlistView->getItem(i);
					break;
				case 102:
					cell = ItemlistViewPlayerTrade->getItem(i);
					itemCount = ITEM_COUNT_E_VN + 1;
					break;
				case 103:
					cell = ItemlistViewOtherTrade->getItem(i);
					itemCount = ITEM_COUNT_E_VN + 1;
					break;
				default:
					break;
			}
			if (cell)
			{//某个cell
				for (int j = 0; j < itemCount; j++)
				{//每个cell中的 item
					KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(j + 1);
					if (itemBgColor)
					{
						char nKey[32];
						t_sprintf(nKey, "item_%d", j + 1);
						if (!itemBgColor->findChildByKey(nKey))
						{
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
void  KuiPlayerTradeVN::freeAllPosition(bool clear)
{
	if (!ItemlistView) return;

	for (int i = 0; i < CELL_ITEM_COUNT_E_VN; i++)
	{
		Widget* cell = ItemlistView->getItem(i);//ItemlistView->cellAtIndex(i);
		if (cell)
		{
			for (int j = 0; j < ITEM_COUNT_E_VN; j++)
			{
				KuiEffect* itemBgColor = (KuiEffect*)cell->getChildByTag(j + 1);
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
bool KuiPlayerTradeVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCSprite* SkillNode = NULL;
	KuiEffect* nCurColorlayer = NULL;
	bool isthis = false;
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));

	clearAllColor(101);
	clearAllColor(102);
	clearAllColor(103);
	nstrCurSelItemKey.clear();

	//give点击
	isthis = false;
	_giveItemData::iterator its;
	for (its = m_giveItemData.begin(); its != m_giveItemData.end(); ++its)
	{
		if (its->second.uId > 0 && its->second.uId < MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			t_sprintf(nKey, "item_%u_color", Item[its->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect*)ParentNode_Give->getChildByTagKey(nColorKey);
			t_sprintf(nKey, "item_%u", Item[its->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite*)ParentNode_Give->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (getGiveItem(nCurColorlayer).containsPoint(point))
				{//点中了
					if (SkillNode)
					{
						//SkillNode->runAction(red);
						SkillNode->setColor(Color3B::RED);
						its->second.nRect = getGiveItem(nCurColorlayer);
						//its->second.nRect.origin.x   = m_origin.x + m_size.width/2-28+its->second.nRect.origin.x;      //起点最左边 + m_size.width-30
						//its->second.nRect.origin.y   = m_origin.y+ its->second.nRect.origin.y + 70;   

						inCurSelItemKey = its->second.nindex;
						//its->second.nindex = -1;
						CCLayer* sDescLayer = KuiItemdescVN::create(its->second, this, callfuncN_selector(KuiPlayerTradeVN::closeItemPadCallback), ITEM_DESC_TPEY_SHOWMONEY);
						m_descPadIsOpen = true;
						//m_CurSelItemIndex = -1;//m_ItemData[i].uId;
						//nstrCurSelItemKey =nItemKey;
						isthis = true;
						ParentNode_Give->addChild(sDescLayer, 2, 1001);
					}
				}
				else
				{
					if (!isthis) //点中了,就不归零
					{
						//nstrCurSelItemKey ="";
						inCurSelItemKey = -1;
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
	for (itt = m_targiveItemData.begin(); itt != m_targiveItemData.end(); ++itt)
	{
		if (itt->second.uId > 0 && itt->second.uId < MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			t_sprintf(nKey, "item_%u_color", Item[itt->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect*)ParentNode_tarGive->getChildByTagKey(nColorKey);
			t_sprintf(nKey, "item_%u", Item[itt->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite*)ParentNode_tarGive->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (gettarGiveItem(nCurColorlayer).containsPoint(point))
				{//点中了
					if (SkillNode)
					{
						//SkillNode->runAction(red);
						SkillNode->setColor(Color3B::RED);
						itt->second.nRect = gettarGiveItem(nCurColorlayer);
						//itt->second.nRect.origin.x   = m_origin.x + m_size.width/2-28+itt->second.nRect.origin.x;      //起点最左边 + m_size.width-30
						//itt->second.nRect.origin.y   = m_origin.y+itt->second.nRect.origin.y+m_size.height/2-115;      //最上边    //- rc.origin.y
						CCLayer* sDescLayer = KuiItemdescVN::create(itt->second, this, callfuncN_selector(KuiPlayerTradeVN::closeItemPadCallback), ITEM_DESC_TPEY_SHOWMONEY);
						m_descPadIsOpen = true;
						//m_CurSelItemIndex = -1;//m_ItemData[i].uId;
						//nstrCurSelItemKey =nItemKey;

						isthis = true;
						ParentNode_tarGive->addChild(sDescLayer, 2, 1001);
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
void KuiPlayerTradeVN::OnModififyMoney()
{
	m_bAdjustingMoney = 1;
	char nTempStr[64];
	ZeroMemory(nTempStr, sizeof(nTempStr));
	t_sprintf(nTempStr, m_SelfMoneyBox->getText());

	int nNewSelfTradeMoney = g_Atoui(nTempStr);//m_SelfMoney.GetIntNumber();
	if (nNewSelfTradeMoney < 0)
		nNewSelfTradeMoney = 0;

	if (nNewSelfTradeMoney > m_nTakewithMoney + m_nSelfTradeMoney)
    {
        nNewSelfTradeMoney = m_nTakewithMoney + m_nSelfTradeMoney;
        t_sprintf(nTempStr,"%u",nNewSelfTradeMoney);
        //m_SelfMoneyBox->setText(nTempStr);
    }
		

	if (__IsLock)
	{
		if (nNewSelfTradeMoney < 10000)//万
			t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), nNewSelfTradeMoney, MoneyDescType(moneyunit_money).c_str());
		else
		{
			int vPrice = nNewSelfTradeMoney / 10000;
			int lPrice = nNewSelfTradeMoney % 10000;
			if (lPrice == 0)
				t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
			else
				t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());
		}
	}
	else
	{
		t_sprintf(nTempStr, "%d", nNewSelfTradeMoney);
	}
	m_SelfMoneyBox->setMaxLength(30);
	m_SelfMoneyBox->setText(nTempStr);

	m_nTakewithMoney -= nNewSelfTradeMoney - m_nSelfTradeMoney;
	m_nSelfTradeMoney = nNewSelfTradeMoney;
	//m_TakewithMoney.SetMoneyText(m_nTakewithMoney);

	if (m_nTakewithMoney < 10000)//万
		t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nTakewithMoney, MoneyDescType(moneyunit_money).c_str());
	else
	{
		int vPrice = m_nTakewithMoney / 10000;
		int lPrice = m_nTakewithMoney % 10000;
        CCLOG("vPrice 1858 %d", vPrice);
        CCLOG("lPrice 1859 %d", lPrice);
		if (lPrice == 0)
			t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
		else
			t_sprintf(nTempStr, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());
	}
    CCLOG("nTempStr 1863 %s", nTempStr);
	
    
    CCLOG("nTempStr 1865 %s", nTempStr);
	pMoneyLabel->setString(nTempStr);
}
void KuiPlayerTradeVN::okCallBackFunc_(CCObject* pSender)
{
	if (pSender)
	{
		CCNode* nCurSelNode = ((CCMenuItemImage*)pSender)->getSelectedSprite();
		if (nCurSelNode)
		{
            OnAdjustedMoney();
            CCLOG("KuiPlayerTradeVN::okCallBackFunc_ 1871");
			if (nCurSelNode->isVisible())
			{//已经是选择状态 未选择---选择
				g_pCoreShell->OperationRequest(GOI_TRADE_LOCK, 0, 1);
				__IsLock = true;
			}
			else
			{//设置为选择状态 :选择---未选择
				g_pCoreShell->OperationRequest(GOI_TRADE_LOCK, 0, 0);
				__IsLock = false;
			}

			UpdateTradeOperData();
		}
		//else
			//ccMessageBox_new("无效");
	}
	//	else
	//		ccMessageBox_new("NULL：pSender");
}
