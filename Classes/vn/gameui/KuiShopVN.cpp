#include <gamecore/KCore.h>
#include "KuiShopVN.h"
#include <gamecore/CoreShell.h>
#include "gamecore/KBuySell.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
#include <engine/KStrBase.h>
#include <gamecore/KRUImage.h>
#include <gamecore/KItem.h>
#include <gamecore/KNpc.h>
#include <gamecore/KPlayer.h>
#include <vn/gameui/KuiItemdescVN.h>
USING_NS_CC;



//����ȷ��������
KuiShopVN * KuiShopVN::create(int nshopIdx,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiShopVN* popLayer = KuiShopVN::create();

	if (!popLayer)
		return NULL;

	//popLayer->setTitle(title);
	popLayer->m_CurShopIdx = nshopIdx;
	popLayer->addDialoaData();
	//���ð�ť
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//��ʼ��
bool KuiShopVN::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//���ģ̬����
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));

	t_sprintf(nSprName, "%s", "\\ui\\shop\\shopbox.spr");

	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
    //spriteBox->setScale(0.9f);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(origin.x + bgCur->getContentSize().width/2 + 40,origin.y+visibleSize.height/2));
	this->addChild(spriteBox);
	
	//��ñ���ͼƬ�Ĵ�С
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//���úʹ��ڵĴ�С
	//����������Ӧ
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //���ú���
	this->setTouchMode(kCCTouchesOneByOne);   //��ֹ��㴥��
	return true;
}

void KuiShopVN::addDialoaData()
{
	if  (!g_pCoreShell) return;

	//Left=24
	//Top=72
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO,192,0);
	
	m_StartPos.x = 30;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 59;//+ITEM_CELL_SIZE/2;
	
    pMoneyLabel = LabelTTF::create("", UI_GAME_FONT_NUMBER, 12);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	pMoneyLabel->setPosition(ccp(60,128));
	ParentNode_ItemEx->addChild(pMoneyLabel,1);

	pXuLabel = LabelTTF::create("", UI_GAME_FONT_NUMBER, 12);//Arial
	pXuLabel->setAnchorPoint(ccp(0,0));
	pXuLabel->setPosition(ccp(60,105));
	ParentNode_ItemEx->addChild(pXuLabel,1);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0,0));
	ItemNode->setPosition(ccp(0,0));
	ParentNode_ItemEx->addChild(ItemNode,1);
	UpdateData();	

	//����һ������ �ı侫����ɫ
	red = CCTintBy::create(0.2,0,-255,-255);//����ʱ��+��ɫ 
	red->retain();
}

void KuiShopVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_LAOHUJI_INFO, 192, 0);
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "ui\\common\\btn_close_4.spr");//"\\spr\\Ui3\\����\\���ߣ��ر�.spr"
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
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiShopVN::closeCallBackFunc));
	closeConfirm->setPosition(ccp(0, 0));

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "ui\\shop\\btn_prev_page.spr"); //"\\Spr\\Ui3\\����\\������壭��.spr");//back
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_back_normal = CCSprite::createWithTexture(bgCur);
	//sprite_back_normal->setScaleX(2.0);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_back_select = CCSprite::createWithTexture(bgCur);
	//sprite_back_select->setScaleX(2.0);
	CCMenuItemSprite* backConfirm = CCMenuItemSprite::create(sprite_back_normal, sprite_back_select, this, menu_selector(KuiShopVN::backCallBackFunc));
	backConfirm->setPosition(ccp(-82, 47));


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "ui\\shop\\btn_next_page.spr"); //"\\Spr\\Ui3\\����\\������壭��.spr");//next
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_next_normal = CCSprite::createWithTexture(bgCur);
	//sprite_next_normal->setScaleX(2.0);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_next_select = CCSprite::createWithTexture(bgCur);
	//sprite_next_select->setScaleX(2.0);
	CCMenuItemSprite* nextConfirm = CCMenuItemSprite::create(sprite_next_normal, sprite_next_select, this, menu_selector(KuiShopVN::nextCallBackFunc));
	nextConfirm->setPosition(ccp(82, 47));

	CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	CCMenu* menu = CCMenu::create(closeConfirm, backConfirm, nextConfirm, NULL);//buyConfirm
	menu->setPosition(ccp(m_size.width / 2, 22));//�˵�λ������Ϊ����������
	ParentNode_ItemEx->addChild(menu);         //�ӵ�������

	if (g_GameWorld)//�����������Ĵ���
		 g_GameWorld->setchatDelegate(false);
}


