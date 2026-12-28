#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiItemKuo_old.h"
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
#include "../gameui/KuiWarnInfo.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MOVE_TIME 2
KuiItemKuo_old::KuiItemKuo_old()
{

	handNode = NULL;
	_isTouchItem = false;
	isMove = false;

	isOpen = false;
	m_bScrolling=false;
	//memset(Skills,0,sizeof(KUiSkillData) * 50);
	m_ItemData.clear();

	nstrCurSelItemKey ="";
	m_nIstrue = false;
	m_nNumObjects = 0;
	m_descPadIsOpen =false;
	btnBackPic = NULL;
	nCurExPadIndex = GDI_ITEM_IN_EX_BOX1;
}

KuiItemKuo_old::~KuiItemKuo_old()
{
	isOpen = false;
	m_ItemData.clear();
	nstrCurSelItemKey ="";
}

//创建确定弹出框
KuiItemKuo_old * KuiItemKuo_old::create(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiItemKuo_old * popLayer = KuiItemKuo_old::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiItemKuo_old::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\增加储物箱\\储藏箱增加.spr");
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
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2-bgCur->getContentSize().width+65,origin.y+visibleSize.height/2-75));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak = m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiItemKuo_old::addDialogData()
{
	if  (!g_pCoreShell) return;
	//手上的节点
	handNode = CCSprite::create(); //"64x64.png"
	handNode->setContentSize(Size(32, 64));
	handNode->setAnchorPoint(Vec2(0, 0));
	handNode->setPosition(Vec2(0, 0));
	handNode->setVisible(false);
	ParentNode_ItemEx->addChild(handNode, 500);

	m_StartPos.x = 24;
	m_StartPos.y = 60;
	clearAllItem();
	nCurExPadIndex = GDI_ITEM_IN_EX_BOX1;
	UpdateData(GDI_ITEM_IN_EX_BOX1);
	btnBackPic = CCSprite::create("ui/btn_3.png");
	btnBackPic->setAnchorPoint(ccp(0,0));
	btnBackPic->setPosition(ccp(m_size.width,m_size.height/2-btnBackPic->getContentSize().height/2));
	ParentNode_ItemEx->addChild(btnBackPic);

}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiItemKuo_old::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	//\Spr\Ui3\增加储物箱\关闭.spr
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\增加储物箱\\关闭.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	CCSprite * sprite_colse_normal;
	CCSprite * sprite_colse_select;
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_select = CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_select);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(KuiItemKuo_old::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(-5,-23));
	
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\增加储物箱\\一.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_select = CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_select);
	CCMenuItemSprite * kuoConfirm_1 = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(KuiItemKuo_old::buttonCallBackFunc_1));
	//kuoConfirm_1->setScaleX(2);
	kuoConfirm_1->setScale(2);
	kuoConfirm_1->setPosition(ccp(-m_size.width/2+50,m_size.height-92));

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\增加储物箱\\二.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_select = CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_select);
	CCMenuItemSprite * kuoConfirm_2 = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(KuiItemKuo_old::buttonCallBackFunc_2));
	kuoConfirm_2->setScale(2);
	kuoConfirm_2->setPosition(ccp(-m_size.width/2+102,m_size.height-92));

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\增加储物箱\\三.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_normal = CCSprite::createWithTexture(bgCur);

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	sprite_colse_select = CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_select);
	CCMenuItemSprite * kuoConfirm_3 = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(KuiItemKuo_old::buttonCallBackFunc_3));
	kuoConfirm_3->setScale(2);
	kuoConfirm_3->setPosition(ccp(-m_size.width/2+155,m_size.height-92));

	//取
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
	CCMenuItemSprite * quConfirm = CCMenuItemSprite::create(sprite_qu_normal, sprite_qu_select, this, menu_selector(KuiItemKuo_old::quCallBackFunc));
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
	CCMenuItemSprite * qiConfirm = CCMenuItemSprite::create(sprite_qi_normal, sprite_qi_select, this, menu_selector(KuiItemKuo_old::qiCallBackFunc));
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
	CCMenuItemSprite * zenConfirm = CCMenuItemSprite::create(sprite_zheng_normal, sprite_zheng_select, this, menu_selector(KuiItemKuo_old::zenliCallBackFunc));
	zenConfirm->setPosition(ccp(m_size.width/2+20,m_size.height/2-sprite_zheng_select->getContentSize().height*2-10*2));
	
	CCMenu * menu = CCMenu::create(closeConfirm,kuoConfirm_1,kuoConfirm_2,kuoConfirm_3,quConfirm,qiConfirm,zenConfirm,NULL);
	menu->setPosition(ccp(m_size.width/2,45));//菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里
}

