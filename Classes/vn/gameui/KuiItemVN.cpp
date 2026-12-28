#include "gamecore/KCore.h"
#include <vn/gameui/KuiItemVN.h>
#include <gameui/KuiItem.h>
#include <gamecore/KItem.h>
#include <gamecore/CoreShell.h>
#include "gamecore/KPlayer.h"
#include <engine/CXmlStream.h> //load string file .xml
extern iCoreShell* g_pCoreShell;
#include <list>
#include <vn/gameui/KuigetStringVN.h>
#include <vn/gameui/KuiItemdescVN.h>
#include <gameui/KuiBtnControl.h>
#include "vn/gamecore/KCoreVN.h"
#include "cocos/network/HttpClient.h"
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"

using namespace cocos2d::network;
using namespace rapidjson;
USING_NS_CC;

int _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM = 60;

//创建确定弹出框
KuiItemVN* KuiItemVN::create(int nBtnKind, CCObject* callbackListener, SEL_CallFuncN callfun, int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM)
{
    _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM = KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM;

	KuiItemVN* popLayer = KuiItemVN::create();

	if (!popLayer)
		return NULL;

	popLayer->m_BtnKind = nBtnKind;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}



bool KuiItemVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

/*	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	CCTexture2D* bgCur = NULL;


	bgCur = _getinidata.getpicPath("\\ui\\item\\ui_item.png", TYPE_CONVER_ALL);  //把纹理加载到内存


	if (bgCur == NULL)
		return false;

	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);*/
	CCSprite* spriteBox = CCSprite::create("ui/gameworld/UiItem/ui_item.png");
	ParentNode_Item = spriteBox;
	spriteBox->setPosition(ccp((origin.x + visibleSize.width / 2 + 320) , (origin.y + visibleSize.height / 2)));
    //spriteBox->setScale(1.1);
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


void KuiItemVN::addDialogData()
{
	if (!g_pCoreShell) return;

	m_pUiLayer = Layer::create();
	ParentNode_Item->addChild(m_pUiLayer);

	//手上的节点
	handNode = CCSprite::create(); //"64x64.png"
	handNode->setContentSize(Size(32, 64));
	handNode->setAnchorPoint(Vec2(0, 0));
	handNode->setPosition(Vec2(0, 0));
	handNode->setVisible(false);
	ParentNode_Item->addChild(handNode, 500);


	m_StartPos.x = 26;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 54;//+ITEM_CELL_SIZE/2;

	pLimitItemLabel = LabelTTF::create("0", _language_FontPath2, __FontSize);//Arial
	pLimitItemLabel->setColor(Color3B::GREEN);
	pLimitItemLabel->enableStroke(ccColor3B::BLACK, 2);	
	pLimitItemLabel->setAnchorPoint(ccp(0, 0));
	pLimitItemLabel->setPosition(ccp(30, 95));
	ParentNode_Item->addChild(pLimitItemLabel, 1);
	
	pMoneyLabel = LabelTTF::create("0", _language_FontPath, __FontSize);//Arial
	pMoneyLabel->setColor(Color3B::YELLOW);
	pMoneyLabel->enableStroke(ccColor3B::BLACK, 2);	
	pMoneyLabel->setAnchorPoint(ccp(0, 0));
	pMoneyLabel->setPosition(ccp(63, 72));
	ParentNode_Item->addChild(pMoneyLabel, 1);

	pXuLabel = LabelTTF::create("0", _language_FontPath, __FontSize);//Arial
	pXuLabel->setColor(Color3B::RED);
	pXuLabel->enableStroke(ccColor3B::BLACK, 2);	
	pXuLabel->setAnchorPoint(ccp(0, 0));
	pXuLabel->setPosition(ccp(63, 48));
	ParentNode_Item->addChild(pXuLabel, 1);

	/*pJifenLabel = LabelTTF::create(" ", _language_FontPath, __FontSize);
	pJifenLabel->setAnchorPoint(ccp(0, 0));
	pJifenLabel->setPosition(ccp(60, 88));
	ParentNode_Item->addChild(pJifenLabel, 1);*/


	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan == 1)
		g_GameWorld->setPaintDinhGia(true);
	else
		g_GameWorld->setPaintDinhGia(false);


	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量
	m_ItemSize = Size(ITEM_CELL_SIZE, ITEM_CELL_SIZE);
	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		int space = 7;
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
			if (Item && pObjs[i].Obj.uId > 0 && pObjs[i].Obj.uId < MAX_ITEM)
			{

				int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObjs[i].Obj.uId);

				char nItemSprPath[256];
				ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
				if (Item[pObjs[i].Obj.uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if(Item[pObjs[i].Obj.uId].GetDurability() == 0 || Item[pObjs[i].Obj.uId].GetDurability() == 1) //fix by tuanln
					t_sprintf(nItemSprPath, "%s", "\\spr\\item\\equip\\brokenequip.spr");//cuc sat 

				if (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,Item[pObjs[i].Obj.uId].GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth, m_nHeight, nFrams;
					CCTexture2D* bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur == NULL)
						return;
					char nItemKey[64];
					sprintf(nItemKey, "item_%u", Item[pObjs[i].Obj.uId].GetID()/*,no.DataX ,no.DataY*/);
					std::string nKey = nItemKey;
					Sprite* nItemSpr = (Sprite*)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						
						if (nIsLock)
							ParentNode_Item->addChild(nItemSpr, 0);
						else
							ParentNode_Item->addChild(nItemSpr, 1);

						if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0, 0));
							stuckCountlabel->setPosition(ccp(15, -10));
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
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

					//ccColor4B color = ccc4(112, 128, 144, 150); //112, 128, 144
					//t_sprintf(nItemKey,"color_%d",i+1);
					strcat(nItemKey, "_color");
					std::string nColorKey = nItemKey;

					KuiEffect* ncolorLayer = (KuiEffect*)ParentNode_Item->getChildByTagKey(nColorKey);
					if (!ncolorLayer)
					{
						CCSize _ccSize = CCSizeMake(no.DataW * ITEM_CELL_SIZE - 2, no.DataH * ITEM_CELL_SIZE - 2);
						
						ccColor4B _ccColor = ccc4(0, 93, 57, 120);// ccc4(112, 128, 144, 150);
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
                        

						ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItemVN::layerCallBakc));
						
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0, 0));

						if (nIsLock)
							ParentNode_Item->addChild(ncolorLayer, 1);
						else
							ParentNode_Item->addChild(ncolorLayer, 0);
					}

					UpdateItemImage(nItemSpr, ncolorLayer, no);

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId = no.uId;
					Obj.Region.h = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_TAKE_WITH;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);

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
					
						ccColor4B _ccColorTrade = ccc4(173, 181, 121, 121);//color trade
					if (Item[pObjs[i].Obj.uId].GetTradePrice() > 0 && g_GameWorld->getPaintDinhGia() == 1)
						ncolorLayer->setDialogColor(_ccColorTrade);
					
				}
			}
		}
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}

}

void KuiItemVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	CCPoint bgSpritePoint = ParentNode_Item->getPosition();

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//关闭
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_close_3.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiItemVN::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(0, 0));


	//loi rao
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\ui\\item\\btn_title.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_gao_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_gao_select = CCSprite::createWithTexture(bgCur);
	gaoConfirm = CCMenuItemSprite::create(sprite_gao_normal, sprite_gao_select, this, menu_selector(KuiItemVN::gaoCallBackFunc));
	gaoConfirm->setPosition(ccp(-112, 36));

	//bay ban
/*	ZeroMemory(nSprName, sizeof(nSprName));
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
		t_sprintf(nSprName, "\\ui\\item\\btn_selling.spr");//bat dau bay ban
	else
		t_sprintf(nSprName, "\\ui\\item\\btn_sell.spr");

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_kuai_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_kuai_select = CCSprite::createWithTexture(bgCur);
	kuaiConfirm = CCMenuItemSprite::create(sprite_kuai_normal, sprite_kuai_select, this, menu_selector(KuiItemVN::tanCallBackFunc));
	kuaiConfirm->setPosition(ccp(114, 36));*/
	

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
	{
		CCSprite* sprite_kuai_normal = CCSprite::create("ui/gameworld/UiItem/btn_huyban1.png");
		CCSprite* sprite_kuai_select = CCSprite::create("ui/gameworld/UiItem/btn_huyban2.png");
		kuaiConfirm = CCMenuItemSprite::create(sprite_kuai_normal, sprite_kuai_select, this, menu_selector(KuiItemVN::BayBanCallBackFunc));
	}
	else
	{
		CCSprite* sprite_kuai_normal = CCSprite::create("ui/gameworld/UiItem/btn_bayban1.png");
		CCSprite* sprite_kuai_select = CCSprite::create("ui/gameworld/UiItem/btn_bayban2.png");
		kuaiConfirm = CCMenuItemSprite::create(sprite_kuai_normal, sprite_kuai_select, this, menu_selector(KuiItemVN::BayBanCallBackFunc));
	}
	//bay ban
	kuaiConfirm->setPosition(ccp(112, 40));
	
	
	
	
	//sap xep
	CCMenuItemImage* arrangeConfirm = CCMenuItemImage::create(
				"ui/gameworld/UiItem/btn_sapxep1.png",
				"ui/gameworld/UiItem/btn_sapxep2.png",
				"ui/gameworld/UiItem/btn_sapxep2.png", this, menu_selector(KuiItemVN::zhengCallBackFunc));
	arrangeConfirm->setPosition(ccp(112, 75));

	CCMenu* menu = CCMenu::create(closeConfirm, /*gaoConfirm,*/ kuaiConfirm, arrangeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 20));//菜单位置设置为弹出框左下
	ParentNode_Item->addChild(menu);         //加到父层里

	//nBtnLayerNode = KuiBtnControl::create(0, NULL, this, callfuncN_selector(KuiItemVN::closePadCallback), m_BtnKind, 0, CCSizeMake(42, m_size.height - 200), ccp(m_size.width - 15, m_size.height / 2 - 130));
	//ParentNode_Item->addChild(nBtnLayerNode);

}

