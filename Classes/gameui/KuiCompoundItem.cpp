//有按钮的　ｔａｌｋ　对话框
//
#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiCompoundItem.h"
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
#include "../gamecore/KSkillManager.h"
//#include "../gamecore/KItemList.h"
#include "../gamecore/KItem.h"
#include "../gamecore/KPlayer.h"
#include "../gameui/KuiItemdesc.h"
#include "../gameui/KuiEffect.h"
#include "../gamecore/KSubWorldSet.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiCompoundItem::KuiCompoundItem()
{
	m_bScrolling = false;
	isOpen = false;
	ParentNode_ItemEx   = NULL;
	m_pMainLayer    = NULL;
	_PageLayer_1= NULL;//分页面板
	_PageLayer_2= NULL;
	_PageLayer_3= NULL;
	_PageLayer_4= NULL;
	_PageLayer_5= NULL;

	btnPageBox_1= NULL;//分页按钮
	btnPageBox_2= NULL;
	btnPageBox_3= NULL;
	btnPageBox_4= NULL;
	btnPageBox_5= NULL;

	m_ItemData.clear();
	m_nIstrue = false;
	nstrCurSelItemKey = "";
	m_descPadIsOpen = false;
	nBakChickTime = 0;
	_curPage = COMBTN_PAGE_HECHENG;
	_curPartPage = COMBTN_PAGE_HECHENG_A;
	memset(&nItemCom, 0, sizeof(ItemCounmd));
	//nDownTime = 0;
	custom_button = NULL;
	pDesclabel    = NULL;
	memset(nMsgInfo, 0, sizeof(nMsgInfo));
	operatio_Menu=NULL;
	plabel_Box1=NULL;
	plabel_Box2=NULL;
	plabel_Box3=NULL;
}

KuiCompoundItem::~KuiCompoundItem()
{
	isOpen = false;
	m_ItemData.clear();
	_descIni.Clear();
//	m_giveItemData.clear();
}

