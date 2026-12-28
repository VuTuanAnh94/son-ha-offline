#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiSellItem.h"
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
#include "../gameui/KuigetStringInUI.h"
#include "../gameui/KuiLockscree.h"
#include "../gameui/KuiWarnInfo.h"


extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiSellItem::KuiSellItem()
{
	nSellModel = 1;
	isOpen = false;
	__isCanMove =true;
	m_bScrolling = false;
//	memset(m_ItemData,0,sizeof(KuiSellItemdObject) * 60);
	//pMoneyLabel       = NULL;
	//pXuLabel          = NULL;
	colorLayer        = NULL;
	//red               = NULL;
	menu              = NULL;
	m_IsSetPriceCount = 0;
	m_ItemData.clear();
	m_nMoney = 0;
	m_nXu = 0;
	m_nNumObjects = 0;
	m_StartPos.x=0;
	m_StartPos.y=0;
	nBakChickTime=0;
	m_descPadIsOpen = false;
	m_EqdescPadIsOpen = false;
	m_gaoPadIsOpen  =false;
	savemenu = NULL;
	nstrCurSelItemKey ="";
	m_MovePosX  = 0;
	m_nIstrue   =false;
	isDoIt      =false;
	ZeroMemory(m_ShopName,sizeof(m_ShopName));
}

KuiSellItem::~KuiSellItem()
{
	isOpen = false;
	//pMoneyLabel  = NULL;
	colorLayer        = NULL;
	m_ItemData.clear();
	//if (red)
	//   red->release();
	m_descPadIsOpen = false;
	m_EqdescPadIsOpen = false;
	m_savemoneyPadIsOpen = false;
}

//����ȷ��������
KuiSellItem * KuiSellItem::create(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiSellItem * popLayer = KuiSellItem::create();
	popLayer->addDialogData();
	//���ð�ť
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//��ʼ��
bool KuiSellItem::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	//���ģ̬����
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\����\\�������3.spr");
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
	spriteBox->setPosition(ccp(origin.x+250,origin.y+visibleSize.height/2+30));
	this->addChild(spriteBox);
	
	//��ñ���ͼƬ�Ĵ�С
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();      //���������������Ļ��λ��
	//colorLayer->setContentSize(contentSize);//���úʹ��ڵĴ�С
	//����������Ӧ
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //���ú���
	this->setTouchMode(kCCTouchesOneByOne); //��ֹ��㴥��
	return true;
}