void KuiItemVN::BayBanCallBackFunc(CCObject* pSender)
{
	/*if(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
		return;*/
    //bay ban
    CCLOG("BayBanCallBackFunc: %d-MAX_NPC: %d", Player[CLIENT_PLAYER_INDEX].m_nIndex, MAX_NPC);
	if (m_descPadIsOpen)
	{
		m_descPadIsOpen = false;
		this->removeChildByTag(1001, true);
	}
	if (m_EqdescPadIsOpen)
	{
		m_EqdescPadIsOpen = false;
		this->removeChildByTag(1002, true);
	}

    CCLOG("BayBanCallBackFunc 391: %d-MAX_NPC: %d", Player[CLIENT_PLAYER_INDEX].m_nIndex, MAX_NPC);

	int index = Player[CLIENT_PLAYER_INDEX].m_nIndex;
	if (index > 0 && index < MAX_NPC && Npc[index].m_BaiTan)
	{
		/*if (g_GameWorld)
			g_GameWorld->OpenLockScene();*/
        CCLOG("GDI_PLAYER_TRADE KuiItemVN 395: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
		g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE, (long)(&m_ShopName), 0);

		CCSprite* sprite_kuai_normal = CCSprite::create("ui/gameworld/UiItem/btn_bayban1.png");
		CCSprite* sprite_kuai_select = CCSprite::create("ui/gameworld/UiItem/btn_bayban2.png");

		if (kuaiConfirm)
		{
			kuaiConfirm->setNormalImage(sprite_kuai_normal);
			kuaiConfirm->setSelectedImage(sprite_kuai_select);
			g_GameWorld->setPaintDinhGia(true);
            //g_GameWorld->startplayershopCallback(index, "Y");
		}
        else
        {
            //g_GameWorld->startplayershopCallback(index, "N");
        }
        

		return;
	}

	int m_IsSetPrice = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 1); //摆摊物品的数量
    CCLOG("m_IsSetPrice: %d", m_IsSetPrice);
	if (m_IsSetPrice <= 0)
	{
		ccMessageBox_new("Chưa định giá vật phẩm!", "Thông báo");
		return;
	}
	
	
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
		return;

	if (m_savemoneyPadIsOpen)
	{
		m_savemoneyPadIsOpen = false;
		this->removeChildByTag(1003, true);
	}
	if (m_gaoPadIsOpen)
	{
		m_gaoPadIsOpen = false;
		this->removeChildByTag(1004, true);
	}
	char str[128] = { 0 };
	t_sprintf(str, "%s", translate(strCoreInfo["InputStoreName"].c_str()).c_str());
	

    if (!strlen(m_ShopName))
	{
		CCLayer* savemonyLayer = KuigetStringVN::create(str, 1, 20, "Tạp hóa nhỏ", NULL, 3, this, callfuncN_selector(KuiItemVN::closeBayBan), 2);
		this->addChild(savemonyLayer, 2, 1004);
	}
	else
	{
		CCLayer* savemonyLayer = KuigetStringVN::create(str, 1, 20, m_ShopName, NULL, 3, this, callfuncN_selector(KuiItemVN::closeBayBan), 2);
		this->addChild(savemonyLayer, 2, 1004);
	}
	
	m_gaoPadIsOpen = true;

	
}
//ban vat pham
void KuiItemVN::closeBayBan(CCNode* pNode)
{
	if (pNode)
    {
        t_sprintf(m_ShopName, pNode->GetTagbyKey().c_str());
        t_sprintf(g_GameWorld->mPlayerShopName, pNode->GetTagbyKey().c_str());
    }
	m_gaoPadIsOpen = false;
	
	if (!strlen(m_ShopName))
	{
		ccMessageBox_new("Chưa nhập tên cửa hàng!", "Thông báo");
		return;
	}
	
	
   CCLOG("GDI_PLAYER_TRADE: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
    int debug = 0;
    debug = g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE, (long)(&m_ShopName), true);
    CCLOG("KuiItemVN 442 debug: %d ", debug);
	if (g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE, (long)(&m_ShopName), true))
	{//摆摊成功 开启创建锁住屏幕

		CCSprite* sprite_kuai_normal = CCSprite::create("ui/gameworld/UiItem/btn_huyban1.png");
		CCSprite* sprite_kuai_select = CCSprite::create("ui/gameworld/UiItem/btn_huyban2.png");

		if (kuaiConfirm)
		{
            CCLOG("kuaiConfirm 466: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
			kuaiConfirm->setNormalImage(sprite_kuai_normal);
			kuaiConfirm->setSelectedImage(sprite_kuai_select);
			
			g_GameWorld->setPaintDinhGia(false);
            //ccMessageBox_new("Dang bay ban!", "Thông báo");
            //g_GameWorld->startplayershopCallback(index, "Y");
		}
        else
        {
            //g_GameWorld->startplayershopCallback(index, "N");
        }
	}
	else
	{
        CCLOG("ccMessageBox_new 469 GDI_PLAYER_TRADE: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
        ccMessageBox_new("Không thể buôn bán vật phẩm!", "Thông báo");
	}
}



void KuiItemVN::tanCallBackFunc(CCObject* pSender)
{
	/*if(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
		return;*/
    //bay ban
    CCLOG("tanCallBackFunc: %d-MAX_NPC: %d", Player[CLIENT_PLAYER_INDEX].m_nIndex, MAX_NPC);
	if (m_descPadIsOpen)
	{
		m_descPadIsOpen = false;
		this->removeChildByTag(1001, true);
	}
	if (m_EqdescPadIsOpen)
	{
		m_EqdescPadIsOpen = false;
		this->removeChildByTag(1002, true);
	}

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

    CCLOG("tanCallBackFunc 391: %d-MAX_NPC: %d", Player[CLIENT_PLAYER_INDEX].m_nIndex, MAX_NPC);

	int index = Player[CLIENT_PLAYER_INDEX].m_nIndex;
	if (index > 0 && index < MAX_NPC && Npc[index].m_BaiTan)
	{
		/*if (g_GameWorld)
			g_GameWorld->OpenLockScene();*/
        CCLOG("GDI_PLAYER_TRADE KuiItemVN 395: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
		g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE, (long)(&m_ShopName), 0);

		/*ZeroMemory(nSprName, sizeof(nSprName));
		t_sprintf(nSprName, "\\ui\\item\\btn_sell.spr");
		g_StrLower(nSprName);
		bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_kuai_normal = CCSprite::createWithTexture(bgCur);
		bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_kuai_select = CCSprite::createWithTexture(bgCur);*/
		
		CCSprite* sprite_kuai_normal = CCSprite::create("ui/gameworld/UiItem/btn_huyban1.png");
		CCSprite* sprite_kuai_select = CCSprite::create("ui/gameworld/UiItem/btn_huyban2.png");

		if (kuaiConfirm)
		{
			kuaiConfirm->setNormalImage(sprite_kuai_normal);
			kuaiConfirm->setSelectedImage(sprite_kuai_select);
            //g_GameWorld->startplayershopCallback(index, "Y");
		}
        else
        {
            //g_GameWorld->startplayershopCallback(index, "N");
        }
        

		return;
	}

	int m_IsSetPrice = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 1); //摆摊物品的数量
    CCLOG("m_IsSetPrice: %d", m_IsSetPrice);
	if (m_IsSetPrice <= 0)
	{
		ccMessageBox_new("Chưa định giá vật phẩm!", "Thông báo");
		return;
	}
	if (!strlen(m_ShopName))
		Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetstrInfo(STR_SHOP_NAME, m_ShopName);

	if (!strlen(m_ShopName))
	{
		ccMessageBox_new("Chưa nhập tên cửa hàng!", "Thông báo");
		return;
	}
    CCLOG("GDI_PLAYER_TRADE: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
    int debug = 0;
    debug = g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE, (long)(&m_ShopName), true);
    CCLOG("KuiItemVN 442 debug: %d ", debug);
	if (g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE, (long)(&m_ShopName), true))
	{//摆摊成功 开启创建锁住屏幕

		/*CCLayer * sItemsLayer = KuiLockscree::create(this,callfuncN_selector(KuiItem::closelockPadCallback));
		this->addChild(sItemsLayer,ORDER_UI_DIALOD,100);*/
		/*if (g_GameWorld)
			g_GameWorld->OpenLockScene();*/
        
/*		ZeroMemory(nSprName, sizeof(nSprName));
		t_sprintf(nSprName, "\\ui\\item\\btn_selling.spr");
		g_StrLower(nSprName);
        CCLOG("GDI_PLAYER_TRADE 452: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
		bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_kuai_normal = CCSprite::createWithTexture(bgCur);
		bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_kuai_select = CCSprite::createWithTexture(bgCur);
        CCLOG("GDI_PLAYER_TRADE 461: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
*/		

		CCSprite* sprite_kuai_normal = CCSprite::create("ui/gameworld/UiItem/btn_huyban1.png");
		CCSprite* sprite_kuai_select = CCSprite::create("ui/gameworld/UiItem/btn_huyban2.png");

		if (kuaiConfirm)
		{
            CCLOG("kuaiConfirm 466: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
			kuaiConfirm->setNormalImage(sprite_kuai_normal);
			kuaiConfirm->setSelectedImage(sprite_kuai_select);
            //ccMessageBox_new("Dang bay ban!", "Thông báo");
            //g_GameWorld->startplayershopCallback(index, "Y");
		}
        else
        {
            //g_GameWorld->startplayershopCallback(index, "N");
        }
	}
	else
	{
        CCLOG("ccMessageBox_new 469 GDI_PLAYER_TRADE: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
        ccMessageBox_new("Không thể buôn bán vật phẩm!", "Thông báo");
	}
}


void KuiItemVN::gaoCallBackFunc(CCObject* pSender)
{
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan)
		return;

	if (m_savemoneyPadIsOpen)
	{
		m_savemoneyPadIsOpen = false;
		this->removeChildByTag(1003, true);
	}
	if (m_gaoPadIsOpen)
	{
		m_gaoPadIsOpen = false;
		this->removeChildByTag(1004, true);
	}
	char str[128] = { 0 };
	t_sprintf(str, "%s", translate(strCoreInfo["InputStoreName"].c_str()).c_str());
    //strcpy(g_GameWorld->mPlayerShopName, str);
    
	CCLayer* savemonyLayer = KuigetStringVN::create(str, 1, 36, NULL, NULL, 3, this, callfuncN_selector(KuiItemVN::closegaoPadCallback), 1);
	m_gaoPadIsOpen = true;
	this->addChild(savemonyLayer, 2, 1004);
}


