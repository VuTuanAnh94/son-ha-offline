#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiItem.h"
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

KuiItem::KuiItem()
{
	ZeroMemory(&_handData,sizeof(_handData));
	handNode = NULL;
	_isTouchItem = false;
	isMove = false;
	//m_isClicked = false;
	__TouchModel = true;
	__isCanMove  = true;
	m_bScrolling = false;
	isOpen = false;
//	memset(m_ItemData,0,sizeof(KUiItemdObject) * 60);
	pMoneyLabel       = NULL;
	pLimitItemLabel  = NULL;
	pXuLabel          = NULL;
	pJifenLabel      = NULL;
	colorLayer        = NULL;
	//m_doubleClick = NULL;
	//m_selectedNode = NULL;
	m_ItemData.clear();
	m_nMoney = 0;
	m_nXu = 0;
	m_nNumObjects = 0;
	m_StartPos.x=0;
	m_StartPos.y=0;
	nBakChickTime=0;
	m_descPadIsOpen = false;
	m_EqdescPadIsOpen = false;
	m_TempPadIsOpen=false;
	savemenu = NULL;
	nstrCurSelItemKey ="";
	m_MovePosX  = 0;
	m_nIstrue   =false;
	m_BtnKind   =BTN_ITME_BAOFU;
}

KuiItem::~KuiItem()
{
	isOpen = false;
	pMoneyLabel  = NULL;
	pLimitItemLabel  = NULL;
	colorLayer        = NULL;
	m_ItemData.clear();
	//if (red)
	//   red->release();
	m_descPadIsOpen = false;
	m_EqdescPadIsOpen = false;
	m_savemoneyPadIsOpen = false;
	m_TempPadIsOpen=false;
}

//创建确定弹出框
KuiItem * KuiItem::create(int nBtnKind,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiItem * popLayer = KuiItem::create();
	popLayer->m_BtnKind = nBtnKind;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiItem::init()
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
	m_origin_bak=m_origin = spriteBox->getPosition();      //背景的相对整个屏幕的位置
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	//this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiItem::addDialogData()
{
	if  (!g_pCoreShell) return;

	m_pUiLayer = Layer::create();
	ParentNode_Item->addChild(m_pUiLayer);

	//手上的节点
	handNode = CCSprite::create(); //"64x64.png"
	handNode->setContentSize(Size(32,64));
	handNode->setAnchorPoint(Vec2(0,0));
	handNode->setPosition(Vec2(0, 0));
	handNode->setVisible(false);
	ParentNode_Item->addChild(handNode,500);


	m_StartPos.x =24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =72;//+ITEM_CELL_SIZE/2;

    pMoneyLabel = LabelTTF::create("", _language_FontPath, __FontSize);
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	pMoneyLabel->setPosition(ccp(60,128));
	ParentNode_Item->addChild(pMoneyLabel,1);

	pXuLabel = LabelTTF::create("", _language_FontPath, __FontSize);
	pXuLabel->setAnchorPoint(ccp(0,0));
	pXuLabel->setPosition(ccp(60,105));
	ParentNode_Item->addChild(pXuLabel,1);
	
	pJifenLabel = LabelTTF::create("0", _language_FontPath, __FontSize);
	pJifenLabel->setAnchorPoint(ccp(0, 0));
	pJifenLabel->setPosition(ccp(60, 88));
	ParentNode_Item->addChild(pJifenLabel, 1);


	KUiObjAtRegion* pObjs = NULL;
	int nCount   = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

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
			no.uId    = pObjs[i].Obj.uId;
			no.DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
			no.DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
			no.DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObjs[i].Obj.uId);

				char nItemSprPath[256];
				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
				if  (Item[pObjs[i].Obj.uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
				else
				   t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if  (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,Item[pObjs[i].Obj.uId].GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth,m_nHeight,nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur==NULL)
						return;
					char nItemKey[64];
					sprintf(nItemKey,"item_%u",Item[pObjs[i].Obj.uId].GetID()/*,no.DataX ,no.DataY*/);
					std::string nKey =nItemKey;
					Sprite *nItemSpr = (Sprite *)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);

						if (nIsLock)
							ParentNode_Item->addChild(nItemSpr,0);
						else
							ParentNode_Item->addChild(nItemSpr,1);

						if  (Item[pObjs[i].Obj.uId].GetGenre()!=item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack,"%d",Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0,0));
							stuckCountlabel->setPosition(ccp(0,0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel,1);
						}
					}
					//开始填充书库
					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_ItemData[nKey].uId    = pObjs[i].Obj.uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nKey].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
					m_ItemData[nKey].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
					m_ItemData[nKey].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

					//ccColor4B color = ccc4(112, 128, 144, 150); //112, 128, 144
					//t_sprintf(nItemKey,"color_%d",i+1);
					strcat(nItemKey,"_color");
					std::string nColorKey = nItemKey;

					KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
					if  (!ncolorLayer)
					{
						CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
						ccColor4B _ccColor = ccc4(0,93,57,120);// ccc4(112, 128, 144, 150);
						CCSize _ccPointOffset= CCSizeMake(0,0);
						int nTempColor=0;
                        if (Item[pObjs[i].Obj.uId].GetGenre()==item_equip)
						{
							if (Item[pObjs[i].Obj.uId].GetGoldId()>0)
							{
								if (Item[pObjs[i].Obj.uId].IsPlatina())
									nTempColor=3;//白金
								else
								    nTempColor=2;//黄金
							}
							if (Item[pObjs[i].Obj.uId].IsPurple()) //紫装
								nTempColor=1;
						}

						ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor, nTempColor,this,callfuncN_selector(KuiItem::layerCallBakc));
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0,0));

						if (nIsLock)
							ParentNode_Item->addChild(ncolorLayer,1);
						else
							ParentNode_Item->addChild(ncolorLayer,0);

					}
				
					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					
					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));

					//颜色层
					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					ncolorLayer->setDialogPosition(ccp(nCurX,m_size.height-nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId    = no.uId;
					Obj.Region.h   = Obj.Region.v = 0;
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
						ccColor4B color_ = ccc4(97,2,0,120);// ccc4(128, 0, 0, 125);
						ncolorLayer->setDialogColor(color_);
					}
					if (nIsLock)
						ncolorLayer->setDialogColor(ccc4(0,0,140,125));
				}
			}
		}
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}
	
}


