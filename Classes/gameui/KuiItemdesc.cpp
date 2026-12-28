#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiItemdesc.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KPlayer.h"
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
#include "../engine/Text.h"
#include "../gamecore/KSkillManager.h"
#include "../gamecore/KItem.h"
#include "../gameui/KuiItem.h"
#include "../gameui/KuiItemEx.h"
#include "../gameui/KuiShop.h"
#include "../gamecore/KBuySell.h"
#include "../gameui/KuiShowSprite.h"
#include "../gamecore/ImgRef.h"
#include <vn/gamecore/KCoreVN.h>

//#include "../gameui/StrokeLabel.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

#define COLOR_LINE_ITEM_W 1
KuiItemdesc::KuiItemdesc()
{
	_nInterval = 0;		        //帧间隔
	_nFlipTime = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	FramText2D = NULL;
	memset(&nSprInfo, 0, sizeof(nSprInfo));
	memset(picPath, 0, sizeof(picPath));
	nFrams = 0;
	_curFarms = 0;
	picSprite = NULL;
	_BtnKind = -1;
	isOpen = false;
	memset(&m_ItemData, 0, sizeof(KUiItemdObject));
	ptitleLabel = NULL;
	potherLabel = NULL;
	pdescLabel = NULL;
	pbaseLabel = NULL; //基本属性
	//prqLabel   = NULL;   //需求属性
	//pmagicLabel = NULL;//魔法属性
	colorLayer = NULL;
	nBakChickTime = 0;
	m_ShowKind = ITEM_DESC_TPEY_NONE;
	//m_nMoney = 0;
	//m_nXu = 0;
	//m_nNumObjects = 0;
	m_StartPos.x = 0;
	m_StartPos.y = 0;
	int i;
	for (i = 0; i<6; i++)
	{
		magicLabel[i] = NULL;
		ReqLabel[i] = NULL;
	}
	for (i = 0; i<10; i++)
	{
		goldSetLabel[i] = NULL;
	}

	pHaveLabel = NULL;
	pdescLabel_1 = NULL;
	pdescLabel_2 = NULL;
	IcoSor = NULL;
}

KuiItemdesc::~KuiItemdesc()
{
	isOpen = false;
	ptitleLabel = NULL;
	colorLayer = NULL;
}

KuiItemdesc * KuiItemdesc::create(int nshopIndex, KUiItemdObject nItemData, CCObject * callbackListener, SEL_CallFuncN callfun, int nBtnKind)
{
	KuiItemdesc * popLayer = KuiItemdesc::create();
	popLayer->m_ItemData = nItemData;
	popLayer->_BtnKind = nBtnKind;
	popLayer->addshopdesc(nshopIndex);
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}
//创建确定弹出框
KuiItemdesc * KuiItemdesc::create(KUiItemdObject nItemData, CCObject * callbackListener, SEL_CallFuncN callfun, int nShowKind, int nBtnKind)
{
	KuiItemdesc * popLayer = KuiItemdesc::create();
	popLayer->m_ItemData = nItemData;
	popLayer->m_ShowKind = nShowKind;
	popLayer->_BtnKind = nBtnKind;
	//popLayer->setTitle(title);
	//char msg[64];
	//t_sprintf(msg,"%d",popLayer->m_ItemData.uId);
	//ccMessageBox_new(msg,"KuiItemdesc");
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiItemdesc::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0, 30, 19, 180);
	colorLayer = CCLayerColor::create(color);//颜色层
											 //colorLayer->setPosition(CCPointMake(0,0));
	colorLayer->setAnchorPoint(ccp(0, 0));
	CCSize nColorSize;

	//if (nDisPlayMoDel != UI_SDISPLAY_MODEL_800)
	//	nColorSize.width = 250;
	//else
		
	//nColorSize.width = 270;
	//nColorSize.height = 200;
	nColorSize.width = 305;
	nColorSize.height= 315;
	
	colorLayer->setContentSize(nColorSize);//设置和窗口的大小
	this->addChild(colorLayer, -1);

	ParentNode_Team = colorLayer;
	colorLayer->setPosition(ccp((origin.x + visibleSize.width) / 2, (origin.y + visibleSize.height) / 2)); //
																										   //this->addChild(spriteBox);
																										   //获得背景图片的大小
	CCSize contentSize = colorLayer->getContentSize();
	m_size = contentSize;
	m_origin = colorLayer->getPosition();
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                              //调用函数
	this->setTouchMode(Touch::DispatchMode::ONE_BY_ONE); //禁止多点触摸
	return true;
}

