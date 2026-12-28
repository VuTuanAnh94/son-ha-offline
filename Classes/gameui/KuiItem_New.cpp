#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiItem_New.h"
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
#include "../gameui/KuigetMoney.h"
#include "../gameui/KuiWarnInfo.h"
#include "../gameui/KuiBtnControl.h"
#include "../gamecore/KSubWorldSet.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiItem_New::KuiItem_New()
{
	//handNode = NULL;
	m_BtnKind   =BTN_ITME_BAOFU;
	ItemTableView = NULL;
	m_nNumObjects = 0;
	m_ItemData.clear();
	m_bScrolling = false;
	m_isClicked = false;
	m_EqdescPadIsOpen= false;
	m_descPadIsOpen = false;
	nstrCurSelItemKey = "";
	m_doubleClickKey = "";
	m_selectedNodeKey = "";
	pMoneyLabel = NULL;
	pXuLabel = NULL;
	pJifenLabel = NULL;
	m_nMoney = 0;
	m_nXu = 0;
	m_nIstrue = false;
    isOpen = false;
	nBtnLayerNode = NULL;
	m_savemoneyPadIsOpen = false;
	__TouchModel = true;
}

KuiItem_New::~KuiItem_New()
{
	freeAllPosition(true);
	//m_ItemData.clear();
}