void KuiItemKuo_old::zenliCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	if (!g_pCoreShell) return;

	char str[128] = { 0 };

	if (g_pCoreShell->GetAutoplayid())
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Auto_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	if (m_ItemData.count(nstrCurSelItemKey) <= 0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}
	if (m_ItemData[nstrCurSelItemKey].uId <= 0 || m_ItemData[nstrCurSelItemKey].uId >= MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo, sizeof(pInfo));

	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0); //记录打开窗口的秒数
	unsigned int nBakChickTime = nBtnNode->getCustomTag();
	if (nBakChickTime > 0 && pInfo.npTime - nBakChickTime <= 2)//间隔２秒 双击
		return;
	nBtnNode->setCustomTag(pInfo.npTime);

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;

	if (nCurExPadIndex > 0)
	{
		int roomType;
		if (nCurExPadIndex == GDI_ITEM_IN_EX_BOX1)
		{
			roomType = room_exbox1;
		    Obj.eContainer = UOC_EX_BOX1;
      	}
		else if (nCurExPadIndex == GDI_ITEM_IN_EX_BOX2)
		{
			roomType = room_exbox2;
			Obj.eContainer = UOC_EX_BOX2;
		}
		else if (nCurExPadIndex == GDI_ITEM_IN_EX_BOX3)
		{
			roomType = room_exbox3;
			Obj.eContainer = UOC_EX_BOX3;
		}

		nstrCurSelItemKey = "";
		if (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), roomType);
	}

	//UpdateData(nCurExPadIndex);
}

void KuiItemKuo_old::qiCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}

	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	char str[128] = { 0 };

	if (nstrCurSelItemKey.empty() || m_ItemData.count(nstrCurSelItemKey) <= 0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str, 0, true);
		return;
	}

	if (m_ItemData[nstrCurSelItemKey].uId <= 0 || m_ItemData[nstrCurSelItemKey].uId >= MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		ccMessageBox_new(str, 0, true);
		return;
	}

	if (!m_nIstrue)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Bag_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	if (Item[m_ItemData[nstrCurSelItemKey].uId].GetTime()->bYear > 0 || Item[m_ItemData[nstrCurSelItemKey].uId].GetIsBang())
	{
		nstrCurSelItemKey = "";
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Throw_Error"].c_str()).c_str());
		ccMessageBox_new(str, 0, true);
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
}

void KuiItemKuo_old::quCallBackFunc(CCObject * pSender)
{

	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}

	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	char str[128] = { 0 };

	if (nstrCurSelItemKey.empty() || m_ItemData.count(nstrCurSelItemKey) <= 0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str, 0, true);
		return;
	}

	if (m_ItemData[nstrCurSelItemKey].uId <= 0 || m_ItemData[nstrCurSelItemKey].uId >= MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		ccMessageBox_new(str, 0, true);
		return;
	}
	if (!m_nIstrue)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Bag_Error"].c_str()).c_str());
		ccMessageBox_new(str, 0, true);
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

	if (nCurExPadIndex>0)
	{
		if  (nCurExPadIndex==GDI_ITEM_IN_EX_BOX1)
			Obj.eContainer    = UOC_EX_BOX1;
		else if (nCurExPadIndex==GDI_ITEM_IN_EX_BOX2)
			Obj.eContainer    = UOC_EX_BOX2;
		else if (nCurExPadIndex==GDI_ITEM_IN_EX_BOX3)
			Obj.eContainer    = UOC_EX_BOX3;
		nstrCurSelItemKey="";
	    if (g_pCoreShell)
		    g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_equipment); 
	}
}
void KuiItemKuo_old::buttonCallBackFunc_1(CCObject * pSender)
{
	nstrCurSelItemKey.clear();
	nCurExPadIndex = GDI_ITEM_IN_EX_BOX1;
	clearAllItem();

	if (handNode)
	{
		UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
		handNode->setTagbyKey("0");
		handNode->setCustomTag(0);
		handNode->removeAllChildrenWithCleanup(true);
		handNode->setTempTag(0);
		handNode->setVisible(false);
		isMove = false;
		_isTouchItem = false;
	}

	UpdateData(GDI_ITEM_IN_EX_BOX1);
}
void KuiItemKuo_old::buttonCallBackFunc_2(CCObject * pSender)
{
	nstrCurSelItemKey.clear();
	nCurExPadIndex = GDI_ITEM_IN_EX_BOX2;
	clearAllItem();

	if (handNode)
	{
		UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
		handNode->setTagbyKey("0");
		handNode->setCustomTag(0);
		handNode->removeAllChildrenWithCleanup(true);
		handNode->setTempTag(0);
		handNode->setVisible(false);
		isMove = false;
		_isTouchItem = false;
	}

	UpdateData(GDI_ITEM_IN_EX_BOX2);
}

void KuiItemKuo_old::buttonCallBackFunc_3(CCObject * pSender)
{
	nstrCurSelItemKey.clear();
	nCurExPadIndex = GDI_ITEM_IN_EX_BOX3;
	clearAllItem();

	if (handNode)
	{
		UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
		handNode->setTagbyKey("0");
		handNode->setCustomTag(0);
		handNode->removeAllChildrenWithCleanup(true);
		handNode->setTempTag(0);
		handNode->setVisible(false);
		isMove = false;
		_isTouchItem = false;
	}

	UpdateData(GDI_ITEM_IN_EX_BOX3);
}
//执行上层对象的回调函数，关闭弹出框
void KuiItemKuo_old::buttonCallBackFunc(CCObject * pSender)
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
void KuiItemKuo_old::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


CCRect KuiItemKuo_old::getRect(KuiEffect* pNode,bool isdecs)
{
	//m_origin 背景的相对整个屏幕的开始位置
	CCRect  rc;

	if (!pNode)  return rc;

	rc.origin = pNode->getDialogPosition();                //这个因该是图内偏移
	rc.size   = pNode->getDialogSize();                    //这个物品的宽度和高度

	if (isdecs)
	{
		rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //起点最左边
		rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //最上边    //- rc.origin.y
	}
	return rc;
}