int KuiShopVN::AddObject(KUiDraggedObject* pObject, int nCount)
{
	if (!pObject) return false;

	for (int i = 0; i < nCount; ++i)
	{
		int nIndex = BuySell.GetItemIndex(m_CurShopIdx, pObject->uId);
		KItem* pItem = BuySell.GetItemidx(nIndex);

		if (pItem == NULL) return false;

		if (!pItem->GetIsSHow()) //����ǲ���ʾ��
		{
			int _npcLevel = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Level;
			bool isShow = false;
			int _Genre = pItem->GetGenre();
			int _Detail = pItem->GetDetailType();
			int _Particular = pItem->GetParticular();

			if (_npcLevel >= 120 && _npcLevel < 150)
			{//��ʾ 120������ �� ��ʣ
				if (_Genre == item_mine && _Detail == 1 && (_Particular == 1127 || _Particular == 1642))
					isShow = true; //������ʾ 120���ܺʹ�ʣ

			}
			else if (_npcLevel >= 150)
			{//��ʾ 120������ �� ��ʣ 150������ �� ��ʣ
				if (_Genre == item_mine && _Detail == 1 && (_Particular == 1127 || _Particular == 1642 || _Particular == 1644 || _Particular == 1645))
					isShow = true; //������ʾ 120���ܺʹ�ʣ 150���ܺʹ�ʣ
			}

			if (!isShow && !Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_isGm)
				continue;
		}

		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId = pObject->uId;
		no.DataX = pObject->DataX;     //�����е����Xλ�� �ڼ������� 25x25
		no.DataY = pObject->DataY;     //�����е����Yλ��
		no.DataW = pObject->DataW;     //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
		no.DataH = pObject->DataH;     //��Ʒ�Ŀ��(ռ���˶��ٸ�����)
		if (pItem)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
			if (pItem->GetImagePath())
				t_sprintf(nItemSprPath, "%s", pItem->GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\�ʺ�.spr");

			if (nItemSprPath[0])
			{
				//t_sprintf(nItemSprPath,pItem->GetImagePath());
				g_StrLower(nItemSprPath);
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (bgCur == NULL)
					return false;
				char nItemKey[32];
				ZeroMemory(&nItemKey, sizeof(nItemKey));
				t_sprintf(nItemKey, "item_%u", nIndex + 1);
				std::string nKey = nItemKey;
				CCSprite* nItemSpr = (CCSprite*)ItemNode->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					nItemSpr->setTagbyKey(nKey);

					Size n_TempS = nItemSpr->getContentSize();
					Size m_ItemSize = Size(ITEM_CELL_SIZE, ITEM_CELL_SIZE);
					if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
					{
						if (n_TempS.height > 50)
							if (n_TempS.width < 30)
								nItemSpr->setContentSize(Size(m_ItemSize.width - 30, m_ItemSize.height));
							else if (n_TempS.width < 50)
								nItemSpr->setContentSize(Size(m_ItemSize.width - 15, m_ItemSize.height));
							else
								nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
						else
							nItemSpr->setContentSize(m_ItemSize);
					}
					ItemNode->addChild(nItemSpr, 1);
				}
				ccColor4B color = ccc4(0, 93, 57, 120);//
				t_sprintf(nItemKey, "color_%d", nIndex + 1);
				//strcat(nItemKey,"_color");
				nKey = nItemKey;
				CCLayerColor* bgcolorLayer = (CCLayerColor*)ItemNode->getChildByTagKey(nKey);
				if (!bgcolorLayer)
				{
					bgcolorLayer = CCLayerColor::create(color);//��ɫ��
					bgcolorLayer->setAnchorPoint(ccp(0, 0));
					CCSize bgsize;
					bgsize.width = no.DataW * ITEM_CELL_SIZE - 1;
					bgsize.height = no.DataH * ITEM_CELL_SIZE - 1;
					bgcolorLayer->setContentSize(bgsize);//���úʹ��ڵĴ�С
					bgcolorLayer->setTagbyKey(nKey);
					ItemNode->addChild(bgcolorLayer, 0);

					if (pItem->GetGenre() != item_equip && pItem->IsStack())
					{//����װ�� �ɵ�����Ʒ
						char stack[32];
						t_sprintf(stack, "%d", pItem->GetStackNum());
						CCSize labelSize = CCSize(37, 16);
						LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14, labelSize, kCCTextAlignmentRight);
						stuckCountlabel->setColor(Color3B::YELLOW);
						stuckCountlabel->setAnchorPoint(ccp(0, 0));
						stuckCountlabel->setPosition(ccp(8, 0));
						stuckCountlabel->setTagbyKey("stack");
						bgcolorLayer->addChild(stuckCountlabel, 1);
					}
				}

				int nCurX = m_StartPos.x + 7 * no.DataX + no.DataX * ITEM_CELL_SIZE + no.DataW * ITEM_CELL_SIZE / 2;
				int nCurY = m_StartPos.y + 7 * no.DataY + no.DataY * ITEM_CELL_SIZE + no.DataH * ITEM_CELL_SIZE / 2;

				nItemSpr->setPosition(ccp(nCurX, m_size.height - nCurY));
				//��ɫ��
				nCurX = m_StartPos.x + 7 * no.DataX + no.DataX * ITEM_CELL_SIZE + 1;
				nCurY = m_StartPos.y + 7 * no.DataY + no.DataY * ITEM_CELL_SIZE + no.DataH * ITEM_CELL_SIZE - 1;
				bgcolorLayer->setPosition(ccp(nCurX, m_size.height - nCurY));

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId = no.uId;
				Obj.Region.h = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_NPC_SHOP;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);

				if (eProp == IIEP_NOT_USEABLE)  //������
				{
					ccColor3B color_ = ccc3(97, 2, 0);
					bgcolorLayer->setColor(color_);
				}
			}
		}
	}

	return true;
}

