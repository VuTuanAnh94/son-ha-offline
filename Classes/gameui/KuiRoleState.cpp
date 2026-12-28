#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../gamecore/KPlayer.h"
#include "../engine/CXmlStream.h"
#include "KuiRoleState.h"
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
#include "../gameui/KuiItemdesc.h"
#include "../gamecore/KSubWorldSet.h"
#include "../engine/CXmlStream.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

enum WAIT_OTHER_WND_OPER_PARAM
{
	UISTOREBOX_IS_AVATAR, 
};
// ---> 建立控件与UIEP_*以及可接纳物品的类型的对应关系
static struct UE_CTRL_MAP
{
	int				nPosition;
	const char*		pIniSection;
	int             nCellx;    //宽占用几个格子
	int             nCelly;    //高占用几个格子
	float           nOffsetX;  //在面板中的位置偏移固定的
	float           nOffsetY;  //在面板中的位置偏移固定的
}CtrlItemMap[R_ITEM_COUNT] =
{
	{ UIEP_HEAD,		"Cap"		,2,2,119,51},	//0装备-帽子
	{ UIEP_BODY,		"Cloth"		,2,3,119,111},	//1装备-衣服
    { UIEP_BELT,		"Sash"		,2,1,119,199},	//2装备-腰带
	{ UIEP_WEAPON,"Weapon"	,2,4,217,122 },	//3装备-武器
	{ UIEP_FOOT,		"Shoes"		,2,2,217,239},	//4装备-鞋子
	{ UIEP_CUFF,		"Bangle"	,1,2,46,95 },	//5装备-手镯
	{ UIEP_AMULET,"Necklace"	,2,1,218,83 },	//6装备-项链
    { UIEP_RING1,		"Ring1"		,1,1,46,153},	//7装备-戒指
    { UIEP_RING2,		"Ring2"		,1,1,46,183},	//8装备-戒指
	{ UIEP_PENDANT,	"Pendant"	,1,2,46,216 },	//9香囊或玉佩
	{ UIEP_HORSE,		"Horse"		,2,3,119,240},	//10装备-马
	{ UIEP_MASK,		"Mask"		,1,1,46,51},	        //11装备-面具
	{ UIEP_PIFENG,	    "Mantle"	,1,1,46,305},	//12披风
	{ UIEP_YINJIAN,		"Signet"	,1,1,213,297},	//13印鉴
	{ UIEP_SHIPING,	"Shipin"	,1,1,247,297},	//14饰品
};


/*
UIEP_HEAD = 0,		//头戴
UIEP_BODY = 1,		//身穿
UIEP_BELT  = 2,	//腰部
UIEP_WEAPON = 3,//武器
UIEP_FOOT = 4,	//靴子
UIEP_CUFF =5, //手镯或护腕
UIEP_AMULET=6, //项链
UIEP_RING1 = 7,	//戒子1
UIEP_RING2 = 8,	//戒子2
UIEP_PENDANT=9, //香囊或玉佩
UIEP_HORSE = 10,	//马匹
UIEP_MASK = 11,		//面具
UIEP_PIFENG=12,	    //披风
UIEP_YINJIAN=13,    //印鉴
UIEP_SHIPING=14,	//饰品
UIEP_COUNT,
*/

KuiRoleState::KuiRoleState()
{
	pRoleVipPer = NULL;
	nDownTime = 0;
	isOpen = false;
	__isCanMove =true;

	ItemBoxNode       = NULL;
	m_nMoney = 0;
	m_nXu = 0;
	m_nNumObjects = 0;
	m_StartPos.x=0;
	m_StartPos.y=0;
	m_descPadIsOpen =false;
	nIsOpenTxt=false;
	m_CurSelItemIndex = 0;
	for (int i=0;i<R_ITEM_COUNT;i++)
	    m_itemIndexBox[i]=0;

	m_ExeProcessSprite =NULL;
	_VipLevel=0;
	pRoleName=NULL;
	pRoleTitle=NULL;
	pRoleTitle_1=NULL;
	pFuYuan=NULL;
	pShenWang=NULL;
	pPaiMing=NULL;
	proelLevel = NULL;

	pLife=NULL;
	pMana=NULL;
	pTili=NULL;

	pSex=NULL;
	pExp=NULL;
	pLeftAct=NULL;
	pRigthAct=NULL;

	pMingZhong=NULL;
	pShanBi=NULL;
	pRunSpeed=NULL;
	pActpeed=NULL;
	pMicCount=NULL;

	pLiLiang=NULL;
	pWauGong=NULL;
	pNeiGong=NULL;
	pShenFa=NULL;

	pPuFang=NULL;
	pBingFang=NULL;
	pLeiFang=NULL;
	pHuoFang=NULL;
	pDuFang=NULL;

	pLucky=NULL;
	pPk=NULL;

	pZhuanSheng=NULL;
	pZhuanShengLevel=NULL;

	pRoleVip =NULL;
	liEditBox = NULL;
	waiEditBox= NULL;
	shenEditBox= NULL;
	neiEditBox= NULL;
	__RemainPoint = 0;
	m_bScrolling = false;

	btnPageBox_1= NULL;
	btnPageBox_2= NULL;
	btnPageBox_3= NULL;
	btnPageBox_4= NULL;
	btnPageBox_5= NULL;

	_curPage    = PAGE_KIND_SHUXING;
	_curMeridianPage = MERIDIAN_KIND_DANTIAN;
	//diff=CCPointMake(0,0);
	memset(&_curMeridian, 0, sizeof(KUiJinMaiDesc));
	ClearVal();
	zhenYuanLabel = NULL; //真元
	bingJiaLabel     = NULL;  //兵甲
	m_Count = 0;
	isOpenJinMai = false;

	isMove = false;
	handNode = NULL;
	_isTouchItem = false;
}

KuiRoleState::~KuiRoleState()
{
	isOpen = false;
	nVipInfo.Clear();
}

//创建确定弹出框
KuiRoleState * KuiRoleState::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiRoleState * popLayer = KuiRoleState::create();

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiRoleState::init()
{
	if ( !CCLayer::init() ){
		return false;
	}


	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	//添加模态背景  \Spr\UI3\状态与装备\角色信息底图.spr
	winSize = CCDirector::sharedDirector()->getWinSize();

	t_sprintf(nSprName, "%s", "\\Spr\\UI3\\状态与装备\\角色信息底图.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	CCSprite * spriteBox=NULL;

	if (!bgCur) return false;

	spriteBox = CCSprite::createWithTexture(bgCur);
	m_size     = spriteBox->getContentSize();
	ParentNode_Team= spriteBox;
	spriteBox->setPosition(ccp(origin.x+250,origin.y+visibleSize.height/2+30));
	this->addChild(spriteBox);
	//获得背景图片的大小
	m_origin_bak=m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	//-----------------------------------开始更新数据库
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_GENGXIN_CURDATA, 0, 0);
	//-----------------------------------
	return true;
}