//创建确定弹出框
KuiItem_New * KuiItem_New::create(int nBtnKind,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiItem_New * popLayer = KuiItem_New::create();
	popLayer->m_BtnKind = nBtnKind;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiItem_New::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\道具\\道具面板3.spr");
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
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2+bgCur->getContentSize().width/2,origin.y+visibleSize.height/2+30));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak = m_origin = spriteBox->getPosition();      //背景的相对整个屏幕的位置
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
//	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiItem_New::addDialogData()
{
	if  (!g_pCoreShell) return;

	//手上的节点
	//handNode = CCSprite::create("64x64.png");
	//handNode->setAnchorPoint(Vec2(0,0));
	//handNode->setPosition(Vec2(0, 0));
	////handNode->setVisible(false);
	//ParentNode_Item->addChild(handNode,1000);


	pMoneyLabel = LabelTTF::create("0", _language_FontPath, __FontSize);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0, 0));
	pMoneyLabel->setPosition(ccp(60, 128));
	ParentNode_Item->addChild(pMoneyLabel, 1);

	pXuLabel = LabelTTF::create("0", _language_FontPath, __FontSize);//Arial
	pXuLabel->setAnchorPoint(ccp(0, 0));
	pXuLabel->setPosition(ccp(60, 105));
	ParentNode_Item->addChild(pXuLabel, 1);

	pJifenLabel = LabelTTF::create("0", _language_FontPath, __FontSize);//Arial
	pJifenLabel->setAnchorPoint(ccp(0, 0));
	pJifenLabel->setPosition(ccp(60, 88));
	ParentNode_Item->addChild(pJifenLabel, 1);



	m_ItemSize = Size(50,50);

	ItemlistView = ListView::create();
	ItemlistView->setTouchEnabled(true);
	ItemlistView->setBounceEnabled(true);
	//ItemlistView->setBackGroundImage("ui/btn_sel.png");
	//ItemlistView->setBackGroundImageScale9Enabled(true);
	//ItemlistView->setBackGroundImageOpacity(150);
	ItemlistView->setDirection(SCROLLVIEW_DIR_VERTICAL); 
	ItemlistView->setSize(Size(m_size.width - 40, m_size.height - 215));
	ItemlistView->setPosition(Size(27, 143));

	ItemlistView->setPropagateTouchEvents(true);//设置拖动不执行回调
	ItemlistView->addEventListenerListView(this, listvieweventselector(KuiItem_New::selectedItemEvent));
	ParentNode_Item->addChild(ItemlistView);

	ccColor4B _ccColor = ccc4(0, 93, 57, 120);
	int nTempColor = 0;

	for (int i = 0; i < CELL_ITEM_COUNT; i++)
	{
		Layout *custom_item = Layout::create();
		custom_item->setSize(Size(m_size.width - 40, 55));
		custom_item->setAnchorPoint(ccp(0, 0));
		
		KuiEffect *ncolorLayer_1 = KuiEffect::create(Vec2(0, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItem_New::layerCallBakc));
		ncolorLayer_1->setDialogTagKey("color_1");
		ncolorLayer_1->setVisible_e(false);

		KuiEffect *ncolorLayer_2 = KuiEffect::create(Vec2(56, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItem_New::layerCallBakc));
		ncolorLayer_2->setDialogTagKey("color_2");
		ncolorLayer_2->setVisible_e(false);

		KuiEffect *ncolorLayer_3 = KuiEffect::create(Vec2(112, 0), m_ItemSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItem_New::layerCallBakc));
		ncolorLayer_3->setDialogTagKey("color_3");
		ncolorLayer_3->setVisible_e(false);
		custom_item->addChild(ncolorLayer_1, 1, 1);
		custom_item->addChild(ncolorLayer_2, 1, 2);
		custom_item->addChild(ncolorLayer_3, 1, 3);
		custom_item->setTouchEnabled(true);

		ItemlistView->pushBackCustomItem(custom_item);
	}//end for


	//return;
	//开始增加物品
	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		freeAllPosition(true);

		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变
		
		/*char nstrInfo[64];
		t_sprintf(nstrInfo,"count:%d", nCount);
		ccMessageBox_new(nstrInfo);*/

		for (int i = 0; i < nCount; ++i)
		{
			KUiDraggedObject no;
			no.uGenre = pObjs[i].Obj.uGenre;
			no.uId        = pObjs[i].Obj.uId;
			no.DataX = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY = pObjs[i].Region.v;     //包袱中的起点Y位置
			no.DataW = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
			no.DataH = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)

			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				    ReturnData _pos;
					ZeroMemory(&_pos, sizeof(ReturnData));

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

                                            if  (n_TempS.width>m_ItemSize.width || n_TempS.height>m_ItemSize.height)
											    nItemSpr->setContentSize(m_ItemSize);

											//nItemSpr->setAnchorPoint(ccp(0, 0));
											nItemSpr->setPosition(ccp(m_ItemSize.width/2, m_ItemSize.height / 2));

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
										t_sprintf(nItemKey_, "item_%u_spr",Item[pObjs[i].Obj.uId].GetID());			
										//KUiItemdObject itemData;
										//memset(&itemData, 0, sizeof(itemData));
										//开始填充书库
										m_ItemData[nItemKey_].nCellIndex= _pos.cellIndex;
										m_ItemData[nItemKey_].nItemIndex= _pos.itemIndex;
										m_ItemData[nItemKey_].dwIdx = Item[pObjs[i].Obj.uId].GetID();
										m_ItemData[nItemKey_].uGenre = pObjs[i].Obj.uGenre;
										m_ItemData[nItemKey_].uId = pObjs[i].Obj.uId;
										m_ItemData[nItemKey_].nindex = i;
										m_ItemData[nItemKey_].DataX = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
										m_ItemData[nItemKey_].DataY = pObjs[i].Region.v;     //包袱中的起点Y位置
										m_ItemData[nItemKey_].DataW= pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
										m_ItemData[nItemKey_].DataH = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
										m_ItemData[nItemKey_].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带
									    //绑定数据
										//nItemSpr->setUserData(&itemData);
										/*char ntempInfo[128];
										t_sprintf(ntempInfo,"--%d:%d-%s-Key:%s count:%d--",i, pObjs[i].Obj.uId,G2U(Item[pObjs[i].Obj.uId].GetName()).c_str(), nItemKey_, nCount);
										Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(ntempInfo);*/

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
										}

										itemBgColor->upItemColor(nTempColor);
										/*if (nIsLock)
										    ParentNode_Item->addChild(ncolorLayer, 1);
										else
										    ParentNode_Item->addChild(ncolorLayer, 0);*/

									}

									KUiObjAtContRegion	Obj;
									Obj.Obj.uGenre = no.uGenre;
									Obj.Obj.uId = no.uId;
									Obj.Region.h = Obj.Region.v = 0;
									Obj.Region.Width = Obj.Region.Height = 0;
									Obj.nContainer = UOC_ITEM_TAKE_WITH;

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

