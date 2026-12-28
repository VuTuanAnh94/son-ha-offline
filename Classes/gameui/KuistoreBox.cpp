#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuistoreBox.h"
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
#include "../gamecore/KItem.h"
#include "../gamecore/KPlayer.h"
#include "../gameui/KuiItemdesc.h"
#include "../gameui/KuigetMoney.h"
#include "KuiItemKuo.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuistoreBox::KuistoreBox()
{
	isOpen = false;
	m_bScrolling=false;
//	memset(m_ItemData,0,sizeof(KUiItemdObject) * 60);
	pMoneyLabel       = NULL;
	//pXuLabel          = NULL;
	colorLayer        = NULL;
	//red               = NULL;
	m_ItemData.clear();
	m_nMoney = 0;
	//m_nXu = 0;
	m_nNumObjects = 0;

	m_descPadIsOpen = false;
	m_getmoneyPadIsOpen =false;

	btnBackPic = NULL;
	nstrCurSelItemKey ="";
	m_MovePosX  = 0;

	_m_itemExPadIsOpen =false;
	sItemExLayer=NULL;
}

KuistoreBox::~KuistoreBox()
{
	isOpen = false;
	pMoneyLabel  = NULL;
	colorLayer        = NULL;
	m_ItemData.clear();
	//if (red)
	//	red->release();
	m_descPadIsOpen = false;
	m_getmoneyPadIsOpen =false;
}

//创建确定弹出框
KuistoreBox * KuistoreBox::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuistoreBox * popLayer = KuistoreBox::create();
	//popLayer->setTitle(title);
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuistoreBox::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\储物箱\\储物箱更新.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Item = spriteBox;
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2-bgCur->getContentSize().width/2-40,origin.y+visibleSize.height/2+45));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();      //背景的相对整个屏幕的位置
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuistoreBox::addDialogData()
{
	if  (!g_pCoreShell) return;

    pMoneyLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	//pMoneyLabel->setPosition(ccp(60,128));
	pMoneyLabel->setPosition(ccp(60,88));
	ParentNode_Item->addChild(pMoneyLabel,1);

	btnBackPic = CCSprite::create("ui/btn_3.png");
	btnBackPic->setAnchorPoint(ccp(0,0));
	btnBackPic->setPosition(ccp(m_size.width,m_size.height/2-btnBackPic->getContentSize().height/2));
	ParentNode_Item->addChild(btnBackPic);

	m_ItemSize = Size(50, 50);

	ItemlistView = ListView::create();
	ItemlistView->setTouchEnabled(true);
	ItemlistView->setBounceEnabled(true);
	ItemlistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	ItemlistView->setSize(Size(m_size.width - 40, m_size.height - 135));
	ItemlistView->setPosition(Size(27, 62));

	ItemlistView->setPropagateTouchEvents(true);//设置拖动不执行回调
	ItemlistView->addEventListenerListView(this, listvieweventselector(KuistoreBox::selectedItemEvent));
	ParentNode_Item->addChild(ItemlistView);

	ccColor4B _ccColor = ccc4(0, 93, 57, 120);
	int nTempColor = 0;

	for (int i = 0; i < CELL_ITEM_COUNT_E; i++)
	{
		Layout *custom_item = Layout::create();
		custom_item->setSize(Size(m_size.width - 40, 55));
		custom_item->setAnchorPoint(ccp(0, 0));

		KuiEffect *ncolorLayer_1 = KuiEffect::create(Vec2(0, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBox::layerCallBakc));
		ncolorLayer_1->setDialogTagKey("color_1");
		ncolorLayer_1->setVisible_e(false);

		KuiEffect *ncolorLayer_2 = KuiEffect::create(Vec2(56, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBox::layerCallBakc));
		ncolorLayer_2->setDialogTagKey("color_2");
		ncolorLayer_2->setVisible_e(false);

		KuiEffect *ncolorLayer_3 = KuiEffect::create(Vec2(112, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuistoreBox::layerCallBakc));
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
void KuistoreBox::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\储物箱\\储藏箱－取钱.spr");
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
	CCSprite * sprite_ok_btn_confirm_normal =  CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_ok_btn_confirm_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuistoreBox::getmoneyCallBackFunc));
	okConfirm->setPosition(ccp(-50,3));
	//关闭
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\储物箱\\储藏箱－关闭.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuistoreBox::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(50,3));
	//CCPoint bgSpritePoint = ParentNode_Item->getPosition();
	//打开扩展
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\储物箱\\扩展储物箱.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_openbox_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_openbox_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * openboxConfirm = CCMenuItemSprite::create(sprite_openbox_normal, sprite_openbox_select, this, menu_selector(KuistoreBox::openboxCallBackFunc));
	openboxConfirm->setPosition(ccp(65,30));
	
	//取
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\取_3.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_qu_normal =  CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_qu_select=  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * quConfirm = CCMenuItemSprite::create(sprite_qu_normal, sprite_qu_select, this, menu_selector(KuistoreBox::chuCallBackFunc));
	quConfirm->setPosition(ccp(m_size.width/2+20,m_size.height/2-5));

	//弃
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\弃_3.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_qi_normal =  CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_qi_select=  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * qiConfirm = CCMenuItemSprite::create(sprite_qi_normal, sprite_qi_select, this, menu_selector(KuistoreBox::diuCallBackFunc));
	qiConfirm->setPosition(ccp(m_size.width/2+20,m_size.height/2-sprite_qi_select->getContentSize().height-10));

	//整理
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\整.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zheng_normal =  CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zheng_select=  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * zenConfirm = CCMenuItemSprite::create(sprite_zheng_normal, sprite_zheng_select, this, menu_selector(KuistoreBox::zenliCallBackFunc));
	zenConfirm->setPosition(ccp(m_size.width/2+20,m_size.height/2-sprite_zheng_select->getContentSize().height*2-10*2));


	CCMenu * menu = CCMenu::create(okConfirm,quConfirm,qiConfirm,zenConfirm,closeConfirm,openboxConfirm,NULL);
	//menu->setPosition(ccp(bgSpritePoint.x-m_size.width/2,bgSpritePoint.y-m_size.height/2));//菜单位置设置为弹出框左下
	menu->setPosition(ccp(m_size.width/2,45));//菜单位置设置为弹出框左下
	ParentNode_Item->addChild(menu);         //加到父层里
}