void KuiRoleState::addDialogData()
{
	if  (!g_pCoreShell) return;

	m_pMainLayer = Layer::create();
	m_pMainLayer->setPosition(ccp(0,0));
	ParentNode_Team->addChild(m_pMainLayer);

	if  (nVipInfo.Load("\\settings\\rolevip\\rolevipsetting.txt"))
	    nIsOpenTxt=true;

	m_StartPos.x =24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =72;//+ITEM_CELL_SIZE/2;

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\UI3\\状态与装备\\分页.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_active = bgCur;
	
	//Size nTemS = bgCur->getContentSize();
	//bgCur->setContentSize(nTemS*0.8);

	float nTempFontSize =14;
	float nOffsetY = 45;
	float nOffsetScaleX = 1;

	btnPageBox_1 = Button::create();
	btnPageBox_1->setTouchEnabled(true);
	btnPageBox_1->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
	btnPageBox_1->setTitleFontSize(nTempFontSize);
	btnPageBox_1->setTitleText(translate(strCoreInfo["Label_Attribute"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_1->setPosition(ccp(check_btn_active->getContentSize().width*0.5+2,m_size.height-nOffsetY));
	btnPageBox_1->setTag(PAGE_KIND_SHUXING);
	btnPageBox_1->setTagbyKey("1");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	//btnPageBox_1->setScaleX(nOffsetScaleX);
	btnPageBox_1->addTouchEventListener(this,toucheventselector(KuiRoleState::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_1);


	btnPageBox_2 = Button::create();
	btnPageBox_2->setTouchEnabled(true);
	btnPageBox_2->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
	btnPageBox_2->setTitleFontSize(nTempFontSize);
	btnPageBox_2->setTitleText(translate(strCoreInfo["Label_Equipment"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_2->setPosition(ccp(check_btn_active->getContentSize().width*1.5+4,m_size.height-nOffsetY));
	btnPageBox_2->setTag(PAGE_KIND_ZHUANGBEI);
	btnPageBox_2->setTagbyKey("2");
	//btnPageBox_2->setScaleX(nOffsetScaleX);
	btnPageBox_2->addTouchEventListener(this,toucheventselector(KuiRoleState::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_2);


	btnPageBox_4 = Button::create();
	btnPageBox_4->setTouchEnabled(true);
	btnPageBox_4->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_4->setTitleFontSize(nTempFontSize);
	btnPageBox_4->setTitleText(translate(strCoreInfo["Label_Title"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_4->setPosition(ccp(check_btn_active->getContentSize().width*2.5 + 6, m_size.height - nOffsetY));
	btnPageBox_4->setTag(PAGE_KIND_TITILE);
	btnPageBox_4->setTagbyKey("4");
	//btnPageBox_4->setVisible(true);
	//btnPageBox_4->setScaleX(nOffsetScaleX);
	btnPageBox_4->addTouchEventListener(this, toucheventselector(KuiRoleState::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_4);


	btnPageBox_3 = Button::create();
	btnPageBox_3->setTouchEnabled(true);
	btnPageBox_3->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
	btnPageBox_3->setTitleFontSize(nTempFontSize);
	btnPageBox_3->setTitleText(translate(strCoreInfo["Label_Meridians"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_3->setPosition(ccp(check_btn_active->getContentSize().width*3.5+8,m_size.height-nOffsetY));
	btnPageBox_3->setTag(PAGE_KIND_JINGMAI);
	btnPageBox_3->setTagbyKey("3");
	//btnPageBox_3->setVisible(true);
	//btnPageBox_3->setScaleX(nOffsetScaleX);
	btnPageBox_3->addTouchEventListener(this,toucheventselector(KuiRoleState::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_3);

	if (!isOpenJinMai)
	{
		btnPageBox_3->setVisible(false);
		btnPageBox_3->setTouchEnabled(false);

		btnPageBox_4->setVisible(false);
		btnPageBox_4->setTouchEnabled(false);	
	}
		
	ccColor4B color      = ccc4(112, 128, 144,150);
	CCSize nPageSize    = CCSizeMake(m_size.width-35,m_size.height-63);
	CCPoint CCPointPage = CCPointMake(0,0);

	_PageLayer_1 = Layer::create();
	_PageLayer_1->setPosition(CCPointPage);
	//_PageLayer_1->setVisible(false);
	ParentNode_Team->addChild(_PageLayer_1);

	_PageLayer_2 = Layer::create();
	_PageLayer_2->setPosition(CCPointPage);
	ParentNode_Team->addChild(_PageLayer_2);

	//筋脉
	_PageLayer_3 = Layer::create();
	_PageLayer_3->setPosition(CCPointPage);

	if (!isOpenJinMai)
		_PageLayer_3->setVisible(false);

	ParentNode_Team->addChild(_PageLayer_3);

	//称号
	_PageLayer_4 = Layer::create();
	_PageLayer_4->setPosition(CCPointPage);
	ParentNode_Team->addChild(_PageLayer_4);
	if (!isOpenJinMai)
		_PageLayer_4->setVisible(false);

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\UI3\\状态与装备\\属性页面.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_a = CCSprite::createWithTexture(bgCur);
	pageSprite_a->setAnchorPoint(ccp(0,0));
	pageSprite_a->setPosition(ccp(2,27));
	_PageLayer_1->addChild(pageSprite_a,-1);


	CCSize _backSize;
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\UI3\\状态与装备\\装备页面(男).spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_b = CCSprite::createWithTexture(bgCur);

	_backSize = pageSprite_b->getContentSize();

	pageSprite_b->setAnchorPoint(ccp(0,0));
	pageSprite_b->setPosition(ccp(2,27));
	_PageLayer_2->addChild(pageSprite_b,-1);


	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui4\\主界面\\经脉系统\\经脉底.spr");  //\\Spr\\UI3\\状态与装备\\江湖评价页面.spr
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_c = CCSprite::createWithTexture(bgCur);
	CCSize _curSize = pageSprite_c->getContentSize();

	float offsetX = _backSize.width/_curSize.width;
	float offsetY = _backSize.height/_curSize.height;

	pageSprite_c->setScaleX(offsetX);
	pageSprite_c->setScaleY(offsetY);
	//_backSize
	pageSprite_c->setAnchorPoint(ccp(0,0));
	pageSprite_c->setPosition(ccp(2,26));
	_PageLayer_3->addChild(pageSprite_c,-1);


//-------------------------经脉 开始------------------------------
	float nOffsetY_ = 80;
	float nOffsetX_ = 25;
	float nTempY    = 30;

	CCSize nTempSize =CCSizeMake(80,30);

	m_pBtnLayer_3 = Layer::create();
	_PageLayer_3->addChild(m_pBtnLayer_3);

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\买卖\\新奇珍阁界面\\通用的二字标签.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_normal_ = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_active_ = bgCur;

	btnMeridian = Button::create();
	btnMeridian->setTouchEnabled(true);
	btnMeridian->setSize(nTempSize);
	btnMeridian->setScale9Enabled(true);
	btnMeridian->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian->setTitleFontSize(nTempFontSize);
	btnMeridian->setTitleText(translate(strCoreInfo["Label_Meridians_0"].c_str()).c_str());
	btnMeridian->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_));
	btnMeridian->setTag(MERIDIAN_KIND_DANTIAN);
	btnMeridian->setTagbyKey("1");
	btnMeridian->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	m_pBtnLayer_3->addChild(btnMeridian);



	btnMeridian_0 = Button::create();
	btnMeridian_0->setTouchEnabled(true);
	btnMeridian_0->setSize(nTempSize);
	btnMeridian_0->setScale9Enabled(true);
	btnMeridian_0->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_0->setTitleFontSize(nTempFontSize);
	btnMeridian_0->setTitleText(translate(strCoreInfo["Label_Meridians_1"].c_str()).c_str());
	btnMeridian_0->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY));
	btnMeridian_0->setTag(MERIDIAN_KIND_DUMAI);
	btnMeridian_0->setTagbyKey("1");
	btnMeridian_0->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	m_pBtnLayer_3->addChild(btnMeridian_0);


	btnMeridian_1 = Button::create();
	btnMeridian_1->setTouchEnabled(true);
	btnMeridian_1->setSize(nTempSize);
	btnMeridian_1->setScale9Enabled(true);
	btnMeridian_1->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_1->setTitleFontSize(nTempFontSize);
	btnMeridian_1->setTitleText(translate(strCoreInfo["Label_Meridians_2"].c_str()).c_str());
	btnMeridian_1->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY*2));
	btnMeridian_1->setTag(MERIDIAN_KIND_RENMAI);
	btnMeridian_1->setTagbyKey("2");
	btnMeridian_1->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	m_pBtnLayer_3->addChild(btnMeridian_1);


	btnMeridian_2 = Button::create();
	btnMeridian_2->setTouchEnabled(true);
	btnMeridian_2->setSize(nTempSize);
	btnMeridian_2->setScale9Enabled(true);
	btnMeridian_2->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_2->setTitleFontSize(nTempFontSize);
	btnMeridian_2->setTitleText(translate(strCoreInfo["Label_Meridians_3"].c_str()).c_str());
	btnMeridian_2->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY*3));
	btnMeridian_2->setTag(MERIDIAN_KIND_CHONGMAI);
	btnMeridian_2->setTagbyKey("3");
	btnMeridian_2->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	m_pBtnLayer_3->addChild(btnMeridian_2);
	

	btnMeridian_3 = Button::create();
	btnMeridian_3->setTouchEnabled(true);
	btnMeridian_3->setSize(nTempSize);
	btnMeridian_3->setScale9Enabled(true);
	btnMeridian_3->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_3->setTitleFontSize(nTempFontSize);
	btnMeridian_3->setTitleText(translate(strCoreInfo["Label_Meridians_4"].c_str()).c_str());
	btnMeridian_3->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY*4));
	btnMeridian_3->setTag(MERIDIAN_KIND_DAIMAI);
	btnMeridian_3->setTagbyKey("4");
	btnMeridian_3->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	//m_pBtnLayer_3->addChild(btnMeridian_3);
	m_pBtnLayer_3->addChild(btnMeridian_3);

	btnMeridian_4 = Button::create();
	btnMeridian_4->setTouchEnabled(true);
	btnMeridian_4->setSize(nTempSize);
	btnMeridian_4->setScale9Enabled(true);
	btnMeridian_4->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_4->setTitleFontSize(nTempFontSize);
	btnMeridian_4->setTitleText(translate(strCoreInfo["Label_Meridians_5"].c_str()).c_str());
	btnMeridian_4->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY*5));
	btnMeridian_4->setTag(MERIDIAN_KIND_YINWEIMAI);
	btnMeridian_4->setTagbyKey("5");
	btnMeridian_4->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	//m_pBtnLayer_3->addChild(btnMeridian_4);
	m_pBtnLayer_3->addChild(btnMeridian_4);

	btnMeridian_5 = Button::create();
	btnMeridian_5->setTouchEnabled(true);
	btnMeridian_5->setSize(nTempSize);
	btnMeridian_5->setScale9Enabled(true);
	btnMeridian_5->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_5->setTitleFontSize(nTempFontSize);
	btnMeridian_5->setTitleText(translate(strCoreInfo["Label_Meridians_6"].c_str()).c_str());
	btnMeridian_5->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY*6));
	btnMeridian_5->setTag(MERIDIAN_KIND_YANGWEIMAI);
	btnMeridian_5->setTagbyKey("6");
	btnMeridian_5->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	//m_pBtnLayer_3->addChild(btnMeridian_5);
	m_pBtnLayer_3->addChild(btnMeridian_5);

	btnMeridian_6 = Button::create();
	btnMeridian_6->setTouchEnabled(true);
	btnMeridian_6->setSize(nTempSize);
	btnMeridian_6->setScale9Enabled(true);
	btnMeridian_6->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_6->setTitleFontSize(nTempFontSize);
	btnMeridian_6->setTitleText(translate(strCoreInfo["Label_Meridians_7"].c_str()).c_str());
	btnMeridian_6->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY*7));
	btnMeridian_6->setTag(MERIDIAN_KIND_YINQIAOMAI);
	btnMeridian_6->setTagbyKey("7");
	btnMeridian_6->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	//m_pBtnLayer_3->addChild(btnMeridian_6);
	m_pBtnLayer_3->addChild(btnMeridian_6);

	btnMeridian_7 = Button::create();
	btnMeridian_7->setTouchEnabled(true);
	btnMeridian_7->setSize(nTempSize);
	btnMeridian_7->setScale9Enabled(true);
	btnMeridian_7->loadTexturesByData(check_btn_normal_,check_btn_active_,check_btn_normal_);
	btnMeridian_7->setTitleFontSize(nTempFontSize);
	btnMeridian_7->setTitleText(translate(strCoreInfo["Label_Meridians_8"].c_str()).c_str());
	btnMeridian_7->setPosition(ccp(check_btn_active_->getContentSize().width*0.5+nOffsetX_,m_size.height-nOffsetY_-nTempY*8));
	btnMeridian_7->setTag(MERIDIAN_KIND_YANGQIAOMAI);
	btnMeridian_7->setTagbyKey("8");
	btnMeridian_7->addTouchEventListener(this,toucheventselector(KuiRoleState::touchMeridianBtnEvent));
	//m_pBtnLayer_3->addChild(btnMeridian_7);
	m_pBtnLayer_3->addChild(btnMeridian_7);

	KIniFile MeridianIni;
	MeridianIni.Load("\\ui\\ui3\\玩家装备与人物状态_经脉.ini");
	 
	//CCMenuItemImage *pPointItem[8];
	t_sprintf(nSprName, "%s", "\\Spr\\Ui4\\主界面\\经脉系统\\经脉点.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	int i;
	CCTexture2D *pPoint = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (pPoint)
	{//打坐按钮
		ccColor3B ccNameColor = {218,255,165};
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//这个市用来标记缓存的 不需要转换编码
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		for (i=0;i<MAX_MERIDIAN_PIONT_DAN;i++)
		{
			pPointItem_Dan[i].nPointItem = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pDisabledTexture,
				pDisabledTexture,this,menu_selector(KuiRoleState::pointCallback_dan));
			pPointItem_Dan[i].nPointItem->setScale(2.0,2.0);
			pPointItem_Dan[i].nPointItem->setTag(i+1);
			char nKey[84];
			t_sprintf(nKey,"imgBreathPoint_%d",i);
			int nLeftPos=0,nTopPos=0;
			MeridianIni.GetInteger(nKey,"Left",0,&nLeftPos);
			MeridianIni.GetInteger(nKey,"Top",0,&nTopPos);
			pPointItem_Dan[i].nPointItem->setPosition(ccp(nLeftPos+30 ,nTopPos+140));
		}

		pcontrolMenu_DanTian = CCMenu::create(pPointItem_Dan[0].nPointItem,pPointItem_Dan[1].nPointItem,pPointItem_Dan[2].nPointItem,pPointItem_Dan[3].nPointItem,pPointItem_Dan[4].nPointItem,pPointItem_Dan[5].nPointItem,pPointItem_Dan[6].nPointItem,pPointItem_Dan[7].nPointItem,NULL); //maxMapConfirm,
		pcontrolMenu_DanTian->setisCheckBox(true);
		pcontrolMenu_DanTian->setPosition(ccp(0,0));
		_PageLayer_3->addChild(pcontrolMenu_DanTian);

		if (pcontrolMenu_DanTian)
		{
			pcontrolMenu_DanTian->setTouchEnabled(false);
			pcontrolMenu_DanTian->setVisible(false);
		}

		for (i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
		{//筋脉点
		    pPointItem_Meridian[i].nPointItem = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pDisabledTexture,
				pDisabledTexture,this,menu_selector(KuiRoleState::pointCallback_Meridian));
			//pPointItem_Meridian[i].nPointItem->setScale(2.0,2.0);
			pPointItem_Meridian[i].nPointItem->setTag(i+1);
			//pPointItem_Meridian[i].nPointItem->setTagbyKey("box");
		}

		pcontrolMenu_Meridian = CCMenu::create(pPointItem_Meridian[0].nPointItem,pPointItem_Meridian[1].nPointItem,pPointItem_Meridian[2].nPointItem,pPointItem_Meridian[3].nPointItem,pPointItem_Meridian[4].nPointItem,pPointItem_Meridian[5].nPointItem,pPointItem_Meridian[6].nPointItem,pPointItem_Meridian[7].nPointItem,\
			pPointItem_Meridian[8].nPointItem,pPointItem_Meridian[9].nPointItem,pPointItem_Meridian[10].nPointItem,pPointItem_Meridian[11].nPointItem,pPointItem_Meridian[12].nPointItem,pPointItem_Meridian[13].nPointItem,pPointItem_Meridian[14].nPointItem,pPointItem_Meridian[15].nPointItem,NULL); //maxMapConfirm,
		//pcontrolMenu_Meridian->setisCheckBox(true);
		pcontrolMenu_Meridian->setPosition(ccp(0,0));
		pcontrolMenu_Meridian->setVisible(false);
		pcontrolMenu_Meridian->setTouchEnabled(false);
		_PageLayer_3->addChild(pcontrolMenu_Meridian);

		for (i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
		{//筋脉文字
			pPointItem_Meridian[i].nFontItem = CCMenuItemFont::create("font",this,menu_selector(KuiRoleState::pointCallback_Meridian_Font));
			pPointItem_Meridian[i].nFontItem->setFontName(_language_FontPath);
			
			pPointItem_Meridian[i].nFontItem->setTag(i+1);
			pPointItem_Meridian[i].nFontItem->setTextColor(ccNameColor);
			pPointItem_Meridian[i].nFontItem->setFontSizeObj(14);
			//pPointItem_Meridian[i].nFontItem->setTagbyKey("box");
			//CCSize _iTenSize = senNameItem->getTextSize();
			//senNameItem->setTextColor(ccNameColor); //ccNameColor
			//senNameItem->setFontSizeObj(_fontSize);
			//senNameItem->setPositionX(_iTenSize.width/2);
			//senNameItem->setPositionY(_fontSize/2);
		}
		pcontrolMenu_Meridian_Font = CCMenu::create(pPointItem_Meridian[0].nFontItem,pPointItem_Meridian[1].nFontItem,pPointItem_Meridian[2].nFontItem,pPointItem_Meridian[3].nFontItem,pPointItem_Meridian[4].nFontItem,pPointItem_Meridian[5].nFontItem,pPointItem_Meridian[6].nFontItem,pPointItem_Meridian[7].nFontItem,\
			pPointItem_Meridian[8].nFontItem,pPointItem_Meridian[9].nFontItem,pPointItem_Meridian[10].nFontItem,pPointItem_Meridian[11].nFontItem,pPointItem_Meridian[12].nFontItem,pPointItem_Meridian[13].nFontItem,pPointItem_Meridian[14].nFontItem,pPointItem_Meridian[15].nFontItem,NULL); //maxMapConfirm,
		//pcontrolMenu_Meridian_Font->setisCheckBox(true);
		pcontrolMenu_Meridian_Font->setPosition(ccp(0,0));
		pcontrolMenu_Meridian_Font->setVisible(false);
		pcontrolMenu_Meridian_Font->setTouchEnabled(false);
		_PageLayer_3->addChild(pcontrolMenu_Meridian_Font);

		
	}
	MeridianIni.Clear();

	float nfontsize = 12;

	char str[128];

	t_sprintf(str, "%s %d", translate(strCoreInfo["Label_Role_Money"].c_str()).c_str(), 0);

	zhenYuanLabel =Label::createWithTTF(str, _language_FontPath, nfontsize); //真元
	zhenYuanLabel->setAnchorPoint(ccp(0, 0));
	zhenYuanLabel->setPosition(ccp(20, 50));
	_PageLayer_3->addChild(zhenYuanLabel);

	t_sprintf(str, "%s %d", translate(strCoreInfo["Label_Role_Present_Weapon"].c_str()).c_str(), 0);

	bingJiaLabel = Label::createWithTTF(str, _language_FontPath, nfontsize); //兵甲
	bingJiaLabel->setAnchorPoint(ccp(0, 0));
	bingJiaLabel->setPosition(ccp(20,30));
	_PageLayer_3->addChild(bingJiaLabel);

	setMeridianLevelInfo(MERIDIAN_KIND_DANTIAN);
	//增加经脉控制菜单
	//KUiJinMaiLevel DJmai;
	//memset(&DJmai, 0, sizeof(KUiJinMaiLevel));
	//if (g_pCoreShell)
	//	g_pCoreShell->GetGameData(GDI_JMLEVEL_INFO, (unsigned long)&DJmai, MERIDIAN_KIND_DANTIAN);
	//m_IsDone[MERIDIAN_KIND_DANTIAN] = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[0]; //0
	//m_Level1 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[1]; //1
	//m_Level2 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[2]; //2
	//m_Level3 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[3];//3
	//m_Level4 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[4];//4
	//m_Level5 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[5];//5
	//m_Level6 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[6];
	//m_Level7 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[7];
	//m_Level8 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[8];
	//m_Level9 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[9];
	//m_Level10 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[10];
	//m_Level11 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[11];
	//m_Level12 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN).nLeVel[12];
	//m_Level13 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[13];
	//m_Level14 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[14];
	//m_Level15 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[15];
	//m_Level16 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[16];
	//m_Level17 = (DJmai.nJinMai[MERIDIAN_KIND_DANTIAN]).nLeVel[17];
	
	//-------------------------经脉 结束------------------------------

	//ccColor4B color = ccc4(112, 128, 144, 150);
	//colorLayer = CCLayerColor::create(color);//颜色层
	//colorLayer->setPosition(CCPointMake(0,0));
	//colorLayer->setContentSize(CCSizeMake(0,0));  //设置和窗口的大小
	//ParentNode_Team->addChild(colorLayer,1000);


	//创建一个动作 改变精灵颜色
	//red = CCTintBy::create(0.2,0,-255,-255);//持续时间+颜色 
	//red->retain();

	
	float nScale = nfontsize/16;
	//开始创建文本信息

	t_sprintf(str, "%s %d", translate(strCoreInfo["Label_Role_Temp"].c_str()).c_str(), 1);

	pRoleName = LabelTTF::create(str, _language_FontPath, nfontsize);//Arial
	pRoleName->setAnchorPoint(ccp(0,0));
	pRoleName->setPosition(ccp(150,m_size.height/2+142));
	_PageLayer_1->addChild(pRoleName);

	t_sprintf(str, "%s %d", translate(strCoreInfo["Label_Role_Temp"].c_str()).c_str(), 2);

	pRoleTitle = LabelTTF::create(str, _language_FontPath, nfontsize);   //Arial
	pRoleTitle->setAnchorPoint(ccp(0,0));
	pRoleTitle->setPosition(ccp(150,m_size.height/2+124));
	pRoleTitle->setColor(Color3B::GREEN);
	_PageLayer_1->addChild(pRoleTitle);

	t_sprintf(str, "%s %d", translate(strCoreInfo["Label_Role_Temp"].c_str()).c_str(), 3);

	pRoleTitle_1 = LabelTTF::create(str, _language_FontPath,nfontsize);   //Arial
	pRoleTitle_1->setAnchorPoint(ccp(0,0));
	pRoleTitle_1->setPosition(ccp(360,m_size.height/2+140));
	_PageLayer_1->addChild(pRoleTitle_1);

	pFuYuan   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pFuYuan->setAnchorPoint(ccp(0,0));
	pFuYuan->setPosition(ccp(150,m_size.height/2+107));
	pFuYuan->setScale(nScale);
	_PageLayer_1->addChild(pFuYuan);

	pShenWang   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pShenWang->setAnchorPoint(ccp(0,0));
	pShenWang->setPosition(ccp(270,m_size.height/2+107));
	pShenWang->setScale(nScale);
	_PageLayer_1->addChild(pShenWang);

	proelLevel   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	proelLevel->setAnchorPoint(ccp(0,0));
	proelLevel->setPosition(ccp(150,m_size.height/2+91));
	proelLevel->setScale(nScale);
	_PageLayer_1->addChild(proelLevel);

	//pPaiMing   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pRoleName = LabelTTF::create(str, _language_FontPath, nfontsize);//Arial //fix by tuanln
	pPaiMing->setAnchorPoint(ccp(0,0));
	pPaiMing->setPosition(ccp(270,m_size.height/2+91));
	pPaiMing->setScale(nScale);
	_PageLayer_1->addChild(pPaiMing);

	pLife   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pLife->setAnchorPoint(ccp(0,0));
	pLife->setScale(nScale);
	pLife->setPosition(ccp(75,m_size.height/2-2));
	_PageLayer_1->addChild(pLife);

	pMana   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pMana->setAnchorPoint(ccp(0,0));
	pMana->setScale(nScale);
	pMana->setPosition(ccp(75,m_size.height/2-18));
	_PageLayer_1->addChild(pMana);

	pTili   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pTili->setAnchorPoint(ccp(0,0));
	pTili->setScale(nScale);
	pTili->setPosition(ccp(75,m_size.height/2-16*2));
	_PageLayer_1->addChild(pTili);

	pSex = LabelTTF::create("sex", _language_FontPath, 12);   //Arial
	pSex->setAnchorPoint(ccp(0,0));
	pSex->setPosition(ccp(75,m_size.height/2-16*3+2));
	_PageLayer_1->addChild(pSex);

	pExp   = CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
	pExp->setAnchorPoint(ccp(0,0));
	pExp->setPosition(ccp(95,m_size.height/2-16*4));
	pExp->setScale(nScale);
	_PageLayer_1->addChild(pExp);

	pLeftAct   = CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
	pLeftAct->setAnchorPoint(ccp(0,0));
	pLeftAct->setPosition(ccp(95,m_size.height/2-16*5));
	pLeftAct->setScale(nScale);
	_PageLayer_1->addChild(pLeftAct);

	pRigthAct   = CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
	pRigthAct->setAnchorPoint(ccp(0,0));
	pRigthAct->setPosition(ccp(95,m_size.height/2-16*6));
	pRigthAct->setScale(nScale);
	_PageLayer_1->addChild(pRigthAct);

	pMingZhong   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pMingZhong->setAnchorPoint(ccp(0,0));
	pMingZhong->setPosition(ccp(75,m_size.height/2-16*7));
	pMingZhong->setScale(nScale);
	_PageLayer_1->addChild(pMingZhong);

	pShanBi   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pShanBi->setAnchorPoint(ccp(0,0));
	pShanBi->setPosition(ccp(75,m_size.height/2-16*8+1));
	pShanBi->setScale(nScale);
	_PageLayer_1->addChild(pShanBi);

	pRunSpeed   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pRunSpeed->setAnchorPoint(ccp(0,0));
	pRunSpeed->setPosition(ccp(75,m_size.height/2-16*9+1));
	pRunSpeed->setScale(nScale);
	_PageLayer_1->addChild(pRunSpeed);

	pActpeed   = CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
	pActpeed->setAnchorPoint(ccp(0,0));
	pActpeed->setPosition(ccp(75,m_size.height/2-16*10+3));
	pActpeed->setScale(nScale);
	_PageLayer_1->addChild(pActpeed);

	pMicCount   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pMicCount->setAnchorPoint(ccp(0,0));
	pMicCount->setColor(Color3B::YELLOW);
	pMicCount->setPosition(ccp(75,m_size.height/2-16*11));
	_PageLayer_1->addChild(pMicCount);

	pLiLiang   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pLiLiang->setAnchorPoint(ccp(0,0));
	pLiLiang->setPosition(ccp(75*3+16,m_size.height/2-2));
	pLiLiang->setScale(nScale);
	_PageLayer_1->addChild(pLiLiang);

	pWauGong   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pWauGong->setAnchorPoint(ccp(0,0));
	pWauGong->setPosition(ccp(75*3+16,m_size.height/2-18));
	pWauGong->setScale(nScale);
	_PageLayer_1->addChild(pWauGong);

	pShenFa   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pShenFa->setAnchorPoint(ccp(0,0));
	pShenFa->setPosition(ccp(75*3+16,m_size.height/2-16*2-2));
	pShenFa->setScale(nScale);
	_PageLayer_1->addChild(pShenFa);

	pNeiGong   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pNeiGong->setAnchorPoint(ccp(0,0));
	pNeiGong->setPosition(ccp(75*3+16,m_size.height/2-16*3-2));
	pNeiGong->setScale(nScale);
	_PageLayer_1->addChild(pNeiGong);
	
	pPuFang   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pPuFang->setAnchorPoint(ccp(0,0));
	pPuFang->setPosition(ccp(75*3+16,m_size.height/2-16*7));
	pPuFang->setScale(nScale);
	_PageLayer_1->addChild(pPuFang);

	pBingFang   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pBingFang->setAnchorPoint(ccp(0,0));
	pBingFang->setPosition(ccp(75*3+16,m_size.height/2-16*8+1));
	pBingFang->setScale(nScale);
	_PageLayer_1->addChild(pBingFang);

	pLeiFang   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pLeiFang->setAnchorPoint(ccp(0,0));
	pLeiFang->setPosition(ccp(75*3+16,m_size.height/2-16*9+1));
	pLeiFang->setScale(nScale);
	_PageLayer_1->addChild(pLeiFang);

	pHuoFang   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pHuoFang->setAnchorPoint(ccp(0,0));
	pHuoFang->setPosition(ccp(75*3+16,m_size.height/2-16*10+3));
	pHuoFang->setScale(nScale);
	_PageLayer_1->addChild(pHuoFang);

	pDuFang   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pDuFang->setAnchorPoint(ccp(0,0));
	pDuFang->setPosition(ccp(75*3+16,m_size.height/2-16*11+3));
	pDuFang->setScale(nScale);
	_PageLayer_1->addChild(pDuFang);

	pLucky   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pLucky->setAnchorPoint(ccp(0,0));
	pLucky->setPosition(ccp(0,0));
	pLucky->setScale(nScale);
	_PageLayer_1->addChild(pLucky);

	pPk   = CCLabelBMFont::create("0",UI_GAME_FONT_NUMBER);
	pPk->setAnchorPoint(ccp(0,0));
	pPk->setPosition(ccp(m_size.width-55,m_size.height/2+138));
	_PageLayer_2->addChild(pPk);

	pZhuanSheng = LabelTTF::create(translate(strCoreInfo["Label_Role_Reborn_Nums"].c_str()).c_str(), _language_FontPath, 12);   //Arial
	pZhuanSheng->setAnchorPoint(ccp(0,0));
	pZhuanSheng->setPosition(ccp(m_size.width-100,m_size.height/2+124));
	_PageLayer_2->addChild(pZhuanSheng);

	pZhuanShengLevel = LabelTTF::create(translate(strCoreInfo["Label_Role_Reborn_Level"].c_str()).c_str(), _language_FontPath, 12);   //Arial
	pZhuanShengLevel->setAnchorPoint(ccp(0,0));
	pZhuanShengLevel->setPosition(ccp(m_size.width-100,m_size.height/2+108));
	_PageLayer_2->addChild(pZhuanShengLevel);


	//手上的节点
	handNode = CCSprite::create(); //"64x64.png"
	handNode->setContentSize(Size(32, 64));
	handNode->setAnchorPoint(Vec2(0, 0));
	handNode->setPosition(Vec2(0, 0));
	handNode->setVisible(false);
	_PageLayer_2->addChild(handNode, 500);

	//VIP
	t_sprintf(str, "%s %d", translate(strCoreInfo["Label_Role_VIP"].c_str()).c_str(), 0);
	pRoleVip = LabelTTF::create(str, _language_FontPath, nfontsize);   //Arial
	pRoleVip->setAnchorPoint(ccp(0,0));
	pRoleVip->setPosition(ccp(30,m_size.height/2+50));
	pRoleVip->setColor(Color3B::YELLOW);
	//pRoleVip->setVisible(false); //隐藏起来
	_PageLayer_1->addChild(pRoleVip);

	//char nSprName[128]={0};
	//int m_nWidth,m_nHeight,nFrams;
	//CCTexture2D *bgCur = NULL;
	//SPRFRAMSINFO nSprInfo;
	//ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	//\\spr\\Ui3\\activityguide\\progressbar.spr \\Spr\\Ui3\\主界面\\生命条.spr
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\内力条.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);

	if (bgCur)
	{
		m_ExeProcessSprite=CCSprite::createWithTexture(bgCur);
		m_ExeProcessSprite->setColor(Color3B::GREEN);
		m_ExeProcessSprite->setAnchorPoint(ccp(0,0));
		m_ExeProcessSprite->setPosition(ccp(15,m_size.height/2+30));
		m_ExeProcessSprite->setScaleX(0);
		_PageLayer_1->addChild(m_ExeProcessSprite,2);
		//	t_sprintf(nTempStr, "%%%0.0f",100 * nTempScalX);
		pRoleVipPer = Label::createWithTTF("%0", _language_FontPath, nfontsize);
		pRoleVipPer->enableOutline(ccColor4B::BLACK, 1);
		pRoleVipPer->setPosition(ccp(15+ m_ExeProcessSprite->getContentSize().width/2, m_size.height / 2 + 30+ m_ExeProcessSprite->getContentSize().height / 2));
		_PageLayer_1->addChild(pRoleVipPer,3);
	}

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\progressbarback.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	
	if (bgCur)
	{
		ImageView* ProcessBg=ImageView::create();
		ProcessBg->loadTextureByData(bgCur);
		ProcessBg->setAnchorPoint(ccp(0,0));
		ProcessBg->setPosition(ccp(15,m_size.height/2+30));
		ProcessBg->setScaleX(0.35);
		_PageLayer_1->addChild(ProcessBg,1);
	}

	ui::Scale9Sprite *lipBg = ui::Scale9Sprite::create("ui/editbg.png");  //"boxgb.png"
	lipBg->setOpacity(125);
	const ccColor3B nfcolor ={255,255,255};
	liEditBox = ui::EditBox::create(CCSize(55,24),lipBg);
	if (liEditBox)
	{
		//liEditBox->setText("0");
		liEditBox->setPlaceHolder(translate(strCoreInfo["ROLE_STATE_STRENGTH"].c_str()).c_str());
		liEditBox->setFontColor(nfcolor);
		liEditBox->setFontName(_language_FontPath.c_str());
		liEditBox->setFontSize(16);
		liEditBox->setMaxLength(4);
		liEditBox->setPosition(ccp(155,m_size.height/2+70));
		liEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		liEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		_PageLayer_1->addChild(liEditBox,1);
	}
	ui::Scale9Sprite *waipBg = ui::Scale9Sprite::create("ui/editbg.png");  //"boxgb.png"
	waipBg->setOpacity(125);
	waiEditBox = ui::EditBox::create(CCSize(55,24),waipBg);
	if (waiEditBox)
	{
		//waiEditBox->setText("0");
		waiEditBox->setPlaceHolder(translate(strCoreInfo["ROLE_STATE_VITALITY"].c_str()).c_str());
		waiEditBox->setFontColor(nfcolor);
		waiEditBox->setFontName(_language_FontPath.c_str());
		waiEditBox->setFontSize(16);
		waiEditBox->setMaxLength(4);
		waiEditBox->setPosition(ccp(155,m_size.height/2+40));
		waiEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		waiEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		_PageLayer_1->addChild(waiEditBox,1);
	}
	ui::Scale9Sprite *shenBg = ui::Scale9Sprite::create("ui/editbg.png");  //"boxgb.png"
	shenBg->setOpacity(125);
	shenEditBox = ui::EditBox::create(CCSize(55,24),shenBg);
	if (shenEditBox)
	{
		//shenEditBox->setText("0");
		shenEditBox->setPlaceHolder(translate(strCoreInfo["ROLE_STATE_DEXTERIT"].c_str()).c_str());
		shenEditBox->setFontColor(nfcolor);
		shenEditBox->setFontName(_language_FontPath.c_str());
		shenEditBox->setFontSize(16);
		shenEditBox->setMaxLength(4);
		shenEditBox->setPosition(ccp(235,m_size.height/2+70));
		shenEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		shenEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		_PageLayer_1->addChild(shenEditBox,1);
	}
	ui::Scale9Sprite *neiBg = ui::Scale9Sprite::create("ui/editbg.png");  //"boxgb.png"
	neiBg->setOpacity(125);
	neiEditBox = ui::EditBox::create(CCSize(55,24),neiBg);
	if (neiEditBox)
	{
		//neiEditBox->setText("0");
		neiEditBox->setPlaceHolder(translate(strCoreInfo["ROLE_STATE_ENERGY"].c_str()).c_str());
		neiEditBox->setFontColor(nfcolor);
		neiEditBox->setFontName(_language_FontPath.c_str());
		neiEditBox->setFontSize(16);
		neiEditBox->setMaxLength(4);
		neiEditBox->setPosition(ccp(235,m_size.height/2+40));
		neiEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		neiEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		_PageLayer_1->addChild(neiEditBox,1);
	}
	UpdateBaseData();

	_PageLayer_1->setVisible(true);
	_PageLayer_2->setVisible(false);
	_PageLayer_3->setVisible(false);
	_PageLayer_4->setVisible(false);

	setPadTouchEnabled(false);
	//_PageLayer_3->setVisible(false);
	//_PageLayer_4->setVisible(false);
	//_PageLayer_5->setVisible(false);
}