void KuiSellItem::addDialogData()
{
	if  (!g_pCoreShell) return;

	m_pLayer = Layer::create();
	ParentNode_Item->addChild(m_pLayer);

	m_StartPos.x =24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =72;//+ITEM_CELL_SIZE/2;
	t_sprintf(m_ShopName, "%s", translate(strCoreInfo["Label_ShopName"].c_str()).c_str());


	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //�õ��������Ʒ������

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//���߳�ִ�У�nCountֵ����
		for (int i = 0; i < nCount; ++i)
		{
			KUiDraggedObject no;
			no.uGenre = pObjs[i].Obj.uGenre;
			no.uId = pObjs[i].Obj.uId;
			no.DataX = pObjs[i].Region.h;     //�����е����Xλ�� �ڼ������� 25x25
			no.DataY = pObjs[i].Region.v;     //�����е����Yλ��
			no.DataW = pObjs[i].Region.Width; //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
			no.DataH = pObjs[i].Region.Height;//��Ʒ�Ŀ��(ռ���˶��ٸ�����)
			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObjs[i].Obj.uId);

				char nItemSprPath[256];
				ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
				if (Item[pObjs[i].Obj.uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\�ʺ�.spr");

				if (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,Item[pObjs[i].Obj.uId].GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth, m_nHeight, nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo, sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					if (bgCur == NULL)
						return;
					char nItemKey[64];
					sprintf(nItemKey, "item_%u_%d_%d", Item[pObjs[i].Obj.uId].GetID(), no.DataX, no.DataY);
					std::string nKey = nItemKey;
					Sprite *nItemSpr = (Sprite *)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = Sprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);

						if (nIsLock)
							ParentNode_Item->addChild(nItemSpr, 0);
						else
							ParentNode_Item->addChild(nItemSpr, 1);

						if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//����װ�� �ɵ�����Ʒ
							char stack[32];
							t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0, 0));
							stuckCountlabel->setPosition(ccp(0, 0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel, 1);
						}
					}
					//��ʼ������
					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_ItemData[nKey].uId = pObjs[i].Obj.uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX = pObjs[i].Region.h;     //�����е����Xλ�� �ڼ������� 25x25
					m_ItemData[nKey].DataY = pObjs[i].Region.v;     //�����е����Yλ��
					m_ItemData[nKey].DataW = pObjs[i].Region.Width; //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
					m_ItemData[nKey].DataH = pObjs[i].Region.Height;//��Ʒ�Ŀ��(ռ���˶��ٸ�����)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //����Я��

																	 //ccColor4B color = ccc4(112, 128, 144, 150); //112, 128, 144
																	 //t_sprintf(nItemKey,"color_%d",i+1);
					strcat(nItemKey, "_color");
					std::string nColorKey = nItemKey;

					KuiEffect *  ncolorLayer = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
					if (!ncolorLayer)
					{
						CCSize _ccSize = CCSizeMake(no.DataW*ITEM_CELL_SIZE - 2, no.DataH*ITEM_CELL_SIZE - 2);
						ccColor4B _ccColor = ccc4(0, 93, 57, 120);// ccc4(112, 128, 144, 150);
						CCSize _ccPointOffset = CCSizeMake(0, 0);
						int nTempColor = 0;
						if (Item[pObjs[i].Obj.uId].GetGenre() == item_equip)
						{
							if (Item[pObjs[i].Obj.uId].GetGoldId()>0)
							{
								if (Item[pObjs[i].Obj.uId].IsPlatina())
									nTempColor = 3;//�׽�
								else
									nTempColor = 2;//�ƽ�
							}
							if (Item[pObjs[i].Obj.uId].IsPurple()) //��װ
								nTempColor = 1;
						}

						ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiSellItem::layerCallBakc));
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

					//��ɫ��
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

					/*; ����ɫ��͸����
					Alpha = 120
					; һ�� / ���� / ����
					NormalColor = 0, 93, 57
					; ������ / ����װ��
					NotUseableColor = 97, 2, 0
					; �ض��Ĳ�ͬ���
					SpecialColor = 101, 73, 21
					; ���ָ��ָ�����Ʒ
					MouseOverColor = 3, 0, 68
					; ������Ʒ��λ�õ���ɫ
					PutdownColor = 138, 92, 25
					; ��������ڰ�̯����Ʒ��ɫ
					PriceMarkedColor = 173, 181, 121*/

					if (eProp == IIEP_NOT_USEABLE)  //������
					{
						ccColor4B color_ = ccc4(97, 2, 0, 120);// ccc4(128, 0, 0, 125);
						ncolorLayer->setDialogColor(color_);
					}
					if (nIsLock)
						ncolorLayer->setDialogColor(ccc4(0, 0, 140, 125));
				}
			}
		}
		free(pObjs); //�ͷ��ڴ�
		pObjs = NULL; //���
	}
	
}