void KuiItem_New::chuanCallBackFunc(CCObject * pSender)
{
	/*if (m_descPadIsOpen)
	{
	m_descPadIsOpen = false;
	this->removeChildByTag(1001,true);
	}*/
	/*if (m_EqdescPadIsOpen)
	{
	m_EqdescPadIsOpen = false;
	this->removeChildByTag(1002,true);
	}*/

	char str[128] = { 0 };

	if (m_ItemData.count(nstrCurSelItemKey) <= 0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	//if (pSender)
	//{
	//	KUiPlayerGameTime	pInfo;
	//	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	//	ZeroMemory(&pInfo, sizeof(pInfo));
	//	if (g_pCoreShell)
	//		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
	//	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数
	//	if (nBakChickTime>0 && nCurChicktime - nBakChickTime <= 2)
	//	{//间隔２秒
	//		return;
	//	}
	//	nBakChickTime = nCurChicktime;
	//}

	if (m_ItemData[nstrCurSelItemKey].uId>0 && m_ItemData[nstrCurSelItemKey].uId<MAX_ITEM)
	{
		if (Item[m_ItemData[nstrCurSelItemKey].uId].GetGenre() == item_equip && g_pCoreShell->GetAutoplayid())
		{
			nstrCurSelItemKey = "";
			this->addChild(KuiWarnInfo::ccMessageBox_new("挂机中,禁止使用!", "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
	}
	else
		return;

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
	nstrCurSelItemKey = "";
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_USE_ITEM, (unsigned long)(&Obj), UOC_ITEM_TAKE_WITH);

}

//同一个触摸点的响应
void KuiItem_New::selectedItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	char msg[64];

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
			m_selectedNodeKey.clear();
			m_doubleClickKey.clear();
			nstrCurSelItemKey.clear();


			CCPoint point_main = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
			CCRect rect = CCRectMake(0,0, m_size.width, m_size.height);
			bool m_bScrolling_main = rect.containsPoint(point_main);

			//if (m_bScrolling_main && handNode)
		/*	{
				handNode->setPosition(newPos);
				handNode->setVisible(true);
			}*/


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
		for (int i = 0; i < ITEM_COUNT; i++)
		{
			itemBgColor = (KuiEffect  *)cell->getChildByTag(i + 1);
			if (itemBgColor && itemBgColor->isVisible_e())
			{
				CCPoint point = cell->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
				CCRect rect = CCRectMake(54 * i, 0, 54, 54);
				bool m_bScrolling = rect.containsPoint(point);
				if (m_bScrolling)
				{//点中了背景
					isHit = true;
					sprintf(nItemKey, "item_%d", i+ 1); //第几个精灵 1 2 3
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
		Point _itemPos=itemBgColor->getDialogPosition();

		CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
		KUiItemdObject nTempItemData;
		ZeroMemory(&nTempItemData, sizeof(nTempItemData));
		m_ItemData[nstrCurSelItemKey].nRect = getRect(itemBgColor);

		m_ItemData[nstrCurSelItemKey].nRect.origin.x = 0;// point.x;
		m_ItemData[nstrCurSelItemKey].nRect.origin.y = 0;// point.y;

		nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
		m_ItemData[nstrCurSelItemKey].nindex = -1;
		CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiItem_New::closeItemPadCallback), ITEM_DESC_TPEY_SHOWMONEY, BTN_ITME_BAOFU);
		m_descPadIsOpen = true;

		if (nBtnLayerNode)
			((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);

		Size _mainSize=((KuiItemdesc*)sDescLayer)->getLayerSize();
		((KuiItemdesc*)sDescLayer)->setLayerPos(Vec2(point.x- _mainSize.width, point.y));
		//左边
		if (m_origin.x+point.x - _mainSize.width- m_size.width/2 < origin.x)
			((KuiItemdesc*)sDescLayer)->setLayerPos(Vec2(point.x +25, point.y));
	   
		//上边
		if (m_origin.y + point.y + _mainSize.height - m_size.height / 2 >origin.y + visibleSize.height)
			((KuiItemdesc*)sDescLayer)->setLayerPosY(origin.y + visibleSize.height - _mainSize.height-50+ m_size.height / 2- m_origin.y);

		ParentNode_Item->addChild(sDescLayer, 2, 1001);

		float x = ((KuiItemdesc*)sDescLayer)->getBak_x();
		//左边
		if (m_origin.x + point.x - _mainSize.width - m_size.width / 2 < origin.x)
			return;
		//右边
		if (m_origin.x + point.x +_mainSize.width - m_size.width / 2 > origin.x+visibleSize.width)
			return;
		//开始创建一个已装备说明
		if (Item[m_ItemData[nstrCurSelItemKey].uId].GetGenre() == item_equip)
		{//如果是装备

			int nItemBoxIdx = Item[m_ItemData[nstrCurSelItemKey].uId].GetDetailType();

			switch (nItemBoxIdx)
			{
			case 0:
			case 1:
			{//武器
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_weapon);
			}
			break;
			case 2://衣服
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_body);
			}
			break;
			case 3://戒指
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_ring1);
				if (!nTempItemData.uId)
					nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_ring2);
			}
			break;
			case 4:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_amulet);
			}
			break;
			case 5:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_foot);
			}
			break;
			case 6:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_belt);
			}
			break;
			case 7://itempart_head
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_head);
				break;
			case 8:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_cuff);
			}
			break;
			case 9:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_pendant);
			}
			break;
			case 10:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_horse);
			}
			break;
			case 11:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_mask);
			}
			break;
			case 12:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_pifeng);
			}
			break;
			case 13:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_yinjian);
			}
			break;
			case 14:
			{
				nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_shiping);
			}
			break;
			default:
				break;
			}

			if (nTempItemData.uId > 0)
			{
				float _bak_x = m_ItemData[nstrCurSelItemKey].nRect.origin.x;
				nTempItemData.nRect.origin.x = m_ItemData[nstrCurSelItemKey].nRect.origin.x + 200 + /*Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth()*/50*ITEM_CELL_SIZE;
				nTempItemData.DataW = 50;// Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth();
				CCLayer * sTempLayer = KuiItemdesc::create(nTempItemData, this, callfuncN_selector(KuiItem_New::closeItemPadCallback), ITEM_DESC_TPEY_HAVE_EQ);
				//恢复原来的数据
				nTempItemData.nRect.origin.x = _bak_x;
				m_EqdescPadIsOpen = true;
				Size _tempSize = ((KuiItemdesc*)sTempLayer)->getLayerSize();
				((KuiItemdesc*)sTempLayer)->setLayerPos(Vec2(point.x+25, point.y));
				ParentNode_Item->addChild(sTempLayer, 2, 1002);

				//上边
				if (m_origin.y + point.y + _tempSize.height - m_size.height / 2 > origin.y + visibleSize.height)
					((KuiItemdesc*)sTempLayer)->setLayerPosY(origin.y + visibleSize.height - _tempSize.height - 50 + m_size.height / 2- m_origin.y);
			}
		}

		m_selectedNodeKey.clear();
		break;
	}
	default:
		break;
	}
}