//创建确定弹出框
KuiCompoundItem * KuiCompoundItem::create(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiCompoundItem * popLayer = KuiCompoundItem::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


//初始化
bool KuiCompoundItem::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\铸造装备\\底图.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return true;

	ParentNode_ItemEx = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx->setPosition(ccp(origin.x+visibleSize.width/2-220,origin.y+visibleSize.height/2));
	m_origin_bak=m_origin = ParentNode_ItemEx->getPosition();
	this->addChild(ParentNode_ItemEx);
	m_size = ParentNode_ItemEx->getContentSize();

	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiCompoundItem::addDialogData()
{
	if  (!g_pCoreShell) return;

	//g_pCoreShell->ClearClientRoom(room_give);

	m_pMainLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pMainLayer,1);

	CCSize nSize;
	nSize.width =150;
	nSize.height=100;

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	
	//////////增加按钮///////////////////////
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\铸造装备\\提炼分页图标.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_active = bgCur;

	float nTempFontSize =14;
	float nOffsetY = -33;
	//合成按钮
	btnPageBox_1 = Button::create();
	btnPageBox_1->setTouchEnabled(true);
	btnPageBox_1->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);
	btnPageBox_1->setTitleFontSize(nTempFontSize);
	//btnPageBox_1->setTitleText(UTEXT("合成",1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_1->setPosition(ccp(btnPageBox_1->getContentSize().width/2+20,m_size.height+nOffsetY));
	btnPageBox_1->setTag(COMBTN_PAGE_HECHENG);
	btnPageBox_1->setTagbyKey("1");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_1->addTouchEventListener(this,toucheventselector(KuiCompoundItem::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_1);

	//合成分页
	ccColor4B color = ccc4(112, 128, 144,150);
	CCSize nPageSize    = CCSizeMake(395,233);//面板的大小
	CCPoint CCPointPage = CCPointMake(0,0);//开始位置
	_PageLayer_1 = Layer::create();
	_PageLayer_1->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_1);

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\铸造装备\\分页合成.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_a = CCSprite::createWithTexture(bgCur);
	//pageSprite_a->setAnchorPoint(ccp(0,0));
	pageSprite_a->setPosition(ccp(m_size.width/2,m_size.height/2-10));
	_PageLayer_1->addChild(pageSprite_a,-1);

	nTempSize= bgCur->getContentSize();

	plabel_Box1=LabelTTF::create(translate(strCoreInfo["Label_Ring"].c_str()).c_str(),_language_FontPath,14);//0
	plabel_Box2=LabelTTF::create(translate(strCoreInfo["Label_Necklace"].c_str()).c_str(),_language_FontPath,14);//1
	plabel_Box3=LabelTTF::create(translate(strCoreInfo["Label_Pendant"].c_str()).c_str(),_language_FontPath,14);//2

	plabel_Box1->setAnchorPoint(ccp(0,0));
	plabel_Box1->setColor(ccc3(0,255,255));
	plabel_Box1->setPosition(ccp(nTempSize.width/4-5,nTempSize.height-50));

	plabel_Box2->setAnchorPoint(ccp(0,0));
	plabel_Box2->setColor(ccc3(0,255,255));
	plabel_Box2->setPosition(ccp(nTempSize.width/2-50,65));

	plabel_Box3->setAnchorPoint(ccp(0,0));
	plabel_Box3->setColor(ccc3(0,255,255));
	plabel_Box3->setPosition(ccp(20,65));


	pageSprite_a->addChild(plabel_Box1);
	pageSprite_a->addChild(plabel_Box2);
	pageSprite_a->addChild(plabel_Box3);

	ccColor3B ccNameColor={0,255,255};

	CCMenuItemFont *xuanItem_ti = CCMenuItemFont::create(translate(strCoreInfo["Label_Refined_Blue_GemStone"].c_str()).c_str(),this, menu_selector(KuiCompoundItem::menuTanCallback));
	CCSize _ITenSize = xuanItem_ti->getTextSize();
	xuanItem_ti->setTextColor(ccNameColor);
	xuanItem_ti->setFontSizeObj(14);
	xuanItem_ti->setPositionX(0);
	xuanItem_ti->setPositionY(10);
	xuanItem_ti->setCustomTag(1);


	CCMenuItemFont *xuanItem_sheng = CCMenuItemFont::create(translate(strCoreInfo["Label_LevelUp_Blue_GemStone"].c_str()).c_str(),this, menu_selector(KuiCompoundItem::menuTanCallback));
	_ITenSize = xuanItem_sheng->getTextSize();
	xuanItem_sheng->setTextColor(ccNameColor);
	xuanItem_sheng->setFontSizeObj(14);
	xuanItem_sheng->setPositionX(0);
	xuanItem_sheng->setPositionY(-10);
	xuanItem_sheng->setCustomTag(2);

	CCMenuItemFont *xuanItem_shu = CCMenuItemFont::create(translate(strCoreInfo["Label_LevelUp_Attribute_Ore"].c_str()).c_str(),this, menu_selector(KuiCompoundItem::menuTanCallback));
	_ITenSize = xuanItem_shu->getTextSize();
	xuanItem_shu->setTextColor(ccNameColor);
	xuanItem_shu->setFontSizeObj(14);
	xuanItem_shu->setPositionX(0);
	xuanItem_shu->setPositionY(-30);
	xuanItem_shu->setCustomTag(3);

	operatio_Menu = CCMenu::create(xuanItem_ti,xuanItem_sheng,xuanItem_shu, NULL);
	operatio_Menu->setVisible(false);
	operatio_Menu->setAnchorPoint(ccp(0,0));
	operatio_Menu->setContentSize(_ITenSize);
	operatio_Menu->setPosition(ccp(btnPageBox_1->getContentSize().width/2+20,m_size.height+nOffsetY*2));
	_PageLayer_1->addChild(operatio_Menu);

	//提取按钮-----------------------------------------------------------------
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\铸造装备\\提取分页图标.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_normal_b = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_active_b = bgCur;
	btnPageBox_2 = Button::create();
	btnPageBox_2->setTouchEnabled(true);
	btnPageBox_2->loadTexturesByData(check_btn_normal_b,check_btn_active_b,check_btn_normal_b);
	btnPageBox_2->setTitleFontSize(nTempFontSize);
	//btnPageBox_1->setTitleText(UTEXT("合成",1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_2->setPosition(ccp(btnPageBox_2->getContentSize().width/2+100,m_size.height+nOffsetY));
	btnPageBox_2->setTag(COMBTN_PAGE_TIQU);
	btnPageBox_2->setTagbyKey("2");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_2->addTouchEventListener(this,toucheventselector(KuiCompoundItem::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_2);

	//提取分页
	_PageLayer_2 = Layer::create();
	_PageLayer_2->setContentSize(CCSizeMake(m_size.width-10,m_size.height-10));
	_PageLayer_2->setAnchorPoint(ccp(0,0));
	_PageLayer_2->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_2);

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\铸造装备\\分页提取.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_b = CCSprite::createWithTexture(bgCur);
	//pageSprite_a->setAnchorPoint(ccp(0,0));
	pageSprite_b->setPosition(ccp(m_size.width/2,m_size.height/2-10));
	_PageLayer_2->addChild(pageSprite_b,-1);

	CCSize nTempSize = pageSprite_b->getContentSize();

	plabel_blue_Box_t = Label::createWithTTF(translate(strCoreInfo["Label_Blue_Item"].c_str()).c_str(), _language_FontPath, 14);//0
	plabel_blue_Box_t->enableOutline(ccColor4B::BLACK, 1);
	plabel_blue_Box_t->setPosition(Vec2(55, nTempSize.height/2+20));

	plabel_x_Box_t = Label::createWithTTF(translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str(), _language_FontPath, 14);//1
	plabel_x_Box_t->enableOutline(ccColor4B::BLACK, 1);
	plabel_x_Box_t->setPosition(Vec2(115,175));

	plabel_k_Box_t = Label::createWithTTF(translate(strCoreInfo["Label_Stone"].c_str()).c_str(), _language_FontPath, 14);//2
	plabel_k_Box_t->enableOutline(ccColor4B::BLACK, 1);
	plabel_k_Box_t->setPosition(Vec2(115, 98));

	plabel_c_Box_t = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);//2
	plabel_c_Box_t->enableOutline(ccColor4B::BLACK, 1);
	plabel_c_Box_t->setPosition(Vec2(175, nTempSize.height / 2 + 20));

	pageSprite_b->addChild(plabel_blue_Box_t);
	pageSprite_b->addChild(plabel_x_Box_t);
	pageSprite_b->addChild(plabel_k_Box_t);
	pageSprite_b->addChild(plabel_c_Box_t);

	//打造按钮-----------------------------------------------------------------
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\铸造装备\\打造分页图标.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_normal_c = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_active_c = bgCur;
	btnPageBox_3 = Button::create();
	btnPageBox_3->setTouchEnabled(true);
	btnPageBox_3->loadTexturesByData(check_btn_normal_c,check_btn_active_c,check_btn_normal_c);
	btnPageBox_3->setTitleFontSize(nTempFontSize);
	//btnPageBox_1->setTitleText(UTEXT("合成",1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_3->setPosition(ccp(btnPageBox_3->getContentSize().width/2+180,m_size.height+nOffsetY));
	btnPageBox_3->setTag(COMBTN_PAGE_DAZHAO);
	btnPageBox_3->setTagbyKey("3");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_3->addTouchEventListener(this,toucheventselector(KuiCompoundItem::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_3);

	//打造分页
	_PageLayer_3 = Layer::create();
	_PageLayer_3->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_3);

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\铸造装备\\分页打造.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_c = CCSprite::createWithTexture(bgCur);
	//pageSprite_a->setAnchorPoint(ccp(0,0));
	pageSprite_c->setPosition(ccp(m_size.width/2,m_size.height/2-10));
	_PageLayer_3->addChild(pageSprite_c,-1);

	plabel_blue_Box_d = Label::createWithTTF(translate(strCoreInfo["Label_Blue_Item"].c_str()).c_str(), _language_FontPath, 14);//0
	plabel_blue_Box_d->enableOutline(ccColor4B::BLACK, 1);
	plabel_blue_Box_d->setPosition(Vec2(110, nTempSize.height / 2 + 20));

	plabel_x_Box_d = Label::createWithTTF(translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str(), _language_FontPath, 14);//1
	plabel_x_Box_d->enableOutline(ccColor4B::BLACK, 1);
	plabel_x_Box_d->setPosition(Vec2(195, 210));

	pageSprite_c->addChild(plabel_blue_Box_d);
	pageSprite_c->addChild(plabel_x_Box_d);

	//镶嵌按钮-----------------------------------------------------------------
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\铸造装备\\镶嵌分页图标.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_normal_d = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_active_d = bgCur;
	btnPageBox_4 = Button::create();
	btnPageBox_4->setTouchEnabled(true);
	btnPageBox_4->loadTexturesByData(check_btn_normal_d,check_btn_active_d,check_btn_normal_d);
	btnPageBox_4->setTitleFontSize(nTempFontSize);
	//btnPageBox_1->setTitleText(UTEXT("合成",1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_4->setPosition(ccp(btnPageBox_4->getContentSize().width/2+260,m_size.height+nOffsetY));
	btnPageBox_4->setTag(COMBTN_PAGE_XIANGQIAN);
	btnPageBox_4->setTagbyKey("4");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_4->addTouchEventListener(this,toucheventselector(KuiCompoundItem::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_4);

	//镶嵌分页
	_PageLayer_4 = Layer::create();
	_PageLayer_4->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_4);

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\铸造装备\\分页镶嵌.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_d = CCSprite::createWithTexture(bgCur);
	//pageSprite_a->setAnchorPoint(ccp(0,0));
	pageSprite_d->setPosition(ccp(m_size.width/2,m_size.height/2-10));
	_PageLayer_4->addChild(pageSprite_d,-1);

	plabel_blue_Box_x = Label::createWithTTF(translate(strCoreInfo["Label_Purple_Item"].c_str()).c_str(), _language_FontPath, 14);//0
	plabel_blue_Box_x->enableOutline(ccColor4B::BLACK, 1);
	plabel_blue_Box_x->setPosition(Vec2(55, nTempSize.height / 2 + 20));

	plabel_x_Box_x = Label::createWithTTF(translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str(), _language_FontPath, 14);//1
	plabel_x_Box_x->enableOutline(ccColor4B::BLACK, 1);
	plabel_x_Box_x->setPosition(Vec2(115, 155));

	plabel_k_Box_x = Label::createWithTTF(translate(strCoreInfo["Label_Ore"].c_str()).c_str(), _language_FontPath, 14);//2
	plabel_k_Box_x->enableOutline(ccColor4B::BLACK, 1);
	plabel_k_Box_x->setPosition(Vec2(115, 115));

	plabel_c_Box_x = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);//2
	plabel_c_Box_x->enableOutline(ccColor4B::BLACK, 1);
	plabel_c_Box_x->setPosition(Vec2(175, nTempSize.height / 2 + 20));

	pageSprite_d->addChild(plabel_blue_Box_x);
	pageSprite_d->addChild(plabel_x_Box_x);
	pageSprite_d->addChild(plabel_k_Box_x);
	pageSprite_d->addChild(plabel_c_Box_x);

	//图谱按钮-----------------------------------------------------------------
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\铸造装备\\图谱分页图标.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_normal_e = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_btn_active_e = bgCur;
	btnPageBox_5 = Button::create();
	btnPageBox_5->setTouchEnabled(true);
	btnPageBox_5->loadTexturesByData(check_btn_normal_e,check_btn_active_e,check_btn_normal_e);
	btnPageBox_5->setTitleFontSize(nTempFontSize);
	//btnPageBox_1->setTitleText(UTEXT("合成",1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_5->setPosition(ccp(btnPageBox_5->getContentSize().width/2+340,m_size.height+nOffsetY));
	btnPageBox_5->setTag(COMBTN_PAGE_TUPU);
	btnPageBox_5->setTagbyKey("5");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_5->addTouchEventListener(this,toucheventselector(KuiCompoundItem::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_5);

	//图谱分页
	_PageLayer_5 = Layer::create();
	_PageLayer_5->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_5);

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\铸造装备\\分页图谱.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_e = CCSprite::createWithTexture(bgCur);
	//pageSprite_a->setAnchorPoint(ccp(0,0));
	pageSprite_e->setPosition(ccp(m_size.width/2,m_size.height/2-10));
	_PageLayer_5->addChild(pageSprite_e,-1);

	plabel_x_Box_tp = Label::createWithTTF(translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str(), _language_FontPath, 14); //玄晶
	plabel_x_Box_tp->enableOutline(ccColor4B::BLACK, 1);
	plabel_x_Box_tp->setPosition(Vec2(159, 120));

	plabel_t_Box_tp  = Label::createWithTTF(translate(strCoreInfo["Label_DoPho"].c_str()).c_str(), _language_FontPath, 14);//图谱
	plabel_t_Box_tp->enableOutline(ccColor4B::BLACK, 1);
	plabel_t_Box_tp->setPosition(Vec2(68, 120));

	plabel_c_Box_tp = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);//多容器材料
	plabel_c_Box_tp->enableOutline(ccColor4B::BLACK, 1);
	plabel_c_Box_tp->setPosition(Vec2(110, 120));

	plabel_item_Box_1 = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);
	plabel_item_Box_1->enableOutline(ccColor4B::BLACK, 1);
	plabel_item_Box_1->setPosition(Vec2(175, 188));

	plabel_item_Box_2 = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);
	plabel_item_Box_2->enableOutline(ccColor4B::BLACK, 1);
	plabel_item_Box_2->setPosition(Vec2(195, 120));

	plabel_item_Box_3 = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);
	plabel_item_Box_3->enableOutline(ccColor4B::BLACK, 1);
	plabel_item_Box_3->setPosition(Vec2(175, 60));

	plabel_item_Box_4 = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);
	plabel_item_Box_4->enableOutline(ccColor4B::BLACK, 1);
	plabel_item_Box_4->setPosition(Vec2(49, 60));

	plabel_item_Box_5 = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);
	plabel_item_Box_5->enableOutline(ccColor4B::BLACK, 1);
	plabel_item_Box_5->setPosition(Vec2(25, 120));

	plabel_item_Box_6 = Label::createWithTTF(translate(strCoreInfo["Label_Material"].c_str()).c_str(), _language_FontPath, 14);
	plabel_item_Box_6->enableOutline(ccColor4B::BLACK, 1);
	plabel_item_Box_6->setPosition(Vec2(49, 188));

	pageSprite_e->addChild(plabel_x_Box_tp);
	pageSprite_e->addChild(plabel_t_Box_tp);
	pageSprite_e->addChild(plabel_c_Box_tp);
	pageSprite_e->addChild(plabel_item_Box_1);
	pageSprite_e->addChild(plabel_item_Box_2);
	pageSprite_e->addChild(plabel_item_Box_3);
	pageSprite_e->addChild(plabel_item_Box_4);
	pageSprite_e->addChild(plabel_item_Box_5);
	pageSprite_e->addChild(plabel_item_Box_6);


	//\Ui\Ui3\铸造装备界面.ini
	if (_descIni.Load("\\Ui\\Ui3\\铸造装备界面.ini"))
	{
	   _descIni.GetString("RuleInfo","Compound","",nMsgInfo,sizeof(nMsgInfo));
	   pDesclabel=LabelTTF::create(translate(nMsgInfo).c_str(),_language_FontPath,12,CCSizeMake(150,m_size.height-50),kCCTextAlignmentLeft);
	   pDesclabel->setAnchorPoint(ccp(0,0));
	   pDesclabel->setColor(ccc3(0,255,255));
	   pDesclabel->setPosition(ccp(m_size.width-170,10));
	   ParentNode_ItemEx->addChild(pDesclabel,1);
	}
	_curPage = COMBTN_PAGE_HECHENG;
	_curPartPage = COMBTN_PAGE_HECHENG_A;
	if (operatio_Menu)
	    operatio_Menu->setVisible(false);
	changePage();
	_PageLayer_1->setVisible(true);
	_PageLayer_2->setVisible(false);
	_PageLayer_3->setVisible(false);
	_PageLayer_4->setVisible(false);
	_PageLayer_5->setVisible(false);
	setBtnTouchEnble(1,true);
	setBtnTouchEnble(2,false);
	setBtnTouchEnble(3,false);
	setBtnTouchEnble(4,false);
	setBtnTouchEnble(5,false);
	//m_StartPos.x =giveBoxPosition.x+giveBoxSize.width/2+25.0f;    //+ITEM_CELL_SIZE/2;
	//m_StartPos.y =itemBox->getPosition().y/2-itemBoxSize.width/2+20;//+ITEM_CELL_SIZE/2;

}