void  KuiItem::layerCallBakc(CCNode *pNode)
{
    CCLOG("KONIS TEST");
}
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiItem::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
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
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiItem::buttonCallBackFunc));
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
	CCMenuItemSprite * zhengliConfirm = CCMenuItemSprite::create(sprite_zhengli_normal, sprite_zhengli_select, this, menu_selector(KuiItem::zhengCallBackFunc));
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
	CCMenuItemSprite * kuaiConfirm = CCMenuItemSprite::create(sprite_kuai_normal, sprite_kuai_select, this, menu_selector(KuiItem::kuaiCallBackFunc));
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
	CCMenuItemSprite * saveConfirm = CCMenuItemSprite::create(sprite_save_normal, sprite_save_select, this, menu_selector(KuiItem::saveMoneyCallBackFunc));
	//saveConfirm->setPosition(ccp(nStartPos.x+bgCur->getContentSize().width+2,nStartPos.y-(bgCur->getContentSize().height+2)*4));
	saveConfirm->setPosition(ccp(-sprite_save_select->getContentSize().width-5,0));
	CCMenu * menu = CCMenu::create(closeConfirm,/*itemchuanConfirm,itemdiuConfirm,itemxiuConfirm,itemmaiConfirm,itemchaiConfirm,itemcunConfirm,*/saveConfirm,kuaiConfirm,zhengliConfirm,/*itemLianConfirm,*/NULL);
	menu->setPosition(ccp(m_size.width/2,45));//菜单位置设置为弹出框左下
	//menu->setVisible(false);
	ParentNode_Item->addChild(menu);         //加到父层里

	 nBtnLayerNode = KuiBtnControl::create(0,NULL,this,callfuncN_selector(KuiItem::closePadCallback),m_BtnKind,0,CCSizeMake(42,m_size.height-200),ccp(m_size.width-15,m_size.height/2-130));
	 ParentNode_Item->addChild(nBtnLayerNode);   
     

	 CCSize nTempSize =CCSizeMake(60,27);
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
	 btnPageBox_7->setTitleFontSize(14);
	 btnPageBox_7->setTitleText(translate(strCoreInfo["Btn_Bag"].c_str()).c_str());
	 btnPageBox_7->setPosition(ccp(10+nTempSize.width/2,75));
	 btnPageBox_7->setTag(1);
	 btnPageBox_7->setTagbyKey("1");
	 btnPageBox_7->addTouchEventListener(this,toucheventselector(KuiItem::touchBtnEvent_zimudai));
	 m_pUiLayer->addChild(btnPageBox_7);

}

void KuiItem::touchBtnEvent_zimudai(CCObject *pSender, TouchEventType type)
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
					//	this->addChild(KuiWarnInfo::ccMessageBox_new("请选择一个物品!","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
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
				ZeroMemory(&pInfo,sizeof(pInfo));
				if (g_pCoreShell)
					g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0); //记录打开窗口的秒数
				unsigned int nBakChickTime = nBtnNode->getCustomTag();
				if (nBakChickTime > 0 && pInfo.npTime - nBakChickTime <= 2)//间隔２秒 双击
					return;
				nBtnNode->setCustomTag(pInfo.npTime);

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
				Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
				Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
				Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
				Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
				Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
				Obj.eContainer    = UOC_ITEM_TAKE_WITH;
				nstrCurSelItemKey="";
				if (g_pCoreShell)
					g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_equipmentex); 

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

void KuiItem::closePadCallback(CCNode *pNode)
{
	if  (!pNode) return;
    char nKey[64];
	switch(pNode->getTag())
	{
	case 1:
		{//拆分
			CCSprite *nItemSpr =(CCSprite *)ParentNode_Item->getChildByTagKey(pNode->GetTagbyKey());
			if (nItemSpr)
			{
				LabelTTF *stacklabel =(LabelTTF *)nItemSpr->getChildByTagKey("stack");
				if (stacklabel)
				{
					int nstackCount = Item[pNode->getCustomTag()].GetStackNum();
					t_sprintf(nKey,"%d",nstackCount);
					stacklabel->setString(nKey);
				}
			}
		}
		break;
	default:

		break;
	}

}
//存钱
void KuiItem::saveMoneyCallBackFunc(CCObject * pSender)
{
	if (m_savemoneyPadIsOpen)
		this->removeChildByTag(1003,true);
	//1为存钱　０　为取钱
	CCLayer * savemonyLayer = KuigetMoney::create(0,m_nMoney,1,this,callfuncN_selector(KuiItem::closesavemonyPadCallback));
	m_savemoneyPadIsOpen = true;
	this->addChild(savemonyLayer,2,1003);
}
//取钱回调
void KuiItem::closesavemonyPadCallback(CCNode *pNode)
{
	//int nMaxMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
	m_savemoneyPadIsOpen = false;
}