void KuiItemVN::closegaoPadCallback(CCNode* pNode)
{
	if (pNode)
    {
        t_sprintf(m_ShopName, pNode->GetTagbyKey().c_str());
        t_sprintf(g_GameWorld->mPlayerShopName, pNode->GetTagbyKey().c_str());
    }
		

	m_gaoPadIsOpen = false;
}



void KuiItemVN::UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer,KUiDraggedObject no) {
	Size n_TempS = nItemSpr->getContentSize();

	if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
	{
		if (n_TempS.height > 50)
			if(n_TempS.width < 30)
				nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
			else if (n_TempS.width < 50)
				nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
			else
				nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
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

void KuiItemVN::UpdateData()
{
	nstrCurSelItemKey = "";
	_ItemData::iterator it;
	for (it = m_ItemData.begin(); it != m_ItemData.end(); it++)
	{
		if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
		{
			char nKey[64];
			sprintf(nKey, "item_%u_color", Item[it->second.uId].GetID()/*,it->second.DataX,it->second.DataY*/);
			std::string nColorKey = nKey;
			ParentNode_Item->removeChildByTagKey(nColorKey, true);
			sprintf(nKey, "item_%u", Item[it->second.uId].GetID()/*,it->second.DataX,it->second.DataY*/);
			std::string nItemKey = nKey;
			ParentNode_Item->removeChildByTagKey(nItemKey, true);
		}
	}
	m_ItemData.clear();

	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		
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
			if (Item && pObjs[i].Obj.uId > 0 && pObjs[i].Obj.uId < MAX_ITEM)
			{
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath, sizeof(nItemSprPath));

				if (!Item[pObjs[i].Obj.uId].GetImagePath())
				{
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
				}
				else
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());

				if(Item[pObjs[i].Obj.uId].GetDurability() == 0 || Item[pObjs[i].Obj.uId].GetDurability() == 1) //fix by tuanln
					t_sprintf(nItemSprPath, "%s", "\\spr\\item\\equip\\brokenequip.spr");//cuc sat

				if (nItemSprPath[0])
				{
					g_StrLower(nItemSprPath);
					int m_nWidth, m_nHeight, nFrams;
					CCTexture2D* bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur == NULL)
						return;
					char nItemKey[64];
					ZeroMemory(&nItemKey, sizeof(nItemKey));
					sprintf(nItemKey, "item_%u", Item[pObjs[i].Obj.uId].GetID()/*,no.DataX,no.DataY*/);
					std::string nKey = nItemKey;
					CCSprite* nItemSpr = (CCSprite*)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						ParentNode_Item->addChild(nItemSpr, 1);

						if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0, 0));
							stuckCountlabel->setPosition(ccp(15, -10));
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
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

					strcat(nItemKey, "_color");
					std::string nColorKey = nItemKey;

					KuiEffect* ncolorLayer = (KuiEffect*)ParentNode_Item->getChildByTagKey(nColorKey);
					if (!ncolorLayer)
					{
						CCSize _ccSize = CCSizeMake(no.DataW * ITEM_CELL_SIZE - 2, no.DataH * ITEM_CELL_SIZE - 2);
						
						ccColor4B _ccColor = ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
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

						ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItemVN::layerCallBakc));
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0, 0));
						ParentNode_Item->addChild(ncolorLayer, 0);
					}

					UpdateItemImage(nItemSpr, ncolorLayer, no);

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId = no.uId;
					Obj.Region.h = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_TAKE_WITH;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
					//if (eProp == IIEP_NORMAL) //可用
					//else 
					if (eProp == IIEP_NOT_USEABLE )  //不可用
					{
						ccColor4B color_ = ccc4(97, 2, 0, 125); //ccc4(128, 0, 0,125);
						ncolorLayer->setDialogColor(color_);
					}
					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
					
					ccColor4B _ccColorTrade = ccc4(173, 181, 121, 121);//color trade
					if (Item[pObjs[i].Obj.uId].GetTradePrice() > 0 && g_GameWorld->getPaintDinhGia() == 1)
						ncolorLayer->setDialogColor(_ccColorTrade);
					
				}
			}
		}
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}
}