void KuiShopVN::SetPage(int nIndex)
{
	if (ItemNode)
		ParentNode_ItemEx->removeChild(ItemNode, true);

	ItemNode = CCNode::create();
	ItemNode->setAnchorPoint(ccp(0, 0));
	ItemNode->setPosition(ccp(0, 0));
	ParentNode_ItemEx->addChild(ItemNode, 1);

	if (nIndex >= 0 && nIndex < m_nPageCount && m_pObjsList)
	{
		//m_ItemsBox.Clear();
		int nTempCount = 0;
		int i;
		for (i = 0; i < PAGE_MAX_COUNT_ITEM; i++)
		{//
			m_ItemIndex[i] = -1;
		}

		int maxItemInPage = nIndex * PAGE_MAX_COUNT_ITEM + PAGE_MAX_COUNT_ITEM;

		if (maxItemInPage > m_nObjCount)
			maxItemInPage = m_nObjCount;

		for (i = nIndex * PAGE_MAX_COUNT_ITEM; i < maxItemInPage; i++)
		{//��ʼ������Ʒ

			int curIndex = i - nIndex * PAGE_MAX_COUNT_ITEM;

			KUiDraggedObject drawObj;
			drawObj.uGenre = m_pObjsList[i].Obj.uGenre;
			drawObj.uId = m_pObjsList[i].Obj.uId;
			//drawObj.DataX = curIndex % 5;     // ngang
			//drawObj.DataY = curIndex / 5;     //
			drawObj.DataX = curIndex / 6;     //doc
			drawObj.DataY = curIndex % 6;     //
			drawObj.DataW = 1;     //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
			drawObj.DataH = 1;     //��Ʒ�Ŀ��(ռ���˶��ٸ�����)

			AddObject(&drawObj, 1);
			m_ItemIndex[nTempCount] = i; //ÿҳ���������
			nTempCount++;
		}
		m_nCurrentCount = nTempCount;
		m_nCurrentPage = nIndex;                      //��ǰҳ
	}
}
void KuiShopVN::UpdateData()
{
	Clear();
	m_nObjCount = g_pCoreShell->GetDataNpcShop(m_CurShopIdx, 0, 0);
	if (m_nObjCount == 0)
		return;

	if (m_pObjsList = (KUiObjAtContRegion*)malloc(sizeof(KUiObjAtContRegion) * m_nObjCount))
	{
		g_pCoreShell->GetDataNpcShop(m_CurShopIdx, (unsigned long)m_pObjsList, m_nObjCount);//���߳�ִ�У�nCountֵ����

		m_nPageCount = m_nObjCount / PAGE_MAX_COUNT_ITEM + 1;
		SetPage(0);
	}
	else
		m_nObjCount = 0;
}