void KuiRoleState::setPadTouchEnabled(bool ver)
{
	if  (btnMeridian)
	    btnMeridian->setTouchEnabled(ver); //气盈丹田
	if  (btnMeridian_0)
	    btnMeridian_0->setTouchEnabled(ver);//督脉
	if  (btnMeridian_1)
	    btnMeridian_1->setTouchEnabled(ver);//任脉
	if  (btnMeridian_2)
	    btnMeridian_2->setTouchEnabled(ver);//冲脉
	if  (btnMeridian_3)
	    btnMeridian_3->setTouchEnabled(ver);//带脉
	if  (btnMeridian_4)
	    btnMeridian_4->setTouchEnabled(ver);//阴维脉
	if  (btnMeridian_5)
	    btnMeridian_5->setTouchEnabled(ver);//阳维脉
	if  (btnMeridian_6)
	    btnMeridian_6->setTouchEnabled(ver);
	if  (btnMeridian_7)
	    btnMeridian_7->setTouchEnabled(ver);//阳跷脉
	if  (pcontrolMenu_DanTian)
	    pcontrolMenu_DanTian->setTouchEnabled(ver);//丹田小黄点控制菜单
	if  (pcontrolMenu_Meridian)
	    pcontrolMenu_Meridian->setTouchEnabled(ver);  //督脉小黄点控制菜单
	if  (pcontrolMenu_Meridian_Font)
	    pcontrolMenu_Meridian_Font->setTouchEnabled(ver);  //督脉小黄点控制菜单
}

