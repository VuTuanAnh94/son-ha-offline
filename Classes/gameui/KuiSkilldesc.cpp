#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiSkilldesc.h"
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
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

#define COLOR_LINE_W 1

KuiSkilldesc::KuiSkilldesc()
{
	_BtnKind = -1;
	isOpen = false;
	memset(&skillData,0,sizeof(KUiItemdObject));
	ptitleLabel       = NULL;
	potherLabel       = NULL;
	pScriptLabel      = NULL;
	pScriptLabel_n    = NULL;
	pbaseLabel        = NULL;
	pdescLabel_2      = NULL;
	pdescLabel_1      = NULL;
	pNextLabel       = NULL;
	pskilllitLabel    = NULL;
	colorLayer        = NULL;
	m_StartPos.x=0;
    _nKind = 0;
	m_StartPos.y=0;
}

KuiSkilldesc::~KuiSkilldesc()
{
	isOpen = false;
	ptitleLabel = NULL;
	colorLayer  = NULL;
}

KuiSkilldesc * KuiSkilldesc::create(int nskillId,int nLevel,KUiItemdObject nKillData,CCObject * callbackListener,SEL_CallFuncN callfun,int nKind,int nBtnKind)
{
	KuiSkilldesc * popLayer = KuiSkilldesc::create();
	popLayer->skillData       = nKillData;
	popLayer->skillData.DataX = nLevel;
	popLayer->_nKind          = nKind;

	popLayer->_BtnKind = nBtnKind;
	popLayer->addDialogData();

	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}



//?????
bool KuiSkilldesc::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	ccColor4B color = ccc4(0,30,19,180);
	colorLayer = CCLayerColor::create(color);
	colorLayer->setAnchorPoint(ccp(0,0));
	CCSize nColorSize;

	//if  (nDisPlayMoDel!=UI_SDISPLAY_MODEL_800)
	//	nColorSize.width = 250;
	//else
		nColorSize.width = 360;

	nColorSize.height= 200;
	colorLayer->setContentSize(nColorSize);
	this->addChild(colorLayer);
	
	ParentNode_Team= colorLayer;
	
	colorLayer->setPosition(ccp(winSize.width/2,winSize.height/2)); 

	CCSize contentSize = colorLayer->getContentSize();
	m_size   = contentSize;
	m_origin = colorLayer->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();                  
	this->setTouchMode(kCCTouchesOneByOne); 
	return true;
}

