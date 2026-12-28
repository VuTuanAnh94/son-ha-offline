//有按钮的　ｔａｌｋ　对话框
//
#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../gamecore/ImgRef.h"
#include "../engine/CXmlStream.h"
#include "KuiCometoMap.h"
#include "../engine/Text.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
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
//#include "../gameui/StrokeLabel.h"
#ifndef  WIN32
#include <stdio.h>
#endif

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define _CHESS_COUNT 100
#define _ROW_MAP_COUNT 7 

#define INDEX_AND_RANK_DATA_INI "index_and_rank_datatmp.ini" //"排名的临时文件.ini" //fix by tuanln
#define INDEX_AND_RANK_MAPPING "\\update10\\Ui\\排名ID.ini" //bang xep hang the gioi fix by tuanln 0917427342
#define STRENGTH_RANK_INI "\\Ui\\Ui3\\排名.ini"

KuiCometoMap::KuiCometoMap()
{
	isOpen = false;
	m_pLastGettimes   = NULL;
	m_pCurrentIndexNode= NULL;
	m_bIsIndexDataChange = false;
	m_bIsRankDataChange  = false;
	m_RankListView = NULL;
	m_IndexListView = NULL; 
	m_IndexListView_HuoDong =NULL;
	m_StartPos.x=0;
	m_StartPos.y=0;
    m_MaxCount = 0;
	m_MapCount = 0;
	
	nBakChickTime=0;//check time
	
	for(int i=0;i<_MAPMAX_COUNT;i++)
	m_recommend[i] = NULL;

	m_pMainLayer = NULL;
	btnPageBox_1= NULL;
	btnPageBox_2= NULL;
	btnPageBox_3= NULL;
	btnPageBox_4= NULL;
	btnPageBox_5= NULL;
	m_TimeInfo  = NULL;
	m_AwardButton_yl= NULL;;//银两/经验
	m_AwardButton_fs= NULL;;//声望/福缘
	m_AwardButton_jb= NULL;;//金币
	m_AwardButton_jf= NULL;;//积分

	m_timeProcessSprite= NULL;;

	_nCurTime =0; //(单位：分钟)
	_nMoneyExpTime =0; //经验和银两 0
	_nFuYuanTime =0;   //福缘和声望 1
	_nJiFenTime =0;    //积分       3
	_nJinBiTime =0;    //金币       2
	_curPage =COUNT_PAGE_SHOUYI;
	nShowLayer = NULL;
	m_nLeft_Right =2;
	btnCurSize.width = 210;//150 nut con cua bxh bang xep hang
	btnCurSize.height= 25;//16
	RemoveTempFile();
}

KuiCometoMap::~KuiCometoMap()
{
	if(m_pLastGettimes)
	{
		delete(m_pLastGettimes);
		m_pLastGettimes = NULL;
	}

	isOpen = false;
	RemoveTempFile();
}

//创建确定弹出框
KuiCometoMap * KuiCometoMap::create(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiCometoMap * popLayer = KuiCometoMap::create();
    CCLOG(" KuiCometoMap::create 100");
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


//初始化
bool KuiCometoMap::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\activityguideui.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	//CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
    CCSprite* spriteBox = CCSprite::create("ui/selcolor.png");
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2,origin.y+visibleSize.height/2));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size   = contentSize;
	m_origin_bak = m_origin = spriteBox->getPosition();
	
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	return true;
}