//sap xep item
/*
void KuiItem::zhengCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	if (!g_pCoreShell) return;

	char str[128] = { 0 };

	//if (g_pCoreShell->GetAutoplayid())
	//{
	//	this->addChild(KuiWarnInfo::ccMessageBox_new("挂机中,禁止整理!","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
	//	return;
	//}

	if  (m_ItemData.count(nstrCurSelItemKey)<=0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
	    this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}
	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));

	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0); //记录打开窗口的秒数
	unsigned int nBakChickTime = nBtnNode->getCustomTag();
	if (nBakChickTime > 0 && pInfo.npTime - nBakChickTime <= 2)//间隔２秒 双击
		return;
	nBtnNode->setCustomTag(pInfo.npTime);

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_equipment); 
}
*/



void KuiItem::zhengCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;	
	
/*				unsigned long nItemDwId = 0;
				nItemDwId = Item[handNode->getCustomTag()].GetID();

				if  (nItemDwId <= 0 || nItemDwId >= MAX_ITEM)
				{
					char str [128];
					t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
					this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					return;
				}

				ItemPos Pos;
				ZeroMemory(&Pos, sizeof(Pos));
				int nItemindex = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(nItemDwId);
				
				
				Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nItemindex, &Pos);   
				SendClientCmdMoveItem(&DownPos, &UpPos, nIsComp);*/
				//Player[CLIENT_PLAYER_INDEX].ApplyAutoMoveItem(nItemindex, Pos, room_equipment);
				//char nMsg [128];
				//sprintf(nMsg,"MoveItem nPlace: %d nX: %d nY: %d",Pos.nPlace, Pos.nX, Pos.nY); 
				//ccMessageBox_new(nMsg, "", true); 
			
/*				
			ItemPos	P;
			PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
			
			if (pItem)
			{
				if (pItem->nPlace == pos_equiproom)
				{
					if (!m_sListEquipment.FindSame(pItem->nIdx))
					{
						P.nPlace = pItem->nPlace;
						P.nX = pItem->nX;
						P.nY = pItem->nY;
						SendClientCmdMoveItem(&P, &P);
						return;
					}
				}
			}

			while(pItem) 
			{ 
				pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
				if (pItem)
				{
					if (pItem->nPlace == pos_equiproom)
					{
						if (!m_sListEquipment.FindSame(pItem->nIdx))
						{
							P.nPlace = pItem->nPlace;
							P.nX = pItem->nX;
							P.nY = pItem->nY;
							SendClientCmdMoveItem(&P, &P);
							return;
						}
					}
				}
			}
*/			
			
			
	//limit time nut bam
	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime; 

	if (nBakChickTime > 0 && nCurChicktime-nBakChickTime <= 5)
	{
		ccMessageBox_new("Thao tác quá nhanh, thử lại sau 5 giây!","Warring");
		return;
	}
	nBakChickTime = nCurChicktime;
		
			
	PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();
	while (pItem)
	{
		if (pItem && (pItem->nPlace == pos_equiproom))
		{
			ItemPos	P;
			P.nPlace = pItem->nPlace;
			P.nX = pItem->nX;
			P.nY = pItem->nY;
			//SendClientCmdMoveItem(&P, &P); //pItem->nIdx)
			Player[CLIENT_PLAYER_INDEX].ApplyAutoMoveItem(pItem->nIdx, P, room_equipment);
		}
		pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();
	}
			
			
			
			
			
			
			
			
			
			
}


int KEquipmentArray::FindSame(int i)
{
	int nIdx = 0;
	while(1)
	{
		nIdx = m_Link.GetNext(nIdx);
		if (!nIdx)
			break;

		if (nIdx == i)
			return nIdx;
	}
	return 0;
}

//放快捷栏
void KuiItem::kuaiCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;
    CCLOG("KuiItem kuaiCallBackFunc 628");
	Node *nBtnNode = (Node *)pSender;

	UiSoundPlay_Ui(UI_SI_PICKPUT_ITEM);

	char str[128] = { 0 };
    CCLOG("KuiItem nstrCurSelItemKey: %s count: %d", nstrCurSelItemKey.c_str(), m_ItemData.count(nstrCurSelItemKey));
    CCLOG("KuiItem uID: %d", m_ItemData[nstrCurSelItemKey].uId);
    CCLOG("KuiItem MAX_ITEM: %d", MAX_ITEM);
	if  (m_ItemData.count(nstrCurSelItemKey)<=0)
	{
        CCLOG("KuiItem <= 0 ");
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
        this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}
	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{
        CCLOG("KuiItem <= 0 || >= MAX_ITEM");
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}
	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0); //记录打开窗口的秒数
	unsigned int nBakChickTime = nBtnNode->getCustomTag();
	if (nBakChickTime > 0 && pInfo.npTime - nBakChickTime <= 2)//间隔２秒 双击
		return;
	nBtnNode->setCustomTag(pInfo.npTime);

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_TAKE_WITH;
    CCLOG("KuiItem room_immediacy: %d", room_immediacy);
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj), room_immediacy); 
}