int KuiRoleState::setMeridianLevelInfo(int type)
{
	int _Cout=0;
	if (type< MERIDIAN_KIND_DANTIAN || type>MERIDIAN_KIND_YANGQIAOMAI) return _Cout;

	KUiJinMaiLevel dJmai;
	memset(&dJmai, 0, sizeof(KUiJinMaiLevel));
	if (g_pCoreShell)
	g_pCoreShell->GetGameData(GDI_JMLEVEL_INFO, (unsigned long)&dJmai, type);
	m_IsAllDone[type] = dJmai.nJinMai[type].nLeVel[0]; //0
	for (int i = 0; i <= 17; i++)
	{
		m_IsUse[i] = dJmai.nJinMai[type].nLeVel[i + 1];
		if (m_IsUse[i] > 0)
		{
			m_Count = i + 1;
			_Cout = i + 1;
		}	  
	}
	char nTempStr[64];
	if (bingJiaLabel)
	{
		t_sprintf(nTempStr,"%s%d", CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(), CLIENT_CROE_JINMAI_2), dJmai.nBinJia);
		bingJiaLabel->setString(nTempStr);
	}
		
	if (zhenYuanLabel)
	{
		t_sprintf(nTempStr, "%s%d", CXmlStream::GetStringByKeyFromFile_old(language_mobile.c_str(), CLIENT_CROE_JINMAI_3), dJmai.nZhenYuan);
		zhenYuanLabel->setString(nTempStr);
	}
	return _Cout;
}

void KuiRoleState::ClearVal()
{
	int i;

	for (i = 0; i < 17; ++i)
	{
		mZhenYuan[i] = 0;
		mHuMaiDan[i] = 0;
		mBingJia[i] = 0;

		if (i<16)
		  m_IsUse[i] = 0;

		if (i<10)
		m_IsAllDone[i] = 0;
	}

	m_Count = 0;
}
//获取某个经脉分支的TIP信息（例如 真元 护脉丹 兵甲值等）
void KuiRoleState::getPosText(int n)
{//0为督脉
	//KUiJinMaiDesc MJmai;
//	memset(&MJmai, 0, sizeof(KUiJinMaiDesc));
	memset(&_curMeridian, 0, sizeof(KUiJinMaiDesc));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_JMDESC_INFO, (unsigned long)&_curMeridian, n);
	for (int p = 1; p < 17; p++)
	{
		mZhenYuan[p]  = _curMeridian.nJinMaiDesc[p].ncZhenYuan;
		mHuMaiDan[p] = _curMeridian.nJinMaiDesc[p].ncHuMaiDan;
		mBingJia[p]      = _curMeridian.nJinMaiDesc[p].ncBinjia;

		//t_sprintf(MJmai.nJinMaiDesc[p].ncMiaoShu,"",)
	//	%s\n消耗真元:%d点\n消耗护脉丹 : %d个\n需要兵甲值达 : %d\n成功率 : %d%s
		//m_btnAcupuncturePoint[p].SetToolTipInfo(MJmai.nJinMaiDesc[p].ncMiaoShu);
		//m_AcupTxt[p].SetText(MJmai.nJinMaiDesc[p].nXueNane);
	}
	//memset(&MJmai, 0, sizeof(KUiJinMaiDesc));
}