void KuiCometoMap::addDialogData()
{
	if  (!g_pCoreShell) return;
	CCSize nSize;
	nSize.width =128;
	nSize.height=24;
	m_StartPos.x =10;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =140-24;//+ITEM_CELL_SIZE/2;


	m_pMainLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pMainLayer);


	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	float nTempFontSize = 14;
	float nOffsetY = 45;
	//图标
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\gameicon.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	CCSprite *iconSprite=NULL;
	if (bgCur)
	{
		iconSprite = CCSprite::createWithTexture(bgCur);
		iconSprite->setAnchorPoint(ccp(0,0));
		iconSprite->setPosition(ccp(30,m_size.height-90));
		ParentNode_ItemEx->addChild(iconSprite,1);
	}
	//在线收益面板
	ccColor4B color     = ccc4(112, 128, 144,150);
	CCSize nPageSize    = CCSizeMake(m_size.width-35,m_size.height-63);//面板的大小
	CCPoint CCPointPage = CCPointMake(0,0);//开始位置
	int nisOpen=0,nsaveMonye=0;
	_PageLayer_1 = Layer::create();//Layer::create();//基本设置
	//_PageLayer_1->setContentSize(nPageSize);
	_PageLayer_1->setPosition(CCPointPage);
	//_PageLayer_1->setVisible(false);
	ParentNode_ItemEx->addChild(_PageLayer_1);

	ZeroMemory(nSprName,sizeof(nSprName));
	//在线收益背景面板 \spr\Ui3\activityguide\calendarpage.spr
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\calendarpage.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite *pageSprite_a = CCSprite::createWithTexture(bgCur);
	pageSprite_a->setAnchorPoint(ccp(0,0));
	pageSprite_a->setPosition(ccp(19,23));
	_PageLayer_1->addChild(pageSprite_a,-1);

	/*KIniFile	Ini;
	if (Ini.Load("\\Ui\\Ui3\\uiactivityguide\\activitycalendar.ini"))
	{

	}*/
	m_TimeInfo = LabelTTF::create(translate(strCoreInfo["Label_TimeInfo"].c_str()).c_str(),_language_FontPath,14);//Arial
	m_TimeInfo->setColor(Color3B::YELLOW);
	m_TimeInfo->setAnchorPoint(ccp(0,0));
	m_TimeInfo->setPosition(ccp(90,m_size.height-80));
	_PageLayer_1->addChild(m_TimeInfo,1);


	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\progressbarback.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur)
	{
		ImageView* ProcessBg=ImageView::create();
		ProcessBg->loadTextureByData(bgCur);
		ProcessBg->setAnchorPoint(ccp(0,0));
		ProcessBg->setPosition(ccp(270,m_size.height-75));
		_PageLayer_1->addChild(ProcessBg,1);
	}
	
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName,"\\spr\\Ui3\\activityguide\\progressbar.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);

	if (bgCur)
	{
		m_timeProcessSprite=CCSprite::createWithTexture(bgCur);
		m_timeProcessSprite->setAnchorPoint(ccp(0,0));
		m_timeProcessSprite->setPosition(ccp(270,m_size.height-75));
		_PageLayer_1->addChild(m_timeProcessSprite,2);
	}
	//一颗发财树
	nShowLayer = KuiShowSprite::create("\\spr\\npcres\\passerby\\passerby239\\passerby239.spr",19,80,this,callfuncN_selector(KuiCometoMap::closeShowPad));
	((KuiShowSprite *)nShowLayer)->setShowVisible(true);
	_PageLayer_1->addChild(nShowLayer,1);

	
	KIniFile	Ini;
	if (Ini.Load("\\Ui\\Ui3\\uiactivityguide\\activitycalendar.ini"))
	{
	  char nTempInfo[128];
	  ZeroMemory(nTempInfo,sizeof(nTempInfo));
	  Ini.GetString("DescText","decsText",translate(strCoreInfo["Label_DescInfo"].c_str()).c_str(),nTempInfo,sizeof(nTempInfo));
	  LabelTTF * m_DescInfo = LabelTTF::create(translate(strCoreInfo["Label_DescInfo"].c_str()).c_str(),_language_FontPath,14);//Arial
	  m_DescInfo->setColor(Color3B::YELLOW);
	  m_DescInfo->setAnchorPoint(ccp(0,0));
	  m_DescInfo->setPosition(ccp(415,m_size.height-180));
	  _PageLayer_1->addChild(m_DescInfo,1);

	  CCSize temp_size =CCSizeMake(200,22);

	  m_AwardButton_yl = Button::create();
	  m_AwardButton_yl->setTouchEnabled(true);
	  m_AwardButton_yl->loadTextures("ui/btn_sel.png","ui/statelan.png","ui/btn_sel.png");
	  m_AwardButton_yl->setTitleFontSize(nTempFontSize);
	  m_AwardButton_yl->setScale9Enabled(true);
	 
	  Ini.GetString("AwardKind0","Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(),nTempInfo,sizeof(nTempInfo));
	 
	  m_AwardButton_yl->setSize(temp_size);
	  m_AwardButton_yl->setTitleText(translate(strCoreInfo[nTempInfo].c_str()).c_str());
	  m_AwardButton_yl->setTitleColor(Color3B::YELLOW);
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	  m_AwardButton_yl->setPosition(ccp(520,m_size.height-285));
	  m_AwardButton_yl->setTag(1);
	  m_AwardButton_yl->setTagbyKey("1");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	  m_AwardButton_yl->addTouchEventListener(this,toucheventselector(KuiCometoMap::touchAwardBtnEvent));
	   _PageLayer_1->addChild(m_AwardButton_yl);

	  m_AwardButton_fs = Button::create();
	  m_AwardButton_fs->setTouchEnabled(true);
	  m_AwardButton_fs->loadTextures("ui/btn_sel.png","ui/statelan.png","ui/btn_sel.png");
	  m_AwardButton_fs->setTitleFontSize(nTempFontSize);
	  m_AwardButton_fs->setScale9Enabled(true);
	  Ini.GetString("AwardKind1","Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(),nTempInfo,sizeof(nTempInfo));
	  m_AwardButton_fs->setSize(temp_size);
	  m_AwardButton_fs->setTitleText(translate(strCoreInfo[nTempInfo].c_str()).c_str());
	  m_AwardButton_fs->setTitleColor(Color3B::YELLOW);
	  //btnPageBox_1->setAnchorPoint(ccp(0,0));
	  m_AwardButton_fs->setPosition(ccp(520,m_size.height-310));
	  m_AwardButton_fs->setTag(2);
	  m_AwardButton_fs->setTagbyKey("2");
	  //btnPageBox_1->ignoreContentAdaptWithSize(true);
	  m_AwardButton_fs->addTouchEventListener(this,toucheventselector(KuiCometoMap::touchAwardBtnEvent));
	   _PageLayer_1->addChild(m_AwardButton_fs);

	  m_AwardButton_jb = Button::create();
	  m_AwardButton_jb->setTouchEnabled(true);
	  m_AwardButton_jb->loadTextures("ui/btn_sel.png","ui/statelan.png","ui/btn_sel.png");
	  m_AwardButton_jb->setTitleFontSize(nTempFontSize);
	  m_AwardButton_jb->setScale9Enabled(true);
	  Ini.GetString("AwardKind2","Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(),nTempInfo,sizeof(nTempInfo));
	  m_AwardButton_jb->setSize(temp_size);
	  m_AwardButton_jb->setTitleText(translate(strCoreInfo[nTempInfo].c_str()).c_str());
	  m_AwardButton_jb->setTitleColor(Color3B::YELLOW);
	  //btnPageBox_1->setAnchorPoint(ccp(0,0));
	  m_AwardButton_jb->setPosition(ccp(520,m_size.height-340));
	  m_AwardButton_jb->setTag(3);
	  m_AwardButton_jb->setTagbyKey("3");
	  //btnPageBox_1->ignoreContentAdaptWithSize(true);
	  m_AwardButton_jb->addTouchEventListener(this,toucheventselector(KuiCometoMap::touchAwardBtnEvent));
	  _PageLayer_1->addChild(m_AwardButton_jb);

	  m_AwardButton_jf = Button::create();
	  m_AwardButton_jf->setTouchEnabled(true);
	  m_AwardButton_jf->loadTextures("ui/btn_sel.png","ui/statelan.png","ui/btn_sel.png");
	  m_AwardButton_jf->setTitleFontSize(nTempFontSize);
	  m_AwardButton_jf->setScale9Enabled(true);
	  Ini.GetString("AwardKind3","Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(),nTempInfo,sizeof(nTempInfo));
	  m_AwardButton_jf->setSize(temp_size);
	  m_AwardButton_jf->setTitleText(translate(strCoreInfo[nTempInfo].c_str()).c_str());
	  m_AwardButton_jf->setTitleColor(Color3B::YELLOW);
	  //btnPageBox_1->setAnchorPoint(ccp(0,0));
	  m_AwardButton_jf->setPosition(ccp(520,m_size.height-365));
	  m_AwardButton_jf->setTag(4);
	  m_AwardButton_jf->setTagbyKey("4");
	  //btnPageBox_1->ignoreContentAdaptWithSize(true);
	  m_AwardButton_jf->addTouchEventListener(this,toucheventselector(KuiCometoMap::touchAwardBtnEvent));
	 _PageLayer_1->addChild(m_AwardButton_jf);

	}
	Ini.Clear();
	//推荐传送面板----------------------------------------
	CCSprite *pageSprite;
	_PageLayer_2 = Layer::create();//基本设置
	_PageLayer_2->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_2);
	//推荐传送 再添加一层分页背景
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0,0));
	pageSprite->setPosition(ccp(19,23));
	_PageLayer_2->addChild(pageSprite,-1);

	//开始添加数据
	KIniFile mapData;
	char nTmepStr[256];
	ZeroMemory(nTmepStr,sizeof(nTmepStr));
	if (_clientlanguage!=LANGUAGE_KIND_CN)
		t_sprintf(nTmepStr, "%s", "\\Ui\\Ui3\\uiactivityguide\\recommendmap_vn.ini"); //vh by tuanln de cu truyen tong map luyen cong
	else
		t_sprintf(nTmepStr, "%s", "\\Ui\\Ui3\\uiactivityguide\\recommendmap.ini");

	if (mapData.Load(nTmepStr))
	{
		mapData.GetInteger("ValueConfig","lvlCount",_ROW_MAP_COUNT+1,&m_MaxCount);
		mapData.GetInteger("ValueConfig","AllMapCount",_ROW_MAP_COUNT+1,&m_MapCount);
		char nKeyName[32];
		ZeroMemory(nKeyName,sizeof(nKeyName[32]));
		int i,j;
		int inMapIdx[_ROW_MAP_COUNT];
		ZeroMemory(inMapIdx,sizeof(inMapIdx));
		//for (i = 0; i < _ROW_MAP_COUNT; ++i)
		//inMapIdx[i]=0;

		float offsetX=19,offsetY=pageSprite->getContentSize().height+pageSprite->getPosition().y-iconSprite->getContentSize().height-20;
		float startPosY = offsetY-23;

		CCMenu* maplistMenu = CCMenu::create(NULL);
		maplistMenu->setAnchorPoint(ccp(0,0));
		maplistMenu->setPosition(ccp(19,23));
		_PageLayer_2->addChild(maplistMenu,1);

		for (i = 0; i < m_MaxCount; ++i)
		{//8个等级分段  
			t_sprintf(nKeyName,"recommend_%d",i+1);
			char nstrName[32];
			mapData.GetString(nKeyName,"Text","",nstrName,sizeof(nstrName)); //kCCTextAlignmentLeft
			m_recommend[i] = LabelTTF::create(translate(nstrName).c_str(),_language_FontPath,14);//Arial
			m_recommend[i]->setAnchorPoint(ccp(0,0));
			m_recommend[i]->setPosition(ccp(offsetX,offsetY));
			offsetY -=30;
			_PageLayer_2->addChild(m_recommend[i]);
			ZeroMemory(inMapIdx,sizeof(inMapIdx));
			mapData.GetInt8(nKeyName,"maps",inMapIdx); //每行下有多少个地图

			float nLeft,nWidht;
			nLeft  = m_recommend[i]->getPosition().x;
			//nTop   = m_recommend[i]->getPosition().y;
			nWidht = m_recommend[i]->getContentSize().width;
			//nHight = m_recommend[i]->getContentSize().height;
		    float backBtnW = nLeft+nWidht + 20; //备份上一个按钮的长度
			for (j = 0; j < _ROW_MAP_COUNT; ++j)
			{//每个等级分类下　有多少个地图
				if (inMapIdx[j]>0)
				{
					char nNameMame[32]={0};
					ZeroMemory(nNameMame,sizeof(nNameMame));
					int _MapId=0;
					t_sprintf(nKeyName,"map_%d",inMapIdx[j]);
					mapData.GetString(nKeyName,"MapName", translate(strCoreInfo["Label_NULL"].c_str()).c_str(),nNameMame,sizeof(nNameMame));
					mapData.GetInteger(nKeyName,"MapId",0,&_MapId);
					int nFonSize = 12;
					CCSize tempSize;
					tempSize.width  = 80;
					tempSize.height = 26; 
					LabelTTF* mapNameLabel = LabelTTF::create(translate(nNameMame).c_str(),_language_FontPath,nFonSize,tempSize,kCCTextAlignmentLeft);
					mapNameLabel->setColor(ccc3(0,255,0));
					mapNameLabel->setAnchorPoint(ccp(0,0));
					//mapNameLabel->setHorizontalAlignment(kCCTextAlignmentLeft);        //左右位置
					//mapNameLabel->setVerticalAlignment(kCCVerticalTextAlignmentCenter);//上下居中
					CCMenuItemLabel* mserLabel1=CCMenuItemLabel::create(mapNameLabel,this,menu_selector(KuiCometoMap::movemapCallBack));
					mserLabel1->setTag(_MapId);
					t_sprintf(nKeyName,"%d",inMapIdx[j]+1);
					std::string mapKey = nKeyName;
					mserLabel1->setTagbyKey(mapKey);
					mserLabel1->setPosition(ccp(backBtnW+2,startPosY));
					backBtnW += mapNameLabel->getContentSize().width;
					maplistMenu->addChild_(mserLabel1,_MapId);
				}
			}
			startPosY-=30; //下移行的偏移
		} 
		mapData.Clear();
	}
	//活动开放时间提示------------------------------------
	_PageLayer_3 = Layer::create();
	_PageLayer_3->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_3);
	//再添加一层分页背景
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0,0));
	pageSprite->setPosition(ccp(19,23));
	_PageLayer_3->addChild(pageSprite,-1);


	m_IndexListView_HuoDong = ListView::create();
	// set list view direction
	m_IndexListView_HuoDong->setDirection(SCROLLVIEW_DIR_VERTICAL);
	m_IndexListView_HuoDong->setTouchEnabled(true);
	m_IndexListView_HuoDong->setBounceEnabled(true);
	m_IndexListView_HuoDong->setBackGroundImage("loadingStart.png");
	m_IndexListView_HuoDong->setBackGroundImageScale9Enabled(true);
	m_IndexListView_HuoDong->setBackGroundImageColor(ccc3(0,30,19));
	m_IndexListView_HuoDong->setBackGroundImageOpacity(0);
	m_IndexListView_HuoDong->setSize(CCSizeMake(500, 333));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	m_IndexListView_HuoDong->setPosition(ccp(40,26));
	m_IndexListView_HuoDong->addEventListenerListView(this, listvieweventselector(KuiCometoMap::selectedListItemEvent_HuoDOng));
	_PageLayer_3->addChild(m_IndexListView_HuoDong);
	m_IndexListView_HuoDong->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);
	KIniFile taskList;
	if (taskList.Load("\\settings\\task\\tasklist.ini"))
	{

		int nCount = 0;

		taskList.GetInteger("List","Count",0,&nCount);

		for (int i=0;i<nCount;i++)
		{
			char nSec[64],strTaskNmae[64];
			t_sprintf(nSec,"Task_%d",i);
			int nIsShow=1;
			taskList.GetInteger(nSec,"IsShow",1,&nIsShow);
			if (!nIsShow)
				continue;
			taskList.GetString(nSec,"TaskName","",strTaskNmae,sizeof(strTaskNmae));
			//LabelTTF *nTaskNmae =  StrokeLabel::createWithAttribute(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
			/*LabelTTF *nTaskNmae=LabelTTF::create(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize);
			nTaskNmae->setColor(Color3B::YELLOW);
			nTaskNmae->setPosition(ccp(5,nTaskNmae->getContentSize().width));*/
			Button* custom_button_1 = Button::create();
			//custom_button_1->setAnchorPoint(ccp(0,0));
			custom_button_1->setName("TextButton_1");
			custom_button_1->setTouchEnabled(false);
			custom_button_1->loadTextures("ui/textbg_1.png", "", "");//ui/state/life_pk.png
			custom_button_1->setScale9Enabled(true);
			custom_button_1->setTitleFontSize(16);
			custom_button_1->setTitleText(translate(strTaskNmae));
			custom_button_1->setSize(CCSizeMake(custom_button_1->getTitleContentSize().width,20));
			custom_button_1->setTitleAlignment(kCCTextAlignmentLeft);
			custom_button_1->setTitleColor(Color3B::YELLOW);
			custom_button_1->setPosition(ccp(25,25/2));
			//custom_button_1->setEnabled(false);
			//custom_button_1->setTag(i+1);

			int nHour,nMin;
			taskList.GetInteger2(nSec,"TaskTime",&nHour,&nMin);
			t_sprintf(strTaskNmae,"%s %s %02d:%02d", translate(strCoreInfo["Btn_Event_StartTime"].c_str()).c_str(), nHour, nMin); //fix by tuanln gio hoat dong
			//LabelTTF *nTaskTime =  StrokeLabel::createWithAttribute(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
			/*LabelTTF *nTaskTime=LabelTTF::create(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize);
			nTaskTime->setColor(Color3B::YELLOW);
			nTaskTime->setPosition(ccp(nTaskNmae->getContentSize().width+50,nTaskTime->getContentSize().width));*/
			Button* custom_button_2 = Button::create();
			//custom_button_2->setAnchorPoint(ccp(0,0));
			custom_button_2->setName("TextButton_2");
			custom_button_2->setTouchEnabled(false);
			custom_button_2->loadTextures("ui/textbg_1.png", "", "");//ui/state/life_pk.png
			custom_button_2->setScale9Enabled(true);
			custom_button_2->setTitleFontSize(16);
			custom_button_2->setTitleText(translate(strTaskNmae));
			custom_button_2->setSize(CCSizeMake(custom_button_2->getTitleContentSize().width,20));
			custom_button_2->setTitleAlignment(kCCTextAlignmentLeft);
			custom_button_2->setTitleColor(Color3B::GREEN);
			custom_button_2->setPosition(ccp(250,25/2));
			//custom_button_2->setEnabled(false);
			//custom_button_1->getPositionX()*2+custom_button_1->getTitleContentSize().width+30
			Button* custom_button = Button::create();
			//custom_button->setAnchorPoint(ccp(0,0));
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(true);
			custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			custom_button->setTitleFontSize(16);
			custom_button->setTitleText(translate(strCoreInfo["Btn_Event_Join"].c_str()));
			custom_button->setSize(CCSizeMake(custom_button->getTitleContentSize().width,20));
			custom_button->setTitleAlignment(kCCTextAlignmentLeft);
			custom_button->setTitleColor(Color3B::YELLOW);
			custom_button->setPosition(ccp(400-30,25/2));
			custom_button->setTag(i+1);
			//custom_button->setTagbyKey("-1");//是父节点
			//custom_button->setUserData(pNode);
			Layout *custom_item = Layout::create();
			custom_item->setSize(CCSizeMake(400, 25));
			custom_item->addChild(custom_button_1);
			custom_item->addChild(custom_button_2);
			custom_item->addChild(custom_button);
			m_IndexListView_HuoDong->pushBackCustomItem(custom_item);
		}
		
		taskList.Clear();
	}

	//江湖排名--------------------------------------------
	CCSize btnMsgSize;
	_PageLayer_4 = Layer::create();
	_PageLayer_4->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_4);
	//再添加一层分页背景
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0,0));
	pageSprite->setPosition(ccp(19,23));
	_PageLayer_4->addChild(pageSprite,-1);
	
	m_IndexListView = ListView::create();
	// set list view direction
	m_IndexListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	m_IndexListView->setTouchEnabled(true);
	m_IndexListView->setBounceEnabled(true);
	m_IndexListView->setBackGroundImage("loadingStart.png");
	m_IndexListView->setBackGroundImageScale9Enabled(true);
	//m_IndexListView->setBackGroundColor(ccc3(0,30,19));
	m_IndexListView->setBackGroundImageColor(ccc3(0,30,19));
	m_IndexListView->setBackGroundImageOpacity(50);
	m_IndexListView->setSize(CCSizeMake(240, 333));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	m_IndexListView->setPosition(ccp(20,26));
	m_IndexListView->addEventListenerListView(this, listvieweventselector(KuiCometoMap::selectedMainListItemEvent));
	_PageLayer_4->addChild(m_IndexListView);
	m_IndexListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

	btnMsgSize.width  =245;
	btnMsgSize.height =16;
	m_nLineLen = 350 * 2/12-3;   //显示字符 行的长度
	m_RankListView = ListView::create();
	// set list view direction
	m_RankListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	m_RankListView->setTouchEnabled(true);
	m_RankListView->setBounceEnabled(true);
	m_RankListView->setBackGroundImage("loadingStart.png");
	m_RankListView->setBackGroundImageColor(ccc3(0,30,19));
	//m_RankListView->setBackGroundColor(ccc3(0,30,19),ccc3(0,30,19));

	m_RankListView->setBackGroundImageScale9Enabled(true);
	//listView->setBackGroundColorOpacity(0);
	m_RankListView->setBackGroundImageOpacity(50);
	m_RankListView->setSize(CCSizeMake(350, 333));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	m_RankListView->setPosition(ccp(270,26));
	m_RankListView->addEventListenerListView(this, listvieweventselector(KuiCometoMap::selectedMsgListItemEvent));
	_PageLayer_4->addChild(m_RankListView);
	m_RankListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);


	ArrangeDefaultData();

	//活动战报---------------------------------------------
	_PageLayer_5 = Layer::create();
	_PageLayer_5->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_5);
	//再添加一层分页背景
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0,0));
	pageSprite->setPosition(ccp(19,23));
	pageSprite->setColor(ccc3(0,30,19));
	pageSprite->setOpacity(200);
	_PageLayer_5->addChild(pageSprite,-1);
	if (Ini.Load("\\Ui\\Ui3\\即时战报界面.ini"))
	{
		float mainOffsetY = 108;

		Ini.GetInteger("Main", "Left_Right", 0, &m_nLeft_Right);
		char Buff[128];
		/*Ini.GetString("FactionName","0","",Buff,sizeof(Buff));*/
		char szKey[6];
		int i;
		for (i = 0; i < 2; i++)
		{//门派名？
			sprintf(szKey, "%d", i);		
			Ini.GetString("FactionName", szKey, "", m_szFaction[i], sizeof(m_szFaction[i]));
		}
		//活动名称  ,m_origin.y+m_size.height/2-115  m_size.height-80  m_origin.y+m_size.height/2
		m_BattleWarTxt = LabelTTF::create(translate(strCoreInfo["Label_Event_BattleWar"].c_str()).c_str(),_language_FontPath,14);
		m_BattleWarTxt->setColor(ccc3(235,231,148));
		m_BattleWarTxt->setAnchorPoint(ccp(0,0));
		m_BattleWarTxt->setPosition(ccp(m_origin.x-m_size.width/2-40,m_size.height-mainOffsetY));//155
		_PageLayer_5->addChild(m_BattleWarTxt);

		//队伍1
		LabelTTF* m_WinCondition = LabelTTF::create(translate(strCoreInfo["Label_Event_TongSide"].c_str()).c_str(),_language_FontPath,14);
		m_WinCondition->setColor(ccc3(235,231,148));
		m_WinCondition->setAnchorPoint(ccp(0,0));
		m_WinCondition->setPosition(ccp(250,m_size.height-mainOffsetY));
		_PageLayer_5->addChild(m_WinCondition);

		t_sprintf(nSprName, "0 %s", translate(strCoreInfo["Label_Event_People"].c_str()).c_str());

		m_WinConditionVal = LabelTTF::create(nSprName,_language_FontPath,14);
		m_WinConditionVal->setColor(ccc3(235,231,148));
		m_WinConditionVal->setAnchorPoint(ccp(0,0));
		m_WinConditionVal->setPosition(ccp(300,m_size.height-mainOffsetY)); 
		_PageLayer_5->addChild(m_WinConditionVal);

		
		//队伍2
		LabelTTF* m_Proportion = LabelTTF::create(translate(strCoreInfo["Label_Event_KimSide"].c_str()).c_str(),_language_FontPath,14);
		m_Proportion->setColor(ccc3(235,231,148));
		m_Proportion->setAnchorPoint(ccp(0,0));
		m_Proportion->setPosition(ccp(360,m_size.height-mainOffsetY));
		_PageLayer_5->addChild(m_Proportion);

		m_ProportionVal = LabelTTF::create(nSprName,_language_FontPath,14);
		m_ProportionVal->setColor(ccc3(235,231,148));
		m_ProportionVal->setAnchorPoint(ccp(0,0));
		m_ProportionVal->setPosition(ccp(410,m_size.height-mainOffsetY));
		_PageLayer_5->addChild(m_ProportionVal);
		

	    //剩余时间 
		LabelTTF* m_LeftTime = LabelTTF::create(translate(strCoreInfo["Label_Event_TimeLeft"].c_str()).c_str(),_language_FontPath,14);
		m_LeftTime->setColor(ccc3(235,231,148));
		m_LeftTime->setAnchorPoint(ccp(0,0));
		m_LeftTime->setPosition(ccp(460,m_size.height-mainOffsetY));
		_PageLayer_5->addChild(m_LeftTime);

		t_sprintf(nSprName, "%s", translate(strCoreInfo["Label_Event_TimeLeft"].c_str()).c_str(), 0, 0);

		m_LeftTimeVal = LabelTTF::create(nSprName,_language_FontPath,14);
		m_LeftTimeVal->setColor(ccc3(235,231,148));
		m_LeftTimeVal->setAnchorPoint(ccp(0,0));
		m_LeftTimeVal->setPosition(ccp(540,m_size.height-mainOffsetY));
		_PageLayer_5->addChild(m_LeftTimeVal);

		//个人战报
		LabelTTF* m_ReportItem = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfReport"].c_str()).c_str(),_language_FontPath,14);
		m_ReportItem->setColor(ccc3(235,231,148));
		m_ReportItem->setAnchorPoint(ccp(0,0));
		m_ReportItem->setPosition(ccp(m_origin.x-m_size.width/2-40,m_size.height-(mainOffsetY+25))); //180-155
		_PageLayer_5->addChild(m_ReportItem);

		//数量
		LabelTTF* m_ObjNum = LabelTTF::create(translate(strCoreInfo["Label_Event_ObjNum"].c_str()).c_str(),_language_FontPath,14);
		m_ObjNum->setColor(ccc3(235,231,148));
		m_ObjNum->setAnchorPoint(ccp(0,0));
		m_ObjNum->setPosition(ccp(m_origin.x-m_size.width/2+190,m_size.height-(mainOffsetY+25)));
		_PageLayer_5->addChild(m_ObjNum);
		
		//积分
		LabelTTF* m_SelfGrade = LabelTTF::create(translate(strCoreInfo["Label_Event_Grade"].c_str()).c_str(),_language_FontPath,14);
		m_SelfGrade->setColor(ccc3(235,231,148));
		m_SelfGrade->setAnchorPoint(ccp(0,0));
		m_SelfGrade->setPosition(ccp(m_origin.x-m_size.width/2+380,m_size.height-(mainOffsetY+25)));
		_PageLayer_5->addChild(m_SelfGrade);

		LabelTTF* m_SelfInfoItemName[MAX_SELFINFO_ITEMNAME];
		int offsetY=18;
		for (i = 0; i < MAX_SELFINFO_ITEMNAME; i++)
		{
			sprintf(szKey, "%d", i+1);
			Ini.GetString("ItemName", szKey, "", Buff, sizeof(Buff));
			m_SelfInfoItemName[i] = LabelTTF::create(translate(Buff).c_str(),_language_FontPath,14);
			//m_SelfInfoItemName[i] ->setColor(ccc3(235,231,148));
			m_SelfInfoItemName[i] ->setAnchorPoint(ccp(0,0));
			m_SelfInfoItemName[i] ->setPosition(ccp(m_origin.x-m_size.width/2-30,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
			_PageLayer_5->addChild(m_SelfInfoItemName[i] );
		}	

		//数量值
		for (i = 0; i < MAX_SELFINFO_ITEMNAME; i++)
		{
			m_SelfInfoObj[i] = LabelTTF::create("0",_language_FontPath,14);
			m_SelfInfoObj[i] ->setAnchorPoint(ccp(0,0));
			m_SelfInfoObj[i] ->setPosition(ccp(m_origin.x-m_size.width/2+200,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
			_PageLayer_5->addChild(m_SelfInfoObj[i]);
		}
		//积分值
		for (i = 0; i < MAX_SELFINFO_ITEMNAME; i++)
		{
			m_SelfInfoGrade[i] = LabelTTF::create("0",_language_FontPath,14);
			m_SelfInfoGrade[i] ->setAnchorPoint(ccp(0,0));
			m_SelfInfoGrade[i] ->setPosition(ccp(m_origin.x-m_size.width/2+390,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
			_PageLayer_5->addChild(m_SelfInfoGrade[i]);
		}
		
		//个人荣誉积分  m_SelfCurGradeVal
		LabelTTF* m_SelfCurGrade = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfCurGrade"].c_str()).c_str(),_language_FontPath,14);
		m_SelfCurGrade->setAnchorPoint(ccp(0,0));
		m_SelfCurGrade->setPosition(ccp(m_origin.x-m_size.width/2-90,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
		_PageLayer_5->addChild(m_SelfCurGrade);
		m_SelfCurGradeVal = LabelTTF::create("0",_language_FontPath,14);
		m_SelfCurGradeVal->setAnchorPoint(ccp(0,0));
		m_SelfCurGradeVal->setPosition(ccp(m_origin.x-m_size.width/2+70,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
		_PageLayer_5->addChild(m_SelfCurGradeVal);
		
		//死亡次数
		LabelTTF* m_SelfCurDeath = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfCurDeath"].c_str()).c_str(),_language_FontPath,14);
		m_SelfCurDeath->setAnchorPoint(ccp(0,0));
		m_SelfCurDeath->setPosition(ccp(m_origin.x-m_size.width/2+130,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
		_PageLayer_5->addChild(m_SelfCurDeath);
		m_SelfCurDeathVal = LabelTTF::create("0",_language_FontPath,14);
		m_SelfCurDeathVal->setAnchorPoint(ccp(0,0));
		m_SelfCurDeathVal->setPosition(ccp(m_origin.x-m_size.width/2+205,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
		_PageLayer_5->addChild(m_SelfCurDeathVal);
		
		//连斩数
		LabelTTF* m_SelfCurMaxKill = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfCurMaxKill"].c_str()).c_str(),_language_FontPath,14);
		m_SelfCurMaxKill->setAnchorPoint(ccp(0,0));
		m_SelfCurMaxKill->setPosition(ccp(m_origin.x-m_size.width/2+230,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
		_PageLayer_5->addChild(m_SelfCurMaxKill);
		m_SelfCurMaxKillVal = LabelTTF::create("0",_language_FontPath,14);
		m_SelfCurMaxKillVal->setAnchorPoint(ccp(0,0));
		m_SelfCurMaxKillVal->setPosition(ccp(m_origin.x-m_size.width/2+315,m_size.height-(mainOffsetY+25)-(i+1)*offsetY));
		_PageLayer_5->addChild(m_SelfCurMaxKillVal);
		
		int nTempY=m_size.height-(mainOffsetY+25)-(i+1)*offsetY-7-offsetY;

		
		for (i = 0; i < MISSION_STATNUM; i++)
		{//十大阵营 
			m_TopTenPlayFaction[i] = LabelTTF::create(translate(strCoreInfo["Label_Event_TopTenFaction"].c_str()).c_str(),_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenPlayFaction[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenPlayFaction[i]->setColor(ccc3(235,231,148));

			m_TopTenPlayFaction[i]->setAnchorPoint(ccp(0,0));
			m_TopTenPlayFaction[i]->setPosition(ccp(m_origin.x-m_size.width/2-95,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenPlayFaction[i]);
		}

		//十大玩家
		LabelTTF* m_TopTenPlayName = LabelTTF::create(translate(strCoreInfo["Label_Event_TopTen"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenPlayName->setColor(ccc3(235,231,148));
		m_TopTenPlayName->setAnchorPoint(ccp(0,0));
		m_TopTenPlayName->setPosition(ccp(m_origin.x-m_size.width/2-40,nTempY));
		_PageLayer_5->addChild(m_TopTenPlayName);


		for (i = 0; i < MISSION_STATNUM; i++)
		{//十大玩家姓名
			m_TopTenPlayNameTxt[i] = LabelTTF::create(translate(strCoreInfo["Label_Event_TopTenName"].c_str()).c_str(),_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenPlayNameTxt[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenPlayNameTxt[i]->setColor(ccc3(235,231,148));

			m_TopTenPlayNameTxt[i]->setAnchorPoint(ccp(0,0));
			m_TopTenPlayNameTxt[i]->setPosition(ccp(m_origin.x-m_size.width/2-40,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenPlayNameTxt[i]);
		}	

		//十大积分
		LabelTTF* m_TopTenGrade = LabelTTF::create(translate(strCoreInfo["Label_Event_Grade"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenGrade->setColor(ccc3(235,231,148));
		m_TopTenGrade->setAnchorPoint(ccp(0,0));
		m_TopTenGrade->setPosition(ccp(m_origin.x-m_size.width/2+60,nTempY));
		_PageLayer_5->addChild(m_TopTenGrade);

		for (i = 0; i < MISSION_STATNUM; i++)
		{ //十大积分
			m_TopTenGradeVal[i] = LabelTTF::create("0",_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenGradeVal[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenGradeVal[i]->setColor(ccc3(235,231,148));

			m_TopTenGradeVal[i]->setAnchorPoint(ccp(0,0));
			m_TopTenGradeVal[i]->setPosition(ccp(m_origin.x-m_size.width/2+70,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenGradeVal[i]);
		}

		//击杀NPC
		LabelTTF* m_TopTenKillNpc = LabelTTF::create(translate(strCoreInfo["Label_Event_KillNpc"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenKillNpc->setColor(ccc3(235,231,148));
		m_TopTenKillNpc->setAnchorPoint(ccp(0,0));
		m_TopTenKillNpc->setPosition(ccp(m_origin.x-m_size.width/2+110,nTempY));
		_PageLayer_5->addChild(m_TopTenKillNpc);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//十大击杀NPC
			m_TopTenKillNpcVal[i] = LabelTTF::create("0",_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenKillNpcVal[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenKillNpcVal[i]->setColor(ccc3(235,231,148));

			m_TopTenKillNpcVal[i]->setAnchorPoint(ccp(0,0));
			m_TopTenKillNpcVal[i]->setPosition(ccp(m_origin.x-m_size.width/2+125,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenKillNpcVal[i]);
		}

		//PK玩家
		LabelTTF* m_TopTenPkPlayer = LabelTTF::create(translate(strCoreInfo["Label_Event_KillPlayer"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenPkPlayer->setColor(ccc3(235,231,148));
		m_TopTenPkPlayer->setAnchorPoint(ccp(0,0));
		m_TopTenPkPlayer->setPosition(ccp(m_origin.x-m_size.width/2+180,nTempY));
		_PageLayer_5->addChild(m_TopTenPkPlayer);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//十大PK玩家
			m_TopTenPkPlayerVal[i] = LabelTTF::create("0",_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenPkPlayerVal[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenPkPlayerVal[i]->setColor(ccc3(235,231,148));

			m_TopTenPkPlayerVal[i]->setAnchorPoint(ccp(0,0));
			m_TopTenPkPlayerVal[i]->setPosition(ccp(m_origin.x-m_size.width/2+200,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenPkPlayerVal[i]);
		}	
		
		//连斩
		LabelTTF* m_TopTenMaxKill = LabelTTF::create(translate(strCoreInfo["Label_Event_MaxKill"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenMaxKill->setColor(ccc3(235,231,148));
		m_TopTenMaxKill->setAnchorPoint(ccp(0,0));
		m_TopTenMaxKill->setPosition(ccp(m_origin.x-m_size.width/2+250,nTempY));
		_PageLayer_5->addChild(m_TopTenMaxKill);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//十大P连斩
			m_TopTenMaxKillVal[i] = LabelTTF::create("0",_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenMaxKillVal[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenMaxKillVal[i]->setColor(ccc3(235,231,148));

			m_TopTenMaxKillVal[i]->setAnchorPoint(ccp(0,0));
			m_TopTenMaxKillVal[i]->setPosition(ccp(m_origin.x-m_size.width/2+260,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenMaxKillVal[i]);
		}
		
		//夺宝
		LabelTTF* m_TopTenGetItem = LabelTTF::create(translate(strCoreInfo["Label_Event_GetItem"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenGetItem->setColor(ccc3(235,231,148));
		m_TopTenGetItem->setAnchorPoint(ccp(0,0));
		m_TopTenGetItem->setPosition(ccp(m_origin.x-m_size.width/2+300,nTempY));
		_PageLayer_5->addChild(m_TopTenGetItem);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//夺宝
			m_TopTenGetItemVal[i] = LabelTTF::create("0",_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenGetItemVal[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenGetItemVal[i]->setColor(ccc3(235,231,148));

			m_TopTenGetItemVal[i]->setAnchorPoint(ccp(0,0));
			m_TopTenGetItemVal[i]->setPosition(ccp(m_origin.x-m_size.width/2+310,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenGetItemVal[i]);
		}
		
		//夺旗
		LabelTTF* m_TopTenGetFlag = LabelTTF::create(translate(strCoreInfo["Label_Event_GetFlag"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenGetFlag->setColor(ccc3(235,231,148));
		m_TopTenGetFlag->setAnchorPoint(ccp(0,0));
		m_TopTenGetFlag->setPosition(ccp(m_origin.x-m_size.width/2+355,nTempY));
		_PageLayer_5->addChild(m_TopTenGetFlag);
		for (i = 0; i < MISSION_STATNUM; i++)
		{
			m_TopTenGetFlagVal[i] = LabelTTF::create("0",_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenGetFlagVal[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenGetFlagVal[i]->setColor(ccc3(235,231,148));

			m_TopTenGetFlagVal[i]->setAnchorPoint(ccp(0,0));
			m_TopTenGetFlagVal[i]->setPosition(ccp(m_origin.x-m_size.width/2+365,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenGetFlagVal[i]);
		}

		//死亡
		LabelTTF* m_TopTenDeath = LabelTTF::create(translate(strCoreInfo["Label_Event_Death"].c_str()).c_str(),_language_FontPath,14);
		m_TopTenDeath->setColor(ccc3(235,231,148));
		m_TopTenDeath->setAnchorPoint(ccp(0,0));
		m_TopTenDeath->setPosition(ccp(m_origin.x-m_size.width/2+420,nTempY));
		_PageLayer_5->addChild(m_TopTenDeath);

		for (i = 0; i < MISSION_STATNUM; i++)
		{
			m_TopTenDeathVal[i] = LabelTTF::create("0",_language_FontPath,12);

			if(i % m_nLeft_Right)
				m_TopTenDeathVal[i]->setColor(ccc3(255,255,255));
			else
				m_TopTenDeathVal[i]->setColor(ccc3(235,231,148));

			m_TopTenDeathVal[i]->setAnchorPoint(ccp(0,0));
			m_TopTenDeathVal[i]->setPosition(ccp(m_origin.x-m_size.width/2+430,nTempY-(i+1)*16));
			_PageLayer_5->addChild(m_TopTenDeathVal[i]);
		}

		Ini.Clear();
	}


	_PageLayer_1->setVisible(true);
	_PageLayer_2->setVisible(false);
	_PageLayer_3->setVisible(false);
	_PageLayer_4->setVisible(false);
	_PageLayer_5->setVisible(false);

	setBtnTouchEnble(1,true);
if (m_IndexListView)
	m_IndexListView->setVisible(false);
if (m_RankListView)
	m_RankListView->setVisible(false);
	setBtnTouchEnabled(m_IndexListView,false);
	setBtnTouchEnabled(m_RankListView,false);

if  (m_IndexListView_HuoDong)
	m_IndexListView_HuoDong->setVisible(false);
    setBtnTouchEnabled(m_IndexListView_HuoDong,false);
}

/****************************************************************************
*功能：安排默认数据的显示
*****************************************************************************/
void KuiCometoMap::ArrangeDefaultData()
{
	KIniFile Ini;

	if (Ini.Load(INDEX_AND_RANK_MAPPING))
	{
		KRankIndex *pIndex = NULL;
		int nCount;

    	m_IndexData.Clear();
		m_pCurrentIndexNode = NULL;
    	m_RankData.Clear();
		Ini.GetInteger("Main", "List", 0, &nCount);
		pIndex = new KRankIndex[nCount];

		if(pIndex)
		{
			char szSec[32]={0};
			int i,j;
    		for(i=0;i < nCount;++i)
		    {
				t_sprintf(szSec, "%d", i);
				Ini.GetInteger(szSec, "ID", -1, &j);
				pIndex[i].usIndexId = (unsigned short)j;
				pIndex[i].bValueAppened = 1;
				pIndex[i].bSortFlag = 1;
		    }
			NewIndexArrive(nCount, pIndex);
			m_pCurrentIndexNode = m_IndexData.Reset();
			delete [] pIndex;
            pIndex=NULL;
		}
	}

	Ini.Clear();
}

/****************************************************************************
*功能：新的排名信息来了
*****************************************************************************/
void KuiCometoMap::NewRankArrive(unsigned int uParam, KRankMessage *pRankData)
{
	CCLOG("KuiCometoMap::NewRankArrive");
	AddRank(uParam, pRankData);
	StoreNewDataToTempFile(uParam, pRankData);
}

/****************************************************************************
*功能：新的索引消息来了
*****************************************************************************/
void KuiCometoMap::NewIndexArrive(unsigned int uParam, struct KRankIndex *pIndex,bool command)
{
	/*if(isOpen)*/
	{
		if(m_pLastGettimes)
		{
			delete(m_pLastGettimes);
			m_pLastGettimes = NULL;
		}
		if(uParam > 0)
		{//如果有数据
			m_pLastGettimes = new unsigned int[uParam];
			if(m_pLastGettimes)
			{
				memset(m_pLastGettimes, 0, sizeof(unsigned int) * uParam);
			}
		}
	}
	CCLOG("KuiCometoMap::NewIndexArrive");
	AddIndex(uParam, pIndex,command);
	StoreNewIndexToTempFile(uParam, pIndex);
}


/****************************************************************************
*功能：把索引和排名记录进临时文件----写文件
*****************************************************************************/
void KuiCometoMap::StoreTempIni()
{
	KIniFile Ini;
	int  nCount, i;
	KRankNode *pNode;
	KRankIndexNode *pIndexNode;
	char szSection[32]={0}, szKey[32]={0}, szFileName[128]={0};

	t_sprintf(szFileName, "%s%s", m_SDcardDirPath.c_str(), INDEX_AND_RANK_DATA_INI);
    
	Ini.Load(szFileName,true);

	//先写索引
	nCount = m_IndexData.GetCount();
	if(nCount)
	{
		Ini.WriteInteger("Index", "Count", nCount);
		pIndexNode = m_IndexData.Reset();

		for(i = 0;i < nCount;++i)
		{
			t_sprintf(szKey, "%d_ID", i + 1);
			Ini.WriteInteger("Index", szKey, pIndexNode->usIndexId);
			t_sprintf(szKey, "%d_Appened", i + 1);
			Ini.WriteInteger("Index", szKey, pIndexNode->bValueAppened);
			t_sprintf(szKey, "%d_SortFlag", i + 1);
			Ini.WriteInteger("Index", szKey, pIndexNode->bSortFlag);  //写文件
			pIndexNode = m_IndexData.NextItem();
			if(!pIndexNode) break;
		}
	}
	//然后写排名
	nCount = m_RankData.GetCount();
	if(nCount && m_pCurrentIndexNode)
	{
		t_sprintf(szSection, "%d", m_pCurrentIndexNode->usIndexId);
		Ini.WriteInteger(szSection, "Count", nCount);
		pNode = m_RankData.Reset();
		for(i = 0;i < nCount;++i)
		{
			t_sprintf(szKey, "%d", i + 1);
			Ini.WriteStruct(szSection, szKey, pNode, sizeof(KRankMessage));
			pNode = m_RankData.NextItem();
			if(!pNode) break;
		}
	}
	Ini.Save(szFileName);  //保存文件
	Ini.Clear();
}

/****************************************************************************
*功能：把新收到的索引资料存到临时文件
*****************************************************************************/
void KuiCometoMap::StoreNewIndexToTempFile(unsigned int uParam, KRankIndex *pInData)
{
	KIniFile Ini;
	char szKey[32]={0}, szFileName[128]={0};
	KRankIndex *pIncome;
	int  nCount, nIniCount, i;

	nCount = uParam;
	pIncome= pInData;

	t_sprintf(szFileName, "%s%s", m_SDcardDirPath.c_str(), INDEX_AND_RANK_DATA_INI);

	Ini.Load(szFileName,true);

	Ini.GetInteger("Index", "Count", 0, &nIniCount);
	Ini.WriteInteger("Index", "Count", nIniCount + nCount);
	for(i = 0;i < nCount;++i)
	{
		t_sprintf(szKey, "%d_ID", i + 1 + nIniCount);
		Ini.WriteInteger("Index", szKey, pIncome[i].usIndexId);
		t_sprintf(szKey, "%d_Appened", i + 1 + nIniCount);
		Ini.WriteInteger("Index", szKey, pIncome[i].bValueAppened);
		t_sprintf(szKey, "%d_SortFlag", i + 1 + nIniCount);
		Ini.WriteInteger("Index", szKey, pIncome[i].bSortFlag);
	}
	Ini.Save(szFileName);
	Ini.Clear();
}

/****************************************************************************
*功能：把新收到的排名资料存到临时文件
*****************************************************************************/
void KuiCometoMap::StoreNewDataToTempFile(unsigned int uParam, KRankMessage *pInData)
{
	KIniFile Ini;
	KRankMessage *pIncome;
	int  nCount, nIniCount, nID, i;
	char szSection[32]={0}, szKey[32]={0}, szFileName[128]={0};

	nCount = uParam & 0xffff;
	nID    = uParam >> 16;
	pIncome= pInData;

	t_sprintf(szFileName, "%s%s", m_SDcardDirPath.c_str(), INDEX_AND_RANK_DATA_INI);

	Ini.Load(szFileName,true);
	t_sprintf(szSection, "%d", nID);
	Ini.GetInteger(szSection, "Count", 0, &nIniCount);
	Ini.WriteInteger(szSection, "Count", nIniCount + nCount);
	for(i = 0;i < nCount;++i)
	{
		t_sprintf(szKey, "%d", i + 1 + nIniCount);
		Ini.WriteStruct(szSection, szKey, pIncome + i, sizeof(KRankMessage));
	}
	Ini.Save(szFileName);
	Ini.Clear();
}

/****************************************************************************
*功能：添加排名信息
*****************************************************************************/
void KuiCometoMap::AddRank(unsigned int uParam, KRankMessage *pRankData)
{
	KRankMessage  *pIncome;
	int nID, nCount, i;
	KRankNode Node;

	pIncome = pRankData;
	nCount  = uParam & 0xffff;
	nID     = uParam >> 16;
    
    char strValue[20];
    
    //CCLOG(strValue);
    
	if(m_pCurrentIndexNode && nID == m_pCurrentIndexNode->usIndexId)
	{
        
		for(i = 0;i < nCount;++i)
		{  
            //sprintf(strValue, "Rank count: %d, nID: %d, szMsg: %s", nCount, nID, pIncome->szMsg[0]);
            //ccMessageBox_new(strValue);
            CCLOG("KuiCometoMap::AddRank Rank count: %d, nID: %d, szMsg: %s", nCount, nID, pIncome->szMsg);
			if(pIncome->szMsg[0])
			{
				memcpy(&Node, pIncome, sizeof(KRankMessage));
				m_RankData.AddItem(Node);
			}
			pIncome++;
		}
		m_bIsRankDataChange = true;
	}
}
/****************************************************************************
*功能：添加索引信息
*****************************************************************************/

void KuiCometoMap::AddIndex(unsigned int uParam, struct KRankIndex *pIndex,bool command)
{
	KRankIndex  *pIncome;
	KRankIndexNode Node;
	char szSec[32];
	int nCount, i, nValue;

	nCount = uParam;
	pIncome = pIndex;
	if(!m_IndexIDIni.IsSectionExist("Main"))
		m_IndexIDIni.Load(INDEX_AND_RANK_MAPPING);

	for(i = 0;i < nCount;i++)
	{
		memcpy(&Node, pIncome, sizeof(KRankIndex));
		if(command)
			t_sprintf(szSec, "%d", pIncome->usIndexId);
		else
			t_sprintf(szSec, "%d", i);

		m_IndexIDIni.GetString(szSec, "Name", "", Node.szMsg, MAX_RANK_MESSAGE_LENGTH);
        CCLOG("Name 1197: %s", Node.szMsg);
		Node.nMsgLen = strlen(Node.szMsg);

		m_IndexIDIni.GetString(szSec, "Unit", "", Node.szUnit, sizeof(Node.szUnit));
		m_IndexIDIni.GetInteger(szSec, "ID", -1, &nValue);
		Node.usIndexId = nValue;
		m_IndexIDIni.GetInteger(szSec, "Count", 0, &nValue);
		Node.nCount = nValue;
		Node.nIndex = i;
		if(command)
			Node.nNode = 1;
		else
			m_IndexIDIni.GetInteger(szSec, "Node", 0, &Node.nNode);

		m_IndexData.AddItem(Node);  //排名索引按钮列表内容56
		//开始添加按钮

		pIncome++;
	}
	m_bIsIndexDataChange = TRUE;
	CCLOG("KuiCometoMap::AddIndex: m_bIsIndexDataChange: %d",m_bIsIndexDataChange);

}


void KuiCometoMap::selectedListItemEvent_HuoDOng(CCObject* pSender, ListViewEventType type, Touch*pTouch)
{
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
		{
		   // MessageBox("11111", "22222");

			ListView* listViewEx = static_cast<ListView*>(pSender);
			if (listViewEx)
			{
				int _nSelIndex = listViewEx->getCurSelectedIndex();

				Widget *item = listViewEx->getItem(_nSelIndex);
				if  (item)
				{
					Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
					if  (button)
					{
						/*	char nTempStr[64];
						t_sprintf(nTempStr,"%d",button->getTag());
						ccMessageBox_new(nTempStr,"",true);*/
						int nTaskNo = button->getTag();
						if  (g_pCoreShell)
						    g_pCoreShell->OperationRequest(GOI_MAP_SUNYI,nTaskNo,2);
					}
				}
			}
		}
		break;
	case LISTVIEW_ONSELECTEDITEM_END:
		break;
	default:
		break;
	}
}

//点击按钮回调
void KuiCometoMap::selectedMainListItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	char msg[64];
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
		{
			/*if (ptaskMsglistView)
			ptaskMsglistView->removeAllItems();*/

			ListView* listViewEx = static_cast<ListView*>(pSender);
			if (listViewEx)
			{
				__nSelIndex = listViewEx->getCurSelectedIndex();
				
				Widget *item = listViewEx->getItem(__nSelIndex);
				if  (item)
				{
					Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
					if  (button)
					{
						KRankIndexNode *nCurData = (KRankIndexNode *)button->getUserData();
						if (nCurData)
						{
							if (nCurData->usIndexId==65535)
							{
								/*char mTemp[64];
								t_sprintf(mTemp,"%d",nCurData->nIndex);
								ccMessageBox_new(mTemp,"test");*/
								if (nCurData->nCount>0 && !button->getCustomState())
								{
									for (int i=0;i<nCurData->nCount;i++)
									{
										KRankIndexNode *SelNode = m_IndexData.GetItem(nCurData->nIndex+1+i);
										if (!SelNode) continue;
										Button* custom_button = Button::create();
										custom_button->setName("TextButton");
										custom_button->setTouchEnabled(true);
										custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
										custom_button->setScale9Enabled(true);
										custom_button->setSize(btnCurSize);

										Layout *custom_item = Layout::create();
										custom_item->setSize(btnCurSize);
										custom_button->setPosition(ccp(btnCurSize.width/2,btnCurSize.height/2));
										custom_item->addChild(custom_button);
										custom_button->setUserData(SelNode);
										custom_button->setTitleFontSize(14);
										m_IndexListView->insertCustomItem(custom_item,__nSelIndex+1+i);
										char nTempInfo[128];
										t_sprintf(nTempInfo,"%s",SelNode->szMsg);
										custom_button->setTitleText(translate(nTempInfo));
										custom_button->setTitleColor(Color3B::WHITE);
									}
									m_IndexListView->refreshView();
									button->setCustomState(true);
								}
								else
								{	//如果是打开的 第二次按下 就删除						
									removeitems();
									removeitems();
									removeitems();
									removeitems();
									button->setCustomState(false);
								}
							}
							else
							{//打开其他的
								if (nCurData->usIndexId>0) 
								{
									/*KUiScrptinfo nVal;
									memset(&nVal, 0, sizeof(KUiScrptinfo));
									if (g_pCoreShell)
									g_pCoreShell->GetGameData(GDI_SCRIPT_VAL_WITH, (long)&nVal,1,nCurData->nTaskId); */ //执行脚本返回的内容
									//ccMessageBox_new(nCurData->szMsg,"测试");

									m_nLastIndex = __nSelIndex;
									// Get the content of "nParam" index.
									//KRankIndexNode *SelNode = m_IndexData.GetItem(__nSelIndex);
									if(nCurData)
									{
										m_pCurrentIndexNode = nCurData;
										UpdateRankData(nCurData->usIndexId);  //显示某类型的排名
									}

								}
							}
						}
					}
				}
			}	
			break;
		}
	case LISTVIEW_ONSELECTEDITEM_END:
		break;
	default:
		break;
	}
}

/****************************************************************************
*功能：从INI中载入排名数据
*****************************************************************************/
BOOL KuiCometoMap::LoadRankIni(KIniFile *Ini, int nID)
{
	char szSection[32]={0}, szKey[32]={0};
	BOOL nRet           = FALSE;
	KRankMessage *pData = NULL;
	KRankMessage  NewNode;
	int  nCount, i;

	t_sprintf(szSection, "%d", nID);
	if(Ini->IsSectionExist(szSection))
	{
		Ini->GetInteger(szSection, "Count", 0, &nCount);
		if(!pData)
			pData = new KRankMessage[nCount];
		if(pData && nCount)
		{
			for(i = 1;i <= nCount;++i)
			{
				memset(&NewNode, 0, sizeof(KRankMessage));
				t_sprintf(szKey, "%d", i);
				Ini->GetStruct(szSection, szKey, &NewNode, sizeof(KRankMessage));
				memcpy(pData + i - 1, &NewNode, sizeof(KRankMessage));
			}

			AddRank((nID << 16) + nCount, pData);
			m_bIsRankDataChange = nRet = true;
			delete [] pData;
			pData = NULL;
		}
	}

	return nRet;
}

/****************************************************************************
*功能：从Core那里获取排名数据
*****************************************************************************/
void KuiCometoMap::SendGetRankToCore(int nID)
{
	if(g_pCoreShell && m_pLastGettimes && IR_GetCurrentTime() - m_pLastGettimes[m_nLastIndex] > GET_RANK_TIME_OUT)
	{
        CCLOG("SendGetRankToCore 1403 nID: %d", nID);
		m_pLastGettimes[m_nLastIndex] = IR_GetCurrentTime();
		g_pCoreShell->OperationRequest(GOI_QUERY_RANK_INFORMATION, (unsigned long)nID, 0);
	}
}

/****************************************************************************
*功能：更新排名数据-有INI就取INI，没有就问Core要，WAKAKA
*****************************************************************************/
void KuiCometoMap::UpdateRankData(int nID)
{
	KIniFile Ini;

	m_RankData.Clear();

	if (m_RankListView)
	   m_RankListView->removeAllItems();

	char szFileName[128]={0};
	t_sprintf(szFileName, "%s%s",  m_SDcardDirPath.c_str(), INDEX_AND_RANK_DATA_INI);
	
	if(!(Ini.Load(szFileName) && LoadRankIni(&Ini, nID)))
	{//如果有就不更新了
        //CCLOG("UpdateRankData 1425 nID: %d", nID);
		//SendGetRankToCore(nID);//获取排名数据
		//ccMessageBox_new("获取数据成功","测试");
			
			//limit time nut bam
			KUiPlayerGameTime	pInfo;
			memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
			ZeroMemory(&pInfo,sizeof(pInfo));
			if (g_pCoreShell)
				g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

			unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

			if (nBakChickTime>0 && nCurChicktime-nBakChickTime<=5)
			{
				MessageBox("Thao tác quá nhanh, thử lại sau vài giây!","Warring");
				return;
			}
			nBakChickTime = nCurChicktime;
			SendGetRankToCore(nID);
		
	}

	Ini.Clear();
}


void KuiCometoMap::removeitems()
{
	if  (!m_IndexListView) return;
	/*CCArray *items = m_IndexListView->getItems();
	if  (!items)  return;*/

	Vector<Widget*> items = m_IndexListView->getItems();
	int items_count = items.size();

	for (int i=0;i<items_count;i++)
	{
		Widget *item = m_IndexListView->getItem(i);
		if  (item)
		{
			Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
			if  (button)
			{
				KRankIndexNode *nCurData = (KRankIndexNode *)button->getUserData();
				if (nCurData && nCurData->usIndexId!=65535)
					m_IndexListView->removeItem(i);

				if (nCurData && nCurData->usIndexId==65535)
				{
					if  (button->getCustomState())
						button->setCustomState(false);
				}

				if (!nCurData)
					m_IndexListView->removeItem(i);
			}
			else
				m_IndexListView->removeItem(i);
		}
		m_IndexListView->refreshView();
	}
}

void KuiCometoMap::selectedMsgListItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	char msg[64];
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
		{

		}
		break;
	case LISTVIEW_ONSELECTEDITEM_END:
		break;
	default:
		break;
	}
}

void KuiCometoMap::closeShowPad(CCNode *pNode)
{

}
void KuiCometoMap::touchAwardBtnEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;
	KUiPlayerSetTimeInfo	Info;
	memset(&Info, 0, sizeof(KUiPlayerSetTimeInfo));
	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::WHITE);
				int  nTag = nTbtn->getTag();
				switch(nTag)
				{
				case 1:
					Info.nYinLiangTime = _nCurTime;
					break;
				case 2:
					 Info.nExpTime = _nCurTime;
					break;
				case 3:
					Info.nJinBiTime = _nCurTime;
					break;
				case 4:
					Info.nExpPiontTime = _nCurTime;
					break;
				default:
					break;
				}
				g_pCoreShell->GetGameData(GDI_PLAYER_SETTIME_INFO,(long)&Info,nTag-1);
				//nTbtn->setTouchEnabled(false);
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
				nTbtn->setTitleColor(Color3B::YELLOW);
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}

void KuiCometoMap::touchPageBtnEvent(CCObject *pSender, TouchEventType type)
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
				case COUNT_PAGE_SHOUYI:
					{//在线收益
						_curPage = COUNT_PAGE_SHOUYI;
						_PageLayer_1->setVisible(true);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,true);
						//RemoveTempFile();
						m_IndexListView->setVisible(false);
						if (m_RankListView)
						   m_RankListView->setVisible(false);
						setBtnTouchEnabled(m_IndexListView,false);
						setBtnTouchEnabled(m_RankListView,false);
						if (m_IndexListView_HuoDong)
							m_IndexListView_HuoDong->setVisible(false);
						setBtnTouchEnabled(m_IndexListView_HuoDong,false);
					}
					break;
				case AUTOBTN_PAGE_ART:
					{//推荐传送
						_curPage = COUNT_PAGE_MOVEMAP;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(true);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,false);
						//RemoveTempFile();
						m_IndexListView->setVisible(false);
						if (m_RankListView)
						   m_RankListView->setVisible(false);
						setBtnTouchEnabled(m_IndexListView,false);
						setBtnTouchEnabled(m_RankListView,false);
						if (m_IndexListView_HuoDong)
							m_IndexListView_HuoDong->setVisible(false);
						setBtnTouchEnabled(m_IndexListView_HuoDong,false);
					}
					break;
				case AUTOBTN_PAGE_ITEM_1:
					{//活动告示
						_curPage = COUNT_PAGE_TITLE;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(true);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,false);

						if (m_IndexListView_HuoDong)
							m_IndexListView_HuoDong->setVisible(true);
						if (m_IndexListView)
						    m_IndexListView->setVisible(false);
						if (m_RankListView)
						    m_RankListView->setVisible(false);

						setBtnTouchEnabled(m_IndexListView_HuoDong,true);
						setBtnTouchEnabled(m_IndexListView,false);
						setBtnTouchEnabled(m_RankListView,false);
					}
					break;
				case AUTOBTN_PAGE_ITEM_2:
					{//江河排名
						_curPage = COUNT_PAGE_PAIMING;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(true);
						_PageLayer_5->setVisible(false);
						setBtnTouchEnble(1,false);
						m_IndexListView->setVisible(true);
						if (m_RankListView)
						    m_RankListView->setVisible(true);

						setBtnTouchEnabled(m_IndexListView,true);
						setBtnTouchEnabled(m_RankListView,true);

						if (m_IndexListView_HuoDong)
							m_IndexListView_HuoDong->setVisible(false);
						setBtnTouchEnabled(m_IndexListView_HuoDong,false);
					}
					break;
				case AUTOBTN_PAGE_OTHER:
					{//活动战报
						_curPage = COUNT_PAGE_ZHANBAO;
						_PageLayer_1->setVisible(false);
						_PageLayer_2->setVisible(false);
						_PageLayer_3->setVisible(false);
						_PageLayer_4->setVisible(false);
						_PageLayer_5->setVisible(true);

						setBtnTouchEnble(1,false);
						//RemoveTempFile();
						m_IndexListView->setVisible(false);
						if (m_RankListView)
						   m_RankListView->setVisible(false);
						setBtnTouchEnabled(m_IndexListView,false);
						setBtnTouchEnabled(m_RankListView,false);

						if (m_IndexListView_HuoDong)
							m_IndexListView_HuoDong->setVisible(false);
						setBtnTouchEnabled(m_IndexListView_HuoDong,false);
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


void KuiCometoMap::setBtnTouchEnabled(ListView*listView,bool mEnabled)
{
	if  (!listView) return;

	Vector<Widget*> items = listView->getItems();
	int items_count = items.size();

	listView->setTouchEnabled(mEnabled);
	if  (items_count>0)
	{
		int i;
		for (i=0;i<items_count;i++)
		{
			Widget *item = listView->getItem(i);
			if  (item)
			{
				Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
				if  (button)
					button->setTouchEnabled(mEnabled);
			}
		}
	}
}

void KuiCometoMap::setBtnTouchEnble(int index,bool enble)
{
	switch(index)
	{
	case 1:
		{
			if (m_AwardButton_yl)
			    m_AwardButton_yl->setTouchEnabled(enble);//银两/经验
			if (m_AwardButton_fs)
			    m_AwardButton_fs->setTouchEnabled(enble);//声望/福缘
			if (m_AwardButton_jb)
			    m_AwardButton_jb->setTouchEnabled(enble);//金币
			if (m_AwardButton_jf)
			    m_AwardButton_jf->setTouchEnabled(enble);//积分
		}
		break;
	case 3:
		break;
	case 2:
		break;
	case 4:
		break;
	case 5:
		break;
	default:
		break;
	}
}

void KuiCometoMap::movemapCallBack(CCObject* menuItem)
{
	if (menuItem)
	{
		CCMenuItemLabel *nCerBox  = (CCMenuItemLabel * )menuItem;
		if (nCerBox)
		{
            //char msg[64];
			//t_sprintf(msg,"map:%d,index:%s",nCerBox->getTag(),nCerBox->GetTagbyKey().c_str());
			//ccMessageBox_new(msg,"1111");
			//否则开始执行客户端传送脚本
			if (g_pCoreShell)
			{
				char nTempstr[32];
				t_sprintf(nTempstr, "%s", nCerBox->GetTagbyKey().c_str());
				int nIndex =g_Atoui(nTempstr);
			    g_pCoreShell->OperationRequest(GOI_PLAYER_SYSSHOP,0,nIndex-1,3);
			}
		}
	}
}
// -------------------------------------------------------------------------
// 功能	: 更新数据
// -------------------------------------------------------------------------
void KuiCometoMap::UpdateData()
{
	//KUiSkillData m_Skills[SKILLTREE_MAX_SKILL_COUNT]
	if (!g_GameWorld || !g_pCoreShell) return;
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiCometoMap::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	//添加一个关闭按钮　\spr\Ui3\activityguide\closebutton.spr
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
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiCometoMap::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(0,0));

	CCMenu * menu = CCMenu::create(closeConfirm,NULL);
	menu->setPosition(ccp(m_size.width/2,13));//菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\pagebutton.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCTexture2D * check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCTexture2D * check_btn_active = bgCur;

	float nTempFontSize = 14;
	float nOffsetY = 45;

	btnPageBox_1 = Button::create();
	btnPageBox_1->setTouchEnabled(true);
	btnPageBox_1->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_1->setTitleFontSize(nTempFontSize);
	btnPageBox_1->setTitleText(translate(strCoreInfo["Btn_Event_GetOnline"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_1->setPosition(ccp(70, m_size.height - nOffsetY));
	btnPageBox_1->setTag(AUTOBTN_PAGE_BASE);
	btnPageBox_1->setTagbyKey("1");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_1->addTouchEventListener(this, toucheventselector(KuiCometoMap::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_1);
	//ParentNode_ItemEx->addChild(btnPageBox_1);

	btnPageBox_2 = Button::create();
	btnPageBox_2->setTouchEnabled(true);
	btnPageBox_2->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_2->setTitleFontSize(nTempFontSize);
	btnPageBox_2->setTitleText(translate(strCoreInfo["Btn_Event_Teleport"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_2->setPosition(ccp(175, m_size.height - nOffsetY));
	btnPageBox_2->setTag(AUTOBTN_PAGE_ART);
	btnPageBox_2->setTagbyKey("2");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_2->addTouchEventListener(this, toucheventselector(KuiCometoMap::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_2);

	btnPageBox_3 = Button::create();
	btnPageBox_3->setTouchEnabled(true);
	btnPageBox_3->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_3->setTitleFontSize(nTempFontSize);
	btnPageBox_3->setTitleText(translate(strCoreInfo["Btn_Event_EventAnnounce"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_3->setPosition(ccp(280, m_size.height - nOffsetY));
	btnPageBox_3->setTag(AUTOBTN_PAGE_ITEM_1);
	btnPageBox_3->setTagbyKey("3");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_3->addTouchEventListener(this, toucheventselector(KuiCometoMap::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_3);

	btnPageBox_4 = Button::create();
	btnPageBox_4->setTouchEnabled(true);
	btnPageBox_4->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_4->setTitleFontSize(nTempFontSize);
	btnPageBox_4->setTitleText(translate(strCoreInfo["Btn_Event_TopServer"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_4->setPosition(ccp(385, m_size.height - nOffsetY));
	btnPageBox_4->setTag(AUTOBTN_PAGE_ITEM_2);
	btnPageBox_4->setTagbyKey("4");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_4->addTouchEventListener(this, toucheventselector(KuiCometoMap::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_4);

	btnPageBox_5 = Button::create();
	btnPageBox_5->setTouchEnabled(true);
	btnPageBox_5->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_5->setTitleFontSize(nTempFontSize);
	btnPageBox_5->setTitleText(translate(strCoreInfo["Btn_Event_WarReport"].c_str()).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_5->setPosition(ccp(490, m_size.height - nOffsetY));
	btnPageBox_5->setTag(AUTOBTN_PAGE_OTHER);
	btnPageBox_5->setTagbyKey("5");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_5->addTouchEventListener(this, toucheventselector(KuiCometoMap::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_5);
	
	//an menu 2
	btnPageBox_2->setVisible(false);

}
//执行上层对象的回调函数，关闭弹出框
void KuiCometoMap::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
    if (nShowLayer)
		nShowLayer->removeShowSprite();

	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void KuiCometoMap::closePopLayer(CCObject * pSender)
{
	if (nShowLayer)
		nShowLayer->removeShowSprite();

	this->removeFromParent();
}

CCRect KuiCometoMap::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void KuiCometoMap::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos=ParentNode_ItemEx->getPosition();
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
void KuiCometoMap::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin         = ParentNode_ItemEx->getPosition();
	m_lastPoint    = point;
}

//触摸函数onTouchBegan，返回true
bool KuiCometoMap::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Task->getContentSize().width*/,m_size.height/* ParentNode_Task->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	return true;
}


/****************************************************************************
*功能：把Index的数据(m_data)构造进去m_indexList里面，那就可以绘制的时候显示出来
*****************************************************************************/
void KuiCometoMap::ConstructIndexView()
{
	CCLOG("KuiCometoMap::ConstructIndexView: m_pCurrentIndexNode: %d  bValueAppened: %d bSortFlag: %d ",m_pCurrentIndexNode, m_pCurrentIndexNode->bValueAppened, m_pCurrentIndexNode->bSortFlag);
	
	btnNewSize.width = 210; //120 nut button xep hang
	btnNewSize.height= 32;

	KRankIndexNode *pNode;
	int i, nCount;
	
	nCount = m_IndexData.GetCount();
	pNode  = m_IndexData.Reset();
	


    for(i = 0;i < nCount;i++)
	{
		/*m_IndexList.AddString(i, pNode->szMsg, pNode->nNode);*/
		//开始添加 列表按钮
			//KRankIndexNode *SelNode = m_IndexData.GetItem(i);
			if (!pNode) continue;

			if (pNode->usIndexId==65535)
			{//是父节点
				Button* custom_button = Button::create();
				custom_button->setName("TextButton");
				custom_button->setTouchEnabled(true);
				custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
				custom_button->setScale9Enabled(true);
				custom_button->setSize(btnNewSize);

				Layout *custom_item = Layout::create();//nut con cua bang xep hang
				custom_item->setSize(btnNewSize);
				custom_button->setPosition(ccp(btnNewSize.width/2, btnNewSize.height/2));
				custom_item->addChild(custom_button);
				m_IndexListView->pushBackCustomItem(custom_item);
				custom_button->setTag(i+1);
				custom_button->setTagbyKey("-1");//是父节点
				custom_button->setUserData(pNode);
				custom_button->setTitleFontSize(16);
				//pmainListView->insertCustomItem(custom_item,SelNode->nIndex+1);
				char nTempInfo[128];
				t_sprintf(nTempInfo,"%s",pNode->szMsg);
                CCLOG("ConstructIndexView 2011: %s", translate(nTempInfo).c_str());
				custom_button->setTitleText(translate(nTempInfo));
				custom_button->setTitleColor(Color3B::YELLOW);
			}
	
		pNode = m_IndexData.NextItem();
	}
	m_IndexListView->refreshView();
	m_IndexListView->jumpToBottom();

}

/****************************************************************************
*功能：把Rank的排名数据构造进去m_RankList里面，以可以绘制的时候显示出来
*****************************************************************************/
void KuiCometoMap::ConstructRankView()  // 显示排名
{
	int i, nCount;
	KRankNode *pNode;
	nCount = m_RankData.GetCount();
	pNode  = m_RankData.Reset();   ////把焦点移到第一个元素
    CCLOG("ConstructRankView 2031");
	if (m_RankListView)
	   m_RankListView->removeAllItems();

	CCSize nTempSize= CCSizeMake(340,30);

	if(m_pCurrentIndexNode && (m_pCurrentIndexNode->bValueAppened || m_pCurrentIndexNode->bSortFlag) )
	{
		char szBuf[32]={0};
		for(i = 0;i < nCount;++i) 
		{
			pNode->szMsg[pNode->usMsgLen] = KTC_TAB;  //空格 最后个字符 赋值为空格
			pNode->usMsgLen ++;
			//构造额外数据字符串
			if(m_pCurrentIndexNode->bValueAppened)
			{
				t_sprintf(szBuf, "%d", pNode->nValueAppend); //数值
				//有单位就写下单位
				if(m_pCurrentIndexNode->szUnit[0])
				{//单位
					strcat(szBuf,m_pCurrentIndexNode->szUnit);
				}
				//构造好的字符串扩展进排名字符串里（数值+单位）
				memcpy(pNode->szMsg + pNode->usMsgLen, szBuf, strlen(szBuf));
				pNode->usMsgLen += strlen(szBuf);
				pNode->szMsg[pNode->usMsgLen] = '\0'; 
			}
			////展开//绘画带制表符的字符串'\t'
			pNode->usMsgLen = TDrawOutString(pNode->szMsg, pNode->usMsgLen,m_nLineLen, 12);
			pNode->szMsg[pNode->usMsgLen] = '\0'; 
			//开始添加排名列表数据
			Button* custom_button = Button::create();
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(false);
			custom_button->loadTextures("ui/btn_sel.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			custom_button->setOpacity(50);
			custom_button->setSize(nTempSize);

			Layout *custom_item = Layout::create();
			custom_item->setSize(nTempSize);
			custom_button->setPosition(ccp(nTempSize.width/2,nTempSize.height/2));
			custom_item->addChild(custom_button);
			custom_button->setTagbyKey("0");//是父节点

			m_RankListView->pushBackCustomItem(custom_item);

			custom_button->setTitleText(translate(pNode->szMsg).c_str());
			custom_button->setTitleFontSize(14);

			custom_button->setTempTag(i);
							

			pNode = m_RankData.NextItem();
		}//end for
		m_RankListView->refreshView();
	}
	else
	{
		for(i = 0;i < nCount;++i)
		{//绘画带制表符的字符串'\t'
			pNode->usMsgLen = TDrawOutString(pNode->szMsg, pNode->usMsgLen,m_nLineLen, 12);
			pNode->szMsg[pNode->usMsgLen] = '\0'; 
			Button* custom_button = Button::create();
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(false);
			custom_button->loadTextures("ui/btn_sel.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			custom_button->setOpacity(50);
			custom_button->setSize(nTempSize);

			Layout *custom_item = Layout::create();
			custom_item->setSize(nTempSize);
			custom_button->setPosition(ccp(nTempSize.width/2,nTempSize.height/2));
			custom_item->addChild(custom_button);
			custom_button->setTagbyKey("0");//是父节点
			m_RankListView->pushBackCustomItem(custom_item);

			custom_button->setTitleText(translate(pNode->szMsg).c_str());
			custom_button->setTitleFontSize(14);
			custom_button->setTempTag(i);

			pNode = m_RankData.NextItem();
		}

		m_RankListView->refreshView();
	}
}

void KuiCometoMap::update(float delta)
{
  if (isOpen && g_pCoreShell)
  {
	  switch(_curPage)
	  {
	  case COUNT_PAGE_PAIMING:
		  {
			  if(m_bIsIndexDataChange)
			  {
				  ConstructIndexView();
				  CCLOG("KuiCometoMap::update m_bIsIndexDataChange: %d", m_bIsIndexDataChange);
				  m_bIsIndexDataChange = false;
				  /* if (m_nLastIndex < 0 || m_nLastIndex >= m_IndexData.GetCount())
				  {
				  m_IndexList.SetCurSel(0);
				  }*/
			  }
			  if(m_bIsRankDataChange)
			  {
				 // ccMessageBox_new("开始更新排名","测试");
				  CCLOG("KuiCometoMap::update m_bIsRankDataChange: %d", m_bIsRankDataChange);
				  ConstructRankView();
				  m_bIsRankDataChange = false;
			  }
		  }
		  break;
	  case COUNT_PAGE_ZHANBAO:
		  {       
			  TMissionLadderSelfInfo tmp;
			  ZeroMemory(&tmp,sizeof(tmp));
			  g_pCoreShell->GetGameData(GDI_MISSION_SELFDATA,(unsigned long)(&tmp), NULL);	
			  char nTimeInfo[64]={0};
			  if (m_BattleWarTxt)
			     m_BattleWarTxt->setString(translate(tmp.szMissionName).c_str());		//战争名
			  t_sprintf(nTimeInfo," %d %s",tmp.nGlbParam[0], strCoreInfo["Label_Event_People"].c_str());	//全局参数
			  if (m_WinConditionVal)
			     m_WinConditionVal->setString(translate(nTimeInfo).c_str());	//队伍1多少人
			  t_sprintf(nTimeInfo," %d %s",tmp.nGlbParam[1], strCoreInfo["Label_Event_People"].c_str());
			  if (m_ProportionVal)
			     m_ProportionVal->setString(translate(nTimeInfo).c_str());	//队伍2多少人	
			  t_sprintf(nTimeInfo,"%s", strCoreInfo["Label_Time_h_m"].c_str(), tmp.nGlbParam[2]/1080,(tmp.nGlbParam[2]%1080)/18);
			  if (m_LeftTimeVal)
			     m_LeftTimeVal->setString(translate(nTimeInfo).c_str());//剩余时间 (分钟)

			  char nTempChar[32];
			  ZeroMemory(nTempChar,sizeof(nTempChar));
			  t_sprintf(nTempChar,"%d",tmp.nParam[2]);
			  if (m_SelfCurGradeVal)
			      m_SelfCurGradeVal->setString(nTempChar);	    //个人积分
			  t_sprintf(nTempChar,"%d",tmp.nParam[3]);
			  if (m_SelfCurDeathVal)
			     m_SelfCurDeathVal->setString(nTempChar);      	//个人死亡次数
			  if (m_SelfCurMaxKillVal)
			     m_SelfCurMaxKillVal->setString("0");              //个人连斩次数 tmp.nParam[4]

			  t_sprintf(nTempChar,"%d",tmp.nParam[4]);
			  m_SelfInfoObj[PkPlayer]->setString(nTempChar);  	   //PK玩家
			  t_sprintf(nTempChar,"%d",tmp.nParam[5]);
			  m_SelfInfoGrade[PkPlayer]->setString(nTempChar);   //积分

			  t_sprintf(nTempChar,"%d",tmp.nParam[6]);
			  m_SelfInfoObj[NpcKill]->setString(nTempChar);      //击杀NPC
			  t_sprintf(nTempChar,"%d",tmp.nParam[7]);
			  m_SelfInfoGrade[NpcKill]->setString(nTempChar);	  //积分

			  m_SelfInfoObj[MaxKill]->setString("0");	  //最大连斩数  9   tmp.nParam[9]
			  m_SelfInfoGrade[MaxKill]->setString("0");   //积分	tmp.nParam[10]

			  m_SelfInfoObj[GetItem]->setString("0");     //夺宝	  tmp.nParam[11]
			  m_SelfInfoGrade[GetItem]->setString("0");   //积分	tmp.nParam[12]

			  t_sprintf(nTempChar,"%d",tmp.nParam[8]);
			  m_SelfInfoObj[GetFlag]->setString(nTempChar);         //夺旗
			  t_sprintf(nTempChar,"%d",tmp.nParam[9]);
			  m_SelfInfoGrade[GetFlag]->setString(nTempChar);       //积分

			  for (int i = 0; i < MISSION_STATNUM; i ++)
			  {
				  TMissionLadderInfo		tmp;
				  g_pCoreShell->GetGameData(GDI_MISSION_RANKDATA,(unsigned long)(&tmp), i);//MISSION_PARAM_AVAILABLE	
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenPlayFaction[i]->setString(translate(m_szFaction[tmp.ucGroup-1])):m_TopTenPlayFaction[i]->setString("");//地方我方
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenPlayNameTxt[i]->setString(translate(tmp.Name)):m_TopTenPlayNameTxt[i]->setString("");	  //名称
				  t_sprintf(nTempChar,"%d",tmp.nParam[2]);
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenGradeVal[i]->setString(nTempChar):m_TopTenGradeVal[i]->setString("");	  //积分
				  t_sprintf(nTempChar,"%d",tmp.nParam[3]);
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenDeathVal[i]->setString(nTempChar):m_TopTenDeathVal[i]->setString("");	  //死亡
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenMaxKillVal[i]->setString(""):m_TopTenMaxKillVal[i]->setString("");//连斩  SetIntText(tmp.nParam[4])
				  t_sprintf(nTempChar,"%d",tmp.nParam[4]);
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenPkPlayerVal[i]->setString(nTempChar):m_TopTenPkPlayerVal[i]->setString("");//PK玩家
				  t_sprintf(nTempChar,"%d",tmp.nParam[5]);
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenKillNpcVal[i]->setString(nTempChar):m_TopTenKillNpcVal[i]->setString(""); //击杀NPC
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenGetItemVal[i]->setString(""):m_TopTenGetItemVal[i]->setString("");//夺宝 SetIntText(tmp.nParam[11])
				  t_sprintf(nTempChar,"%d",tmp.nParam[8]);
				  tmp.nParam[MISSION_PARAM_AVAILABLE]?m_TopTenGetFlagVal[i]->setString(nTempChar):m_TopTenGetFlagVal[i]->setString("");//夺旗
			  } 
		  }
		  break;
	  case COUNT_PAGE_SHOUYI:{
		KUiPlayerActivityInfo	Info;
		memset(&Info, 0, sizeof(KUiPlayerActivityInfo));
		ZeroMemory(&Info,sizeof(Info));
		g_pCoreShell->GetGameData(GDI_PLAYER_TIME_INFO, (long)&Info, 0);

		if (m_TimeInfo)
		   m_TimeInfo->setString(translate(Info.nTimeInfo).c_str());

		float ver = (60.00*Info.nHour+Info.nMin)/1400;
		if (m_timeProcessSprite)
		{
			if (ver>=0 && ver<=1)
			   m_timeProcessSprite->setScaleX(ver);
			else
			   m_timeProcessSprite->setScaleX(1);
		}
		//UIMessageBox2(Info.nTimeInfo);
		/*if (Info.nHour*60+Info.nMin<=1440)
			n_ProcessFg.Set2IntValue(Info.nHour*60+Info.nMin,1440);   //进度条	  24小时
		else 
			n_ProcessFg.Set2IntValue(1440,1440);*/
		_nCurTime      = Info.nHour*60+Info.nMin; //(单位：分钟)
		_nMoneyExpTime = Info.nYinLiangTime; //经验和银两 0
		_nFuYuanTime   = Info.nExpTime;   //福缘和声望 1
		_nJiFenTime    = Info.nExpPiontTime;    //积分       3
		_nJinBiTime    = Info.nJinBiTime;       //金币       2


		if (_nCurTime-Info.nExpTime>=1)
		{//福缘和声望 1
			m_AwardButton_fs->setTitleColor(Color3B::YELLOW);
			m_AwardButton_fs->setEnabled(true);
			m_AwardButton_fs->setTouchEnabled(true);
		}
		else
		{
			m_AwardButton_fs->setTitleColor(Color3B::GRAY);
			m_AwardButton_fs->setEnabled(false);
			m_AwardButton_fs->setTouchEnabled(false);
		}


		if (_nCurTime-Info.nYinLiangTime>=1)
		{//经验和银两 0
			m_AwardButton_yl->setTitleColor(Color3B::YELLOW);
			m_AwardButton_yl->setEnabled(true);
			m_AwardButton_yl->setTouchEnabled(true);
		}
		else
		{
			m_AwardButton_yl->setTitleColor(Color3B::GRAY);
			m_AwardButton_yl->setEnabled(false);
			m_AwardButton_yl->setTouchEnabled(false);
		}

		if (_nCurTime-Info.nExpPiontTime>=60)
		{//积分
			m_AwardButton_jf->setTitleColor(Color3B::YELLOW);
			m_AwardButton_jf->setEnabled(true);
			m_AwardButton_jf->setTouchEnabled(true);
		}
		else
		{
			m_AwardButton_jf->setTitleColor(Color3B::GRAY);
			m_AwardButton_jf->setEnabled(false);
			m_AwardButton_jf->setTouchEnabled(false);
		}

		if (_nCurTime-Info.nJinBiTime>=60)
		{ //金币 
			m_AwardButton_jb->setTitleColor(Color3B::YELLOW);
			m_AwardButton_jb->setEnabled(true);
			m_AwardButton_jb->setTouchEnabled(true);
		}
		else
		{
			m_AwardButton_jb->setTitleColor(Color3B::GRAY);
			m_AwardButton_jb->setEnabled(false);
			m_AwardButton_jb->setTouchEnabled(false);
		}
	  }
	      break;
	  default:
		  setBtnTouchEnble(COUNT_PAGE_SHOUYI,false);
		  break;
	  }
		
  }
}

void KuiCometoMap::onDraw(const Mat4 &transform, uint32_t flags/*, Texture2D *Texture, const Rect& rect*/)
{
	Director* director = Director::getInstance();
	director->pushMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);
	director->loadMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW, transform);
	//draw
	CHECK_GL_ERROR_DEBUG();

	glLineWidth(2.0f);
	DrawPrimitives::setDrawColor4B(0, 255, 255, 130);
	DrawPrimitives::drawLine(ccp(m_origin.x - m_size.width / 2 + 20, m_origin.y + m_size.height / 2 - 115), ccp(m_origin.x + m_size.width / 2 - 20, m_origin.y + m_size.height / 2 - 115));
	DrawPrimitives::drawLine(ccp(m_origin.x - m_size.width / 2 + 20, m_origin.y - 25), ccp(m_origin.x + m_size.width / 2 - 20, m_origin.y - 25));
	//end draw
	director->popMatrix(MATRIX_STACK_TYPE::MATRIX_STACK_MODELVIEW);
}

void KuiCometoMap::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if (!isOpen || !g_pCoreShell) return;

	switch(_curPage)
	{
	case COUNT_PAGE_ZHANBAO:
		{//0,255,255  m_origin
		  /* glLineWidth(2);
		   ccDrawColor4B(0,255,255,130);
		   ccDrawLine(ccp(m_origin.x-m_size.width/2+20,m_origin.y+m_size.height/2-115),ccp(m_origin.x+m_size.width/2-20,m_origin.y+m_size.height/2-115));
		   ccDrawLine(ccp(m_origin.x-m_size.width/2+20,m_origin.y-25),ccp(m_origin.x+m_size.width/2-20,m_origin.y-25));*/
		  _customCommand.init(1);//_globalZOrder
		  _customCommand.func = CC_CALLBACK_0(KuiCometoMap::onDraw, this, transform, flags/*, bgCur, nTempRc*/);
		 //_customCommand.isMany = true;
		  renderer->addCommand(&_customCommand);
		}
		break;
	default:
		break;
	}
}

/****************************************************************************
*功能：检测临时文件是否存在，不存在则创建
*****************************************************************************/
int KuiCometoMap::AttachTempFile()
{
	FILE *fp;
	char szPath[128]={0}, szFile[128]={0};
	t_sprintf(szPath, "%s%s", m_SDcardDirPath.c_str(), INDEX_AND_RANK_DATA_INI);
	//g_GetFullPath(szPath, szFile);
	if(!(fp = fopen(szPath, "r")))
	{
		fp = fopen(szPath, "w");
		fclose(fp);
		if(!(fp = fopen(szPath, "r")))
		{
			fp=NULL;
			return 0;
		}
		else
			fclose(fp);
	}
	else
	{
		fclose(fp);
	}
	fp=NULL;
	return 1;
}


/****************************************************************************
*功能：清空临时文件
*****************************************************************************/
void KuiCometoMap::RemoveTempFile()
{
	if (!AttachTempFile()) return;

	char szPath[256]={0}, szFile[128]={0};
	t_sprintf(szPath, "%s%s", m_SDcardDirPath.c_str(), INDEX_AND_RANK_DATA_INI);
#ifndef WIN32
	remove(szPath);
#else
	//g_GetFullPath(szPath, szFile);
	SetFileAttributes(szPath, FILE_ATTRIBUTE_NORMAL);
	DeleteFile(szPath);
#endif
}

/****************************************************************************
*功能：把字串左右扩展到指定长度，中间用Tab分开
*****************************************************************************/
int KuiCometoMap::TDrawOutString(char *szBuf, int nBufLen, int nLineLen, int nFontsize)
{
	int nTabPos, nOldLineLen;

	nTabPos = TFindSpecialCtrlInEncodedText(szBuf, nBufLen, 0, KTC_TAB); //'\t'制表符
	if(nTabPos > 0)//如果找到制表符 '\t'
	{
		TGetEncodedTextLineCount(szBuf, nBufLen, 0, nOldLineLen, nFontsize);
		if(nOldLineLen < nLineLen)
		{
			memmove(szBuf + nTabPos + nLineLen - nOldLineLen + 1, szBuf + nTabPos + 1, nBufLen - nTabPos - 1);
			memset(szBuf + nTabPos, 0x20, nLineLen - nOldLineLen + 1);
			return nBufLen + nLineLen - nOldLineLen;
		}
	}
	return nBufLen;
}