void KuiItemdesc::addshopdesc(int nshopIndex)
{
	if (!g_pCoreShell) return;

	char str[128] = { 0 };

	//if (m_ItemData.uId<=0 || m_ItemData.uId>=MAX_ITEM) return;
	int nidx = m_ItemData.uId;
	int nIndex = BuySell.GetItemIndex(nshopIndex, nidx);
	KItem* pItem = BuySell.GetItemidx(nIndex);

	if (pItem == NULL)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Dest_NULL"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}

	ccColor3B nItemColor;
	ccColor3B __Color3B_BLUE = { 100,100,255 }; //100.100.255

	if (pItem->GetGenre() == item_equip)
	{
		int nItemKind = 0;
		nItemKind = pItem->getItemKind();
		if (nItemKind == 1)
			nItemColor = Color3B::YELLOW; //黄色
		else if (nItemKind == 2)
			nItemColor = __Color3B_BLUE;//Color3B::BLUE;   //蓝色  R=100 G=100 B=255
		else if (nItemKind == 3)
			nItemColor = Color3B::MAGENTA;//品红
		else
			nItemColor = Color3B::WHITE;
	}
	else
		nItemColor = ccc3(140, 255, 255);


	int  nEnChance = pItem->GetEnChance();
	int  nItemGenre = pItem->GetGenre();
	int  nDetailType = pItem->GetDetailType();
	int  nParticularType = pItem->GetParticular();
	int  nItemLevel = pItem->GetLevel();
	int  nIsPlatina = pItem->GetIsPlatima();
	int  nGenKind = m_ItemData.nGenkind;
	int  i;
	char nItemName[80], pszMsg[128];
	ZeroMemory(&pszMsg, sizeof(pszMsg));
	t_sprintf(nItemName, "%s",translate(pItem->GetName()).c_str());
	m_StartPos.x = 24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 72;//+ITEM_CELL_SIZE/2;
	float _nTempOffY = 0;
	CCSize nDsize;
	float offSet = 0;
	nDsize.width = m_size.width;
	nDsize.height = 0;
	int nActive = 0;
	if (m_ItemData.nGenkind == UOC_EQUIPTMENT)
	{//装备着的 
		nActive = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetActiveAttribNum(m_ItemData.uId);

		if (Player[CLIENT_PLAYER_INDEX].m_ItemList.GetIfActive())
		{//如果是打开的
			nActive = 3;
		}
	}
	//6个魔法属性
	int nTempLen = 0;
	int nCurLen = 0;
	char magicMsg[256];
	ZeroMemory(&magicMsg, sizeof(magicMsg));
	int nTempOff = 0;
	//for (i = 0; i < 6; ++i)  //蓝装，黄装，紫装
	int s = 0;
	for (i = 6; i--; s += i)
	{
		if (nItemGenre != item_equip)
			break;
		int  nAttribType = pItem->GetAttribType(i);
		if (!nAttribType) //这个属性位置的数组中没有数据的 // nAttribType属性类型编码（int数字）
		{
			if (pItem->IsPurple() && i< pItem->GetPoint())  //打孔了
			{//紫装
				t_sprintf(magicMsg, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_NULL));
			/*
				switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}
*/
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if (magicLabel[i]->getContentSize().width>_nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->setColor(nItemColor);
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
			continue;
		}
		KMagicAttrib nCurAttrib;
		ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
		nCurAttrib = pItem->getaryMagicAttrib(i);
#ifdef WIN32
		char* pszInfo = (char *)g_MagicDesc.GetDesc(&nCurAttrib);
#else
		//char* pszInfo = (char *)g_MagicDesc.GetDesc_(&nCurAttrib);
		char pszInfo[512];
		ZeroMemory(pszInfo, sizeof(pszInfo));
		g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
		if (!pszInfo || !pszInfo[0])
			continue;
		if ((i & 1) == 0) //i=1 默认是激活 奇数判断
		{//1 3 5 奇数
			t_sprintf(magicMsg, "%s", pszInfo);
			/*
			switch (_clientlanguage)
			{
			case LANGUAGE_KIND_CN:
				magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
				break;
			default:
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
				break;
			}
			*/
			magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

			if (magicLabel[i]->getContentSize().width>_nTempOffY)
				_nTempOffY = magicLabel[i]->getContentSize().width;

			magicLabel[i]->setDimensions(nDsize);

			magicLabel[i]->setAnchorPoint(ccp(0, 0));
			magicLabel[i]->setPosition(ccp(0, offSet));
			magicLabel[i]->setColor(nItemColor);
			magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
			ParentNode_Team->addChild(magicLabel[i], 1);
			offSet += magicLabel[i]->getContentSize().height + 1;
		}
		else
		{//2 4 6 偶数
			if ((i >> 1) < nActive) // 如果是被激活的
			{
				t_sprintf(magicMsg, "%s", pszInfo);
			
				/*switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}*/
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if (magicLabel[i]->getContentSize().width>_nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->setColor(nItemColor);
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
			else
			{//没有被激活
				t_sprintf(magicMsg, "%s", pszInfo);
			
				/*switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}*/
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if (magicLabel[i]->getContentSize().width>_nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->setColor(Color3B::GRAY);
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
		}
	}
	//6个需求属性
	char reqMsg[256];
	ZeroMemory(&reqMsg, sizeof(reqMsg));
	nTempOff = 0;
	int  nreqCount = pItem->getReqCount();
	s = 0;
	//for (i = nreqCount; i--; s += i)
	for (i = 0; i <nreqCount; ++i) 
	{
		int nreqnAttribType = pItem->GetItemReqType(i);

		if (!nreqnAttribType)
			continue;

		KMagicAttrib nCurAttrib;
		ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
		nCurAttrib = pItem->getaryRequireAttrib(i);
#ifdef WIN32
		char* pszInfo = (char *)g_MagicDesc.GetDesc(&nCurAttrib);
#else
		char pszInfo[512];
		ZeroMemory(pszInfo, sizeof(pszInfo));
		g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 

		if (!pszInfo || !pszInfo[0])
			continue;

		t_sprintf(reqMsg, "%s", pszInfo);

		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			ReqLabel[i] = Label::createWithTTF(G2U(reqMsg).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			ReqLabel[i] = Label::createWithTTF(reqMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
	     }*/
		ReqLabel[i] = Label::createWithTTF(reqMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (ReqLabel[i]->getContentSize().width>_nTempOffY)
			_nTempOffY = ReqLabel[i]->getContentSize().width;

		ReqLabel[i]->setDimensions(nDsize);

		ReqLabel[i]->setAnchorPoint(ccp(0, 0));
		ReqLabel[i]->setPosition(ccp(0, offSet));
		ReqLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(ReqLabel[i], 1);

		if (i >= 0 && i<nreqCount)
		   offSet += ReqLabel[i]->getContentSize().height + 1;

		if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.EnoughAttrib(&nCurAttrib))
			ReqLabel[i]->setColor(Color3B::RED);
	}
	//7个基本属性
	char baseMsg[256];
	ZeroMemory(&baseMsg, sizeof(baseMsg));
	int  nbaseCount = pItem->getBaseCount();
	s = 0;
	//for (i = nbaseCount; i--; s += i)
	for ( i = 0; i <nbaseCount; i++)  //基本属性
	{
		int nAttribType = pItem->GetItemBaseType(i);

		if (!nAttribType)
			continue;

		if (nAttribType == magic_durability_v)
		{
			char szDurInfo[64] = { 0 };
			int  m_nCurrentDur = pItem->GetDurability();
			if (m_nCurrentDur == -1)
		        t_sprintf(szDurInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_FOREVER));
			else
			{
				if (pItem->GetDurability() <= 3 && pItem->GetDurability()>0)
				{
					if (nItemGenre == item_equip && nDetailType == equip_mask)
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_COUNT), pItem->GetDurability(), pItem->GetMaxDurability());
					else
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_NEEDFIX), pItem->GetDurability(), pItem->GetMaxDurability());
				}
				else
				{
					if (nItemGenre == item_equip && nDetailType == equip_mask)
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_COUNT), pItem->GetDurability(), pItem->GetMaxDurability());
					else
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_LIFE), pItem->GetDurability(), pItem->GetMaxDurability());
				}
			}
			strcat(baseMsg, szDurInfo);
		/*	if (i <= 0)
				break;*/
			if (i == nbaseCount-1)
				break;

			   strcat(baseMsg, "\n");
		}
		else
		{//其他属性
			KMagicAttrib nCurAttrib;
			ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
			nCurAttrib = pItem->getaryBaseAttrib(i);
			//g_MagicDesc.GetDesc_New(pszInfo,&(nCurAttrib));
#ifdef WIN32
			char* pszInfo = (char *)g_MagicDesc.GetDesc(&nCurAttrib);
#else
			//char* pszInfo = (char *)g_MagicDesc.GetDesc_(&nCurAttrib);
			char pszInfo[512];
			ZeroMemory(pszInfo, sizeof(pszInfo));
			g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
			if (!pszInfo || !pszInfo[0])
				continue;
			strcat(baseMsg, pszInfo);
			/*if (i <= 0)
				break;*/
			if (i == nbaseCount-1)
				break;

			   strcat(baseMsg, "\n");
		}
	}

	if (nbaseCount)
	{
		/*
		switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pbaseLabel = Label::createWithTTF(UTEXT(baseMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pbaseLabel = Label::createWithTTF(baseMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/
		pbaseLabel = Label::createWithTTF(baseMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (pbaseLabel->getContentSize().width>_nTempOffY)
			_nTempOffY = pbaseLabel->getContentSize().width;

		pbaseLabel->setDimensions(nDsize);
		//pbaseLabel->setDimensions(nDsize.width, nDsize.height);

		pbaseLabel->setAnchorPoint(ccp(0, 0));
		pbaseLabel->setPosition(ccp(0, offSet));
		pbaseLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pbaseLabel, 1);
		offSet += pbaseLabel->getContentSize().height + 1;
	}

	//-------------------------------镶嵌用的 矿石 原石 ----------------------------
	if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)
	{
		char pszMsg_[128];
		ZeroMemory(&pszMsg_, sizeof(pszMsg_));
		//玄铁矿----钟乳石
		char szIntor[64];
		KTabFile MagicTab;
		MagicTab.Load(TABFILE_MAGICALEVEL_PATH);
//		char szTmp[8];
		int nskillidx, nRows;
		//sprintf(szTmp,"%d",m_aryBaseAttrib[0].nValue[0]); //只能是第一个？ 行数 为 自身的幸运值
		nRows = MagicTab.GetHeight();
		nskillidx = Item[m_ItemData.uId].GetItemBaseMagic(0);//m_aryBaseAttrib[0].nValue[0];
		if (nskillidx>0)
			for (int k = 0; k<nRows; ++k)
			{
				int nDestidx, nMagcType;
				MagicTab.GetInteger(k + 1, "MAGIC_ID", 0, &nDestidx);
				MagicTab.GetInteger(k + 1, "MAGIC_TTPE", 0, &nMagcType);
				if (nDestidx == nskillidx && nMagcType == 0)
				{
					MagicTab.GetString(k + 1, "DESC", "", szIntor, 64);
					strcat(pszMsg_, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_SHUXING));
					strcat(pszMsg_, szIntor);
					strcat(pszMsg_, "\n");
					MagicTab.GetString(k + 1, "FIT_EQUIP", "", szIntor, 64);
					strcat(pszMsg_, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_POS_X));
					strcat(pszMsg_, szIntor);
					strcat(pszMsg_, "\n");
					break;
				}

			}
		MagicTab.Clear();

		//pdescLabel_2 = LabelTTF::create(UTEXT(pszMsg_, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial
//#ifdef WIN32				
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pdescLabel_2 = Label::createWithTTF(UTEXT(pszMsg_, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pdescLabel_2 = Label::createWithTTF(pszMsg_, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/

		pdescLabel_2 = Label::createWithTTF(pszMsg_, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
//#else
//		pdescLabel_2 = Label::createWithTTF(pszMsg_, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
//#endif

		if (pdescLabel_2->getContentSize().width>_nTempOffY)
			_nTempOffY = pdescLabel_2->getContentSize().width;

		pdescLabel_2->setDimensions(nDsize);

		pdescLabel_2->setAnchorPoint(ccp(0, 0));
		pdescLabel_2->setPosition(ccp(0, offSet));
		pdescLabel_2->setColor(Color3B::YELLOW);
		pdescLabel_2->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel_2, 1);
		offSet += pdescLabel_2->getContentSize().height + 1;
	}

	//说明　五行
	char szIntro[512], strSeries[64];
	ZeroMemory(&szIntro, sizeof(szIntro));
	ZeroMemory(&strSeries, sizeof(strSeries));
	nTempOff = 0;
	if (nItemGenre == item_equip || (nItemGenre == item_mine &&
		(nParticularType == 150 || nParticularType == 152 || nParticularType == 154 ||
		(nParticularType >= 200 && nParticularType <= 205)
			)))
	{//是装备就显示五行
		int  nSeries = pItem->GetSeries();
		switch (nSeries)
		{
		case series_metal:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_METAL));
			break;
		case series_wood:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_WOOD));
			break;
		case series_water:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_WATER));
			break;
		case series_fire:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_FIRE));
			break;
		case series_earth:
			t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_EARTH));
			break;
		}
		//pdescLabel = LabelTTF::create(UTEXT(strSeries, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial
//#ifdef WIN32				
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pdescLabel = Label::createWithTTF(UTEXT(strSeries, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pdescLabel = Label::createWithTTF(strSeries, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/
		pdescLabel = Label::createWithTTF(strSeries, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
/*#else
		pdescLabel = Label::createWithTTF(strSeries, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#endif	*/																															  

		if (pdescLabel->getContentSize().width>_nTempOffY)
			_nTempOffY = pdescLabel->getContentSize().width;

		pdescLabel->setDimensions(nDsize);

		pdescLabel->setAnchorPoint(ccp(0, 0));
		pdescLabel->setPosition(ccp(0, offSet));
		pdescLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel, 1);
		offSet += pdescLabel->getContentSize().height + 1;
	}

	//char szIntro[512];pdescLabel
	t_sprintf(szIntro, "%s", pItem->GetItmeInfo());
	if (szIntro[0])
	{//物品说明
//#ifdef WIN32
//		int newLen = TEncodeText(szIntro, strlen(szIntro));
//		pdescLabel_1 = LabelTTF::create(UTEXT(szIntro, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial
//																																			   //pdescLabel_1 = StrokeLabel::create_(UTEXT(szIntro,1).c_str(),UI_GAME_FONT_SONG,__FontSize,CCSizeMake(0,0),kCCTextAlignmentCenter,Color3B::WHITE,Color3B::BLUE,0.2,true);
//#else
//		t_sprintf(szIntro, UTEXT(szIntro, 1).c_str());
//		int newLen = TEncodeText(szIntro, strlen(szIntro));
//		pdescLabel_1 = LabelTTF::create(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial																														 //pdescLabel_1 = StrokeLabel::create_(UTEXT(szIntro,1).c_str(),UI_GAME_FONT_SONG,__FontSize,CCSizeMake(0,0),kCCTextAlignmentCenter,Color3B::WHITE,Color3B::BLUE,0.2,true);
//#endif

#ifdef WIN32	
		t_sprintf(szIntro, "%s", translate(szIntro).c_str());
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pdescLabel_1 = Label::createWithTTF(UTEXT(szIntro, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pdescLabel_1 = Label::createWithTTF(strSeries, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/
		pdescLabel_1 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#else
		t_sprintf(szIntro, "%s", translate(szIntro).c_str());
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		pdescLabel_1 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#endif

		//pdescLabel_1->enableOutline(Color4B::BLUE, 2);

		if (pdescLabel_1->getContentSize().width>_nTempOffY)
			_nTempOffY = pdescLabel_1->getContentSize().width;

		pdescLabel_1->setDimensions(nDsize);


		pdescLabel_1->setAnchorPoint(ccp(0, 0));
		pdescLabel_1->setPosition(ccp(0, offSet));
		pdescLabel_1->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel_1, 1);
		offSet += pdescLabel_1->getContentSize().height + 1;
	}
	
	
	//hien thi thoi gian han su dung item all
	char strThoiGianBan[64];
	ZeroMemory(&strThoiGianBan, sizeof(strThoiGianBan));
	if (pItem->GetExpirePoint())
    {
		int nTimeBan = pItem->GetExpirePoint();
		char szBuf[64] = {0};

		t_sprintf(szBuf, translate(strCoreInfo["G_ITEM_34"].c_str()).c_str(), nTimeBan);
		t_sprintf(strThoiGianBan, "<c=fire>%s<c>", szBuf);
		
		pdescRichText = CustomRichLabel(strThoiGianBan, _language_FontPath, __FontSize, nDsize, Color3B::GREEN);
		pdescRichText->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);

		if (pdescRichText->getContentSize().width > _nTempOffY)
				_nTempOffY = pdescRichText->getContentSize().width;

		pdescRichText->setPosition(ccp(0, offSet));
		ParentNode_Team->addChild(pdescRichText, 1);
		offSet += pdescRichText->getContentSize().height + 1;
	}
/*	//han su dung item
	//hien thi thoi gian han su dung item all
	char strThoiGianBan[64];
	ZeroMemory(&strThoiGianBan, sizeof(strThoiGianBan));
    if (pItem->GetExpirePoint()) //
    {
		int nTimeBan = pItem->GetExpirePoint();
        t_sprintf(strThoiGianBan, "Thoi gian ban: %02d ngay 00 gio 00 phut.", nTimeBan);
		strcat(otherzMsg, strThoiGianBan);
	}
	//han su dung item
*/

	
	//物品其他--------------------------------------------
	char otherzMsg[256];
	ZeroMemory(&otherzMsg, sizeof(otherzMsg));
/*	int nIsBang = pItem->GetIsBang();
	if (nIsBang <= 0)
		strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_NOBANG));
	else
		strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_BANG));
*/
	int  nUseMap = pItem->GetUseMapIdx();
	if (nUseMap>0)
	{
		strcat(otherzMsg, "\n");
		char nMapKey[32] = { 0 }, nMapName[64] = { 0 };
		ZeroMemory(&nMapName, sizeof(nMapName));
		t_sprintf(nMapKey, "%d_name", nUseMap);
		g_NpcMapDropRate.GetString("List", nMapKey, "null data", nMapName, sizeof(nMapName));

		if (nItemGenre == item_equip)//锁魂
			strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_LOCK_0));
		else
			strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_LOCK_1));

		int  nUseKind = pItem->GetUseKind();
		if (nUseKind == 0)  //锁魂地图
			strcat(otherzMsg, nMapName);
		else
		{
			t_sprintf(nMapName, "%s<%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_1), nUseMap, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_2));
			strcat(otherzMsg, nMapName);
		}
	}

	//if (m_ItemData.uGenre == UOC_NPC_SHOP)
	{//商店
		strcat(otherzMsg,"\n");
		char szPrice[32] = { 0 }, nInfo[4] = { 0 };
		int  ncSellModel = pItem->GetcModel();
		if (ncSellModel == moneyunit_money || ncSellModel == moneyunit_moneya)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_3));
		else if (ncSellModel == moneyunit_xu)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_4));
		else if (ncSellModel == moneyunit_expoint)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_11));
		else if (ncSellModel == moneyunit_jifen)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_12));
		else
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_5));
		int  nPrice = pItem->GetPrice();
		if (nPrice / BUY_SELL_SCALE_DE < 10000)//万
			t_sprintf(szPrice,"%s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), nPrice / BUY_SELL_SCALE_DE, nInfo);
		else
		{
			int vPrice = (nPrice / BUY_SELL_SCALE_DE) / 10000;//TakeTrader(TakeTrader(m_CommonAttrib.nPrice,nPriceScale), 10000);
			int lPrice = (nPrice / BUY_SELL_SCALE_DE) % 10000;//TakeRemainder(TakeTrader(m_CommonAttrib.nPrice, nPriceScale),10000);
			if (lPrice == 0)
				t_sprintf(szPrice,"%s %d %s %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8),vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), nInfo);
			else
				t_sprintf(szPrice,"%s %d %s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6),lPrice, nInfo);
		}
		strcat(otherzMsg, szPrice);
		//strcat(otherzMsg,"\n");
	}

//#ifdef WIN32				
	/*switch (_clientlanguage)
	{
	case LANGUAGE_KIND_CN:
		potherLabel = Label::createWithTTF(UTEXT(otherzMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	default:
		potherLabel = Label::createWithTTF(otherzMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	}*/
//#else
//	potherLabel = Label::createWithTTF(otherzMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
//#endif
	//potherLabel = LabelTTF::create(UTEXT(otherzMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial

	potherLabel = Label::createWithTTF(otherzMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
	if (potherLabel->getContentSize().width>_nTempOffY)
		_nTempOffY = potherLabel->getContentSize().width;

	potherLabel->setDimensions(nDsize);

	potherLabel->setAnchorPoint(ccp(0, 0));
	potherLabel->setPosition(ccp(0, offSet));
	potherLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
	ParentNode_Team->addChild(potherLabel, 1);
	offSet += potherLabel->getContentSize().height + 1;
	//if  (potherLabel->getContentSize().width <m_size.width)
	//{//如果小于默认的 就取最大长值
	//nCurLen=potherLabel->getStringLen();
	//if  (nCurLen>nTempLen)
	//	nTempLen = nCurLen;
	//}
	//物品名称　等级
	if (nEnChance)
	{//有加成的
		if (nItemGenre == 0)
		{
			char sItemName[80] = { 0 };
			t_sprintf(sItemName, "%s+%d", nItemName, nEnChance);//强化
			char    TextLevel[128] = { 0 };
			int     LevelItem = nItemLevel;
			if (LevelItem > 10)
			{
				if (LevelItem < 100)
				{
					if (LevelItem % 10 == 0)
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem / (LevelItem / 10));
					else
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem % 10);
				}
				else if (LevelItem < 1000)
				{
					if (LevelItem % 100 == 0)
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem / (LevelItem / 100));
					else
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem % 100);
				}
			}
			else
				t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem);
			strcat(pszMsg, TextLevel);
		}
		else
		{//非装备
			strcat(pszMsg, nItemName);
		}
	}
	else
	{//无加成的
		if (nItemGenre == 0)
		{//是装备
			char sItemName[80] = { 0 };
			t_sprintf(sItemName, "%s", nItemName);
			char    TextLevel[128] = { 0 };
			int     LevelItem = nItemLevel;

			if (LevelItem > 10)
			{
				if (LevelItem < 100)
				{
					if (LevelItem % 10 == 0)
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem / (LevelItem / 10));
					else
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem % 10);
				}
				else if (LevelItem < 1000)
				{
					if (LevelItem % 100 == 0)
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem / (LevelItem / 100));
					else
						t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem % 100);
				}
			}
			else
				t_sprintf(TextLevel,"%s[Lv%d]", sItemName, LevelItem);
			strcat(pszMsg, TextLevel);
		}
		else
		{//非装备
			strcat(pszMsg, nItemName);  //物品名字

			if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)
			{
				char nMsg[32] = { 0 };
				t_sprintf(nMsg,"[%d]Lv", nItemLevel);
				strcat(pszMsg, nMsg);
			}
			else if (strstr(nItemName,"玄晶"))
			{
				char nMsg[32] = { 0 };
				t_sprintf(nMsg,"[%d]Lv", nItemLevel);
				strcat(pszMsg, nMsg);
			}
			/*else if (nItemLevel>10)
			{
			char nMsg[32]={0};
			t_sprintf(nMsg,"[%d]级",nItemLevel);
			strcat(pszMsg, nMsg);
			}*/
		}
	}
