#include "../engine/KbugInfo.h"
#include "../engine/CXmlStream.h"
#include "KuiPlayerShop.h"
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
#include "../gamecore/KBuySell.h"
#include "../vn/gameui/KuiItemdescVN.h" 
#include "../gameui/KuiEffect.h" 

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiPlayerShop::KuiPlayerShop()
{
	isOpen = false;
	pNameLabel       = NULL;
	colorLayer        = NULL;
	m_nMark           = 0;
	m_selItemIndex    = -1;
	m_nPageCount  = 0;
	m_nObjCount = 0;
	m_pObjsList = NULL;
	m_StartPos.x=0;
	m_StartPos.y=0;
	m_nCurrentCount = 0;
	m_nCurrentPage  = 0;
	ItemNode = NULL;
	m_descPadIsOpen = false;
}

KuiPlayerShop::~KuiPlayerShop()
{
	if  (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM_END,0, 0);

	isOpen = false;
	colorLayer   = NULL;
	Clear();
}

//创建确定弹出框
KuiPlayerShop * KuiPlayerShop::create(KUiPlayerItem* pDest,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiPlayerShop * popLayer = KuiPlayerShop::create();
	popLayer->m_Dest = *pDest;
	popLayer->addDialoaData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiPlayerShop::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	//添加模态背景
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\ui\\trade\\shopbox.spr");
	t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiPlayerShop\\UiPlayerShop.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(winSize.width / 2 - 270, winSize.height / 2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne);
	return true;
} 

void KuiPlayerShop::addDialoaData()
{
	if  (!g_pCoreShell) return;

	//Left=24
	//Top=72
	if (!g_pCoreShell) return;
    g_GameWorld->mViewPlayerShop = true;
	m_StartPos.x = 31.5;
	m_StartPos.y = 95;
 
	m_ItemSize = Size(ITEM_CELL_SIZE, ITEM_CELL_SIZE);
    CCLOG("_language_FontPath: %s", _language_FontPath.c_str());
	pNameLabel = LabelTTF::create(translate(strCoreInfo["Label_PlayerName"].c_str()).c_str(), _language_FontPath, 16);//Arial
	pNameLabel->setAnchorPoint(ccp(0, 0));
	pNameLabel->setPosition(ccp(180, m_size.height - 77));
	pNameLabel->setColor(Color3B::YELLOW);
	pNameLabel->enableStroke(ccColor3B::BLACK, 2);	
	pNameLabel->setAnchorPoint(ccp(0.5, 0));
	ParentNode_ItemEx->addChild(pNameLabel, 1);
	pNameLabel->setString(translate(U2V(m_Dest.Name).c_str()).c_str());

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0, 0));
	ItemNode->setPosition(ccp(0, 0));
	ParentNode_ItemEx->addChild(ItemNode, 1);
	UpdateItem();
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiPlayerShop::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\item\\btn_close_big.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiPlayerShop::closeCallBackFunc));

	CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	CCMenu* menu = CCMenu::create(closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 20));
	ParentNode_ItemEx->addChild(menu);
	//if (g_GameWorld)
    //    g_GameWorld->setchatDelegate(false);
}
//上一页
void KuiPlayerShop::backCallBackFunc(CCObject * pSender)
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
void KuiPlayerShop::nextCallBackFunc(CCObject * pSender)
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
}
//执行上层对象的回调函数，关闭弹出框
void KuiPlayerShop::buyCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	if  (m_selItemIndex<0)
	{
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str);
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

	//检测购买的数量
	int  nCount =1;
	
	KUiDraggedObject* pItem  = (KUiDraggedObject*)&m_pObjsList[m_selItemIndex];
	if (pItem)
	{   
		m_nMark = 1;
		KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre    = pItem->uGenre;
		Obj.Obj.uId       = pItem->uId;
		Obj.Region.h      = pItem->DataX;
		Obj.Region.v      = pItem->DataY;
		Obj.Region.Width  = pItem->DataW;
		Obj.Region.Height = pItem->DataH;
		Obj.eContainer    = UOC_NPC_SHOP;
		m_selItemIndex=-1;
		if  (g_pCoreShell)
			//g_pCoreShell->OperationRequest(GOI_TRADE_NPC_BUY,(unsigned long)(&Obj),nCount);
		//直接购买
		    g_pCoreShell->OperationRequest(GOI_TRADE_PLAYER_BUY,(unsigned long)(&Obj),m_Dest.uId);

		m_nMark = 0;
	}
}

