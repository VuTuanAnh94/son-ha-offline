#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiPlayerSelFun.h"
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
#include "../gamecore/KSkillManager.h"
#include "../gamecore/KItem.h"
#include "../gameui/KuiItemdesc.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiPlayerSelFun::KuiPlayerSelFun()
{
	isOpen = false;
	m_pMainLayer    = NULL;
	m_descPadIsOpen = false;
	__nSelIndex   = 0;
	ZeroMemory(nRoleName,sizeof(nRoleName));
	button_jiaoyi=NULL;
	button_chakan=NULL;
	button_chousha=NULL;
	button_rudui=NULL;
	button_tanwei=NULL;
	button_rubang=NULL;
	button_liaotian=NULL;
}

KuiPlayerSelFun::~KuiPlayerSelFun()
{
	isOpen = false;
}

//创建确定弹出框
KuiPlayerSelFun * KuiPlayerSelFun::create(char * strNpcName,int nSelIndex,int nRelation,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	//KuiPlayerSelFun * popLayer = KuiPlayerSelFun::create();
	if (nSelIndex<=0 || nSelIndex>=MAX_NPC) return NULL;

	KuiPlayerSelFun *popLayer = new KuiPlayerSelFun(); 
	if (popLayer && popLayer->init(nSelIndex,nRelation)) 
	{ 
		popLayer->autorelease();
		//return pRet;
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


	popLayer->__nSelIndex = nSelIndex;  //是执行脚本类型 kind  还是不执行脚本
	popLayer->__nRelation = nRelation;
	t_sprintf(popLayer->nRoleName, "%s", strNpcName);
	popLayer->addDialogData(strNpcName);
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


//初始化
bool KuiPlayerSelFun::init(int nSelIndex,int nRelation)
{
	if ( !CCLayer::init() ){
		return false;
	}

	int  nCurNo = Npc[nSelIndex].m_FactionNo; 
	int  nSex   = Npc[nSelIndex].m_nSex; //0 为男 1 为女
	char nPicPath[128]; 
	//ui/selnpc
	switch(nCurNo)
	{
	case -1:
	case 0://无门派
	case 1://少林
	case 2:
		{//天王
			if  (nSex) //女
				t_sprintf(nPicPath, "%s", "ui/selnpc/1-1.png");
			else
				t_sprintf(nPicPath, "%s", "ui/selnpc/0-0.png");
		}
		break;
    case 3://唐门
	case 4:
		{//五毒
			if  (nSex) //女
				t_sprintf(nPicPath, "%s", "ui/selnpc/1-1.png");
			else
				t_sprintf(nPicPath, "%s", "ui/selnpc/1-0.png");
		}
		break;
	case 5://峨嵋
	case 6:
		{//翠烟
			if  (nSex) //女
				t_sprintf(nPicPath, "%s", "ui/selnpc/2-1.png");
			else
				t_sprintf(nPicPath, "%s", "ui/selnpc/0-0.png");
		}
		break;
	case 7://丐帮
	case 8:
		{//天忍
			if  (nSex) //女
				t_sprintf(nPicPath, "%s", "ui/selnpc/3-1.png");
			else
				t_sprintf(nPicPath, "%s", "ui/selnpc/3-0.png");
		}
		break;
	case 9://武当
	case 10:
		{//昆仑
			if  (nSex) //女
				t_sprintf(nPicPath, "%s", "ui/selnpc/4-1.png");
			else
				t_sprintf(nPicPath, "%s", "ui/selnpc/4-0.png");
		}
		break;
	case 11:
		{//华山
			if  (nSex) //女
				t_sprintf(nPicPath, "%s", "ui/selnpc/1-1.png");
			else
				t_sprintf(nPicPath, "%s", "ui/selnpc/0-0.png");
		}
		break;
	default:
		break;
	}

	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();

	ccColor4B color = ccc4(112, 128, 144, 0);
	CCLayerColor* colorLayer = CCLayerColor::create(color);//颜色层
	CCSprite* nPic = CCSprite::create(nPicPath);
	nPic->setScale(0.5);
	m_size   = nPic->getContentSize();
	nPic->setPosition(ccp(m_size.width/2,m_size.height/2));
	colorLayer->addChild(nPic);
	colorLayer->setContentSize(m_size);//设置和窗口的大小
	ParentNode_ItemEx = colorLayer;
	this->addChild(colorLayer);
	//获得背景图片的大小
	colorLayer->setPosition(ccp(visibleSize.width-300+origin.x, visibleSize.height-150+origin.y));
	m_origin = colorLayer->getPosition();
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                                       //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiPlayerSelFun::addDialogData(char * strNpcName)
{
	if  (!g_pCoreShell) return;
    
	m_pMainLayer = Layer::create();
	m_pMainLayer->setVisible(false);
	//m_pMainLayer->setTouchEnabled(false);
	ParentNode_ItemEx->addChild(m_pMainLayer,1);
	pNameLabel = LabelTTF::create(strNpcName, _language_FontPath,12);//Arial
	//pNameLabel->setAnchorPoint(ccp(0,0));
	pNameLabel->setColor(Color3B::YELLOW);
	pNameLabel->setPosition(ccp(m_size.width/2,m_size.height-pNameLabel->getContentSize().height));
	
	
	ParentNode_ItemEx->addChild(pNameLabel,1);
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiPlayerSelFun::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	float offSetX=m_size.width/2;
	float offSetY=31;
	//增加启动　保存按钮
	button_jiaoyi = Button::create();
	button_jiaoyi->setTouchEnabled(false);
	button_jiaoyi->loadTextures("ui/textbg_4.png", "ui/textbg_4.png", "");
	button_jiaoyi->setTitleFontSize(14);
	button_jiaoyi->setTitleText(translate(strCoreInfo["SelFun_Invite_Trade"].c_str()).c_str());
	button_jiaoyi->setPosition(ccp(offSetX,0));
	button_jiaoyi->setTag(1);
	button_jiaoyi->setTagbyKey("1");
	button_jiaoyi->addTouchEventListener(this,toucheventselector(KuiPlayerSelFun::oktouchEvent));
	m_pMainLayer->addChild(button_jiaoyi);

	button_chakan = Button::create();
	button_chakan->setTouchEnabled(false);
	button_chakan->loadTextures("ui/textbg_4.png", "ui/textbg_4.png", "");
	button_chakan->setTitleFontSize(14);
	button_chakan->setTitleText(translate(strCoreInfo["SelFun_View_Info"].c_str()).c_str());
	button_chakan->setPosition(ccp(offSetX,0-offSetY));
	button_chakan->setTag(2);
	button_chakan->setTagbyKey("2");
	button_chakan->addTouchEventListener(this,toucheventselector(KuiPlayerSelFun::oktouchEvent));
	m_pMainLayer->addChild(button_chakan);

	button_chousha = Button::create();
	button_chousha->setTouchEnabled(false);
	button_chousha->loadTextures("ui/textbg_4.png", "ui/textbg_4.png", "");
	button_chousha->setTitleFontSize(14);
	button_chousha->setTitleText(translate(strCoreInfo["SelFun_Hunt_People"].c_str()).c_str());
	button_chousha->setPosition(ccp(offSetX,0-offSetY*2));
	button_chousha->setTag(3);
	button_chousha->setTagbyKey("3");
	button_chousha->addTouchEventListener(this,toucheventselector(KuiPlayerSelFun::oktouchEvent));
	m_pMainLayer->addChild(button_chousha);
	//第二行
	button_rudui = Button::create();
	button_rudui->setTouchEnabled(false);
	button_rudui->loadTextures("ui/textbg_4.png", "ui/textbg_4.png", "");
	button_rudui->setTitleFontSize(14);
	button_rudui->setTitleText(translate(strCoreInfo["SelFun_Request_Team"].c_str()).c_str());
	button_rudui->setPosition(ccp(offSetX,0-offSetY*3));
	button_rudui->setTag(4);
	button_rudui->setTagbyKey("4");
	button_rudui->addTouchEventListener(this,toucheventselector(KuiPlayerSelFun::oktouchEvent));
	m_pMainLayer->addChild(button_rudui);

	button_tanwei = Button::create();
	button_tanwei->setTouchEnabled(false);
	button_tanwei->loadTextures("ui/textbg_4.png", "ui/textbg_4.png", "");
	button_tanwei->setTitleFontSize(14);
	button_tanwei->setTitleText(translate(strCoreInfo["SelFun_View_Store"].c_str()).c_str());
	button_tanwei->setPosition(ccp(offSetX,0-offSetY*4));
	button_tanwei->setTag(5);
	button_tanwei->setTagbyKey("5");
	button_tanwei->addTouchEventListener(this,toucheventselector(KuiPlayerSelFun::oktouchEvent));
	m_pMainLayer->addChild(button_tanwei);

	button_rubang = Button::create();
	button_rubang->setTouchEnabled(false);
	button_rubang->loadTextures("ui/textbg_4.png", "ui/textbg_4.png", "");
	button_rubang->setTitleFontSize(14);
	button_rubang->setTitleText(translate(strCoreInfo["SelFun_Request_Guild"].c_str()).c_str());
	button_rubang->setPosition(ccp(offSetX,0-offSetY*5));
	button_rubang->setTag(6);
	button_rubang->setTagbyKey("6");
	button_rubang->addTouchEventListener(this,toucheventselector(KuiPlayerSelFun::oktouchEvent));
	m_pMainLayer->addChild(button_rubang);

	button_liaotian = Button::create();
	button_liaotian->setTouchEnabled(false);
	button_liaotian->loadTextures("ui/textbg_4.png", "ui/textbg_4.png", "");
	button_liaotian->setTitleFontSize(14);
	button_liaotian->setTitleText(translate(strCoreInfo["SelFun_Chat_With"].c_str()).c_str());
	button_liaotian->setPosition(ccp(offSetX,0-offSetY*6));
	button_liaotian->setTag(7);
	button_liaotian->setTagbyKey("7");
	button_liaotian->addTouchEventListener(this,toucheventselector(KuiPlayerSelFun::oktouchEvent));
	m_pMainLayer->addChild(button_liaotian);
}

//点击按钮回调函数
void KuiPlayerSelFun::oktouchEvent(CCObject *pSender, TouchEventType type)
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
				nTbtn->setTitleColor(Color3B::YELLOW);

				if (nTbtn->getTag()==7)
				{
			      if  (nRoleName[0]==0)
			      {
					  t_sprintf(str, "%s", translate(strCoreInfo["SelFun_Chat_Error_Name"].c_str()).c_str());
					  ccMessageBox_new(str);
					  break;
			      }
				  //开始查找某人是否在线的
			      g_GameWorld->setchatCurChannel("CH_JABBER");

				  char nTempName[64];
				  ZeroMemory(nTempName,sizeof(nTempName));
				  t_sprintf(nTempName,"%s%s%s","/",nRoleName," ");
				  if (g_GameWorld)
				     g_GameWorld->setchatInputText(translate(nTempName).c_str());
		          break;
				}
				if (__nSelIndex >0)
				{		
					if (g_pCoreShell)  
					{
						switch(nTbtn->getTag())
						{
						case 1:
							{//申请交易　　m_cMenuState.m_nState
								if (g_pCoreShell)
									g_pCoreShell->TradeApplyStart(__nSelIndex);			
							//	ccMessageBox_new(Npc[__nSelIndex].Name);
							}
							break;
						case 2:
							{//察看装备
								g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERITEM,0,__nSelIndex);
							}
							break;
						case 3:
							{//仇杀
								g_pCoreShell->OperationRequest(GOI_REVENGE_SOMEONE,0,__nSelIndex);
							}
							break;
						case 4:
							{//申请入队伍
								g_pCoreShell->__ApplyAddTeam(__nSelIndex);
							}
							break;
						case 5:
							{//打开看摊面板
                                //xem buon ban
								g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM, 0, __nSelIndex);//打开看摊面板
							}
							break;
						case 6:
							{////申请入帮

								KTongOperationParam Param;
								KTongMemberItem Player;
								memset(&Player, 0, sizeof(KTongMemberItem));
								memset(&Param, 0, sizeof(KTongOperationParam));
								Param.eOper = TONG_ACTION_APPLY; //操作命令枚举
								/*if(nType == TONG_ACTION_LEAVE)
								{//叛离帮派
									Param.nData[0] = m_nRelation;//客户端本人和帮会的关系
									Param.nData[1] = -1;
								}
								else*/
								{
									Param.nData[0] = Npc[__nSelIndex].m_nFigure; // 被操作成员与帮会的关系
									Param.nData[1] = __nSelIndex;             // 索引号
								}
								//strcpy(Param.szPassword, m_szPassword);
								strcpy(Player.Name, Npc[__nSelIndex].Name);  //操作对象的名称
								g_pCoreShell->TongOperation(GTOI_TONG_ACTION, (unsigned long)&Param, (long)&Player);
								//ccMessageBox_new(Player.Name,"");
							}
							break;
						default:
							break;
						}
					}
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

void KuiPlayerSelFun::okCallBackFunc(CCObject * pSender)
{
	if (g_pCoreShell)
	{

	}
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//执行上层对象的回调函数，关闭弹出框
void KuiPlayerSelFun::buttonCallBackFunc(CCObject * pSender)
{

	if (g_pCoreShell)
	{
	}

	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void KuiPlayerSelFun::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

void KuiPlayerSelFun::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
}

CCRect KuiPlayerSelFun::getRectItem(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	//rc.origin.x   = m_origin.x+  m_size.width + rc.origin.x+22; //起点最左边 m_size.width-30
	//rc.origin.y   = m_origin.y+ rc.origin.y+m_StartPos.y-14; //最上边    //  +60
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiPlayerSelFun::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	//CCSetIterator it = pTouch->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	//containsPoint(convertTouchToNodeSpaceAR(touch))
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0,0,m_size.width,m_size.height);

	if  (!rect.containsPoint(point))//如果在范围内 就可以拖动
	{
		buttonCallBackFunc(NULL);
		return false;
	}
	m_pMainLayer->setVisible(true);
	//m_pMainLayer->setTouchEnabled(true);
	setButtonEnble(true);
	return true;
}


void KuiPlayerSelFun::setButtonEnble(bool ver)
{
     if (button_jiaoyi)
		 button_jiaoyi->setTouchEnabled(ver);
	 if (button_chakan)
		 button_chakan->setTouchEnabled(ver);
	 if (button_chousha)
		 button_chousha->setTouchEnabled(ver);
	 if (button_rudui)
		 button_rudui->setTouchEnabled(ver);
	 if (button_tanwei)
		 button_tanwei->setTouchEnabled(ver);
	 if (button_rubang)
		 button_rubang->setTouchEnabled(ver);
	 if (button_liaotian)
		 button_liaotian->setTouchEnabled(ver);
}

void KuiPlayerSelFun::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuiPlayerSelFun::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}