CCRect KuiItem_New::getRect(KuiEffect* pNode)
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

void KuiItem_New::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
	m_EqdescPadIsOpen = false;
	m_selectedNodeKey.clear();
	//nstrCurSelItemKey.clear();
	m_doubleClickKey.clear();
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiItem_New::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	CCPoint bgSpritePoint = ParentNode_Item->getPosition();

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	CCPoint nStartPos;
	nStartPos.x = m_size.width/2+20;
	nStartPos.y = m_size.height/2;
	//关闭
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\道具\\道具－关闭.spr");
	g_StrLower(nSprName);
	bgCur =_getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiItem_New::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(0,0));
	//整理 \spr\Ui3\主界面\图标\zenglibtn.spr
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\zenglibtn.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * zhengliConfirm = CCMenuItemSprite::create(sprite_zhengli_normal, sprite_zhengli_select, this, menu_selector(KuiItem_New::zhengCallBackFunc));
	zhengliConfirm->setPosition(ccp(0,28));
	//快捷栏目
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\快捷栏.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_kuai_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_kuai_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * kuaiConfirm = CCMenuItemSprite::create(sprite_kuai_normal, sprite_kuai_select, this, menu_selector(KuiItem_New::kuaiCallBackFunc));
	kuaiConfirm->setPosition(ccp(56,68));

	//存钱
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\道具\\道具－存钱.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_save_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_save_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * saveConfirm = CCMenuItemSprite::create(sprite_save_normal, sprite_save_select, this, menu_selector(KuiItem_New::saveMoneyCallBackFunc));
	//saveConfirm->setPosition(ccp(nStartPos.x+bgCur->getContentSize().width+2,nStartPos.y-(bgCur->getContentSize().height+2)*4));
	saveConfirm->setPosition(ccp(-sprite_save_select->getContentSize().width-5,0));
	CCMenu * menu = CCMenu::create(closeConfirm,/*itemchuanConfirm,itemdiuConfirm,itemxiuConfirm,itemmaiConfirm,itemchaiConfirm,itemcunConfirm,*/saveConfirm,kuaiConfirm,zhengliConfirm,/*itemLianConfirm,*/NULL);
	menu->setPosition(ccp(m_size.width/2,45));//菜单位置设置为弹出框左下
	//menu->setVisible(false);
	ParentNode_Item->addChild(menu);         //加到父层里

	 nBtnLayerNode = KuiBtnControl::create(0,NULL,this,callfuncN_selector(KuiItem_New::closePadCallback),m_BtnKind,0,CCSizeMake(42,m_size.height-200),ccp(m_size.width-15,m_size.height/2-130));
	 ParentNode_Item->addChild(nBtnLayerNode);   
     

	 CCSize nTempSize =CCSizeMake(60,30);
	 t_sprintf(nSprName, "%s", "\\spr\\Ui3\\买卖\\新奇珍阁界面\\通用的二字标签.spr");
	 g_StrLower(nSprName);
	 bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	 if (bgCur==NULL)
		 return ;

	 CCTexture2D * check_btn_normal = bgCur;
	 bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	 if (bgCur==NULL)
		 return ;
	 CCTexture2D * check_btn_active = bgCur;

	 Button *btnPageBox_7 = Button::create();
	 btnPageBox_7->setTouchEnabled(true);
	 btnPageBox_7->setSize(nTempSize);
	 btnPageBox_7->setScale9Enabled(true);
	 btnPageBox_7->loadTexturesByData(check_btn_normal,check_btn_active,check_btn_normal);	
	 btnPageBox_7->setTitleFontSize(16);
	 btnPageBox_7->setTitleText(translate(strCoreInfo["Btn_Bag"].c_str()).c_str());
	 btnPageBox_7->setPosition(ccp(10+nTempSize.width/2,75));
	 btnPageBox_7->setTag(1);
	 btnPageBox_7->setTagbyKey("1");
	 btnPageBox_7->addTouchEventListener(this,toucheventselector(KuiItem_New::touchBtnEvent_zimudai));
	 ParentNode_Item->addChild(btnPageBox_7);

}


