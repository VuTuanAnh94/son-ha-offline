#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiTongInfo.h"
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
//#include "../gameui/StrokeLabel.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;



#define     TONG_DATA_TEMP_FILE             "帮会临时文件.ini"
#define     TONG_DATA_TEMP2_FILE             "\\UserData\\帮会临时文件.ini"

KuiTongInfo::KuiTongInfo()
{
	isOpen = false;
	__isCanMove=true;
	m_bScrolling=false;
	m_pMainLayer    = NULL;
	__nSelIndex       = -1;

	btnPageBox_1 = NULL;//分页按钮
	btnPageBox_2 = NULL;
	btnPageBox_3 = NULL;
	btnPageBox_4 = NULL;
	btnPageBox_5 = NULL;
	btnPageBox_6 = NULL;
	btnPageBox_7 = NULL;

	 _PageLayer_1 = NULL;//分页面板
     _PageLayer_2 = NULL;
	 _PageLayer_3 = NULL;
     _PageLayer_4 = NULL;
	 _PageLayer_5 = NULL;
	 _PageLayer_6 = NULL;
	 _PageLayer_7 = NULL;

	 pege_state = TONG_PAGE_BASE;
}

KuiTongInfo::~KuiTongInfo()
{
	isOpen = false;
}


KuiTongInfo * KuiTongInfo::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiTongInfo * popLayer = KuiTongInfo::create();
	popLayer->addDialogData();

	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


bool KuiTongInfo::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\招募页\\帮会主窗口.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Task= spriteBox;
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2,origin.y+visibleSize.height/2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();


	this->setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne); 
	return true;
}

void KuiTongInfo::addDialogData()
{
	if  (!g_pCoreShell) return;

	/*pMoneyLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//统帅
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	pMoneyLabel->setPosition(ccp(70,35));
	ParentNode_Task->addChild(pMoneyLabel,1);
*/


	m_pMainLayer = Layer::create();
	ParentNode_Task->addChild(m_pMainLayer);

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	ZeroMemory(nSprName,sizeof(nSprName));

	//帮会信息层
	_PageLayer_1 = Layer::create();
	_PageLayer_1->setPosition(ccp(m_size.width / 2, m_size.height / 2 - 15));
	ParentNode_Task->addChild(_PageLayer_1);
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\帮会信息页\\帮会分页-帮会信息.spr");
	g_StrLower(nSprName); 
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	ImageView *titleImg = ImageView::create();
	titleImg->loadTextureByData(bgCur);
	titleImg->setPosition(ccp(0,0));
	_PageLayer_1->addChild(titleImg);
}


