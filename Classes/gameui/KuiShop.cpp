#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiShop.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KNpc.h"
#include "../gamecore/KPlayer.h"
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
#include "../gamecore/KBuySell.h"
#include "../gameui/KuiItemdesc.h" 
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiShop::KuiShop()
{
	isOpen = false;
	m_bScrolling = false;
	pMoneyLabel       = NULL;
	pXuLabel          = NULL;
	red               = NULL;
	m_selItemIndex    = -1;
	m_CurShopIdx  = 0;
	m_nPageCount  = 0;
	m_nObjCount = 0;
	m_pObjsList = NULL;
	m_StartPos.x=0;
	m_StartPos.y=0;
	m_nCurrentCount = 0;
	m_nCurrentPage  = 0;
	ItemNode = NULL;
	pstrEditBox_count = NULL;
	m_descPadIsOpen = false;
}

KuiShop::~KuiShop()
{
	isOpen = false;
	pMoneyLabel  = NULL;
	Clear();
	if (red)
	   red->release();
}

//创建确定弹出框
KuiShop * KuiShop::create(int nshopIdx,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiShop * popLayer = KuiShop::create();
	//popLayer->setTitle(title);
	popLayer->m_CurShopIdx = nshopIdx;
	popLayer->addDialoaData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiShop::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\买卖\\买卖面板.spr");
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
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2-bgCur->getContentSize().width/2,origin.y+visibleSize.height/2+60));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiShop::addDialoaData()
{
	if  (!g_pCoreShell) return;

	//Left=24
	//Top=72
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO,192,0);
	m_StartPos.x =24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =72;//+ITEM_CELL_SIZE/2;

    pMoneyLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	pMoneyLabel->setPosition(ccp(60,128));
	ParentNode_ItemEx->addChild(pMoneyLabel,1);

	pXuLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//Arial
	pXuLabel->setAnchorPoint(ccp(0,0));
	pXuLabel->setPosition(ccp(60,105));
	ParentNode_ItemEx->addChild(pXuLabel,1);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0,0));
	ItemNode->setPosition(ccp(0,0));
	ParentNode_ItemEx->addChild(ItemNode,1);
	UpdateData();	

	//创建一个动作 改变精灵颜色
	red = CCTintBy::create(0.2,0,-255,-255);//持续时间+颜色 
	red->retain();
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiShop::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO,192,0);
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\买卖\\买卖面板买.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_buy_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_buy_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * buyConfirm   = CCMenuItemSprite::create(sprite_buy_normal, sprite_buy_select, this, menu_selector(KuiShop::buyCallBackFunc));
	buyConfirm->setPosition(ccp(-70,1));

	ui::Scale9Sprite *gBg = ui::Scale9Sprite::create("ui/editbg.png");
	pstrEditBox_count = ui::EditBox::create(CCSize(50,24),gBg);
	if (pstrEditBox_count)
	{
		//pEditBox->setContentSize()
		pstrEditBox_count->setFontName(_language_FontPath.c_str());
		pstrEditBox_count->setText("1");
		pstrEditBox_count->setPlaceHolder(translate(strCoreInfo["InputNumber"].c_str()).c_str());
		pstrEditBox_count->setFontColor(Color3B::YELLOW);
		pstrEditBox_count->setFontSize(16);
		pstrEditBox_count->setMaxLength(3);
		pstrEditBox_count->setPosition(ccp(m_size.width/2-10,47));
		pstrEditBox_count->setInputMode(ui::EditBox::InputMode::NUMERIC);
		pstrEditBox_count->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		ParentNode_ItemEx->addChild(pstrEditBox_count);
	}

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\道具\\道具－关闭.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm   = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiShop::closeCallBackFunc));
	closeConfirm->setPosition(ccp(69,1));

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\买卖\\买卖面板－左.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_back_normal = CCSprite::createWithTexture(bgCur);
	//sprite_back_normal->setScaleX(2.0);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_back_select = CCSprite::createWithTexture(bgCur);
	//sprite_back_select->setScaleX(2.0);
	CCMenuItemSprite * backConfirm   = CCMenuItemSprite::create(sprite_back_normal, sprite_back_select, this, menu_selector(KuiShop::backCallBackFunc));
	backConfirm->setPosition(ccp(-50,25));
	backConfirm->setScaleX(3.0);


	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\买卖\\买卖面板－右.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_next_normal = CCSprite::createWithTexture(bgCur);
	//sprite_next_normal->setScaleX(2.0);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_next_select = CCSprite::createWithTexture(bgCur);
	//sprite_next_select->setScaleX(2.0);
	CCMenuItemSprite * nextConfirm   = CCMenuItemSprite::create(sprite_next_normal, sprite_next_select, this, menu_selector(KuiShop::nextCallBackFunc));
	nextConfirm->setPosition(ccp(50,25));
	nextConfirm->setScaleX(3.0);

	CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	CCMenu * menu = CCMenu::create(buyConfirm,closeConfirm,backConfirm,nextConfirm,NULL);
	menu->setPosition(ccp(m_size.width/2,45));//菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里
	if (g_GameWorld)//屏蔽聊天栏的触摸
		g_GameWorld->setchatDelegate(false);
}
//上一页
void KuiShop::backCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{
		m_descPadIsOpen =false;
		ParentNode_ItemEx->removeChildByTag(1001,true);
	}

	int index = m_nCurrentPage - 1;
	if (index<0)
		return;
	SetPage(index);
}
//下一页
void KuiShop::nextCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{
		m_descPadIsOpen =false;
		ParentNode_ItemEx->removeChildByTag(1001,true);
	}

	int index = m_nCurrentPage + 1;
	if (index<0 || index >=m_nPageCount)
		return;

	SetPage(index);

	/*if  (nIndex == (m_nPageCount-1))
			//m_NextBtn.Enable(FALSE);
		else if  (nIndex <= 0 )
		{
			//m_PreBtn.Enable(FALSE);
		}
		else if  (nIndex > 0 && nIndex < (m_nPageCount-1))
		{
			//m_PreBtn.Enable(TRUE);
			//m_NextBtn.Enable(TRUE);
		}*/

}
//执行上层对象的回调函数，关闭弹出框
void KuiShop::buyCallBackFunc(CCObject * pSender)
{
	char str[128] = { 0 };

	if  (m_selItemIndex<0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	//检测购买的数量
	int  nCount =1;
	char nTempStr[32];
	if (pstrEditBox_count)
	{
		std::string nTempString = pstrEditBox_count->getText();
		if (nTempString.empty())
			nTempString = "1";
		//检测字符串的
		//开始检测字符的合法性
		std::string strcheck ="1";
		strcheck +=nTempString;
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
		t_sprintf(nTempStr, "%s", pstrEditBox_count->getText());
		nCount = g_Atoui(nTempStr);
	}
	if  (nCount<=0)
		nCount = 1;

	if  (nCount>150)
	{
		nCount = 150;
		pstrEditBox_count->setText("150");
	}

	KUiDraggedObject* pItem  = (KUiDraggedObject*)&m_pObjsList[m_selItemIndex];
	if (pItem)
	{
		KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre    = pItem->uGenre;
		Obj.Obj.uId       = pItem->uId;
		Obj.Region.h      = pItem->DataX;
		Obj.Region.v      = pItem->DataY;
		Obj.Region.Width  = pItem->DataW;
		Obj.Region.Height = pItem->DataH;
		Obj.eContainer    = UOC_NPC_SHOP;
		if  (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_TRADE_NPC_BUY,(unsigned long)(&Obj),nCount);
	}
}

void KuiShop::closeCallBackFunc(CCObject * pSender)
{
	CCNode * node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}

	this->removeFromParent();
}