void KuistoreBox::zenliCallBackFunc(CCObject * pSender)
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

void KuistoreBox::diuCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}

	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;


	if  (nstrCurSelItemKey.empty() || m_ItemData.count(nstrCurSelItemKey)<=0)
	{
		ccMessageBox_new("请选择一个物品!","提示:");
		return;
	}

	if  (Item[m_ItemData[nstrCurSelItemKey].uId].GetTime()->bYear>0 || Item[m_ItemData[nstrCurSelItemKey].uId].GetIsBang())
	{
		nstrCurSelItemKey="";
		ccMessageBox_new("限时/邦定物品禁止丢弃","提示:");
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

	bool isYes = false;
	//if (g_pCoreShell && g_pCoreShell->GetAutoplayid())
	//	isYes = true;
	Player[CLIENT_PLAYER_INDEX].AutoAwayItem(Item[m_ItemData[nstrCurSelItemKey].uId].GetID(),isYes);
	nstrCurSelItemKey="";
	//char msg[64];
	//t_sprintf(msg,"丢弃:%d",m_CurSelItemIndex);
	//ccMessageBox_new(msg,"提示");
}

//储物箱
void KuistoreBox::chuCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}

	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	if  (nstrCurSelItemKey.empty() || m_ItemData.count(nstrCurSelItemKey)<=0)
	{
		ccMessageBox_new("请选择一个物品!","提示:");
		return;
	}

	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{
			ccMessageBox_new("该物品不能取出","提示:");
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
	Obj.Obj.uGenre = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer = UOC_STORE_BOX;
	nstrCurSelItemKey = "";
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_equipment);
}


