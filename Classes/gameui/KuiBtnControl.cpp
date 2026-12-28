#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiBtnControl.h"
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
#include "../gamecore/KPlayer.h"
#include "../gameui/KuiItemdesc.h"
#include "../gameui/KuiRoleState.h"
#include "../gameui/KuiWarnInfo.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiBtnControl::KuiBtnControl()
{
	btnPageBox_1 = NULL;
	isOpen = false;
	nTouchBool=false;
	m_bScrolling=false;
	__isCanMove=true;
	m_useModel = 0;
	//memset(m_ItemData,0,sizeof(KUiItemdObject));
	m_ItemData = NULL;
//	nBakChickTime = 0;
	pNormalTexture=NULL;;
	pDisabledTexture=NULL;
	m_pUiLayer  = NULL;
	pControlMenu=NULL;
	sendItemInfoNode=NULL;
	_oneCe = false;
}

KuiBtnControl::~KuiBtnControl()
{
	isOpen = false;
}

//创建确定弹出框
KuiBtnControl * KuiBtnControl::create(int  nItemIndex,KUiItemdObject *nItemData,CCObject * callbackListener,SEL_CallFuncN callfun,int nKind,int nModel,CCSize nCurSize,CCPoint nCurPos)
{
	//KuiBtnControl * popLayer = KuiBtnControl::create();
	//popLayer->setTitle(title);
	KuiBtnControl *popLayer = new KuiBtnControl(); 
	if (popLayer && popLayer->init(nCurSize,nCurPos)) 
	{ 
		popLayer->autorelease();
	}
	else
	{
		if  (popLayer)
		{
			delete popLayer;
			popLayer = NULL;
			return NULL;
		}
	}

	if  (!popLayer) return NULL;
	popLayer->m_ItemData     = nItemData;
	popLayer->m_CurItemIndex = nItemIndex;
	popLayer->m_Kind         = nKind;
	popLayer->m_Model        = nModel;
	popLayer->addDialogData(nKind,nModel);
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiBtnControl::init(CCSize nCurSize,CCPoint nCurPos)
{
	if ( !CCLayer::init() ){
		return false;
	}

	//精灵帧缓存
	//CCSpriteFrameCache * sfCache = CCSpriteFrameCache::sharedSpriteFrameCache();
	//sfCache->addSpriteFramesWithFile("p_tips.plist");

	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setContentSize(nCurSize);//设置和窗口的大小
	colorLayer->setPosition(ccp(nCurPos.x,nCurPos.y));
	ParentNode_ItemEx = colorLayer;
	this->addChild(colorLayer);
	//获得背景图片的大小
	m_size   = nCurSize;//ParentNode_ItemEx->getContentSize();
	m_origin = ParentNode_ItemEx->getPosition();
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiBtnControl::addDialogData(int nKind,int nModel)
{
	if  (!g_pCoreShell) return;

	m_pUiLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pUiLayer);

	sendItemInfoNode=CCNode::create(); //用来传送数据给调用界面的
	ParentNode_ItemEx->addChild(sendItemInfoNode);

	CCSize nTempSize =CCSizeMake(40,60);

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	ZeroMemory(nSprName,sizeof(nSprName));
	
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\买卖\\新奇珍阁界面\\通用的二字标签.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;

	check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	check_btn_active = bgCur;

	switch(nOpenUiState)
	{
	case BTN_ITME_WEN:
		{
			Button *btnPageBox_14 = Button::create();
			btnPageBox_14->setTouchEnabled(true);
			btnPageBox_14->setSize(nTempSize);
			btnPageBox_14->setScale9Enabled(true);
			btnPageBox_14->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_14->setTitleFontSize(16);
			btnPageBox_14->setTitleText(translate(strCoreInfo["Btn_PutInto"].c_str()).c_str());
			//btnPageBox_14->setTitleText(UTEXT("放置",1).c_str());
			btnPageBox_14->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*2.5));
			btnPageBox_14->setTag(14);
			btnPageBox_14->setTagbyKey("14");
			btnPageBox_14->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_14);
			ParentNode_ItemEx->addChild(btnPageBox_14);
		}
		break;
	case BTN_ITME_COM:
		{
			Button *btnPageBox_13 = Button::create();
			btnPageBox_13->setTouchEnabled(true);
			btnPageBox_13->setSize(nTempSize);
			btnPageBox_13->setScale9Enabled(true);
			btnPageBox_13->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_13->setTitleFontSize(16);
			btnPageBox_13->setTitleText(translate(strCoreInfo["Btn_PutInto"].c_str()).c_str());
			//btnPageBox_13->setTitleText(UTEXT("放置",1).c_str());
			btnPageBox_13->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*2.5));
			btnPageBox_13->setTag(13);
			btnPageBox_13->setTagbyKey("13");
			btnPageBox_13->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_13);
			ParentNode_ItemEx->addChild(btnPageBox_13);
		
		}
		break;
	case BTN_ITME_GIVE:
		{//给与面板
			Button *btnPageBox_12 = Button::create();
			btnPageBox_12->setTouchEnabled(true);
			btnPageBox_12->setSize(nTempSize);
			btnPageBox_12->setScale9Enabled(true);
			btnPageBox_12->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_12->setTitleFontSize(16);
			btnPageBox_12->setTitleText(translate(strCoreInfo["Btn_PutInto"].c_str()).c_str());
			//btnPageBox_12->setTitleText(UTEXT("放置",1).c_str());
			btnPageBox_12->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*2.5));
			btnPageBox_12->setTag(12);
			btnPageBox_12->setTagbyKey("12");
			btnPageBox_12->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_12);
			ParentNode_ItemEx->addChild(btnPageBox_12);
		}
		break;
	case BTN_ITME_SAVE:
		{//储物箱
			Button *btnPageBox_7 = Button::create();
			btnPageBox_7->setTouchEnabled(true);
			btnPageBox_7->setSize(nTempSize);
			btnPageBox_7->setScale9Enabled(true);
			btnPageBox_7->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_7->setTitleFontSize(16);
			btnPageBox_7->setTitleText(translate(strCoreInfo["Btn_Storage"].c_str()).c_str());
			//btnPageBox_7->setTitleText(UTEXT("储物",1).c_str());
			btnPageBox_7->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height/2));
			btnPageBox_7->setTag(7);
			btnPageBox_7->setTagbyKey("7");
			btnPageBox_7->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_7);
			ParentNode_ItemEx->addChild(btnPageBox_7);

			Button *btnPageBox_9 = Button::create();
			btnPageBox_9->setTouchEnabled(true);
			btnPageBox_9->setSize(nTempSize);
			btnPageBox_9->setScale9Enabled(true);
			btnPageBox_9->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_9->setTitleFontSize(16);
			btnPageBox_9->setTitleText(translate(strCoreInfo["Btn_Storage1"].c_str()).c_str());
			//btnPageBox_9->setTitleText(UTEXT("扩一",1).c_str());
			btnPageBox_9->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*1.5));
			btnPageBox_9->setTag(9);
			btnPageBox_9->setTagbyKey("9");
			btnPageBox_9->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_9);
			ParentNode_ItemEx->addChild(btnPageBox_9);

			Button *btnPageBox_10 = Button::create();
			btnPageBox_10->setTouchEnabled(true);
			btnPageBox_10->setSize(nTempSize);
			btnPageBox_10->setScale9Enabled(true);
			btnPageBox_10->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_10->setTitleFontSize(16);
			btnPageBox_10->setTitleText(translate(strCoreInfo["Btn_Storage2"].c_str()).c_str());
			//btnPageBox_10->setTitleText(UTEXT("扩二",1).c_str());
			btnPageBox_10->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*2.5));
			btnPageBox_10->setTag(10);
			btnPageBox_10->setTagbyKey("10");
			btnPageBox_10->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_10);
			ParentNode_ItemEx->addChild(btnPageBox_10);

			Button *btnPageBox_11 = Button::create();
			btnPageBox_11->setTouchEnabled(true);
			btnPageBox_11->setSize(nTempSize);
			btnPageBox_11->setScale9Enabled(true);
			btnPageBox_11->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_11->setTitleFontSize(16);
			btnPageBox_11->setTitleText(translate(strCoreInfo["Btn_Storage3"].c_str()).c_str());
		//	btnPageBox_11->setTitleText(UTEXT("扩三",1).c_str());
			btnPageBox_11->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*3.5));
			btnPageBox_11->setTag(11);
			btnPageBox_11->setTagbyKey("11");
			btnPageBox_11->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_11);
			ParentNode_ItemEx->addChild(btnPageBox_11);
		}
		break;
	case BTN_ITME_SHOP:
		{//商店
			btnPageBox_1 = Button::create();
			btnPageBox_1->setTouchEnabled(true);
			btnPageBox_1->setSize(nTempSize);
			btnPageBox_1->setScale9Enabled(true);
			btnPageBox_1->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_1->setTitleFontSize(16);
			btnPageBox_1->setTitleText(translate(strCoreInfo["Btn_Split"].c_str()).c_str());
			//btnPageBox_1->setTitleText(UTEXT("拆分",1).c_str());
			btnPageBox_1->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height/2));
			btnPageBox_1->setTag(1);
			btnPageBox_1->setTagbyKey("1");
			btnPageBox_1->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_1);
			ParentNode_ItemEx->addChild(btnPageBox_1);


			Button *btnPageBox_2 = Button::create();
			btnPageBox_2->setTouchEnabled(true);
			btnPageBox_2->setSize(nTempSize);
			btnPageBox_2->setScale9Enabled(true);
			btnPageBox_2->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_2->setTitleFontSize(16);
			btnPageBox_2->setTitleText(translate(strCoreInfo["Btn_Used"].c_str()).c_str());
			//btnPageBox_2->setTitleText(UTEXT("使用",1).c_str());
			btnPageBox_2->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*1.5));
			btnPageBox_2->setTag(2);
			btnPageBox_2->setTagbyKey("2");
			btnPageBox_2->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_2);
			ParentNode_ItemEx->addChild(btnPageBox_2);

			Button *btnPageBox_3 = Button::create();
			btnPageBox_3->setTouchEnabled(true);
			btnPageBox_3->setSize(nTempSize);
			btnPageBox_3->setScale9Enabled(true);
			btnPageBox_3->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_3->setTitleFontSize(16);
			btnPageBox_3->setTitleText(translate(strCoreInfo["Btn_Fixed"].c_str()).c_str());	
			//btnPageBox_3->setTitleText(UTEXT("修理",1).c_str());
			btnPageBox_3->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*2.5));
			btnPageBox_3->setTag(3);
			btnPageBox_3->setTagbyKey("3");
			btnPageBox_3->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_3);
			ParentNode_ItemEx->addChild(btnPageBox_3);

			Button *btnPageBox_5 = Button::create();
			btnPageBox_5->setTouchEnabled(true);
			btnPageBox_5->setSize(nTempSize);
			btnPageBox_5->setScale9Enabled(true);
			btnPageBox_5->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_5->setTitleFontSize(16);
			btnPageBox_5->setTitleText(translate(strCoreInfo["Btn_Sell"].c_str()).c_str());
		//	btnPageBox_5->setTitleText(UTEXT("出售",1).c_str());
			btnPageBox_5->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*3.5));
			btnPageBox_5->setTag(5);
			btnPageBox_5->setTagbyKey("5");
			btnPageBox_5->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_5);
			ParentNode_ItemEx->addChild(btnPageBox_5);
		}
		break;
	case BTN_ITME_ZHUANGBEI:
		{
			btnPageBox_1 = Button::create();
			btnPageBox_1->setTouchEnabled(true);
			btnPageBox_1->setSize(nTempSize);
			btnPageBox_1->setScale9Enabled(true);
			btnPageBox_1->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_1->setTitleFontSize(16);
			btnPageBox_1->setTitleText(translate(strCoreInfo["Btn_Split"].c_str()).c_str());	
			//btnPageBox_1->setTitleText(UTEXT("拆分",1).c_str());
			btnPageBox_1->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height/2));
			btnPageBox_1->setTag(1);
			btnPageBox_1->setTagbyKey("1");
			btnPageBox_1->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_1);
			ParentNode_ItemEx->addChild(btnPageBox_1);


			Button *btnPageBox_2 = Button::create();
			btnPageBox_2->setTouchEnabled(true);
			btnPageBox_2->setSize(nTempSize);
			btnPageBox_2->setScale9Enabled(true);
			btnPageBox_2->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_2->setTitleFontSize(16);
			btnPageBox_2->setTitleText(translate(strCoreInfo["Btn_Used"].c_str()).c_str());
			//btnPageBox_2->setTitleText(UTEXT("使用",1).c_str());
			btnPageBox_2->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*1.5));
			btnPageBox_2->setTag(2);
			btnPageBox_2->setTagbyKey("2");
			btnPageBox_2->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_2);
			ParentNode_ItemEx->addChild(btnPageBox_2);

			Button *btnPageBox_6 = Button::create();
			btnPageBox_6->setTouchEnabled(true);
			btnPageBox_6->setSize(nTempSize);
			btnPageBox_6->setScale9Enabled(true);
			btnPageBox_6->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_6->setTitleFontSize(16);
			btnPageBox_6->setTitleText(translate(strCoreInfo["Btn_Selling"].c_str()).c_str());
			//btnPageBox_6->setTitleText(UTEXT("链接",1).c_str());
			btnPageBox_6->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*2.5));
			btnPageBox_6->setTag(6);
			btnPageBox_6->setTagbyKey("6");
			btnPageBox_6->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_6);
			ParentNode_ItemEx->addChild(btnPageBox_6);

		}
		break;
	case BTN_ITME_CHAT:
	case BTN_ITME_ZIMUDAI:
	case BTN_ITME_NONE:
	case BTN_ITME_BAOFU:
		{//包袱产生的按钮
			btnPageBox_1 = Button::create();
			btnPageBox_1->setTouchEnabled(true);
			btnPageBox_1->setSize(nTempSize);
			btnPageBox_1->setScale9Enabled(true);
			btnPageBox_1->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_1->setTitleFontSize(16);
			btnPageBox_1->setTitleText(translate(strCoreInfo["Btn_Split"].c_str()).c_str());	
		//	btnPageBox_1->setTitleText(UTEXT("拆分",1).c_str());
			btnPageBox_1->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height/2));
			btnPageBox_1->setTag(1);
			btnPageBox_1->setTagbyKey("1");
			btnPageBox_1->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_1);
			ParentNode_ItemEx->addChild(btnPageBox_1);

			Button *btnPageBox_2 = Button::create();
			btnPageBox_2->setTouchEnabled(true);
			btnPageBox_2->setSize(nTempSize);
			btnPageBox_2->setScale9Enabled(true);
			btnPageBox_2->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_2->setTitleFontSize(16);
			btnPageBox_2->setTitleText(translate(strCoreInfo["Btn_Used"].c_str()).c_str());
			//btnPageBox_2->setTitleText(UTEXT("使用",1).c_str());
			btnPageBox_2->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*1.5));
			btnPageBox_2->setTag(2);
			btnPageBox_2->setTagbyKey("2");
			btnPageBox_2->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_2);
			ParentNode_ItemEx->addChild(btnPageBox_2);

			Button *btnPageBox_4 = Button::create();
			btnPageBox_4->setTouchEnabled(true);
			btnPageBox_4->setSize(nTempSize);
			btnPageBox_4->setScale9Enabled(true);
			btnPageBox_4->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
			btnPageBox_4->setTitleFontSize(16);
			btnPageBox_4->setTitleText(translate(strCoreInfo["Btn_Throw"].c_str()).c_str());
			//btnPageBox_4->setTitleText(UTEXT("丢弃",1).c_str());
			btnPageBox_4->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*2.5));
			btnPageBox_4->setTag(4);
			btnPageBox_4->setTagbyKey("4");
			btnPageBox_4->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_4);
			ParentNode_ItemEx->addChild(btnPageBox_4);

			Button *btnPageBox_6 = Button::create();
			btnPageBox_6->setTouchEnabled(true);
			btnPageBox_6->setSize(nTempSize);
			btnPageBox_6->setScale9Enabled(true);
			btnPageBox_6->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_6->setTitleFontSize(16);
			btnPageBox_6->setTitleText(translate(strCoreInfo["Btn_Selling"].c_str()).c_str());
			//btnPageBox_6->setTitleText(UTEXT("链接",1).c_str());
			btnPageBox_6->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*3.5));
			btnPageBox_6->setTag(6);
			btnPageBox_6->setTagbyKey("6");
			btnPageBox_6->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_6);
			ParentNode_ItemEx->addChild(btnPageBox_6);

			Button *btnPageBox_8 = Button::create();
			btnPageBox_8->setTouchEnabled(true);
			btnPageBox_8->setSize(nTempSize);
			btnPageBox_8->setScale9Enabled(true);
			btnPageBox_8->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
			btnPageBox_8->setTitleFontSize(16);
			btnPageBox_8->setTitleText(translate(strCoreInfo["Btn_Decay"].c_str()).c_str());
			//btnPageBox_8->setTitleText(UTEXT("分解",1).c_str());
			btnPageBox_8->setPosition(ccp(1+nTempSize.width/2,m_size.height-nTempSize.height*4.5));
			btnPageBox_8->setTag(8);
			btnPageBox_8->setTagbyKey("8");
			btnPageBox_8->addTouchEventListener(this,toucheventselector(KuiBtnControl::touchBtnEvent_baofu));
			//m_pUiLayer->addChild(btnPageBox_8);
			ParentNode_ItemEx->addChild(btnPageBox_8);
		}
		break;
	default:
		break;
	}
}