//关闭弹出框
void KuiShop::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuiShop::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void KuiShop::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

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

	m_origin     = ParentNode_ItemEx->getPosition();
	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void KuiShop::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

//触摸函数onTouchBegan，返回true
bool KuiShop::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/,m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	//ccMessageBox_new("tset","tset",true);
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	bool isThis=false;
	for (int i = 0; i < m_nCurrentCount; ++i)
	{
		if (m_ItemIndex[i]>=0)
		{
			 int nidx     = m_pObjsList[m_ItemIndex[i]].Obj.uId;
			 int nIndex   = BuySell.GetItemIndex(m_CurShopIdx,nidx);
			 char nItemKey[32];
			 ZeroMemory(&nItemKey,sizeof(nItemKey));
			 t_sprintf(nItemKey,"item_%u",nIndex+1);
			 std::string nKey =nItemKey;
			 CCSprite *nItemSpr = (CCSprite *)ItemNode->getChildByTagKey(nKey);
			 t_sprintf(nItemKey,"color_%d",nIndex+1);
			 nKey =nItemKey;
			 CCLayerColor *ncolorlable = (CCLayerColor *)ItemNode->getChildByTagKey(nKey);
			 if  (nItemSpr && ncolorlable)
			 {
				 if (getRect(ncolorlable,i+1).containsPoint(location))
				 {//点中了
					 //restartAction();
					 nItemSpr->runAction(red);  
					 m_selItemIndex = m_ItemIndex[i];
					 KUiItemdObject second;
					 second.uId    = m_pObjsList[m_ItemIndex[i]].Obj.uId;
					 second.uGenre = UOC_NPC_SHOP;
					 second.nRect  = getRect(ncolorlable,0);
					 second.DataW  = nItemSpr ->getContentSize().width;
					 second.DataH  = nItemSpr ->getContentSize().height;
					// CCLayer * sDescLayer = KuiItemdesc::create("",second,this,callfuncN_selector(KuiShop::closedescPadCallback));
					 CCLayer * sDescLayer = KuiItemdesc::create(m_CurShopIdx,second,this,callfuncN_selector(KuiShop::closedescPadCallback));
					 m_descPadIsOpen = true;
					 isThis = true;
					 this->addChild(sDescLayer,2,1001);
				 }
				 else
				 {
					 if (!isThis)
						 m_selItemIndex = -1;
					 nItemSpr->setColor(Color3B::WHITE);           //默认颜色
				 }
			 }
		}
	}
	return true;
}