void KuiItem_New::touchBtnEvent_zimudai(CCObject *pSender, TouchEventType type)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	char str[128] = { 0 };

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
	{
		if (pSender)
		{
			if (m_ItemData.count(nstrCurSelItemKey) <= 0)
			{
				t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
				ccMessageBox_new(str, "", true);
				break;
			}

			if (!g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOXEX_OPEN, 0))
			{
				t_sprintf(str, "%s", translate(strCoreInfo["Item_Bag_Error"].c_str()).c_str());
				ccMessageBox_new(str, "", true);
				break;
			}
			KUiPlayerGameTime	pInfo;
			memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
			ZeroMemory(&pInfo, sizeof(pInfo));
			if (g_pCoreShell)
				g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

			unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

			unsigned int nBakChickTime = nBtnNode->getCustomTag();

			if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
			{//间隔２秒 双击
			 //nBtnNode->setCustomTag(0);
				return;
			}
			nBtnNode->setCustomTag(nCurChicktime);

			KUiObjAtContRegion	Obj;
			Obj.Obj.uGenre = m_ItemData[nstrCurSelItemKey].uGenre;
			Obj.Obj.uId = m_ItemData[nstrCurSelItemKey].uId;
			Obj.Region.h = m_ItemData[nstrCurSelItemKey].DataX;
			Obj.Region.v = m_ItemData[nstrCurSelItemKey].DataY;
			Obj.Region.Width = m_ItemData[nstrCurSelItemKey].DataW;
			Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
			Obj.eContainer = UOC_ITEM_TAKE_WITH;
			nstrCurSelItemKey = "";
			if (g_pCoreShell)
				g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_equipmentex);

			/*Button* nTbtn = (Button*)pSender;
			nTbtn->setTitleColor(Color3B::YELLOW);
			switch(nTbtn->getTag())
			{
			case 1:
			break;
			default:
			break;
			}*/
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


void KuiItem_New::zhengCallBackFunc(CCObject * pSender)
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

	//开始增加物品
	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		//先全部清理了
		freeAllPosition(true);

		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变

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
				ReturnData _pos;
				ZeroMemory(&_pos, sizeof(ReturnData));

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

								if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
								{//不是装备 可叠加物品
									char stack[32];
									t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
									LabelTTF *stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
									stuckCountlabel->setColor(Color3B::YELLOW);
									stuckCountlabel->setAnchorPoint(ccp(0, 0));
									stuckCountlabel->setPosition(ccp(0, 0));
									stuckCountlabel->setTagbyKey("stack");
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
							m_ItemData[nItemKey_].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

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

							/*if (nIsLock)
							ParentNode_Item->addChild(ncolorLayer, 1);
							else
							ParentNode_Item->addChild(ncolorLayer, 0);*/

						}

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre = no.uGenre;
						Obj.Obj.uId = no.uId;
						Obj.Region.h = Obj.Region.v = 0;
						Obj.Region.Width = Obj.Region.Height = 0;
						Obj.nContainer = UOC_ITEM_TAKE_WITH;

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