//执行上层对象的回调函数，关闭弹出框
void KuiItem::buttonCallBackFunc(CCObject * pSender)
{
	if  (!pSender)
	{
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(NULL);
	}
	else
	{
		CCNode * node = dynamic_cast<CCNode *>(pSender);
		//node->setTag(3000);//设置tag，在调用层可以获取到
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(node);
	}
	
	this->removeFromParent();
	//this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void KuiItem::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}

CCRect KuiItem::getRect(KuiEffect* pNode,int i)
{
	//m_origin 背景的相对整个屏幕的开始位置
	CCRect  rc;

	if (!pNode)  return rc;

	rc.origin     = pNode->getDialogPosition();                //这个因该是图内偏移
	rc.size       = pNode->getDialogSize();                    //这个物品的宽度和高度
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

//void KuiItem::ClickCallback(float dt, Node* node)			//点击回调
//{
//	if (m_isClicked)
//	{
//		   m_isClicked = false;
//
//		   if (_ClickedCount != 1)
//			   _ClickedCount = 0;
//
//		//单击弹出tips介绍
//		   if (!node || _ClickedCount!=1 || nstrCurSelItemKey.empty())
//			   return;
//
//		   _ClickedCount = 0;
//
//			KUiItemdObject nTempItemData;
//			ZeroMemory(&nTempItemData,sizeof(nTempItemData));
//			m_ItemData[nstrCurSelItemKey].nRect  = getRect((KuiEffect *)node,0);
//			nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
//			m_ItemData[nstrCurSelItemKey].nindex = -1;
//			CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey],this,callfuncN_selector(KuiItem::closeItemPadCallback),0,BTN_ITME_BAOFU);
//			m_descPadIsOpen = true;
//			
//			//if (nBtnLayerNode)
//			//	((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);
//			
//			this->addChild(sDescLayer,2,1001);
//
//			float x = ((KuiItemdesc*)sDescLayer)->getBak_x();
//
//			if (x < origin.x)
//				return;
//
//			//开始创建一个已装备说明
//			if (Item[m_ItemData[nstrCurSelItemKey].uId].GetGenre()==item_equip)
//			{//如果是装备
//				
//				int nItemBoxIdx= Item[m_ItemData[nstrCurSelItemKey].uId].GetDetailType();
//
//				switch(nItemBoxIdx)
//				{
//				case 0:
//				case 1:
//					{//武器
//						nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_weapon);
//					}
//					break;
//				case 2://衣服
//					{
//						nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_body);
//					}
//					break;
//				case 3://戒指
//					{
//						nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_ring1);
//						if (!nTempItemData.uId)
//							nTempItemData.uId = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_ring2);
//					}
//					break;
//				case 4:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_amulet);
//					}
//					break;
//				case 5:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_foot);
//					}
//					break;
//				case 6:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_belt);
//					}
//					break;
//				case 7://itempart_head
//					    nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_head);
//					break;
//				case 8:
//					{
//		                nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_cuff);
//					}
//					break;
//				case 9:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_pendant);
//					}
//					break;
//				case 10:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_horse);
//					}
//					break;
//				case 11:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_mask);
//					}
//					break;
//				case 12:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_pifeng);
//					}
//					break;
//				case 13:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_yinjian);
//					}
//					break;
//				case 14:
//					{
//						nTempItemData.uId=Player[CLIENT_PLAYER_INDEX].m_ItemList.GetEquipment(itempart_shiping);
//					}
//					break;
//				default:
//					break;
//				}
//		
//				if (nTempItemData.uId>0)
//				{
//				  float _bak_x =m_ItemData[nstrCurSelItemKey].nRect.origin.x;
//				  nTempItemData.nRect.origin.x =m_ItemData[nstrCurSelItemKey].nRect.origin.x+200+Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth()*ITEM_CELL_SIZE;
//				  nTempItemData.DataW = Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth();
//				  CCLayer * sTempLayer = KuiItemdesc::create(nTempItemData,this,callfuncN_selector(KuiItem::closeItemPadCallback),ITEM_DESC_TPEY_HAVE_EQ);
//				//恢复原来的数据
//				  nTempItemData.nRect.origin.x =_bak_x;
//				  m_EqdescPadIsOpen = true;
//				  this->addChild(sTempLayer,2,1002);
//				}
//			}
//	}
//}


void KuiItem::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	Point curPos = ParentNode_Item->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Item->setPosition(m_origin_bak);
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
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_BaiTan == 1)
			{
				ccMessageBox_new("Không thể di chuyển vật phẩm khi đang bày bán!");
				  UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
				  handNode->setTagbyKey("0");
				  handNode->setCustomTag(0);
				  handNode->removeAllChildrenWithCleanup(true);
				  handNode->setVisible(false);
				  handNode->setTempTag(0);
				  handNode->setPos(Vec2(0,0));
				return;
			}
			
			if (!Player[CLIENT_PLAYER_INDEX].m_CUnlocked && Player[CLIENT_PLAYER_INDEX].m_nChestPW || Player[CLIENT_PLAYER_INDEX].m_CUnlocked == 1 && !Player[CLIENT_PLAYER_INDEX].m_nChestPW)
			{
				ccMessageBox_new("Nhân vật đang bị khoá, hãy mở khoá nhân vật!");
				Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Chest_NotUnlockYet"].c_str()).c_str());
				UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
				handNode->setTagbyKey("0");
				  handNode->setCustomTag(0);
				  handNode->removeAllChildrenWithCleanup(true);
				  handNode->setVisible(false);
				  handNode->setTempTag(0);
				  handNode->setPos(Vec2(0,0));
				return;
			}
			//执行丢弃
			CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
			CCRect rect = CCRectMake(0, 0, m_size.width,m_size.height);
			bool  isIn = rect.containsPoint(point); //如果在范围内 就可以拖动
			if (!isIn)//移动到 面版外面了  就把它丢弃了
			{
				//if (Item[handNode->getCustomTag()].GetLockItem()->IsLockItem() || Item[handNode->getCustomTag()].GetIsDrop() ||
				//	Item[handNode->getCustomTag()].IsGold() || Item[handNode->getCustomTag()].IsPlatina())
					
				//fix item lock vvv
				bool isYes = false;
				if (Item[handNode->getCustomTag()].GetLockItem()->IsLockItem())
				{
					char str[128] = { 0 };
					t_sprintf(str, "%s", translate(strCoreInfo["ThrowError1"].c_str()).c_str());
					ccMessageBox_new(str, "", true);
					isYes = false;
				}
				else if (Item[handNode->getCustomTag()].IsGold() || Item[handNode->getCustomTag()].IsPlatina())
				{
					char str[128] = { 0 };
					t_sprintf(str, "%s", translate(strCoreInfo["ThrowError2"].c_str()).c_str());
					ccMessageBox_new(str, "", true);
					isYes = false;
				}
				else
				{
					if (g_pCoreShell && g_pCoreShell->GetAutoplayid())
						isYes = true;
					
					Player[CLIENT_PLAYER_INDEX].AutoAwayItem(Item[handNode->getCustomTag()].GetID(), isYes);//vut bo item
				}
					
			}
			else
			{//在范围内 就执行整理
		
		
/*
				ItemPos DownPos;
				ZeroMemory(&DownPos, sizeof(DownPos));

				int nItemId = handNode->getCustomTag(); // ID c?a item t? GUI
				int nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nItemId].GetID());

				if (nIdx >= 0) {
					Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx, &DownPos);
				} else {
					CCLOG("CLIEN ID: Kh?ng tìm th?y item ID=%d trong m_ItemList", nItemId);
				}

				// --- L?y v? trí m?i (UpPos) ---
				ItemPos UpPos;
				ZeroMemory(&UpPos, sizeof(UpPos));
				Vec2 gridPos = convertPixelToGrid(point);

				UpPos.nPlace = DownPos.nPlace; // Cùng container, n?u khác thì set khác
				UpPos.nX = gridPos.x;
				UpPos.nY = gridPos.y;
				UpPos.nSIsRongqi = 0;
				UpPos.nDIsRongqi = 0;

				// --- G?i yêu c?u move ---
				SendClientCmdMoveItem(&DownPos, &UpPos);
				
				CCLOG("CLIEN ID: Pos: ID=%d trong m_ItemList: Name: %s",nItemId, Item[nItemId].GetName());
*/ 
/*			
				// T?o struct ItemPos cho ApplyAutoMoveItem
				ItemPos P;
				ZeroMemory(&P, sizeof(P));

				// Set v? trí nPlace là ch? b?n mu?n (ví d? room_equipment)
				P.nPlace = room_equipment;

				// Convert pixel sang t?a ?? grid
				Vec2 gridPos = convertPixelToGrid(point);

				P.nX = gridPos.x;
				P.nY = gridPos.y;

				// G?i hàm ApplyAutoMoveItem ?? di chuy?n item
				int nItemId = handNode->getCustomTag(); // ID c?a item t? GUI
				int nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nItemId].GetID());
				Player[CLIENT_PLAYER_INDEX].ApplyAutoMoveItem(nIdx, P, room_equipment);

				// Debug
				char dbg[128];
				sprintf(dbg, "MoveItem idx:%d -> nPlace:%d, nX:%d, nY:%d", nIdx, P.nPlace, P.nX, P.nY);
				ccMessageBox_new(dbg, "", true);				

*/
/*				// L?y ID c?a item ?ang c?m trên tay t? GUI
				int nItemId = handNode->getCustomTag();

				// Tìm index trong danh sách item c?a player
				int nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nItemId].GetID());
				if (nIdx >= 0)
				{
					// L?y v? trí m?i (pixel -> grid)
					Vec2 gridPos = convertPixelToGrid(point);
					ItemPos P;
					ZeroMemory(&P, sizeof(P));
					P.nPlace = pItem->nPlace;
					P.nX = gridPos.x;
					P.nY = gridPos.y;
					Player[CLIENT_PLAYER_INDEX].ApplyAutoMoveItem(nIdx, P, room_equipment);

					// Debug
					char dbg[128];
					sprintf(dbg, "MoveItem idx:%d -> nPlace:%d, nX:%d, nY:%d",
							nIdx, P.nPlace, P.nX, P.nY);
					CCLOG("%s", dbg);
				}
				else
				{
					CCLOG("Kh?ng tìm th?y item trong danh sách!");
				}
*/
				int	nIdxItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.Hand();
				if (nIdxItem > 0)
				{
					ItemPos DownPos;
					ZeroMemory(&DownPos, sizeof(DownPos));

					int nItemId = handNode->getCustomTag(); // ID c?a item t? GUI
					int nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nItemId].GetID());

					if (nIdx >= 0) {
						Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx, &DownPos);
					} else {
						CCLOG("CLIEN ID: Kh?ng tìm th?y item ID=%d trong m_ItemList", nItemId);
					}

					// --- L?y v? trí m?i (UpPos) ---
					ItemPos UpPos;
					ZeroMemory(&UpPos, sizeof(UpPos));
					Vec2 gridPos = convertPixelToGrid(point);

					UpPos.nPlace = pos_equiproom; // Cùng container, n?u khác thì set khác
					UpPos.nX = gridPos.x;
					UpPos.nY = gridPos.y;
					UpPos.nSIsRongqi = 0;
					UpPos.nDIsRongqi = 0;

					// --- G?i yêu c?u move ---
					SendClientCmdMoveItem(&UpPos, &UpPos);

					CCLOG("CLIEN ID: Pos: ID=%d trong m_ItemList: Name: %s",nItemId, Item[nItemId].GetName());						
				}
				else
				{

					
					
					ItemPos DownPos;
					ZeroMemory(&DownPos, sizeof(DownPos));

					int nItemId = handNode->getCustomTag(); // ID c?a item t? GUI
					int nIdx = Player[CLIENT_PLAYER_INDEX].m_ItemList.SearchItemsIdx(Item[nItemId].GetID());

					if (nIdx >= 0) {
						Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(nIdx, &DownPos);
					} else {
						CCLOG("CLIEN ID: Kh?ng tìm th?y item ID=%d trong m_ItemList", nItemId);
					}

					// --- L?y v? trí m?i (UpPos) ---
					ItemPos UpPos;
					ZeroMemory(&UpPos, sizeof(UpPos));
					Vec2 gridPos = convertPixelToGrid(point);


					// Ki?m tra xem ? ?ó có item ch?a
					if (HasItemAtGrid(pos_equiproom, gridPos.x, gridPos.y)) 
					{
						CCLOG("? (%d, %d) ?? có item!", gridPos.x, gridPos.y);	
						// X? ly n?u mu?n ch?n
						UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(), false);
						handNode->setTagbyKey("0");
						handNode->setCustomTag(0);
						handNode->removeAllChildrenWithCleanup(true);
						handNode->setVisible(false);
						handNode->setTempTag(0);
						handNode->setPos(Vec2(0,0));				
						return; 
					}

					UpPos.nPlace = pos_equiproom; // Cùng container, n?u khác thì set khác
					UpPos.nX = gridPos.x;
					UpPos.nY = gridPos.y;
					UpPos.nSIsRongqi = 0;
					UpPos.nDIsRongqi = 0;

					// --- G?i yêu c?u move ---
					SendClientCmdMoveItem(&DownPos, &UpPos);
					SendClientCmdMoveItem(&UpPos, &UpPos);

					//CCLOG("CLIEN ID: Pos: ID=%d trong m_ItemList: Name: %s",nItemId, Item[nItemId].GetName());		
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
	m_origin = ParentNode_Item->getPosition();

}