void KuiRoleState::touchMeridianBtnEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;
	char nKey[64],nXueNane[32];
	float  offsetX = 30;
	float  offsetY = 50;
	int    nOffsetLeft=30;
	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::YELLOW);
				_curMeridianPage = nTbtn->getTag();

				setMeridianLevelInfo(_curMeridianPage);
                if ( _curMeridianPage>=1 && _curMeridianPage<=8)
				  getPosText(_curMeridianPage-1);

				switch(_curMeridianPage)
				{
				case MERIDIAN_KIND_DANTIAN:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(true);
							pcontrolMenu_DanTian->setVisible(true);
						}
						if (pcontrolMenu_Meridian)
						{//经脉点
							pcontrolMenu_Meridian->setTouchEnabled(false);
							pcontrolMenu_Meridian->setVisible(false);
						}
						if (pcontrolMenu_Meridian_Font)
						{//经脉文字
							pcontrolMenu_Meridian_Font->setTouchEnabled(false);
							pcontrolMenu_Meridian_Font->setVisible(false);
						}		
					}
					break;
				case MERIDIAN_KIND_DUMAI:
					{//督脉
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}

						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\督脉.ini");
						int _leftPos,_topPos;
						for (int i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey,"btnAcupuncturePoint_%d",i);
								MeridianIni.GetInteger(nKey,"Left",0,&_leftPos);
								MeridianIni.GetInteger(nKey,"Top",0,&_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos+offsetX, m_size.height-(_topPos+offsetY)));
							
								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i+2,1,"",nXueNane,sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos=0;
									sprintf(nKey,"Acup_%d",i);
									MeridianIni.GetInteger("AcupPos",nKey,0,&nPos);  //在左或右
									if (nPos==1)
									   pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX+nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
                                       pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX-_iTenSize.width-5, m_size.height - (_topPos + offsetY)));
								}
							}       
						}
						MeridianIni.Clear();
					}
					break;
				case MERIDIAN_KIND_RENMAI:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\任脉.ini");
						int _leftPos,_topPos;
						for (int i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey,"btnAcupuncturePoint_%d",i);
								MeridianIni.GetInteger(nKey,"Left",0,&_leftPos);
								MeridianIni.GetInteger(nKey,"Top",0,&_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos+offsetX, m_size.height - (_topPos + offsetY)));
							
								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i+18,1,"",nXueNane,sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos=0;
									sprintf(nKey,"Acup_%d",i);
									MeridianIni.GetInteger("AcupPos",nKey,0,&nPos);  //在左或右
									if (nPos==1)
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX+nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX-_iTenSize.width-5, m_size.height - (_topPos + offsetY)));
								}
							
							}
						}
						MeridianIni.Clear();
					}
					break;
				case MERIDIAN_KIND_CHONGMAI:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\冲脉.ini");
						int _leftPos,_topPos;
						for (int i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey,"btnAcupuncturePoint_%d",i);
								MeridianIni.GetInteger(nKey,"Left",0,&_leftPos);
								MeridianIni.GetInteger(nKey,"Top",0,&_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos+offsetX, m_size.height - (_topPos + offsetY))); //+25
							
								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i+34,1,"",nXueNane,sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos=0;
									sprintf(nKey,"Acup_%d",i);
									MeridianIni.GetInteger("AcupPos",nKey,0,&nPos);  //在左或右
									if (nPos==1)
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX+nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX-_iTenSize.width-5, m_size.height - (_topPos + offsetY)));
								}
							}
						}
						MeridianIni.Clear();
					}
					break;
				case MERIDIAN_KIND_DAIMAI:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\带脉.ini");
						int _leftPos,_topPos;
						for (int i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey,"btnAcupuncturePoint_%d",i);
								MeridianIni.GetInteger(nKey,"Left",0,&_leftPos);
								MeridianIni.GetInteger(nKey,"Top",0,&_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos+offsetX, m_size.height - (_topPos + offsetY))); //+70
							
								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i+50,1,"",nXueNane,sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos=0;
									sprintf(nKey,"Acup_%d",i);
									MeridianIni.GetInteger("AcupPos",nKey,0,&nPos);  //在左或右
									if (nPos==1)
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX+nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX-_iTenSize.width-5, m_size.height - (_topPos + offsetY)));
								}
							}
						}
						MeridianIni.Clear();
					}
					break;
				case MERIDIAN_KIND_YINWEIMAI:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\阴维脉.ini");
						int _leftPos,_topPos;
						for (int i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey,"btnAcupuncturePoint_%d",i);
								MeridianIni.GetInteger(nKey,"Left",0,&_leftPos);
								MeridianIni.GetInteger(nKey,"Top",0,&_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos+offsetX, m_size.height - (_topPos + offsetY))); //+25
							
								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i+66,1,"",nXueNane,sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos=0;
									sprintf(nKey,"Acup_%d",i);
									MeridianIni.GetInteger("AcupPos",nKey,0,&nPos);  //在左或右
									if (nPos==1)
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX+nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX-_iTenSize.width-5, m_size.height - (_topPos + offsetY)));
								}
							}
						}
						MeridianIni.Clear();
					}
					break;
				case MERIDIAN_KIND_YANGWEIMAI:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\阳维脉.ini");
						int _leftPos,_topPos;
						for (int i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey,"btnAcupuncturePoint_%d",i);
								MeridianIni.GetInteger(nKey,"Left",0,&_leftPos);
								MeridianIni.GetInteger(nKey,"Top",0,&_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos+offsetX, m_size.height - (_topPos + offsetY)));
							
								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i+81,1,"",nXueNane,sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos=0;
									sprintf(nKey,"Acup_%d",i);
									MeridianIni.GetInteger("AcupPos",nKey,0,&nPos);  //在左或右
									if (nPos==1)
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX+nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX-_iTenSize.width-5, m_size.height - (_topPos + offsetY)));
								}
							
							}
						}
						MeridianIni.Clear();
					}
					break;
				case MERIDIAN_KIND_YINQIAOMAI:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\阴跷脉.ini");
						int _leftPos,_topPos;
						for (int i=0;i<MAX_MERIDIAN_PIONT_OTHER;i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey,"btnAcupuncturePoint_%d",i);
								MeridianIni.GetInteger(nKey,"Left",0,&_leftPos);
								MeridianIni.GetInteger(nKey,"Top",0,&_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos+offsetX, m_size.height - (_topPos + offsetY)));//+22
							
								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i+98,1,"",nXueNane,sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos=0;
									sprintf(nKey,"Acup_%d",i);
									MeridianIni.GetInteger("AcupPos",nKey,0,&nPos);  //在左或右
									if (nPos==1)
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX+nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos+offsetX-_iTenSize.width-5, m_size.height - (_topPos + offsetY)));
								}
							}
						}
						MeridianIni.Clear();
					}
					break;
				case MERIDIAN_KIND_YANGQIAOMAI:
					{
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(false);
							pcontrolMenu_DanTian->setVisible(false);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(true);
							pcontrolMenu_Meridian->setVisible(true);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(true);
							pcontrolMenu_Meridian_Font->setVisible(true);
						}
						KIniFile MeridianIni;
						MeridianIni.Load("\\Ui\\Ui3\\meridian\\阳跷脉.ini");
						int _leftPos, _topPos;
						for (int i = 0; i < MAX_MERIDIAN_PIONT_OTHER; i++)
						{
							if (pPointItem_Meridian[i].nPointItem)
							{
								t_sprintf(nKey, "btnAcupuncturePoint_%d", i);
								MeridianIni.GetInteger(nKey, "Left", 0, &_leftPos);
								MeridianIni.GetInteger(nKey, "Top", 0, &_topPos);
								pPointItem_Meridian[i].nPointItem->setPosition(ccp(_leftPos + offsetX, m_size.height - (_topPos + offsetY)));

								if (pPointItem_Meridian[i].nFontItem)
								{
									g_Meridian.GetString(i + 114, 1, "", nXueNane, sizeof(nXueNane));
									pPointItem_Meridian[i].nFontItem->setNewString(translate(nXueNane).c_str());
									CCSize _iTenSize = pPointItem_Meridian[i].nFontItem->getTextSize();
									int nPos = 0;
									sprintf(nKey, "Acup_%d", i);
									MeridianIni.GetInteger("AcupPos", nKey, 0, &nPos);  //在左或右
									if (nPos == 1)
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos + offsetX + nOffsetLeft, m_size.height - (_topPos + offsetY)));
									else
										pPointItem_Meridian[i].nFontItem->setPosition(ccp(_leftPos + offsetX - _iTenSize.width - 5, m_size.height - (_topPos + offsetY)));
								}
							}
						}
						MeridianIni.Clear();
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
		}
	}
	break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}


void KuiRoleState::pointCallback_dan(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
}

//筋脉文字按钮 执行冲脉
void KuiRoleState::pointCallback_Meridian_Font(CCObject* pSender)
{
	if (!pSender) return;

	CCMenuItem * nCurMenu = (CCMenuItem *)pSender;
	int nState = nCurMenu->getTag();

	setMeridianLevelInfo(_curMeridianPage);
	if (_curMeridianPage >= 1 && _curMeridianPage <= 8)
		getPosText(_curMeridianPage - 1);
	else
		return;

	int _curCan = false;//当前点
	int _lastCan = false; //上一个点

	if (nState > 1)
		_lastCan = m_IsUse[nState - 2]; //上一个点  是否完成
	else
		_lastCan = true;//第一个点不检测

	_curCan = m_IsUse[nState - 1]; //当前点  是否完成

	if (m_IsAllDone[_curMeridianPage] == 2) return; //该大类已经完成

	//if (_curCan > 0) return;                                         //当前点已经完成
	if (_curCan > 0)
	{
		nCurMenu->setEnabled(false);
		return;                                         //当前点已经完成
	}

	if  (_lastCan <= 0)
	{//上一个点没有完成，不能进行充穴；
		ccMessageBox_new((char *)CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1), "");
		return;
    }

	if ( _curMeridianPage > MERIDIAN_KIND_DANTIAN && _curMeridianPage <= MERIDIAN_KIND_YANGQIAOMAI)
		ccMessageBox_new(_curMeridian.nJinMaiDesc[nState].ncMiaoShu, "", false, 3, _curMeridianPage, nState);


	switch (_curMeridianPage)
	{
	case MERIDIAN_KIND_DANTIAN:
	{//丹田

	}
	break;
	case MERIDIAN_KIND_DUMAI:
	{//督脉

	}
	break;
	case MERIDIAN_KIND_RENMAI:
	{
	}
	break;
	case MERIDIAN_KIND_CHONGMAI:
	{
	}
	break;
	case MERIDIAN_KIND_DAIMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YINWEIMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YANGWEIMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YINQIAOMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YANGQIAOMAI:
	{
	}
	break;
	default:
		break;
	}

}

//筋脉点按钮 可以用来提示 说明
void KuiRoleState::pointCallback_Meridian(CCObject* pSender)
{
	if (!pSender) return;

	CCMenuItem * nCurMenu= (CCMenuItem *)pSender;
	int nState = nCurMenu->getTag();

	setMeridianLevelInfo(_curMeridianPage);
	if (_curMeridianPage >= 1 && _curMeridianPage <= 8)
		getPosText(_curMeridianPage - 1);
	else
		return;
	
	int _curCan = false;//当前点
	int _lastCan = false; //上一个点

	if (nState > 1)
		_lastCan = m_IsUse[nState - 2]; //上一个点  是否完成
	else
		_lastCan = true;//第一个点不检测
	
	_curCan = m_IsUse[nState - 1]; //当前点  是否完成

	if (m_IsAllDone[_curMeridianPage] == 2) return; //该大类已经完成

	if (_curCan > 0)
	{
		((CCMenuItemImage *)pSender)->selected(); 
		((CCMenuItemImage *)pSender)->setEnabled(false);
		return;                                         //当前点已经完成
	}

	if (_lastCan <= 0)
	{//上一个点没有完成，不能进行充穴；
		ccMessageBox_new((char *)CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_CROE_JINMAI_1), "");
		return;
	}

	if (_curMeridianPage > MERIDIAN_KIND_DANTIAN && _curMeridianPage <= MERIDIAN_KIND_YANGQIAOMAI)
		ccMessageBox_new(_curMeridian.nJinMaiDesc[nState].ncMiaoShu, "", false, 3, _curMeridianPage, nState);
		
	  
	switch (_curMeridianPage)
	{
	case MERIDIAN_KIND_DANTIAN:
	{//丹田

	}
	break;
	case MERIDIAN_KIND_DUMAI:
	{//督脉
	}
	break;
	case MERIDIAN_KIND_RENMAI:
	{
	}
	break;
	case MERIDIAN_KIND_CHONGMAI:
	{
	}
	break;
	case MERIDIAN_KIND_DAIMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YINWEIMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YANGWEIMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YINQIAOMAI:
	{
	}
	break;
	case MERIDIAN_KIND_YANGQIAOMAI:
	{
	}
	break;
	default:
		break;
	}

}