//执行上层对象的回调函数，关闭弹出框
void KuiItem_New::buttonCallBackFunc(CCObject * pSender)
{
	if (!pSender)
	{
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(NULL);
	}
	else
	{
		CCNode * node = dynamic_cast<CCNode *>(pSender);
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(node);
	}

	this->removeFromParent();
}

//放快捷栏
void KuiItem_New::kuaiCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;

	Node *nBtnNode = (Node *)pSender;

	UiSoundPlay_Ui(UI_SI_PICKPUT_ITEM);

	char str[128] = { 0 };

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
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

	unsigned int nBakChickTime = nBtnNode->getCustomTag();

	if (nBakChickTime>0 && nCurChicktime - nBakChickTime <= 2)
	{//间隔２秒 双击
		//nBtnNode->setCustomTag(0);
		return;
	}
	nBtnNode->setCustomTag(nCurChicktime);

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_immediacy);
}
//字母袋
void KuiItem_New::ziCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	char str[128] = { 0 };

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
	if (!m_nIstrue)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Bag_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);

		return;
	}
	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo, sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

	unsigned int nBakChickTime = nBtnNode->getCustomTag();

	if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
	{//间隔２秒 双击
	 //nBtnNode->setCustomTag(0);
		return;
	}
	nBtnNode->setCustomTag(nCurChicktime);

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT, (long)(&Obj), room_equipmentex);
	//g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_immediacy); 
}
//存钱
void KuiItem_New::saveMoneyCallBackFunc(CCObject * pSender)
{
	if (m_savemoneyPadIsOpen)
		this->removeChildByTag(1003, true);
	//1为存钱　０　为取钱
	CCLayer * savemonyLayer = KuigetMoney::create(0, m_nMoney, 1, this, callfuncN_selector(KuiItem_New::closesavemonyPadCallback));
	m_savemoneyPadIsOpen = true;
	this->addChild(savemonyLayer, 2, 1003);
}

//取钱回调
void KuiItem_New::closesavemonyPadCallback(CCNode *pNode)
{
	m_savemoneyPadIsOpen = false;
}

//void KuiItem_New::chaiCallBackFunc(CCObject * pSender)
//{
//	if (!pSender) return;
//	Node *nBtnNode = (Node *)pSender;
//
//	if (m_ItemData.count(nstrCurSelItemKey) <= 0)
//	{
//		this->addChild(KuiWarnInfo::ccMessageBox_new("请选择一个物品!", "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
//
//		return;
//	}
//
//	if (m_ItemData[nstrCurSelItemKey].uId>0 && m_ItemData[nstrCurSelItemKey].uId<MAX_ITEM)
//	{
//		if (Item[m_ItemData[nstrCurSelItemKey].uId].GetGenre() == 0)
//		{
//			this->addChild(KuiWarnInfo::ccMessageBox_new("该物品不能拆分!", "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
//			return;
//		}
//	}
//
//	KUiObjAtContRegion	Obj;
//	Obj.Obj.uGenre = m_ItemData[nstrCurSelItemKey].uGenre;
//	Obj.Obj.uId = m_ItemData[nstrCurSelItemKey].uId;
//	Obj.Region.h = m_ItemData[nstrCurSelItemKey].DataX;
//	Obj.Region.v = m_ItemData[nstrCurSelItemKey].DataY;
//	Obj.Region.Width = m_ItemData[nstrCurSelItemKey].DataW;
//	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
//	Obj.eContainer = UOC_ITEM_TAKE_WITH;
//
//	if (g_pCoreShell)
//	{
//		if (g_pCoreShell->OperationRequest(GOI_NPC_ITEM_BREAK, (unsigned long)(&Obj), 1))
//		{//拆分成功了,设置显示
//			char nKey[32];
//			t_sprintf(nKey, "item_%u_%d_%d", Item[Obj.Obj.uId].GetID(), Obj.Region.h, Obj.Region.v);
//			std::string nItemKey = nKey;
//			CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
//			if (nItemSpr)
//			{
//				LabelTTF *stacklabel = (LabelTTF *)nItemSpr->getChildByTagKey("stack");
//				if (stacklabel)
//				{
//					int nstackCount = Item[Obj.Obj.uId].GetStackNum();
//					t_sprintf(nKey, "%d", nstackCount);
//					stacklabel->setString(nKey);
//				}
//			}
//		}
//	}
//}

