
#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "Kuilaotou.h"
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
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

Kuilaotou::Kuilaotou()
{
	isOpen = false;

	colorLayer        = NULL;
	red               = NULL;
	m_StartPos.x=0;
	m_StartPos.y=0;
}

Kuilaotou::~Kuilaotou()
{
	isOpen = false;
	colorLayer        = NULL;

}

//创建确定弹出框
Kuilaotou * Kuilaotou::create(char* szTitleAww, int param1, int param2, int param3, CCObject * callbackListener,SEL_CallFuncN callfun)
{
	Kuilaotou * popLayer = Kuilaotou::create();
	//popLayer->setTitle(title);
	popLayer->item1 = param1; //add by tuanln
	popLayer->item2 = param2;
	popLayer->item3 = param3;
	popLayer->AddDialogTitle(szTitleAww);
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

void Kuilaotou::AddDialogTitle(char* title)
{
	strcpy(szTitleAW, title);
}

//初始化
bool Kuilaotou::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Quest\\Main.spr");//t_sprintf(nSprName, "%s", "\\spr\\Ui3\\新任务系统\\相关面板\\奖励面板.spr"); //fix by tuanln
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
	spriteBox->setPosition(ccp(winSize.width/2,winSize.height/2));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}


void Kuilaotou::addDialogData()
{
	if  (!g_pCoreShell || !g_GameWorld ||!nisgetinfo) return;

	CCSize nSize;
	nSize.width =350;
	nSize.height=140;
	m_StartPos.x =10;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =140-24;//+ITEM_CELL_SIZE/2;
	char nTempStr[128];
	KIniFile strInfo;

	if  (strInfo.Load("\\ui\\ui3\\奖励界面.ini"))
	{
		//strInfo.GetString("StringQuest", "GetGift","", nTempStr, sizeof(nTempStr));
		t_sprintf(nTempStr, "%s", szTitleAW);
		strInfo.Clear();
	}
	//t_sprintf(nTempStr,pContent);
	LabelTTF *pstrLabel = LabelTTF::create(translate(nTempStr).c_str(),_language_FontPath,14,nSize,kCCTextAlignmentCenter);//Arial
	pstrLabel->setColor(Color3B::YELLOW);
	pstrLabel->setPosition(ccp(nSize.width/2+30,m_size.height-100));
	ParentNode_ItemEx->addChild(pstrLabel);
}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void Kuilaotou::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	if  (!g_pCoreShell || !g_GameWorld ||!nisgetinfo) return;

	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char szItem1[128]={0};
	ZeroMemory(szItem1,sizeof(szItem1));
	t_sprintf(szItem1, "\\spr\\Quest\\%d.spr", item1);

	char szItem2[128]={0};
	ZeroMemory(szItem2,sizeof(szItem2));
	t_sprintf(szItem2, "\\spr\\Quest\\%d.spr", item2);

	char szItem3[128]={0};
	ZeroMemory(szItem3,sizeof(szItem3));
	t_sprintf(szItem3, "\\spr\\Quest\\%d.spr", item3);

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Quest\\ExpBtn.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	CCPoint nStartPos;
	nStartPos.x = m_size.width/2+20;
	nStartPos.y = m_size.height/2;
	//经验
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(szItem1/*nSprName*/,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_ExpBtn_normal =  CCSprite::createWithTexture(bgCur);
	CCSprite * sprite_ExpBtn_s = CCSprite::createWithTexture(bgCur); 
	CCMenuItemSprite * ExpBtnConfirm = CCMenuItemSprite::create(sprite_ExpBtn_normal, sprite_ExpBtn_s, this, menu_selector(Kuilaotou::btnCallBackFunc));
	ExpBtnConfirm->setPosition(ccp(-125,11));
	ExpBtnConfirm->setTag(1);
	//随机
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Quest\\Random.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(szItem2/*nSprName*/,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_Random_normal =  CCSprite::createWithTexture(bgCur);
	CCSprite * sprite_Random_s= CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * RandomConfirm = CCMenuItemSprite::create(sprite_Random_normal, sprite_Random_s, this, menu_selector(Kuilaotou::btnCallBackFunc));
	RandomConfirm->setPosition(ccp(-4,11));
	RandomConfirm->setTag(2);
	//银两
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Quest\\Money.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(szItem3/*nSprName*/,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_Money_normal =  CCSprite::createWithTexture(bgCur);
	CCSprite * sprite_Money_s = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * MoneyConfirm = CCMenuItemSprite::create(sprite_Money_normal, sprite_Money_s, this, menu_selector(Kuilaotou::btnCallBackFunc));
	MoneyConfirm->setPosition(ccp(125,11));
	MoneyConfirm->setTag(3);
	CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	CCMenu * menu = CCMenu::create(ExpBtnConfirm,RandomConfirm,MoneyConfirm,NULL);
	//menu->setPosition(ccp(bgSpritePoint.x-m_size.width/2,bgSpritePoint.y-m_size.height/2));//菜单位置设置为弹出框左下
	menu->setPosition(ccp(m_size.width/2,58)); //菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里
}

void Kuilaotou::btnCallBackFunc(CCObject * pSender)
{
	if  (!g_pCoreShell || !g_GameWorld || !nisgetinfo)
	{
		buttonCallBackFunc(NULL);
		return;
	}

	if (pSender)
	{
		//Node * node = (Node *)pSender;
		//int inselindex = node->getTag();
		//if  (inselindex>=1 && inselindex<=3)
		//    g_pCoreShell->OperationRequest(GOI_DATAU,inselindex,0);

		CCNode* node = dynamic_cast<CCNode*>(pSender);

		CP_DATAU ButtonCmd;
		ButtonCmd.ProtocolType = c2s_datau;
		switch (node->getTag()) {
			case 1:
				ButtonCmd.nbutton = item1;
				break;
			case 2:
				ButtonCmd.nbutton = item2;
				break;
			case 3:
				ButtonCmd.nbutton = item3;
				break;
		}
		if(g_pClient)
			g_pClient->SendPackToServer((BYTE*)&ButtonCmd, sizeof(CP_DATAU));
	}
	buttonCallBackFunc(NULL);
}
//执行上层对象的回调函数，关闭弹出框
void Kuilaotou::buttonCallBackFunc(CCObject * pSender)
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
void Kuilaotou::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect Kuilaotou::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}
//触摸函数onTouchBegan，返回true
bool Kuilaotou::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
    buttonCallBackFunc(NULL);
	return true;
}

void Kuilaotou::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
	}
}

//void Kuilaotou::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//	//ccMessageBox_new("无限循环","draw");
//}