void KuiRoleState::touchPageBtnEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::YELLOW);
				switch(nTbtn->getTag())
				{
				case PAGE_KIND_SHUXING:
					{//属性
						_curPage = PAGE_KIND_SHUXING;
						_curMeridianPage = MERIDIAN_KIND_DANTIAN;
						_PageLayer_1->setVisible(true);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						setPadTouchEnabled(false);
					}
					break;
				case PAGE_KIND_ZHUANGBEI:
					{//装备
						_curPage = PAGE_KIND_ZHUANGBEI;
						_curMeridianPage = MERIDIAN_KIND_DANTIAN;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(true);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						setPadTouchEnabled(false);
					}
					break;
				case PAGE_KIND_JINGMAI:
					{//筋脉
					   if (!isOpenJinMai)
						  break;

						_curPage = PAGE_KIND_JINGMAI;
						_curMeridianPage = MERIDIAN_KIND_DANTIAN;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(true);
						_PageLayer_4->setVisible(false);
						setPadTouchEnabled(true);
						if (pcontrolMenu_DanTian)
						{
							pcontrolMenu_DanTian->setTouchEnabled(true);
							pcontrolMenu_DanTian->setVisible(true);
						}
						if (pcontrolMenu_Meridian)
						{
							pcontrolMenu_Meridian->setTouchEnabled(false);
							pcontrolMenu_Meridian->setVisible(false);
						}
						if (pcontrolMenu_Meridian_Font)
						{
							pcontrolMenu_Meridian_Font->setTouchEnabled(false);
							pcontrolMenu_Meridian_Font->setVisible(false);
						}
					}
					break;
					case PAGE_KIND_TITILE:
					{//称号升级
						if (!isOpenJinMai)
							break;

						_curPage = PAGE_KIND_TITILE;
						_curMeridianPage = MERIDIAN_KIND_DANTIAN;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(true);
						setPadTouchEnabled(false);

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
				if  (nTbtn->getTag()==AUTOBTN_PAGE_BASE)
				{
					//buttonCallBackFunc(NULL);
					//ccMessageBox_new(nTbtn->GetTagbyKey().c_str(),"按下按钮");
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
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiRoleState::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;


	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\closebutton.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
    CCSprite * sprite_tips_btn_confirm_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_tips_btn_confirm_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * itemConfirm   = CCMenuItemSprite::create(sprite_tips_btn_confirm_normal, sprite_tips_btn_confirm_select, this, menu_selector(KuiRoleState::buttonCallBackFunc));
	itemConfirm->setPosition(ccp(0,0));
	//卸下装备按钮

	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\卸下装备.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite * sprite_uneq_confirm_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite * sprite_uneq_confirm_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * itemEqConfirm = CCMenuItemSprite::create(sprite_uneq_confirm_normal, sprite_uneq_confirm_select, this, menu_selector(KuiRoleState::buttonEqCallBackFunc));
	itemEqConfirm->setPosition(ccp(110 - m_size.width / 2, 24));
	//itemEqConfirm->setEnabled(false);
	 //修理装备按钮
	 t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\修理装备.spr");
	 g_StrLower(nSprName);
	 bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	 if (bgCur==NULL)
		 return;
	 CCSprite * sprite_xiu_confirm_normal = CCSprite::createWithTexture(bgCur);

	 bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	 if (bgCur==NULL)
		 return;
	 CCSprite * sprite_xiu_confirm_select = CCSprite::createWithTexture(bgCur);
	 CCMenuItemSprite * itemXiuConfirm = CCMenuItemSprite::create(sprite_xiu_confirm_normal, sprite_xiu_confirm_select, this, menu_selector(KuiRoleState::buttonxiuCallBackFunc));
	 itemXiuConfirm->setPosition(ccp(200-m_size.width/2,24));
	 //打开分配属性点
	 t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\状态与装备\\状态加点按钮改.spr");
	 g_StrLower(nSprName);
	 bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	 if (bgCur==NULL)
		 return;
	 CCSprite * sprite_add_normal = CCSprite::createWithTexture(bgCur);

	 bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	 if (bgCur==NULL)
		 return;
	 CCSprite * sprite_add_select = CCSprite::createWithTexture(bgCur);

	 CCMenuItemSprite * addConfirm = CCMenuItemSprite::create(sprite_add_normal,sprite_add_select,this,menu_selector(KuiRoleState::addCallBackFunc));
	 addConfirm->setPosition(ccp(-45,m_size.height/2+20));
	 addConfirm->setAnchorPoint(ccp(0,0));
	 addConfirm->setScale(3.0);
	
	 CCMenu * menu = CCMenu::create(itemConfirm,NULL);
	 menu->setPosition(ccp(m_size.width/2,13));
	 ParentNode_Team->addChild(menu);


	 CCMenu * menu_1 = CCMenu::create(addConfirm,NULL);
	 menu_1->setPosition(ccp(m_size.width,13));
	 _PageLayer_1->addChild(menu_1);   

	 
	 CCMenu * menu_2 = CCMenu::create(itemEqConfirm,itemXiuConfirm,NULL);
	 menu_2->setPosition(ccp(m_size.width/2,13));
	 _PageLayer_2->addChild(menu_2);          //加到父层里
	//CCPoint bgSpritePoint = ParentNode_Team->getPosition();
}

void KuiRoleState::addCallBackFunc(CCObject * pSender)
{

	if  (_curPage!=PAGE_KIND_SHUXING) return;

	if (!liEditBox || !waiEditBox|| !shenEditBox || !neiEditBox) return;

	char str[128] = { 0 };

	//开始检测字符的合法性
	std::string listr = liEditBox->getText();
	std::string waistr = waiEditBox->getText();
	std::string shenstr = shenEditBox->getText();
	std::string neistr = neiEditBox->getText();
	std::string strcheck ="1";
	strcheck +=listr;
	strcheck +=waistr;
	strcheck +=neistr;
	strcheck +=shenstr;
	int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0;

	//std::string strcheck = G2U(strcheck_.c_str());

	for (int i = 0; i < strcheck.length(); i++)
	{
		if (isdigit((unsigned char)strcheck[i]))           //是否为十进制数字
			count++;
		else if (isspace((unsigned char)strcheck[i]))//空格
			++spaceNum;
		else if (isupper((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper  
			++letter;
		else if (islower((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
			++xiaoxie;
		//else if ((unsigned char)strcheck[i] > 0x80) //中文
	    else if(strcheck[i]&0x80)//if(strcheck[0]>=0x80)
			++chineseNum;    //中文
		else//其他得 特殊符号
			++other;
	}

	if (spaceNum>0 || chineseNum>0 || xiaoxie >0 || other>0 || letter>0)
	{ 	//system("pause");
		t_sprintf(str, "%s", translate(strCoreInfo["Input_Invalid_Number"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	} 
	if (listr.empty())
		listr ="0";
	if (waistr.empty())
		waistr ="0";
	if (shenstr.empty())
		shenstr ="0";
	if (neistr.empty())
		neistr ="0";
	char nTemStr[16];
	ZeroMemory(nTemStr,sizeof(nTemStr));
	t_sprintf(nTemStr, "%s", listr.c_str());
	int liCount = g_Atoui(nTemStr);

	ZeroMemory(nTemStr,sizeof(nTemStr));
	t_sprintf(nTemStr, "%s", waistr.c_str());
	int waiCount = g_Atoui(nTemStr);

	ZeroMemory(nTemStr,sizeof(nTemStr));
	t_sprintf(nTemStr, "%s", shenstr.c_str());
	int shenCount = g_Atoui(nTemStr);

	ZeroMemory(nTemStr,sizeof(nTemStr));
	t_sprintf(nTemStr, "%s", neistr.c_str());
	int neiCount = g_Atoui(nTemStr);

	if (liCount<0 || liCount>10 || waiCount<0 || waiCount>10 ||shenCount<0 ||shenCount>10|| neiCount<0||neiCount>10)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["ROLE_STATE_INVALID_ADDPOINT"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	if  (liCount+waiCount+shenCount+neiCount<=__RemainPoint)
	{
		if (g_pCoreShell)
		{
			if  (liCount>0)
			    g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE,UIPA_STRENGTH,liCount);
			if  (waiCount>0)
				g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE,UIPA_VITALITY,waiCount);
			if  (shenCount>0)
				g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE,UIPA_DEXTERITY,shenCount);
			if  (neiCount>0)
				g_pCoreShell->OperationRequest(GOI_TONE_UP_ATTRIBUTE,UIPA_ENERGY,neiCount);
		}
		return;
	}
	t_sprintf(str, "%s", translate(strCoreInfo["ROLE_STATE_INVALID_OVERPOINT"].c_str()).c_str());
	ccMessageBox_new(str);
	
}

void KuiRoleState::buttonxiuCallBackFunc(CCObject * pSender)
{

	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	if  (_curPage!=PAGE_KIND_ZHUANGBEI) return;

	if (m_CurSelItemIndex<=0 || m_CurSelItemIndex>=MAX_ITEM)
	{
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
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

	if (g_pCoreShell)
	{
		/*if (g_pCoreShell->GetAutoplayid(true))
		{
			ccMessageBox_new("挂机中,禁止修理!","提示");
			return;
		}*/
		//g_pCoreShell->AutoChangeItem(m_CurSelItemIndex);
		KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre    = CGOG_ITEM;
		Obj.Obj.uId       = m_CurSelItemIndex;
		Obj.Region.h      = 0;
		Obj.Region.v      = 0;
		Obj.Region.Width  = 0;
		Obj.Region.Height = 0;
		Obj.eContainer    = UOC_EQUIPTMENT;

		if (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_TRADE_NPC_REPAIR,(unsigned long)(&Obj),0);
	}
	m_CurSelItemIndex =0;
}

void KuiRoleState::buttonEqCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

    if  (_curPage!=PAGE_KIND_ZHUANGBEI) return;

	if (m_CurSelItemIndex<=0 || m_CurSelItemIndex>=MAX_ITEM)
	{
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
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

	if (g_pCoreShell)
	{
		/*if (g_pCoreShell->GetAutoplayid(true))
		{
			ccMessageBox_new("挂机中,禁止卸载!","提示");
			return;
		}*/
	   g_pCoreShell->AutoChangeItem(m_CurSelItemIndex);
	}

	m_CurSelItemIndex =0;
}

//执行上层对象的回调函数，关闭弹出框
void KuiRoleState::buttonCallBackFunc(CCObject * pSender)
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
void KuiRoleState::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

////重写触摸注册函数，重新给定触摸级别
//void KuiRoleState::registerWithTouchDispatcher()
//{
//	//这里的触摸优先级设置为－128，与CCMenu同级，保证了屏蔽下方的触摸
//	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,2, true);
//}


void KuiRoleState::UpdateAllEquips()
{
	if  (!g_GameWorld || !g_pCoreShell) return;

	KUiObjAtRegion	Equips[R_ITEM_COUNT];
	int nCount = g_pCoreShell->GetGameData(GDI_EQUIPMENT, (unsigned long)&Equips, 0);
	
	int	i;

	for (i = 0; i < nCount;i++)
	{
		if (Equips[i].Obj.uGenre != CGOG_NOTHING)
			UpdateEquip(&Equips[i], true);  //增加或更换
		else
		    UpdateEquip(&Equips[i], false); //删除这个精灵
	}
}

void KuiRoleState::addpicBox(int index,int nItemIndx,bool isAdd)
{
	char nKey[32];
	t_sprintf(nKey,"%s",CtrlItemMap[index].pIniSection);
	std::string m_ItemBoxKey = nKey;
	t_sprintf(nKey,"%s_color",CtrlItemMap[index].pIniSection);
	std::string m_colorbgKey = nKey;//颜色层的key
	if  (isAdd)
	{//增加 
		if (nItemIndx<=0 || nItemIndx>=MAX_ITEM) return;
		if (ParentNode_Team && _PageLayer_2)
		{
			char nItemSprPath[256];
			CCTexture2D *bgCur = NULL;
			int nItemW = Item[nItemIndx].GetWidth()*ITEM_CELL_SIZE;
			int nItemH = Item[nItemIndx].GetHeight()*ITEM_CELL_SIZE;
			m_itemIndexBox[index]=nItemIndx;
			ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
			if  (Item[nItemIndx].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[nItemIndx].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if  (nItemSprPath[0])
			{
				//t_sprintf(nItemSprPath,Item[nItemIndx].GetImagePath());
				g_StrLower(nItemSprPath);
				int m_nWidth,m_nHeight,nFrams;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo,sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
				if (bgCur==NULL)
					return;
			}

		   CCSprite * tempSpr = (CCSprite *)_PageLayer_2->getChildByTagKey(m_ItemBoxKey);
		   CCSize nTempSize = bgCur->getContentSize();
		   float tempOffsetY = 55;
		   if (!tempSpr)
		   {   
			   tempSpr =CCSprite::createWithTexture(bgCur);
			   tempSpr->setPosition(ccp(0,0));
			   tempSpr->setAnchorPoint(ccp(0,0));
			   tempSpr->setTagbyKey(m_ItemBoxKey);
			   //tempSpr->setPosition(ccp(m_size.width/2+CtrlItemMap[index].nOffsetX+bgsize.width/2-nItemW/2,m_size.height-CtrlItemMap[index].nOffsetY));
			   _PageLayer_2->addChild(tempSpr,2);
			 //  return;
		   }
		   CCSize bgsize;
		   bgsize.width  = CtrlItemMap[index].nCellx*ITEM_CELL_SIZE;
		   bgsize.height = CtrlItemMap[index].nCelly*ITEM_CELL_SIZE;
		  
		   KuiEffect *  bgcolorLayer  = (KuiEffect *)_PageLayer_2->getChildByTagKey(m_colorbgKey);

		   int nTempColor=0; //白色或蓝色
		   if (Item[nItemIndx].GetGenre()==item_equip)
		   {
			   if (Item[nItemIndx].GetGoldId()>0)
			   {
				   if (Item[nItemIndx].IsPlatina())
					   nTempColor=3;//白金
				   else
					   nTempColor=2;//黄金
			   }
			   if (Item[nItemIndx].IsPurple()) //紫装
				   nTempColor=1;
		   }

		   if  (!bgcolorLayer)
		   {
			   CCSize _ccSize=CCSizeMake(bgsize.width,bgsize.height);
			   ccColor4B _ccColor= ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
			   CCSize _ccPointOffset= Size(0,0);
			  
			   bgcolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiRoleState::layerCallBakc));
			   bgcolorLayer->setTagbyKey(m_colorbgKey);
			   bgcolorLayer->setDialogPosition(ccp(/*m_size.width/2+*/CtrlItemMap[index].nOffsetX+2,m_size.height-CtrlItemMap[index].nOffsetY-bgsize.height-tempOffsetY + 2));
			   bgcolorLayer->setAnchorPoint(ccp(0,0));
			   _PageLayer_2->addChild(bgcolorLayer,0);
		   }

		   bgcolorLayer->upItemColor(nTempColor);

		   CCRect nRectZero = CCRectMake(0,0,0,0);
		   nRectZero.size = bgCur->getContentSize();
		   tempSpr->setTexture(bgCur);
		   tempSpr->setTextureRect(nRectZero,false,nRectZero.size);
		   tempSpr->setPosition(ccp(/*m_size.width/2+*/CtrlItemMap[index].nOffsetX+bgsize.width/2-nTempSize.width/2 +2,m_size.height-CtrlItemMap[index].nOffsetY-(bgsize.height+nTempSize.height)/2-tempOffsetY + 2));
		  
		   //开始检测设置背景颜色
		   KUiObjAtContRegion	Obj;
		   Obj.Obj.uGenre = CGOG_ITEM;
		   Obj.Obj.uId    = nItemIndx;
		   Obj.Region.h     = Obj.Region.v = 0;
		   Obj.Region.Width = Obj.Region.Height = 0;
		   Obj.nContainer = UOC_EQUIPTMENT;

		   ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
			   GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
 
		   if (eProp == IIEP_NOT_USEABLE)  //不可用
		   {
			   ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0,125);
			   bgcolorLayer->setDialogColor(color_);
		   }
		}
	}
	else
	{//删除
		if (ParentNode_Team && _PageLayer_2)
		{
			m_itemIndexBox[index]=0;
			_PageLayer_2->removeChildByTagKey(m_ItemBoxKey);
			_PageLayer_2->removeChildByTagKey(m_colorbgKey);
		}
	}
}

void  KuiRoleState::layerCallBakc(CCNode *pNode)
{
    
}
//--------------------------------------------------------------------------
//	功能：装备变化更新
//--------------------------------------------------------------------------
void KuiRoleState::UpdateEquip(KUiObjAtRegion* pEquip, int bAdd)
{
	if (Item && pEquip)
	{
		for (int i = 0; i < R_ITEM_COUNT; i++)
		{
			if (CtrlItemMap[i].nPosition == pEquip->Region.v)
			{//就是这个精灵
				if (bAdd)//增加
					addpicBox(i,pEquip->Obj.uId,true);
				else//移除
					addpicBox(i,pEquip->Obj.uId,false);

				break;
			}
		}
	}
}

CCRect KuiRoleState::getRect(KuiEffect* pNode)
{
	CCRect  rc;
	rc.origin     = pNode->getDialogPosition(); //这个因该是图内偏移
	rc.size       = pNode->getDialogSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}

//移动结束
void KuiRoleState::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_Team->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Team->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (_curPage == PAGE_KIND_ZHUANGBEI)
	{
		//物品移动 不显示说明
		if (isMove && _isTouchItem)
		{
			isMove = false;
			_isTouchItem = false;

			//选中物品不能移动
			if (handNode)
			{
				//执行丢弃
				CCPoint point = _PageLayer_2->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
				CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
				bool  isIn = rect.containsPoint(point); //如果在范围内 就可以拖动
				if (!isIn)//移动到 面版外面了  就卸装
				{
					if (g_pCoreShell)
					{
						if (g_pCoreShell->GetAutoplayid(true))
						{
							char str[128] = { 0 };
							t_sprintf(str, "%s", translate(strCoreInfo["Item_Auto_Error"].c_str()).c_str());
							ccMessageBox_new(str);
						}
						else
						   g_pCoreShell->AutoChangeItem(m_itemIndexBox[handNode->getCustomTag()]);
					}
				}
				
				UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
				handNode->setTagbyKey("0");
				handNode->setCustomTag(0);
				handNode->removeAllChildrenWithCleanup(true);
				handNode->setVisible(false);
				handNode->setTempTag(0);
				handNode->setPos(Vec2(0, 0));
			}

			return;
		}

		onTouchItem(pTouch);

		if (handNode)
		{
			UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
			handNode->setTagbyKey("0");
			handNode->setCustomTag(0);
			handNode->removeAllChildrenWithCleanup(true);
			handNode->setTempTag(0);
			handNode->setVisible(false);
			handNode->setPos(Vec2(0, 0));
		}

	}

	isMove = false;
	_isTouchItem = false;


	m_origin = ParentNode_Team->getPosition();

	if (!m_bScrolling) return;
	m_bScrolling = false;

}

//移动中
void KuiRoleState::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling/*||!__isCanMove*/) return;

	CCPoint point   = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);

	if (abs(diff.x) >= 1 || abs(diff.y) >= 1)
	{//如果差距大于1 被认为拖动
		isMove = true;
	}

	//选中物品不能移动
	if (_curPage == PAGE_KIND_ZHUANGBEI &&_isTouchItem && isMove)
	{
		if (handNode)
		{
			CCSprite *icoNode = NULL;
			icoNode = (CCSprite *)handNode->getChildByTag(1);

			if (!icoNode)
			{
				CCSprite *SkillNode = (CCSprite *)_PageLayer_2->getChildByTagKey(handNode->GetTagbyKey());
				icoNode = CCSprite::createWithTexture(SkillNode->getTexture());
				icoNode->setPosition(Vec2(handNode->getContentSize().width / 2, handNode->getContentSize().height / 2));
				handNode->addChild(icoNode, 1, 1);
				UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), true);
			}

			handNode->setVisible(true);
			handNode->setPosition(point);
		}

		return;
	}

	ParentNode_Team->setPosition(ccpAdd(ParentNode_Team->getPosition(),diff));
	m_origin      = ParentNode_Team->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool KuiRoleState::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/,m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处

	if (_curPage != PAGE_KIND_ZHUANGBEI)
	{//装备面板
		if (m_bScrolling)
			return true;
		else
			return false;
	}

	_isTouchItem = checkTouchItem(pTouch);
	//onTouchItem(pTouch);
	
	return true;
}

void KuiRoleState::closedescPadCallback(CCNode *pNode)
{
	m_descPadIsOpen = false;
}


void KuiRoleState::UpdateBaseData()
{
	KUiPlayerBaseInfo	Info;
	memset(&Info, 0, sizeof(KUiPlayerBaseInfo));
	if (g_pCoreShell)
	    g_pCoreShell->GetGameData(GDI_PLAYER_BASE_INFO, (long)&Info, 0);

	pRoleName->setString(translate(U2V(Info.Name).c_str()).c_str());
	pRoleTitle->setString(translate(Info.Title).c_str());
	pRoleTitle_1->setString(translate(Info.Agname).c_str());
	//m_Agname.SetText(Info.Agname);  //绰号
	//m_Name  .SetText(Info.Name);    //名字
	//m_Title .SetText(Info.Title);   //称号
}

void KuiRoleState::BreatheUpdateInfo()
{
	KUiPlayerRuntimeInfo	Info;
	memset(&Info, 0, sizeof(KUiPlayerRuntimeInfo));
	if (g_pCoreShell)
	    g_pCoreShell->GetGameData(GDI_PLAYER_RT_INFO, (long)&Info, 0);

	char nTempS4tr[64];
	ZeroMemory(nTempS4tr,sizeof(nTempS4tr));
	t_sprintf(nTempS4tr,"%d/%d",Info.nLife,Info.nLifeFull);
	pLife->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d/%d",Info.nMana,Info.nManaFull);
	pMana->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d/%d",Info.nStamina,Info.nStaminaFull);
	pTili->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d/%d",Info.nExperience,Info.nExperienceFull);
	pExp->setString(nTempS4tr);
	
	//UiNewStatus* pStatus = UiNewStatus::GetIfVisible();
	//if (pStatus)
	//	UpdateRuntimeInfo(&Info);
	//pStatus=NULL;
}


void  KuiRoleState::BreathAttributeUpdate()
{
	KUiPlayerAttribute	Info;
	memset(&Info, 0, sizeof(KUiPlayerAttribute));
	if (g_pCoreShell)
	   g_pCoreShell->GetGameData(GDI_PLAYER_RT_ATTRIBUTE, (unsigned long)&Info, 0);

	char nTempS4tr[64];
	ZeroMemory(nTempS4tr,sizeof(nTempS4tr));
	t_sprintf(nTempS4tr,"%d",Info.nAttack);//命中
	pMingZhong->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d/%d",Info.nAttackSpeed,Info.nCastSpeed);//外/内 攻击速度
	pActpeed->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nDefence);   //闪避
	pShanBi->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nDexterity); //身法
	pShenFa->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nEnergy);    //内功
	pNeiGong->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nStrength);  //力量
	pLiLiang->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nVitality);  //外攻
	pWauGong->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nFuYuan);  //复原
	pFuYuan->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nRepute);  //声望
	pShenWang->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nLevel);  //等级
	proelLevel->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%s %s: %d",Info.StatusDesc, translate(strCoreInfo["CHAT_CHANNEL_FACTION"].c_str()).c_str(),Player[CLIENT_PLAYER_INDEX].m_cFaction.m_nCurFaction);  //五行
	pSex->setString(translate(nTempS4tr).c_str());
	t_sprintf(nTempS4tr,"%d",Info.nBARemainPoint);  //属性点
	__RemainPoint = Info.nBARemainPoint;
	pMicCount->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nMoveSpeed);    //跑速
	pRunSpeed->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d",Info.nRankInWorld);  //排名
	pPaiMing->setString(nTempS4tr);

	int nTempVal =/*Player[CLIENT_PLAYER_INDEX].m_cVip.GetRoleVipNum()**/Player[CLIENT_PLAYER_INDEX].m_cVip.GetRoleVipDamageMaxVal();

	t_sprintf(nTempS4tr,"%d/%d(%d)",Info.nKillMIN,Info.nKillMAX,nTempVal);            //左攻击
	pLeftAct->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%d/%d(%d)",Info.nRightKillMin,Info.nRightKillMax,nTempVal);  //左攻击
	pRigthAct->setString(nTempS4tr);
	if (pRoleVip)
	{
	   _VipLevel = Player[CLIENT_PLAYER_INDEX].m_cVip.GetRoleVipNum();
	   char nTempInfo[64];
	   ZeroMemory(nTempInfo,sizeof(nTempInfo));
	   t_sprintf(nTempInfo,"%s%d", translate(strCoreInfo["Label_Role_VIP"].c_str()).c_str(),_VipLevel);
	   pRoleVip->setString(translate(nTempInfo).c_str());
	   if (_VipLevel>0)
          pRoleVip->setVisible(true);   
	}

	t_sprintf(nTempS4tr,"%s",Info.nPhyDef);
	pPuFang->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%s",Info.nCoolDef);
	pBingFang->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%s",Info.nFireDef);
	pHuoFang->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%s",Info.nLightDef);
	pLeiFang->setString(nTempS4tr);
	t_sprintf(nTempS4tr,"%s",Info.nPoisonDef);
	pDuFang->setString(nTempS4tr);
	//m_cFaction.m_nCurFaction 
	t_sprintf(nTempS4tr,"%d",Info.nPKValue );
	pPk->setString(nTempS4tr);

	t_sprintf(nTempS4tr,"%s%d", translate(strCoreInfo["G_TEXT_RE_LIFE"].c_str()).c_str(),Info.nReBorn);
	pZhuanSheng->setString(translate(nTempS4tr).c_str());

	//t_sprintf(nTempS4tr,"转生次数:%d",Info.);
	//pZhuanSheng->setString(UTEXT(nTempS4tr,1).c_str());

}