void KuiCompoundItem::menuTanCallback(CCObject* pSender)
{
	if (!pSender) return;

	char str[128] = { 0 };

	CCMenuItem * nCurMenuTtem= (CCMenuItem *)pSender;

	if (nCurMenuTtem)
	{
		switch(nCurMenuTtem->getCustomTag())
		{
		case 1://提炼玄晶
			{
				_curPartPage = COMBTN_PAGE_HECHENG_A;
				_descIni.GetString("RuleInfo","Compound","",nMsgInfo,sizeof(nMsgInfo));
				if (pDesclabel)
					pDesclabel->setString(translate(nMsgInfo).c_str());
				if (plabel_Box1)
				    plabel_Box1->setString(translate(strCoreInfo["Label_Ring"].c_str()).c_str());

				if (plabel_Box2)
					plabel_Box2->setString(translate(strCoreInfo["Label_Necklace"].c_str()).c_str());

				if (plabel_Box3)
					plabel_Box3->setString(translate(strCoreInfo["Label_Pendant"].c_str()).c_str());

				t_sprintf(str, "%s", translate(strCoreInfo["Label_Choose_Refined_By_Blue_GemStone"].c_str()).c_str());
				ccMessageBox_new(str,"",true);
			}
			break;
		case 2://升级玄晶
			{
				_curPartPage = COMBTN_PAGE_HECHENG_B;
			    _descIni.GetString("RuleInfo","UpCryolite","",nMsgInfo,sizeof(nMsgInfo));
				if (pDesclabel)
				    pDesclabel->setString(translate(nMsgInfo).c_str());

				t_sprintf(str, "%s %s", translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str(), translate(strCoreInfo["Label_Ore"].c_str()).c_str());

				if (plabel_Box1)
					plabel_Box1->setString(str);

				if (plabel_Box2)
					plabel_Box2->setString(str);

				if (plabel_Box3)
					plabel_Box3->setString(str);

				t_sprintf(str, "%s %s", translate(strCoreInfo["Label_Choose_LevelUp_By_Blue_GemStone"].c_str()).c_str());

				ccMessageBox_new(str,"",true);
			}
			break;
		case 3://升级属性矿石
			{
				_curPartPage = COMBTN_PAGE_HECHENG_C;
				_descIni.GetString("RuleInfo","UpPropMine","",nMsgInfo,sizeof(nMsgInfo));
				if (pDesclabel)
					pDesclabel->setString(translate(nMsgInfo).c_str());

				t_sprintf(str, "%s", translate(strCoreInfo["Label_Attribute_Ore"].c_str()).c_str());

				if (plabel_Box1)
					plabel_Box1->setString(str);

				if (plabel_Box2)
					plabel_Box2->setString(str);

				if (plabel_Box3)
					plabel_Box3->setString(str);

				t_sprintf(str, "%s", translate(strCoreInfo["Label_Choose_LevelUp_By_Attribute_Ore"].c_str()).c_str());

				ccMessageBox_new(str,"",true);
			}
			break;
		default:
			break;
		}
	}

	if  (operatio_Menu)
	{
		if (operatio_Menu->isVisible())
		{
			//tan_Menu->setTouchEnabled(false);
			operatio_Menu->setVisible(false);
		}
	}
}

void KuiCompoundItem::touchPageBtnEvent(CCObject *pSender, TouchEventType type)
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
				case COMBTN_PAGE_HECHENG:
					{//合成
						if (custom_button)
							custom_button->setTitleText(translate(strCoreInfo["Btn_Refined"].c_str()).c_str());

						if (pDesclabel)
						{
						  _descIni.GetString("RuleInfo","Compound","",nMsgInfo,sizeof(nMsgInfo));
						  pDesclabel->setString(translate(nMsgInfo).c_str());
						}

						changePage();
						_curPage = COMBTN_PAGE_HECHENG;
						_curPartPage = COMBTN_PAGE_HECHENG_A;
						_PageLayer_1->setVisible(true);
						operatio_Menu->setVisible(true);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,true);
						setBtnTouchEnble(2,false);
						setBtnTouchEnble(3,false);
						setBtnTouchEnble(4,false);
						setBtnTouchEnble(5,false);

					}
					break;
				case COMBTN_PAGE_TIQU:
					{//提取
						if (custom_button)
							custom_button->setTitleText(translate(strCoreInfo["Btn_Extract"].c_str()).c_str());

						if (pDesclabel)
						{
							_descIni.GetString("RuleInfo","Distill","",nMsgInfo,sizeof(nMsgInfo));
							pDesclabel->setString(translate(nMsgInfo).c_str());
						}

						changePage();
						_curPage = COMBTN_PAGE_TIQU;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(true);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,false);
						setBtnTouchEnble(2,true);
						setBtnTouchEnble(3,false);
						setBtnTouchEnble(4,false);
						setBtnTouchEnble(5,false);
					}
					break;
				case COMBTN_PAGE_DAZHAO:
					{//打造
						if (custom_button)
							custom_button->setTitleText(translate(strCoreInfo["Btn_Manufacture"].c_str()).c_str());

						if (pDesclabel)
						{
							_descIni.GetString("RuleInfo","Forge","",nMsgInfo,sizeof(nMsgInfo));
							pDesclabel->setString(translate(nMsgInfo).c_str());
						}

						changePage();
						_curPage = COMBTN_PAGE_DAZHAO;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(true);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,false);
						setBtnTouchEnble(2,false);
						setBtnTouchEnble(3,true);
						setBtnTouchEnble(4,false);
						setBtnTouchEnble(5,false);
					}
					break;
				case COMBTN_PAGE_XIANGQIAN:
					{//镶嵌
						if (custom_button)
							custom_button->setTitleText(translate(strCoreInfo["Btn_Inlay"].c_str()).c_str());

						if (pDesclabel)
						{
							_descIni.GetString("RuleInfo","Enchase","",nMsgInfo,sizeof(nMsgInfo));
							pDesclabel->setString(translate(nMsgInfo).c_str());
						}

						changePage();
						_curPage = COMBTN_PAGE_XIANGQIAN;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(true);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,false);
						setBtnTouchEnble(2,false);
						setBtnTouchEnble(3,false);
						setBtnTouchEnble(4,true);
						setBtnTouchEnble(5,false);
					}
					break;
				case COMBTN_PAGE_TUPU:
					{//图谱
						if (custom_button)
							custom_button->setTitleText(translate(strCoreInfo["Btn_Melt"].c_str()).c_str());
						if (pDesclabel)
						{
							_descIni.GetString("RuleInfo","Atlas","",nMsgInfo,sizeof(nMsgInfo));
							pDesclabel->setString(translate(nMsgInfo).c_str());
						}

						changePage();
						_curPage = COMBTN_PAGE_TUPU;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(true);
						setBtnTouchEnble(1,false);
						setBtnTouchEnble(2,false);
						setBtnTouchEnble(3,false);
						setBtnTouchEnble(4,false);
						setBtnTouchEnble(5,true);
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
				if  (nTbtn->getTag()==COMBTN_PAGE_HECHENG)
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

void KuiCompoundItem::changePage()
{

	Layer *ParentNode_Item=NULL;
	switch(_curPage)
	{
	case COMBTN_PAGE_HECHENG:
		ParentNode_Item = _PageLayer_1;
		break;
	case COMBTN_PAGE_TIQU:
		ParentNode_Item = _PageLayer_2;
		break;
	case COMBTN_PAGE_DAZHAO:
		ParentNode_Item = _PageLayer_3;
		break;
	case COMBTN_PAGE_XIANGQIAN:
		ParentNode_Item = _PageLayer_4;
		break;
	case COMBTN_PAGE_TUPU:
		ParentNode_Item = _PageLayer_5;
		break;
	default:
		return;
	}
	int nCount=2;
	if  (_curPage==COMBTN_PAGE_TUPU)
		nCount=7;

	_ItemData::iterator it;
	for( it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId>0 && it->second.uId<MAX_ITEM)
		{////重置某技能的加成
			Player[CLIENT_PLAYER_INDEX].m_ItemList.setLock(it->second.uId ,0);

			char nKey[64];
			if  (it->second.nindex>nCount)
				sprintf(nKey,"item_%u_%d_%d_color",Item[it->second.uId].GetID(),it->second.DataX,it->second.DataY);
			else
				sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID());
			std::string nColorKey = nKey;
			ParentNode_Item->removeChildByTagKey(nColorKey,true);

			if  (it->second.nindex>nCount)
				sprintf(nKey,"item_%u_%d_%d",Item[it->second.uId].GetID(),it->second.DataX,it->second.DataY);
			else
				sprintf(nKey,"item_%u",Item[it->second.uId].GetID());

			std::string nItemKey = nKey;
			ParentNode_Item->removeChildByTagKey(nItemKey,true);


			nItemCom.Uid[it->second.nindex]=0;

			if (g_GameWorld)
			{   
				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre    = it->second.uGenre;
				Obj.Obj.uId       = it->second.uId;
				Obj.Region.h      = it->second.DataX;
				Obj.Region.v      = it->second.DataY;
				Obj.Region.Width  = it->second.DataW;
				Obj.Region.Height = it->second.DataH;
				Obj.eContainer    = UOC_ITEM_DAZAO;

				if (it->second.nindex>nCount)     //多容器材料的
					Player[CLIENT_PLAYER_INDEX].m_ItemList.PickUpItem(Obj.Region.h,Obj.Region.v,Obj.Obj.uId ,Obj.Region.Width,Obj.Region.Height,room_cailiao);

				ItemPos	sItemPos;
				int  nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[it->second.uId].GetID());
				if  (nIdx>0)
				{
					Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx,&sItemPos);
					Obj.Region.h      = sItemPos.nX;
					Obj.Region.v      = sItemPos.nY;
					g_GameWorld->upItemDataUi(&Obj,NULL,0);
				}
			}
		}
	}

	memset(&nItemCom, 0, sizeof(ItemCounmd));
	m_ItemData.clear();
}

void KuiCompoundItem::setBtnTouchEnble(int index,bool enble)
{
	switch(index)
	{
	case 1:
		{

		}
		break;
	case 3:
		{

		}
		break;
	case 2:
		{

		}
		break;
	case 4:
		{

		}
		break;
	case 5:
		{

		}
		break;
	default:
		break;
	}
}
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiCompoundItem::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	CCPoint nStartPos;
	nStartPos.x = m_size.width/2+20;
	nStartPos.y = m_size.height/2;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	//关闭
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\铸造装备\\关闭.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiCompoundItem::closePopLayer));
	closeConfirm->setPosition(ccp(m_size.width/2,13));

	CCMenu * menu = CCMenu::create(closeConfirm,NULL);
	menu->setPosition(ccp(0,0)); //菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里

	custom_button = Button::create();
	//custom_button->setAnchorPoint(ccp(0,0));
	custom_button->setName("TextButton");
	custom_button->setTouchEnabled(true);
	custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
	custom_button->setScale9Enabled(true);
	custom_button->setTitleFontSize(14);
	custom_button->setTitleText(translate(strCoreInfo["Btn_Refined"].c_str()).c_str());
	custom_button->setSize(CCSizeMake(custom_button->getTitleContentSize().width,20));
	custom_button->setTitleAlignment(kCCTextAlignmentLeft);
	custom_button->setTitleColor(Color3B::YELLOW);
	custom_button->setPosition(ccp(m_size.width-140,40));
	custom_button->setTag(1);
	custom_button->addTouchEventListener(this,toucheventselector(KuiCompoundItem::touchOperatioEvent));
	m_pMainLayer->addChild(custom_button);


	Button* change_button = Button::create();
	//custom_button->setAnchorPoint(ccp(0,0));
	change_button->setName("TextButton");
	change_button->setTouchEnabled(true);
	change_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
	change_button->setScale9Enabled(true);
	change_button->setTitleFontSize(14);
	change_button->setTitleText(translate(strCoreInfo["Btn_Cancel"].c_str()).c_str());
	change_button->setSize(CCSizeMake(custom_button->getTitleContentSize().width,20));
	change_button->setTitleAlignment(kCCTextAlignmentLeft);
	change_button->setTitleColor(Color3B::YELLOW);
	change_button->setPosition(ccp(m_size.width-70,40));
	change_button->setTag(2);
	change_button->addTouchEventListener(this,toucheventselector(KuiCompoundItem::touchOperatioEvent));
	m_pMainLayer->addChild(change_button);

}