void KuiShop::closedescPadCallback(CCNode *pNode)
{
	m_descPadIsOpen = false;
}

void KuiShop::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
	   /* m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
		m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
		char nPointCount[32];
	   if (pMoneyLabel)
	   {
		   t_sprintf(nPointCount,"%d",m_nMoney);
		  // pSkillPointLabel->setColor(ccWit)
		   pMoneyLabel->setString(nPointCount);
	   }
	   if  (pXuLabel)
	   {
		   t_sprintf(nPointCount,"%d",m_nXu);
		   // pSkillPointLabel->setColor(ccWit)
		   pXuLabel->setString(nPointCount);
	   }*/
	}
}

void KuiShop::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}
void KuiShop::Clear()
{
	m_nObjCount  = 0;
	m_nPageCount = 0;

	if (m_pObjsList)
	{
		free(m_pObjsList);
		m_pObjsList = NULL;
	}
}


//增加物品
int KuiShop::AddObject(KUiDraggedObject* pObject, int nCount)
{
	if (!pObject) return false;


	for (int i = 0; i < nCount; ++i)
	{
		    int nIndex   = BuySell.GetItemIndex(m_CurShopIdx,pObject->uId);
		    KItem* pItem = BuySell.GetItemidx(nIndex);

			if (pItem==NULL) return false;

			if (!pItem->GetIsSHow()) //如果是不显示的
			{
				int _npcLevel = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Level;
				bool isShow = false;
				int _Genre = pItem->GetGenre();
				int _Detail = pItem->GetDetailType();
				int _Particular = pItem->GetParticular();

				if (_npcLevel >= 120 && _npcLevel < 150)
				{//显示 120技能书 和 大剩
					if (_Genre == item_mine &&  _Detail == 1 && (_Particular == 1127 || _Particular == 1642))
						isShow = true; //设置显示 120技能和大剩

				}
				else if (_npcLevel >= 150)
				{//显示 120技能书 和 大剩 150技能书 和 大剩
					if (_Genre == item_mine &&  _Detail == 1 && (_Particular == 1127 || _Particular == 1642 || _Particular == 1644 || _Particular == 1645))
						isShow = true; //设置显示 120技能和大剩 150技能和大剩
				}

				if (!isShow && !Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_isGm)
					continue;
			}

			KUiDraggedObject no;
			no.uGenre = pObject->uGenre;
			no.uId    = pObject->uId;       
			no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY  = pObject->DataY;     //包袱中的起点Y位置
			no.DataW  = pObject->DataW;     //物品的高度(占用了多少个格子)
			no.DataH  = pObject->DataH;     //物品的宽度(占用了多少个格子)
			if (pItem)
			{
				/*m_ItemData[i].uGenre = pObjs[i].Obj.uGenre;
				m_ItemData[i].uId    = pObjs[i].Obj.uId;
				m_ItemData[i].nindex = i;
				m_ItemData[i].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
				m_ItemData[i].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
				m_ItemData[i].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
				m_ItemData[i].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
				m_ItemData[i].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带
				*/
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
				if  (pItem->GetImagePath())
					t_sprintf(nItemSprPath, "%s", pItem->GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if  (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,pItem->GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth,m_nHeight,nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur==NULL)
						return false;
					char nItemKey[32];
					ZeroMemory(&nItemKey,sizeof(nItemKey));
					t_sprintf(nItemKey,"item_%u",nIndex+1);
					std::string nKey =nItemKey;
					CCSprite *nItemSpr = (CCSprite *)ItemNode->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						//nItemSpr->setAnchorPoint(ccp(0,0));
						nItemSpr->setTagbyKey(nKey);
						ItemNode->addChild(nItemSpr,1);

						if  (pItem->GetGenre()!=item_equip && pItem->IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack,"%d",pItem->GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0,0));
							stuckCountlabel->setPosition(ccp(0,0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel,1);
						}
					}
					//开始填充书库
					/*m_ItemData[nKey].uGenre = pObject->uGenre;
					m_ItemData[nKey].uId    = pObject->uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nKey].DataY  = pObject->DataY;     //包袱中的起点Y位置
					m_ItemData[nKey].DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
					m_ItemData[nKey].DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带
					*/
					ccColor4B color = ccc4(0, 93, 57, 120);//
					t_sprintf(nItemKey,"color_%d",nIndex+1);
					//strcat(nItemKey,"_color");
					nKey =nItemKey;
					CCLayerColor *bgcolorLayer = (CCLayerColor *)ItemNode->getChildByTagKey(nKey);
					if (!bgcolorLayer)
					{
						bgcolorLayer = CCLayerColor::create(color);//颜色层
					    //bgcolorLayer->setPosition(CCPointMake(0,0));
						bgcolorLayer->setAnchorPoint(ccp(0,0));
						CCSize bgsize;
						bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
						bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
					    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
						bgcolorLayer->setTagbyKey(nKey);
						ItemNode->addChild(bgcolorLayer,0);
					}

					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					
					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
					//颜色层
					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId    = no.uId;
					Obj.Region.h   = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_NPC_SHOP;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
					//if (eProp == IIEP_NORMAL) //可用
					//else 
					if (eProp == IIEP_NOT_USEABLE)  //不可用
					{
						ccColor3B color_ = ccc3(97, 2, 0);
						bgcolorLayer->setColor(color_);
					}
					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
				}
			}
	}
	return true;
}
void KuiShop::SetPage(int nIndex)
{
	if  (ItemNode)
		ParentNode_ItemEx->removeChild(ItemNode,true);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0,0));
	ItemNode->setPosition(ccp(0,0));
	ParentNode_ItemEx->addChild(ItemNode,1);

	if (nIndex >= 0 && nIndex < m_nPageCount && m_pObjsList)
	{
		//m_ItemsBox.Clear();
		int nTempCount=0;
		int i;
		for (i = 0; i < PAGE_MAX_COUNT_ITEM; i++)
		{//
			m_ItemIndex[i]=-1;
		}

		for (i = 0; i < m_nObjCount; i++)
		{//开始增加物品
			if (m_pObjsList[i].nContainer == nIndex)  //第几页的物品
			{
				AddObject((KUiDraggedObject*)&m_pObjsList[i], 1);
				m_ItemIndex[nTempCount] = i; //每页保存的索引
				nTempCount++;
			}
			//	m_ItemsBox.AddObject((KUiDraggedObject*)&m_pObjsList[i], 1);
		}
		m_nCurrentCount = nTempCount;
		m_nCurrentPage  = nIndex;                      //当前页
		//char nPages[16]={0};
		//t_sprintf(nPages,"%d/%d",m_nCurrentPage+1,m_nPageCount);
		//m_CurPageText.SetText(nPages);

		/*if  (nIndex == (m_nPageCount-1))
			//m_NextBtn.Enable(FALSE);
		else if  (nIndex <= 0 )
		{
			//m_PreBtn.Enable(FALSE);
		}
		else if  (nIndex > 0 && nIndex < (m_nPageCount-1))
		{
			//m_PreBtn.Enable(TRUE);
			//m_NextBtn.Enable(TRUE);
		}*/
	}
}
void KuiShop::UpdateData()
{
	Clear();
	m_nObjCount = g_pCoreShell->GetDataNpcShop(m_CurShopIdx, 0, 0);
	if (m_nObjCount == 0)
		return;

	if (m_pObjsList = (KUiObjAtContRegion*)malloc(sizeof(KUiObjAtContRegion) * m_nObjCount))
	{
		g_pCoreShell->GetDataNpcShop(m_CurShopIdx, (unsigned long)m_pObjsList, m_nObjCount);//单线程执行，nCount值不变
		m_nPageCount = m_pObjsList[m_nObjCount - 1].nContainer + 1;
		SetPage(0);
		if (m_nPageCount > 1)
		{
			//m_PreBtn.Enable(TRUE);
			//m_NextBtn.Enable(TRUE);
		}
		//char msg[64];
		//t_sprintf(msg,"数量:%d,页:%d,%d",m_nObjCount,m_nPageCount,m_CurShopIdx);
		//ccMessageBox_new(msg,"商店");
	}
	else
		m_nObjCount = 0; 
}