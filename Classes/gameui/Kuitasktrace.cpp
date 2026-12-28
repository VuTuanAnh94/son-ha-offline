#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "Kuitasktrace.h"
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
#include "../engine/Text.h"
#include "../gamecore/KPlayer.h"

#define  MSG_MAX_COUNT_TASK 20

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

#define MAX_TASK_MESSAGE_LENGTH 128
#define MAX_TASK_MESSAGE_MUM 512


Kuitasktrace::Kuitasktrace()
{
	isOpen = false;
	__isCanMove=true;
	m_bScrolling=false;
	pTaskListView       = NULL;
	__nSelIndex          = -1;
	__playrSelIndex      = -1;
	__playerListCount    = 0;
	checkBox =NULL;
	traceTaskNo.clear();
}

Kuitasktrace::~Kuitasktrace()
{
	isOpen = false;
	__nSelIndex  = -1;
}

//创建确定弹出框
Kuitasktrace * Kuitasktrace::create(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	Kuitasktrace * popLayer = Kuitasktrace::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool Kuitasktrace::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\任务指南资源\\任务追踪底板.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	//_getinidata.getpicPath("\\ui\\main\\scalable_1.png");//
	//bgCur = _getinidata.getpicPath("\\ui\\main\\任务追踪底板_1.png"); //_getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	bgCur = _getinidata.getpicPath("\\spr\\ui3\\uitasktrace\\tasktrace.png");	
	
	if (bgCur==NULL)
		return false;
	
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	spriteBox->setAnchorPoint(Vec2(0, 0));

	ParentNode_Team= spriteBox;
	spriteBox->setPosition(ccp(origin.x+10, origin.y+visibleSize.height/2+30));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	LabelTTF* nTitleLabel =  LabelTTF::create(translate(strCoreInfo["Btn_Task_Tracking"].c_str()).c_str(),_language_FontPath,16);//Arial
	nTitleLabel->setPosition(ccp(m_size.width/2,m_size.height-12));
	ParentNode_Team->addChild(nTitleLabel);


	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

bool    Kuitasktrace::getCurVisible()
{
	if (ParentNode_Team)
	   return	ParentNode_Team->isVisible();

	return false;
}

void Kuitasktrace::setCurVisible(bool ver)
{
	if (ParentNode_Team)
		ParentNode_Team->setVisible(ver);
}


Size    Kuitasktrace::getcurSize()
{
	if (ParentNode_Team)
		return ParentNode_Team->getContentSize();
	return Size(0, 0);
}

Vec2 Kuitasktrace::getcurPosition()
{
	if (ParentNode_Team)
		return ParentNode_Team->getPosition();

	return Vec2(0,0);
}

void Kuitasktrace::setCurPosition(Vec2 pos)
{
	if (ParentNode_Team)
		ParentNode_Team->setPosition(pos);
}

void Kuitasktrace::addDialogData()
{
	if  (!g_pCoreShell) return;
	// Create the checkbox
	/*char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\组队\\组队开关.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_box_normal = bgCur;

	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_box_active = bgCur;

	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCTexture2D * check_box_active_disable = bgCur;
	checkBox = ui::CheckBox::createWithTexture2D(check_box_normal,
			check_box_active_disable,
			check_box_active_disable,check_box_normal,check_box_active);
	checkBox->setTouchEnabled(true);
	checkBox->setPosition(ccp(90,13));
	checkBox->addEventListenerCheckBox(this, checkboxselectedeventselector(Kuitasktrace::selectedBoxStateEvent));
	ParentNode_Team->addChild(checkBox);*/
	
	pTaskListView = ListView::create();
	// set list view direction
	pTaskListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	pTaskListView->setTouchEnabled(true);
	pTaskListView->setBounceEnabled(true);
	//pTaskListView->setBackGroundImage("loadingStart.png");
	//pTaskListView->setBackGroundImageScale9Enabled(true);
	//listView->setBackGroundColorOpacity(0);
	//pTaskListView->setBackGroundImageColor(ccc3(255,255,255));
	//pTaskListView->setBackGroundImageOpacity(125);
	pTaskListView->setSize(Size(m_size.width, m_size.height-25));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	pTaskListView->setPosition(ccp(5,1));
	pTaskListView->addEventListenerListView(this, listvieweventselector(Kuitasktrace::selectedPlayersListItemEvent));
	//m_pLayer->addChild(pTaskListView);
	ParentNode_Team->addChild(pTaskListView);

	pTaskListView->setGravity(LISTVIEW_GRAVITY_CENTER_VERTICAL);
	//pTaskListView->refreshView();
	//pTaskListView->jumpToBottom();
	
	pTaskListView->setBounceEnabled(false); // không "đẩy lò xo"
	pTaskListView->setInnerContainerSize(pTaskListView->getSize()); // không cuộn
	
	char nSprName[128]={0};
	t_sprintf(nSprName, "<c=yellow>%s<c> <c=cyan>%s<c>", strCoreInfo["Btn_Task_Tracking"].c_str(), translateUTF8ToTCVN3("bạn chưa có nhiệm vụ nào").c_str());
	
	addmsgIntolist(nSprName,0,0);
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void Kuitasktrace::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	/*char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\组队\\关闭.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_colse_normal = CCSprite::createWithTexture(bgCur);
	sprite_colse_normal->setAnchorPoint(ccp(0,0));
	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_colse_select = CCSprite::createWithTexture(bgCur);
	sprite_colse_select->setAnchorPoint(ccp(0,0));

	CCMenuItemSprite * colseConfirm = CCMenuItemSprite::create(sprite_colse_normal, sprite_colse_select, this, menu_selector(Kuitasktrace::buttonCallBackFunc));
	colseConfirm->setPosition(ccp(m_size.width / 2,m_size.height-207-sprite_colse_select->getContentSize().height/2));*/

	////邀请加入
	//ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\组队\\邀请加入.spr");
	//g_StrLower(nSprName);

	//bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//if (bgCur==NULL)
	//	return ;
	//CCSprite * sprite_Invite_normal = CCSprite::createWithTexture(bgCur);
	//sprite_Invite_normal->setAnchorPoint(ccp(0,0));
	//bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//if (bgCur==NULL)
	//	return;
	//CCSprite * sprite_Invite_select = CCSprite::createWithTexture(bgCur);
	//sprite_Invite_select->setAnchorPoint(ccp(0,0));

	//CCMenuItemSprite * InviteConfirm = CCMenuItemSprite::create(sprite_Invite_normal, sprite_Invite_select, this, menu_selector(Kuitasktrace::btnCallBackFunc));
	//InviteConfirm->setPosition(ccp(m_size.width/2,163));
	//InviteConfirm->setTag(1);

	////踢出队伍 \Spr\Ui3\组队\邀请加入.spr
	//ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\组队\\踢出队伍.spr");
	//g_StrLower(nSprName);

	//bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//if (bgCur==NULL)
	//	return ;
	//CCSprite * sprite_Kick_normal = CCSprite::createWithTexture(bgCur);
	//sprite_Kick_normal->setAnchorPoint(ccp(0,0));
	//bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	//if (bgCur==NULL)
	//	return;
	//CCSprite * sprite_Kick_select = CCSprite::createWithTexture(bgCur);
	//sprite_Kick_select->setAnchorPoint(ccp(0,0));

	//CCMenuItemSprite * KickConfirm = CCMenuItemSprite::create(sprite_Kick_normal, sprite_Kick_select, this, menu_selector(Kuitasktrace::btnCallBackFunc));
	//KickConfirm->setPosition(ccp(m_size.width/2,143));
	//KickConfirm->setTag(2);
	
	//加入菜单
	//CCMenu * menu = CCMenu::create(colseConfirm,/*InviteConfirm,KickConfirm,*/NULL);
	////menu->setPosition(ccp(bgSpritePoint.x-m_size.width/2,bgSpritePoint.y-m_size.height/2));//菜单位置设置为弹出框左下
	//menu->setAnchorPoint(ccp(0,0));
	//menu->setPosition(ccp(0,0));             //菜单位置设置为弹出框左下
	//ParentNode_Team->addChild(menu);         //加到父层里

}

void Kuitasktrace::btnCallBackFunc(CCObject * pSender)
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
			}
			break;
		case 2:
			{

			}
			break;
		case 3:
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
}
//执行上层对象的回调函数，关闭弹出框
void Kuitasktrace::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);

	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void Kuitasktrace::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}