//����ȷ��ȡ����ť,���������ò���󣬵��ò�ص�����
void KuiSellItem::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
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
	//�ر�
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\����\\���ߣ��ر�.spr");
	g_StrLower(nSprName);
	bgCur =_getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiSellItem::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(0,0));
	//���� \spr\Ui3\������\ͼ��\zenglibtn.spr
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\������\\ͼ��\\zenglibtn.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * zhengliConfirm = CCMenuItemSprite::create(sprite_zhengli_normal, sprite_zhengli_select, this, menu_selector(KuiSellItem::zhengCallBackFunc));
	zhengliConfirm->setPosition(ccp(0,28));
	//zhengliConfirm->setEnabled(false);

	//�й�
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\����\\��̯\\�й�.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_tuo_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_tuo_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * tuoConfirm = CCMenuItemSprite::create(sprite_tuo_normal, sprite_tuo_select, this, menu_selector(KuiSellItem::tuoguanCallBackFunc));
	tuoConfirm->setPosition(ccp(65,28));
	//�ٸ�
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\����\\��̯\\���ù��.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_gao_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_gao_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * gaoConfirm = CCMenuItemSprite::create(sprite_gao_normal, sprite_gao_select, this, menu_selector(KuiSellItem::gaoCallBackFunc));
	gaoConfirm->setPosition(ccp(-63,68));

	//���
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\����\\��̯\\���.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_biao_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_biao_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * biaoConfirm = CCMenuItemSprite::create(sprite_biao_normal, sprite_biao_select, this, menu_selector(KuiSellItem::biaoCallBackFunc));
	biaoConfirm->setPosition(ccp(-3,68));

	//��ʼ��̯
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\����\\��̯\\��̯.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_kuai_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_kuai_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * kuaiConfirm = CCMenuItemSprite::create(sprite_kuai_normal, sprite_kuai_select, this, menu_selector(KuiSellItem::tanCallBackFunc));
	kuaiConfirm->setPosition(ccp(63,68));

	menu = CCMenu::create(closeConfirm,gaoConfirm,biaoConfirm,kuaiConfirm,zhengliConfirm,tuoConfirm,NULL);
	//menu->setPosition(ccp(bgSpritePoint.x-m_size.width/2,bgSpritePoint.y-m_size.height/2));//�˵�λ������Ϊ����������
	menu->setPosition(ccp(m_size.width/2,45));//�˵�λ������Ϊ����������
	ParentNode_Item->addChild(menu);         //�ӵ�������


	CCSize nTempSize =CCSizeMake(60,30);

	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\����\\����������\\ͨ�õĶ��ֱ�ǩ.spr");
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
	btnPageBox_7->setTitleText(translate(strCoreInfo["Sell_Kind"].c_str()).c_str());
	btnPageBox_7->setPosition(ccp(10+nTempSize.width/2,75));
	btnPageBox_7->setTag(1);
	btnPageBox_7->setTagbyKey("1");
	btnPageBox_7->addTouchEventListener(this,toucheventselector(KuiSellItem::touchBtnEvent_tan));
	//m_pLayer->addChild(btnPageBox_7);
	ParentNode_Item->addChild(btnPageBox_7);
	ccColor3B ccNameColor={0,255,0};

	CCMenuItemFont *YLItem = CCMenuItemFont::create(translate(strCoreInfo["Sell_By_Money"].c_str()).c_str(),this, menu_selector(KuiSellItem::menuTanCallback));
	CCSize _ITenSize = YLItem->getTextSize();
	YLItem->setTextColor(ccNameColor);
	YLItem->setFontSizeObj(16);
	YLItem->setPositionX(0);
	YLItem->setPositionY(30);
	YLItem->setCustomTag(1);


	CCMenuItemFont *JBItem = CCMenuItemFont::create(translate(strCoreInfo["Sell_By_Gold"].c_str()).c_str(),this, menu_selector(KuiSellItem::menuTanCallback));
	_ITenSize = JBItem->getContentSize();// getTextSize();
	JBItem->setTextColor(ccNameColor);
	JBItem->setFontSizeObj(16);
	JBItem->setPositionX(0);
	JBItem->setPositionY(60);
	JBItem->setCustomTag(2);

	tan_Menu = CCMenu::create(YLItem,JBItem, NULL);
	tan_Menu->setVisible(false);
	tan_Menu->setAnchorPoint(ccp(0,0));
	tan_Menu->setContentSize(_ITenSize);
	tan_Menu->setPosition(ccp(nTempSize.width/2-_ITenSize.width/2,75));
	ParentNode_Item->addChild(tan_Menu);
	
	/*char nTempStr[64];
	sprintf(nTempStr, "W:%.2f H:%.2f", _ITenSize.width, _ITenSize.height);
	ccMessageBox_new(nTempStr, "", true);*/

}