//关闭弹出框
//CCRect KuiPlayerShop::getRect(CCNode* pNode,int i)
//{
//	CCRect  rc;
//	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
//	//visibleSize
//	rc.size       = pNode->getContentSize();
//
//	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
//	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
//	
//	return rc;
//}

CCRect KuiPlayerShop::getRect(KuiEffect* pNode)
{
	//m_origin 背景的相对整个屏幕的开始位置
	CCRect  rc;
	if (!pNode)  return rc;

	rc.origin = pNode->getDialogPosition();                //这个因该是图内偏移
	rc.size   = pNode->getDialogSize();                    //这个物品的宽度和高度
	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //起点最左边
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiPlayerShop::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint location = pTouch->getLocation();
	bool isThis = false;
	KuiEffect* ncolorlable = NULL;
	CCSprite* nItemSpr = NULL;
	for (int i = 0; i < m_nCurrentCount; ++i)
	{
		if (m_ItemIndex[i] >= 0)
		{
			int nIndex = m_pObjsList[m_ItemIndex[i]].Obj.uId;
			char nItemKey[64];
			ZeroMemory(&nItemKey, sizeof(nItemKey));
			t_sprintf(nItemKey, "item_%u", nIndex + 1);
			std::string nKey = nItemKey;
			nItemSpr = (CCSprite*)ItemNode->getChildByTagKey(nKey);
			t_sprintf(nItemKey, "color_%d", nIndex + 1);
			nKey = nItemKey;

			ncolorlable = (KuiEffect*)ItemNode->getChildByTagKey(nKey);
			if (nItemSpr && ncolorlable)
			{
				if (getRect(ncolorlable).containsPoint(location))
				{//点中了
					nItemSpr->setColor(Color3B::RED);
					m_selItemIndex = m_ItemIndex[i];

					KUiDraggedObject* pItem = (KUiDraggedObject*)&m_pObjsList[m_selItemIndex];
					if (pItem)
					{
						KUiItemdObject second;
						second.uId = m_pObjsList[m_ItemIndex[i]].Obj.uId;
						second.uGenre = pItem->uGenre;
						second.nRect = getRect(ncolorlable);
						second.DataH = pItem->DataH;
						second.DataW = pItem->DataW;
						second.DataX = pItem->DataX;
						second.DataY = pItem->DataY;
						second.nGenkind = UOC_NPC_SHOP;

						CCLayer* sDescLayer = KuiItemdescVN::create(second, this, callfuncN_selector(KuiPlayerShop::closedescPadCallback), ITEM_DESC_TPEY_SHOWMONEY, m_Dest.uId);
						m_descPadIsOpen = true;
						isThis = true;
						this->addChild(sDescLayer, 2, 1001);

					}
				}
				else
				{
					if (!isThis)
						m_selItemIndex = -1;
					if (nItemSpr)
						nItemSpr->setColor(Color3B::WHITE);
				}
			}
		}
	}
	return true;
}

void KuiPlayerShop::closedescPadCallback(CCNode *pNode)
{
	m_descPadIsOpen = false;
}