//#ifdef WIN32				
	/*switch (_clientlanguage)
	{
	case LANGUAGE_KIND_CN:
		ptitleLabel = Label::createWithTTF(UTEXT(pszMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	default:
		ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	}*/
//#else
//	ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
//#endif
	//ptitleLabel = LabelTTF::create(UTEXT(pszMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial
	ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
	if (ptitleLabel->getContentSize().width>_nTempOffY)
		_nTempOffY = ptitleLabel->getContentSize().width;

	ptitleLabel->setDimensions(nDsize);

	ptitleLabel->setColor(nItemColor);
	ptitleLabel->setAnchorPoint(ccp(0, 0));
	ptitleLabel->setPosition(ccp(0, offSet));
	ptitleLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
	ParentNode_Team->addChild(ptitleLabel, 1);

	m_size.height = offSet + ptitleLabel->getContentSize().height + 1;
	//nCurLen=ptitleLabel->getStringLen();

	if (_nTempOffY >= nDsize.width)
		m_size.width = nDsize.width + 10;
	else
		m_size.width = _nTempOffY + 10;

	nDsize.width = m_size.width;


	if (nItemGenre == item_equip && nDetailType == equip_mask)
	{//面具
		int nNpcTemplateId = pItem->GetBaseMagic(); //ｎｐｃ行号
		int nNpcTempRow = nNpcTemplateId + 2;
		char ncParam1Key[32];
		g_NpcSetting.GetString(nNpcTempRow, "NpcResType", "", ncParam1Key, sizeof(ncParam1Key));

		KTabFile _npcTpye;
		if (ncParam1Key[0] && _npcTpye.Load("\\settings\\npcres\\人物类型.txt", TYPE_CONVER_ALL))
		{
			char sprName[64], picTempPath[128];
			_npcTpye.GetString(ncParam1Key, 3, "", picTempPath, sizeof(picTempPath));
			KTabFile _npcRes;
			if (picTempPath[0] && _npcRes.Load("\\settings\\npcres\\普通npc资源.txt", TYPE_CONVER_ALL))
			{
				_npcRes.GetString(ncParam1Key,4,"", sprName, sizeof(sprName));
				_npcRes.Clear();
				t_sprintf(picPath, "\\%s\\%s", picTempPath, sprName);
			}

			if (strstr(picPath, ".spr"))
			{
				g_StrLower(picPath);
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				FramText2D = _getinidata.findinidata_one(picPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (FramText2D)
				{
					_nInterval = nSprInfo.nInterval;
					IR_UpdateTime();
					_nFlipTime = IR_GetCurrentTime();

					picSprite = CCSprite::createWithTexture(FramText2D);
					picSprite->setAnchorPoint(ccp(0, 0));
					picSprite->setPosition(ccp(5, 0));
					ParentNode_Team->addChild(picSprite, 2);

					float offsetX = FramText2D->getContentSize().width + 10;
					m_size.width += offsetX;

					if (ptitleLabel)
						ptitleLabel->setPositionX(offsetX);
					if (pbaseLabel)
						pbaseLabel->setPositionX(offsetX);
					if (pdescLabel)
						pdescLabel->setPositionX(offsetX);

					if (pdescLabel_1)
						pdescLabel_1->setPositionX(offsetX);

					if (pdescRichText)
						pdescRichText->setPositionX(offsetX);

					if (pdescLabel_2)
						pdescLabel_2->setPositionX(offsetX);

					if (pHaveLabel)
						pHaveLabel->setPositionX(offsetX);
					if (potherLabel)
						potherLabel->setPositionX(offsetX);

					if (potherLabel)
						potherLabel->setPositionX(offsetX);

					for (i = 0; i<6; i++)
					{
						if (magicLabel[i])
							magicLabel[i]->setPositionX(offsetX);

						if (ReqLabel[i])
							ReqLabel[i]->setPositionX(offsetX);
					}

				}
			}
		}
		_npcTpye.Clear();

	}

	if (ptitleLabel)
		ptitleLabel->setDimensions(nDsize);
	if (pbaseLabel)
		//pbaseLabel->setDimensions(nDsize.width, nDsize.height);
		pbaseLabel->setDimensions(nDsize);
	if (pdescLabel)
		pdescLabel->setDimensions(nDsize);

	if (pdescLabel_2)
		pdescLabel_2->setDimensions(nDsize);

	if (pdescLabel_1)
		pdescLabel_1->setDimensions(nDsize);
 
	if (pHaveLabel)
		pHaveLabel->setDimensions(nDsize);
	if (potherLabel)
		potherLabel->setDimensions(nDsize);

	if (potherLabel)
		potherLabel->setDimensions(nDsize);

	for (i = 0; i<6; i++)
	{
		if (magicLabel[i])
			magicLabel[i]->setDimensions(nDsize);

		if (ReqLabel[i])
			ReqLabel[i]->setDimensions(nDsize);
	}

	float x = m_ItemData.nRect.origin.x - m_size.width;

	if (x<origin.x)
		x = m_ItemData.nRect.origin.x +/*m_size.width+*/m_ItemData.DataW;

	ParentNode_Team->setContentSize(m_size);
	//移动整层的位置
	if (m_ItemData.nRect.origin.y + m_size.height>visibleSize.height) //顶部
	{//如果超过了可见范围
		m_ItemData.nRect.origin.y = visibleSize.height - m_size.height - 10;
	}
	ParentNode_Team->setPosition(ccp(x, m_ItemData.nRect.origin.y));
}