void KuiSkilldesc::addDialogData()
{
	if  (!g_pCoreShell) return;

	if (skillData.uId<=0 || skillData.uId>=MAX_SKILL) return;
	
	KSkill * pTempSkill = NULL;
	KSkill * pCurSkill = NULL;
	KSkill * pNextSkill = NULL;
	ccColor3B __Color3B_BLUE = {100,100,255};
	int  ulCurLevel = skillData.DataX;
	if(ulCurLevel == 0)
	{
		pNextSkill = (KSkill *)g_SkillManager.GetSkill(skillData.uId, 1);
		pTempSkill = pNextSkill;
	}
	else
	{
		pCurSkill = (KSkill *) g_SkillManager.GetSkill(skillData.uId, ulCurLevel);
		pNextSkill = (KSkill *) g_SkillManager.GetSkill(skillData.uId, ulCurLevel + 1);
		pTempSkill = pCurSkill;
	} 
	
	
	if (pTempSkill == NULL)
	{
		return;
	}

	char pszMsg[128];
	ZeroMemory(&pszMsg,sizeof(pszMsg));
	m_StartPos.x =24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =72;//+ITEM_CELL_SIZE/2;
	CCSize nDsize;
	float offSet  = 0;
	nDsize.width  = m_size.width;
	nDsize.height = 0;
	int nTempOff =0;
	
    char nNextLevelData[640];
    ZeroMemory(nNextLevelData,sizeof(nNextLevelData));
    char *strnextlevel = nNextLevelData;
	bool bGetNextLevelDesc = true;
	float _nTempOffY=0;
	float _nTempOffX=0;
	if (skillData.uGenre != CGOG_SKILL_SHORTCUT && bGetNextLevelDesc)
	{
		if (pNextSkill)
		{
			const char * strTiele = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NEXTLEVEL);
			strcat(strnextlevel, strTiele);
			strcat(strnextlevel,"\n");

			if (pNextSkill->m_szDesc[0])
			{
				char szDesc[512];
				t_sprintf(szDesc, "%s", translate(pNextSkill->m_szDesc).c_str());
				int newLen = TEncodeText_(szDesc,strlen(szDesc));

				//pScriptLabel_n = LabelTTF::create(UTEXT(pNextSkill->m_szDesc,1).c_str(),_language_FontPath, __FontSize,CCSizeMake(0,0),kCCTextAlignmentCenter);//Arial
				/*switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					pScriptLabel_n = Label::createWithTTF(UTEXT(pNextSkill->m_szDesc, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					pScriptLabel_n = Label::createWithTTF(pNextSkill->m_szDesc, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}*/
				pScriptLabel_n = Label::createWithTTF(szDesc, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);

				if  (pScriptLabel_n->getContentSize().width>_nTempOffY)
					_nTempOffY = pScriptLabel_n->getContentSize().width;
				
				pScriptLabel_n->setDimensions(nDsize);
				pScriptLabel_n->setColor(Color3B::RED);
				pScriptLabel_n->setAnchorPoint(ccp(0,0));
				pScriptLabel_n->setPosition(ccp(0,offSet));
				pScriptLabel_n->enableOutline(ccColor4B::BLACK,COLOR_LINE_W);
				ParentNode_Team->addChild(pScriptLabel_n,1);
				offSet +=pScriptLabel_n->getContentSize().height+1;
			}

			pNextSkill->GetDescAboutLevel(strnextlevel);	
			
			if  (strnextlevel[0])
			{
				pNextLabel = Label::createWithTTF(strnextlevel,_language_FontPath, __FontSize-2,CCSizeMake(0,0),kCCTextAlignmentCenter);//Arial
//#ifdef WIN32
				/*switch (_clientlanguage)
				{
				case LANGUAGE_KIND_CN:
					pNextLabel = Label::createWithTTF(UTEXT(strnextlevel, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				default:
					pNextLabel = Label::createWithTTF(strnextlevel, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
					break;
				}*/
//#else
//				pNextLabel = Label::createWithTTF(strnextlevel, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
//#endif
				if  (pNextLabel->getContentSize().width>_nTempOffY)
					_nTempOffY = pNextLabel->getContentSize().width;

				pNextLabel->setDimensions(nDsize);

				pNextLabel->setAnchorPoint(ccp(0,0));
				pNextLabel->setPosition(ccp(0,offSet));
				pNextLabel->setColor(Color3B::RED);
				pNextLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
				ParentNode_Team->addChild(pNextLabel,1);
				offSet +=pNextLabel->getContentSize().height+1;

			}
		}
	}

     char strLimited[128];
     ZeroMemory(strLimited,sizeof(strLimited));

	 const char * tempStr= CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_LIMIT);

	 strcat(strLimited, tempStr);
	 char nSkillDesc[64]={0};
	 char nKey[8]={0};
	 int m_nEquiptLimited = pTempSkill->GetEquiptLimited();
	 if (m_nEquiptLimited==-2)
		 t_sprintf(nKey,"%s","F1");  //??????
	 else if (m_nEquiptLimited==-1)
		 t_sprintf(nKey,"%s","F2");  //????
	 else
		 t_sprintf(nKey,"%d",m_nEquiptLimited);

	 g_GameSetTing.GetString("WeaponLimit",nKey,"null data",nSkillDesc,sizeof(nSkillDesc));
	 strcat(strLimited, translate(nSkillDesc).c_str());
	
	 int  m_nHorseLimited = pTempSkill->GetHorseLimited();
	 if (m_nHorseLimited) 
	 {
		 strcat(strLimited, "\n");

		 switch(m_nHorseLimited)
		 {
		 case 1://CLIENT_UI_SK_NOHORSE
			 tempStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NOHORSE);
		break;
		 case 2:
			 tempStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_HORSE);
		break;
		 default:
			 break ;
		 }

		 strcat(strLimited, tempStr);
	 }
	
	 /*switch (_clientlanguage)
	 {
	 case LANGUAGE_KIND_CN:
		 pskilllitLabel = Label::createWithTTF(UTEXT(strLimited, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		 break;
	 default:
		 pskilllitLabel = Label::createWithTTF(strLimited, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		 break;
	 }*/
	 pskilllitLabel = Label::createWithTTF(strLimited, _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	 if  (pskilllitLabel->getContentSize().width>_nTempOffY)
		 _nTempOffY = pskilllitLabel->getContentSize().width;

	 pskilllitLabel->setDimensions(nDsize);
	 pskilllitLabel->setAnchorPoint(ccp(0,0));
	 pskilllitLabel->setPosition(ccp(0,offSet));
	 pskilllitLabel->setColor(__Color3B_BLUE);
	 pskilllitLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	 ParentNode_Team->addChild(pskilllitLabel,1);
	 offSet +=pskilllitLabel->getContentSize().height+1;

	
    char ncurLevelData[640];
	ZeroMemory(ncurLevelData,sizeof(ncurLevelData));
	char *strlevel = ncurLevelData;
    if (pCurSkill)
    {
	   if (pCurSkill->m_szDesc[0])
	   {
		   char szDesc[256];
		   t_sprintf(szDesc, "%s", translate(pCurSkill->m_szDesc).c_str());
		   int newLen = TEncodeText_(szDesc,strlen(szDesc));

		   /*switch (_clientlanguage)
		   {
		   case LANGUAGE_KIND_CN:
			   pScriptLabel = Label::createWithTTF(UTEXT(pCurSkill->m_szDesc, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			   break;
		   default:
			   pScriptLabel = Label::createWithTTF(pCurSkill->m_szDesc, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			   break;
		   }*/

			if  (pScriptLabel->getContentSize().width>_nTempOffY)
				_nTempOffY = pScriptLabel->getContentSize().width;

			pScriptLabel->setDimensions(nDsize);

		    pScriptLabel->setAnchorPoint(ccp(0,0));
		    pScriptLabel->setPosition(ccp(0,offSet));
			pScriptLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
		    ParentNode_Team->addChild(pScriptLabel,1);
		    offSet +=pScriptLabel->getContentSize().height+1;

	   }
//------????????????
	   pCurSkill->GetDescAboutLevel(strlevel);	
	   if  (strlevel[0])
	   {
		   /*switch (_clientlanguage)
		   {
		   case LANGUAGE_KIND_CN:
			   pbaseLabel = Label::createWithTTF(UTEXT(strlevel, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			   break;
		   default:
			   pbaseLabel = Label::createWithTTF(strlevel, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			   break;
		   }*/
		   pbaseLabel = Label::createWithTTF(strlevel, _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);

		   if  (pbaseLabel->getContentSize().width>_nTempOffY)
			   _nTempOffY = pbaseLabel->getContentSize().width;

		   pbaseLabel->setDimensions(nDsize);
		   pbaseLabel->setAnchorPoint(ccp(0,0));
		   pbaseLabel->setPosition(ccp(0,offSet));
		   pbaseLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
		   ParentNode_Team->addChild(pbaseLabel,1);
		   offSet +=pbaseLabel->getContentSize().height+1;

		   
	   }
    }	
	char szIntro[256],strSeries[128];
	ZeroMemory(&szIntro,sizeof(szIntro));
	ZeroMemory(&strSeries,sizeof(strSeries));
	nTempOff = 0;
	char szTemp[64];
	//if (skillData.uGenre != CGOG_SKILL_SHORTCUT)
	{
	  if (skillData.DataH)
		t_sprintf(szTemp, "%s%d(%d+%d)", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_LEVEL),ulCurLevel ,ulCurLevel-abs(skillData.DataH),abs(skillData.DataH));
	  else
		t_sprintf(szTemp, "%s%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_LEVEL),ulCurLevel);
	  strcat(strSeries, szTemp);
	  strcat(strSeries, "\n");
	}

	if (pTempSkill->getUseAttackRate())
	{
		strcat(strSeries, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NEED));
		strcat(strSeries, "\n");
	}

	if (!_nKind && pTempSkill->getIsExpSkill())
	{//熟练度
		int  nCurExpSKill=0;
		//if (Npc[nOwnerIndex].m_SkillList.FindSame(ulSkillId))
		nCurExpSKill=Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetCurSkillExp(skillData.uId);

		int nper =0;
		int m_nSKillExp = pTempSkill->GetSkillExp();
		if (m_nSKillExp)
			nper= nCurExpSKill/(m_nSKillExp/100);

		t_sprintf(szTemp, "%s%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_EXP), nper,"%");
		strcat(strSeries, szTemp);
		strcat(strSeries, "\n");
	} 
	int  nEnChance = skillData.DataW;
	if (nEnChance)
	{
		t_sprintf(szTemp, "%s%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_ENC), nEnChance,"%");
		strcat(strSeries, szTemp);
		strcat(strSeries, "\n");
	}

	t_sprintf(szTemp, "%s%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_HURT), pTempSkill->getSkillDoHurt(), "%");
	strcat(strSeries, szTemp);
	strcat(strSeries, "\n");


	/*switch (_clientlanguage)
	{
	case LANGUAGE_KIND_CN:
		pdescLabel_1 = Label::createWithTTF(UTEXT(strSeries, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	default:
		pdescLabel_1 = Label::createWithTTF(strSeries, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	}*/
	pdescLabel_1 = Label::createWithTTF(strSeries, _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	if  (pdescLabel_1->getContentSize().width>_nTempOffY)
		_nTempOffY = pdescLabel_1->getContentSize().width;
	pdescLabel_1->setDimensions(nDsize);

	pdescLabel_1->setAnchorPoint(ccp(0,0));
	pdescLabel_1->setPosition(ccp(0,offSet));
	pdescLabel_1->setColor(Color3B::GREEN);
	pdescLabel_1->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	ParentNode_Team->addChild(pdescLabel_1,1);
	offSet  +=pdescLabel_1->getContentSize().height+1;
	
	//?书????
	int  m_eSkillStyle = pTempSkill->GetSkillStyle();
	//t_sprintf(szIntro,Item[m_ItemData.uId].GetItmeInfo());
	if (m_eSkillStyle == SKILL_SS_Melee||m_eSkillStyle ==SKILL_SS_PassivityNpcState||m_eSkillStyle ==SKILL_SS_InitiativeNpcState|| m_eSkillStyle == SKILL_SS_Missles)
	{
		int nAttribId = pTempSkill->IsAttrib();  //武功流派
		if (nAttribId <=1)
		{ 
			//pTempSkill->GetSkillName();
			if (pTempSkill->IsMagic())
				strcat(szIntro, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NULL));
			else
				strcat(szIntro, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NULL));
		} 
		else
		{
			char nSkey[6]={0},sDecsInfo[125]={0};
			t_sprintf(nSkey,"%d",nAttribId);
			g_GameSetTing.GetString("SkillAttrib",nSkey,"-null data-",sDecsInfo,sizeof(sDecsInfo));
			strcat(szIntro,translate(sDecsInfo).c_str());
		} 
		strcat(szIntro,"\n");
	}

	if (szIntro[0])
	{
		
#ifdef WIN32
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		/*switch (_clientlanguage)
		{
		case LANGUAGE_KIND_CN:
			pdescLabel_2 = Label::createWithTTF(UTEXT(szIntro, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		default:
			pdescLabel_2 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
			break;
		}*/
		pdescLabel_2 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#else
		//t_sprintf(szIntro, "%s", UTEXT(szIntro, 1).c_str());
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		pdescLabel_2 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#endif

		if  (pdescLabel_2->getContentSize().width>_nTempOffY)
			_nTempOffY = pdescLabel_2->getContentSize().width;

		pdescLabel_2->setDimensions(nDsize);
		pdescLabel_2->setAnchorPoint(ccp(0,0));
		pdescLabel_2->setPosition(ccp(0,offSet));
		pdescLabel_2->setColor(Color3B::YELLOW);
		pdescLabel_2->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
		ParentNode_Team->addChild(pdescLabel_2,1);
		offSet +=pdescLabel_2->getContentSize().height+1;
	}

	////?????????--------------------------------------------
	char otherzMsg[256];
	ZeroMemory(&otherzMsg,sizeof(otherzMsg));
	strcat(otherzMsg, pTempSkill->m_szSkillDesc);	
	//potherLabel = LabelTTF::create(UTEXT(otherzMsg,1).c_str(),_language_FontPath, __FontSize,CCSizeMake(0,0),kCCTextAlignmentCenter);//Arial
	/*switch (_clientlanguage)
	{
	case LANGUAGE_KIND_CN:
		potherLabel = Label::createWithTTF(UTEXT(otherzMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	default:
		potherLabel = Label::createWithTTF(otherzMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	}*/

	potherLabel = Label::createWithTTF(translate( otherzMsg).c_str(), _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
	
	if  (potherLabel->getContentSize().width>_nTempOffY)
		_nTempOffY = potherLabel->getContentSize().width;
	
	potherLabel->setDimensions(nDsize);
	
	potherLabel->setAnchorPoint(ccp(0,0));
	potherLabel->setPosition(ccp(0,offSet));
	potherLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	ParentNode_Team->addChild(potherLabel,1);
	offSet +=potherLabel->getContentSize().height+1;

	
	ZeroMemory(&pszMsg,sizeof(pszMsg));
	t_sprintf(pszMsg, "%s",translate(pTempSkill->GetSkillName()).c_str());
	char nSexStr[32];
	ZeroMemory(nSexStr,sizeof(nSexStr));
	switch(pTempSkill->getSkillSeries())
	{
	case series_metal:
		//strcat(pszMsg, "(??)");
		t_sprintf(nSexStr,"%s%s%s", "(",CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_METAL),")");
		break;
	case series_wood:
		t_sprintf(nSexStr, "%s%s%s", "(", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_MOOD), ")");
		break;
	case series_water:
		t_sprintf(nSexStr, "%s%s%s", "(", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_WATER), ")");
		break;
	case series_fire:
		t_sprintf(nSexStr, "%s%s%s", "(", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_FIRE), ")");
		break;
	case series_earth:
		t_sprintf(nSexStr, "%s%s%s", "(", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_EARTH), ")");
		break;
	default:
		//t_sprintf(nSexStr, "(%s)", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_METAL));
		break;
	}

	if (nSexStr[0])
		strcat(pszMsg, nSexStr);
   // ptitleLabel = LabelTTF::create(UTEXT(pszMsg,1).c_str(),_language_FontPath,__FontSize,CCSizeMake(0,0),kCCTextAlignmentCenter);//Arial
	/*switch (_clientlanguage)
	{
		case LANGUAGE_KIND_CN:
			ptitleLabel = Label::createWithTTF(UTEXT(pszMsg, 1).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
		default:
			ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		break;
	}*/
	ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	if  (ptitleLabel->getContentSize().width>_nTempOffY)
		_nTempOffY = ptitleLabel->getContentSize().width;

	ptitleLabel->setDimensions(nDsize);
	
	ptitleLabel ->setColor(Color3B::YELLOW);
	ptitleLabel->setAnchorPoint(ccp(0,0));
	ptitleLabel->setPosition(ccp(0,offSet));
	ptitleLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	ParentNode_Team->addChild(ptitleLabel,1);

    m_size.height = offSet+ptitleLabel->getContentSize().height+1;


	if  (_nTempOffY>=nDsize.width)
	    m_size.width = nDsize.width;
	else
		m_size.width = _nTempOffY;

	nDsize.width = m_size.width;

	if  (ptitleLabel)
	    ptitleLabel->setDimensions(nDsize);
	if  (pbaseLabel)
	    pbaseLabel->setDimensions(nDsize);
	if  (pScriptLabel)
	     pScriptLabel->setDimensions(nDsize);
	if  (pScriptLabel_n)
	    pScriptLabel_n->setDimensions(nDsize);
	if  (potherLabel)
	    potherLabel->setDimensions(nDsize);
	if  (pNextLabel)
	    pNextLabel->setDimensions(nDsize);
	if  (pskilllitLabel)
	    pskilllitLabel->setDimensions(nDsize);
	if  (pdescLabel_1)
		pdescLabel_1->setDimensions(nDsize);
	if  (pdescLabel_2)
	     pdescLabel_2->setDimensions(nDsize);
	
	ParentNode_Team->setContentSize(m_size);

	if (skillData.uGenre == CGOG_SKILL_SHORTCUT)
	{//快捷技能
		if (skillData.nGenkind+skillData.nRect.origin.y + m_size.height + origin.y > visibleSize.height)
			skillData.nRect.origin.y = origin.y + visibleSize.height - m_size.height - 10 - skillData.nGenkind;
	}
	else
	{
		if (skillData.nRect.origin.y + m_size.height + origin.y > visibleSize.height)
			skillData.nRect.origin.y = origin.y + visibleSize.height - m_size.height - 10;
	}
	

	float x = skillData.nRect.origin.x-m_size.width;

	//if  (x<origin.x)
	//	x = skillData.nRect.origin.x/*+m_size.width*/+skillData.DataW;

	ParentNode_Team->setPosition(ccp(x,skillData.nRect.origin.y));

	if  (_BtnKind>-1)
	{
		switch (_BtnKind)
		{
		case BTN_ITME_BAOFU:
			{
				//ParentNode_Team->addChild(KuiBtnControl::create())
			}
			break;
		default:
			break;
		}
	}
}
//?????????????,?????????ò???????ò???????
void KuiSkilldesc::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	return;
}

//??????????????????????????
void KuiSkilldesc::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//????tag??????ò????????
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParent();
}

//????????
void KuiSkilldesc::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuiSkilldesc::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //??????????????
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //????????
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //?????    //- rc.origin.y
	
	return rc;
}
//????????onTouchBegan??????true
bool KuiSkilldesc::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(NULL);
	this->removeFromParent();

	return true;
	//CCSetIterator it = pTouch->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	//containsPoint(convertTouchToNodeSpaceAR(touch))
	CCPoint location = pTouch->getLocation();//?????????????????
	return true;
}

void KuiSkilldesc::update(float delta)
{
	//ccMessageBox_new("???????","update");
	/*if (isOpen && g_pCoreShell)
	{
		if (ptitleLabel)
		{

		}
	
	    //m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
		//m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
	}*/
}

void KuiSkilldesc::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("???????","draw");
}