int KuiItemVN::AddObject(KUiDraggedObject* pObject)
{
	if (!pObject) return false;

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
		{
			t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
		}
		else
			t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());

		if(Item[pObject->uId].GetDurability() == 0 || Item[pObject->uId].GetDurability() == 1) //fix by tuanln
			t_sprintf(nItemSprPath, "%s", "\\spr\\item\\equip\\brokenequip.spr");//cuc sat

		if (nItemSprPath[0])
		{
			g_StrLower(nItemSprPath);
			int m_nWidth, m_nHeight, nFrams;
			CCTexture2D* bgCur = NULL;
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
			CCSprite* nItemSpr = (CCSprite*)ParentNode_Item->getChildByTagKey(nKey);
			if (!nItemSpr)
			{
				nItemSpr = CCSprite::createWithTexture(bgCur);
				nItemSpr->setTagbyKey(nKey);
				if (nIsLock)
					ParentNode_Item->addChild(nItemSpr, 0);
				else
					ParentNode_Item->addChild(nItemSpr, 1);

				if (Item[pObject->uId].GetGenre() != item_equip && Item[pObject->uId].IsStack())
				{//不是装备 可叠加物品
					char stack[32];
					t_sprintf(stack, "%d", Item[pObject->uId].GetStackNum());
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
			//开始填充书库
			m_ItemData[nKey].uGenre = pObject->uGenre;
			m_ItemData[nKey].uId = pObject->uId;
			m_ItemData[nKey].nindex = 0;
			m_ItemData[nKey].DataX = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
			m_ItemData[nKey].DataY = pObject->DataY;     //包袱中的起点Y位置
			m_ItemData[nKey].DataW = pObject->DataW; //物品的高度(占用了多少个格子)
			m_ItemData[nKey].DataH = pObject->DataH;//物品的宽度(占用了多少个格子)
			m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

			ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
			strcat(nItemKey, "_color");
			std::string  nColorKey = nItemKey;

			KuiEffect* ncolorLayer = (KuiEffect*)ParentNode_Item->getChildByTagKey(nColorKey);
			if (!ncolorLayer)
			{
				CCSize _ccSize = CCSizeMake(no.DataW * ITEM_CELL_SIZE - 2, no.DataH * ITEM_CELL_SIZE - 2);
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

				ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItemVN::layerCallBakc));
				ncolorLayer->setTagbyKey(nColorKey);
				ncolorLayer->setAnchorPoint(ccp(0, 0));

				if (nIsLock)
					ParentNode_Item->addChild(ncolorLayer, 1);
				else
					ParentNode_Item->addChild(ncolorLayer, 0);
			}

			UpdateItemImage(nItemSpr, ncolorLayer, no);

			KUiObjAtContRegion	Obj;
			Obj.Obj.uGenre = no.uGenre;
			Obj.Obj.uId = no.uId;
			Obj.Region.h = Obj.Region.v = 0;
			Obj.Region.Width = Obj.Region.Height = 0;
			Obj.nContainer = UOC_ITEM_TAKE_WITH;

			ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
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
			
				ccColor4B _ccColorTrade = ccc4(173, 181, 121, 121);//color trade
			if (Item[pObject->uId].GetTradePrice() > 0 && g_GameWorld->getPaintDinhGia() == 1)
				ncolorLayer->setDialogColor(_ccColorTrade);
			
		}
	}
	return true;
}


void KuiItemVN::onTouchItem(CCTouch* pTouch)
{

	if (!pTouch) return;
    //ccMessageBox_new("KuiItemVN::onTouchItem 916");
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处

    location.x += _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM / 2;
    location.y += _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM;

	CCSprite* SkillNode = NULL;
	KuiEffect* nCurColorlayer = NULL;
	bool isthis = false;

	_ItemData::iterator it;
	for (it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId > 0 && it->second.uId < MAX_ITEM)//0->1024
		{////重置某技能的加成
			char nKey[64];
			sprintf(nKey, "item_%u_color", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect*)ParentNode_Item->getChildByTagKey(nColorKey);
			sprintf(nKey, "item_%u", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nItemKey = nKey;
			SkillNode = (CCSprite*)ParentNode_Item->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (getRect(nCurColorlayer, 0).containsPoint(location))
				{//点中了
					if (SkillNode)
					{
						SkillNode->setColor(Color3B::RED);
						nstrCurSelItemKey = nItemKey;
						isthis = true;

						//KUiPlayerGameTime	pInfo;
						//memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						//ZeroMemory(&pInfo, sizeof(pInfo));

						//if (g_pCoreShell)
						//	g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);   //记录打开窗口的秒数
						//unsigned int  nBakChickTime_ = SkillNode->getCustomTag();
						//if (nBakChickTime_ > 0 && pInfo.npTime - nBakChickTime_ <= 2)
						//{//间隔２秒 双击
						//	//chuanCallBackFunc(SkillNode);
						//	//ccMessageBox_new("双击");
						//	return true;
						//}
						//SkillNode->setCustomTag(pInfo.npTime);
                        

						if (nBtnLayerNode)
							((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nItemKey]);

						KUiItemdObject nTempItemData;
						ZeroMemory(&nTempItemData, sizeof(nTempItemData));
						m_ItemData[nstrCurSelItemKey].nRect = getRect(nCurColorlayer, 0);
						nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
						m_ItemData[nstrCurSelItemKey].nindex = -1;
                        //show thong tin item
                        //tao thong tin item tu 1 item co tat ca o day
						//dat vi tri cua skill node theo toa do x va y tu nRect cua item
						m_ItemData[nItemKey].nRect.origin.x = m_ItemData[nstrCurSelItemKey].nRect.origin.x - 62;
						//m_ItemData[nItemKey].nRect.origin.x = 630.0f;
						//m_ItemData[nItemKey].nRect.origin.y = 415.0f; 
						//m_ItemData[nItemKey].nRect.origin.x = m_origin_bak.x-200;
						//m_ItemData[nItemKey].nRect.origin.y = m_origin_bak.y;
						CCLayer* sDescLayer = KuiItemdescVN::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiItemVN::closeItemPadCallback), ITEM_DESC_TPEY_SHOWMONEY, BTN_ITME_BAOFU);
						m_descPadIsOpen = true;

						//if (nBtnLayerNode)
						//	((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);

						this->addChild(sDescLayer, 3, 1001);

						float x = ((KuiItemdescVN*)sDescLayer)->getBak_x();

						if (x < origin.x)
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
								Size nTempSize = Size(0, 0);
								if (sDescLayer)
									nTempSize = ((KuiItemdescVN*)sDescLayer)->getLayerSize();

								float _bak_x = m_ItemData[nstrCurSelItemKey].nRect.origin.x;
								//nTempItemData.nRect.origin.x = m_ItemData[nstrCurSelItemKey].nRect.origin.x + nTempSize.width + Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth() * ITEM_CELL_SIZE;
								//toa do moi
								nTempItemData.nRect.origin.x = m_ItemData[nstrCurSelItemKey].nRect.origin.x - 320; 
								
								//nTempItemData.nRect.origin.x = 320.0f;
								//nTempItemData.nRect.origin.y = 415.0f; 
								//nTempItemData.nRect.origin.x = m_origin_bak.x-520;
								//nTempItemData.nRect.origin.y = m_origin_bak.y; 
								
								nTempItemData.DataW = Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth();
								CCLayer* sTempLayer = KuiItemdescVN::create(nTempItemData, this, callfuncN_selector(KuiItemVN::closeItemPadCallback), ITEM_DESC_TPEY_HAVE_EQ);
								//恢复原来的数据
								nTempItemData.nRect.origin.x = _bak_x;
								m_EqdescPadIsOpen = true;
								this->addChild(sTempLayer, 2, 1002); 
							}
						}
					}
				}
				else
				{
					if (!isthis)
					{
						nstrCurSelItemKey = "";
						if (nBtnLayerNode)
							((KuiBtnControl*)nBtnLayerNode)->UpItemData(NULL);
					}

					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //默认颜色
				}
			}

		}
	}//end for

}

