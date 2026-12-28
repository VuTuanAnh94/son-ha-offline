#include <vn/gameui/KuiItemImmediaBoxVN.h>
#include <gamecore/KCore.h>
#include <gamecore/KItem.h>
#include <gamecore/KPlayer.h>
#include <gamecore/CoreShell.h>

extern iCoreShell* g_pCoreShell;

USING_NS_CC;

bool KuiItemImmediaBoxVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0, 0, 0, 0);
	CCLayerColor* colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setContentSize(CCSizeMake(61, 187));//设置和窗口的大小
	colorLayer->setPosition(origin.x + visibleSize.width - 105, (origin.y + visibleSize.height) / 2 - 80);
	ParentNode_ItemEx = colorLayer;
	this->addChild(colorLayer);

	//获得背景图片的大小
	m_size = ParentNode_ItemEx->getContentSize();
	m_origin_bak = m_origin = ParentNode_ItemEx->getPosition();
	//开启触摸响应
	this->setTouchEnabled(true);
	//this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

KuiItemImmediaBoxVN* KuiItemImmediaBoxVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiItemImmediaBoxVN* popLayer = KuiItemImmediaBoxVN::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

void KuiItemImmediaBoxVN::addDialogData()
{
	CCSpriteFrame* pimidspr_bg1 = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName("KgameWorld/immediacybox.png");
	imidspr_bg1 = CCSprite::createWithSpriteFrame(pimidspr_bg1);
	//imidspr_bg1 = CCSprite::create("ui/state/immediacybox.png");
	CCSize nItEmBoxSize_1 = imidspr_bg1->getContentSize();
	imidspr_bg1->setPosition(ccp(m_size.width - nItEmBoxSize_1.width * 0.5, m_size.height / 2));   //重左下角开始移动
	ParentNode_ItemEx->addChild(imidspr_bg1);

	ImmediaMenu_1 = CCMenu::create(NULL);
	ImmediaMenu_1->setPosition(ccp(0, 0));
	ImmediaMenu_1->setAnchorPoint(ccp(0, 0));
	imidspr_bg1->addChild(ImmediaMenu_1, 0);
}
void KuiItemImmediaBoxVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
}
void  KuiItemImmediaBoxVN::HoldObject_(int nType, int nBoxIndex, unsigned long nameID, bool isAdd)
{
	if (!ParentNode_ItemEx) return;

	if (!imidspr_bg1) return;//|| !tempSpr_2

	char nKey[64];
	t_sprintf(nKey, "immed_%d", nBoxIndex + 1);
	std::string ntempKey = nKey;
	t_sprintf(nKey, "color_%d", nBoxIndex + 1);
	std::string ncolorKey = nKey;
	t_sprintf(nKey, "stack_%d", nBoxIndex + 1);
	std::string nstackKey = nKey;
	if (!isAdd)
	{//删除
		if (nBoxIndex >= 0 && nBoxIndex <= 2) //012
		{
			ImmediaMenu_1->removeChildByTag(nBoxIndex + 1, true);
			ImmediaMenu_1->removeChildByTagKey(ncolorKey, true);
		}
		return;
	}
	if (nameID == 0)
		return; // || nameID>=MAX_ITEM

	//if (nItemidx <= 0 || nItemidx >= MAX_ITEM) return;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));

	/*if (Item[nItemidx].GetImagePath())
		t_sprintf(nSprName, "%s", Item[nItemidx].GetImagePath());
	else
		t_sprintf(nSprName, "%s", "\\spr\\others\\问号.spr");*/

	bool isHave = false;
	PlayerItem* item = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
	while (item)
	{
		if (g_FileName2Id(Item[item->nIdx].GetName()) == nameID)
		{
			isHave = true;
			if (Item[item->nIdx].GetImagePath())
				t_sprintf(nSprName, Item[item->nIdx].GetImagePath());
			else
				t_sprintf(nSprName, "\\spr\\others\\问号.spr");

			break;
		}
		item = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
	}

	if (!isHave)
		t_sprintf(nSprName, "\\spr\\others\\问号.spr");

	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    
	if (bgCur == NULL)
		return;
	//CCMenuItemSprite *nIiemTempSpr = NULL;
	//CCLayerColor* bgcolorLayer = NULL;

	CCSprite* nIiemTempSpr = NULL;
	CCMenuItemSprite* bgcolorLayer = NULL;
	ccColor4B color = ccc4(112, 128, 144, 0); //112, 128, 144
	CCSize colorsize;
	colorsize.width = 52;
	colorsize.height = 52;
	CCSize bgsize = imidspr_bg1->getContentSize();
	CCSize nTextsize = bgCur->getContentSize();
	float offsetX = 0;
	float offsetY = 0;
	float offScaleX = 1.2;
	float offScaleY = 1.2;
	int  nAllstackCount = 0;
	nTextsize.width *= offScaleX;
	nTextsize.height *= offScaleY;
	char strStack[64];
	if (nBoxIndex >= 0 && nBoxIndex <= 2)
	{//012
		nIiemTempSpr = (CCSprite*)ImmediaMenu_1->getChildByTagKey(ncolorKey);
		bgcolorLayer = (CCMenuItemSprite*)ImmediaMenu_1->getChildByTag(nBoxIndex + 1);
		////if (g_pCoreShell)

		nAllstackCount = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetCountWithNameID(nameID);//g_pCoreShell->GetGameData(GDI_IMMEDIATEITEM_NUM,nBoxIndex,nItemidx);
		if (nAllstackCount <= 0)
		{
			Player[CLIENT_PLAYER_INDEX].ApplyRemoveItemRef(nBoxIndex);
			return;
		}

		/*if (g_pCoreShell)
			nAllstackCount = g_pCoreShell->GetGameData(GDI_IMMEDIATEITEM_NUM, nBoxIndex, nItemidx);
		t_sprintf(strStack, "%d", nAllstackCount + Item[nItemidx].GetStackNum());*/

		t_sprintf(strStack, "%d", nAllstackCount); //+Item[nItemidx].GetStackNum());
		if (!nIiemTempSpr)
		{
			nIiemTempSpr = CCSprite::createWithTexture(bgCur);
			nIiemTempSpr->setAnchorPoint(ccp(0, 0));
			nIiemTempSpr->setPosition(ccp(0, 0));
			nIiemTempSpr->setPosition(ccp(0, 0));
			nIiemTempSpr->setScale(offScaleX);
			nIiemTempSpr->setTagbyKey(ncolorKey);
			ImmediaMenu_1->addChild(nIiemTempSpr, 0);

			if (!bgcolorLayer)
			{
				CCSprite* test = CCSprite::create();
				test->setTextureRect(CCRect(0, 0, colorsize.width, colorsize.height));
				test->setOpacity(0);
				bgcolorLayer = CCMenuItemSprite::create(test, NULL, NULL, this, menu_selector(KuiItemImmediaBoxVN::ImmediaCallback));
				//bgcolorLayer = CCLayerColor::create(color);
				bgcolorLayer->setAnchorPoint(ccp(0, 0));
				bgcolorLayer->setContentSize(colorsize);
				//bgcolorLayer->setOpacity(0);
				ImmediaMenu_1->addChild(bgcolorLayer, 3, nBoxIndex + 1);
				CCSize stackSize;
				stackSize.width = colorsize.width;
				stackSize.height = 16;

				LabelTTF* stackCountlabel = LabelTTF::create(strStack, _language_FontPath, 14, stackSize, kCCTextAlignmentRight);
				stackCountlabel->setAnchorPoint(ccp(0, 0));
				stackCountlabel->setPosition(ccp(-3, 0));
				stackCountlabel->setTagbyKey(nstackKey);
				stackCountlabel->setColor(Color3B::YELLOW);
				bgcolorLayer->addChild(stackCountlabel, 2);
			}

			LabelTTF* tempstackCount = (LabelTTF*)bgcolorLayer->getChildByTagKey(nstackKey);
			if (tempstackCount)
				tempstackCount->setString(strStack);

			if (nBoxIndex == 0)
			{
				bgcolorLayer->setPosition(ccp(offsetX, bgsize.height - colorsize.height - offsetY));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x + colorsize.width / 2 - nTextsize.width / 2, nclorPos.y + colorsize.height / 2 - nTextsize.height / 2));

			}
			if (nBoxIndex == 1)
			{
				bgcolorLayer->setPosition(ccp(offsetX, bgsize.height - (colorsize.height + offsetY + 8) * 2));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x + colorsize.width / 2 - nTextsize.width / 2, nclorPos.y + colorsize.height / 2 - nTextsize.height / 2));
			}
			if (nBoxIndex == 2)
			{
				bgcolorLayer->setPosition(ccp(offsetX, bgsize.height - (colorsize.height + offsetY + 9) * 3));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x + colorsize.width / 2 - nTextsize.width / 2, nclorPos.y + colorsize.height / 2 - nTextsize.height / 2));
			}
		}
		else
		{
			LabelTTF* tempstackCount = (LabelTTF*)bgcolorLayer->getChildByTagKey(nstackKey);
			if (tempstackCount)
				tempstackCount->setString(strStack);
		}
	}
}
void KuiItemImmediaBoxVN::ImmediaCallback(CCObject* pSender)
{
    CCLOG("KuiItemImmediaBoxVN.cpp ImmediaCallback 236");
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
		return;
	if (pSender)
	{
		CCMenuItemSprite* nTempSpr = (CCMenuItemSprite*)pSender;
		int idx = nTempSpr->getTag();
		idx--;

		m_ImmediaItemSelIndex = m_ImmediaItem[idx-1].m_nIndex;
		
		CCMenuItemSprite* nTempColor = NULL;
		ccColor3B noldColor = { 112,128,144 };



		for (int i = 0; i < UPB_IMMEDIA_ITEM_COUNT; i++)
		{
			if (i >= 0 && i <= 2)
				nTempColor = (CCMenuItemSprite*)ImmediaMenu_1->getChildByTag(i + 1);
		}
		
		PlayerItem* item = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
		while (item)
		{
			if (g_FileName2Id(Item[item->nIdx].GetName()) == Player[CLIENT_PLAYER_INDEX].m_ItemList.m_refItem[idx].nameID && item->nPlace == pos_equiproom)
			{
				ItemPos    Pos;
				Pos.nPlace = item->nPlace;
				Pos.nX = item->nX;
				Pos.nY = item->nY;
				Player[CLIENT_PLAYER_INDEX].ApplyUseItem(item->nIdx, Pos);
				break;
			}
			item = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
		}
		TempUpdataImmediacy();

		//---------------Ham cat Item vao tui-------------------//
		/*KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre = CGOG_ITEM;
		Obj.Obj.uId = m_ImmediaItem[idx - 1].m_uid;
		Obj.Region.h = idx - 1;
		Obj.Region.v = 0;
		Obj.Region.Width = Item[m_ImmediaItemSelIndex].GetWidth();
		Obj.Region.Height = Item[m_ImmediaItemSelIndex].GetHeight();
		Obj.eContainer = UOC_IMMEDIA_ITEM;
		if (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_equipment);*/
		//---------------Ham cat Item vao tui-------------------//

		/*KUiObjAtRegion Info;
		Info.Obj.uGenre = CGOG_ITEM;
		Info.Obj.uId = m_ImmediaItem[idx - 1].m_uid;
		Info.Region.h = idx - 1;
		Info.Region.v = 0;
		Info.Region.Width = Info.Region.Height = 0;
		if (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_USE_ITEM, (long)&Info, UOC_IMMEDIA_ITEM);
		TempUpdataImmediacy();*/
	}
}

void KuiItemImmediaBoxVN::UpdateImmediaItem(int nIndex, unsigned int uGenre, unsigned long nameID)
{
	if (nIndex >= 0 && nIndex < UPB_IMMEDIA_ITEM_COUNT)
	{
		if (uGenre == CGOG_NOTHING)
			HoldObject_(CGOG_NOTHING, nIndex, 0, false);
		else
			HoldObject_(CGOG_IME_ITEM, nIndex, nameID, true);
	}
}

void KuiItemImmediaBoxVN::TempUpdataImmediacy()
{
	for (int i = 0; i < UPB_IMMEDIA_ITEM_COUNT; i++)
	{
		unsigned long nItemindex = Player[CLIENT_PLAYER_INDEX].m_ItemList.m_refItem[i].nameID;
		if (nItemindex <= 0)
			UpdateImmediaItem(i, CGOG_NOTHING, 0);
		else
			UpdateImmediaItem(i, CGOG_ITEM, nItemindex);
	}
}
void KuiItemImmediaBoxVN::clearItemData()
{
	isHaveMove = true;
	for (int i = 0; i < IMMEDIA_ITEM_COUNT; i++)
	{
		UpdateImmediaItem(i, CGOG_NOTHING, 0);
	}

}