void KuiTongInfo::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\帮会按钮-关闭.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_Leave_normal = CCSprite::createWithTexture(bgCur);
	sprite_Leave_normal->setAnchorPoint(ccp(0,0));
	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_Leave_select = CCSprite::createWithTexture(bgCur);
	sprite_Leave_select->setAnchorPoint(ccp(0,0));

	CCMenuItemSprite * LeaveConfirm = CCMenuItemSprite::create(sprite_Leave_normal, sprite_Leave_select, this, menu_selector(KuiTongInfo::btnCallBackFunc));
	LeaveConfirm->setPosition(ccp(m_size.width/2-9,13));
	LeaveConfirm->setTag(1);

	CCMenu * menu = CCMenu::create(LeaveConfirm,NULL);
	menu->setAnchorPoint(ccp(0,0));
	menu->setPosition(ccp(0,0));           
	ParentNode_Task->addChild(menu);  



	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\招募页\\帮会信息按钮.spr");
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
	float nOffsetX = 35;
	float nOffsetY = 35;

	btnPageBox_1 = Button::create();
	btnPageBox_1->setTouchEnabled(true);
	btnPageBox_1->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_1->setTitleFontSize(nTempFontSize);
	//btnPageBox_1->setTitleText(UTEXT("帮会信息", 1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_1->setPosition(ccp(22+ nOffsetX, m_size.height - nOffsetY));
	btnPageBox_1->setTag(TONG_PAGE_BASE);
	btnPageBox_1->setTagbyKey("1");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_1->addTouchEventListener(this, toucheventselector(KuiTongInfo::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_1);
	//ParentNode_ItemEx->addChild(btnPageBox_1);


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\招募页\\人员招募按钮.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
   check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	check_btn_active = bgCur;


	btnPageBox_2 = Button::create();
	btnPageBox_2->setTouchEnabled(true);
	btnPageBox_2->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_2->setTitleFontSize(nTempFontSize);
	//btnPageBox_2->setTitleText(UTEXT("人员招募", 1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_2->setPosition(ccp(98 + nOffsetX, m_size.height - nOffsetY));
	btnPageBox_2->setTag(TONG_PAGE_ZHAOMU_0);
	btnPageBox_2->setTagbyKey("2");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_2->addTouchEventListener(this, toucheventselector(KuiTongInfo::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_2);



	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\招募页\\功能分配按钮.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	check_btn_active = bgCur;

	btnPageBox_3 = Button::create();
	btnPageBox_3->setTouchEnabled(true);
	btnPageBox_3->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_3->setTitleFontSize(nTempFontSize);
	//btnPageBox_3->setTitleText(UTEXT("功能分配", 1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_3->setPosition(ccp(174 + nOffsetX, m_size.height - nOffsetY));
	btnPageBox_3->setTag(TONG_PAGE_FUN_0);
	btnPageBox_3->setTagbyKey("3");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_3->addTouchEventListener(this, toucheventselector(KuiTongInfo::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_3);


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\招募页\\帮会作坊按钮.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	check_btn_active = bgCur;


	btnPageBox_4 = Button::create();
	btnPageBox_4->setTouchEnabled(true);
	btnPageBox_4->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_4->setTitleFontSize(nTempFontSize);
	//btnPageBox_4->setTitleText(UTEXT("帮会作坊", 1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_4->setPosition(ccp(249 + nOffsetX, m_size.height - nOffsetY));
	btnPageBox_4->setTag(TONG_PAGE_WORK);
	btnPageBox_4->setTagbyKey("4");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_4->addTouchEventListener(this, toucheventselector(KuiTongInfo::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_4);


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮会界面\\招募页\\功能使用按钮.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	check_btn_active = bgCur;


	btnPageBox_5 = Button::create();
	btnPageBox_5->setTouchEnabled(true);
	btnPageBox_5->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_5->setTitleFontSize(nTempFontSize);
	//btnPageBox_5->setTitleText(UTEXT("功能使用", 1).c_str());
	//btnPageBox_1->setAnchorPoint(ccp(0,0));
	btnPageBox_5->setPosition(ccp(325 + nOffsetX, m_size.height - nOffsetY));
	btnPageBox_5->setTag(TONG_PAGE_FUN_1);
	btnPageBox_5->setTagbyKey("5");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_5->addTouchEventListener(this, toucheventselector(KuiTongInfo::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_5);




	KUiPlayerTeam mTeam;
	ZeroMemory(&mTeam,sizeof(mTeam));
	if (g_pCoreShell->TeamOperation(TEAM_OI_GD_INFO, (unsigned long)&mTeam, 0)) 
	{
	}
	else
	{
	}
}


void KuiTongInfo::touchPageBtnEvent(CCObject *pSender, TouchEventType type)
{
	if (!g_pCoreShell || !g_GameWorld) return;

	//switch (type)
	//{
	//case TOUCH_EVENT_BEGAN://Touch Down
	//{
	//	if (pSender)
	//	{
	//		Button* nTbtn = (Button*)pSender;
	//		nTbtn->setTitleColor(Color3B::YELLOW);
	//		switch (nTbtn->getTag())
	//		{
	//		case COUNT_PAGE_SHOUYI:
	//		{//在线收益
	//			_curPage = COUNT_PAGE_SHOUYI;
	//			_PageLayer_1->setVisible(true);
	//			_PageLayer_2->setVisible(false);
	//			_PageLayer_3->setVisible(false);
	//			_PageLayer_4->setVisible(false);
	//			_PageLayer_5->setVisible(false);
	//			setBtnTouchEnble(1, true);
	//			//RemoveTempFile();
	//			m_IndexListView->setVisible(false);
	//			if (m_RankListView)
	//				m_RankListView->setVisible(false);
	//			setBtnTouchEnabled(m_IndexListView, false);
	//			setBtnTouchEnabled(m_RankListView, false);
	//			if (m_IndexListView_HuoDong)
	//				m_IndexListView_HuoDong->setVisible(false);
	//			setBtnTouchEnabled(m_IndexListView_HuoDong, false);
	//		}
	//		break;
	//		case AUTOBTN_PAGE_ART:
	//		{//推荐传送
	//			_curPage = COUNT_PAGE_MOVEMAP;
	//			_PageLayer_1->setVisible(false);
	//			_PageLayer_2->setVisible(true);
	//			_PageLayer_3->setVisible(false);
	//			_PageLayer_4->setVisible(false);
	//			_PageLayer_5->setVisible(false);
	//			setBtnTouchEnble(1, false);
	//			//RemoveTempFile();
	//			m_IndexListView->setVisible(false);
	//			if (m_RankListView)
	//				m_RankListView->setVisible(false);
	//			setBtnTouchEnabled(m_IndexListView, false);
	//			setBtnTouchEnabled(m_RankListView, false);
	//			if (m_IndexListView_HuoDong)
	//				m_IndexListView_HuoDong->setVisible(false);
	//			setBtnTouchEnabled(m_IndexListView_HuoDong, false);
	//		}
	//		break;
	//		case AUTOBTN_PAGE_ITEM_1:
	//		{//活动告示
	//			_curPage = COUNT_PAGE_TITLE;
	//			_PageLayer_1->setVisible(false);
	//			_PageLayer_2->setVisible(false);
	//			_PageLayer_3->setVisible(true);
	//			_PageLayer_4->setVisible(false);
	//			_PageLayer_5->setVisible(false);
	//			setBtnTouchEnble(1, false);

	//			if (m_IndexListView_HuoDong)
	//				m_IndexListView_HuoDong->setVisible(true);
	//			if (m_IndexListView)
	//				m_IndexListView->setVisible(false);
	//			if (m_RankListView)
	//				m_RankListView->setVisible(false);

	//			setBtnTouchEnabled(m_IndexListView_HuoDong, true);
	//			setBtnTouchEnabled(m_IndexListView, false);
	//			setBtnTouchEnabled(m_RankListView, false);
	//		}
	//		break;
	//		case AUTOBTN_PAGE_ITEM_2:
	//		{//江河排名
	//			_curPage = COUNT_PAGE_PAIMING;
	//			_PageLayer_1->setVisible(false);
	//			_PageLayer_2->setVisible(false);
	//			_PageLayer_3->setVisible(false);
	//			_PageLayer_4->setVisible(true);
	//			_PageLayer_5->setVisible(false);
	//			setBtnTouchEnble(1, false);
	//			m_IndexListView->setVisible(true);
	//			if (m_RankListView)
	//				m_RankListView->setVisible(true);

	//			setBtnTouchEnabled(m_IndexListView, true);
	//			setBtnTouchEnabled(m_RankListView, true);

	//			if (m_IndexListView_HuoDong)
	//				m_IndexListView_HuoDong->setVisible(false);
	//			setBtnTouchEnabled(m_IndexListView_HuoDong, false);
	//		}
	//		break;
	//		case AUTOBTN_PAGE_OTHER:
	//		{//活动战报
	//			_curPage = COUNT_PAGE_ZHANBAO;
	//			_PageLayer_1->setVisible(false);
	//			_PageLayer_2->setVisible(false);
	//			_PageLayer_3->setVisible(false);
	//			_PageLayer_4->setVisible(false);
	//			_PageLayer_5->setVisible(true);

	//			setBtnTouchEnble(1, false);
	//			//RemoveTempFile();
	//			m_IndexListView->setVisible(false);
	//			if (m_RankListView)
	//				m_RankListView->setVisible(false);
	//			setBtnTouchEnabled(m_IndexListView, false);
	//			setBtnTouchEnabled(m_RankListView, false);

	//			if (m_IndexListView_HuoDong)
	//				m_IndexListView_HuoDong->setVisible(false);
	//			setBtnTouchEnabled(m_IndexListView_HuoDong, false);
	//		}
	//		break;
	//		default:
	//			break;
	//		}
	//	}
	//}
	////m_pDisplayValueLabel->setText(CCString::createWithFormat("Touch Down")->getCString());
	//break;
	//case TOUCH_EVENT_MOVED://Touch Move
	//	break;

	//case TOUCH_EVENT_ENDED://Touch Up
	//{
	//	if (pSender)
	//	{
	//		Button* nTbtn = (Button*)pSender;
	//		nTbtn->setTitleColor(Color3B::WHITE);
	//		if (nTbtn->getTag() == AUTOBTN_PAGE_BASE)
	//		{
	//			//buttonCallBackFunc(NULL);
	//			//ccMessageBox_new(nTbtn->GetTagbyKey().c_str(),"按下按钮");
	//		}
	//	}
	//}
	//break;
	//case TOUCH_EVENT_CANCELED:
	//	break;
	//default:
	//	break;
	//}
}

void KuiTongInfo::btnCallBackFunc(CCObject * pSender)
{
	if (!g_pCoreShell|| !g_GameWorld) return;

	CCNode * node = NULL;
	if (pSender)
	{
		node= dynamic_cast<CCNode *>(pSender);
		switch(node->getTag())
		{
		case 1:
			 buttonCallBackFunc(NULL);
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		default:
			break;
		}
	}
}

void KuiTongInfo::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);

	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}


void KuiTongInfo::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


CCRect KuiTongInfo::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); 
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; 
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; 
	
	return rc;
}

void KuiTongInfo::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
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


void KuiTongInfo::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	CCPoint point   = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);  
	ParentNode_Task->setPosition(ccpAdd(ParentNode_Task->getPosition(),diff));
	m_origin      = ParentNode_Task->getPosition();
	m_lastPoint = point;
}

bool KuiTongInfo::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, winSize.width/*ParentNode_Task->getContentSize().width*/,winSize.height/* ParentNode_Task->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); 
	m_lastPoint = point;
	return true;
}


void KuiTongInfo::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuiTongInfo::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}