void Kuitasktrace::selectedBoxStateEvent(CCObject* pSender, ui::CheckBoxEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;
	switch (type)
	{
	case CHECKBOX_STATE_EVENT_UNSELECTED:
		{
		}
		break;
	case CHECKBOX_STATE_EVENT_SELECTED:
		break;
	default:
		break;
	}
}

void Kuitasktrace::selectedPlayersListItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	char msg[64];
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
		{
			ListView* listViewEx = static_cast<ListView*>(pSender);
			if (listViewEx)
			{
				__nSelIndex = listViewEx->getCurSelectedIndex();
		   
				CCLOG("[TraceButton]  __nSelIndex: %d",__nSelIndex);

				Widget *item = listViewEx->getItem(__nSelIndex);
				if  (item)
				{
					Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
					if  (button)
					{
				
						nTraceTaskFindPath * nCurPtr =(nTraceTaskFindPath *)button->getUserData();
						
						if (nCurPtr)
						{//开始传送
							/*
							char str[256] = {0};
							t_sprintf(str,
								"nMsgidx: %d, nTsakType: %d, nMapIdx: %d, nXpos: %d, nYpos: %d, nFigthModel: %d",
								nCurPtr->nMsgidx,
								nCurPtr->nTsakType,
								nCurPtr->nMapIdx,
								nCurPtr->nXpos,
								nCurPtr->nYpos,
								nCurPtr->nFigthModel
							);
							CCLOG("[TraceButton] %s", str);*/
					
							if (nCurPtr->nMapIdx>0)
							{
								if (g_pCoreShell)
								{
									KUiTongYong nPos;
									ZeroMemory(&nPos,sizeof(nPos));
									nPos.inKind=1;
									nPos.inParma=nCurPtr->nMapIdx;
									nPos.inParmb=nCurPtr->nXpos;
									nPos.inParmc=nCurPtr->nYpos;
									nPos.inParmd= nCurPtr->nFigthModel;
									if (g_pCoreShell)
									   g_pCoreShell->OperationRequest(GOI_PLAYER_SYSSHOP,(unsigned long)&nPos,0);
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


CCRect Kuitasktrace::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void Kuitasktrace::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void Kuitasktrace::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	CCPoint point   = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_Team->setPosition(ccpAdd(ParentNode_Team->getPosition(),diff));
	m_origin      = ParentNode_Team->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool Kuitasktrace::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	if (m_bScrolling)
		return true;
	else
		return false;
}

void Kuitasktrace::Clear()
{
	if (pTaskListView)
	{
		pTaskListView->removeAllItems();
		pTaskListView->refreshView();
	}
}

void Kuitasktrace::addmsgIntolist(char * contentt, int taskIdex,int model)
{
	if (!pTaskListView) return;




	//Vector<Widget*> items = pTaskListView->getItems();
	//int items_count = items.size();

	//if (items_count >= MSG_MAX_COUNT_TASK / 2)
	//{
	//	pTaskListView->removeItem(0);//删除第一条
	//	pTaskListView->refreshView();
	//}

	//if (items_count >= 1)
	//{
	//	pTaskListView->removeItem(0);//删除第一条
		//pTaskListView->refreshView();
	//}


	Vector<Widget*> items = pTaskListView->getItems();
	int items_count = items.size();

	if (items_count > 0)
	{
		Widget* firstItem = items.at(0);
		if (firstItem)
		{
			Button* pButton = dynamic_cast<Button*>(firstItem->getChildByName("TextButton"));
			if (pButton)
			{
				if (pButton->getUserData() != NULL)
				{
					// Nếu contentt giống với m_LastContent thì bỏ qua
					if (strcmp(m_LastContent, contentt) == 0)
					{
						return; // Không cần cập nhật
					}

					// Nếu khác thì lưu lại content mới
					t_sprintf(m_LastContent, "%s", contentt);

					// Xóa item cũ nhất
					pTaskListView->removeItem(0);
				}
			}
		}
	}


	ccColor3B ccNameColor = { 255,255,255 };
	ccColor3B ccContColor = { 255,255,255 };
	ccColor3B Color3B_GREEN_ = { 146,255,143 }; //146,255,143
	ccColor3B Color3B_BLUE_ = { 100,100,255 };
	ccColor3B ccZIse_ = { 188,64,255 };
 
	ccColor3B Color3B_DBLUE = { 186, 196, 218 };
 
	CCSize nRenderSize;
	nRenderSize.width = m_size.width - 5;
	nRenderSize.height = 16;

	RichText  * chatRickText = RichText::create();//WithParentSize(nParentSize);
	chatRickText->setTouchEnabled(true);
	chatRickText->setAnchorTextBold(true);
	chatRickText->setAnchorTextOutline(true, Color3B::BLACK, 2);
	chatRickText->setVerticalSpace(2.0);
	chatRickText->setContentSize(nRenderSize);
	chatRickText->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
	chatRickText->setAnchorPoint(ccp(0, 0));

	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	//bgCur = _getinidata.findinidata_one(PicPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	//if (bgCur)
	//{
	//	RichElementImage* Pic = RichElementImage::create(2, Color3B::WHITE, 255, bgCur);
	//	if (Pic)
	//	{
	//		Pic->setTextureType(1);
	//		//Pic->setUrl("http://www.hao123.com");
	//		chatRickText->pushBackElement(Pic);
	//	}
	//}
	//bgCur = NULL;

	float  _fontSize = __FontSize;

	//CCMenuItemFont *senNameItem = CCMenuItemFont::create(UTEXT(sendName, 1).c_str(), this, menu_selector(Kuiplayerfun::menuNameCallback));
	//CCSize _iTenSize = senNameItem->getTextSize();
	//senNameItem->setTextColor(ccNameColor); //ccNameColor
	//senNameItem->setFontSizeObj(_fontSize);

	//if (typeName)
	//{
	//	senNameItem->setTag(1);
	//	senNameItem->setTempString(sendName);
	//}

	//RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, ccNameColor, 255, senNameItem);
	//chatRickText->pushBackElement(_custTomNode);

	std::string nTempContent = contentt;
	int  nLength = nTempContent.length();
	std::string nFirstContent = "";
	std::string nNxetContent = "";
	std::string nPicPsth = "";
	int n = 0;
	size_t startpos = std::string::npos;
	int k = 0;
	//111<img=222.spr>333<img=444.spr>123456
	do
	{
		if (k >= nLength) break;
		startpos = nTempContent.find("(:", k);
		if (startpos != std::string::npos)
		{
			nFirstContent = nTempContent.substr(k, startpos - k);        //前面的内容

			if (!nFirstContent.empty())
			{
				//-------------------------------------------------------------------------------------------前面部分判断开始	
				char nPath[256];
				int n = 0, nLength_f = nFirstContent.length();
				std::string nFirstContent_f = "", nNxetContent_f = "", _strColor = "";
				//col
				size_t startpos_f = std::string::npos;
				do
				{
					if (n >= nLength_f) break;
					startpos_f = nFirstContent.find("<c=", n);//<col=1>xxxxx<col>
					if (startpos_f != std::string::npos)
					{
						nFirstContent_f = nFirstContent.substr(n, startpos_f - n);        //前面的内容
						if (!nFirstContent_f.empty())
						{
							t_sprintf(nPath, "%s", nFirstContent_f.c_str());
							RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
							if (Msg)
								chatRickText->pushBackElement(Msg);
						}
						size_t endpos_f = nFirstContent.find(">", startpos_f);         //继续向前寻找 
						std::string  _strColorContent = "";
						if (endpos_f != std::string::npos)
						{//找到了'>' 这个 颜色编号 
							n = endpos_f + 1; //下个循环重这个位置开始
							_strColor = nFirstContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称

							unsigned int colorIndex = 7;

							if (!_strColor.empty())
							{
								int nColorIndex = -1;
								nColorIndex = getColorIndex(_strColor);
								if (nColorIndex>-1)
									colorIndex = nColorIndex;
								else
								{//没有的就是数字标示
									char nTenpChr[32];
									t_sprintf(nTenpChr, "%s", _strColor.c_str());
									colorIndex = g_Atoui(nTenpChr);
								}
							}

							if (colorIndex >= s_nColorCount) colorIndex = 7;
							if (colorIndex<0) colorIndex = 7;

							ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

							//还要继续前行 查找<col>
							size_t endpos_f_f = nFirstContent.find("<c>", n);
							if (endpos_f_f != std::string::npos)
							{//找到了颜色结束符号 需要改变颜色的 字符串 
								_strColorContent = nFirstContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

								n = endpos_f_f + 3; //下个循环重这个位置开始

								if (!_strColorContent.empty())
								{
									t_sprintf(nPath, "%s", _strColorContent.c_str());

									//if (nItemDwidx>0)
									//{//如果有连接　就增加按钮
									//	CCMenuItemFont *ttsItem = CCMenuItemFont::create(translate(nPath).c_str(), this, menu_selector(Kuiplayerfun::menuTtsCallback));
									//	CCSize _ITenSize = ttsItem->getTextSize();
									//	ttsItem->setTextColor(ccStrtColor);
									//	ttsItem->setFontSizeObj(_fontSize);
									//	/* ttsItem->setPositionX(_ITenSize.width/2);
									//	ttsItem->setPositionY(_fontSize/2);*/

									//	ttsItem->setCustomTag(nItemDwidx);
									//	ttsItem->setTagbyKey(scrSendName);

									//	if (typeName)
									//		ttsItem->setTempString(sendName);

									//	/* CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
									//	selectionMenu->setAnchorPoint(ccp(0,0));
									//	selectionMenu->setContentSize(_ITenSize);*/
									//	RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, Color3B::WHITE, 255, ttsItem);
									//	chatRickText->pushBackElement(_custTomNode);
									//}
									//else
									{//否则增加文字
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
										if (Msg)
											chatRickText->pushBackElement(Msg);
									}
								}
							}
							else
							{//如果没有找到 '<c>'
								_strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
								t_sprintf(nPath, "%s", _strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
								if (Msg)
									chatRickText->pushBackElement(Msg);
								break;
							}
						}
						else
						{//如果没有找到'>'  就 去掉<c=x
							_strColorContent = nFirstContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
							if (!_strColorContent.empty())
							{
								t_sprintf(nPath, "%s", _strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
							break;
						}
					}
					else
					{//没有找到
						if (n)
						{
							nNxetContent_f = nFirstContent.substr(n, nLength_f);  //剩下的文本
							if (!nNxetContent_f.empty())
							{
								// char nPath[128];
								t_sprintf(nPath, "%s", nNxetContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
						}
						break;
					}
				} while (1);


				if (!n)
				{//完全没有 颜色代码的 直接增加了
					t_sprintf(nPath, "%s", nFirstContent.c_str());
					RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
					if (Msg)
						chatRickText->pushBackElement(Msg);
				}
			}
			//-------------------------------------------------------------------------------------------前面部分判断结束				
			size_t endpos = nTempContent.find(")", startpos);         //继续向前寻找 
			if (endpos != std::string::npos)
			{
				k = endpos + 1; //下个循环重这个位置开始
				nPicPsth = nTempContent.substr(startpos + 2, endpos - startpos - 2); //提取出来的pic路径
				char nPath[128];
				t_sprintf(nPath, "%s%s%s", "\\spr\\ui3\\表情\\", nPicPsth.c_str(), ".spr");
				if (strstr(nPath, ".spr"))
				{
					//bgCur = _getinidata.findinidata_one(nPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					bgCur = _getinidata.findinidata_new(nPath, 0, &m_nWidth, &m_nHeight, &nFrams);
					if (bgCur)
					{
						RichElementImage* Pic = RichElementImage::create(2, Color3B::WHITE, 255, bgCur);
						if (Pic)
						{
							char nySprFilePath[64] = { 0 };
							DWORD nFielpahtdwid = g_FileName2Id(nPath);

							Animation*animation = Animation::create();
							for (int i = 0; i < nFrams; i++)
							{//加入动画帧
								t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, i);
								animation->addSpriteFrameWithSprName(nySprFilePath);
							}
							animation->setDelayPerUnit(0.20f);
							animation->setLoops(-1);
							animation->setRestoreOriginalFrame(TRUE);
							Animate* animate = Animate::create(animation);
							Pic->setAnimate(animate);

							Pic->setTextureType(1);
							chatRickText->pushBackElement(Pic);
						}
					}
				}
			}
			else
			break;
		}
		else
		{//到了最后一个 没有找到了就跳出了
			if (k)
			{
				nNxetContent = nTempContent.substr(k, nLength);  //剩下的文本
				if (!nNxetContent.empty())
				{
					//-------------------------------------------------------------------------------------------后面部分判断开始
					char nPath[256];
					int n = 0, nLength_f = nNxetContent.length();
					std::string nNxetContent_f = "", nNxetContent_f_f = "", _strColor = "";
					//col
					size_t startpos_f = std::string::npos;
					do
					{
						if (n >= nLength_f) break;
						startpos_f = nNxetContent.find("<c=", n);//<col=1>xxxxx<col>
						if (startpos_f != std::string::npos)
						{
							nNxetContent_f = nNxetContent.substr(n, startpos_f - n);        //前面的内容
							if (!nNxetContent_f.empty())
							{
								t_sprintf(nPath, "%s", nNxetContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
							size_t endpos_f = nNxetContent.find(">", startpos_f);         //继续向前寻找 
							std::string  _strColorContent = "";
							if (endpos_f != std::string::npos)
							{//找到了'>' 这个 颜色编号 
								n = endpos_f + 1; //下个循环重这个位置开始
								_strColor = nNxetContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称
								unsigned int colorIndex = 7;

								if (!_strColor.empty())
								{
									int nColorIndex = -1;
									nColorIndex = getColorIndex(_strColor);
									if (nColorIndex>-1)
										colorIndex = nColorIndex;
									else
									{//没有的就是数字标示
										char nTenpChr[32];
										t_sprintf(nTenpChr, "%s", _strColor.c_str());
										colorIndex = g_Atoui(nTenpChr);
									}
								}

								if (colorIndex >= s_nColorCount) colorIndex = 7;
								if (colorIndex<0) colorIndex = 7;

								ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

								//还要继续前行 查找<col>
								size_t endpos_f_f = nNxetContent.find("<c>", n);
								if (endpos_f_f != std::string::npos)
								{//找到了颜色结束符号 需要改变颜色的 字符串 
									_strColorContent = nNxetContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

									n = endpos_f_f + 3; //下个循环重这个位置开始
									if (!_strColorContent.empty())
									{
										t_sprintf(nPath, "%s", _strColorContent.c_str());

										//if (nItemDwidx>0)
										//{
										//	CCMenuItemFont *ttsItem = CCMenuItemFont::create(translate(nPath).c_str(), this, menu_selector(Kuiplayerfun::menuTtsCallback));
										//	CCSize _ITenSize = ttsItem->getTextSize();
										//	ttsItem->setTextColor(ccStrtColor);
										//	ttsItem->setFontSizeObj(_fontSize);
										//	/*ttsItem->setPositionX(_ITenSize.width/2);
										//	ttsItem->setPositionY(_fontSize/2);*/

										//	ttsItem->setCustomTag(nItemDwidx);
										//	ttsItem->setTagbyKey(scrSendName);

										//	if (typeName)
										//		ttsItem->setTempString(sendName);

										//	/*CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
										//	selectionMenu->setAnchorPoint(ccp(0,0));
										//	selectionMenu->setContentSize(_ITenSize);*/
										//	RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, Color3B::WHITE, 255, ttsItem);
										//	chatRickText->pushBackElement(_custTomNode);
										//}
										//else
										{
											RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
											Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
											if (Msg)
												chatRickText->pushBackElement(Msg);
										}

									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
									if (Msg)
										chatRickText->pushBackElement(Msg);
									break;
								}
							}
							else
							{//如果没有找到'>'  就 去掉<c=x
								_strColorContent = nNxetContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
								if (!_strColorContent.empty())
								{
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
									if (Msg)
										chatRickText->pushBackElement(Msg);
								}
								break;
							}
						}
						else
						{//没有找到
							if (n)
							{
								nNxetContent_f_f = nNxetContent.substr(n, nLength_f);  //剩下的文本
								if (!nNxetContent_f_f.empty())
								{
									// char nPath[128];
									t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
									RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
									if (Msg)
										chatRickText->pushBackElement(Msg);
								}
							}
							break;
						}
					} while (1);


					if (!n)
					{//完全没有 颜色代码的 直接增加了
						t_sprintf(nPath, "%s", nNxetContent.c_str());
						RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
					//-------------------------------------------------------------------------------------------后面部分判断结束	
					/*char nPath[256];
					t_sprintf(nPath,"%s",nNxetContent.c_str());
					RichElementText* Msg = RichElementText::create(2,Color3B_DBLUE,255,nPath,_language_FontPath,__FontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
					if (Msg)
					chatRickText->pushBackElement(Msg);*/
				}
			}
			break;
		}

	} while (1);

	if (!k)
	{//如果没有这个 就直接查找就可以了
	 //-------------------------------------------------------------------------------------------判断开始
		char nPath[256];
		int n = 0, nLength_f = nLength;//nTempContent.length();
		std::string nNxetContent_f = "", nNxetContent_f_f = "", _strColor = "";
		//col
		size_t startpos_f = std::string::npos;
		do
		{
			if (n >= nLength_f) break;
			startpos_f = nTempContent.find("<c=", n);//<col=1>xxxxx<col>
			if (startpos_f != std::string::npos)
			{
				nNxetContent_f = nTempContent.substr(n, startpos_f - n);        //前面的内容
				if (!nNxetContent_f.empty())
				{
					t_sprintf(nPath, "%s", nNxetContent_f.c_str());
					RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
					if (Msg)
						chatRickText->pushBackElement(Msg);
				}
				size_t endpos_f = nTempContent.find(">", startpos_f);         //继续向前寻找 
				std::string  _strColorContent = "";
				if (endpos_f != std::string::npos)
				{//找到了'>' 这个 颜色编号 
					n = endpos_f + 1; //下个循环重这个位置开始
					_strColor = nTempContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称
					unsigned int colorIndex = 7;

					if (!_strColor.empty())
					{
						int nColorIndex = -1;
						nColorIndex = getColorIndex(_strColor);
						if (nColorIndex>-1)
							colorIndex = nColorIndex;
						else
						{//没有的就是数字标示
							char nTenpChr[32];
							t_sprintf(nTenpChr, "%s", _strColor.c_str());
							colorIndex = g_Atoui(nTenpChr);
						}
					}

					if (colorIndex >= s_nColorCount) colorIndex = 7;
					if (colorIndex<0) colorIndex = 7;

					ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);


					//还要继续前行 查找<col>
					size_t endpos_f_f = nTempContent.find("<c>", n);
					if (endpos_f_f != std::string::npos)
					{//找到了颜色结束符号 需要改变颜色的 字符串 
						float nDis = endpos_f_f - n;
						_strColorContent = nTempContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

						n = endpos_f_f + 3; //下个循环重这个位置开始
						if (!_strColorContent.empty())
						{
							t_sprintf(nPath, "%s", _strColorContent.c_str());

							//if (nItemDwidx>0)
							//{
							//	CCMenuItemFont *ttsItem = CCMenuItemFont::create(translate(nPath).c_str(), this, menu_selector(Kuiplayerfun::menuTtsCallback));
							//	CCSize _ITenSize = ttsItem->getTextSize();
							//	ttsItem->setTextColor(ccStrtColor);
							//	ttsItem->setFontSizeObj(_fontSize);
							//	/*ttsItem->setPositionX(_ITenSize.width/2);
							//	ttsItem->setPositionY(_fontSize/2);*/

							//	ttsItem->setCustomTag(nItemDwidx);
							//	ttsItem->setTagbyKey(scrSendName);

							//	if (typeName)
							//		ttsItem->setTempString(sendName);

							//	/*CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
							//	selectionMenu->setAnchorPoint(ccp(0,0));
							//	selectionMenu->setContentSize(_ITenSize);*/
							//	RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, Color3B::WHITE, 255, ttsItem);
							//	chatRickText->pushBackElement(_custTomNode);
							//}
							//else
							{
								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath, "%s", _strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
						if (Msg)
							chatRickText->pushBackElement(Msg);
						break;
					}
				}
				else
				{//如果没有找到'>'  就 去掉<c=x
					_strColorContent = nTempContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
					if (!_strColorContent.empty())
					{
						t_sprintf(nPath, "%s", _strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
					break;
				}
			}
			else
			{//没有找到
				if (n)
				{
					nNxetContent_f_f = nTempContent.substr(n, nLength_f);  //剩下的文本
					if (!nNxetContent_f_f.empty())
					{
						// char nPath[__FontSize8];
						t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
						RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
				}
				break;
			}
		} while (1);


		if (!n)
		{//完全没有 颜色代码的 直接增加了
		 //t_sprintf(nPath,"%s",nNxetContent.c_str());
			RichElementText* Msg = RichElementText::create(2, Color3B_DBLUE, 255, translate(contentt).c_str(), _language_FontPath, __FontSize);
			Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);	
			if (Msg)
				chatRickText->pushBackElement(Msg);
		}
		//-------------------------------------------------------------------------------------------判断结束
	}
	chatRickText->adaptRenderers();
	nRenderSize = chatRickText->getRenderSize();
	//chatRickText->setContentSize(nRenderSize);
	//Button* custom_button = Button::create();
	//custom_button->setName("TextButton");
	//custom_button->setItemDwidx(nItemDwidx);
	//custom_button->setItemName(scrSendName);
	//custom_button->loadTextures("ui/textbg.png", "ui/state/life_pk.png","");
	//custom_button->setOpacity(0); //255为完全不透明 0为完全透明
	//custom_button->setAnchorPoint(ccp(0,0));
	//custom_button->setScale9Enabled(true);

	//CCSize nBtnSize;
	//nBtnSize.width = nRenderSize.width - 50;
	//nBtnSize.height= nRenderSize.height;
	//custom_button->setSize(nBtnSize);
	//custom_button->setTitleFontSize(12);

	//custom_button->setTitleText(UTEXT(contentt,1));

	//Layout *custom_item = Layout::create();
	//custom_item->setAnchorPoint(ccp(0, 0));
	//custom_item->setSize(nRenderSize);
	//chatRickText->setPosition(ccp(0,0));//nRenderSize.height-16
	//custom_item->addChild(chatRickText,2,2);
	//一行的就对 多行出现问题 
	//int nRowS = chatRickText->getRenderRows();

	//float offsetY=0.0;

	//if (k)
	//	offsetY = 8;

	//if  (nRowS>1)
	//{
	//	float nh = nRenderSize.height/nRowS; //每行的高度
	//	custom_button->setPosition(ccp(0,chatRickText->getPosition().y-offsetY-(nRowS-1)*nh)); //-3
	//}
	//else
	//    custom_button->setPosition(ccp(0,chatRickText->getPosition().y-offsetY)); //-3

	//custom_item->addChild(custom_button,1,1);


	Layout *custom_item = Layout::create();
	custom_item->setSize(nRenderSize);
	chatRickText->setPosition(ccp(0,0));
	custom_item->addChild(chatRickText,2,2);

	//moi them

		Button* custom_button = Button::create();
		custom_button->setName("TextButton");
		//custom_button->setItemDwidx(nItemDwidx);
		custom_button->setItemName("TextButton");
		custom_button->loadTextures("ui/textbg.png", "ui/state/life_pk.png","");
		custom_button->setOpacity(0); //255为完全不透明 0为完全透明
		custom_button->setAnchorPoint(ccp(0,0));
		custom_button->setScale9Enabled(true);
		CCSize nBtnSize;
		nBtnSize.width = nRenderSize.width - 50;
		nBtnSize.height= nRenderSize.height;
		custom_button->setSize(nBtnSize);
		custom_button->setTitleFontSize(12);

		//一行的就对 多行出现问题 
		int nRowS = chatRickText->getRenderRows();
		if  (nRowS>1)
		{
			float nh = nRenderSize.height/nRowS; //每行的高度
			custom_button->setPosition(ccp(0,chatRickText->getPosition().y-3-(nRowS-1)*nh));
		}
		else
			custom_button->setPosition(ccp(0,chatRickText->getPosition().y-3));

		//开始绑定数据
		//nFindPath[taskIdex]
		if (taskIdex>=0 && taskIdex < MAX_TASK_MESSAGE_MUM)
		     custom_button->setUserData(&nFindPath[taskIdex]);

			custom_item->addChild(custom_button,1,1);

	
	
	//CCLOG("addmsgIntolist: model: %d,taskIdex: %d",model,taskIdex);
	pTaskListView->pushBackCustomItem(custom_item);


	//pTaskListView->pushBackCustomItem(chatRickText);
	//pTaskListView->insertCustomItem(chatRickText,0 /*taskIdex*/);

	//pTaskListView->refreshView();
	//pTaskListView->jumpToBottom();
}

//检测是否存在// 
// Kiểm tra xem nó có tồn tại không
int  Kuitasktrace::checkTaskNo(int taskNo)
{
	_traceTaskNo::iterator it;
	for (it = traceTaskNo.begin(); it != traceTaskNo.end(); it++)
	{
		if (it->second.nTaskNo == taskNo|| it->second.nStateTaskNo == taskNo || it->second.nFinishTaskNo == taskNo)
			return it->second.nTsakIndex; //返回任务的索引 //Trả về chỉ mục của tác vụ
	}

	return 0;
}

//关闭追踪 //Đóng theo dõi
void Kuitasktrace::closeTaskNoTrace(int nTsakIndex)
{
	if (traceTaskNo.count(nTsakIndex))  //已经存在了
	{
		traceTaskNo.erase(nTsakIndex);
		
		//表格的处理 //Xử lý biểu mẫu
		if (pTaskListView)
		{

		}
	}
		
}
//更新追踪 // theo dõi cập nhật
void Kuitasktrace::upTaskdata(int taskNo)
{
	int ntaskIndex = 0;
	if (ntaskIndex = checkTaskNo(taskNo))
	{//如果是存在追踪的 就更新 //Cập nhật nếu có theo dõi
		char nTem[64];
		t_sprintf(nTem, "--updata--:%d %d", ntaskIndex, taskNo);
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(nTem);
	}
}

//开启追踪 //bat theo doi
void Kuitasktrace::openTaskNoTrace(nOpenTaskNo *traceInfo)
{
	if (!traceInfo) return;
    
	if (traceTaskNo.count(traceInfo->nTsakIndex))  //已经存在了//Đã tồn tại
		return;
		
	int nTempIndex = traceInfo->nTsakIndex;
	traceTaskNo[nTempIndex].nFinishTaskNo = traceInfo->nFinishTaskNo;
	traceTaskNo[nTempIndex].nMapIdx           = traceInfo->nMapIdx;
	traceTaskNo[nTempIndex].nStateTaskNo  = traceInfo->nStateTaskNo;
	traceTaskNo[nTempIndex].nTaskNo          = traceInfo->nTaskNo;
	traceTaskNo[nTempIndex].nTsakIndex      = traceInfo->nTsakIndex;
	traceTaskNo[nTempIndex].nXpos              = traceInfo->nXpos;
	traceTaskNo[nTempIndex].nYpos              = traceInfo->nYpos;
	//表格的处理  //Xử lý biểu mẫu
	if (pTaskListView)
	{

	}
}

void Kuitasktrace::addmsgTraceBtnInfo(KTaskPathInfo* pMsg)
{
	if  (!pTaskListView || !pMsg) return;

	int nCurMsgidex=pMsg->nMsgIndex;
	if (nCurMsgidex>-1 && nCurMsgidex < MAX_TASK_MESSAGE_MUM)
	{
		nFindPath[1].nMsgidx=pMsg->nMsgIndex;
		nFindPath[1].nTsakType=pMsg->nTaskType;
		nFindPath[1].nMapIdx=pMsg->nMapIdx;
		nFindPath[1].nXpos=pMsg->nMapXpos;
		nFindPath[1].nYpos=pMsg->nMapYpos;
		nFindPath[1].nFigthModel = pMsg->nFigthModel;
		
 /*       // In ra giá trị để kiểm tra
        char str[256] = { 0 };
        t_sprintf(str,
            "nMsgidx: %d, nTsakType: %d, nMapIdx: %d, nXpos: %d, nYpos: %d, nFigthModel: %d",
            pMsg->nMsgIndex,
            pMsg->nTaskType,
            pMsg->nMapIdx,
            pMsg->nMapXpos,
            pMsg->nMapYpos,
            pMsg->nFigthModel
        );
        CCLOG("Kuitasktrace::addmsgTraceBtnInfo: %s", str);*/
	}
	else
	{
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Task_Data_Error"].c_str()).c_str());
		ccMessageBox_new(str);
	}

}


void Kuitasktrace::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{//"\\Script\\ui\\task\\fresh\\fresh_trace.lua"  "\\Script\\ui\\task\\npcpos.lua"
		//Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Script\\ui\\task\\fresh\\fresh_trace.lua","ShowReducedTaskInfo",10,0,"");
		//Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\FsNewTaskWindow.lua","newtaskrequestinfo",2,0,"") ;
		//CCLOG("GDCNI_TASK_TRACE_TEXT \\Ui\\FsNewTaskWindow.lua");
		if	(__playrSelIndex != -1)
			//Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Script\\ui\\task\\fresh\\fresh_trace.lua","ShowReducedTaskInfo",__playrSelIndex,0,"");
			Player[CLIENT_PLAYER_INDEX].ClientExeItemScript("\\Ui\\FsNewTaskWindow.lua","newtaskmaintrace",__playrSelIndex,0,"") ; 
		
	}
}

void Kuitasktrace::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}