void KuiItemKuo_old::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	Point curPos = ParentNode_ItemEx->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_ItemEx->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	//物品移动 不显示说明
	if (isMove && _isTouchItem)
	{
		isMove = false;
		_isTouchItem = false;

		//选中物品不能移动
		if (handNode)
		{
			//执行丢弃
			CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
			CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
			bool  isIn = rect.containsPoint(point); //如果在范围内 就可以拖动
			if (!isIn)//移动到 面版外面了  就把它丢弃了
			{
				if (Item[handNode->getCustomTag()].GetTime()->bYear > 0 || Item[handNode->getCustomTag()].GetIsBang())
				{
					char str[128] = { 0 };
					t_sprintf(str, "%s", translate(strCoreInfo["Item_Throw_Error"].c_str()).c_str());
					ccMessageBox_new(str, 0, true);
				}
				else
				{
					bool isYes = false;
					if (g_pCoreShell && g_pCoreShell->GetAutoplayid())
						isYes = true;
					Player[CLIENT_PLAYER_INDEX].AutoAwayItem(Item[handNode->getCustomTag()].GetID(), isYes);
				}
					
			}
			else
			{//在范围内 就执行整理
				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = handNode->getTempTag();
				Obj.Obj.uId = handNode->getCustomTag();
				Vec2 _Pos = handNode->getPos();
				Obj.Region.h = _Pos.x;
				Obj.Region.v = _Pos.y;
				Obj.Region.Width = Item[handNode->getCustomTag()].GetWidth();
				Obj.Region.Height = Item[handNode->getCustomTag()].GetHeight();

				if (nCurExPadIndex > 0)
				{
					int roomType;
					if (nCurExPadIndex == GDI_ITEM_IN_EX_BOX1)
					{
						roomType = room_exbox1;
						Obj.eContainer = UOC_EX_BOX1;
					}
					else if (nCurExPadIndex == GDI_ITEM_IN_EX_BOX2)
					{
						roomType = room_exbox2;
						Obj.eContainer = UOC_EX_BOX2;
					}
					else if (nCurExPadIndex == GDI_ITEM_IN_EX_BOX3)
					{
						roomType = room_exbox3;
						Obj.eContainer = UOC_EX_BOX3;
					}

					if (g_pCoreShell)
						g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), roomType);
				}
			}

			UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
			handNode->setTagbyKey("0");
			handNode->setCustomTag(0);
			handNode->removeAllChildrenWithCleanup(true);
			handNode->setVisible(false);
			handNode->setTempTag(0);
			handNode->setPos(Vec2(0,0));
		}
		return;
	}

	onTouchItem(pTouch);

	isMove = false;
	_isTouchItem = false;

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


	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void KuiItemKuo_old::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置


	if (abs(diff.x) >= 1 || abs(diff.y) >= 1)
	{//如果差距大于1 被认为拖动
		isMove = true;
	}
	//选中物品不能移动
	if (_isTouchItem && isMove)
	{
		if (handNode)
		{
			CCSprite *icoNode = NULL;
			icoNode = (CCSprite *)handNode->getChildByTag(1);

			if (!icoNode)
			{
				CCSprite *SkillNode = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(handNode->GetTagbyKey());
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


	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool KuiItemKuo_old::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/,m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	
	nstrCurSelItemKey.clear();

	if  (!m_nIstrue)
	{
		nstrCurSelItemKey ="";
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Bag_Error"].c_str()).c_str());
		ccMessageBox_new(str, 0, true);
		return true;
	}


	
	_isTouchItem = checkTouchItem(pTouch);
	//onTouchItem(pTouch);



	return true;
}

void KuiItemKuo_old::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
}

void KuiItemKuo_old::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
		if (g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOX_OPEN, 0))
			m_nIstrue = true;
		else
			m_nIstrue = false;
	}
}

//void KuiItemKuo_old::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//	//ccMessageBox_new("无限循环","draw");
//}

void  KuiItemKuo_old::UpdateItem(KUiObjAtRegion* pItem, int bAdd, int nExBoxIndex)//物品变化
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
			AddObject(&Obj, nExBoxIndex);
		else
		{//减少
			char nKey[64];
			sprintf(nKey, "item_%u_color", Item[Obj.uId].GetID()/*, Obj.DataX, Obj.DataY*/);
			std::string nColorKey = nKey;
			ParentNode_ItemEx->removeChildByTagKey(nColorKey, true);
			sprintf(nKey, "item_%u", Item[Obj.uId].GetID()/*, Obj.DataX, Obj.DataY*/);
			std::string nItemKey = nKey;
			ParentNode_ItemEx->removeChildByTagKey(nItemKey, true);
			m_ItemData.erase(nItemKey);
		}
	}
	else //更新全部的物品
	{
		if (nExBoxIndex == UOC_EX_BOX1)
			UpdateData(GDI_ITEM_IN_EX_BOX1);
		else if (nExBoxIndex == UOC_EX_BOX2)
			UpdateData(GDI_ITEM_IN_EX_BOX2);
		else if (nExBoxIndex == UOC_EX_BOX3)
			UpdateData(GDI_ITEM_IN_EX_BOX3);
	}
}