void KuiItemdesc::closeShowSpritePad(CCNode* pNode)
{

}

void KuiItemdesc::addDialogData()
{
	if (!g_pCoreShell) return;

	if (m_ItemData.uId <= 0 || m_ItemData.uId >= MAX_ITEM) return;

	ccColor3B nItemColor;
	int nItemKind = 0;
	nItemKind = Item[m_ItemData.uId].getItemKind();
	ccColor3B __Color3B_BLUE = { 100,100,255 };

	if (Item[m_ItemData.uId].GetGenre() == item_equip)
	{
		int nItemKind = 0;
		nItemKind = Item[m_ItemData.uId].getItemKind();
		if (nItemKind == 1)
			nItemColor = Color3B::YELLOW; //黄色
		else if (nItemKind == 2)
			nItemColor = __Color3B_BLUE;//Color3B::BLUE;   //蓝色  R=100 G=100 B=255
		else if (nItemKind == 3)
			nItemColor = Color3B::MAGENTA;//品红
		else
			nItemColor = Color3B::WHITE;
	}
	else
		nItemColor = ccc3(140, 255, 255);

	int  nEnChance = Item[m_ItemData.uId].GetEnChance();
	int  nItemGenre = Item[m_ItemData.uId].GetGenre();
	int  nDetailType = Item[m_ItemData.uId].GetDetailType();
	int  nParticularType = Item[m_ItemData.uId].GetParticular();
	int  nItemLevel = Item[m_ItemData.uId].GetLevel();
	int  nIsPlatina = Item[m_ItemData.uId].GetIsPlatima();
	int  nGenKind = m_ItemData.nGenkind;
	int  i;
	char nItemName[80], pszMsg[128];
	ZeroMemory(&pszMsg, sizeof(pszMsg));
	t_sprintf(nItemName, "%s",translate(Item[m_ItemData.uId].GetName()).c_str());
	m_StartPos.x = 24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 72;//+ITEM_CELL_SIZE/2;
	CCSize nDsize;
	float offSet = 0;
	nDsize.width = m_size.width;
	nDsize.height = 0;
	int nActive = 0;
	float _nTempOffY = 0;
	if (m_ItemData.nGenkind == UOC_EQUIPTMENT)
	{//装备着的 
		nActive = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetActiveAttribNum(m_ItemData.uId);

		if (Player[CLIENT_PLAYER_INDEX].m_ItemList.GetIfActive())
		{//如果是打开的
			nActive = 3;
		}
	}
	//-------------------------黄金其他套装-----------------
	if (nItemKind == 1 /*&& m_CommonAttrib.nSet>0*/)
	{//是黄金
		KTabFile GoldTab;
		char szGoldName[80] = { 0 };
//		if (nIsPlatina == 0)
//			GoldTab.Load("\\update10\\settings\\item\\004\\GoldItem.txt");
//		else
//			GoldTab.Load("\\Settings\\item\\004\\platinaequip.txt");
        if (nIsPlatina == 0)
        {
            GoldTab.Load("\\update10\\settings\\item\\004\\GoldItem.txt");
            //ccMessageBox_new("KuiItemdesc Load GoldItem.txt");
        }
        else
        {
            GoldTab.Load("\\update10\\settings\\item\\004\\platinaequip.txt");
            //ccMessageBox_new("KuiItemdesc Load platinaequip.txt");
        }

		int nSetCount = Item[m_ItemData.uId].GetSetNum();
		int nSetId = Item[m_ItemData.uId].GetSetId();
		int nGoldId = Item[m_ItemData.uId].GetGoldId();
		int nSet = Item[m_ItemData.uId].GetSet();

		for (int k = 0; k < nSetCount; k++)  //显示套装另外件数
		{

			if (k >= 10) break;

			GoldTab.GetString(nGoldId + 3 - nSetId + k, 1, " ", szGoldName, sizeof(szGoldName));

			//g_GoldItemSuit
			int ncolor = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetGoldColor(nSet, k + 1);

			if (!szGoldName[0])
				continue;
			ccColor3B nNameColor = ccc3(255, 255, 255);
			switch (ncolor)
			{
			case 0:
				nNameColor = ccc3(110, 110, 0);
				break;
			case 1:
				nNameColor = ccc3(234, 189, 11);
				break;
			case 2:
				nNameColor = ccc3(255, 90, 0);
				break;
			default:
				nNameColor = ccc3(255, 255, 255);
				break;
			}
	
			/*
			switch (_clientlanguage)
			{
			case LANGUAGE_KIND_CN:
				goldSetLabel[k] = Label::createWithTTF(UTEXT(szGoldName, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
				break;
			default:
				goldSetLabel[k] = Label::createWithTTF(szGoldName, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
				break;
			}*/

			goldSetLabel[k] = Label::createWithTTF(translate(szGoldName).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);


			//goldSetLabel[k]->enableOutline(Color4B::BLACK, 2);

			if (goldSetLabel[k]->getContentSize().width>_nTempOffY)
				_nTempOffY = goldSetLabel[k]->getContentSize().width;

			goldSetLabel[k]->setDimensions(nDsize);
			goldSetLabel[k]->setAnchorPoint(ccp(0, 0));
			goldSetLabel[k]->setPosition(ccp(0, offSet));
			goldSetLabel[k]->setColor(nNameColor);
			goldSetLabel[k]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);		
			ParentNode_Team->addChild(goldSetLabel[k], 1);
			offSet += goldSetLabel[k]->getContentSize().height + 1;
		}	  //end for

		GoldTab.Clear();
	}
	//----------------------------------------------
	char magicMsg[256];
	ZeroMemory(&magicMsg, sizeof(magicMsg));
	int nTempOff = 0;
	int s = 0;
	for (i = 6; i--; s += i)
		//for (i = 0; i < 6; ++i)  //蓝装，黄装，紫装
	{
		if (nItemGenre != item_equip)
			break;
		int  nAttribType = Item[m_ItemData.uId].GetAttribType(i);
		if (!nAttribType) //这个属性位置的数组中没有数据的 // nAttribType属性类型编码（int数字）
		{
			if (Item[m_ItemData.uId].IsPurple() && i< Item[m_ItemData.uId].GetPoint())  //打孔了
			{//紫装
			 /*strcat(magicMsg, "未镶嵌\n");*/
				t_sprintf(magicMsg, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(),CLIENT_UI_ITEM_NULL));
				
				/*
				switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}*/
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if (magicLabel[i]->getContentSize().width>_nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);
				
				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setColor(nItemColor);
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
			continue;
		}
		KMagicAttrib nCurAttrib;
		ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
		nCurAttrib = Item[m_ItemData.uId].getaryMagicAttrib(i);
		//g_MagicDesc.GetDesc_New(pszInfo,&(nCurAttrib));
#ifdef WIN32
		char* pszInfo = (char *)g_MagicDesc.GetDesc(&nCurAttrib);
#else
		//char* pszInfo = (char *)g_MagicDesc.GetDesc_(&nCurAttrib);
		char pszInfo[512];
		ZeroMemory(pszInfo, sizeof(pszInfo));
		g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
		if (!pszInfo || !pszInfo[0])
			continue;
		if ((i & 1) == 0) //i=1 默认是激活 奇数判断
		{//1 3 5 奇数
			t_sprintf(magicMsg, "%s", pszInfo); //UTEXT(magicMsg, 0).c_str()			
			/*switch (_clientlanguage)
			{
			case LANGUAGE_KIND_CN:
				magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
				break;
			default:
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
				break;
			}*/
			magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

			if (magicLabel[i]->getContentSize().width>_nTempOffY)
				_nTempOffY = magicLabel[i]->getContentSize().width;

			magicLabel[i]->setDimensions(nDsize);
			magicLabel[i]->setAnchorPoint(ccp(0, 0));
			magicLabel[i]->setColor(nItemColor);
			magicLabel[i]->setPosition(ccp(0, offSet));
			magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
			ParentNode_Team->addChild(magicLabel[i], 1);
			offSet += magicLabel[i]->getContentSize().height + 1;
		}
		else
		{//2 4 6 偶数
			if ((i >> 1) < nActive) // 如果是被激活的 UTEXT(magicMsg, 0).c_str()
			{
				t_sprintf(magicMsg, "%s", pszInfo);
			
				/*switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}*/
				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);


				if (magicLabel[i]->getContentSize().width>_nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setColor(nItemColor);
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
			else
			{//没有被激活
				t_sprintf(magicMsg, "%s", pszInfo);
			
				/*
				switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					magicLabel[i] = Label::createWithTTF(UTEXT(magicMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}*/

				magicLabel[i] = Label::createWithTTF(magicMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if (magicLabel[i]->getContentSize().width>_nTempOffY)
					_nTempOffY = magicLabel[i]->getContentSize().width;

				magicLabel[i]->setDimensions(nDsize);

				magicLabel[i]->setAnchorPoint(ccp(0, 0));
				magicLabel[i]->setColor(Color3B::GRAY);
				magicLabel[i]->setPosition(ccp(0, offSet));
				magicLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
				ParentNode_Team->addChild(magicLabel[i], 1);
				offSet += magicLabel[i]->getContentSize().height + 1;
			}
		}
	}
	//6个需求属性
	char reqMsg[256];
	ZeroMemory(&reqMsg, sizeof(reqMsg));
	nTempOff = 0;

	int  nreqCount = Item[m_ItemData.uId].getReqCount();

	s = 0;
	//for (i = nreqCount; i--; s += i)
	for (i = 0; i <nreqCount; ++i)
	{
		int nreqnAttribType = Item[m_ItemData.uId].GetItemReqType(i);
		
		if (nreqnAttribType<=0)
			continue;

		KMagicAttrib nCurAttrib;
		ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
		nCurAttrib = Item[m_ItemData.uId].getaryRequireAttrib(i);
#ifdef WIN32
		char* pszInfo = (char *)g_MagicDesc.GetDesc(&nCurAttrib);
#else
		char pszInfo[512];
		ZeroMemory(pszInfo, sizeof(pszInfo));
		g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
		if (!pszInfo || !pszInfo[0])
			continue;
		t_sprintf(reqMsg, "%s", pszInfo);			
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			ReqLabel[i] = Label::createWithTTF(G2U(reqMsg).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			ReqLabel[i] = Label::createWithTTF(reqMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}
		*/
		ReqLabel[i] = Label::createWithTTF(reqMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (ReqLabel[i]->getContentSize().width>_nTempOffY)
			_nTempOffY = ReqLabel[i]->getContentSize().width;

		ReqLabel[i]->setDimensions(nDsize);
		ReqLabel[i]->setAnchorPoint(ccp(0, 0));
		ReqLabel[i]->setPosition(ccp(0, offSet));
		ReqLabel[i]->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(ReqLabel[i], 1);
		
		if (i>=0 && i<nreqCount)
		offSet += ReqLabel[i]->getContentSize().height + 1;

		if (!Player[CLIENT_PLAYER_INDEX].m_ItemList.EnoughAttrib(&nCurAttrib))
			ReqLabel[i]->setColor(Color3B::RED);
	}

	//7个基本属性
	char baseMsg[256];
	ZeroMemory(&baseMsg, sizeof(baseMsg));
	int  nbaseCount = Item[m_ItemData.uId].getBaseCount();
	s = 0;
	//for (i = nbaseCount; i--; s += i)
    for ( i = 0; i <nbaseCount; i++)  //基本属性
	{
		int nAttribType = Item[m_ItemData.uId].GetItemBaseType(i);
		if (!nAttribType)
			continue;
		if (nAttribType == magic_durability_v)
		{
			char szDurInfo[64] = { 0 };
			int  m_nCurrentDur = Item[m_ItemData.uId].GetDurability();
			if (m_nCurrentDur == -1)
				t_sprintf(szDurInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_FOREVER));
			else
			{
				if (Item[m_ItemData.uId].GetDurability() <= 3 && Item[m_ItemData.uId].GetDurability()>0)
				{
					if (nItemGenre == item_equip && nDetailType == equip_mask)
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_COUNT), Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());
					else
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_NEEDFIX),Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());
				}
				else
				{
					if (nItemGenre == item_equip && nDetailType == equip_mask)
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_COUNT), Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());
					else
						t_sprintf(szDurInfo, "%s%d/%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_LIFE), Item[m_ItemData.uId].GetDurability(), Item[m_ItemData.uId].GetMaxDurability());
				}

			}
			strcat(baseMsg,szDurInfo);

			if (i ==nbaseCount-1)
				break;

			strcat(baseMsg, "\n");
		}
		else
		{//其他属性
			KMagicAttrib nCurAttrib;
			ZeroMemory(&nCurAttrib, sizeof(KMagicAttrib));
			nCurAttrib = Item[m_ItemData.uId].getaryBaseAttrib(i);
			//g_MagicDesc.GetDesc_New(pszInfo,&(nCurAttrib));
#ifdef WIN32
			char* pszInfo = (char *)g_MagicDesc.GetDesc(&nCurAttrib);
#else
			//char* pszInfo = (char *)g_MagicDesc.GetDesc_(&nCurAttrib);
			char pszInfo[512];
			ZeroMemory(pszInfo, sizeof(pszInfo));
			g_MagicDesc.GetDesc_New(pszInfo, &nCurAttrib);
#endif 
			if (!pszInfo || !pszInfo[0])
				continue;
			strcat(baseMsg, pszInfo);

			if (i == nbaseCount-1)
				break;

			strcat(baseMsg, "\n");
		}
	}

	if (nbaseCount)
	{		
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pbaseLabel = Label::createWithTTF(UTEXT(baseMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pbaseLabel = Label::createWithTTF(baseMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/
		
		pbaseLabel = Label::createWithTTF(baseMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (pbaseLabel->getContentSize().width>_nTempOffY)
			_nTempOffY = pbaseLabel->getContentSize().width;

		//pbaseLabel->setDimensions(nDsize.width,nDsize.height);
		pbaseLabel->setDimensions(nDsize);

		pbaseLabel->setAnchorPoint(ccp(0, 0));
		pbaseLabel->setPosition(ccp(0, offSet));
		pbaseLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pbaseLabel, 1);
		offSet += pbaseLabel->getContentSize().height + 1;
	}
	//-------------------------------镶嵌用的 矿石 原石 ----------------------------
	if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)
	{
		char pszMsg_[128];
		ZeroMemory(&pszMsg_, sizeof(pszMsg_));
		//玄铁矿----钟乳石
		char szIntor[64];
		KTabFile MagicTab;
		MagicTab.Load(TABFILE_MAGICALEVEL_PATH);
//		char szTmp[8];
		int nskillidx, nRows;
		//sprintf(szTmp,"%d",m_aryBaseAttrib[0].nValue[0]); //只能是第一个？ 行数 为 自身的幸运值
		nRows = MagicTab.GetHeight();
		nskillidx = Item[m_ItemData.uId].GetItemBaseMagic(0);//m_aryBaseAttrib[0].nValue[0];
		if (nskillidx>0)
			for (int k = 0; k<nRows; ++k)
			{
				int nDestidx, nMagcType;
				MagicTab.GetInteger(k + 1, "MAGIC_ID", 0, &nDestidx);
				MagicTab.GetInteger(k + 1, "MAGIC_TTPE", 0, &nMagcType);
				if (nDestidx == nskillidx && nMagcType == 0)
				{
					MagicTab.GetString(k + 1, "DESC", "", szIntor, 64);
					strcat(pszMsg_, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_SHUXING));
					strcat(pszMsg_, szIntor);
					strcat(pszMsg_, "\n");
					MagicTab.GetString(k + 1, "FIT_EQUIP", "", szIntor, 64);
					strcat(pszMsg_, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_ITEM_POS_X));
					strcat(pszMsg_, szIntor);
					strcat(pszMsg_, "\n");
					break;
				}

			}
		MagicTab.Clear();
			
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pdescLabel_2 = Label::createWithTTF(UTEXT(pszMsg_, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pdescLabel_2 = Label::createWithTTF(pszMsg_, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/
		pdescLabel_2 = Label::createWithTTF(pszMsg_, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (pdescLabel_2->getContentSize().width>_nTempOffY)
			_nTempOffY = pdescLabel_2->getContentSize().width;

		pdescLabel_2->setDimensions(nDsize);

		pdescLabel_2->setAnchorPoint(ccp(0, 0));
		pdescLabel_2->setPosition(ccp(0, offSet));
		pdescLabel_2->setColor(Color3B::YELLOW);
		pdescLabel_2->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel_2, 1);
		offSet += pdescLabel_2->getContentSize().height + 1;
	}
	//说明　五行
	char szIntro[512], strSeries[64];
	ZeroMemory(&szIntro, sizeof(szIntro));
	ZeroMemory(&strSeries, sizeof(strSeries));
	nTempOff = 0;

	if (nItemGenre == item_equip || (nItemGenre == item_mine &&
		(nParticularType == 150 || nParticularType == 152 || nParticularType == 154 ||
		(nParticularType >= 200 && nParticularType <= 205)
			)))
	{//是装备就显示五行
		int  nSeries = Item[m_ItemData.uId].GetSeries();
		switch (nSeries)
		{
		case series_metal:
			//t_sprintf(strSeries, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SEX_METAL));
			t_sprintf(strSeries, "%s %s"
					  , CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_HEAD")
					  , CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_METAL"));

			break;
		case series_wood:
			t_sprintf(strSeries, "%s %s"
					  , CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_HEAD")
					, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_WOOD"));
			break;
		case series_water:
			t_sprintf(strSeries, "%s %s"
					  , CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_HEAD")
					, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_WATER"));
			break;
		case series_fire:
			t_sprintf(strSeries, "%s %s"
					  , CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_HEAD")
					, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_FIRE"));
			break;
		case series_earth:
			t_sprintf(strSeries, "%s %s"
					  , CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_HEAD")
					, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), "CLIENT_UI_SERIAL_EARTH"));
			break;
		}
		/*
		switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pdescLabel = Label::createWithTTF(UTEXT(strSeries, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pdescLabel = Label::createWithTTF(strSeries, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}
		*/
		pdescLabel = Label::createWithTTF(strSeries, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		if (pdescLabel->getContentSize().width>_nTempOffY)
			_nTempOffY = pdescLabel->getContentSize().width;
		pdescLabel->setDimensions(nDsize);
		pdescLabel->setAnchorPoint(ccp(0, 0));
		pdescLabel->setPosition(ccp(0, offSet));
		switch (nSeries)	//fix by tuanln to mau label he trang bi
		{
			case series_metal:
				pdescLabel->setColor(Color3B(246, 255, 117));
				break;
			case series_wood:
				pdescLabel->setColor(Color3B(0, 255, 120));
				break;
			case series_water:
				pdescLabel->setColor(Color3B(78, 124, 255));
				break;
			case series_fire:
				pdescLabel->setColor(Color3B(255, 90, 0));
				break;
			case series_earth:
				pdescLabel->setColor(Color3B(254, 207, 179));
				break;
			default:
				break;
		}
		pdescLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel, 1);
		offSet += pdescLabel->getContentSize().height + 1;
	}

	//char szIntro[512];pdescLabel
	t_sprintf(szIntro, "%s", Item[m_ItemData.uId].GetItmeInfo());
	if (szIntro[0])
	{

#ifdef WIN32
		t_sprintf(szIntro, "%s", translate(szIntro).c_str());
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pdescLabel_1 = Label::createWithTTF(UTEXT(szIntro, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pdescLabel_1 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/
		pdescLabel_1 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#else
		t_sprintf(szIntro, "%s", translate(szIntro).c_str());
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		pdescLabel_1 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#endif

		if (pdescLabel_1->getContentSize().width>_nTempOffY)
			_nTempOffY = pdescLabel_1->getContentSize().width;

		pdescLabel_1->setDimensions(nDsize);

		pdescLabel_1->setAnchorPoint(ccp(0, 0));
		pdescLabel_1->setPosition(ccp(0, offSet));
		pdescLabel_1->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pdescLabel_1, 1);
		offSet += pdescLabel_1->getContentSize().height + 1;
	}

	//物品其他--------------------------------------------
	char otherzMsg[256];
	ZeroMemory(&otherzMsg, sizeof(otherzMsg));
	int nIsBang = Item[m_ItemData.uId].GetIsBang();
	if (nIsBang <= 0)
		strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_NOBANG));
	else
		strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_BANG));

	int  nUseMap = Item[m_ItemData.uId].GetUseMapIdx();
	if (nUseMap>0)
	{
		strcat(otherzMsg, "\n");
		char nMapKey[32] = { 0 }, nMapName[64] = { 0 };
		ZeroMemory(&nMapName, sizeof(nMapName));
		t_sprintf(nMapKey, "%d_name", nUseMap);
		g_NpcMapDropRate.GetString("List", nMapKey, "null data", nMapName, sizeof(nMapName));

		if (nItemGenre == item_equip)//锁魂
			strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_LOCK_0));
		else
			strcat(otherzMsg, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_LOCK_1));

		int  nUseKind = Item[m_ItemData.uId].GetUseKind();
		if (nUseKind == 0)  //锁魂地图
			strcat(otherzMsg, nMapName);
		else
		{
			t_sprintf(nMapName, "%s<%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_1), nUseMap, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_2));
			strcat(otherzMsg, nMapName);
		}
	}

	if (m_ShowKind == ITEM_DESC_TPEY_SHOWMONEY && Item[m_ItemData.uId].GetTradePrice()>0)
	{//摆摊
		strcat(otherzMsg, "\n");
		char szPrice[32] = { 0 }, nInfo[4] = { 0 };
		int  ncSellModel = Item[m_ItemData.uId].GetcModel();
		if (ncSellModel == moneyunit_money || ncSellModel == moneyunit_moneya)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_3));
		else if (ncSellModel == moneyunit_xu)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_4));
		else if (ncSellModel == moneyunit_expoint)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_11));
		else if (ncSellModel == moneyunit_jifen)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_12));
		else
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_5));
		int  nPrice = Item[m_ItemData.uId].GetTradePrice();
		if (nPrice / BUY_SELL_SCALE < 10000)//万
			t_sprintf(szPrice, "%s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_7), nPrice / BUY_SELL_SCALE_DE, nInfo);
		else
		{
			int vPrice = (nPrice / BUY_SELL_SCALE_DE) / 10000;//TakeTrader(TakeTrader(m_CommonAttrib.nPrice,nPriceScale), 10000);
			int lPrice = (nPrice / BUY_SELL_SCALE_DE) % 10000;//TakeRemainder(TakeTrader(m_CommonAttrib.nPrice, nPriceScale),10000);
			if (lPrice == 0)
				t_sprintf(szPrice, "%s %d %s %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_7), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), nInfo);
			else
				t_sprintf(szPrice, "%s %d %s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_7),vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), lPrice, nInfo);
		}
		strcat(otherzMsg, szPrice);

	}
	else if (nGenKind == UOC_NPC_SHOP)
	{//商店
		strcat(otherzMsg, "\n");
		char szPrice[32] = { 0 }, nInfo[4] = { 0 };
		int  ncSellModel = Item[m_ItemData.uId].GetcModel();
		if (ncSellModel == moneyunit_money || ncSellModel == moneyunit_moneya)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_3));
		else if (ncSellModel == moneyunit_xu)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_4));
		else if (ncSellModel == moneyunit_expoint)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_11));
		else if (ncSellModel == moneyunit_jifen)
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_12));
		else
			t_sprintf(nInfo, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_5));
		int  nPrice = Item[m_ItemData.uId].GetPrice();
		if (nPrice / BUY_SELL_SCALE < 10000)//万
			t_sprintf(szPrice, "%s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), nPrice / BUY_SELL_SCALE_DE, nInfo);
		else
		{
			int vPrice = (nPrice / BUY_SELL_SCALE_DE) / 10000;//TakeTrader(TakeTrader(m_CommonAttrib.nPrice,nPriceScale), 10000);
			int lPrice = (nPrice / BUY_SELL_SCALE_DE) % 10000;//TakeRemainder(TakeTrader(m_CommonAttrib.nPrice, nPriceScale),10000);
			if (lPrice == 0)
				t_sprintf(szPrice, "%s %d %s %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), nInfo);
			else
				t_sprintf(szPrice, "%s %d %s %d %s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_8), vPrice, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_6), lPrice, nInfo);
		}
		strcat(otherzMsg, szPrice);
		//strcat(otherzMsg,"\n");
	}
	/*
	switch (_clientlanguage)
	{
	case LANGUAGE_KIND_CN:
		potherLabel = Label::createWithTTF(UTEXT(otherzMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	default:
		potherLabel = Label::createWithTTF(otherzMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	}*/
	potherLabel = Label::createWithTTF(otherzMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	if (potherLabel->getContentSize().width>_nTempOffY)
		_nTempOffY = potherLabel->getContentSize().width;

	potherLabel->setDimensions(nDsize);


	potherLabel->setAnchorPoint(ccp(0, 0));
	potherLabel->setPosition(ccp(0, offSet));
	potherLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
	ParentNode_Team->addChild(potherLabel, 1);
	offSet += potherLabel->getContentSize().height + 1;

	if (m_ShowKind == ITEM_DESC_TPEY_HAVE_EQ)
	{//提示是已经装备

		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pHaveLabel = Label::createWithTTF(G2U("已经装备").c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial
			break;
		default:
			pHaveLabel = Label::create(CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_HAVE_EQ), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial
			break;
		}*/

		char szLabel[128] = { 0 };
		t_sprintf(szLabel, "%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_HAVE_EQ));
		pHaveLabel = Label::create(szLabel, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);//Arial

		
		if (pHaveLabel->getContentSize().width>_nTempOffY)
			_nTempOffY = pHaveLabel->getContentSize().width;

		pHaveLabel->setDimensions(nDsize);

		pHaveLabel->setColor(Color3B::YELLOW);
		pHaveLabel->setAnchorPoint(ccp(0, 0));
		pHaveLabel->setPosition(ccp(0, offSet));
		pHaveLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
		ParentNode_Team->addChild(pHaveLabel, 1);
		offSet += pHaveLabel->getContentSize().height + 1;
	}

	//物品名称　等级
	if (nEnChance)
	{//有加成的
		if (nItemGenre == 0)
		{
			char sItemName[80] = { 0 };
			t_sprintf(sItemName, "%s+%d", nItemName, nEnChance);//强化
			char    TextLevel[128] = { 0 };
			int     LevelItem = nItemLevel;
			if (LevelItem > 10)
			{
				if (LevelItem < 100)
				{
					if (LevelItem % 10 == 0)
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem / (LevelItem / 10));
					else
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem % 10);
				}
				else if (LevelItem < 1000)
				{
					if (LevelItem % 100 == 0)
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem / (LevelItem / 100));
					else
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem % 100);
				}
			}
			else
				t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem);
			strcat(pszMsg, TextLevel);
		}
		else
		{//非装备
			strcat(pszMsg, nItemName);
		}
	}
	else
	{//无加成的
		if (nItemGenre == 0)
		{//是装备
			char sItemName[80] = { 0 };
			t_sprintf(sItemName, "%s", nItemName);
			char    TextLevel[128] = { 0 };
			int     LevelItem = nItemLevel;

			if (LevelItem > 10)
			{
				if (LevelItem < 100)
				{
					if (LevelItem % 10 == 0)
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem / (LevelItem / 10));
					else
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem % 10);
				}
				else if (LevelItem < 1000)
				{
					if (LevelItem % 100 == 0)
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem / (LevelItem / 100));
					else
						t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem % 100);
				}
			}
			else
				t_sprintf(TextLevel, "%s[Lv%d]", sItemName, LevelItem);

			strcat(pszMsg, TextLevel);
		}
		else
		{//非装备
			strcat(pszMsg, nItemName);  //物品名字
			if (nItemGenre == item_mine && nParticularType >= 200 && nParticularType <= 205)
			{
				char nMsg[32] = { 0 };
				t_sprintf(nMsg, "[%d]Lv", nItemLevel);
				strcat(pszMsg, nMsg);
			}
			else if (strstr(nItemName, "玄晶"))
			{
				char nMsg[32] = { 0 };
				t_sprintf(nMsg, "[%d]Lv", nItemLevel);
				strcat(pszMsg, nMsg);
			}
			/*else if (nItemLevel>10)
			{
			char nMsg[32]={0};
			t_sprintf(nMsg,"[%d]级",nItemLevel);
			strcat(pszMsg, nMsg);
			}*/
		}
	}
			
	/*switch (_clientlanguage)
	{
	case LANGUAGE_KIND_CN:
		ptitleLabel = Label::createWithTTF(UTEXT(pszMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	default:
		ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	}
	*/

	ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	if (ptitleLabel->getContentSize().width>_nTempOffY)
		_nTempOffY = ptitleLabel->getContentSize().width;

	ptitleLabel->setDimensions(nDsize);

	ptitleLabel->setColor(nItemColor);
	ptitleLabel->setAnchorPoint(ccp(0, 0));
	ptitleLabel->setPosition(ccp(0, offSet));
	ptitleLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_ITEM_W);
	ParentNode_Team->addChild(ptitleLabel, 1);

	m_size.height = offSet + ptitleLabel->getContentSize().height + 1;


	if (_nTempOffY >= nDsize.width)
		m_size.width = nDsize.width + 10;
	else
		m_size.width = _nTempOffY + 10;

	nDsize.width = m_size.width;

	if (m_ShowKind == ITEM_DESC_TPEY_LINK) //装备连接窗口
	{//这里加入物品的图标 扩大宽度和设置 各国说明位置
		char nItemSprPath[256];
		ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
		if (Item[m_ItemData.uId].GetImagePath())
			t_sprintf(nItemSprPath, "%s", Item[m_ItemData.uId].GetImagePath());
		else
			t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

		g_StrLower(nItemSprPath);
		int m_nWidth, m_nHeight, nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo, sizeof(nSprInfo));
		CCSize IcoSize = CCSizeMake(56, 56);
		bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur)
		{//56*56
			IcoSor = CCSprite::createWithTexture(bgCur);
			IcoSor->setAnchorPoint(ccp(0, 0));
			IcoSor->setPosition(ccp(2, m_size.height - bgCur->getContentSize().height - 5));
			ParentNode_Team->addChild(IcoSor, 1);

			CCDrawNode* drawNode = NULL;
			CCPoint point[4];
			ccColor4F  m_sColor; //填充颜色
			ccColor4F  m_sColor_; //边框颜色
			m_sColor = ccc4f(0.0, 0.0, 0.0, 0.0); //填充颜色
			m_sColor_ = ccc4f(1.0 * 140 / 255, 1.0, 1.0, 0.5); //边框颜色  140,255,255
															   //m_sColor_ = ccc4f(0.0, 1.0, 0.0, 0.5);
			CCSize _sprSize = IcoSor->getContentSize();
			CCPoint _sprPos = IcoSor->getPosition();

			point[0] = ccp(_sprPos.x, _sprPos.y/*/2 - _sprSize.height / 2 - origin.y / 2*/); //起点
			point[1] = ccp(_sprPos.x + _sprSize.width, _sprPos.y/* / 2 - _sprSize.height / 2 - origin.y / 2*/); //接着
			point[2] = ccp(_sprPos.x + _sprSize.width, _sprPos.y + _sprSize.height/* / 2 - origin.y / 2*/); //接着
			point[3] = ccp(_sprPos.x, _sprPos.y + _sprSize.height/* / 2 - origin.y / 2*/); //最后一个点

			drawNode = CCDrawNode::create();
			if (drawNode)
			{
				ParentNode_Team->addChild(drawNode, 2);
				drawNode->drawPolygon(point, 4, m_sColor, 0.5, m_sColor_);
			}
		}

		float offsetX = bgCur->getContentSize().width + 10;
		m_size.width += offsetX;

		if (ptitleLabel)
			ptitleLabel->setPositionX(offsetX);
		if (pbaseLabel)
			pbaseLabel->setPositionX(offsetX);
		if (pdescLabel)
			pdescLabel->setPositionX(offsetX);

		if (pdescLabel_2)
			pdescLabel_2->setPositionX(offsetX);

		if (pdescLabel_1)
			pdescLabel_1->setPositionX(offsetX);

		if (pHaveLabel)
			pHaveLabel->setPositionX(offsetX);
		if (potherLabel)
			potherLabel->setPositionX(offsetX);

		if (potherLabel)
			potherLabel->setPositionX(offsetX);

		for (i = 0; i<6; i++)
		{
			if (magicLabel[i])
				magicLabel[i]->setPositionX(offsetX);

			if (ReqLabel[i])
				ReqLabel[i]->setPositionX(offsetX);
		}

		if (nItemKind == 1)
		{
			for (i = 0; i<10; i++)
			{
				if (goldSetLabel[i])
					goldSetLabel[i]->setPositionX(offsetX);
			}
		}

	}

	if (nItemGenre == item_equip && nDetailType == equip_mask)
	{//面具
		int nNpcTemplateId = Item[m_ItemData.uId].GetBaseMagic(); //ｎｐｃ行号
		int nNpcTempRow = nNpcTemplateId + 2;
		char ncParam1Key[32];
		g_NpcSetting.GetString(nNpcTempRow, "NpcResType", "", ncParam1Key, sizeof(ncParam1Key));

		KTabFile _npcTpye;
		if (ncParam1Key[0] && _npcTpye.Load("\\settings\\npcres\\人物类型.txt", TYPE_CONVER_ALL))
		{
			char sprName[64], picTempPath[128];
			_npcTpye.GetString(ncParam1Key, 3, "", picTempPath, sizeof(picTempPath));
			KTabFile _npcRes;
			if (picTempPath[0] && _npcRes.Load("\\settings\\npcres\\普通npc资源.txt", TYPE_CONVER_ALL))
			{//"NormalStand2"
				_npcRes.GetString(ncParam1Key,4,"", sprName, sizeof(sprName));
				_npcRes.Clear();
				t_sprintf(picPath, "\\%s\\%s", picTempPath, sprName);
			}

			if (strstr(picPath, ".spr"))
			{
				g_StrLower(picPath);
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				FramText2D = _getinidata.findinidata_one(picPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				if (FramText2D)
				{
					_nInterval = nSprInfo.nInterval;
					IR_UpdateTime();
					_nFlipTime = IR_GetCurrentTime();

					picSprite = CCSprite::createWithTexture(FramText2D);
					picSprite->setAnchorPoint(ccp(0, 0));
					picSprite->setPosition(ccp(5, 0));
					ParentNode_Team->addChild(picSprite, 2);

					float offsetX = FramText2D->getContentSize().width + 10;
					m_size.width += offsetX;

					if (ptitleLabel)
						ptitleLabel->setPositionX(offsetX);
					if (pbaseLabel)
						pbaseLabel->setPositionX(offsetX);
					if (pdescLabel)
						pdescLabel->setPositionX(offsetX);

					if (pdescLabel_1)
						pdescLabel_1->setPositionX(offsetX);

					if (pdescLabel_2)
						pdescLabel_2->setPositionX(offsetX);

					if (pHaveLabel)
						pHaveLabel->setPositionX(offsetX);
					if (potherLabel)
						potherLabel->setPositionX(offsetX);

					if (potherLabel)
						potherLabel->setPositionX(offsetX);

					for (i = 0; i<6; i++)
					{
						if (magicLabel[i])
							magicLabel[i]->setPositionX(offsetX);

						if (ReqLabel[i])
							ReqLabel[i]->setPositionX(offsetX);
					}

				}
			}
		}
		_npcTpye.Clear();

	}


	if (ptitleLabel)
		ptitleLabel->setDimensions(nDsize);
	if (pbaseLabel)
		//pbaseLabel->setDimensions(nDsize.width, nDsize.height);
		pbaseLabel->setDimensions(nDsize);
	if (pdescLabel)
		pdescLabel->setDimensions(nDsize);

	if (pdescLabel_2)
		pdescLabel_2->setDimensions(nDsize);

	if (pdescLabel_1)
		pdescLabel_1->setDimensions(nDsize);

	if (pHaveLabel)
		pHaveLabel->setDimensions(nDsize);
	if (potherLabel)
		potherLabel->setDimensions(nDsize);

	if (potherLabel)
		potherLabel->setDimensions(nDsize);

	for (i = 0; i<6; i++)
	{
		if (magicLabel[i])
			magicLabel[i]->setDimensions(nDsize);

		if (ReqLabel[i])
			ReqLabel[i]->setDimensions(nDsize);
	}

	if (nItemKind == 1)
	{
		for (i = 0; i<10; i++)
		{
			if (goldSetLabel[i])
				goldSetLabel[i]->setDimensions(nDsize);
		}
	}

	ParentNode_Team->setContentSize(m_size);
	//移动整层的位置
	if (m_ItemData.nRect.origin.y + m_size.height>visibleSize.height) //顶部
	{//如果超过了可见范围
		m_ItemData.nRect.origin.y = visibleSize.height - m_size.height - 10;
	}

	float x = m_ItemData.nRect.origin.x - m_size.width;
	bak_x = x;

	if (x<origin.x)
	{
		x = m_ItemData.nRect.origin.x/*+m_size.width*/ + m_ItemData.DataW * 28;
		if (m_ShowKind == ITEM_DESC_TPEY_HAVE_EQ)
			x = m_ItemData.nRect.origin.x + m_size.width +10 + m_ItemData.DataW * 28;
	}

	/*if  (x>visibleSize.width)
	{

	}*/

	if (m_ShowKind == ITEM_DESC_TPEY_LINK) //装备连接窗口
		ParentNode_Team->setPosition(ccp(visibleSize.width / 2, (visibleSize.height - m_size.height) / 2));
	else
		ParentNode_Team->setPosition(ccp(x, m_ItemData.nRect.origin.y));
}