void KuistoreBox::getmoneyCallBackFunc(CCObject * pSender)
{//ok 回调
	if (m_getmoneyPadIsOpen)
		this->removeChildByTag(1002,true);

	CCLayer * sgetmonyLayer = KuigetMoney::create(0,m_nMoney,0,this,callfuncN_selector(KuistoreBox::closegetmonyPadCallback));
	m_getmoneyPadIsOpen = true;
	this->addChild(sgetmonyLayer,2,1002);
}
//取钱回调
void KuistoreBox::closegetmonyPadCallback(CCNode *pNode)
{
	//int nMaxMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
	m_getmoneyPadIsOpen = false;
}


void KuistoreBox::openboxCallBackFunc(CCObject * pSender)
{
	if  (_m_itemExPadIsOpen) return;

	if (g_GameWorld)
		g_GameWorld->open2CloseItemPad(false);

	sItemExLayer = KuiItemKuo::create(this,callfuncN_selector(KuistoreBox::closeItemKuoPadCallback));





	_m_itemExPadIsOpen = true;
	ParentNode_Item->addChild(sItemExLayer);
	//buttonCallBackFunc(NULL);
}
void KuistoreBox::closeItemKuoPadCallback(CCNode *pNode)
{
	sItemExLayer=NULL;
	_m_itemExPadIsOpen = false;

	if (g_GameWorld)
		g_GameWorld->open2CloseItemPad(true);
}
//执行上层对象的回调函数，关闭弹出框
void KuistoreBox::buttonCallBackFunc(CCObject * pSender)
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
void KuistoreBox::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuistoreBox::getRect(KuiEffect* pNode)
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

void KuistoreBox::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

	Point curPos = ParentNode_Item->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Item->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void KuistoreBox::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_Item->setPosition(ccpAdd(ParentNode_Item->getPosition(),diff));
	m_origin      = ParentNode_Item->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool KuistoreBox::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/,m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	clearAllColor();
	nstrCurSelItemKey.clear();

	return true;
}

void KuistoreBox::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
}
void KuistoreBox::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
		int nCurMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
		char nPointCount[32];
		if (pMoneyLabel)
		{
			t_sprintf(nPointCount,"%d",nCurMoney);
			pMoneyLabel->setString(nPointCount);
		}
	}
}

//void KuistoreBox::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//	//ccMessageBox_new("无限循环","draw");
//}

void KuistoreBox::UpdateExItem(KUiObjAtRegion* pItem, int bAdd,int exBoxIndex)
{
	if  (sItemExLayer)
	{
		((KuiItemKuo *)sItemExLayer)->UpdateItem(pItem,bAdd,exBoxIndex);
	}
}

void  KuistoreBox::UpdateItem(KUiObjAtRegion* pItem, int bAdd)//物品变化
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
			AddObject(&Obj);
		else
		{//减少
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

//增加物品
void KuistoreBox::AddObject(KUiDraggedObject* pObject)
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
void KuistoreBox::selectedItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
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
		CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuistoreBox::closeItemPadCallback), 0, BTN_ITME_BAOFU);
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

void KuistoreBox::UpdateData()
{

	nstrCurSelItemKey = "";

	//开始增加物品
	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_IN_STORE_BOX, 0, 0); //得到随身带物品的数量

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		freeAllPosition(true);

		g_pCoreShell->GetGameData(GDI_ITEM_IN_STORE_BOX, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变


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
							m_ItemData[nItemKey_].nGenkind = UOC_STORE_BOX;  //随身携带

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
		} //end for

		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}

}

void  KuistoreBox::freeAllPosition(bool clear)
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
void KuistoreBox::clearAllColor()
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
bool  KuistoreBox::getFreePosition(ReturnData_E *_data)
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

void  KuistoreBox::layerCallBakc(CCNode *pNode)
{

}