int KuiPlayerShop::AddObject(KUiDraggedObject* pObject, int nCount)
{
	if (!pObject) return false;
    CCLOG("KuiPlayerShop 180 nCount: %d", nCount);
	for (int i = 0; i < nCount; ++i)
	{
		int nIndex = pObject->uId;//39 id 211
		KUiDraggedObject no;
        no.uGenre = pObject->uGenre;//5
        no.uId = pObject->uId;//1
        no.DataX = pObject->DataX;
        no.DataY = pObject->DataY;
		no.DataW = pObject->DataW;
		no.DataH = pObject->DataH;
        CCLOG("KuiPlayerShop 192 nIndex: %d-%d-%d-%d", no.uId, no.uGenre, no.DataX, no.DataY);
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
			if (Item[nIndex].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[nIndex].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if (nItemSprPath[0])
			{
				g_StrLower(nItemSprPath);
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return false;
				char nItemKey[64];
				ZeroMemory(&nItemKey, sizeof(nItemKey));
				t_sprintf(nItemKey, "item_%u", nIndex + 1);
				std::string nKey = nItemKey;
				CCSprite* nItemSpr = (CCSprite*)ItemNode->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					nItemSpr->setTagbyKey(nKey);
					ItemNode->addChild(nItemSpr, 1);

					if (Item[nIndex].GetGenre() != item_equip && Item[nIndex].IsStack())
					{//不是装备 可叠加物品
						char stack[32];
						t_sprintf(stack, "%d", Item[nIndex].GetStackNum());
						LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
						stuckCountlabel->setColor(Color3B::YELLOW);
						stuckCountlabel->setAnchorPoint(ccp(0, 0));
						stuckCountlabel->setPosition(ccp(15, -10));
						stuckCountlabel->setTagbyKey("stack");
						nItemSpr->addChild(stuckCountlabel, 1);
					}
				}
				else
				{
					LabelTTF* stuckCountlabel = (LabelTTF*)nItemSpr->getChildByTagKey("stack");
					if (stuckCountlabel)
					{
						char nCount[64];
						t_sprintf(nCount, "%d", Item[pObject->uId].GetStackNum());
						stuckCountlabel->setString(nCount);
					}
				}

				ccColor4B color = ccc4(112, 128, 144, 150);// //112, 128, 144
				t_sprintf(nItemKey, "color_%d", nIndex + 1);
				std::string nColorKey = nItemKey;


				KuiEffect* ncolorLayer = (KuiEffect*)ItemNode->getChildByTagKey(nColorKey);
				if (!ncolorLayer)
				{
					CCSize _ccSize = CCSizeMake(no.DataW * ITEM_CELL_SIZE - 2, no.DataH * ITEM_CELL_SIZE - 2);
					ccColor4B _ccColor = ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
					CCSize _ccPointOffset = CCSizeMake(0, 0);

					int nTempColor = 0;
					if (Item[nIndex].GetGenre() == item_equip)
					{
						if (Item[nIndex].GetGoldId() > 0)
						{
							if (Item[nIndex].IsPlatina())
								nTempColor = 3;//白金
							else
								nTempColor = 2;//黄金
						}
						if (Item[nIndex].IsPurple()) //紫装
							nTempColor = 1;
					}

					ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerShop::layerCallBakc));
					ncolorLayer->setTagbyKey(nColorKey);
					ncolorLayer->setAnchorPoint(ccp(0, 0));

					/*if (nIsLock)
						ItemNode->addChild(ncolorLayer, 1);
					else*/
					ItemNode->addChild(ncolorLayer, 0);
				}

				UpdateItemImage(nItemSpr, ncolorLayer, no);

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId = no.uId;
				Obj.Region.h = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_NPC_SHOP;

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

void KuiPlayerShop::UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer, KUiDraggedObject no)
{
	Size n_TempS = nItemSpr->getContentSize();

	if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
	{
		if (n_TempS.height > 50)
			if (n_TempS.width < 30)
				nItemSpr->setContentSize(Size(m_ItemSize.width - 20, m_ItemSize.height));
			else if (n_TempS.width < 50)
				nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
			else
				nItemSpr->setContentSize(Size(m_ItemSize.width - 5, m_ItemSize.height));
		else
			nItemSpr->setContentSize(m_ItemSize);
	}

	int nCurX = m_StartPos.x + no.DataX * ITEM_CELL_SIZE + (no.DataX * space) + no.DataW * ITEM_CELL_SIZE / 2;
	int nCurY = m_StartPos.y + no.DataY * ITEM_CELL_SIZE + (no.DataY * space) + no.DataH * ITEM_CELL_SIZE / 2;

	nItemSpr->setPosition(ccp(nCurX, m_size.height - nCurY));

	//颜色层
	nCurX = m_StartPos.x + no.DataX * ITEM_CELL_SIZE + 1 + (no.DataX * space);
	nCurY = m_StartPos.y + no.DataY * ITEM_CELL_SIZE + no.DataH * ITEM_CELL_SIZE - 1 + (no.DataY * space);
	ncolorLayer->setDialogPosition(ccp(nCurX, m_size.height - nCurY));
}

void KuiPlayerShop::closeCallBackFunc(CCObject* pSender)
{

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM_END, 0, 0);

	CCNode* node = dynamic_cast<CCNode*>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	//if (g_GameWorld)
	//	g_GameWorld->setchatDelegate(true);

    g_GameWorld->mViewPlayerShop = false;
	this->removeFromParent();
}

//关闭弹出框
void KuiPlayerShop::closePopLayer(CCObject* pSender)
{
	CCNode* node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	//if (g_GameWorld)
	//	g_GameWorld->setchatDelegate(true);

	this->removeFromParent();
}


void  KuiPlayerShop::layerCallBakc(CCNode *pNode)
{

}