Size  KuiItemdesc::getLayerSize()
{
	if (ParentNode_Team)
		return ParentNode_Team->getContentSize();
	return Size(0, 0);
}


CCPoint KuiItemdesc::getLayerPos()
{
	if (ParentNode_Team)
		return ParentNode_Team->getPosition();
	return CCPoint(0, 0);
}

void       KuiItemdesc::setLayerPosY(float y)
{
	if (ParentNode_Team)
		return ParentNode_Team->setPositionY(y);
}
void       KuiItemdesc::setLayerPosX(float x)
{
	if (ParentNode_Team)
		return ParentNode_Team->setPositionX(x);
}

void       KuiItemdesc::setLayerPos(Point _pos)
{
	if (ParentNode_Team)
		return ParentNode_Team->setPosition(_pos);
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiItemdesc::setcoloseButton(CCObject * callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiItemdesc::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = dynamic_cast<CCNode *>(pSender);
	node->setTag(3000);//设置tag，在调用层可以获取到

	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}

	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void KuiItemdesc::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}

//
////重写触摸注册函数，重新给定触摸级别
//void KuiItemdesc::registerWithTouchDispatcher()
//{
//	//这里的触摸优先级设置为－128，与CCMenu同级，保证了屏蔽下方的触摸
//	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,-128, true);
//}