void KuiSellItem::menuTanCallback(CCObject* pSender)
{
	if (!pSender) return;

	CCMenuItem * nCurMenuTtem= (CCMenuItem *)pSender;

	if (nCurMenuTtem)
	{
		char str[128]={0};
		switch(nCurMenuTtem->getCustomTag())
		{
		case 1://����ģʽ
			{
				nSellModel = nCurMenuTtem->getCustomTag();
				t_sprintf(str, "%s %s", translate(strCoreInfo["G_TITLE_SYSTEM"].c_str()).c_str(), translate(strCoreInfo["SellMoneyMess"].c_str()).c_str());
				ccMessageBox_new(str,"",true);
				//this->addChild(KuiWarnInfo::creat(title,warmtext,1),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
				
			}
			break;
		case 2://���ģʽ
			{
				nSellModel = nCurMenuTtem->getCustomTag();
				t_sprintf(str, "%s %s", translate(strCoreInfo["G_TITLE_SYSTEM"].c_str()).c_str(), translate(strCoreInfo["SellGoldMess"].c_str()).c_str());
				ccMessageBox_new(str,"",true);
				//this->addChild(KuiWarnInfo::creat(title,warmtext,1),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			}
			break;
		default:
			break;
		}
	}

	if  (tan_Menu)
	{
		if (tan_Menu->isVisible())
		{
//			tan_Menu->setTouchEnabled(false);
			tan_Menu->setVisible(false);
		}
	}
}

void KuiSellItem::touchBtnEvent_tan(CCObject *pSender, TouchEventType type)
{
	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::YELLOW);
				switch(nTbtn->getTag())
				{
				case 1:
					{
						if  (tan_Menu)
						{
							if (tan_Menu->isVisible())
							{
								tan_Menu->setTouchEnabled(false);
						        tan_Menu->setVisible(false);
							}
							else
							{
								tan_Menu->setTouchEnabled(true);
								tan_Menu->setVisible(true);
							}
						}
					}
					break;
				default:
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


void KuiSellItem::closegaoPadCallback(CCNode *pNode)
{
	if (pNode)
	   t_sprintf(m_ShopName, "%s", pNode->GetTagbyKey().c_str());

	m_gaoPadIsOpen = false;
	/*this->setTouchEnabled(true);//���ò��ܴ���
	menu->setEnabled(true);
	menu->setTouchEnabled(false);
	menu->setTouchEnabled(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,-128,true);
	menu->setEnabled(true);*/
}

void KuiSellItem::closesavemonyPadCallback(CCNode *pNode)
{
	//int nMaxMoney = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetsMon(room_repository);
	if (pNode)
	{
		KUiObjAtContRegion	Obj;
		Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
		Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
		Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
		Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
		Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
		Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
		Obj.eContainer    = UOC_ITEM_TAKE_WITH;

		//int nModel=0;

		/*if(m_YinModel.IsButtonChecked())  //  //��ť������
			nModel=1;
		else if (m_JinModel.IsButtonChecked())
			nModel=2;*/
		char nTempStr[64];
		t_sprintf(nTempStr, "%s", pNode->GetTagbyKey().c_str());
		int nPrice = g_Atoui(nTempStr);
		if  (nPrice>0)
		   m_IsSetPriceCount++;
		else
		{
			m_IsSetPriceCount --;
			if (m_IsSetPriceCount<0)
				m_IsSetPriceCount=0;
		}
		g_pCoreShell->OperationRequest(GDI_SET_TRADE_ITEM,(unsigned long)(&Obj),nPrice,nSellModel);
	   // ccMessageBox_new(pNode->GetTagbyKey().c_str(),"test");
	}
	m_savemoneyPadIsOpen = false;
	/*this->setTouchEnabled(true);//���ò��ܴ���
	menu->setEnabled(true);
	menu->setTouchEnabled(false);
	menu->setTouchEnabled(true);
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,-128,true);
	*/
}
//ʹ��
void KuiSellItem::tuoguanCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}
	if (m_EqdescPadIsOpen)
	{  
		m_EqdescPadIsOpen = false;
		this->removeChildByTag(1002,true);
	}
	if (g_pCoreShell)
        g_pCoreShell->OperationRequest(GOI_LIXIAN, 0, 0);  //������������
}

void KuiSellItem::gaoCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}
	if (m_EqdescPadIsOpen)
	{  
		m_EqdescPadIsOpen = false;
		this->removeChildByTag(1002,true);
	}
	if (m_savemoneyPadIsOpen)
		this->removeChildByTag(1003,true);

	if (m_gaoPadIsOpen)
		this->removeChildByTag(1004,true);
	char str[128] = { 0 };
	t_sprintf(str, "%s", translate(strCoreInfo["InputMoney"].c_str()).c_str());
	CCLayer * savemonyLayer = KuigetStringInUI::create(str,1,36,NULL,NULL,2,this,callfuncN_selector(KuiSellItem::closegaoPadCallback),1);
	m_gaoPadIsOpen  = true;
	this->addChild(savemonyLayer,2,1004);
	//this->setTouchEnabled(false);
}

void KuiSellItem::tanCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}
	if (m_EqdescPadIsOpen)
	{  
		m_EqdescPadIsOpen = false;
		this->removeChildByTag(1002,true);
	}

	int index = Player[CLIENT_PLAYER_INDEX].m_nIndex;

	if (index>0 && index<MAX_NPC && Npc[index].m_BaiTan)
	{
        CCLOG("GDI_PLAYER_TRADE KuiSellItem 688: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
		g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE,(unsigned long)(&m_ShopName), 0);
		return;
	}

	int m_IsSetPrice=0;
	m_IsSetPrice = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 1); //��̯��Ʒ������
	if (m_IsSetPrice<=0)
	{//�Ƿ������˼۸�
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Pricing_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

    if (g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE,(unsigned long)(&m_ShopName),true))
	{//��̯�ɹ� ����������ס��Ļ
        CCLOG("GDI_PLAYER_TRADE KuiSellItem 704: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
		CCLayer * sItemsLayer = KuiLockscree::create(this,callfuncN_selector(KuiSellItem::closelockPadCallback));
		isDoIt = true;
		this->addChild(sItemsLayer,ORDER_UI_DIALOD,100);
	}
	else
	{

	}
}

void KuiSellItem::closelockPadCallback(CCNode *pNode)
{
	isDoIt = false;
	if (g_pCoreShell) //�رհ�̯
	   g_pCoreShell->OperationRequest(GDI_PLAYER_TRADE,(unsigned long)(&m_ShopName), 0);
    CCLOG("GDI_PLAYER_TRADE KuiSellItem 719: %d -m_ShopName: %s", GDI_PLAYER_TRADE, m_ShopName);
}