void KuiCompoundItem::touchOperatioEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;

	char str[128] = { 0 };

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;

				if (nTbtn->getTag()==1)
				{//确定按扭 
					switch(_curPage)
					{
					case COMBTN_PAGE_HECHENG:
						{   
							if  (nItemCom.Uid[0]<=0 || nItemCom.Uid[1]<=0||nItemCom.Uid[2]<=0)
						    {
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_LessMaterial"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
						    }

							switch(_curPartPage)
							{
							case COMBTN_PAGE_HECHENG_A:
								{
									 g_pCoreShell->OperationRequest(GOI_COMPITEM_COM,(long)(&nItemCom),1);  //提炼玄晶
								}
								break;
							case COMBTN_PAGE_HECHENG_B:
								{
									g_pCoreShell->OperationRequest(GOI_COMPITEM_COM,(long)(&nItemCom),2);  //升级玄晶
								}
								break;
							case COMBTN_PAGE_HECHENG_C:
								{
									g_pCoreShell->OperationRequest(GOI_COMPITEM_COM,(long)(&nItemCom),3);  //升级属性
								}
								break;
							default:
								break;
							}						changePage();
						}
						break;
					case COMBTN_PAGE_TIQU:
						{
							int count=0;
							for (int i=0;i<16;i++)
							{
								if  (nItemCom.Uid[i]>0)
									count++;
							}

							if  (nItemCom.Uid[0]<=0 || nItemCom.Uid[1]<=0||nItemCom.Uid[2]<=0)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_LessMaterial"].c_str()).c_str());
								ccMessageBox_new(str, "", true);
								break;
							}

							nItemCom.nMun = count;
							g_pCoreShell->OperationRequest(GOI_COMPITEM_DISTILL,(long)(&nItemCom),count); //提取
							changePage();
						}
						break;
					case COMBTN_PAGE_DAZHAO:
						{
							int count=0;
							for (int i=0;i<16;i++)
							{
								if  (nItemCom.Uid[i]>0)
									count++;
							}

							if  (nItemCom.Uid[0]<=0 || nItemCom.Uid[1]<=0)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_LessMaterial"].c_str()).c_str());
								ccMessageBox_new(str, "", true);
								break;
							}

							nItemCom.nMun = count;
							g_pCoreShell->OperationRequest(GOI_COMPITEM_FORGE,(long)(&nItemCom),count);  //打造
							changePage();
						}
						break;
					case COMBTN_PAGE_XIANGQIAN:
						{
							int count=0;
							for (int i=0;i<16;i++)
							{
								if  (nItemCom.Uid[i]>0)
									count++;
							}
							if  (nItemCom.Uid[0]<=0 || nItemCom.Uid[1]<=0 || nItemCom.Uid[2]<=0)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_LessMaterial"].c_str()).c_str());
								ccMessageBox_new(str, "", true);
								break;
							}
							nItemCom.nMun = count;
							g_pCoreShell->OperationRequest(GOI_COMPITEM_ENCHASE,(long)(&nItemCom),count);  // 镶套
							changePage();
						}
						break;
					case COMBTN_PAGE_TUPU:
						{//0--5为图谱中的要求材料  6 为图谱 7为玄晶  8-15 为辅助材料
							int count=0;
							for (int i=0;i<16;i++)
							{
								if  (nItemCom.Uid[i]>0)
									count++;
							}

							if  (nItemCom.Uid[0]<=0 || nItemCom.Uid[1]<=0 || nItemCom.Uid[2]<=0\
								|| nItemCom.Uid[3]<=0|| nItemCom.Uid[4]<=0|| nItemCom.Uid[5]<=0\
								|| nItemCom.Uid[6]<=0|| nItemCom.Uid[7]<=0)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_LessMaterial"].c_str()).c_str());
								ccMessageBox_new(str, "", true);
								break;
							}


							nItemCom.nMun = count;
							g_pCoreShell->OperationRequest(GOI_COMPITEM_ALTAL,(long)(&nItemCom),count,0); //0为融合 1 图谱预览
							changePage();
						}
						break;
					default:
						return;
					}
				}
				else if (nTbtn->getTag()==2)
				{//取消按钮
					changePage();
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
//关闭弹出框
void KuiCompoundItem::closePopLayer(CCObject * pSender)
{
	changePage();

	if  (!pSender)
	{
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(NULL);
	}
	else
	{
		CCNode * node = dynamic_cast<CCNode *>(pSender);
		//node->setTag(3000);//设置tag，在调用层可以获取到
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(node);
	}

	this->removeFromParent();
}

void KuiCompoundItem::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮

	//if (nDownTime)
	//{ 
	//	unsigned int nBackTime = nDownTime;
	//	nDownTime =  g_SubWorldSet.GetGameTime();//pInfo.npTime;
	//	if ((nDownTime-nBackTime) < 6)
	//	{//是双击
	//		nDownTime =0;
	//		btnCallBackFunc_quxia(NULL);
	//		return;
	//	}
	//	else
	//		nDownTime =g_SubWorldSet.GetGameTime();
	//}
	//else
	//	nDownTime= g_SubWorldSet.GetGameTime();

	m_descPadIsOpen = false;


}

CCRect KuiCompoundItem::getRectItem(CCNode* pNode)
{
	//CCRect  rc;
	//rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//rc.size       = pNode->getContentSize();
	//return rc;
	CCRect  rc;
	rc.origin     = ((KuiEffect *)pNode)->getDialogPosition(); //这个因该是图内偏移
	rc.size       = ((KuiEffect *)pNode)->getDialogSize();
	rc.origin.x   = m_origin.x-m_size.width/2+rc.origin.x;
	rc.origin.y   = m_origin.y-m_size.height/2+rc.origin.y;
	return rc;
}

void KuiCompoundItem::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_ItemEx->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_ItemEx->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}


	if (!m_bScrolling) return;
	m_bScrolling = false;

}

//移动中
void KuiCompoundItem::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