CCRect KuiItemdesc::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition(); //这个因该是图内偏移
									  //visibleSize
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //起点最左边
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //最上边    //- rc.origin.y

	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiItemdesc::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{

	if (m_ShowKind == ITEM_DESC_TPEY_LINK && g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_VIEW_PLAYERSELLITEM_END, 0, 1);

	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(NULL);

	if (this)
		this->removeFromParentAndCleanup(true);

	return true;
}

void KuiItemdesc::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	this->removeFromParent();
	//this->removeFromParent();
}


void KuiItemdesc::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
		if (ptitleLabel)
		{

		}
	}
}

void KuiItemdesc::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if (!isOpen || !g_pCoreShell) return;

	if (picSprite && nFrams>0)
	{
		int nbackFarms = _curFarms;
		IR_NextFrame(_curFarms, nFrams, _nInterval, _nFlipTime);
		if (_curFarms != nbackFarms)
		{//已经换帧了
			g_StrLower(picPath);
			ZeroMemory(&nSprInfo, sizeof(nSprInfo));
			FramText2D = _getinidata.findinidata_one(picPath, _curFarms, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
			if (FramText2D && picSprite)
			{//设置精灵纹理
				CCRect CCRectSize = CCRectMake(0, 0, 0, 0);
				CCRectSize.size = FramText2D->getContentSize();
				picSprite->setTexture(FramText2D);
				picSprite->setTextureRect(CCRectSize, false, CCRectSize.size);
				//sFarmsSprite->setPosition(ccp(mScreeX,bgSize.height-mScreeY-CCRectSize.size.height));
			}
			if (_curFarms >= 7)
				_curFarms = 0;
		}

	}

	switch (m_ShowKind)
	{
	case ITEM_DESC_TPEY_LINK:
	{//0,255,255  m_origin
	 /*if (IcoSor)
	 {
	 CCSize _sprSize =IcoSor->getContentSize();
	 CCPoint _sprPos =IcoSor->getPosition();

	 glLineWidth(2);
	 ccDrawColor4B(140,255,255,130);
	 ccDrawLine(ccp(m_origin.x+_sprPos.x,m_origin.y+_sprPos.y/2-_sprSize.height/2-origin.y/2),ccp(m_origin.x+_sprPos.x+_sprSize.width,m_origin.y+_sprPos.y/2-_sprSize.height/2-origin.y/2));
	 ccDrawLine(ccp(m_origin.x+_sprPos.x+_sprSize.width,m_origin.y+_sprPos.y/2-_sprSize.height/2-origin.y/2),ccp(m_origin.x+_sprPos.x+_sprSize.width,m_origin.y+_sprPos.y/2+_sprSize.height/2-origin.y/2));

	 ccDrawLine(ccp(m_origin.x+_sprPos.x+_sprSize.width,m_origin.y+_sprPos.y/2+_sprSize.height/2-origin.y/2),ccp(m_origin.x+_sprPos.x,m_origin.y+_sprPos.y/2+_sprSize.height/2-origin.y/2));
	 ccDrawLine(ccp(m_origin.x+_sprPos.x,m_origin.y+_sprPos.y/2+_sprSize.height/2-origin.y/2),ccp(m_origin.x+_sprPos.x,m_origin.y+_sprPos.y/2-_sprSize.height/2-origin.y/2));
	 }*/
	}
	break;
	default:
		break;
	}
}