void KuiItemVN::closeItemPadCallback(CCNode* pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
	m_EqdescPadIsOpen = false;
	this->removeChildByTag(1002);
	//m_selectedNode = NULL;
	//_ClickedCount = 0;
	//m_doubleClick = NULL;
}
CCRect KuiItemVN::getRect(KuiEffect* pNode, int i)
{
	CCRect  rc;

	if (!pNode)  return rc;

	rc.origin = pNode->getDialogPosition() * this->getScale();
	rc.size = pNode->getDialogSize() * this->getScale();
	rc.origin.x = m_origin.x * this->getScale() - m_size.width * this->getScale() / 2 + rc.origin.x;
	rc.origin.y = m_origin.y * this->getScale() - m_size.height * this->getScale() / 2 + rc.origin.y + _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIITEM;

	return rc;
}
void KuiItemVN::draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags)
{
	if (isOpen && g_pCoreShell)
	{
		m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
		m_nXu = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
		char nPointCount[64];
		if (pMoneyLabel)
		{
			if (m_nMoney < 10000)
				t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nMoney, MoneyDescType(moneyunit_money).c_str());
			else
			{
				int vPrice = m_nMoney / 10000;
				int lPrice = m_nMoney % 10000;
				if (lPrice == 0)
					t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
				else
					t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());
			}
			pMoneyLabel->setString(nPointCount);
		}
		if (pXuLabel)
		{
			if (m_nXu < 10000)
				t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nXu, MoneyDescType(moneyunit_xu).c_str());
			else
			{
				int vPrice = m_nXu / 10000;
				int lPrice = m_nXu % 10000;
				if (lPrice == 0)
					t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_xu).c_str());
				else
					t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_xu).c_str());
			}
			pXuLabel->setString(nPointCount);
		}

		if (pJifenLabel)
		{
			int m_Jifen = Player[CLIENT_PLAYER_INDEX].m_cTask.GetSaveVal(192);
			if (m_Jifen < 10000)
				t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_Jifen, MoneyDescType(moneyunit_jifen).c_str());
			else
			{
				int vPrice = m_Jifen / 10000;
				int lPrice = m_Jifen % 10000;
				if (lPrice == 0)
					t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_jifen).c_str());
				else
					t_sprintf(nPointCount, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_jifen).c_str());
			}
			pJifenLabel->setString(nPointCount);
		}
		//gioi han mua duoc pham
		if (pLimitItemLabel)
		{
			char pInfo[64]={0};
			int nItemCount = g_pCoreShell->GetGameData(GDI_ITEM_LIMIT_NUM, 1, 1);
			t_sprintf(pInfo, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_LIMIT_ITEM"), nItemCount); 
			pLimitItemLabel->setString(pInfo);
			if (nItemCount >= 50)
				pLimitItemLabel->setColor(Color3B::RED);
			else
				pLimitItemLabel->setColor(Color3B::GREEN);
		}

		if (g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOXEX_OPEN, 0))
			m_nIstrue = true;
		else
			m_nIstrue = false;
	}
}