//移动中
void KuiItem::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;

	CCPoint point   = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);

	if (abs(diff.x) >=1 || abs(diff.y) >=1)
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
				CCSprite *SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(handNode->GetTagbyKey());
				icoNode = CCSprite::createWithTexture(SkillNode->getTexture());
				//icoNode->setAnchorPoint(Vec2(0, 0));
				icoNode->setPosition(Vec2(handNode->getContentSize().width/2, handNode->getContentSize().height / 2));
				handNode->addChild(icoNode,1,1);
				UpdateItemOrDer(handNode->getCustomTag(), handNode->getTempTag(),true);
			}

			handNode->setVisible(true);
			handNode->setPosition(point);		
			//handNode->getTempTag();
		}
		 
		return;
	}
	
	ParentNode_Item->setPosition(ccpAdd(ParentNode_Item->getPosition(),diff));
	m_origin      = ParentNode_Item->getPosition();
	m_lastPoint = point;
}

//触摸函数onTouchBegan，返回true
bool KuiItem::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/,m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	m_origin = ParentNode_Item->getPosition();

	_isTouchItem = checkTouchItem(pTouch);
	//onTouchItem(pTouch);

	if (m_bScrolling)
		__TouchModel =  true;
	else
		__TouchModel = false;

	return __TouchModel;
}