void KuiBtnControl::touchBtnEvent_baofu(CCObject *pSender, TouchEventType type)
{
	//if (!pSender) return;
	//Node *nBtnNode = (Node *)pSender;


	if  (!g_pCoreShell || !g_GameWorld) 
    {
		_oneCe = false;
		m_ItemData=NULL;
		return;
     }

	_oneCe = true;

	char str[128] = { 0 };

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if  (!m_ItemData||m_ItemData->uId<=0)
			{
				_oneCe = false;
				//ccMessageBox_new("请选择一个物品!","提示");
					t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
				ccMessageBox_new(str, "", true);
				break;
			}

			if  (m_ItemData->uId<=0 || m_ItemData->uId>=MAX_ITEM)
			{
				_oneCe = false;
					t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
				ccMessageBox_new(str, "", true);
				
				//ccMessageBox_new("物品数据有误!","提示");
				break;
			}

			if (Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(m_ItemData->uId))
			{
				//ccMessageBox_new("该物品已经被锁定,不能操作!","",true);
				break;
			}

			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;

				if (g_pCoreShell->GetAutoplayid())	//获取挂机的状态
				{
					if (nTbtn->getTag() !=2 && nTbtn->getTag() != 3 && nTbtn->getTag() != 4 && nTbtn->getTag() != 6)
					{//丢弃 和 连接
						_oneCe = false;
						//ccMessageBox_new("挂机状态中,功能自动失效!");
	t_sprintf(str, "%s", translate(strCoreInfo["Item_Auto_Error"].c_str()).c_str());
						ccMessageBox_new(str, "", true);
						break;
					}
				}

				nTbtn->setTitleColor(Color3B::YELLOW);
				switch(nTbtn->getTag())
				{
				case 14:
					{//放置 纹钢 界面
						if  (nOpenUiState!=BTN_ITME_WEN)
						{
t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
					//		ccMessageBox_new("参数错误!","",true);
							break;
						}

						KUiPlayerGameTime	pInfo;
						memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						ZeroMemory(&pInfo, sizeof(pInfo));
						if (g_pCoreShell)
							g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
						unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int nBakChickTime = nTbtn->getCustomTag();
						//间隔２秒 双击
						if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
							return;

						nTbtn->setCustomTag(nCurChicktime);

						if (g_GameWorld)
						{
							if (!g_GameWorld->getPadCondition(m_ItemData->uId))
							{
								m_ItemData = NULL;
								break;
							}
						}

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre = m_ItemData->uGenre;
						Obj.Obj.uId = m_ItemData->uId;
						Obj.Region.h = m_ItemData->DataX;
						Obj.Region.v = m_ItemData->DataY;
						Obj.Region.Width = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer = UOC_ITEM_TAKE_WITH;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_NEW_CHANGE_ITEM, (long)(&Obj), room_dazao);
						m_ItemData = NULL;
					}
					break;
				case 13:
					{//放置 打造 界面
						if  (nOpenUiState!=BTN_ITME_COM)
						{
t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
						//	ccMessageBox_new("参数错误!","",true);
							break;
						}
						KUiPlayerGameTime	pInfo;
						memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						ZeroMemory(&pInfo,sizeof(pInfo));
						if (g_pCoreShell)
							g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
						unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int nBakChickTime = nTbtn->getCustomTag();
						//间隔２秒 双击
						if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
							return;

						nTbtn->setCustomTag(nCurChicktime);

						if (g_GameWorld)
						{
							if  (!g_GameWorld->getPadCondition(m_ItemData->uId))
							{
								m_ItemData=NULL;
								break;
							}
						}

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_NEW_CHANGE_ITEM,(long)(&Obj),room_dazao); 
						m_ItemData=NULL;
					}
					break;
				case 12:
					{//放置 give 界面

						if  (nOpenUiState!=BTN_ITME_GIVE)
						{
t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
						//	ccMessageBox_new("参数错误!","",true);
							break;
						}

						KUiPlayerGameTime	pInfo;
						memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						ZeroMemory(&pInfo,sizeof(pInfo));
						if (g_pCoreShell)
							g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
						unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int  nBakChickTime_=nTbtn->getCustomTag();
						if (nBakChickTime_>0 && nCurChicktime- nBakChickTime_ <=2)
						{//间隔２秒
							m_ItemData=NULL;
							break;
						}
						nTbtn->setCustomTag(nCurChicktime);

						//nBakChickTime = nCurChicktime;

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_NEW_CHANGE_ITEM,(long)(&Obj),room_give); 
						 m_ItemData=NULL;
					}
					break;
				case 1:
					{//拆分
					   if (Item[m_ItemData->uId].GetGenre()==0)
						{
							_oneCe = false;
							m_ItemData=NULL;
					//		ccMessageBox_new("该物品不能拆分!","提示");	
	t_sprintf(str, "%s", translate(strCoreInfo["Item_Split_Error"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
							break;
						}
					   KUiObjAtContRegion	Obj;
					   Obj.Obj.uGenre    = m_ItemData->uGenre;
					   Obj.Obj.uId       = m_ItemData->uId;
					   Obj.Region.h      = m_ItemData->DataX;
					   Obj.Region.v      = m_ItemData->DataY;
					   Obj.Region.Width  = m_ItemData->DataW;
					   Obj.Region.Height = m_ItemData->DataH;
					   Obj.eContainer    = UOC_ITEM_TAKE_WITH;

					   if (g_pCoreShell->OperationRequest(GOI_NPC_ITEM_BREAK,(unsigned long)(&Obj), 1))
					   {//拆分成功了,设置显示
						  char nKey[32];
						  t_sprintf(nKey,"item_%u_%d_%d",Item[Obj.Obj.uId].GetID(),Obj.Region.h,Obj.Region.v);

						  std::string nItemKey = nKey;
						  //sendItemInfoNode
						  if (m_callfun &&  m_callbackListener && sendItemInfoNode)
						  {
							  sendItemInfoNode->setTag(1); //设置为拆分
							  sendItemInfoNode->setCustomTag(Obj.Obj.uId);
							  sendItemInfoNode->setTagbyKey(nItemKey);
							  (m_callbackListener->*m_callfun)(sendItemInfoNode);
						  }
					   }
					}
					break;
				case 2:
					{//使用　
						UiSoundPlay_Game(GAME_SI_USE_ITEM);
						KUiPlayerGameTime	pInfo;
                        memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	                    ZeroMemory(&pInfo,sizeof(pInfo));
	                    if (g_pCoreShell)
		                   g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
	                    unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int  nBakChickTime_ = nTbtn->getCustomTag();
						if (nBakChickTime_ > 0 && nCurChicktime - nBakChickTime_ <= 2)
						{//间隔２秒
							_oneCe = false;
							break;
						}
						nTbtn->setCustomTag(nCurChicktime);

						/* if (Item[m_ItemData->uId].GetGenre()==item_equip && g_pCoreShell->GetAutoplayid())
						 {
							_oneCe = false;
							ccMessageBox_new("挂机中,禁止使用!","提示");
							m_ItemData=NULL;
							break;
						  }*/

	                     KUiObjAtContRegion	Obj;
	                     Obj.Obj.uGenre    = m_ItemData->uGenre;
	                     Obj.Obj.uId       = m_ItemData->uId;
	                     Obj.Region.h      = m_ItemData->DataX;
	                     Obj.Region.v      = m_ItemData->DataY;
	                     Obj.Region.Width  = m_ItemData->DataW;
	                     Obj.Region.Height = m_ItemData->DataH;
	                     Obj.eContainer    = UOC_ITEM_TAKE_WITH;
	                     if  (g_pCoreShell)
		                      g_pCoreShell->OperationRequest(GOI_USE_ITEM,(unsigned long)(&Obj),UOC_ITEM_TAKE_WITH);
						 m_ItemData=NULL;
					}

					break;
				case 3:
					{//修理
						if  (nOpenUiState!=BTN_ITME_SHOP)
						{
					t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
							//ccMessageBox_new("参数错误!","",true);
							break;
						}

					   if (Item[m_ItemData->uId].GetGenre()!=item_equip)
						{
						  _oneCe = false;
					//	  ccMessageBox_new("该物品不能修理!","提示");
t_sprintf(str, "%s", translate(strCoreInfo["Item_Fix_Error"].c_str()).c_str());
						  ccMessageBox_new(str, "", true);
						  break;
						}
						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_TRADE_NPC_REPAIR,(unsigned long)(&Obj),0);
					}

					break;
				case 4:
				{//丢弃
					if  (Item[m_ItemData->uId].GetTime()->bYear>0 || Item[m_ItemData->uId].GetIsBang())
					{
						m_ItemData=NULL;
						_oneCe = false;
					//	ccMessageBox_new("限时/邦定物品禁止丢弃!","提示");
t_sprintf(str, "%s", translate(strCoreInfo["Item_Throw_Error"].c_str()).c_str());
						ccMessageBox_new(str, "", true);
						break;
					}
					KUiPlayerGameTime	pInfo;
					memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
					ZeroMemory(&pInfo,sizeof(pInfo));
					if (g_pCoreShell)
						g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
					unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

					unsigned int  nBakChickTime_ = nTbtn->getCustomTag();
					if (nBakChickTime_ > 0 && nCurChicktime - nBakChickTime_ <= 2)
					{//间隔２秒
						_oneCe = false;
						break;
					}
					nTbtn->setCustomTag(nCurChicktime);

					bool isYes = false;
					if (g_pCoreShell && g_pCoreShell->GetAutoplayid())
						isYes = true;
					Player[CLIENT_PLAYER_INDEX].AutoAwayItem(Item[m_ItemData->uId].GetID(),isYes);
					m_ItemData=NULL;
				}
				break;
				case 5:
					{//出售
						if  (nOpenUiState!=BTN_ITME_SHOP)
						{
	t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
							//ccMessageBox_new("参数错误!","",true);
							break;
						}

						if  (Item[m_ItemData->uId].GetTime()->bYear>0 || Item[m_ItemData->uId].GetIsBang())
						{
							_oneCe = false;
						//	ccMessageBox_new("限时/邦定物品禁止出售!","提示");
t_sprintf(str, "%s", translate(strCoreInfo["Item_Sell_Error"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
							break;
						}

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						m_ItemData=NULL;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_TRADE_NPC_SELL,(unsigned long)(&Obj),0);

					}
					break;
				case 6:
					{//连接
						if  (Item[m_ItemData->uId].GetTime()->bYear>0 || Item[m_ItemData->uId].GetIsBang())
						{
							_oneCe = false;
						//	ccMessageBox_new("限时/邦定物品禁止出售!","提示");
	t_sprintf(str, "%s", translate(strCoreInfo["Item_Sell_Error"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
							break;
						}

						 if  (nlinkItemData.nItemDwIdx<=0) 
						 {
							// ccMessageBox_new("一次只能发布一个物品的买卖信息!","提示");
							 nlinkItemData.setID(Item[m_ItemData->uId].GetID());
							 nlinkItemData.setName(Item[m_ItemData->uId].GetName());
							 
							 if (Item[m_ItemData->uId].GetGenre()==item_equip)
							 {
								int k=7;
								switch (Item[m_ItemData->uId].getItemKind())
								{
								case 1:
									k = 5;//黄色 //mau vang
									break;
								case 2:
									k = 4;//蓝色 //mau xanh da troi
									break;
								case 3:
									k = 17;//紫色 //mau tim
									break;
								default:
									k = 1;//白色 //mau trang
									break;
								}
								 nlinkItemData.setColor(k);
							 }
							 else
								 nlinkItemData.setColor(7);

							  Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = Item[m_ItemData->uId].GetID();
						 }

						 char nTempStrVer[80];
						 ZeroMemory(nTempStrVer,sizeof(nTempStrVer));
						 t_sprintf(nTempStrVer,"<%s>",Item[m_ItemData->uId].GetName());
						 g_GameWorld->setInputMsg(nTempStrVer);
						  
					}
					break;
				case 7:
					{//储物
						if  (nOpenUiState!=BTN_ITME_SAVE)
						{
	t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
						//	ccMessageBox_new("参数错误!","",true);
							break;
						}

						KUiPlayerGameTime	pInfo;
	                    memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	                    ZeroMemory(&pInfo,sizeof(pInfo));
	                    if (g_pCoreShell)
		                    g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	                    unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int  nBakChickTime_ = nTbtn->getCustomTag();
						if (nBakChickTime_ > 0 && nCurChicktime - nBakChickTime_ <= 2)
						{//间隔２秒
							_oneCe = false;
							break;
						}
						nTbtn->setCustomTag(nCurChicktime);

		                KUiObjAtContRegion	Obj;
		                Obj.Obj.uGenre    = m_ItemData->uGenre;
		                Obj.Obj.uId       = m_ItemData->uId;
		                Obj.Region.h      = m_ItemData->DataX;
		                Obj.Region.v      = m_ItemData->DataY;
		                Obj.Region.Width  = m_ItemData->DataW;
		                Obj.Region.Height = m_ItemData->DataH;
		                Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						m_ItemData=NULL;
		               if (g_pCoreShell)
		                   g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_repository); 
					}
					break;
				case 8:
					{//分解
						if (Item[m_ItemData->uId].GetGenre()!=item_equip)
						{
	t_sprintf(str, "%s", translate(strCoreInfo["Item_Decay_Error_1"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
						//	ccMessageBox_new("该物品不能分解！","",true);
							break;
						}

						if  (!Item[m_ItemData->uId].getItemKind())
						{
	t_sprintf(str, "%s", translate(strCoreInfo["Item_Decay_Error_2"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
					//		ccMessageBox_new("白色装备不能分解！","",true);
							break;
						}

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						m_ItemData = NULL;

						if (g_pCoreShell)
						     g_pCoreShell->OperationRequest(GOI_ITEM_FENJIE,(unsigned long)(&Obj),-1);
					}
					break;
				case 9:
					{//扩一
						if  (nOpenUiState!=BTN_ITME_SAVE)
						{
	t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
						//	ccMessageBox_new("参数错误!","",true);
							break;
						}
						KUiPlayerGameTime	pInfo;
						memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						ZeroMemory(&pInfo,sizeof(pInfo));
						if (g_pCoreShell)
							g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

						unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int  nBakChickTime_ = nTbtn->getCustomTag();
						if (nBakChickTime_ > 0 && nCurChicktime - nBakChickTime_ <= 2)
						{//间隔２秒
							_oneCe = false;
							break;
						}
						nTbtn->setCustomTag(nCurChicktime);

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;

						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						m_ItemData=NULL;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_exbox1); 
					}
					break;
				case 10:
					{//扩2
						if  (nOpenUiState!=BTN_ITME_SAVE)
						{
	t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
					//		ccMessageBox_new("参数错误!","",true);
							break;
						}

						KUiPlayerGameTime	pInfo;
						memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						ZeroMemory(&pInfo,sizeof(pInfo));
						if (g_pCoreShell)
							g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

						unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int  nBakChickTime_ = nTbtn->getCustomTag();
						if (nBakChickTime_ > 0 && nCurChicktime - nBakChickTime_ <= 2)
						{//间隔２秒
							_oneCe = false;
							break;
						}
						nTbtn->setCustomTag(nCurChicktime);

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						m_ItemData=NULL;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_exbox2); 
					}
					break;
				case 11:
					{//扩3

						if  (nOpenUiState!=BTN_ITME_SAVE)
						{
	t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
							ccMessageBox_new(str, "", true);
					//		ccMessageBox_new("参数错误!","",true);
							break;
						}

						KUiPlayerGameTime	pInfo;
						memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						ZeroMemory(&pInfo,sizeof(pInfo));
						if (g_pCoreShell)
							g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

						unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

						unsigned int  nBakChickTime_ = nTbtn->getCustomTag();
						if (nBakChickTime_ > 0 && nCurChicktime - nBakChickTime_ <= 2)
						{//间隔２秒
							_oneCe = false;
							break;
						}
						nTbtn->setCustomTag(nCurChicktime);

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = m_ItemData->uGenre;
						Obj.Obj.uId       = m_ItemData->uId;
						Obj.Region.h      = m_ItemData->DataX;
						Obj.Region.v      = m_ItemData->DataY;
						Obj.Region.Width  = m_ItemData->DataW;
						Obj.Region.Height = m_ItemData->DataH;
						Obj.eContainer    = UOC_ITEM_TAKE_WITH;
						m_ItemData=NULL;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_exbox3); 
					}
					break;
				default:

					break;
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
				_oneCe = false;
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
void KuiBtnControl::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
}

//执行上层对象的回调函数，关闭弹出框
void KuiBtnControl::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void KuiBtnControl::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


CCRect KuiBtnControl::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	return rc;
}

void KuiBtnControl::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void KuiBtnControl::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling ||!__isCanMove) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

void    KuiBtnControl::setBtnPosition(CCPoint n_pos)
{
	  if  (ParentNode_ItemEx)
		  ParentNode_ItemEx->setPosition(n_pos);
}

//自定义从调用层移动
void KuiBtnControl::moveLayer(CCPoint n_location,CCPoint n_LocationInView)
{
	if (!m_bScrolling ||!__isCanMove) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(n_LocationInView));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

void KuiBtnControl::EndedLayer()
{
	if (!m_bScrolling) return;
	m_bScrolling = false;
}

//触摸函数ccTouchBegan，返回true
bool KuiBtnControl::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0,0,m_size.width,m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	return nTouchBool;
}

void    KuiBtnControl::UpItemData(KUiItemdObject *nItemData)
{
	if (ParentNode_ItemEx)
	{
		if (!nItemData)
			m_ItemData = NULL;
		else
		    m_ItemData = nItemData;
	}
		
}

void KuiBtnControl::update(float delta)
{

}