void KuiItemKuo_old::clearAllItem()
{
	char nKey[64];
	_ItemData::iterator it;
	for (it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
		{
			sprintf(nKey, "item_%u_color", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nColorKey = nKey;
			ParentNode_ItemEx->removeChildByTagKey(nColorKey, true);
			sprintf(nKey, "item_%u", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nItemKey = nKey;
			ParentNode_ItemEx->removeChildByTagKey(nItemKey, true);
			//m_ItemData.erase(nItemKey);
		}
	}

	m_ItemData.clear();
}
//增加物品
void KuiItemKuo_old::AddObject(KUiDraggedObject* pObject, int ExBoxIndex)
{
	if (!pObject) return;

	KUiDraggedObject no;
	no.uGenre = pObject->uGenre;
	no.uId = pObject->uId;
	no.DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
	no.DataY = pObject->DataY;     //包袱中的起点Y位置
	no.DataW = pObject->DataW; //物品的高度(占用了多少个格子)
	no.DataH = pObject->DataH;//物品的宽度(占用了多少个格子)
	if (Item && pObject->uId > 0 && pObject->uId < MAX_ITEM)
	{
		int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObject->uId);

		char nItemSprPath[256];
		ZeroMemory(nItemSprPath, sizeof(nItemSprPath));

		if (!Item[pObject->uId].GetImagePath())
			t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
		else
			t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());

		if (nItemSprPath[0])
		{
			g_StrLower(nItemSprPath);
			int m_nWidth, m_nHeight, nFrams;
			CCTexture2D *bgCur = NULL;
			SPRFRAMSINFO nSprInfo;
			ZeroMemory(&nSprInfo, sizeof(nSprInfo));
			bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
			if (bgCur == NULL)
			{
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
				g_StrLower(nItemSprPath);
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
			}
			char nItemKey[64];
			ZeroMemory(&nItemKey, sizeof(nItemKey));
			sprintf(nItemKey, "item_%u", Item[pObject->uId].GetID()/*, pObject->DataX, pObject->DataY*/);
			std::string nKey = nItemKey;
			CCSprite *nItemSpr = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nKey);
			if (!nItemSpr)
			{
				nItemSpr = CCSprite::createWithTexture(bgCur);
				nItemSpr->setTagbyKey(nKey);
				if (nIsLock)
					ParentNode_ItemEx->addChild(nItemSpr, 0);
				else
					ParentNode_ItemEx->addChild(nItemSpr, 1);

				if (Item[pObject->uId].GetGenre() != item_equip && Item[pObject->uId].IsStack())
				{//不是装备 可叠加物品
					char stack[32];
					t_sprintf(stack, "%d", Item[pObject->uId].GetStackNum());
					LabelTTF *stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
					stuckCountlabel->setColor(Color3B::YELLOW);
					stuckCountlabel->setAnchorPoint(ccp(0, 0));
					stuckCountlabel->setPosition(ccp(0, 0));
					stuckCountlabel->setTagbyKey("stack");
					nItemSpr->addChild(stuckCountlabel, 1);
				}
			}
			//开始填充书库
			m_ItemData[nKey].uGenre = pObject->uGenre;
			m_ItemData[nKey].uId = pObject->uId;
			m_ItemData[nKey].nindex = 0;
			m_ItemData[nKey].DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
			m_ItemData[nKey].DataY = pObject->DataY;     //包袱中的起点Y位置
			m_ItemData[nKey].DataW = pObject->DataW; //物品的高度(占用了多少个格子)
			m_ItemData[nKey].DataH = pObject->DataH;//物品的宽度(占用了多少个格子)
			if (ExBoxIndex == GDI_ITEM_IN_EX_BOX1)
				m_ItemData[nKey].nGenkind = UOC_EX_BOX1;
			if (ExBoxIndex == GDI_ITEM_IN_EX_BOX2)
				m_ItemData[nKey].nGenkind = UOC_EX_BOX2;
			if (ExBoxIndex == GDI_ITEM_IN_EX_BOX3)
				m_ItemData[nKey].nGenkind = UOC_EX_BOX3;

			ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
			strcat(nItemKey, "_color");
			std::string  nColorKey = nItemKey;

			KuiEffect *  ncolorLayer = (KuiEffect *)ParentNode_ItemEx->getChildByTagKey(nColorKey);
			if (!ncolorLayer)
			{
				CCSize _ccSize = CCSizeMake(no.DataW*ITEM_CELL_SIZE - 2, no.DataH*ITEM_CELL_SIZE - 2);
				ccColor4B _ccColor = ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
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
				}

				ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItemKuo_old::layerCallBakc));
				ncolorLayer->setTagbyKey(nColorKey);
				ncolorLayer->setAnchorPoint(ccp(0, 0));

				if (nIsLock)
					ParentNode_ItemEx->addChild(ncolorLayer, 1);
				else
					ParentNode_ItemEx->addChild(ncolorLayer, 0);
			}

			int nCurX = m_StartPos.x + no.DataX*ITEM_CELL_SIZE + no.DataW*ITEM_CELL_SIZE / 2;
			int nCurY = m_StartPos.y + no.DataY*ITEM_CELL_SIZE + no.DataH*ITEM_CELL_SIZE / 2;

			nItemSpr->setPosition(ccp(nCurX, m_size.height - nCurY));
			//颜色层
			nCurX = m_StartPos.x + no.DataX*ITEM_CELL_SIZE + 1;
			nCurY = m_StartPos.y + no.DataY*ITEM_CELL_SIZE + no.DataH*ITEM_CELL_SIZE - 1;
			ncolorLayer->setDialogPosition(ccp(nCurX, m_size.height - nCurY));

			KUiObjAtContRegion	Obj;
			Obj.Obj.uGenre = no.uGenre;
			Obj.Obj.uId = no.uId;
			Obj.Region.h = Obj.Region.v = 0;
			Obj.Region.Width = Obj.Region.Height = 0;
			Obj.nContainer = UOC_ITEM_EX;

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
			if (nIsLock)
				ncolorLayer->setDialogColor(ccc4(0, 0, 140, 125));
		}
	}
}