bool KuiItem::checkTouchItem(CCTouch *pTouch)
{
	if (nOpenUiState != BTN_ITME_BAOFU && nOpenUiState != BTN_ITME_NONE && nOpenUiState != BTN_ITME_ZIMUDAI) return false;

	if (!pTouch) return false;

	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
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
			nCurColorlayer = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
			sprintf(nKey, "item_%u", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (getRect(nCurColorlayer, 0).containsPoint(location))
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


void KuiItem::onTouchItem(CCTouch *pTouch)
{

	if (!pTouch) return;

	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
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
			nCurColorlayer = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
			sprintf(nKey, "item_%u", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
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
						CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiItem::closeItemPadCallback), ITEM_DESC_TPEY_SHOWMONEY, BTN_ITME_BAOFU);
						m_descPadIsOpen = true;

						//if (nBtnLayerNode)
						//	((KuiBtnControl*)nBtnLayerNode)->UpItemData(&m_ItemData[nstrCurSelItemKey]);

						this->addChild(sDescLayer, 2, 1001);

						float x = ((KuiItemdesc*)sDescLayer)->getBak_x();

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
								if  (sDescLayer)
									nTempSize = ((KuiItemdesc *)sDescLayer)->getLayerSize();

								float _bak_x = m_ItemData[nstrCurSelItemKey].nRect.origin.x;
								nTempItemData.nRect.origin.x = m_ItemData[nstrCurSelItemKey].nRect.origin.x + nTempSize.width + Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth()*ITEM_CELL_SIZE;
								nTempItemData.DataW = Item[m_ItemData[nstrCurSelItemKey].uId].GetWidth();
								CCLayer * sTempLayer = KuiItemdesc::create(nTempItemData, this, callfuncN_selector(KuiItem::closeItemPadCallback), ITEM_DESC_TPEY_HAVE_EQ);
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

void KuiItem::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
	m_EqdescPadIsOpen =false;
	//m_selectedNode = NULL;
	//_ClickedCount = 0;
	//m_doubleClick = NULL;
}

//void KuiItem::update(float delta)
//{
//
//	if (isOpen && g_pCoreShell)
//	{
//	    m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
//		m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
//		char nPointCount[32];
//	   if (pMoneyLabel)
//	   {
//		   t_sprintf(nPointCount,"%d",m_nMoney);
//		   pMoneyLabel->setString(nPointCount);
//	   }
//	   if  (pXuLabel)
//	   {
//		   t_sprintf(nPointCount,"%d",m_nXu);
//		   // pSkillPointLabel->setColor(ccWit)
//		   pXuLabel->setString(nPointCount);
//	   }
//		   if (g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOXEX_OPEN, 0))
//			   m_nIstrue = true;
//		   //	m_ItemEX.SetOpenClose(TRUE);
//		   else
//			   m_nIstrue = false;
//
//	  //更新叠加数量
//		   _ItemData::iterator it;
//		   for( it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
//		   {
//			   if (it->second.uId>0 && it->second.uId<MAX_ITEM)
//			   {
//				   if  (Item[it->second.uId].GetGenre()==0)
//					   continue;
//
//				   char nItemKey[64];
//				   sprintf(nItemKey,"item_%u_%d_%d",Item[it->second.uId].GetID(),it->second.DataX,it->second.DataY);
//				   std::string nKey =nItemKey;
//				   CCSprite *nTempSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
//				   if  (nTempSpr)
//				   {
//					   LabelTTF *stuckCountlabel = (LabelTTF *)nTempSpr->getChildByTagKey("stack");
//					   if  (stuckCountlabel)
//					   {
//						   char nCount[32];
//						   t_sprintf(nCount,"%d",Item[it->second.uId].GetStackNum());
//						   stuckCountlabel->setString(nCount);
//					   }
//				   }
//			   }
//		   }
//	}
//}

void KuiItem::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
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

				char nItemKey[64];
				sprintf(nItemKey, "item_%u", Item[it->second.uId].GetID()/*, it->second.DataX, it->second.DataY*/);
				std::string nKey = nItemKey;
				CCSprite *nTempSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
				if (nTempSpr)
				{
					LabelTTF *stuckCountlabel = (LabelTTF *)nTempSpr->getChildByTagKey("stack");
					if (stuckCountlabel)
					{
						char nCount[32];
						t_sprintf(nCount, "%d", Item[it->second.uId].GetStackNum());
						stuckCountlabel->setString(nCount);
					}
				}
			}
		}
	}
}


 void KuiItem::setItemUiPos(CCPoint _nPos)
 {
	 if  (ParentNode_Item)
	 {
		 ParentNode_Item->setPosition(_nPos);
		 m_origin = ParentNode_Item->getPosition();       //背景的相对整个屏幕的位置
	 }
 }