void KuiSellItem::biaoCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}
	if (m_EqdescPadIsOpen)
	{  
		m_EqdescPadIsOpen = false;
		this->removeChildByTag(1002,true);
	}

	char str[128] = { 0 };

	if  (m_ItemData.count(nstrCurSelItemKey)<=0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	/*if  (m_ItemData[nstrCurSelItemKey].uId>0 || m_ItemData[nstrCurSelItemKey].uId<MAX_ITEM)
	{
		if (Item[m_ItemData[nstrCurSelItemKey].uId].GetGenre()==0)
		{
#ifdef WIN32
		ccMessageBox_new("����Ʒ���ܱ�۸�","��ʾ:");
#else
		ccMessageBox_new(UTEXT("����Ʒ���ܱ�۸�",1).c_str(),UTEXT("��ʾ:",1).c_str());
#endif	
		    return;
		}
	}*/

	if (m_savemoneyPadIsOpen)
		this->removeChildByTag(1003,true);
	//1Ϊ��Ǯ������ΪȡǮ
	t_sprintf(str, "%s", translate(strCoreInfo["InputMoney"].c_str()).c_str());
	CCLayer * savemonyLayer = KuigetStringInUI::create(str,1,10,NULL,NULL,1,this,callfuncN_selector(KuiSellItem::closesavemonyPadCallback),1);
	m_savemoneyPadIsOpen = true;
	this->addChild(savemonyLayer,2,1003);
	//this->setTouchEnabled(false);//���ò��ܴ���
	return;

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_TAKE_WITH;

	if (g_pCoreShell)
	{
		if (g_pCoreShell->OperationRequest(GOI_NPC_ITEM_BREAK,(unsigned long)(&Obj), 1))
		{//��ֳɹ���,������ʾ
			char nKey[64];
			t_sprintf(nKey,"item_%u",Item[Obj.Obj.uId].GetID());
			std::string nItemKey = nKey;
			CCSprite *nItemSpr =(CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
			if (nItemSpr)
			{
				LabelTTF *stacklabel =(LabelTTF *)nItemSpr->getChildByTagKey("stack");
				if (stacklabel)
				{
					int nstackCount = Item[Obj.Obj.uId].GetStackNum();
					t_sprintf(nKey,"%d",nstackCount);
					stacklabel->setString(nKey);
				}
			}
		}
	}
}


void KuiSellItem::zhengCallBackFunc(CCObject * pSender)
{
	if (!pSender) return;
	Node *nBtnNode = (Node *)pSender;

	char str[128] = { 0 };

	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}
	if (m_EqdescPadIsOpen)
	{  
		m_EqdescPadIsOpen = false;
		this->removeChildByTag(1002,true);
	}

	if  (m_ItemData.count(nstrCurSelItemKey)<=0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //��¼�򿪴��ڵ�����

	unsigned int nBakChickTime = nBtnNode->getCustomTag();
	if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
		return;
	nBtnNode->setCustomTag(nCurChicktime);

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

//ִ���ϲ����Ļص��������رյ�����
void KuiSellItem::buttonCallBackFunc(CCObject * pSender)
{
	if  (!pSender)
	{
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(NULL);
	}
	else
	{
		CCNode * node = dynamic_cast<CCNode *>(pSender);
		//node->setTag(3000);//����tag���ڵ��ò���Ի�ȡ��
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(node);
	}
	
	this->removeFromParent();
}

//�رյ�����
void KuiSellItem::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuiSellItem::getRect(KuiEffect* pNode)
{
	//m_origin ���������������Ļ�Ŀ�ʼλ��
	CCRect  rc;

	if (!pNode)  return rc;

	rc.origin = pNode->getDialogPosition();                //��������ͼ��ƫ��
	rc.size   = pNode->getDialogSize();                    //�����Ʒ�Ŀ�Ⱥ͸߶�
	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //��������
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //���ϱ�    //- rc.origin.y

	return rc;
}

void KuiSellItem::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

	Point curPos = ParentNode_Item->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //����ڷ�Χ�� �Ϳ����϶�
	if (!_bScrolling)
	{//�Ѿ�������Χ
		ParentNode_Item->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//�ƶ���
void KuiSellItem::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling ||!__isCanMove) return;
	//CCTouch *touch = (CCTouch*)pTouches->anyObject();
	//if  (nPartNode)
	//	nPartNode->setVisible(false);
	//__loopTime = MAX_LOOP_TIME;
	CCPoint point   = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);
	//CCNode *content = clipper->getChildByTag(2);                   //����ͼƬ��λ��
	ParentNode_Item->setPosition(ccpAdd(ParentNode_Item->getPosition(),diff));
	m_origin      = ParentNode_Item->getPosition();
	m_lastPoint = point;
}
//��������onTouchBegan������true
bool KuiSellItem::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	//CCSetIterator it = pTouch->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	//containsPoint(convertTouchToNodeSpaceAR(touch))
	CCPoint point = ParentNode_Item->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
	m_bScrolling = rect.containsPoint(point); //����ڷ�Χ�� �Ϳ����϶�
	m_lastPoint = point;

	CCPoint location = pTouch->getLocation();//Ŀ�ĵ�����?��Ļ�����
	CCSprite * SkillNode = NULL;
	KuiEffect *nCurColorlayer = NULL;
	bool isthis = false;

	_ItemData::iterator it;
	for (it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
		{////����ĳ���ܵļӳ�
			char nKey[64];
			sprintf(nKey, "item_%u_%d_%d_color", Item[it->second.uId].GetID(), it->second.DataX, it->second.DataY);
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
			sprintf(nKey, "item_%u_%d_%d", Item[it->second.uId].GetID(), it->second.DataX, it->second.DataY);
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (getRect(nCurColorlayer).containsPoint(location))
				{//������
					if (SkillNode)
					{
						//	m_selectedNode =nCurColorlayer;
						SkillNode->setColor(Color3B::RED);

						nstrCurSelItemKey = nItemKey;

						isthis = true;

						//KUiPlayerGameTime	pInfo;
						//memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						//ZeroMemory(&pInfo, sizeof(pInfo));

						//if (g_pCoreShell)
						//	g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);   //��¼�򿪴��ڵ�����
						//unsigned int  nBakChickTime_ = SkillNode->getCustomTag();
						//if (nBakChickTime_ > 0 && pInfo.npTime - nBakChickTime_ <= 2)
						//{//������� ˫��
						//	//chuanCallBackFunc(SkillNode);
						//	//ccMessageBox_new("˫��");
						//	return true;
						//}
						//SkillNode->setCustomTag(pInfo.npTime);

						KUiItemdObject nTempItemData;
						ZeroMemory(&nTempItemData, sizeof(nTempItemData));
						m_ItemData[nstrCurSelItemKey].nRect = getRect(nCurColorlayer);
						nTempItemData.nRect = m_ItemData[nstrCurSelItemKey].nRect;
						m_ItemData[nstrCurSelItemKey].nindex = -1;
						CCLayer * sDescLayer = KuiItemdesc::create(m_ItemData[nstrCurSelItemKey], this, callfuncN_selector(KuiSellItem::closeItemPadCallback), ITEM_DESC_TPEY_SHOWMONEY, BTN_ITME_BAITAN);
						m_descPadIsOpen = true;

						this->addChild(sDescLayer, 2, 1001);

					}
				}
				else
				{
					if (!isthis)
						nstrCurSelItemKey = "";

					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //Ĭ����ɫ
				}
			}

		}
	}//end for
	return true;
}