void KuiRoleState::setDialodPosition(CCPoint nDialogPositong)
{
	if (ParentNode_Team)
		ParentNode_Team->setPosition(nDialogPositong);
}

void KuiRoleState::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
	   UpdateAllEquips();
	   BreatheUpdateInfo();
	   BreathAttributeUpdate();

	   if (nIsOpenTxt && m_ExeProcessSprite)
	   {//vip 等级进度条
		   int nCurExP_z;
		   g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO,19,0);
		   nVipInfo.GetInteger(_VipLevel+2,"LevelExp",0,&nCurExP_z); //19
		   if  (nCurExP_z<=0)
			   nCurExP_z=1000000;
		   int nCurExp=Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(19);
		   float ver=(1.00*nCurExp)/nCurExP_z;
		   if (ver>=0 && ver<=1)
			   m_ExeProcessSprite->setScaleX(ver);
		   else
		   {
			   ver = 1;
			   m_ExeProcessSprite->setScaleX(1);
		   }
		   char nTempStr[64];
		   t_sprintf(nTempStr, "%%%0.0f", 100 * ver);
		   pRoleVipPer->setString(nTempStr);
	   }

	   //if (_curPage == PAGE_KIND_JINGMAI)
	   //{//经脉面板的循环
		  // int i = 0;
		  //setMeridianLevelInfo(_curMeridianPage);
		  // switch (_curMeridianPage)
		  // {
				//   case MERIDIAN_KIND_DANTIAN:
				//   {//丹田

				//   }
				//   break;
				//   default:
				//   {
				//	   for (i = 0; i < MAX_MERIDIAN_PIONT_OTHER; i++)
				//	   {//筋脉文字
				//		   if (pPointItem_Meridian[i].nFontItem)
				//		   {
				//			   if (m_IsUse[i])
				//			   {
				//				   pPointItem_Meridian[i].nFontItem->selected();
				//				   pPointItem_Meridian[i].nFontItem->setEnabled(false);
				//			   }
				//			   else
				//				   pPointItem_Meridian[i].nFontItem->setEnabled(true);
				//		   }

				//		   if (pPointItem_Meridian[i].nPointItem)
				//		   {
				//			   if (m_IsUse[i])
				//			   {
				//				   pPointItem_Meridian[i].nPointItem->selected();
				//				   pPointItem_Meridian[i].nPointItem->setEnabled(false);
				//			   }
				//			   else
				//			   {
				//				   pPointItem_Meridian[i].nFontItem->selected();
				//				   pPointItem_Meridian[i].nPointItem->setEnabled(true);
				//			   }
				//			}
				//	   }
				//   }
				//	break;
		  // }
	   //}

	}
}