void	KuiItem::UpdateItemOrDer(/*KUiObjAtRegion* pItem*/unsigned int itemIndex, unsigned int uGenre, int nIsLock)
{
	
		if  (itemIndex>0 && itemIndex<MAX_ITEM)
		{
			
			char nKey[64];
			sprintf(nKey,"item_%u_color",Item[/*pItem->Obj.uId*/itemIndex].GetID()/*,pItem->Region.h,pItem->Region.v*/);
			std::string nColorKey = nKey;

			KuiEffect * ncolorLayer =(KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);

			if  (ncolorLayer)
			{
				if (nIsLock)
				{
					//ccc3(112, 128, 144); 85,85,255
					ncolorLayer->setDialogColor(ccc4(0,0,140,120));
					//ncolorLayer->setEffectColor_BG(ccc3(85,85,255)); //蓝色
					ncolorLayer->setZOrder(1);
				}
				else
				{
					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = uGenre;// pItem->Obj.uGenre;
					Obj.Obj.uId = itemIndex;//pItem->Obj.uId;
					Obj.Region.h   = Obj.Region.v = 0;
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
					
						ccColor4B _ccColorTrade = ccc4(173, 181, 121, 121);//color trade
					if (Item[itemIndex].GetTradePrice() > 0 && g_GameWorld->getPaintDinhGia() == 1)
						ncolorLayer->setDialogColor(_ccColorTrade);
					
					
				}
			}
			
			sprintf(nKey,"item_%u",Item[/*pItem->Obj.uId*/itemIndex].GetID()/*,pItem->Region.h,pItem->Region.v*/);
			std::string nItemKey = nKey;
			CCSprite *nItemSpr=(CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);

			if  (nItemSpr)
			{
				if (nIsLock)
					nItemSpr->setZOrder(0);
				else
					nItemSpr->setZOrder(1);
			}
		}
	}

void KuiItem::UpdateItem(KUiObjAtRegion* pItem, int bAdd)
{
	if (pItem)
	{
		KUiDraggedObject Obj;
		Obj.uGenre = pItem->Obj.uGenre;
		Obj.uId    = pItem->Obj.uId;
		Obj.DataX  = pItem->Region.h;
		Obj.DataY  = pItem->Region.v;
		Obj.DataW  = pItem->Region.Width;
		Obj.DataH  = pItem->Region.Height;

		if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
			return;

		if (bAdd) //增加
			AddObject(&Obj);
		else      //减少
		{
			char nKey[64];
	        sprintf(nKey,"item_%u_color",Item[Obj.uId].GetID()/*,Obj.DataX,Obj.DataY*/);
			std::string nColorKey = nKey;
			ParentNode_Item->removeChildByTagKey(nColorKey,true);
			sprintf(nKey,"item_%u",Item[Obj.uId].GetID()/*,Obj.DataX,Obj.DataY*/);
			std::string nItemKey = nKey;
			ParentNode_Item->removeChildByTagKey(nItemKey,true);
			m_ItemData.erase(nItemKey);
		}
	}
	else //更新全部的物品
		UpdateData();
}