void KuiItem_New::closePadCallback(CCNode *pNode)
{
	if  (!pNode) return;
    char nKey[64];
	switch(pNode->getTag())
	{
	case 1:
		{//拆分

		}
		break;
	default:

		break;
	}

}

//关闭弹出框
void KuiItem_New::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}


//void KuiItem_New::update(float delta)
//{
//
//}

void KuiItem_New::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if (isOpen && g_pCoreShell)
	{
		m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
		m_nXu = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
		char nPointCount[32];
		if (pMoneyLabel)
		{
			t_sprintf(nPointCount, "%d", m_nMoney);
			pMoneyLabel->setString(nPointCount);
		}
		if (pXuLabel)
		{
			t_sprintf(nPointCount, "%d", m_nXu);
			// pSkillPointLabel->setColor(ccWit)
			pXuLabel->setString(nPointCount);
		}

		if (pJifenLabel)
		{
			t_sprintf(nPointCount, "%d", Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(192));
			pJifenLabel->setString(nPointCount);
		}

		if (g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOXEX_OPEN, 0))
			m_nIstrue = true;
		//	m_ItemEX.SetOpenClose(TRUE);
		else
			m_nIstrue = false;

		//更新叠加数量
		_ItemData::iterator it;
		for (it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
		{
			if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
			{
						if (Item[it->second.uId].GetGenre() == 0)
							continue;

						Widget* cell = ItemlistView->getItem(it->second.nCellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
						if (cell)
						{
							KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(it->second.nItemIndex);
							if (itemBgColor && itemBgColor->isVisible_e())
							{
								char nstackKey[64];
								t_sprintf(nstackKey, "stack_%d", it->second.nItemIndex);
								LabelTTF *stuckCountlabel =(LabelTTF *) itemBgColor->findChildByKey(nstackKey);
								if (stuckCountlabel)
								{
									char nCount[32];
									t_sprintf(nCount, "%d", Item[it->second.uId].GetStackNum());
									stuckCountlabel->setString(nCount);
								}
							}
						}
			}
		}//end for
	}
}


void	KuiItem_New::UpdateItemOrDer(KUiObjAtRegion* pItem)
{
	if (!pItem || !ItemlistView) return;

	if (pItem->Obj.uId > 0 && pItem->Obj.uId < MAX_ITEM)
	{
		int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pItem->Obj.uId);

		char nItemKey[64];
		t_sprintf(nItemKey, "item_%u_spr", Item[pItem->Obj.uId].GetID());
		std::string nColorKey = nItemKey;

		if (!m_ItemData.count(nItemKey)) return;


		int nCellIndex = m_ItemData[nItemKey].nCellIndex;
		int nItemIndex = m_ItemData[nItemKey].nItemIndex;

		Widget *itemCell=ItemlistView->getItem(nCellIndex);
		if (!itemCell) return;

		//t_sprintf(nItemKey, "item_%d", nItemIndex);
		KuiEffect * _colorGgLayer = (KuiEffect *)itemCell->getChildByTag(nItemIndex);

		if (_colorGgLayer)
		{
			if (nIsLock)
			{
				_colorGgLayer->setDialogColor(ccc4(0, 0, 140, 120));
				//ncolorLayer->setZOrder(1);
			}
			else
			{
				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = pItem->Obj.uGenre;
				Obj.Obj.uId = pItem->Obj.uId;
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
					_colorGgLayer->setDialogColor(color_);
				}
				else
				{
					ccColor4B color_ = ccc4(0, 93, 57, 120);//ccc4(112, 128, 144, 150);
					_colorGgLayer->setDialogColor(color_);
				}
				//ncolorLayer->setZOrder(0);
			}
		}

		/*sprintf(nKey, "item_%u_%d_%d", Item[pItem->Obj.uId].GetID(), pItem->Region.h, pItem->Region.v);
		std::string nItemKey = nKey;
		CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);

		if (nItemSpr)
		{
			if (nIsLock)
				nItemSpr->setZOrder(0);
			else
				nItemSpr->setZOrder(1);
		}*/
	}
}