void KuiSellItem::closeItemPadCallback(CCNode *pNode)
{//��������б�Ǻţ���ȷ�����ĸ���ť
	m_descPadIsOpen = false;
}
void KuiSellItem::update(float delta)
{
	//ccMessageBox_new("����ѭ��","update");
	if (isOpen && g_pCoreShell)
	{
	    m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
		m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
		//char nPointCount[32];
	   /*if (pMoneyLabel)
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
	   }
	   */
	   if (g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOXEX_OPEN, 0))
		   m_nIstrue = true;
		   //	m_ItemEX.SetOpenClose(TRUE);
		   else
			   m_nIstrue = false;

	  //���µ�������
		   _ItemData::iterator it;
		   for( it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
		   {
			   if (it->second.uId>0 && it->second.uId<MAX_ITEM)
			   {
				   if  (Item[it->second.uId].GetGenre()==0)
					   continue;

				   char nItemKey[64];
				   t_sprintf(nItemKey,"item_%u",Item[it->second.uId].GetID());
				   std::string nKey =nItemKey;
				   CCSprite *nTempSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
				   if  (nTempSpr)
				   {
					   LabelTTF *stuckCountlabel = (LabelTTF *)nTempSpr->getChildByTagKey("stack");
					   if  (stuckCountlabel)
					   {
						   char nCount[32];
						   t_sprintf(nCount,"%d",Item[it->second.uId].GetStackNum());
						   stuckCountlabel->setString(nCount);
					   }
				   }
			   }
		   }
	}
}

void KuiSellItem::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("����ѭ��","draw");
}