//同一个触摸点的响应
//void KuiItemKuo_old::selectedItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
//{
//
//	if (!m_nIstrue)
//	{
//		ccMessageBox_new("扩展箱还没有开启", 0, true);
//		return;
//	}
//
//	if (!pSender) return;
//
//	ListView* listViewEx = static_cast<ListView*>(pSender);
//
//	switch (type)
//	{
//	case LISTVIEW_ONSELECTEDITEM_START:
//	{
//		if (!pTouch)  break;
//
//		if (listViewEx)
//		{
//			touchBeginPos = listViewEx->convertToWorldSpace(Vec2(0, 0));
//			int _curSelListIndex = listViewEx->getCurSelectedIndex();
//			clearAllColor();
//		}
//
//		break;
//	}
//	case LISTVIEW_ONSELECTEDITEM_END:
//	{
//		if (!pTouch)  break;
//
//		Vec2 newPos = listViewEx->convertToWorldSpace(Vec2(0, 0));
//		float dis = newPos.distance(touchBeginPos);
//		if (dis > 10) {//移动中
//			touchBeginPos = Vec2(0, 0);
//			nstrCurSelItemKey.clear();
//			break;
//		}
//
//
//		touchBeginPos = Vec2(0, 0);
//
//		int nCellIndex = listViewEx->getCurSelectedIndex();
//		Widget *cell = ItemlistView->getItem(nCellIndex);
//		if (!cell) break;
//		KuiEffect  *itemBgColor = NULL;
//		float nTempOffsetWidth;
//		bool isHit = false;
//		char nItemKey[64];
//		for (int i = 0; i < ITEM_COUNT_E; i++)
//		{
//			itemBgColor = (KuiEffect  *)cell->getChildByTag(i + 1);
//			if (itemBgColor && itemBgColor->isVisible_e())
//			{
//				CCPoint point = cell->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
//				CCRect rect = CCRectMake(54 * i, 0, 54, 54);
//				bool m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
//				if (m_bScrolling)
//				{//点中了背景
//					isHit = true;
//					sprintf(nItemKey, "item_%d", i + 1); //第几个精灵 1 2 3
//					Sprite *_itemSpr = (Sprite*)itemBgColor->findChildByKey(nItemKey);
//					if (_itemSpr)
//						_itemSpr->setColor(Color3B::RED);
//
//					break;
//				}
//			}
//		}
//
//		if (!isHit) return;
//
//		nstrCurSelItemKey = itemBgColor->getTempString_e();
//
//		Point _posCell = cell->getPosition();
//		Point _itemPos = itemBgColor->getDialogPosition();
//
//		CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
//		KUiItemdObject nTempItemData;
//		ZeroMemory(&nTempItemData, sizeof(nTempItemData));
//		m_ItemData[nstrCurSelItemKey].nRect = getRect(itemBgColor);
//
//		m_ItemData[nstrCurSelItemKey].nRect.origin.x = 0;// point.x;
//		m_ItemData[nstrCurSelItemKey].nRect.origin.y = 0;// point.y;
//
//		nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
//		m_ItemData[nstrCurSelItemKey].nindex = -1;
//		CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiItemKuo_old::closeItemPadCallback), 0, BTN_ITME_BAOFU);
//		m_descPadIsOpen = true;
//
//		//if (nBtnLayerNode)
//		//	((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);
//
//		Size _mainSize = ((KuiItemdesc*)sDescLayer)->getLayerSize();
//		((KuiItemdesc*)sDescLayer)->setLayerPos(Vec2(point.x - _mainSize.width, point.y));
//		//左边
//		if (m_origin.x + point.x - _mainSize.width - m_size.width / 2 < origin.x)
//			((KuiItemdesc*)sDescLayer)->setLayerPos(Vec2(point.x + 25, point.y));
//
//		//上边
//		if (m_origin.y + point.y + _mainSize.height - m_size.height / 2 > origin.y + visibleSize.height)
//			((KuiItemdesc*)sDescLayer)->setLayerPosY(origin.y + visibleSize.height - _mainSize.height - 50 + m_size.height / 2 - m_origin.y);
//
//		ParentNode_ItemEx->addChild(sDescLayer, 2, 1001);
//
//		break;
//	}
//	default:
//		break;
//	}
//}

