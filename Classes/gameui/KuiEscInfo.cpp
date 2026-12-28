#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiEscInfo.h"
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
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
KuiEscInfo::KuiEscInfo()
{
	isOpen = false;
	__isCanMove=true;
	m_bScrolling=false;
	__nSelIndex       = -1;
	menu              = NULL;
	ParentNode_Task   = NULL;
	spriteBox         = NULL;
}

KuiEscInfo::~KuiEscInfo()
{
	isOpen = false;
}

//创建确定弹出框
KuiEscInfo * KuiEscInfo::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiEscInfo * popLayer = KuiEscInfo::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiEscInfo::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(112, 128, 144, 0);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	ParentNode_Task = colorLayer;
	this->addChild(colorLayer);


	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\系统\\系统2.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	spriteBox = CCSprite::createWithTexture(bgCur);
	colorLayer->setContentSize(spriteBox->getContentSize());//设置和窗口的大小
	colorLayer->setPosition(ccp(winSize.width/2-spriteBox->getContentSize().width/2,winSize.height/2-spriteBox->getContentSize().height/2));
	//获得背景图片的大小
	m_size   = colorLayer->getContentSize();
	m_origin_bak=m_origin = colorLayer->getPosition();

	spriteBox->setPosition(ccp(m_size.width/2,m_size.height/2));
	ParentNode_Task->addChild(spriteBox);

	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiEscInfo::addDialogData()
{
	if  (!g_pCoreShell) return;

	//m_pMainLayer = Layer::create();
	//ParentNode_Task->addChild(m_pMainLayer);
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiEscInfo::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\系统\\系统－退出.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_ExitGame_normal = CCSprite::createWithTexture(bgCur);
	sprite_ExitGame_normal->setAnchorPoint(ccp(0,0));
	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_ExitGame_select = CCSprite::createWithTexture(bgCur);
	sprite_ExitGame_select->setAnchorPoint(ccp(0,0));

	CCMenuItemSprite * ExitGameConfirm = CCMenuItemSprite::create(sprite_ExitGame_normal, sprite_ExitGame_select, this, menu_selector(KuiEscInfo::btnCallBackFunc));
	ExitGameConfirm->setPosition(ccp(m_size.width/2,m_size.height-15));
	ExitGameConfirm->setTag(1);
	//
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\系统\\系统－帮助.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_GameHelp_normal = CCSprite::createWithTexture(bgCur);
	sprite_GameHelp_normal->setAnchorPoint(ccp(0,0));
	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_GameHelp_select = CCSprite::createWithTexture(bgCur);
	sprite_GameHelp_select->setAnchorPoint(ccp(0,0));

	CCMenuItemSprite * GameHelpConfirm = CCMenuItemSprite::create(sprite_GameHelp_normal, sprite_GameHelp_select, this, menu_selector(KuiEscInfo::btnCallBackFunc));
	GameHelpConfirm->setPosition(ccp(m_size.width/2,m_size.height-55));
	GameHelpConfirm->setTag(2);

	//
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\系统\\系统－选项.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_Options_normal = CCSprite::createWithTexture(bgCur);
	sprite_Options_normal->setAnchorPoint(ccp(0,0));
	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_Options_select = CCSprite::createWithTexture(bgCur);
	sprite_Options_select->setAnchorPoint(ccp(0,0));

	CCMenuItemSprite * OptionsConfirm = CCMenuItemSprite::create(sprite_Options_normal, sprite_Options_select, this, menu_selector(KuiEscInfo::btnCallBackFunc));
	OptionsConfirm->setPosition(ccp(m_size.width/2,m_size.height-92));
	OptionsConfirm->setTag(3);

	//\spr\Ui3\系统\系统－离线托管.spr
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\系统\\系统－离线托管.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_offline_normal = CCSprite::createWithTexture(bgCur);
	sprite_offline_normal->setAnchorPoint(ccp(0,0));
	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_offline_select = CCSprite::createWithTexture(bgCur);
	sprite_offline_select->setAnchorPoint(ccp(0,0));

	CCMenuItemSprite * OfflineConfirm = CCMenuItemSprite::create(sprite_offline_normal, sprite_offline_select, this, menu_selector(KuiEscInfo::btnCallBackFunc));
	OfflineConfirm->setPosition(ccp(m_size.width/2,m_size.height-130));
	OfflineConfirm->setTag(4);


	//返回游戏
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\系统\\系统－返回.spr");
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

	CCMenuItemSprite * LeaveConfirm = CCMenuItemSprite::create(sprite_Leave_normal, sprite_Leave_select, this, menu_selector(KuiEscInfo::btnCallBackFunc));
	LeaveConfirm->setPosition(ccp(m_size.width/2,m_size.height-165));
	LeaveConfirm->setTag(5);
	//加入菜单
	menu = CCMenu::create(ExitGameConfirm,GameHelpConfirm,OptionsConfirm,OfflineConfirm,LeaveConfirm,NULL);
	menu->setAnchorPoint(ccp(0,0));
	menu->setPosition(ccp(0,0));             //菜单位置设置为弹出框左下
	ParentNode_Task->addChild(menu);         //加到父层里
}