void KuiItem::UpdateData()
{
   nstrCurSelItemKey ="";
   _ItemData::iterator it;
   for( it = m_ItemData.begin(); it != m_ItemData.end(); it++)
   {
	   if (it->second.uId>0 && it->second.uId<MAX_ITEM)
	   {
		   char nKey[64];
		   sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID()/*,it->second.DataX,it->second.DataY*/);
		   std::string nColorKey = nKey;
		   ParentNode_Item->removeChildByTagKey(nColorKey,true);
		   sprintf(nKey,"item_%u",Item[it->second.uId].GetID()/*,it->second.DataX,it->second.DataY*/);
		   std::string nItemKey = nKey;
		   ParentNode_Item->removeChildByTagKey(nItemKey,true);
	   }
   }
   m_ItemData.clear();

	KUiObjAtRegion* pObjs = NULL;
	int nCount    = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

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
			no.uId    = pObjs[i].Obj.uId;
			no.DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
			no.DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
			no.DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));

				if (!Item[pObjs[i].Obj.uId].GetImagePath())
				{
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
				}
				else
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());

				if  (nItemSprPath[0])
				{
					g_StrLower(nItemSprPath);
					int m_nWidth,m_nHeight,nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur==NULL)
						return;
					char nItemKey[64];
					ZeroMemory(&nItemKey,sizeof(nItemKey));
					sprintf(nItemKey,"item_%u",Item[pObjs[i].Obj.uId].GetID()/*,no.DataX,no.DataY*/);
					std::string nKey =nItemKey;
					CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						ParentNode_Item->addChild(nItemSpr,1);

						if  (Item[pObjs[i].Obj.uId].GetGenre()!=item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack,"%d",Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0,0));
							stuckCountlabel->setPosition(ccp(0,0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel,1);
						}
					}
					//开始填充书库
					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_ItemData[nKey].uId    = pObjs[i].Obj.uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nKey].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
					m_ItemData[nKey].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
					m_ItemData[nKey].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

					strcat(nItemKey,"_color");
					std::string nColorKey =nItemKey;

					KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
					if  (!ncolorLayer)
					{
						CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
						ccColor4B _ccColor= ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
						CCSize _ccPointOffset=CCSizeMake(0,0);

						int nTempColor=0;
						if (Item[pObjs[i].Obj.uId].GetGenre()==item_equip)
						{
							if (Item[pObjs[i].Obj.uId].GetGoldId()>0)
							{
								if (Item[pObjs[i].Obj.uId].IsPlatina())
									nTempColor=3;//白金
								else
									nTempColor=2;//黄金
							}
							if (Item[pObjs[i].Obj.uId].IsPurple()) //紫装
								nTempColor=1;
						}

						ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor, nTempColor,this,callfuncN_selector(KuiItem::layerCallBakc));
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0,0));
						ParentNode_Item->addChild(ncolorLayer,0);
					}

					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					
					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
					//颜色层
					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					ncolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId    = no.uId;
					Obj.Region.h   = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_TAKE_WITH;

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
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}
}

//增加物品
int KuiItem::AddObject(KUiDraggedObject* pObject)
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
			CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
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
			m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

			ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
			strcat(nItemKey, "_color");
			std::string  nColorKey = nItemKey;
	
			KuiEffect *  ncolorLayer = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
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

				ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiItem::layerCallBakc));
				ncolorLayer->setTagbyKey(nColorKey);
				ncolorLayer->setAnchorPoint(ccp(0, 0));

				if (nIsLock)
					ParentNode_Item->addChild(ncolorLayer, 1);
				else
					ParentNode_Item->addChild(ncolorLayer, 0);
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
			Obj.nContainer = UOC_ITEM_TAKE_WITH;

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
	return true;
}


Vec2 KuiItem::convertPixelToGrid(Vec2 pixelPos)
{
    
    float localX = pixelPos.x;
    float localY = m_size.height - pixelPos.y; 
    
    float gridX = (localX - m_StartPos.x) / (ITEM_CELL_SIZE*2);
    float gridY = (localY - m_StartPos.y) / (ITEM_CELL_SIZE*2);
    
    
    int finalGridX = (int)gridX;
    int finalGridY = (int)gridY;
    
    if (finalGridX < 0) finalGridX = 0;
    if (finalGridY < 0) finalGridY = 0;
    
    if (finalGridX >= 5) finalGridX = 4;  // X: 0-4 (5 cot)
    if (finalGridY >= 6) finalGridY = 5;  // Y: 0-5 (6 hang)
    
    CCLOG("[CLIENT] convertPixelToGrid: final_grid(%d,%d)", finalGridX, finalGridY);
    
    return Vec2(finalGridX, finalGridY);
}

bool KuiItem::HasItemAtGrid(int place, int gridX, int gridY) {
    for (int i = 0; i < Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemCount(); i++) {
        ItemPos pos;
        Player[CLIENT_PLAYER_INDEX].m_ItemList.GetItemsPos(i, &pos);

        if (pos.nPlace == place && pos.nX == gridX && pos.nY == gridY) {
            return true; // Có item ? ? này
        }
    }
    return false; // Kh?ng có item
}

/*
CCPoint touchPoint = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
*/