void KuiSellItem::UpdateItem(KUiObjAtRegion* pItem, int bAdd)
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
        
        CCLOG("KuiSellItem::UpdateItem 1089 uId: %d-uGenre: %d", pItem->Obj.uId, pItem->Obj.uGenre);

		if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
			return;

		if (bAdd) //����
			AddObject(&Obj);
		else      //����
		{
			char nKey[64];
			sprintf(nKey, "item_%u_%d_%d_color", Item[Obj.uId].GetID(), Obj.DataX, Obj.DataY);
			std::string nColorKey = nKey;
			ParentNode_Item->removeChildByTagKey(nColorKey, true);
			sprintf(nKey, "item_%u_%d_%d", Item[Obj.uId].GetID(), Obj.DataX, Obj.DataY);
			std::string nItemKey = nKey;
			ParentNode_Item->removeChildByTagKey(nItemKey, true);
			m_ItemData.erase(nItemKey);
		}
	}
	else //����ȫ������Ʒ
		UpdateData();
}

void KuiSellItem::UpdateData()
{
	nstrCurSelItemKey = "";
	_ItemData::iterator it;
	for (it = m_ItemData.begin(); it != m_ItemData.end(); it++)
	{
		if (it->second.uId > 0 && it->second.uId < MAX_ITEM)
		{
			char nKey[64];
			sprintf(nKey, "item_%u_%d_%d_color", Item[it->second.uId].GetID(), it->second.DataX, it->second.DataY);
			std::string nColorKey = nKey;
			ParentNode_Item->removeChildByTagKey(nColorKey, true);
			sprintf(nKey, "item_%u_%d_%d", Item[it->second.uId].GetID(), it->second.DataX, it->second.DataY);
			std::string nItemKey = nKey;
			ParentNode_Item->removeChildByTagKey(nItemKey, true);
		}
	}
	m_ItemData.clear();

	KUiObjAtRegion* pObjs = NULL;
	int nCount = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //�õ��������Ʒ������

	m_nNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//���߳�ִ�У�nCountֵ����
		for (int i = 0; i < nCount; ++i)
		{
			KUiDraggedObject no;
			no.uGenre = pObjs[i].Obj.uGenre;
			no.uId = pObjs[i].Obj.uId;
			no.DataX = pObjs[i].Region.h;     //�����е����Xλ�� �ڼ������� 25x25
			no.DataY = pObjs[i].Region.v;     //�����е����Yλ��
			no.DataW = pObjs[i].Region.Width; //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
			no.DataH = pObjs[i].Region.Height;//��Ʒ�Ŀ��(ռ���˶��ٸ�����)
			if (Item && pObjs[i].Obj.uId > 0 && pObjs[i].Obj.uId < MAX_ITEM)
			{
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath, sizeof(nItemSprPath));

				if (!Item[pObjs[i].Obj.uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\�ʺ�.spr");
				else
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());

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
					ZeroMemory(&nItemKey, sizeof(nItemKey));
					sprintf(nItemKey, "item_%u_%d_%d", Item[pObjs[i].Obj.uId].GetID(), no.DataX, no.DataY);
					std::string nKey = nItemKey;
					CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						nItemSpr->setTagbyKey(nKey);
						ParentNode_Item->addChild(nItemSpr, 1);

						if (Item[pObjs[i].Obj.uId].GetGenre() != item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//����װ�� �ɵ�����Ʒ
							char stack[32];
							t_sprintf(stack, "%d", Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0, 0));
							stuckCountlabel->setPosition(ccp(0, 0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel, 1);
						}
					}
					//��ʼ������
					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_ItemData[nKey].uId = pObjs[i].Obj.uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX = pObjs[i].Region.h;     //�����е����Xλ�� �ڼ������� 25x25
					m_ItemData[nKey].DataY = pObjs[i].Region.v;     //�����е����Yλ��
					m_ItemData[nKey].DataW = pObjs[i].Region.Width; //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
					m_ItemData[nKey].DataH = pObjs[i].Region.Height;//��Ʒ�Ŀ��(ռ���˶��ٸ�����)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //����Я��

					strcat(nItemKey, "_color");
					std::string nColorKey = nItemKey;

					KuiEffect *  ncolorLayer = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
					if (!ncolorLayer)
					{
						CCSize _ccSize = CCSizeMake(no.DataW*ITEM_CELL_SIZE - 2, no.DataH*ITEM_CELL_SIZE - 2);
						ccColor4B _ccColor = ccc4(0, 93, 57, 120); //ccc4(112, 128, 144, 150);
						CCSize _ccPointOffset = CCSizeMake(0, 0);

						int nTempColor = 0;
						if (Item[pObjs[i].Obj.uId].GetGenre() == item_equip)
						{
							if (Item[pObjs[i].Obj.uId].GetGoldId() > 0)
							{
								if (Item[pObjs[i].Obj.uId].IsPlatina())
									nTempColor = 3;//�׽�
								else
									nTempColor = 2;//�ƽ�
							}
							if (Item[pObjs[i].Obj.uId].IsPurple()) //��װ
								nTempColor = 1;
						}

						ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiSellItem::layerCallBakc));
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0, 0));
						ParentNode_Item->addChild(ncolorLayer, 0);
					}

					int nCurX = m_StartPos.x + no.DataX*ITEM_CELL_SIZE + no.DataW*ITEM_CELL_SIZE / 2;
					int nCurY = m_StartPos.y + no.DataY*ITEM_CELL_SIZE + no.DataH*ITEM_CELL_SIZE / 2;

					nItemSpr->setPosition(ccp(nCurX, m_size.height - nCurY));
					//��ɫ��
					nCurX = m_StartPos.x + no.DataX*ITEM_CELL_SIZE + 1;
					nCurY = m_StartPos.y + no.DataY*ITEM_CELL_SIZE + no.DataH*ITEM_CELL_SIZE - 1;
					ncolorLayer->setPosition(ccp(nCurX, m_size.height - nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId = no.uId;
					Obj.Region.h = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_TAKE_WITH;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
						GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
					//if (eProp == IIEP_NORMAL) //����
					//else 
					if (eProp == IIEP_NOT_USEABLE)  //������
					{
						ccColor4B color_ = ccc4(97, 2, 0, 125); //ccc4(128, 0, 0,125);
						ncolorLayer->setDialogColor(color_);
					}
					//else if (eProp == IIEP_SPECIAL) //����������Ʒ
				}
			}
		}
		free(pObjs); //�ͷ��ڴ�
		pObjs = NULL; //���
	}
}