void KuiItemVN::postplayershopCallback(int p_dwNpcID, char p_playername[64], char p_shopname[64]) {
    // Create a JSON object
    Document document;
    document.SetObject();
    char buf_npcID[64];
    sprintf(buf_npcID, "%d", p_dwNpcID);
    INT intValue = p_dwNpcID;
    UINT uintValue = static_cast<UINT>(intValue);
    // Add data to the JSON object
    
    char strAcc[32];
    char strPas[64];
    char c_psWd[64];
    char strRole[32];
    
    ZeroMemory(strAcc, sizeof(strAcc));
    ZeroMemory(strPas, sizeof(strPas));
    ZeroMemory(c_psWd, sizeof(c_psWd));
    ZeroMemory(strRole, sizeof(strRole));
    std::string psWd;
    KIniFile accinfo;
    if (accinfo.Load(ACC_FILE_PATH, true))
    {
        accinfo.GetString("info", "role", "", strRole, sizeof(strRole));
        accinfo.GetString("info", "acc", "", strAcc, sizeof(strAcc));
        accinfo.GetString("info", "pas", "", c_psWd, sizeof(c_psWd));
        accinfo.Clear();
    }
    //CCLOG("c_psWd: %s", c_psWd);
    KSG_StringToMD5String(strPas, c_psWd);
    //CCLOG("strPas: %s", strPas);
    rapidjson::Value PlayerID(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerName(strRole, document.GetAllocator());
    rapidjson::Value PlayerShopId(buf_npcID, document.GetAllocator());
    rapidjson::Value PlayerShopName(strRole, document.GetAllocator());
    
    char buf_local[64];
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_ID);
    rapidjson::Value item_m_ID(buf_local, document.GetAllocator());
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Genre);//int
    rapidjson::Value item_Genre(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Detail);
    rapidjson::Value item_Detail(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Particur);
    rapidjson::Value item_Particur(buf_local, document.GetAllocator());
    
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Series);//he gi
    rapidjson::Value item_Series(buf_local, document.GetAllocator());
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Level);//int
    rapidjson::Value item_Level(buf_local, document.GetAllocator());
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_btPlace);
    rapidjson::Value item_Place(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_btX);
    rapidjson::Value item_btnX(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_btY);
    rapidjson::Value item_btnY(buf_local, document.GetAllocator());
    
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Luck);
    rapidjson::Value item_Luck(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[0]);//int sat thuong min
    rapidjson::Value item_MagicLevel1(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[1]);//sat thuong max
    rapidjson::Value item_MagicLevel2(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[2]);//do chinh xac
    rapidjson::Value item_MagicLevel3(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[3]);//do ben
    rapidjson::Value item_MagicLevel4(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[4]);//
    rapidjson::Value item_MagicLevel5(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_MagicLevel[5]);
    rapidjson::Value item_MagicLevel6(buf_local, document.GetAllocator());
    
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[0]);//int
    rapidjson::Value item_RongMagicLev1(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[1]);
    rapidjson::Value item_RongMagicLev2(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[2]);
    rapidjson::Value item_RongMagicLev3(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[3]);
    rapidjson::Value item_RongMagicLev4(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[4]);
    rapidjson::Value item_RongMagicLev5(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_RongMagicLev[5]);
    rapidjson::Value item_RongMagicLev6(buf_local, document.GetAllocator());

    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Version);//int
    rapidjson::Value item_Version(buf_local, document.GetAllocator());
    sprintf(buf_local, "%u", g_GameWorld->itemPlayerShop.m_sInfo[0].m_RandomSeed);
    rapidjson::Value item_RandomSeed(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_GoldId);
    rapidjson::Value item_GoldId(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_IsBaiJin);
    rapidjson::Value item_IsBaiJin(buf_local, document.GetAllocator());
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_StackNum);
    rapidjson::Value item_StackNum(buf_local, document.GetAllocator());
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_EnChance);
    rapidjson::Value item_EnChance(buf_local, document.GetAllocator());
    
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Point);//int
    rapidjson::Value item_Point(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bYear);
    rapidjson::Value item_Time_Year(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bMonth);
    rapidjson::Value item_Time_Month(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bDay);
    rapidjson::Value item_Time_Day(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bHour);
    rapidjson::Value item_Time_Hour(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Time.bMin);
    rapidjson::Value item_Time_Min(buf_local, document.GetAllocator());
    
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Rongpiont);//int
    rapidjson::Value item_Rongpiont(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_IsWhere);
    rapidjson::Value item_IsWhere(buf_local, document.GetAllocator());
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_IsCanUse);
	rapidjson::Value item_IsCanUse(buf_local, document.GetAllocator());
 //   sprintf(buf_local, "%s", g_GameWorld->itemPlayerShop.m_sInfo[0].nShopName);
 //fix playershop
    rapidjson::Value item_ShopName(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_nIdx);
    rapidjson::Value item_nIdx(buf_local, document.GetAllocator());
    sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].m_uPrice);
    rapidjson::Value item_uPrice(buf_local, document.GetAllocator());
    sprintf(buf_local, "%02X", g_GameWorld->itemPlayerShop.m_sInfo[0].m_Model);//int
    rapidjson::Value item_Model(buf_local, document.GetAllocator());
    //g_GameWorld->mItemName
    sprintf(buf_local, "%s", g_GameWorld->mItemName);//int
    rapidjson::Value item_mItemName(buf_local, document.GetAllocator());
    rapidjson::Value item_AttribType[6];
    rapidjson::Value item_AttribName[6];
    rapidjson::Value item_nValue0[6];
    rapidjson::Value item_nValue0Name[6];
    rapidjson::Value item_nValue1[6];
    rapidjson::Value item_nValue1Name[6];
    rapidjson::Value item_nValue2[6];
    rapidjson::Value item_nValue2Name[6];
    rapidjson::Value attribTypeValue;
    rapidjson::Value nValue0;
    rapidjson::Value nValue1;
    rapidjson::Value nValue2;
    
    
    rapidjson::Value UsName(strAcc, document.GetAllocator());
    rapidjson::Value PsWord(strPas, document.GetAllocator());
    
    document.AddMember("PlayerID", PlayerID, document.GetAllocator());
    document.AddMember("PlayerName", PlayerName, document.GetAllocator());
    document.AddMember("PlayerShopId", PlayerShopId, document.GetAllocator());
    document.AddMember("PlayerShopName", PlayerShopName, document.GetAllocator());
    
    document.AddMember("m_ID", item_m_ID, document.GetAllocator());
    document.AddMember("Genre", item_Genre, document.GetAllocator());
    document.AddMember("Detail", item_Detail, document.GetAllocator());
    document.AddMember("Particur", item_Particur, document.GetAllocator());
    
    document.AddMember("Series", item_Series, document.GetAllocator());
    document.AddMember("Level", item_Level, document.GetAllocator());
    document.AddMember("Place", item_Place, document.GetAllocator());
    document.AddMember("btnX", item_btnX, document.GetAllocator());
    document.AddMember("btnY", item_btnY, document.GetAllocator());
    
    document.AddMember("Luck", item_Luck, document.GetAllocator());
    document.AddMember("MagicLevel1", item_MagicLevel1, document.GetAllocator());
    document.AddMember("MagicLevel2", item_MagicLevel2, document.GetAllocator());
    document.AddMember("MagicLevel3", item_MagicLevel3, document.GetAllocator());
    document.AddMember("MagicLevel4", item_MagicLevel4, document.GetAllocator());
    document.AddMember("MagicLevel5", item_MagicLevel5, document.GetAllocator());
    document.AddMember("MagicLevel6", item_MagicLevel6, document.GetAllocator());
    
    document.AddMember("RongMagicLev1", item_RongMagicLev1, document.GetAllocator());
    document.AddMember("RongMagicLev2", item_RongMagicLev2, document.GetAllocator());
    document.AddMember("RongMagicLev3", item_RongMagicLev3, document.GetAllocator());
    document.AddMember("RongMagicLev4", item_RongMagicLev4, document.GetAllocator());
    document.AddMember("RongMagicLev5", item_RongMagicLev5, document.GetAllocator());
    document.AddMember("RongMagicLev6", item_RongMagicLev6, document.GetAllocator());
    
    document.AddMember("Version", item_Version, document.GetAllocator());
    document.AddMember("RandomSeed", item_RandomSeed, document.GetAllocator());
    document.AddMember("GoldId", item_GoldId, document.GetAllocator());
    document.AddMember("IsBaiJin", item_IsBaiJin, document.GetAllocator());
    document.AddMember("StackNum", item_StackNum, document.GetAllocator());
    document.AddMember("EnChance", item_EnChance, document.GetAllocator());
    
    document.AddMember("Point", item_Point, document.GetAllocator());
    document.AddMember("Time_Year", item_Time_Year, document.GetAllocator());
    document.AddMember("Time_Month", item_Time_Month, document.GetAllocator());
    document.AddMember("Time_Day", item_Time_Day, document.GetAllocator());
    document.AddMember("Time_Hour", item_Time_Hour, document.GetAllocator());
    document.AddMember("Time_Min", item_Time_Min, document.GetAllocator());
    
    document.AddMember("Rongpiont", item_Rongpiont, document.GetAllocator());
    document.AddMember("IsWhere", item_IsWhere, document.GetAllocator());
    document.AddMember("IsCanUse", item_IsCanUse, document.GetAllocator());
    document.AddMember("ShopName", item_ShopName, document.GetAllocator());
    document.AddMember("nIdx", item_nIdx, document.GetAllocator());
    document.AddMember("uPrice", item_uPrice, document.GetAllocator());
    document.AddMember("Model", item_Model, document.GetAllocator());
    document.AddMember("ItemName", item_mItemName, document.GetAllocator());

 //fix playershop
