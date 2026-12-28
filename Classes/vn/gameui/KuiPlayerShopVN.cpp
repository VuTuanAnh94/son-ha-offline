#include "KuiPlayerShopVN.h"
#include "gamecore/CoreShell.h"
#include "gamecore/KItem.h"

#include "vn/gameui/KuiItemdescVN.h"

extern iCoreShell* g_pCoreShell;
#include <list>

KuiPlayerShopVN* KuiPlayerShopVN::create(KUiPlayerItem* pDest, CCObject* callbackListener, SEL_CallFuncN callfun)
{
    CCLOG("KuiPlayerShopVN Name: %s", pDest->Name);
    CCLOG("KuiPlayerShopVN uId: %u", pDest->uId);
    CCLOG("KuiPlayerShopVN nIndex: %d", pDest->nIndex);
    CCLOG("KuiPlayerShopVN nData: %d", pDest->nData);
    CCLOG("KuiPlayerShopVN BZname: %s", pDest->BZname);
    CCLOG("KuiPlayerShopVN nShopType: %d", pDest->nShopType);
    CCLOG("KuiPlayerShopVN nApplyStartPos: %d", pDest->nApplyStartPos);
	KuiPlayerShopVN* popLayer = KuiPlayerShopVN::create();
	popLayer->m_Dest = *pDest;
	popLayer->addDialoaData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiPlayerShopVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	//添加模态背景
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\trade\\shopbox.spr");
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
	spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne);
	return true;
}

void KuiPlayerShopVN::addDialoaData()
{
	if (!g_pCoreShell) return;
    g_GameWorld->mViewPlayerShop = 1;
    CCLOG("KuiPlayerShopVN 58 m_Dest.Name: %s-mViewPlayerShop: %d", m_Dest.Name, g_GameWorld->mViewPlayerShop);
    CCLOG("uId 59: %u", m_Dest.uId);
	m_StartPos.x = 24;
	m_StartPos.y = 75;

	m_ItemSize = Size(ITEM_CELL_SIZE, ITEM_CELL_SIZE);
    CCLOG("_language_FontPath: %s", _language_FontPath.c_str());
	pNameLabel = LabelTTF::create(translate(strCoreInfo["Label_PlayerName"].c_str()).c_str(), _language_FontPath, 14);//Arial
	pNameLabel->setAnchorPoint(ccp(0, 0));
	pNameLabel->setPosition(ccp(54, m_size.height - 62));
	pNameLabel->setColor(Color3B::YELLOW);
	ParentNode_ItemEx->addChild(pNameLabel, 1);
	pNameLabel->setString(translate(U2V(m_Dest.Name).c_str()).c_str());

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0, 0));
	ItemNode->setPosition(ccp(0, 0));
	ParentNode_ItemEx->addChild(ItemNode, 1);
	UpdateItem();
}

void KuiPlayerShopVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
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
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiPlayerShopVN::closeCallBackFunc));

	CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	CCMenu* menu = CCMenu::create(closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 15));
	ParentNode_ItemEx->addChild(menu);
	if (g_GameWorld)
    {
        
        g_GameWorld->setchatDelegate(false);
    }
		
}

bool KuiPlayerShopVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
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

						CCLayer* sDescLayer = KuiItemdescVN::create(second, this, callfuncN_selector(KuiPlayerShopVN::closedescPadCallback), ITEM_DESC_TPEY_SHOWMONEY, m_Dest.uId);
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

int KuiPlayerShopVN::AddObject(KUiDraggedObject* pObject, int nCount)
{
	if (!pObject) return false;
    CCLOG("KuiPlayerShopVN 180 nCount: %d", nCount);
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
        CCLOG("KuiPlayerShopVN 192 nIndex: %d-%d-%d-%d", no.uId, no.uGenre, no.DataX, no.DataY);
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

					ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiPlayerShopVN::layerCallBakc));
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

void KuiPlayerShopVN::UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer, KUiDraggedObject no)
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

void KuiPlayerShopVN::closeCallBackFunc(CCObject* pSender)
{

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM_END, 0, 0);

	CCNode* node = dynamic_cast<CCNode*>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	if (g_GameWorld)
		g_GameWorld->setchatDelegate(true);

    g_GameWorld->mViewPlayerShop = false;
	this->removeFromParent();
}

//关闭弹出框
void KuiPlayerShopVN::closePopLayer(CCObject* pSender)
{
	CCNode* node = dynamic_cast<CCNode*>(pSender);
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	if (g_GameWorld)
		g_GameWorld->setchatDelegate(true);

	this->removeFromParent();
}