//������Ʒ
int KuiSellItem::AddObject(KUiDraggedObject* pObject)
{
	if (!pObject) return false;

	KUiDraggedObject no;
	no.uGenre = pObject->uGenre;
	no.uId = pObject->uId;
	no.DataX = pObject->DataX;     //�����е����Xλ�� �ڼ������� 25x25
	no.DataY = pObject->DataY;     //�����е����Yλ��
	no.DataW = pObject->DataW; //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
	no.DataH = pObject->DataH;//��Ʒ�Ŀ��(ռ���˶��ٸ�����)
	if (Item && pObject->uId > 0 && pObject->uId < MAX_ITEM)
	{
		int nIsLock = Player[CLIENT_PLAYER_INDEX].m_ItemList.getLock(pObject->uId);

		char nItemSprPath[256];
		ZeroMemory(nItemSprPath, sizeof(nItemSprPath));

		if (!Item[pObject->uId].GetImagePath())
			t_sprintf(nItemSprPath, "%s", "\\spr\\others\\�ʺ�.spr");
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
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\�ʺ�.spr");
				g_StrLower(nItemSprPath);
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
			}
			char nItemKey[64];
			ZeroMemory(&nItemKey, sizeof(nItemKey));
			sprintf(nItemKey, "item_%u_%d_%d", Item[pObject->uId].GetID(), pObject->DataX, pObject->DataY);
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
				{//����װ�� �ɵ�����Ʒ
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
			//��ʼ������
			m_ItemData[nKey].uGenre = pObject->uGenre;
			m_ItemData[nKey].uId = pObject->uId;
			m_ItemData[nKey].nindex = 0;
			m_ItemData[nKey].DataX = pObject->DataX;     //�����е����Xλ�� �ڼ������� 25x25
			m_ItemData[nKey].DataY = pObject->DataY;     //�����е����Yλ��
			m_ItemData[nKey].DataW = pObject->DataW; //��Ʒ�ĸ߶�(ռ���˶��ٸ�����)
			m_ItemData[nKey].DataH = pObject->DataH;//��Ʒ�Ŀ��(ռ���˶��ٸ�����)
			m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //����Я��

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
							nTempColor = 3;//�׽�
						else
							nTempColor = 2;//�ƽ�
					}
					if (Item[pObject->uId].IsPurple()) //��װ
						nTempColor = 1;
				}

				ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiSellItem::layerCallBakc));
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
			//��ɫ��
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
			//if (eProp == IIEP_NORMAL) //����
			//else 
			if (eProp == IIEP_NOT_USEABLE)  //������
			{
				ccColor4B color_ = ccc4(97, 2, 0, 125); //ccc4(128, 0, 0,125);
				ncolorLayer->setDialogColor(color_);
			}
			//else if (eProp == IIEP_SPECIAL) //����������Ʒ
			if (nIsLock)
				ncolorLayer->setDialogColor(ccc4(0, 0, 140, 125));
		}
	}
	return true;
}

void  KuiSellItem::layerCallBakc(CCNode *pNode)
{

}