//触摸函数onTouchBegan，返回true
bool KuiCompoundItem::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Task->getContentSize().width*/,m_size.height/* ParentNode_Task->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	m_origin = ParentNode_ItemEx->getPosition();


	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCSprite * SkillNode =NULL;
	KuiEffect *nCurColorlayer = NULL;
	bool isthis = false;
	Layer *ParentNode_Item=NULL;
	switch(_curPage)
	{
	case COMBTN_PAGE_HECHENG:
		ParentNode_Item = _PageLayer_1;
		break;
	case COMBTN_PAGE_TIQU:
		ParentNode_Item = _PageLayer_2;
		break;
	case COMBTN_PAGE_DAZHAO:
		ParentNode_Item = _PageLayer_3;
		break;
	case COMBTN_PAGE_XIANGQIAN:
		ParentNode_Item = _PageLayer_4;
		break;
	case COMBTN_PAGE_TUPU:
		ParentNode_Item = _PageLayer_5;
		break;
	default:
		return true;
	}
	int nCount = 2;
	if  (_curPage==COMBTN_PAGE_TUPU)
		nCount=7;

	_ItemData::iterator it;
	for( it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId>0 && it->second.uId<MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			if  (it->second.nindex>nCount)
				sprintf(nKey,"item_%u_%d_%d_color",Item[it->second.uId].GetID(),it->second.DataX,it->second.DataY);
			else
			    sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
			if  (it->second.nindex>nCount)
				sprintf(nKey,"item_%u_%d_%d",Item[it->second.uId].GetID(),it->second.DataX,it->second.DataY);
			else
			    sprintf(nKey,"item_%u",Item[it->second.uId].GetID());

			std::string nItemKey = nKey;

			SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
			if  (nCurColorlayer)
			{
				if (getRectItem(nCurColorlayer).containsPoint(location))
				{//点中了
					if (SkillNode)
					{
						SkillNode->setColor(Color3B::RED);

						nstrCurSelItemKey =nItemKey;

						unsigned int curTime = g_SubWorldSet.GetGameTime();
						unsigned int  nBakChickTime_ = SkillNode->getCustomTag();
						if (nBakChickTime_ > 0 && curTime - nBakChickTime_ <= 18)
						{//间隔２秒 双击
							btnCallBackFunc_quxia(NULL);
							return true;
						}
						SkillNode->setCustomTag(curTime);
						it->second.nRect  = getRectItem(nCurColorlayer);
						//m_ItemData[nItemKey].nindex = -1;
						CCLayer * sDescLayer = KuiItemdesc::create(it->second,this,callfuncN_selector(KuiCompoundItem::closeItemPadCallback),0,BTN_ITME_BAOFU);
						m_descPadIsOpen = true;

						isthis = true;
						this->addChild(sDescLayer,2,1001);
					}
				}
				else
				{
					if (!isthis) //点中了,就不归零
						nstrCurSelItemKey ="";
					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //默认颜色
				}
			}

		}
	}
	return true;
}


void KuiCompoundItem::btnCallBackFunc_quxia(CCObject * pSender)
{
	char str[128] = { 0 };

	if  (nstrCurSelItemKey=="" || m_ItemData.count(nstrCurSelItemKey)<=0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str,"",true);
		return;
	}
	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		ccMessageBox_new(str,"",true);
		return;
	}

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_DAZAO;

	Player[CLIENT_PLAYER_INDEX].m_ItemList.setLock(Obj.Obj.uId ,0);
	//同步到服务器
	//Player[CLIENT_PLAYER_INDEX].ApplyLockItem(Obj.Obj.uId ,0);

	Layer *ParentNode_Item=NULL;
	switch(_curPage)
	{
	case COMBTN_PAGE_HECHENG:
		ParentNode_Item = _PageLayer_1;
		break;
	case COMBTN_PAGE_TIQU:
		ParentNode_Item = _PageLayer_2;
		break;
	case COMBTN_PAGE_DAZHAO:
		ParentNode_Item = _PageLayer_3;
		break;
	case COMBTN_PAGE_XIANGQIAN:
		ParentNode_Item = _PageLayer_4;
		break;
	case COMBTN_PAGE_TUPU:
		ParentNode_Item = _PageLayer_5;
		break;
	default:
		return;
	}

    int nCount = 2;
	if  (_curPage==COMBTN_PAGE_TUPU)
		nCount=7;

	if (m_ItemData[nstrCurSelItemKey].nindex>nCount)     //多容器材料的
		Player[CLIENT_PLAYER_INDEX].m_ItemList.PickUpItem(Obj.Region.h,Obj.Region.v,Obj.Obj.uId ,Obj.Region.Width,Obj.Region.Height,room_cailiao);
	
	char nKey[64];
	if (m_ItemData[nstrCurSelItemKey].nindex>nCount)
		 sprintf(nKey,"item_%u_%d_%d_color",Item[Obj.Obj.uId].GetID(),m_ItemData[nstrCurSelItemKey].DataX,m_ItemData[nstrCurSelItemKey].DataY);
	else
	     sprintf(nKey,"item_%u_color",Item[Obj.Obj.uId].GetID());

	std::string nColorKey = nKey;
	ParentNode_Item->removeChildByTagKey(nColorKey,true);

	if (m_ItemData[nstrCurSelItemKey].nindex>nCount)
		sprintf(nKey,"item_%u_%d_%d",Item[Obj.Obj.uId].GetID(),m_ItemData[nstrCurSelItemKey].DataX,m_ItemData[nstrCurSelItemKey].DataY);
	else
	    sprintf(nKey,"item_%u",Item[Obj.Obj.uId].GetID());

	std::string nItemKey = nKey;
	ParentNode_Item->removeChildByTagKey(nItemKey,true);

	nItemCom.Uid[m_ItemData[nstrCurSelItemKey].nindex]=0;

	if (g_GameWorld)
	{   
		ItemPos	sItemPos;

		int  nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[Obj.Obj.uId].GetID());
		if  (nIdx>0)
		{
			Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx,&sItemPos);
			Obj.Region.h      = sItemPos.nX;
			Obj.Region.v      = sItemPos.nY;
			g_GameWorld->upItemDataUi(&Obj,NULL,0);
		}
	}

	nstrCurSelItemKey="";
}

bool KuiCompoundItem::getPadCondition(int nIndex)
{
	bool IsTrue=false;

	if  (nIndex<=0 || nIndex>=MAX_ITEM) return IsTrue;

	char str[128] = { 0 };

	int nIdx1= nItemCom.Uid[0]; //装备
	int nIdx2= nItemCom.Uid[1]; //材料１　玄晶
	int nIdx3= nItemCom.Uid[2]; //材料１　原石
	int nGen =Item[nIndex].GetGenre();
	int nDetail=Item[nIndex].GetDetailType();
	int nPart=Item[nIndex].GetParticular();
	switch (_curPage)
	{
	case COMBTN_PAGE_HECHENG:
		{//合成面板 0 1 2
			switch(_curPartPage)
			{
			case COMBTN_PAGE_HECHENG_A:
				{
					if  (nGen!=item_equip)
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}

					if  (!Item[nIndex].IsBlue())
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}

					if (nDetail==3)
					{
						if  (nIdx1)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemRingError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
						IsTrue=true;
					}
					else if (nDetail==4)
					{
						if  (nIdx2)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemNecklaceError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
						IsTrue=true;
					}
					else if (nDetail==9)
					{
						if  (nIdx3)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemPendantError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
						IsTrue=true;
					}
					else
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;//已经存在
					}
				}
				break;
			case COMBTN_PAGE_HECHENG_B:
				{
					if  (nGen==item_equip)
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueGemStoneNumError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
					if  (nGen==item_task || nGen==item_mine)
					{
						if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
						{
							if (nIdx1<=0 || nIdx2<=0 || nIdx3<=0)
								IsTrue=true;
						}
						else
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameBlueGemStoneError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}
					}
					else
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameBlueGemStoneError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
				}
				break;
			case COMBTN_PAGE_HECHENG_C:
				{
					if  (nGen==item_equip)
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameOreError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
					if  (nGen==item_task || nGen==item_mine)
					{
						if (nGen == item_mine && nPart >= 200 && nPart <= 205)  
						{
							if (nIdx1<=0 || nIdx2<=0 || nIdx3<=0)
								IsTrue=true;
						}
						else
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameOreError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}
					}
					else
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameOreError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
				}
				break;
			default:
				break;
			}
		}
		break;
	case COMBTN_PAGE_TIQU:
		{//提取　属性矿石　蓝装
			if  (nGen==item_equip)
			{
				if  (nIdx1)
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					 break;//已经存在
				}
				if  (!Item[nIndex].IsBlue())
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
			         break;
				}
				//返回可以放置
				IsTrue=true;
			}
			else
			{//不是装备
				if  (nGen==item_task || nGen==item_mine)
				{
					if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
					{
						if  (nIdx2)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueGemStoneNumError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
						IsTrue=true;
					}
					else if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Stone"].c_str()).c_str())|| strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Ore"].c_str()).c_str()))
					{
						if  (nIdx3)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemStoneOrOreError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
						IsTrue=true;
					}
					else
					{//就是其他的材料 多材料容器
					   int nCount=0;
					   int i;
                       for (i=3;i<11;i++)
					   {
						  if  (nItemCom.Uid[i]>0)
							  nCount++;
					   }
					   if  (nCount>=8)
					   {
						   t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
						   ccMessageBox_new(str,"",true);
						   break;
					   }

					   if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_PhucDuyen"].c_str()).c_str()) ||strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Glass_Gem"].c_str()).c_str()))
					   {
						   //返回可以放置
						   IsTrue=true;
					   }
					   else
					   {
						   t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemMissStoneError"].c_str()).c_str());
						   ccMessageBox_new(str,"",true);
						   break;
					   }

					}
				}
				else
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemUpgradeBlueError"].c_str()).c_str());
				  ccMessageBox_new(str,"",true);
				  break;
				}
			}
		}
		break;
	case COMBTN_PAGE_DAZHAO:
		{//打造　打孔　　蓝装 玄晶
			if  (nGen==item_equip)
			{
				if  (nIdx1)
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;//已经存在
				}
				if  (!Item[nIndex].IsBlue())
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;
				}
				//返回可以放置
				IsTrue=true;
			}
			else
			{//不是装备
				if  (nGen==item_task || nGen==item_mine)
				{
					if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
					{
						if  (nIdx2)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueGemStoneNumError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
                          IsTrue=true;
					}
					else
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueOrGemStoneError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
				}
				else
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueOrGemStoneError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;
				}
			}
		}
		break;
	case COMBTN_PAGE_XIANGQIAN:
		{//镶嵌　　紫装
			if  (nGen==item_equip)
			{
				if  (nIdx1)
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;//已经存在
				}
				if  (!Item[nIndex].IsPurple())
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;
				}
				//返回可以放置
				IsTrue=true;
			}
			else
			{//不是装备
				if  (nGen==item_task || nGen==item_mine)
				{
					if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
					{
						if  (nIdx2)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueGemStoneNumError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
						IsTrue=true;
					}
					else if (nGen == item_mine && nPart >= 200 && nPart <= 205)  
					//else if (strstr(Item[nIndex].GetName(),"矿石"))
					{
						if  (nIdx3)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemOreError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;//已经存在
						}
						//返回可以放置
						IsTrue=true;
					}
					else
					{//就是其他的材料 多材料容器
						int nCount=0;
						int i;
						for (i=3;i<11;i++)
						{
							if  (nItemCom.Uid[i]>0)
								nCount++;
						}
						if  (nCount>=8)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}

						if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_PhucDuyen"].c_str()).c_str()) ||strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Glass_Gem"].c_str()).c_str()))
						{
							//返回可以放置
							IsTrue=true;
						}
						else
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemMissStoneError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}

					}
				}
				else
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemUpgradePurpleError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;
				}
			}
		}
		break;
	case COMBTN_PAGE_TUPU:
		{//图谱　0--5为图谱中的要求材料  6 为图谱 7为玄晶  8-15 为辅助材料
			if  (nGen==item_equip)
			{
				t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemDoPhoOrGemStoneError"].c_str()).c_str());
				ccMessageBox_new(str,"",true);
				break;
			}

			int nIdx6= nItemCom.Uid[6]; //为图谱
			int nIdx7= nItemCom.Uid[7]; //材料１　玄晶

			if  (nGen==item_task || nGen==item_mine)
			{
				if (strstr(Item[nIndex].GetName(),translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
				{
					if (nIdx7)
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueGemStoneNumError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
					//返回可以放置
					IsTrue=true;
				}
				else if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_DoPho"].c_str()).c_str()))
				{
					if (nIdx6)
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemDoPhoError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
					//返回可以放置
					IsTrue=true;
				}
				else
				{//其他材料 
					int nCount=0;
					int i;
					if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_PhucDuyen"].c_str()).c_str()) ||strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Glass_Gem"].c_str()).c_str()))
					{
						for (i=8;i<16;i++)
						{
							if  (nItemCom.Uid[i]>0)
								nCount++;
						}

						if  (nCount>=8)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}
						//返回可以放置
						IsTrue=true;
					}
					else
					{//否则是其他的  0 - 6 的材料  这些材料放在 脚本判断
						nCount=0;

						for (i=0;i<6;i++)
						{
							if (nItemCom.Uid[i] > 0 && nItemCom.Uid[i] < MAX_ITEM)
							{
								int nTempIndex = nItemCom.Uid[i];

								int nGen_ = Item[nTempIndex].GetGenre();
								int nDetail_ = Item[nTempIndex].GetDetailType();
								int nPart_ = Item[nTempIndex].GetParticular();
								nCount++;
								if (nGen_ == nGen && nDetail_==nDetail && nPart_==nPart)
								{//已经有相同的了
									t_sprintf(str, "%s", translate(strCoreInfo["Compount_SameMaterial"].c_str()).c_str());
									ccMessageBox_new(str,NULL, true);
									return false;
								}						
							}	
						}

						if  (nCount>=6)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
							ccMessageBox_new(str, NULL,true);
							break;
						}
						//返回可以放置
						IsTrue=true;
					}

				}
			}
			else
			{
				t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemDoPhoOrGemStoneError"].c_str()).c_str());
				ccMessageBox_new(str,"",true);
				break;
			}
		}
		break;
	default:
		break;
	}
	return IsTrue;
}

void KuiCompoundItem::UpdateCurComItem(KUiObjAtRegion* pItem, int bAdd)
{
	if (!pItem) return;

	if  (pItem->Obj.uId<=0 || pItem->Obj.uId>=MAX_ITEM) return;

	char str[128] = { 0 };

	int  nIndex= pItem->Obj.uId;

	KUiDraggedObject Obj;
	Obj.uGenre = pItem->Obj.uGenre;
	Obj.uId    = pItem->Obj.uId;
	Obj.DataX  = pItem->Region.h;
	Obj.DataY  = pItem->Region.v;
	Obj.DataW  = pItem->Region.Width;
	Obj.DataH  = pItem->Region.Height;

	int nIdx1= nItemCom.Uid[0]; //装备
	int nIdx2= nItemCom.Uid[1]; //材料１　玄晶
	int nIdx3= nItemCom.Uid[2]; //材料１　原石
	int nGen    =Item[nIndex].GetGenre();
	int nDetail =Item[nIndex].GetDetailType();
	int nPart   =Item[nIndex].GetParticular();
	switch (_curPage)
	{
	case COMBTN_PAGE_HECHENG:
		{//合成面板
				switch(_curPartPage)
				{
				case COMBTN_PAGE_HECHENG_A:
					{
						if  (bAdd)
						{//增加
							/*if (nIdx1<=0)
							{
								nItemCom.Uid[0] = nIndex;
								AddObject_UpData(&Obj,0,_PageLayer_1);
							}
							else if (nIdx2<=0)
							{
								nItemCom.Uid[1] = nIndex;
								AddObject_UpData(&Obj,1,_PageLayer_1);
							}
							else if (nIdx3<=0)
							{
								nItemCom.Uid[2] = nIndex;
								AddObject_UpData(&Obj,2,_PageLayer_1);
							}
							else
							{
								ccMessageBox_new("材料已经满足!","",true);
								break;
							}
*/
							if  (nGen!=item_equip)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}

							if  (!Item[nIndex].IsBlue())
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}

							if (nDetail==3)
							{
								if  (nIdx1)
								{
									t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemRingError"].c_str()).c_str());
									ccMessageBox_new(str,"",true);
									break;//已经存在
								}
								//返回可以放置
								nItemCom.Uid[0] = nIndex;
								AddObject_UpData(&Obj,0,_PageLayer_1);
							}
							else if (nDetail==4)
							{
								if  (nIdx2)
								{
									t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemNecklaceError"].c_str()).c_str());
									ccMessageBox_new(str,"",true);
									break;//已经存在
								}
								//返回可以放置
								nItemCom.Uid[1] = nIndex;
								AddObject_UpData(&Obj,1,_PageLayer_1);
							}
							else if (nDetail==9)
							{
								if  (nIdx3)
								{
									t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemPendantError"].c_str()).c_str());
									ccMessageBox_new(str,"",true);
									break;//已经存在
								}
								//返回可以放置
								nItemCom.Uid[2] = nIndex;
								AddObject_UpData(&Obj,2,_PageLayer_1);
							}
							else
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;//已经存在
							}
						}
						else
						{//减少

						}
					}
					break;
				case COMBTN_PAGE_HECHENG_B:
					{
						if  (bAdd)
						{//增加
							/*if (nIdx1<=0)
							{
								nItemCom.Uid[0] = nIndex;
								AddObject_UpData(&Obj,0,_PageLayer_1);
							}
							else if (nIdx2<=0)
							{
								nItemCom.Uid[1] = nIndex;
								AddObject_UpData(&Obj,1,_PageLayer_1);
							}
							else if (nIdx3<=0)
							{
								nItemCom.Uid[2] = nIndex;
								AddObject_UpData(&Obj,2,_PageLayer_1);
							}
							else
							{
								ccMessageBox_new("材料已经满足!","",true);
								break;
							}*/

							if  (nGen==item_equip)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueGemStoneNumError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}
							if  (nGen==item_task || nGen==item_mine)
							{
								if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
								{
									if (nIdx1<=0)
									{
										nItemCom.Uid[0] = nIndex;
										AddObject_UpData(&Obj,0,_PageLayer_1);
									}
									else if (nIdx2<=0)
									{
										nItemCom.Uid[1] = nIndex;
										AddObject_UpData(&Obj,1,_PageLayer_1);
									}
									else if (nIdx3<=0)
									{
										nItemCom.Uid[2] = nIndex;
										AddObject_UpData(&Obj,2,_PageLayer_1);
									}
									else
									{
										t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
										ccMessageBox_new(str,"",true);
										break;
									}
								}
								else
								{
									t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameBlueGemStoneError"].c_str()).c_str());
									ccMessageBox_new(str,"",true);
									break;
								}
							}
							else
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameBlueGemStoneError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}
						}
						else
						{//减少

						}
					}
					break;
				case COMBTN_PAGE_HECHENG_C:
					{
						if  (bAdd)
						{//增加
							/*if (nIdx1<=0)
							{
							nItemCom.Uid[0] = nIndex;
							AddObject_UpData(&Obj,0,_PageLayer_1);
							}
							else if (nIdx2<=0)
							{
							nItemCom.Uid[1] = nIndex;
							AddObject_UpData(&Obj,1,_PageLayer_1);
							}
							else if (nIdx3<=0)
							{
							nItemCom.Uid[2] = nIndex;
							AddObject_UpData(&Obj,2,_PageLayer_1);
							}
							else
							{
							ccMessageBox_new("材料已经满足!","",true);
							break;
							}*/
							if  (nGen==item_equip)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameOreError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}
							if  (nGen==item_task || nGen==item_mine)
							{
								if (nGen == item_mine && nPart >= 200 && nPart <= 205)  
								{
									if (nIdx1<=0)
									{
										nItemCom.Uid[0] = nIndex;
										AddObject_UpData(&Obj,0,_PageLayer_1);
									}
									else if (nIdx2<=0)
									{
										nItemCom.Uid[1] = nIndex;
										AddObject_UpData(&Obj,1,_PageLayer_1);
									}
									else if (nIdx3<=0)
									{
										nItemCom.Uid[2] = nIndex;
										AddObject_UpData(&Obj,2,_PageLayer_1);
									}
									else
									{
										t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
										ccMessageBox_new(str,"",true);
										break;
									}
								}
								else
								{
									t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameOreError"].c_str()).c_str());
									ccMessageBox_new(str,"",true);
									break;
								}
							}
							else
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemSameOreError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}
						}
						else
						{//减少

						}
					}
					break;
				default:
					break;
				}
		}
		break;
	case COMBTN_PAGE_TIQU:
		{//提取
			if  (bAdd)
			{//增加
				//提取　属性矿石　蓝装
				if  (nGen==item_equip)
				{
					if  (nIdx1)
						break;//已经存在
					if  (!Item[nIndex].IsBlue())
					{
						break;
					}
					nItemCom.Uid[0] = nIndex;
					AddObject(&Obj,0,_PageLayer_2);
					//返回可以放置
				}
				else
				{//不是装备
					if  (nGen==item_task || nGen==item_mine)
					{
						if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
						{
							if  (nIdx2)
								break;//已经存在
							//返回可以放置
							nItemCom.Uid[1] = nIndex;
							AddObject(&Obj,1,_PageLayer_2);
						}
						else if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Stone"].c_str()).c_str())||strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Ore"].c_str()).c_str()))
						{
							if  (nIdx3)
								break;//已经存在
							//返回可以放置
							nItemCom.Uid[2] = nIndex;
							AddObject(&Obj,2,_PageLayer_2);
						}
						else
						{//就是其他的材料 多材料容器  检测容器
						    //ccMessageBox_new("其他材料!","提示:");
							int nCount=0;
							int i;
							for (i=3;i<11;i++)
							{
								if  (nItemCom.Uid[i]>0)
									nCount++;
							}

							if  (nCount>=8)
								break;

							ItemPos	sItemPos;
							if (FALSE == Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemPosition(Item[nIndex].GetWidth(), Item[nIndex].GetHeight(),&sItemPos,room_cailiao))
							{
								Player[CLIENT_PLAYER_INDEX].m_ItemList.setLock(nIndex,0);

								if (g_GameWorld)
								{   
									ItemPos	sItemPos;

									int  nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nIndex].GetID());
									if  (nIdx>0)
									{
										Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx,&sItemPos);
										pItem->Region.h      = sItemPos.nX;
										pItem->Region.v      = sItemPos.nY;
										g_GameWorld->upItemDataUi(pItem,NULL,0);
									}
								}
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_NotEnoughSpace"].c_str()).c_str());
								ccMessageBox_new(str);
								break;
							}

							if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_PhucDuyen"].c_str()).c_str()) || strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Glass_Gem"].c_str()).c_str()))
							{
								for (i=3;i<11;i++)
								{
									if  (nItemCom.Uid[i]<=0)
									{
										//ccMessageBox_new(Item[nIndex].GetName(),"",true);
										nItemCom.Uid[i]=nIndex;
										Player[CLIENT_PLAYER_INDEX].m_ItemList.PlaceItem(sItemPos.nX,sItemPos.nY,Obj.uId,Obj.DataW,Obj.DataH,room_cailiao);
										Obj.DataX = sItemPos.nX;
										Obj.DataY = sItemPos.nY;
										AddObject(&Obj,i,_PageLayer_2);								
										break;
									}
								}
								break;
							}
							else
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemMissStoneError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}

						}
					}
					else
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemUpgradeBlueError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
				}
			}
			else
			{//减少

			}
		}
		break;
	case COMBTN_PAGE_DAZHAO:
		{//打造
			if  (bAdd)
			{//增加
				if  (nGen==item_equip)
				{
					if  (nIdx1)
						break;//已经存在
					if  (!Item[nIndex].IsBlue())
					{
						break;
					}
					nItemCom.Uid[0] = nIndex;
					AddObject(&Obj,0,_PageLayer_3);
					//返回可以放置
				}
				else
				{//不是装备
					if  (nGen==item_task || nGen==item_mine)
					{
						if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
						{
							if  (nIdx2)
								break;//已经存在
							//返回可以放置
							nItemCom.Uid[1] = nIndex;
							AddObject(&Obj,1,_PageLayer_3);
						}
						else
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueOrGemStoneError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}
					}
					else
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueOrGemStoneError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
				}
			}
			else
			{//减少

			}
		}
		break;
	case COMBTN_PAGE_XIANGQIAN:
		{//镶嵌
			if  (bAdd)
			{//增加
				if  (nGen==item_equip)
				{
					if  (nIdx1)
						break;//已经存在
					if  (!Item[nIndex].IsPurple())
						break;
					nItemCom.Uid[0] = nIndex;
					AddObject(&Obj,0,_PageLayer_4);
					//返回可以放置
				}
				else
				{//不是装备
					if  (nGen==item_task || nGen==item_mine)
					{
						if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
						{
							if  (nIdx2)
								break;//已经存在
							//返回可以放置
							nItemCom.Uid[1] = nIndex;
							AddObject(&Obj,1,_PageLayer_4);
						}
						//int nDetail =Item[nIndex].GetDetailType();
						//int nPart   =Item[nIndex].GetParticular();
						//if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)  
						else if (nGen == item_mine && nPart >= 200 && nPart <= 205)  
						{
							if  (nIdx3)
								break;//已经存在
							//返回可以放置
							nItemCom.Uid[2] = nIndex;
							AddObject(&Obj,2,_PageLayer_4);
						}
						else
						{//就是其他的材料 多材料容器  检测容器
							//ccMessageBox_new("其他材料!","提示:");
							int nCount=0;
							int i;
							for (i=3;i<11;i++)
							{
								if  (nItemCom.Uid[i]>0)
									nCount++;
							}

							if  (nCount>=8)
								break;

							ItemPos	sItemPos;
							if (FALSE == Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemPosition(Item[nIndex].GetWidth(), Item[nIndex].GetHeight(),&sItemPos,room_cailiao))
							{
								Player[CLIENT_PLAYER_INDEX].m_ItemList.setLock(nIndex,0);

								if (g_GameWorld)
								{   
									ItemPos	sItemPos;

									int  nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nIndex].GetID());
									if  (nIdx>0)
									{
										Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx,&sItemPos);
										pItem->Region.h      = sItemPos.nX;
										pItem->Region.v      = sItemPos.nY;
										g_GameWorld->upItemDataUi(pItem,NULL,0);
									}
								}
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_NotEnoughSpace"].c_str()).c_str());
								ccMessageBox_new(str);
								break;
							}

							if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()) || strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Glass_Gem"].c_str()).c_str()))
							{
								for (i=3;i<11;i++)
								{
									if  (nItemCom.Uid[i]<=0)
									{
										//ccMessageBox_new(Item[nIndex].GetName(),"",true);
										nItemCom.Uid[i]=nIndex;
										Player[CLIENT_PLAYER_INDEX].m_ItemList.PlaceItem(sItemPos.nX,sItemPos.nY,Obj.uId,Obj.DataW,Obj.DataH,room_cailiao);
										Obj.DataX = sItemPos.nX;
										Obj.DataY = sItemPos.nY;
										AddObject(&Obj,i,_PageLayer_4);								
										break;
									}
								}
								break;
							}
							else
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemMissStoneError"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}

						}
					}
					else
					{
						t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemUpgradePurpleError"].c_str()).c_str());
						ccMessageBox_new(str,"",true);
						break;
					}
				}
			}
			else
			{//减少

			}
		}
		break;
	case COMBTN_PAGE_TUPU:
		{//图谱
			if  (bAdd)
			{//增加
				if  (nGen==item_equip)
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemDoPhoOrGemStoneError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;
				}

				int nIdx6=nItemCom.Uid[6]; //为图谱
				int nIdx7=nItemCom.Uid[7]; //材料１　玄晶

				if  (nGen==item_task || nGen==item_mine)
				{
					if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Blue_GemStone"].c_str()).c_str()))
					{
						if (nIdx7)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemBlueGemStoneNumError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}
						//返回可以放置
						nItemCom.Uid[7]=nIndex;
						AddObject_Alts(&Obj,7,_PageLayer_5);		
					}
					else if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_DoPho"].c_str()).c_str()))
					{
						if (nIdx6)
						{
							t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemDoPhoError"].c_str()).c_str());
							ccMessageBox_new(str,"",true);
							break;
						}
						//返回可以放置
						nItemCom.Uid[6]=nIndex;
						AddObject_Alts(&Obj,6,_PageLayer_5);	
					}
					else
					{//其他材料 
						int nCount=0;
						int i;
						if (strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_PhucDuyen"].c_str()).c_str()) ||strstr(Item[nIndex].GetName(), translate(strCoreInfo["Label_Glass_Gem"].c_str()).c_str()))
						{
							for (i=8;i<16;i++)
							{
								if  (nItemCom.Uid[i]>0)
									nCount++;
							}

							if  (nCount>=8)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}
							//返回可以放置
							ItemPos	sItemPos;
							if (FALSE == Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemPosition(Item[nIndex].GetWidth(), Item[nIndex].GetHeight(),&sItemPos,room_cailiao))
							{
								Player[CLIENT_PLAYER_INDEX].m_ItemList.setLock(nIndex,0);

								if (g_GameWorld)
								{   
									ItemPos	sItemPos;

									int  nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nIndex].GetID());
									if  (nIdx>0)
									{
										Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx,&sItemPos);
										pItem->Region.h      = sItemPos.nX;
										pItem->Region.v      = sItemPos.nY;
										g_GameWorld->upItemDataUi(pItem,NULL,0);
									}
								}
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_NotEnoughSpace"].c_str()).c_str());
								ccMessageBox_new(str);
								break;
							}

							for (i=8;i<16;i++)
							{
								if  (nItemCom.Uid[i]<=0)
								{
									nItemCom.Uid[i]=nIndex;
									Player[CLIENT_PLAYER_INDEX].m_ItemList.PlaceItem(sItemPos.nX,sItemPos.nY,Obj.uId,Obj.DataW,Obj.DataH,room_cailiao);
									Obj.DataX = sItemPos.nX;
									Obj.DataY = sItemPos.nY;
									AddObject_Alts(&Obj,i,_PageLayer_5);								
									break;
								}
							}

						}
						else
						{//否则是其他的  0 - 6 的材料  这些材料放在 脚本判断
							nCount=0;
							for (i=0;i<6;i++)
							{
								if  (nItemCom.Uid[i]>0)
									nCount++;
							}
							if  (nCount>=6)
							{
								t_sprintf(str, "%s", translate(strCoreInfo["Compount_EnoughMaterial"].c_str()).c_str());
								ccMessageBox_new(str,"",true);
								break;
							}
							//返回可以放置

							for (i=0;i<6;i++)
							{
								if  (nItemCom.Uid[i]<=0)
								{
									nItemCom.Uid[i]=nIndex;
									AddObject_Alts(&Obj,i,_PageLayer_5);
									break;
								}
							}
							
						}

					}
				}
				else
				{
					t_sprintf(str, "%s", translate(strCoreInfo["Compount_ItemDoPhoOrGemStoneError"].c_str()).c_str());
					ccMessageBox_new(str,"",true);
					break;
				}
			}
			else
			{//减少

			}
		}
		break;
	default:
		break;
	}
}