void KuiPlayerShop::SetPage(int nIndex)
{
	if  (ItemNode)
		ParentNode_ItemEx->removeChild(ItemNode,true);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0,0));
	ItemNode->setPosition(ccp(0,0));
	ParentNode_ItemEx->addChild(ItemNode,1);

	if (nIndex >= 0 && nIndex < m_nPageCount && m_pObjsList)
	{
		int nTempCount=0;
		int i;
		for (i = 0; i < PAGE_MAX_COUNT_ITEM; i++)
			m_ItemIndex[i]=-1;

		for (i = 0; i < m_nObjCount; i++)
		{//开始增加物品
			if (m_pObjsList[i].nContainer == nIndex)  //第几页的物品
			{
				AddObject((KUiDraggedObject*)&m_pObjsList[i], 1);
				m_ItemIndex[nTempCount] = i; //每页保存的索引
				nTempCount++;
			}
		}
		m_nCurrentCount = nTempCount;
		m_nCurrentPage  = nIndex;                      //当前页
	}
}

void KuiPlayerShop::UpdateData(KUiPlayerItem* pDest)
{
	m_Dest = *pDest;
	UpdateItem();
}

void KuiPlayerShop::UpdateItem()
{
	Clear();
    CCLOG("KuiPlayerShop 614 UpdateItem");
	if  (ItemNode)
		ParentNode_ItemEx->removeChild(ItemNode,true);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0,0));
	ItemNode->setPosition(ccp(0,0));
	ParentNode_ItemEx->addChild(ItemNode,1);
    CCLOG("m_Dest.uId: %d-GDI_TRADE_PLAYER_ITEM: %d-nIndex: %d", m_Dest.uId, GDI_TRADE_PLAYER_ITEM, m_Dest.nIndex);
    //m_nObjCount luon luon la 0 nen ko lay dc object
    //m_nObjCount = g_pCoreShell->GetGameData(GDI_TRADE_PLAYER_ITEM, 0, 0);//m_Dest.uId
    //m_nObjCount = g_GameWorld->m_nPlayerShopObjCount;
    //char nItemSprPath[32];
    //t_sprintf(nItemSprPath, "m_nObjCount: %d", m_nObjCount);
    //ccMessageBox_new(nItemSprPath);
	m_nObjCount = g_pCoreShell->GetGameData(GDI_TRADE_PLAYER_ITEM,0,0);
    CCLOG("m_nObjCount: %d-GDI_TRADE_PLAYER_ITEM: %d", m_nObjCount, GDI_TRADE_PLAYER_ITEM);//52
	if (m_nObjCount <= 0)
        return;
		
    //chuyen doi cach show qua day
    //lay nut them vao o giao dich them vat pham show ra o cho nay
    
	if (m_pObjsList = (KUiObjAtContRegion*)malloc(sizeof(KUiObjAtContRegion) * m_nObjCount))
	{
        //ccMessageBox_new("m_pObjsList 652");
		g_pCoreShell->GetGameData(GDI_TRADE_PLAYER_ITEM, (unsigned long)m_pObjsList, m_nObjCount);//单线程执行，nCount值不变 
        
		int nTempCount=0,i;
		for (i = 0; i < PAGE_MAX_COUNT_ITEM; i++)//60
			m_ItemIndex[i]=-1;

        CCLOG("m_nObjCount: %d-GDI_TRADE_PLAYER_ITEM: %d", m_nObjCount, GDI_TRADE_PLAYER_ITEM);
        //van lay 3 object ko sao ca
		for (i = 0; i < m_nObjCount; i++)
		{//容器增加物品
			AddObject((KUiDraggedObject*)&m_pObjsList[i], 1);
			m_ItemIndex[nTempCount] = i; //每页保存的索引
			nTempCount++;
		}
		m_nCurrentCount = nTempCount;
	}
}

void KuiPlayerShop::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
		if (!m_nMark && m_pObjsList)
		{//无限循环获取摆摊的数量
			//g_pCoreShell->GetGameData(GDI_TRADE_PLAYER_ITEM_COUNT,m_Dest.uId,0);  //获取摆摊者的物品数量
		}
	}
}

void KuiPlayerShop::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}

void KuiPlayerShop::Clear()
{
	m_nObjCount  = 0;
	m_nPageCount = 0;

	if (m_pObjsList)
	{
		free(m_pObjsList);
		m_pObjsList = NULL;
	}
}