//点击按钮回调函数
void KuiEscInfo::oktouchEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			buttonCallBackFunc(NULL);
		}
		break;
	case TOUCH_EVENT_MOVED://Touch Move
		break;
	case TOUCH_EVENT_ENDED://Touch Up
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				//nTbtn->setTitleColor(Color3B::WHITE);
				//if  (nTbtn->getTag()==1)
				//{

				//}
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}

void KuiEscInfo::btnCallBackFunc(CCObject * pSender)
{
	if (!g_pCoreShell|| !g_GameWorld) return;

	CCNode * node = NULL;
	if (pSender)
	{
		node= dynamic_cast<CCNode *>(pSender);
		switch(node->getTag())
		{
		case 1:
			{
	//			buttonCallBackFunc(NULL);

			   //if (g_GameWorld)
				//  g_GameWorld->_quitGame();
			   nisgetinfo = false;
			   buttonCallBackFunc(NULL);
			}
			break;
		case 2:
			break;
		case 3:
			{//系统选项
			CCLayer *LayerNode = KuiOptions::create("", this, callfuncN_selector(KuiEscInfo::closeOptionCallback));
			this->addChild(LayerNode, ORDER_UI_DIALOD);
			menu->setVisible(false);
			spriteBox->setVisible(false);
			setTouchEnabled(false);
			}
			break;
		case 4://离线
			{
			  if(g_pCoreShell)
			     g_pCoreShell->OperationRequest(GOI_LIXIAN, 0, 0);  //发送离线请求
			   buttonCallBackFunc(NULL);
		    }
			break;
		case 5://返回游戏
			 buttonCallBackFunc(NULL);
			break;
		default:
			break;
		}
	}
}

void KuiEscInfo::closeOptionCallback(CCNode *pNode)
{
	setTouchEnabled(true);
	spriteBox->setVisible(true);
	menu->setVisible(true);
}
//执行上层对象的回调函数，关闭弹出框
void KuiEscInfo::buttonCallBackFunc(CCObject * pSender)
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
void KuiEscInfo::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}

CCRect KuiEscInfo::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void KuiEscInfo::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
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
void KuiEscInfo::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	CCPoint point   = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_Task->setPosition(ccpAdd(ParentNode_Task->getPosition(),diff));
	m_origin      = ParentNode_Task->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool KuiEscInfo::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, winSize.width/*ParentNode_Task->getContentSize().width*/,winSize.height/* ParentNode_Task->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	return true;
}

//--------------------------------------------------------------------------
//	功能：更新队伍信息
//--------------------------------------------------------------------------
void KuiEscInfo::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuiEscInfo::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}