void KuiCompoundItem::update(float delta)
{
}

void KuiCompoundItem::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}

int KuiCompoundItem::AddObject_UpData(KUiDraggedObject* pObject, int nIndex,Layer * _PageLayer)
{
	if (!pObject || !_PageLayer) return false;

	CCPoint m_StartPos_g;
	m_StartPos_g.x=75+28;
	m_StartPos_g.y=167-70;
	for (int i = 0; i < 1; i++)
	{
		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId    = pObject->uId;
		no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
		no.DataY  = pObject->DataY;     //包袱中的起点Y位置
		no.DataW  = pObject->DataW;     //物品的高度(占用了多少个格子)
		no.DataH  = pObject->DataH;     //物品的宽度(占用了多少个格子)
		if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
			if  (Item[pObject->uId].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if  (nItemSprPath[0])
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
				CCSprite *nItemSpr = (CCSprite *)_PageLayer->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					//nItemSpr->setAnchorPoint(ccp(0,0));
					nItemSpr->setTagbyKey(nKey);
					_PageLayer->addChild(nItemSpr,1);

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
				m_ItemData[nKey].uGenre = pObject->uGenre;
				m_ItemData[nKey].uId    = pObject->uId;
				m_ItemData[nKey].nindex = nIndex;
				m_ItemData[nKey].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
				m_ItemData[nKey].DataY  = pObject->DataY;     //包袱中的起点Y位置
				m_ItemData[nKey].DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
				m_ItemData[nKey].DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
				m_ItemData[nKey].nGenkind = UOC_ITEM_DAZAO;  //随身携带

				ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
				strcat(nItemKey,"_color");
				std::string nColorKey =nItemKey;

				KuiEffect *  ncolorLayer  = (KuiEffect *)_PageLayer->getChildByTagKey(nColorKey);
				if  (!ncolorLayer)
				{
					CCSize _ccSize;
					_ccSize=CCSizeMake(2*ITEM_CELL_SIZE-2, 2*ITEM_CELL_SIZE-2);

					ccColor4B _ccColor= ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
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

					ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiCompoundItem::layerCallBakc));
					ncolorLayer->setTagbyKey(nColorKey);
					ncolorLayer->setAnchorPoint(ccp(0,0));

					_PageLayer->addChild(ncolorLayer,0);
				}

				int nCurX,nCurY;
				switch(nIndex)
				{
				case 0:
					{//ccp(nTempSize.width/4-5,nTempSize.height-50)
						nCurX = nTempSize.width/4+10+ITEM_CELL_SIZE;
						nCurY = 120-ITEM_CELL_SIZE;
					}
					break;
				case 1:
					{//ccp(nTempSize.width/2-50,65)
						nCurX = nTempSize.width/2-27+ITEM_CELL_SIZE;
						nCurY = m_size.height-70-ITEM_CELL_SIZE;
					}
					break;
				case 2:
					{//ccp(20,65)
						nCurX = 45+ITEM_CELL_SIZE;
						nCurY = m_size.height-70-ITEM_CELL_SIZE;
					}
					break;
				default:
					{//8-16
						nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
						nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					}
					break;
				}
				nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
				//颜色层
				switch(nIndex)
				{
				case 0:
					{//ccp(nTempSize.width/4-5,nTempSize.height-50)
						nCurX = nTempSize.width/4+10;
						nCurY = 120;
					}
					break;
				case 1:
					{//ccp(nTempSize.width/2-50,65)
						nCurX = nTempSize.width/2-27;
						nCurY = m_size.height-70;
					}
					break;
				case 2:
					{//ccp(20,65)
						nCurX = 45;
						nCurY = m_size.height-70;
					}
					break;
				default:
					{//8-16  
						nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+1;
						nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					}
					break;
				}

				ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId    = no.uId;
				Obj.Region.h   = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_DAZAO;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor4B color_ = ccc4(97, 2, 0, 125); //
					ncolorLayer->setDialogColor(color_);
				}
				//else if (eProp == IIEP_SPECIAL) //其他特殊物品
			}
		}
	}
	return true;
}