void KuiItemKuo_old::UpdateData(int nExboxIndex)
{

	nstrCurSelItemKey = "";

	//开始增加物品
	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(nExboxIndex, 0, 0); //得到随身带物品的数量

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		g_pCoreShell->GetGameData(nExboxIndex, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变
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
					sprintf(nItemKey, "item_%u", Item[pObjs[i].Obj.uId].GetID()/*, no.DataX, no.DataY*/);
					std::string nKey = nItemKey;
					Sprite *nItemSpr = (Sprite *)ParentNode_ItemEx->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);

						if (nIsLock)
							ParentNode_ItemEx->addChild(nItemSpr, 0);
						else
							ParentNode_ItemEx->addChild(nItemSpr, 1);

						if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0, 0));
							stuckCountlabel->setPosition(ccp(0, 0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel, 1);
						}
					}
					//开始填充书库
					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_ItemData[nKey].uId = pObjs[i].Obj.uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nKey].DataY = pObjs[i].Region.v;     //包袱中的起点Y位置
					m_ItemData[nKey].DataW = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
					m_ItemData[nKey].DataH = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
		
					if (nExboxIndex == GDI_ITEM_IN_EX_BOX1)
						m_ItemData[nKey].nGenkind = UOC_EX_BOX1;
					if (nExboxIndex == GDI_ITEM_IN_EX_BOX2)
						m_ItemData[nKey].nGenkind = UOC_EX_BOX2;
					if (nExboxIndex == GDI_ITEM_IN_EX_BOX3)
						m_ItemData[nKey].nGenkind = UOC_EX_BOX3;

					strcat(nItemKey, "_color");
					std::string nColorKey = nItemKey;

					KuiEffect *  ncolorLayer = (KuiEffect *)ParentNode_ItemEx->getChildByTagKey(nColorKey);
					if (!ncolorLayer)
					{
						CCSize _ccSize = CCSizeMake(no.DataW*ITEM_CELL_SIZE - 2, no.DataH*ITEM_CELL_SIZE - 2);
						ccColor4B _ccColor = ccc4(0, 93, 57, 120);// ccc4(112, 128, 144, 150);
						CCSize _ccPointOffset = CCSizeMake(0, 0);
						int nTempColor = 0;
						if (Item[pObjs[i].Obj.uId].GetGenre() == item_equip)
						{
							if (Item[pObjs[i].Obj.uId].GetGoldId()>0)
							{
								if (Item[pObjs[i].Obj.uId].IsPlatina())
									nTempColor = 3;//白金
								else
									nTempColor = 2;//黄金
							}
							if (Item[pObjs[i].Obj.uId].IsPurple()) //紫装
								nTempColor = 1;
						}

						ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItemKuo_old::layerCallBakc));
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0, 0));

						if (nIsLock)
							ParentNode_ItemEx->addChild(ncolorLayer, 1);
						else
							ParentNode_ItemEx->addChild(ncolorLayer, 0);

					}

					int nCurX = m_StartPos.x + no.DataX*ITEM_CELL_SIZE + no.DataW*ITEM_CELL_SIZE / 2;
					int nCurY = m_StartPos.y + no.DataY*ITEM_CELL_SIZE + no.DataH*ITEM_CELL_SIZE / 2;

					nItemSpr->setPosition(ccp(nCurX, m_size.height - nCurY));

					//颜色层
					nCurX = m_StartPos.x + no.DataX*ITEM_CELL_SIZE + 1;
					nCurY = m_StartPos.y + no.DataY*ITEM_CELL_SIZE + no.DataH*ITEM_CELL_SIZE - 1;
					ncolorLayer->setDialogPosition(ccp(nCurX, m_size.height - nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId = no.uId;
					Obj.Region.h = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_EX;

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
						ncolorLayer->setDialogColor(color_);
					}
					if (nIsLock)
						ncolorLayer->setDialogColor(ccc4(0, 0, 140, 125));
				}
			}
		}
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}

}

void	KuiItemKuo_old::UpdateItemOrDer(unsigned int itemIndex, unsigned int uGenre, int nIsLock)
{
	if (itemIndex > 0 && itemIndex < MAX_ITEM)
	{

		char nKey[64];
		sprintf(nKey, "item_%u_color", Item[itemIndex].GetID());
		std::string nColorKey = nKey;

		KuiEffect * ncolorLayer = (KuiEffect *)ParentNode_ItemEx->getChildByTagKey(nColorKey);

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
				Obj.Obj.uId = itemIndex;//pItem->Obj.uId;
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

		sprintf(nKey, "item_%u", Item[itemIndex].GetID());
		std::string nItemKey = nKey;
		CCSprite *nItemSpr = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nItemKey);

		if (nItemSpr)
		{
			if (nIsLock)
				nItemSpr->setZOrder(0);
			else
				nItemSpr->setZOrder(1);
		}
	}
}