bool KuiShopVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/, m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //����ڷ�Χ�� �Ϳ����϶�
	m_lastPoint = point;
	//ccMessageBox_new("tset","tset",true);
	CCPoint location = pTouch->getLocation();//Ŀ�ĵ�����?��Ļ�����
	bool isThis = false;
	for (int i = 0; i < m_nCurrentCount; ++i)
	{
		if (m_ItemIndex[i] >= 0)
		{
			int nidx = m_pObjsList[m_ItemIndex[i]].Obj.uId;
			int nIndex = BuySell.GetItemIndex(m_CurShopIdx, nidx);
			char nItemKey[32];
			ZeroMemory(&nItemKey, sizeof(nItemKey));
			t_sprintf(nItemKey, "item_%u", nIndex + 1);
			std::string nKey = nItemKey;
			CCSprite* nItemSpr = (CCSprite*)ItemNode->getChildByTagKey(nKey);
			t_sprintf(nItemKey, "color_%d", nIndex + 1);
			nKey = nItemKey;
			CCLayerColor* ncolorlable = (CCLayerColor*)ItemNode->getChildByTagKey(nKey);
			if (nItemSpr && ncolorlable)
			{
				if (getRect(ncolorlable, i + 1).containsPoint(location))
				{//������
					//restartAction();
					nItemSpr->runAction(red);
					m_selItemIndex = m_ItemIndex[i];
					KUiItemdObject second;
					second.uId = m_pObjsList[m_ItemIndex[i]].Obj.uId;
					second.uGenre = m_pObjsList[m_ItemIndex[i]].Obj.uGenre;

					second.nRect = getRect(ncolorlable, 0);
					second.DataW = nItemSpr->getContentSize().width;
					second.DataH = nItemSpr->getContentSize().height;
					// CCLayer * sDescLayer = KuiItemdesc::create("",second,this,callfuncN_selector(KuiShop::closedescPadCallback));
					CCLayer* sDescLayer = KuiItemdescVN::create(m_CurShopIdx, second, this, callfuncN_selector(KuiShopVN::closedescPadCallback));
					m_descPadIsOpen = true;
					isThis = true;
					this->addChild(sDescLayer, 2, 1001);
				}
				else
				{
					if (!isThis)
						m_selItemIndex = -1;
					nItemSpr->setColor(Color3B::WHITE);           //Ĭ����ɫ
				}
			}
		}
	}
	return true;
}