//增加物品
void KuiItem_New::AddObject(KUiDraggedObject* pObject)
{
	if (!pObject || !ItemlistView) return;

	KUiDraggedObject no;
	no.uGenre = pObject->uGenre;
	no.uId       = pObject->uId;
	no.DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
	no.DataY = pObject->DataY;     //包袱中的起点Y位置
	no.DataW = pObject->DataW; //物品的高度(占用了多少个格子)
	no.DataH = pObject->DataH;//物品的宽度(占用了多少个格子)

	if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
	{
		ReturnData _pos;
		ZeroMemory(&_pos, sizeof(ReturnData));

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
					m_ItemData[nItemKey_].nindex =0;
					m_ItemData[nItemKey_].DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nItemKey_].DataY = pObject->DataY;     //包袱中的起点Y位置
					m_ItemData[nItemKey_].DataW = pObject->DataW; //物品的高度(占用了多少个格子)
					m_ItemData[nItemKey_].DataH = pObject->DataH;//物品的宽度(占用了多少个格子)
					m_ItemData[nItemKey_].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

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

					/*if (nIsLock)
					ParentNode_Item->addChild(ncolorLayer, 1);
					else
					ParentNode_Item->addChild(ncolorLayer, 0);*/
				
				}

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId = no.uId;
				Obj.Region.h = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_TAKE_WITH;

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

void  KuiItem_New::UpdateItem(KUiObjAtRegion* pItem, int bAdd)//物品变化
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

			if  (m_ItemData.count(nItemDataKey_))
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


void  KuiItem_New::UpdateData()
{

}

//更新某个位置信息
void  KuiItem_New::upItemToOnePosition(ReturnData _pos, KUiObjAtRegion* pItem, int bAdd)
{
	if  (_pos.cellIndex == 0 && _pos.itemIndex == 0) return;

	Widget* cell = ItemlistView->getItem(_pos.cellIndex);// ItemTableView->cellAtIndex(_pos.cellIndex);
	if (cell)
	{
		KuiEffect *itemBgColor = (KuiEffect  *)cell->getChildByTag(_pos.itemIndex);
		if (itemBgColor)
		{
			if (bAdd)
			{//增加
				auto cellSprite2 = Sprite::create("horsemix.png");
				cellSprite2->setContentSize(m_ItemSize);
				cellSprite2->setAnchorPoint(ccp(0, 0));
				cellSprite2->setPosition(ccp(0, 0));
				cellSprite2->setTagbyKey("item_2");
				itemBgColor->addChild_e(cellSprite2, 2);
			}
			else
			{//删除
				itemBgColor->removeAllChildren_e();
			}
			
		}
	}
}

//void clearAllColor();
void KuiItem_New::clearAllColor()
{
	if (!ItemlistView) return;
	char nItemKey[64];
	for (int i = 0; i < CELL_ITEM_COUNT; i++)
	{
		Widget* cell = ItemlistView->getItem(i);//ItemlistView->cellAtIndex(i);
		if (cell)
		{
			for (int j = 0; j < ITEM_COUNT; j++)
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

void  KuiItem_New::freeAllPosition(bool clear)
{
	if (!ItemlistView) return;

	for (int i = 0; i < CELL_ITEM_COUNT; i++)
	{
		Widget* cell = ItemlistView->getItem(i);//ItemlistView->cellAtIndex(i);
		if (cell)
		{
			for (int j = 0; j < ITEM_COUNT; j++)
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

	if (nBtnLayerNode)
		((KuiBtnControl*)nBtnLayerNode)->UpItemData(NULL);
}


//获取空闲得位置
bool  KuiItem_New::getFreePosition(ReturnData *_data)
{//
	/*ReturnData _data;
	ZeroMemory(&_data, sizeof(ReturnData));*/
	bool isFind = false;
	if (ItemlistView)
	{
		for (int i = 0; i < CELL_ITEM_COUNT; i++)
		{
			Widget* cell = ItemlistView->getItem(i);
			if (cell)
			{//某个cell
				for (int j= 0;j < ITEM_COUNT; j++)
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

void  KuiItem_New::layerCallBakc(CCNode *pNode)
{

}

void KuiItem_New::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//开始检测拖动的范围 如果超出可见屏幕 就复原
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
void KuiItem_New::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff = ccpSub(point, m_lastPoint);                  //设置图片的位置
	ParentNode_Item->setPosition(ccpAdd(ParentNode_Item->getPosition(), diff));
	m_origin = ParentNode_Item->getPosition();
	m_lastPoint = point;

}

//触摸函数onTouchBegan，返回true
bool KuiItem_New::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{

	CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	clearAllColor();
	nstrCurSelItemKey.clear();

	if (nBtnLayerNode)
		((KuiBtnControl*)nBtnLayerNode)->UpItemData(NULL);

	if (m_bScrolling)
		__TouchModel = true;
	else
		__TouchModel = false;

	return  __TouchModel;
}