int KuiCompoundItem::AddObject_Alts(KUiDraggedObject* pObject, int nIndex,Layer * _PageLayer)
{
	if (!pObject || !_PageLayer) return false;

	CCPoint m_StartPos_g;
	m_StartPos_g.x=75+28;
	m_StartPos_g.y=167-70;
	for (int i = 0; i < 1; i++)
	{
		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId    = pObject->uId;
		no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
		no.DataY  = pObject->DataY;     //包袱中的起点Y位置
		no.DataW  = pObject->DataW;     //物品的高度(占用了多少个格子)
		no.DataH  = pObject->DataH;     //物品的宽度(占用了多少个格子)
		if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
			if  (Item[pObject->uId].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if  (nItemSprPath[0])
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
				if (nIndex>7) //装备  2x4
					t_sprintf(nItemKey,"item_%u_%d_%d",Item[pObject->uId].GetID(),pObject->DataX,pObject->DataY);
				else
					t_sprintf(nItemKey,"item_%u",Item[pObject->uId].GetID());

				std::string nKey =nItemKey;
				CCSprite *nItemSpr = (CCSprite *)_PageLayer->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					//nItemSpr->setAnchorPoint(ccp(0,0));
					nItemSpr->setTagbyKey(nKey);
					_PageLayer->addChild(nItemSpr,1);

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
				m_ItemData[nKey].uGenre = pObject->uGenre;
				m_ItemData[nKey].uId    = pObject->uId;
				m_ItemData[nKey].nindex = nIndex;
				m_ItemData[nKey].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
				m_ItemData[nKey].DataY  = pObject->DataY;     //包袱中的起点Y位置
				m_ItemData[nKey].DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
				m_ItemData[nKey].DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
				m_ItemData[nKey].nGenkind = UOC_ITEM_DAZAO;  //随身携带

				ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
				strcat(nItemKey,"_color");
				std::string nColorKey =nItemKey;

				KuiEffect *  ncolorLayer  = (KuiEffect *)_PageLayer->getChildByTagKey(nColorKey);
				if  (!ncolorLayer)
				{
					CCSize _ccSize;
                    if (nIndex>=0 || nIndex<8 ) //1x1
						_ccSize=CCSizeMake(1*ITEM_CELL_SIZE-2, 1*ITEM_CELL_SIZE-2);
					else//多材料容器  //8-16
						_ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);

					ccColor4B _ccColor= ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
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

					ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiCompoundItem::layerCallBakc));
					ncolorLayer->setTagbyKey(nColorKey);
					ncolorLayer->setAnchorPoint(ccp(0,0));

					_PageLayer->addChild(ncolorLayer,0);
				}

				int nCurX,nCurY;
				switch(nIndex)
				{
				case 0:
					{
						nCurX = 160+ITEM_CELL_SIZE+ITEM_CELL_SIZE/2;
						nCurY = 167-68-ITEM_CELL_SIZE/2;
					}
					break;
				case 1:
					{
						nCurX = 160+ITEM_CELL_SIZE*1.5+ITEM_CELL_SIZE/2;
						nCurY = 167-ITEM_CELL_SIZE/2;
					}
					break;
				case 2:
					{
						nCurX = 160+ITEM_CELL_SIZE+ITEM_CELL_SIZE/2;
						nCurY = 167+68-ITEM_CELL_SIZE/2;
					}
					break;
				case 3:
					{
						nCurX = 75-ITEM_CELL_SIZE+ITEM_CELL_SIZE/2;
						nCurY = 167+68-ITEM_CELL_SIZE/2;
					}
					break;
				case 4:
					{
						nCurX = 75+ITEM_CELL_SIZE/2-1.5*ITEM_CELL_SIZE;
						nCurY = 167-ITEM_CELL_SIZE/2;
					}
					break;
				case 5:
					{
						nCurX = 75-ITEM_CELL_SIZE+ITEM_CELL_SIZE/2;
						nCurY = 167-68-ITEM_CELL_SIZE/2;
					}
					break;
				case 6:
					{//图谱
						nCurX = 75+ITEM_CELL_SIZE/2;
						nCurY = 167-ITEM_CELL_SIZE/2;
					}
					break;
				case 7:
					{//玄晶
						nCurX = 160+ITEM_CELL_SIZE/2;
						nCurY = 167-ITEM_CELL_SIZE/2;
					}
					break;
				default:
					{//8-16
						nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
						nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					}
					break;
				}
				nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
				//颜色层
				switch(nIndex)
				{
				case 0:
					{
						nCurX = 160+ITEM_CELL_SIZE;
						nCurY = 167-68;
					}
					break;
				case 1:
					{
						nCurX = 160+1.5*ITEM_CELL_SIZE;
						nCurY = 167;
					}
					break;
				case 2:
					{
						nCurX = 160+ITEM_CELL_SIZE;
						nCurY = 167+68;
					}
					break;
				case 3:
					{
						nCurX = 75-ITEM_CELL_SIZE;
						nCurY = 167+68;
					}
					break;
				case 4:
					{
						nCurX = 75-1.5*ITEM_CELL_SIZE;;
						nCurY = 167;
					}
					break;
				case 5:
					{
						nCurX = 75-ITEM_CELL_SIZE;
						nCurY = 167-68;
					}
					break;
				case 6:
					{
						nCurX = 75;
						nCurY = 167;
					}
					break;
				case 7:
					{//玄晶
						nCurX = 160;
						nCurY = 167;
					}
					break;
				default:
					{//8-16  
						nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+1;
						nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					}
					break;
				}

				ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId    = no.uId;
				Obj.Region.h   = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_DAZAO;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor4B color_ = ccc4(97, 2, 0, 125); //ccc4(128, 0, 0,125);
					ncolorLayer->setDialogColor(color_);
				}
				//else if (eProp == IIEP_SPECIAL) //其他特殊物品
			}
		}
	}
	return true;
}