/*    
    char attributeN [32];
    char mValue0 [16];
    char mValue1 [16];
    char mValue2 [16];
    for (int i = 0; i <6; i++) {
        sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].nAttribType[i]);
        item_AttribType[i].SetString(buf_local, document.GetAllocator());
        sprintf(attributeN, "nAttribType_%d", i);
        item_AttribName[i].SetString(attributeN, document.GetAllocator());
        document.AddMember(rapidjson::StringRef(item_AttribName[i].GetString()), item_AttribType[i], document.GetAllocator());

        sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].nValue0[i]);
        item_nValue0[i].SetString(buf_local, document.GetAllocator());
        sprintf(mValue0, "nValue0_%d", i);
        item_nValue0Name[i].SetString(mValue0, document.GetAllocator());
        document.AddMember(rapidjson::StringRef(item_nValue0Name[i].GetString()), item_nValue0[i], document.GetAllocator());

        sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].nValue1[i]);
        item_nValue1[i].SetString(buf_local, document.GetAllocator());
        sprintf(mValue1, "nValue1_%d", i);
        item_nValue1Name[i].SetString(mValue1, document.GetAllocator());
        document.AddMember(rapidjson::StringRef(item_nValue1Name[i].GetString()), item_nValue1[i], document.GetAllocator());

        sprintf(buf_local, "%d", g_GameWorld->itemPlayerShop.m_sInfo[0].nValue2[i]);
        item_nValue2[i].SetString(buf_local, document.GetAllocator());
        sprintf(mValue2, "nValue2_%d", i);
        item_nValue2Name[i].SetString(mValue2, document.GetAllocator());
        document.AddMember(rapidjson::StringRef(item_nValue2Name[i].GetString()), item_nValue2[i], document.GetAllocator());
    }
*/
    
    
    document.AddMember("UsName", UsName, document.GetAllocator());
    document.AddMember("PsWord", PsWord, document.GetAllocator());
    // Convert the JSON object to a string
    StringBuffer buffer;
    Writer<StringBuffer> writer(buffer);
    document.Accept(writer);

    std::string jsonString = buffer.GetString();
    
    HttpRequest* request = new HttpRequest();
    request->setUrl("https://volam1ctcmobile.com/api/post-item-player-shop");
    request->setRequestType(HttpRequest::Type::POST);
    request->setRequestData(jsonString.c_str(), jsonString.length());
    //CCLOG("jsonString Insert Update: %s", jsonString.c_str());
    // Set headers if needed
    request->setHeaders({ "Content-Type: application/json" });

    // Set the callback function to handle the API response
    request->setResponseCallback([this, uintValue](HttpClient* client, HttpResponse* response) {
        if (!response) {
            // Handle error
            return;
        }

        if (!response->isSucceed()) {
            // Handle API error
            return;
        }

        // Process the API response
        std::vector<char>* buffer = response->getResponseData();
        std::string responseString(buffer->begin(), buffer->end());

        // Parse the response JSON
        Document responseJson;
        responseJson.Parse(responseString.c_str());
        //CCLOG("responseString: %s" ,responseString.c_str());
        rapidjson::Document documentres;
        documentres.Parse(responseString.c_str());
        if(documentres.HasMember("Data"))
        {
            //CCLOG("HasMember Data");
            const rapidjson::Value& data = documentres["Data"];
            if (data.IsArray() && data.Size() > 0)
            {
                //CCLOG("data 6175 data.Size(): %d-uintValue: %d", data.Size(), uintValue);
                //unsigned int dwid = p_dwNpcID;
                const rapidjson::Value& obj_dwid = data[0];
                //obj_dwid["PLAYER_SHOP_ID"].GetInt();
                if(obj_dwid["ERROR"].GetInt() >= 1)
                {
                    //ccMessageBox_new("Dinh gia vat pham thanh cong!");
                    char nSprName[128] = { 0 };
                    ZeroMemory(nSprName, sizeof(nSprName));
                    sprintf(nSprName, translate(strCoreInfo["G_STR_SET_PRICE"].c_str()).c_str(), g_GameWorld->mItemName);
                    ccMessageBox_new(nSprName);
                }
                else
                {
                    ccMessageBox_new("Định giá vật phẩm thất bại, vật phẩm đã tồn tại hoặc bị lỗi");
                }
            }
            else
            {
                ccMessageBox_new("Định giá vật phẩm lỗi!");
            }
            
        }
        // Handle the response data
        // ...
    });

    // Send the API request
    HttpClient::getInstance()->send(request);
    request->release();

}

//std::string KgameWorldVN::convertListToJsonString(const std::vector<std::string>& list) {
//    // Create a JSON array
//    Document document;
//    document.SetArray();
//
//    // Add elements to the JSON array
//    for (const auto& item : list) {
//        rapidjson::Value value(item.c_str(), document.GetAllocator());
//        document.PushBack(value, document.GetAllocator());
//    }
//
//    // Convert the JSON array to a string
//    StringBuffer buffer;
//    Writer<StringBuffer> writer(buffer);
//    document.Accept(writer);
//
//    return buffer.GetString();
//}