bool KuiItemKuo_old::checkTouchItem(CCTouch *pTouch)
{
	//if (nOpenUiState != BTN_ITME_BAOFU && nOpenUiState != BTN_ITME_NONE) return false;

	if (!pTouch) return false;

	//CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCSprite * SkillNode = NULL;
	KuiEffect *nCurColorlayer = NULL;
	bool isthis = false;

	_ItemData::iterator it;
	for (it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			sprintf(nKey, "item_%u_color", Item[it->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect *)ParentNode_ItemEx->getChildByTagKey(nColorKey);
			sprintf(nKey, "item_%u", Item[it->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (getRect(nCurColorlayer).containsPoint(point))
				{//点中了
					if (SkillNode)
					{
						if (handNode)
						{//nItemKey						
							handNode->setTagbyKey(nItemKey);
							handNode->setCustomTag(it->second.uId);
							handNode->setTempTag(it->second.uGenre);
							handNode->setPos(Vec2(it->second.DataX, it->second.DataY));
						}
						return true;
					}
				}
			}
		}
	}

	return false;
}

void KuiItemKuo_old::onTouchItem(CCTouch *pTouch)
{

	if (!pTouch) return;

	//CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCSprite * SkillNode = NULL;
	KuiEffect *nCurColorlayer = NULL;
	bool isthis = false;

	_ItemData::iterator it;
	for (it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			sprintf(nKey, "item_%u_color", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect *)ParentNode_ItemEx->getChildByTagKey(nColorKey);
			sprintf(nKey, "item_%u", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (getRect(nCurColorlayer).containsPoint(point))
				{//点中了
					if (SkillNode)
					{
						SkillNode->setColor(Color3B::RED);
						nstrCurSelItemKey = nItemKey;

						isthis = true;

						KUiItemdObject nTempItemData;
						ZeroMemory(&nTempItemData, sizeof(nTempItemData));
						m_ItemData[nstrCurSelItemKey].nRect = getRect(nCurColorlayer, true);
						nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
						m_ItemData[nstrCurSelItemKey].nindex = -1;
						CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiItemKuo_old::closeItemPadCallback), 0, BTN_ITME_KUOZHAN);
						m_descPadIsOpen = true;

						this->addChild(sDescLayer, 2, 1001);

					}
				}
				else
				{
					if (!isthis)
						nstrCurSelItemKey = "";

					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //默认颜色
				}
			}

		}
	}//end for

}

void  KuiItemKuo_old::layerCallBakc(CCNode *pNode)
{

}



//void KuiItemKuo_old::UpdateItem(KUiObjAtRegion* pItem, int bAdd,int nExBoxIndex)
//{
//	if (pItem)
//	{
//		KUiDraggedObject Obj;
//		Obj.uGenre = pItem->Obj.uGenre;
//		Obj.uId    = pItem->Obj.uId;
//		Obj.DataX  = pItem->Region.h;
//		Obj.DataY  = pItem->Region.v;
//		Obj.DataW  = pItem->Region.Width;
//		Obj.DataH  = pItem->Region.Height;
//
//		if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
//			return;
//
//		if (bAdd) //增加
//		{
//			//m_ItemBox.AddObject(&Obj,1);
//			AddObject(&Obj,1,nExBoxIndex);
//
//		}
//		else      //减少
//		{
//			char nKey[64];
//			t_sprintf(nKey,"item_%u_color",Item[Obj.uId].GetID());
//			std::string nColorKey = nKey;
//			ParentNode_ItemEx->removeChildByTagKey(nColorKey,true);
//			t_sprintf(nKey,"item_%u",Item[Obj.uId].GetID());
//			std::string nItemKey = nKey;
//			ParentNode_ItemEx->removeChildByTagKey(nItemKey,true);
//			m_ItemData.erase(nItemKey);
//		}
//		//m_ItemBox.RemoveObject(&Obj);
//		//UiSoundPlay(UI_SI_PICKPUT_ITEM);
//		//UpdateData();
//	}
//	else //更新全部的物品
//	{
//		if (nExBoxIndex==UOC_EX_BOX1) 
//		    UpdateData(GDI_ITEM_IN_EX_BOX1);
//		else if (nExBoxIndex==UOC_EX_BOX2) 
//			UpdateData(GDI_ITEM_IN_EX_BOX2);
//		else if (nExBoxIndex==UOC_EX_BOX3) 
//			UpdateData(GDI_ITEM_IN_EX_BOX3);
//	}
//}