void KuiRoleState::onRead(const Mat4 &transform, uint32_t flags/*, Texture2D *Texture, const Rect& rect*/)
{
	m_Count = setMeridianLevelInfo(_curMeridianPage);
	int i;
	for (i = 0; i < MAX_MERIDIAN_PIONT_OTHER; i++)
	{//筋脉文字
		if (pPointItem_Meridian[i].nFontItem)
		{
			if (m_IsUse[i])
			{
				// pPointItem_Meridian[i].nFontItem->selected();
				pPointItem_Meridian[i].nFontItem->setEnabled(false);
			}
			else
				pPointItem_Meridian[i].nFontItem->setEnabled(true);
		}

		if (pPointItem_Meridian[i].nPointItem)
		{
			if (m_IsUse[i])
			{
				pPointItem_Meridian[i].nPointItem->selected();
				pPointItem_Meridian[i].nPointItem->setEnabled(false);
			}
			else
			{
				// pPointItem_Meridian[i].nFontItem->selected();
				pPointItem_Meridian[i].nPointItem->setEnabled(true);
			}
		}
	}

	Director* director = Director::getInstance();
	director->pushMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);
	director->loadMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW, transform);
	//draw
	CHECK_GL_ERROR_DEBUG();

	//DrawNode *nLine = DrawNode::create();
	//ParentNode_Team->addChild(nLine);

	glLineWidth(5.0f);
	DrawPrimitives::setDrawColor4B(0, 255, 255, 130);

	float xffx = 0;
	for (i = 0; i <= m_Count; i++)
	{//筋脉
	//	if (m_Count == 0) break;

		if (i>=1 && pPointItem_Meridian[i - 1].nPointItem && pPointItem_Meridian[i].nPointItem)
		{
			if (m_IsUse[i])
			{
				 Point _startPos = pPointItem_Meridian[i-1].nPointItem->getPosition();
				 Point _endPos  = pPointItem_Meridian[i].nPointItem->getPosition();
				
				 DrawPrimitives::drawLine(ccp(m_origin.x - m_size.width / 2 + _startPos.x, m_origin.y- m_size.height / 2 + _startPos.y), ccp(m_origin.x - m_size.width / 2 + _endPos.x, m_origin.y - m_size.height / 2 + _endPos.y));
				// DrawPrimitives::drawLine(ccp(m_origin.x + 20, 100 + xffx), ccp(m_origin.x + 300, 100+xffx));
				 xffx += 30;
			}
		}
	}

	//DrawPrimitives::drawLine(ccp(m_origin.x + 20, 100), ccp(m_origin.x + 300,100));
	//DrawPrimitives::drawLine(ccp(m_origin.x  + 20, m_origin.y + m_size.height / 2-50), ccp(m_origin.x + 20, m_origin.y + m_size.height / 2 - 50));
	//DrawPrimitives::drawLine(ccp(m_origin.x - m_size.width / 2 + 20, m_origin.y + m_size.height / 2 - 115), ccp(m_origin.x + m_size.width / 2 - 20, m_origin.y + m_size.height / 2 - 115));
	//DrawPrimitives::drawLine(ccp(m_origin.x - m_size.width / 2 + 20, m_origin.y - 25), ccp(m_origin.x + m_size.width / 2 - 20, m_origin.y - 25));
	//end draw
	director->popMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);

	//ccMessageBox_new("1111111111", "",true);
}

void KuiRoleState::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if (!isOpen || !g_pCoreShell) return;

	if (_curPage == PAGE_KIND_JINGMAI)
	{//经脉面板的循环
		//setMeridianLevelInfo(_curMeridianPage);
		switch (_curMeridianPage)
		{
				case MERIDIAN_KIND_DANTIAN:
				break;
				default:
				{
					//int i;
					//for (i = 0; i < MAX_MERIDIAN_PIONT_OTHER; i++)
					//{//筋脉文字
					//	if (pPointItem_Meridian[i].nFontItem)
					//	{
					//		if (m_IsUse[i])
					//		{
					//			 pPointItem_Meridian[i].nFontItem->selected();
					//			pPointItem_Meridian[i].nFontItem->setEnabled(false);
					//		}
					//		else
					//			pPointItem_Meridian[i].nFontItem->setEnabled(true);
					//	}

					//	if (pPointItem_Meridian[i].nPointItem)
					//	{
					//		if (m_IsUse[i])
					//		{
					//			pPointItem_Meridian[i].nPointItem->selected();
					//			pPointItem_Meridian[i].nPointItem->setEnabled(false);
					//		}
					//		else
					//		{
					//			 pPointItem_Meridian[i].nFontItem->selected();
					//			pPointItem_Meridian[i].nPointItem->setEnabled(true);
					//		}
					//	}
					//}
					_customCommand.init(1);//, transform, flags
					_customCommand.func = CC_CALLBACK_0(KuiRoleState::onRead, this, transform, flags/*, bgCur, nTempRc*/);
					renderer->addCommand(&_customCommand);
				}
				break;
		}
	}
}



void	KuiRoleState::UpdateItemOrDer(unsigned int itemIndex, unsigned int uGenre, int nIsLock)
{
	    if (itemIndex < 0 || itemIndex > R_ITEM_COUNT) return;
	
		char nKey[64];
		sprintf(nKey, "%s_color", CtrlItemMap[itemIndex].pIniSection);
		std::string nColorKey = nKey;

		KuiEffect * ncolorLayer = (KuiEffect *)_PageLayer_2->getChildByTagKey(nColorKey);

		if (ncolorLayer)
		{
			if (nIsLock)
			{
				//ccc3(112, 128, 144); 85,85,255
				ncolorLayer->setDialogColor(ccc4(0, 0, 140, 120));
				//ncolorLayer->setEffectColor_BG(ccc3(85,85,255)); //蓝色
				ncolorLayer->setZOrder(1);
			}
			else
			{
				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = uGenre;// pItem->Obj.uGenre;
				Obj.Obj.uId = m_itemIndexBox[itemIndex];// itemIndex;//pItem->Obj.uId;
				Obj.Region.h = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_TAKE_WITH;
				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor4B color_ = ccc4(97, 2, 0, 120);//  ccc4(128, 0, 0,125);
					ncolorLayer->setDialogColor(color_);
				}
				else
				{
					ccColor4B color_ = ccc4(0, 93, 57, 120);// ccc4(112, 128, 144, 150);
					ncolorLayer->setDialogColor(color_);
				}
				ncolorLayer->setZOrder(0);
			}
		}

		sprintf(nKey,"%s", CtrlItemMap[itemIndex].pIniSection);
		std::string nItemKey = nKey;
		CCSprite *nItemSpr = (CCSprite *)_PageLayer_2->getChildByTagKey(nItemKey);

		if (nItemSpr)
		{
			if (nIsLock)
				nItemSpr->setZOrder(0);
			else
				nItemSpr->setZOrder(1);
		}

}

bool KuiRoleState::checkTouchItem(CCTouch *pTouch)
{
	if (!pTouch) return false;

	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCSprite * itemBoxSpr = NULL;
	bool isthis = false;
	for (int i = 0; i < R_ITEM_COUNT; i++)
	{
		char nKey[32];
		t_sprintf(nKey, "%s", CtrlItemMap[i].pIniSection);
		std::string m_ItemBoxKey = nKey;
		t_sprintf(nKey, "%s_color", CtrlItemMap[i].pIniSection);
		std::string m_colorbgKey = nKey;//颜色层的key
		itemBoxSpr = (CCSprite *)_PageLayer_2->getChildByTagKey(m_ItemBoxKey);
		KuiEffect *colorBoxbg = (KuiEffect *)_PageLayer_2->getChildByTagKey(m_colorbgKey);

		if (itemBoxSpr && colorBoxbg)
		{
			CCRect rect = CCRectMake(m_origin.x + colorBoxbg->getDialogPosition().x - m_size.width / 2, m_origin.y + colorBoxbg->getDialogPosition().y - m_size.height / 2, colorBoxbg->getDialogSize().width, colorBoxbg->getDialogSize().height);
			if (rect.containsPoint(location)) //如果在范围内 就可以拖动
			{//点中了 
				if (handNode)
				{						
					handNode->setTagbyKey(m_ItemBoxKey);
					handNode->setCustomTag(i);
					handNode->setTempTag(CGOG_ITEM);
					handNode->setPos(Vec2(i, i));
				}
				return true;
			}
		}
	}

	return false;

}

void KuiRoleState::onTouchItem(CCTouch *pTouch)
{

    if (!pTouch) return;

    CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
    CCSprite * itemBoxSpr = NULL;
    bool isthis = false;
    for (int i = 0; i < R_ITEM_COUNT; i++)
    {
        char nKey[32];
        t_sprintf(nKey, "%s", CtrlItemMap[i].pIniSection);
        std::string m_ItemBoxKey = nKey;
        t_sprintf(nKey, "%s_color", CtrlItemMap[i].pIniSection);
        std::string m_colorbgKey = nKey;//颜色层的key
        itemBoxSpr = (CCSprite *)_PageLayer_2->getChildByTagKey(m_ItemBoxKey);
        KuiEffect *colorBoxbg = (KuiEffect *)_PageLayer_2->getChildByTagKey(m_colorbgKey);

        if (itemBoxSpr && colorBoxbg)
        {
            CCRect rect = CCRectMake(m_origin.x + colorBoxbg->getDialogPosition().x - m_size.width / 2, m_origin.y + colorBoxbg->getDialogPosition().y - m_size.height / 2, colorBoxbg->getDialogSize().width, colorBoxbg->getDialogSize().height);
            if (rect.containsPoint(location)) //如果在范围内 就可以拖动
            {//点中了
                itemBoxSpr->setColor(Color3B::RED);
                m_CurSelItemIndex = m_itemIndexBox[i];

                isthis = true;

                KUiItemdObject second;
                second.uId = m_CurSelItemIndex;
                second.uGenre = CGOG_ITEM;
                second.nRect = getRect((KuiEffect*)colorBoxbg);
                second.nGenkind = UOC_EQUIPTMENT;
                second.DataW = Item[second.uId].GetWidth();
                second.DataH = Item[second.uId].GetHeight();
                CCLayer * sDescLayer = KuiItemdesc::create(second, this, callfuncN_selector(KuiRoleState::closedescPadCallback), ITEM_DESC_TPEY_NONE);
                m_descPadIsOpen = true;
                this->addChild(sDescLayer, 2, 1001);
                break;
            }
            else
            {
                if (!isthis)
                    m_CurSelItemIndex = 0;

                itemBoxSpr->setColor(Color3B::WHITE);           //默认颜色
            }
        }
    }

}