int KuiCompoundItem::AddObject(KUiDraggedObject* pObject, int nIndex,Layer * _PageLayer)
{
	CCPoint m_StartPos_g;
	switch(_curPage)
	{
	case COMBTN_PAGE_HECHENG:
		{
			switch(_curPartPage)
			{
			case COMBTN_PAGE_HECHENG_A:
				{
				}
				break;
			case COMBTN_PAGE_HECHENG_B:
				{
				}
				break;
			case COMBTN_PAGE_HECHENG_C:
				{
				}
				break;
			default:
				break;
			}
		}
		break;
	case COMBTN_PAGE_TIQU:
		{
			switch(nIndex)
			{
			case 0:
				{//固定的　装备
					m_StartPos_g.x = 50;
					m_StartPos_g.y = 85;
				}
				break;
			case 1:
				{//固定的　玄晶
					m_StartPos_g.x = 95;
					m_StartPos_g.y = 90;
				}
				break;
			case 2:
				{//固定的　原石
					m_StartPos_g.x = 95;
					m_StartPos_g.y = 167;
				}
				break;
			default:
				{//其他的　材料容器
					m_StartPos_g.x = 167;
					m_StartPos_g.y = 87;
				}
				break;
			}
		}
		break;
	case COMBTN_PAGE_DAZHAO:
		{
			switch(nIndex)
			{
			case 0:
				{//固定的　装备
					m_StartPos_g.x = 103;
					m_StartPos_g.y = 90;
				}
				break;
			case 1:
				{//固定的　玄晶
					m_StartPos_g.x = 170;
					m_StartPos_g.y = 55;
				}
				break;
			default:
				{//其他的　材料容器
					m_StartPos_g.x = 167;
					m_StartPos_g.y = 87;
				}
				break;
			}
		}
		break;
	case COMBTN_PAGE_XIANGQIAN:
		{
			switch(nIndex)
			{
			case 0:
				{//固定的　装备
					m_StartPos_g.x = 50;
					m_StartPos_g.y = 85;
				}
				break;
			case 1:
				{//固定的　玄晶
					m_StartPos_g.x = 95;
					m_StartPos_g.y = 108;
				}
				break;
			case 2:
				{//固定的　属性矿石
					m_StartPos_g.x = 95;
					m_StartPos_g.y = 150;
				}
				break;
			default:
				{//其他的　材料容器
					m_StartPos_g.x = 167;
					m_StartPos_g.y = 87;
				}
				break;
			}
		}
		break;
	case COMBTN_PAGE_TUPU:
		{
		}
		break;
	default:
		{
			m_StartPos_g.x = 0;
			m_StartPos_g.y = 0;
		}
		break;
	}
	

	if (!pObject || !_PageLayer) return false;

	for (int i = 0; i < 1; i++)
	{
		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId    = pObject->uId;
		no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
		no.DataY  = pObject->DataY;     //包袱中的起点Y位置
		no.DataW  = pObject->DataW;     //物品的高度(占用了多少个格子)
		no.DataH  = pObject->DataH;     //物品的宽度(占用了多少个格子)
		if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
			if  (Item[pObject->uId].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if  (nItemSprPath[0])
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
				if (nIndex>2) //装备  2x4
					t_sprintf(nItemKey,"item_%u_%d_%d",Item[pObject->uId].GetID(),pObject->DataX,pObject->DataY);
				else
					t_sprintf(nItemKey,"item_%u",Item[pObject->uId].GetID());

				std::string nKey =nItemKey;
				CCSprite *nItemSpr = (CCSprite *)_PageLayer->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					//nItemSpr->setAnchorPoint(ccp(0,0));
					nItemSpr->setTagbyKey(nKey);
					_PageLayer->addChild(nItemSpr,1);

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
				m_ItemData[nKey].uGenre = pObject->uGenre;
				m_ItemData[nKey].uId    = pObject->uId;
				m_ItemData[nKey].nindex = nIndex;
				m_ItemData[nKey].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
				m_ItemData[nKey].DataY  = pObject->DataY;     //包袱中的起点Y位置
				m_ItemData[nKey].DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
				m_ItemData[nKey].DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
				m_ItemData[nKey].nGenkind = UOC_ITEM_DAZAO;  //随身携带

				ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
				strcat(nItemKey,"_color");
				std::string nColorKey =nItemKey;

				KuiEffect *  ncolorLayer  = (KuiEffect *)_PageLayer->getChildByTagKey(nColorKey);
				if  (!ncolorLayer)
				{
					CCSize _ccSize;
					if (nIndex==0) //装备  2x4
					    _ccSize=CCSizeMake(2*ITEM_CELL_SIZE-2, 4*ITEM_CELL_SIZE-2);
					else if (nIndex==1 || nIndex==2 ) //1x1
						_ccSize=CCSizeMake(1*ITEM_CELL_SIZE-2, 1*ITEM_CELL_SIZE-2);
					else
					    _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
					
					ccColor4B _ccColor= ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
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

					ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(KuiCompoundItem::layerCallBakc));
					ncolorLayer->setTagbyKey(nColorKey);
					ncolorLayer->setAnchorPoint(ccp(0,0));

					_PageLayer->addChild(ncolorLayer,0);
				}

				int nCurX,nCurY;
				switch(nIndex)
				{
				case 0:
					{
						nCurX = m_StartPos_g.x+2*ITEM_CELL_SIZE/2;
						nCurY = m_StartPos_g.y+4*ITEM_CELL_SIZE/2;
					}
					break;
				case 1:
					{
						nCurX = m_StartPos_g.x+1.5*ITEM_CELL_SIZE;
						nCurY = m_StartPos_g.y+ITEM_CELL_SIZE/2;
					}
					break;
				case 2:
					{
						nCurX = m_StartPos_g.x+1.5*ITEM_CELL_SIZE;
						nCurY = m_StartPos_g.y+ITEM_CELL_SIZE/2;
					}
					break;
				default:
					{
						nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
						nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					}
					break;
				}
				nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
				//颜色层
				switch(nIndex)
				{
				case 0:
					{
						nCurX = m_StartPos_g.x;
						nCurY = m_StartPos_g.y+4*ITEM_CELL_SIZE-1;
					}
					break;
				case 1:
					{
						nCurX = m_StartPos_g.x+1*ITEM_CELL_SIZE+1;
						nCurY = m_StartPos_g.y+1*ITEM_CELL_SIZE-1;
					}
					break;
				case 2:
					{
						nCurX = m_StartPos_g.x+1*ITEM_CELL_SIZE+1;
						nCurY = m_StartPos_g.y+1*ITEM_CELL_SIZE-1;
					}
					break;
				default:
					{
						nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+1;
						nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					}
					break;
				}
				
				ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId    = no.uId;
				Obj.Region.h   = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_DAZAO;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor4B color_ = ccc4(97, 2, 0, 125); //ccc4(128, 0, 0,125);
					ncolorLayer->setDialogColor(color_);
				}
				//else if (eProp == IIEP_SPECIAL) //其他特殊物品
			}
		}
	}
	return true;
}

void  KuiCompoundItem::layerCallBakc(CCNode *pNode)
{

}