//增加物品
//int KuiItemKuo_old::AddObject(KUiDraggedObject* pObject, int nCount,int ExBoxIndex)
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
//				char nItemSprPath[256];
//				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
//				if  (Item[pObject->uId].GetImagePath())
//					t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
//				else
//					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
//
//				if  (nItemSprPath[0])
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
//					CCSprite *nItemSpr = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nKey);
//					if (!nItemSpr)
//					{
//						nItemSpr = CCSprite::createWithTexture(bgCur);
//						//nItemSpr->setAnchorPoint(ccp(0,0));
//						nItemSpr->setTagbyKey(nKey);
//						ParentNode_ItemEx->addChild(nItemSpr,1);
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
//					m_ItemData[nKey].nGenkind = ExBoxIndex;  //随身携带
//
//					ccColor4B color = ccc4(0, 93, 57, 120);// ccc4(112, 128, 144, 150);
//					//t_sprintf(nItemKey,"color_%d",i+1);
//					strcat(nItemKey,"_color");
//					std::string nColorKey=nItemKey;
//					CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_ItemEx->getChildByTagKey(nColorKey);
//					if (!bgcolorLayer)
//					{
//						bgcolorLayer = CCLayerColor::create(color);//颜色层
//					    //bgcolorLayer->setPosition(CCPointMake(0,0));
//						bgcolorLayer->setAnchorPoint(ccp(0,0));
//						CCSize bgsize;
//						bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
//						bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
//					    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
//						bgcolorLayer->setTagbyKey(nColorKey);
//						ParentNode_ItemEx->addChild(bgcolorLayer,0);
//					}
//
//					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
//					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
//					
//					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
//					//颜色层
//					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
//					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
//					bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));
//
//					KUiObjAtContRegion	Obj;
//					Obj.Obj.uGenre = no.uGenre;
//					Obj.Obj.uId    = no.uId;
//					Obj.Region.h   = Obj.Region.v = 0;
//					Obj.Region.Width = Obj.Region.Height = 0;
//					Obj.nContainer = UOC_ITEM_EX;
//
//					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
//					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
//					//if (eProp == IIEP_NORMAL) //可用
//					//else 
//					if (eProp == IIEP_NOT_USEABLE)  //不可用
//					{
//						ccColor3B color_ = ccc3(97, 2, 0);
//						bgcolorLayer->setColor(color_);
//					}
//					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
//				}
//			}
//	}
//	return true;
//}
//GDI_ITEM_IN_EX_BOX1
//void KuiItemKuo_old::UpdateData(int nExboxIndex)  //123
//{
//// m_CurSelItemIndex = -1;
//   nstrCurSelItemKey ="";
//   nCurExPadIndex =nExboxIndex;
//  // memset(m_ItemData,0,sizeof(KUiItemdObject) * 60);
//   _ItemData::iterator it;
//   for( it = m_ItemData.begin(); it != m_ItemData.end(); it++)
//   {
//	   if (it->second.uId>0 && it->second.uId<MAX_ITEM)
//	   {////重置某技能的加成
//		   char nKey[64];
//		   t_sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID());
//		   std::string nColorKey = nKey;
//		   ParentNode_ItemEx->removeChildByTagKey(nColorKey,true);
//		   //nCurColorlayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nItemKey);
//		   t_sprintf(nKey,"item_%u",Item[it->second.uId].GetID());
//		   std::string nItemKey = nKey;
//		   //SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
//		   ParentNode_ItemEx->removeChildByTagKey(nItemKey,true);
//		   //m_ItemData.erase(it);
//	   }
//   }
//   m_ItemData.clear();
//
//	KUiObjAtRegion* pObjs = NULL;
//	int nCount= g_pCoreShell->GetGameData(nExboxIndex, 0, 0); //得到随身带物品的数量
//
//	m_nNumObjects = nCount;
//
//	if (nCount == 0)
//		return;
//
//	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
//	{
//		g_pCoreShell->GetGameData(nExboxIndex, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变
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
//				    char nItemSprPath[256];
//					ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
//				    if  (Item[pObjs[i].Obj.uId].GetImagePath())
//					  t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
//					else
//                      t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
//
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
//					std::string nKey=nItemKey;
//					CCSprite *nItemSpr = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nKey);
//					if (!nItemSpr)
//					{
//						nItemSpr = CCSprite::createWithTexture(bgCur);
//						//nItemSpr->setAnchorPoint(ccp(0,0));
//						nItemSpr->setTagbyKey(nKey);
//						ParentNode_ItemEx->addChild(nItemSpr,1);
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
//					if  (nExboxIndex==GDI_ITEM_IN_EX_BOX1)
//					   m_ItemData[nKey].nGenkind = UOC_EX_BOX1;         //随身携带
//					if  (nExboxIndex==GDI_ITEM_IN_EX_BOX2)
//						m_ItemData[nKey].nGenkind = UOC_EX_BOX2;         //随身携带
//					if  (nExboxIndex==GDI_ITEM_IN_EX_BOX3)
//						m_ItemData[nKey].nGenkind = UOC_EX_BOX3;         //随身携带
//					ccColor4B color = ccc4(0, 93, 57, 120);//ccc4(112, 128, 144, 150);
//					//t_sprintf(nItemKey,"color_%d",i+1);
//					strcat(nItemKey,"_color");
//					std::string  nColorKey=nItemKey;
//					CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_ItemEx->getChildByTagKey(nColorKey);
//					if (!bgcolorLayer)
//					{
//						bgcolorLayer = CCLayerColor::create(color);//颜色层
//					    //bgcolorLayer->setPosition(CCPointMake(0,0));
//						bgcolorLayer->setAnchorPoint(ccp(0,0));
//						CCSize bgsize;
//						bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
//						bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
//					    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
//						bgcolorLayer->setTagbyKey(nColorKey);
//						ParentNode_ItemEx->addChild(bgcolorLayer,0);
//					}
//
//					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
//					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
//					
//					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
//					//颜色层
//					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
//					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
//					bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));
//
//					KUiObjAtContRegion	Obj;
//					Obj.Obj.uGenre = no.uGenre;
//					Obj.Obj.uId    = no.uId;
//					Obj.Region.h   = Obj.Region.v = 0;
//					Obj.Region.Width = Obj.Region.Height = 0;
//					Obj.nContainer = UOC_ITEM_EX;
//
//					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
//					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
//					//if (eProp == IIEP_NORMAL) //可用
//					//else 
//					if (eProp == IIEP_NOT_USEABLE)  //不可用
//					{
//						ccColor3B color_ = ccc3(97, 2, 0);
//						bgcolorLayer->setColor(color_);
//					}
//					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
//				//}
//			}
//		}
//		free(pObjs); //释放内存
//		pObjs = NULL; //清空
//	}
//}