#include <engine/KbugInfo.h>
#include <gamecore/KCore.h>
#include <engine/CXmlStream.h>
#include "KuiSkilldescVN.h"
#include <engine/KIniFile.h>
#include <gamecore/CoreShell.h>
#include <gamecore/KPlayer.h>
//#include <engine/KPalette.h>
#include <engine/KCodec.h>
#include <engine/KCodecLzo.h>
#include <engine/KFile.h>
#include <engine/KFilePath.h>
#include <engine/KList.h>
#include <engine/KMemBase.h>
#include <engine/KMemClass.h>
#include <engine/KMemStack.h>
#include <engine/KNode.h>
#include <engine/KPakFile.h>
#include <engine/KStrBase.h>
#include <engine/KPakList.h>
#include <engine/XPackFile.h>
#include <engine/Text.h>
#include <gamecore/KSkillManager.h>
#include <gamecore/KItem.h>
#include <gameui/KuiItem.h>
#include <gameui/KuiItemEx.h>
#include <gameui/KuiShop.h>
#include <vn/gamescence/KgameWorldVN.h>
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

#include <vn/gamecore/KCoreVN.h>

#define COLOR_LINE_W 1


KuiSkilldescVN* KuiSkilldescVN::create(int nskillId, int nLevel, KUiItemdObject nKillData, CCObject* callbackListener, SEL_CallFuncN callfun, int nKind, int nBtnKind)
{
	KuiSkilldescVN* popLayer = KuiSkilldescVN::create();
	popLayer->skillData = nKillData;
	popLayer->skillData.DataX = nLevel;
	popLayer->_nKind = nKind;

	popLayer->_BtnKind = nBtnKind;
	popLayer->addDialogData();

	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}
void KuiSkilldescVN::addDialogData()
{
	
	if (!g_pCoreShell) {
		return;
	}

	if (skillData.uId <= 0 || skillData.uId >= MAX_SKILL)
	{
		return;
	}

	KSkill* pTempSkill = NULL;
	KSkill* pCurSkill = NULL;
	KSkill* pNextSkill = NULL;
	ccColor3B __Color3B_BLUE = { 100,100,255 };
	int  ulCurLevel = skillData.DataX;
	if (ulCurLevel == 0)
	{
		pNextSkill = (KSkill*)g_SkillManager.GetSkill(skillData.uId, 1);
		pTempSkill = pNextSkill;
	}
	else
	{
		pCurSkill = (KSkill*)g_SkillManager.GetSkill(skillData.uId, ulCurLevel);
		pNextSkill = (KSkill*)g_SkillManager.GetSkill(skillData.uId, ulCurLevel + 1);
		pTempSkill = pCurSkill;
	}


	if (pTempSkill == NULL)
	{
		return;
	}
	

	char pszMsg[128];
	ZeroMemory(&pszMsg, sizeof(pszMsg));
	m_StartPos.x = 24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 72;//+ITEM_CELL_SIZE/2;
	CCSize nDsize;
	float offSet = 0;
	nDsize.width = m_size.width;
	nDsize.height = 0;
	int nTempOff = 0;

	char nNextLevelData[640];
	ZeroMemory(nNextLevelData, sizeof(nNextLevelData));
	char* strnextlevel = nNextLevelData;
	bool bGetNextLevelDesc = true;
	float _nTempOffY = 0;
	float _nTempOffX = 0;
	if (skillData.uGenre != CGOG_SKILL_SHORTCUT && bGetNextLevelDesc)
	{
		if (pNextSkill)
		{
			const char* strTiele = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NEXTLEVEL);
			strcat(strnextlevel, strTiele);
			strcat(strnextlevel, "\n\n");

			if (pNextSkill->m_szDesc[0])
			{
				pScriptLabel_n_RT = CustomRichLabel(translate(pNextSkill->m_szDesc).c_str(), _language_FontPath, __FontSize - 2, nDsize, Color3B::RED);
				pScriptLabel_n_RT->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);
				if (pScriptLabel_n_RT->getContentSize().height <= 0)
					pScriptLabel_n_RT->setContentSize(Size(200, 200));
				pScriptLabel_n_RT->setPosition(ccp(0, offSet));
				ParentNode_Team->addChild(pScriptLabel_n_RT, 1);
				offSet += pScriptLabel_n_RT->getRenderSize().height + 1;
			}

			char nnextLevelData[640];
			ZeroMemory(nnextLevelData, sizeof(nnextLevelData));
			char* strlevel = nnextLevelData;
			pNextSkill->GetDescAboutLevel(strlevel);
			strcat(strnextlevel, strlevel);

			if (strnextlevel[0])
			{
				
				pNextLabel_RT = CustomRichLabel(strnextlevel, _language_FontPath, __FontSize - 2, nDsize, Color3B::RED);
				pNextLabel_RT->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);
				if  (pNextLabel_RT->getContentSize().width > _nTempOffY)
				   _nTempOffY = pNextLabel_RT->getContentSize().width;
				pNextLabel_RT->setPosition(ccp(0, offSet));
				ParentNode_Team->addChild(pNextLabel_RT, 1);
				offSet += pNextLabel_RT->getRenderSize().height + 1;
				
				/*
				pNextLabel = Label::createWithTTF(strnextlevel,_language_FontPath, __FontSize-2,CCSizeMake(0,0),kCCTextAlignmentCenter);//Arial
				if  (pNextLabel->getContentSize().width>_nTempOffY)
					_nTempOffY = pNextLabel->getContentSize().width;
				pNextLabel->setDimensions(nDsize);
				pNextLabel->setAnchorPoint(ccp(0,0));
				pNextLabel->setPosition(ccp(0,offSet));
				pNextLabel->setColor(Color3B::RED);
				pNextLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
				ParentNode_Team->addChild(pNextLabel,1);
				offSet +=pNextLabel->getContentSize().height+1;*/
			}
		}
	}

	char strLimited[128];
	ZeroMemory(strLimited, sizeof(strLimited));

	const char* tempStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_LIMIT);

	strcat(strLimited, tempStr);
	char nSkillDesc[64] = { 0 };
	char nKey[8] = { 0 };
	int m_nEquiptLimited = pTempSkill->GetEquiptLimited();
	CCLOG("DEBUG SKILL Loi: m_nEquiptLimited = %d", m_nEquiptLimited);
	if (m_nEquiptLimited == -2)
		t_sprintf(nKey, "%s", "F1");  //??????
	else if (m_nEquiptLimited == -1)
		t_sprintf(nKey, "%s", "F2");  //????
	else
		t_sprintf(nKey, "%d", m_nEquiptLimited);

	g_GameSetTing.GetString("WeaponLimit", nKey, "null data", nSkillDesc, sizeof(nSkillDesc));
	strcat(strLimited, translate(nSkillDesc).c_str());

	int  m_nHorseLimited = pTempSkill->GetHorseLimited();
	CCLOG("DEBUG SKILL Loi: m_nHorseLimited = %d", m_nHorseLimited);
	if (m_nHorseLimited)
	{
		strcat(strLimited, "\n");
		switch (m_nHorseLimited)
		{
		case 1://CLIENT_UI_SK_NOHORSE
			tempStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NOHORSE);
			break;
		case 2:
			tempStr = CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_HORSE);
			break;
		default:
			break;
		}
		strcat(strLimited, tempStr);
	}
	
	strcat(strLimited, "\n");

	pskilllitLabel = Label::createWithTTF(strLimited, _language_FontPath, __FontSize - 2, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	if (pskilllitLabel->getContentSize().width > _nTempOffY)
		_nTempOffY = pskilllitLabel->getContentSize().width;

	pskilllitLabel->setDimensions(nDsize);
	pskilllitLabel->setAnchorPoint(ccp(0, 0));
	pskilllitLabel->setPosition(ccp(0, offSet));
	pskilllitLabel->setColor(__Color3B_BLUE);
	pskilllitLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	ParentNode_Team->addChild(pskilllitLabel, 1);
	offSet += pskilllitLabel->getContentSize().height + 1;


	char ncurLevelData[640];
	ZeroMemory(ncurLevelData, sizeof(ncurLevelData));
	char* strlevel = ncurLevelData;
	if (pCurSkill)
	{
		if (pCurSkill->m_szDesc[0])
		{
			pScriptLabel_RT = CustomRichLabel(translate(pCurSkill->m_szDesc).c_str(), _language_FontPath, __FontSize - 2, nDsize, Color3B::WHITE);
			pScriptLabel_RT->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);
			if (pScriptLabel_RT->getContentSize().height <= 0)
				pScriptLabel_RT->setContentSize(Size(200, 200));
			pScriptLabel_RT->setPosition(ccp(0, offSet));
			ParentNode_Team->addChild(pScriptLabel_RT, 1);
			offSet += pScriptLabel_RT->getRenderSize().height + 1;
		}
		//------

		pCurSkill->GetDescAboutLevel(strlevel);
		if (strlevel[0])
		{
			//CCLOG("DEBUG SKILL Loi:  strlevel %s", strlevel);
			pbaseLabel_RT = CustomRichLabel(strlevel, _language_FontPath, __FontSize - 2, nDsize, Color3B::WHITE);
			pbaseLabel_RT->setHorizontalAlignment(RichText::HorizontalAlignment::CENTER);
			if (pbaseLabel_RT->getContentSize().width > _nTempOffY)
				_nTempOffY = pbaseLabel_RT->getContentSize().width;
			pbaseLabel_RT->setPosition(ccp(0, offSet));
			ParentNode_Team->addChild(pbaseLabel_RT, 1);
			offSet += pbaseLabel_RT->getContentSize().height + 1;
			
			/*
		   pbaseLabel = Label::createWithTTF(strlevel, _language_FontPath, __FontSize-2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
		   if  (pbaseLabel->getContentSize().width > _nTempOffY)
			   _nTempOffY = pbaseLabel->getContentSize().width;
		   pbaseLabel->setDimensions(nDsize);
		   pbaseLabel->setAnchorPoint(ccp(0,0));
		   pbaseLabel->setPosition(ccp(0,offSet));
		   pbaseLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
		   ParentNode_Team->addChild(pbaseLabel,1);
		   offSet +=pbaseLabel->getContentSize().height+1;*/
		   
		}
	}
	char szIntro[256], strSeries[128];
	ZeroMemory(&szIntro, sizeof(szIntro));
	ZeroMemory(&strSeries, sizeof(strSeries));
	nTempOff = 0;
	char szTemp[64];
	//if (skillData.uGenre != CGOG_SKILL_SHORTCUT)
	{
		if (skillData.DataH)
		{
			t_sprintf(szTemp, "%s%d(%d+%d)", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_LEVEL), ulCurLevel, ulCurLevel - abs(skillData.DataH), abs(skillData.DataH));
		}
		else
		{
			t_sprintf(szTemp, "%s%d", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_LEVEL), ulCurLevel);
			strcat(strSeries, szTemp);
			strcat(strSeries, "\n");
		}
	}

	int  nEnChance = skillData.DataW;
	if (nEnChance)
	{
		t_sprintf(szTemp, "%s%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_ENC), nEnChance, "%");
		strcat(strSeries, szTemp);
		strcat(strSeries, "\n");
	}
	if (!_nKind && pTempSkill->getIsExpSkill())
	{//锟斤拷锟斤拷锟斤拷
		int  nCurExpSKill = 0;
		//if (Npc[nOwnerIndex].m_SkillList.FindSame(ulSkillId))
		nCurExpSKill = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetCurSkillExp(skillData.uId);

		int nper = 0;
		int m_nSKillExp = pTempSkill->GetSkillExp();
		if (m_nSKillExp)
			nper = nCurExpSKill / (m_nSKillExp / 100);

		t_sprintf(szTemp, "%s%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_EXP), nper, "%");
		strcat(strSeries, szTemp);
		strcat(strSeries, "\n");
	}
	

	//t_sprintf(szTemp, "%s%d%s", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_HURT), pTempSkill->getSkillDoHurt(), "%");
	//strcat(strSeries, szTemp);
	//strcat(strSeries, "\n");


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

	if (pdescLabel_1->getContentSize().width > _nTempOffY)
		_nTempOffY = pdescLabel_1->getContentSize().width;
	pdescLabel_1->setDimensions(nDsize);

	pdescLabel_1->setAnchorPoint(ccp(0, 0));
	pdescLabel_1->setPosition(ccp(0, offSet));
	pdescLabel_1->setColor(Color3B::GREEN);
	pdescLabel_1->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	ParentNode_Team->addChild(pdescLabel_1, 1);
	offSet += pdescLabel_1->getContentSize().height + 1;


	//?锟斤拷????
	int  m_eSkillStyle = pTempSkill->GetSkillStyle();
	//t_sprintf(szIntro,Item[m_ItemData.uId].GetItmeInfo());
	if (m_eSkillStyle == SKILL_SS_Melee || m_eSkillStyle == SKILL_SS_PassivityNpcState || m_eSkillStyle == SKILL_SS_InitiativeNpcState || m_eSkillStyle == SKILL_SS_Missles)
	{
		int nAttribId = pTempSkill->IsAttrib();  //锟戒功锟斤拷锟斤拷 //tuanln
		if (nAttribId <= 1)
		{
			//pTempSkill->GetSkillName();
			if (pTempSkill->IsMagic())
				strcat(szIntro, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NULL));
			else
				strcat(szIntro, CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_NULL));
		}
		else
		{
			char nSkey[6] = { 0 }, sDecsInfo[125] = { 0 };
			t_sprintf(nSkey, "%d", nAttribId);
			g_GameSetTing.GetString("SkillAttrib", nSkey, "-null data-", sDecsInfo, sizeof(sDecsInfo));
			strcat(szIntro, translate(sDecsInfo).c_str());
		}
		strcat(szIntro, "\n");
	}

	if (szIntro[0])
	{

#ifdef WIN32
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		pdescLabel_2 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize - 2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#else
		int newLen = TEncodeText(szIntro, strlen(szIntro));
		pdescLabel_2 = Label::createWithTTF(szIntro, _language_FontPath, __FontSize - 2, CCSizeMake(0, 0), kCCTextAlignmentCenter);
#endif

		if (pdescLabel_2->getContentSize().width > _nTempOffY)
			_nTempOffY = pdescLabel_2->getContentSize().width;

		pdescLabel_2->setDimensions(nDsize);
		pdescLabel_2->setAnchorPoint(ccp(0, 0));
		pdescLabel_2->setPosition(ccp(0, offSet));

		pdescLabel_2->setColor(Color3B::YELLOW);

		//pdescLabel_2->getLetter(3)->setColor(Color3B::BLUE);

		pdescLabel_2->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
		ParentNode_Team->addChild(pdescLabel_2, 1);
		offSet += pdescLabel_2->getContentSize().height + 1;
	}

	////?????????--------------------------------------------
	char otherzMsg[256];
	ZeroMemory(&otherzMsg, sizeof(otherzMsg));
	strcat(otherzMsg, pTempSkill->m_szSkillDesc);
	strcat(otherzMsg, "\n");

	potherLabel = Label::createWithTTF(translate(otherzMsg).c_str(), _language_FontPath, __FontSize - 2, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	if (potherLabel->getContentSize().width > _nTempOffY)
		_nTempOffY = potherLabel->getContentSize().width;

	potherLabel->setDimensions(nDsize);

	potherLabel->setAnchorPoint(ccp(0, 0));
	potherLabel->setPosition(ccp(0, offSet));
	potherLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	ParentNode_Team->addChild(potherLabel, 1);
	offSet += potherLabel->getContentSize().height + 1;


	ZeroMemory(&pszMsg, sizeof(pszMsg));
	t_sprintf(pszMsg, "%s", translate(pTempSkill->GetSkillName()).c_str());
	char nSexStr[32];
	ZeroMemory(nSexStr, sizeof(nSexStr));
	switch (pTempSkill->getSkillSeries())
	{
	case series_metal:
		//strcat(pszMsg, "(??)");
		t_sprintf(nSexStr, "%s%s%s", "(", CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_SK_METAL), ")");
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
	
	ptitleLabel = Label::createWithTTF(pszMsg, _language_FontPath, __FontSize - 2, CCSizeMake(0, 0), kCCTextAlignmentCenter);

	if (ptitleLabel->getContentSize().width > _nTempOffY)
		_nTempOffY = ptitleLabel->getContentSize().width;

	ptitleLabel->setDimensions(nDsize);

	ptitleLabel->setColor(Color3B::YELLOW);
	ptitleLabel->setAnchorPoint(ccp(0, 0));
	ptitleLabel->setPosition(ccp(0, offSet));
	ptitleLabel->enableOutline(ccColor4B::BLACK, COLOR_LINE_W);
	ParentNode_Team->addChild(ptitleLabel, 1);

	m_size.height = offSet + ptitleLabel->getContentSize().height + 1;


	if (ptitleLabel)
		ptitleLabel->setDimensions(nDsize);
	if (pbaseLabel)
		pbaseLabel->setDimensions(nDsize);
	if (pScriptLabel)
		pScriptLabel->setDimensions(nDsize);
	if (pScriptLabel_n)
		pScriptLabel_n->setDimensions(nDsize);
	if (potherLabel)
		potherLabel->setDimensions(nDsize);
	if (pNextLabel)
		pNextLabel->setDimensions(nDsize);
	if (pskilllitLabel)
		pskilllitLabel->setDimensions(nDsize);
	if (pdescLabel_1)
		pdescLabel_1->setDimensions(nDsize);
	if (pdescLabel_2)
		pdescLabel_2->setDimensions(nDsize);

	ParentNode_Team->setContentSize(m_size);

	if (skillData.uGenre == CGOG_SKILL_SHORTCUT)
	{//锟斤拷菁锟斤拷锟?
		if (skillData.nGenkind + skillData.nRect.origin.y + m_size.height + origin.y > visibleSize.height)
			skillData.nRect.origin.y = origin.y + visibleSize.height - m_size.height - 10 - skillData.nGenkind;
	}
	else
	{
		if (skillData.nRect.origin.y + m_size.height + origin.y > visibleSize.height)
			skillData.nRect.origin.y = origin.y + visibleSize.height - m_size.height - 10;
	}

	float x = skillData.nRect.origin.x - m_size.width;

	//if  (x<origin.x)
	//	x = skillData.nRect.origin.x/*+m_size.width*/+skillData.DataW;

	ParentNode_Team->setPosition(ccp(x, skillData.nRect.origin.y));

	if (_BtnKind > -1)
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

	
	

	char nSprName[256] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	CCPoint nStartPos;
	nStartPos.x = m_size.width / 2 + 30;
	nStartPos.y = offSet;
	int curIndex = 1;
	bool isEquip = false;
	bool isMain = true;
	bool isExtra = true;

	CCMenu* menu = CCMenu::create();
	
	menu->setAnchorPoint(ccp(0, 0));
	menu->setPosition(ccp(m_size.width / 2, 40));
	ParentNode_Team->addChild(menu);
	

	if (ulCurLevel > 0)
	{
		ISkill* pISkill = NULL;
		pISkill = g_SkillManager.GetSkill(skillData.uId, ulCurLevel);

		if (!pISkill)
		{
			isMain = false;
			isExtra = false;
		}

		eSkillStyle eStyle = (eSkillStyle)pISkill->GetSkillStyle();
		switch (eStyle)
		{
		case SKILL_SS_Missles:			
		case SKILL_SS_Melee:
		case SKILL_SS_InitiativeNpcState:	
		case SKILL_SS_PassivityNpcState:		
		{
			if (skillData.uId == 1 || skillData.uId == 2 || skillData.uId == 53)
			{
				isMain = false;
				isExtra = false;
			}
			if (pCurSkill->GetSkillLRInfo() == BothSkill)
			{
			}
			else if (pCurSkill->GetSkillLRInfo() == leftOnlySkill)
				isExtra = false;
			else if (pCurSkill->GetSkillLRInfo() == RightOnlySkill)
				isMain = false;
			else
			{
				isMain = false;
				isExtra = false;
			}

		}
			break;
		case SKILL_SS_Thief:
		{
			isMain = false;
		}
			break;
		}

		if (isMain)
		{
			CCMenuItemImage* ItemMainConfirm = NULL;

			if (Player[CLIENT_PLAYER_INDEX].GetLeftSkill() != skillData.uId)
			{
				t_sprintf(nSprName, "\\ui\\btn_skill\\main.spr");
				g_StrLower(nSprName);
			}
			else
			{
				t_sprintf(nSprName, "\\ui\\btn_skill\\remove_main.spr");
				g_StrLower(nSprName);
			}


			CCTexture2D* pMainTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pMainTexture)
			{
				char nSprFilePath[64] = { 0 };
				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

				ItemMainConfirm = CCMenuItemImage::createWithTexture(
					pNormalTexture,
					pSelectedTexture,
					NULL, this, menu_selector(KuiSkilldescVN::mainCallBackFunc));
				ItemMainConfirm->setPosition(ccp(nStartPos.x, nStartPos.y - (ItemMainConfirm->getContentSize().height) * curIndex));
				menu->addChild(ItemMainConfirm);
				curIndex++;
			}

		}
		CCMenuItemImage* ItemExtraConfirm = NULL;

		if (g_GameWorld)
		{
			auxiliarySkillData* temp = ((KgameWorldVN*)g_GameWorld)->GetAuxiliaryData();


			for (int i = 0; i < 5; i++)
			{
				if (temp[i].m_skillidx == skillData.uId)
					isEquip = true;
			}
		}
		
		if (isExtra)
		{
			if (!isEquip)
				t_sprintf(nSprName, "\\ui\\btn_skill\\extra.spr");
			else
				t_sprintf(nSprName, "\\ui\\btn_skill\\remove_extra.spr");
		}


		g_StrLower(nSprName);
		CCTexture2D* pExtraTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pExtraTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			ItemExtraConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiSkilldescVN::extraCallBackFunc));

			ItemExtraConfirm->setPosition(ccp(nStartPos.x, nStartPos.y - (ItemExtraConfirm->getContentSize().height) * curIndex));
			menu->addChild(ItemExtraConfirm);
			curIndex++;
		}
	}


	int maxlv = g_SkillManager.GetSkillMaxLevel(skillData.uId);
	if (ulCurLevel - abs(skillData.DataH) < maxlv)
	{
		CCMenuItemImage* ItemAddPointConfirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_skill\\addpoint.spr");

		g_StrLower(nSprName);
		CCTexture2D* pAddTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pAddTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			ItemAddPointConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiSkilldescVN::addPointCallBackFunc));
			ItemAddPointConfirm->setPosition(ccp(nStartPos.x, nStartPos.y - (ItemAddPointConfirm->getContentSize().height) * curIndex));
			menu->addChild(ItemAddPointConfirm);
			curIndex++;
		}
	}
	if (isExtra && ulCurLevel > 0)
	{
/*		CCMenuItemImage* ItemTuTimConfirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_skill\\tutim.spr");
		g_StrLower(nSprName);
		CCTexture2D* ptutimTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (ptutimTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			ItemTuTimConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiSkilldescVN::tutimCallBackFunc));

			ItemTuTimConfirm->setPosition(ccp(nStartPos.x, nStartPos.y - (ItemTuTimConfirm->getContentSize().height) * curIndex));
			menu->addChild(ItemTuTimConfirm);
			curIndex++;
		}

		CCMenuItemImage* ItemChiDinhConfirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_skill\\chidinh.spr");
		g_StrLower(nSprName);
		CCTexture2D* pChiDinhTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pChiDinhTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			ItemChiDinhConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiSkilldescVN::chidinhCallBackFunc));

			ItemChiDinhConfirm->setPosition(ccp(nStartPos.x, nStartPos.y - (ItemChiDinhConfirm->getContentSize().height) * curIndex));
			menu->addChild(ItemChiDinhConfirm);
			curIndex++;
		}

		CCMenuItemImage* ItemDieuHuongConfirm = NULL;
		t_sprintf(nSprName, "\\ui\\btn_skill\\dieuhuong.spr");
		g_StrLower(nSprName);
		CCTexture2D* pDieuHuongTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pDieuHuongTexture)
		{
			char nSprFilePath[64] = { 0 };
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
			CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
			CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

			ItemDieuHuongConfirm = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				NULL, this, menu_selector(KuiSkilldescVN::dieuhuongCallBackFunc));

			ItemDieuHuongConfirm->setPosition(ccp(nStartPos.x, nStartPos.y - (ItemDieuHuongConfirm->getContentSize().height) * curIndex));
			menu->addChild(ItemDieuHuongConfirm);
			curIndex++;
		}
*/		
		//hinh anh nut check box
		CCTexture2D* pNormal_Texture = NULL;
		CCTexture2D* pSelect_Texture = NULL;
		pNormal_Texture = CCTextureCache::sharedTextureCache()->addImage("ui/checkbox/001.png");
		pSelect_Texture = CCTextureCache::sharedTextureCache()->addImage("ui/checkbox/002.png");	
		
		m_TuTim = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiSkilldescVN::touchValueToggle), pNormal_Texture, pSelect_Texture);
		if (m_TuTim)
		{
			if (GetModelSkillByID(skillData.uId) == 0)
			{
				m_TuTim->CheckButton(true);
			}
			m_TuTim->setTag(BOX_TAG_TU_TIM);
			m_TuTim->setScale(1.0f);
			m_TuTim->setPosition(ccp(nStartPos.x, nStartPos.y - (m_TuTim->getContentSize().height+30) * curIndex));
			Label* m_TuTimTxt = Label::createWithTTF("Tự tìm mục tiêu", _language_FontPath, 12);
			m_TuTimTxt->setAnchorPoint(ccp(0, 0.5f));
			m_TuTimTxt->enableOutline(Color4B::BLACK,1);
			m_TuTimTxt->setPosition(ccp(40,m_TuTim->getContentSize().height/2));
			m_TuTim->addChild(m_TuTimTxt);	
			menu->addChild(m_TuTim);	
			curIndex++;
		}

		m_KhongMucTieu = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiSkilldescVN::touchValueToggle), pNormal_Texture, pSelect_Texture);
		if (m_KhongMucTieu)
		{
			if (GetModelSkillByID(skillData.uId) == 2)
			{
				m_KhongMucTieu->CheckButton(true);
			}
			m_KhongMucTieu->setTag(BOX_TAG_KHONG_MUC_TIEU);
			m_KhongMucTieu->setScale(1.0f);
			m_KhongMucTieu->setPosition(ccp(nStartPos.x, nStartPos.y - (m_KhongMucTieu->getContentSize().height+30) * curIndex));
			Label* m_KhongMucTieuTxt = Label::createWithTTF("Không mục tiêu", _language_FontPath, 12);
			m_KhongMucTieuTxt->setAnchorPoint(ccp(0, 0.5f));
			m_KhongMucTieuTxt->enableOutline(Color4B::BLACK,1);
			m_KhongMucTieuTxt->setPosition(ccp(40,m_KhongMucTieu->getContentSize().height/2));
			m_KhongMucTieu->addChild(m_KhongMucTieuTxt);	
			menu->addChild(m_KhongMucTieu);	
			curIndex++;
		}	
		
		m_ChamVaNha = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiSkilldescVN::touchValueToggle), pNormal_Texture, pSelect_Texture);
		if (m_ChamVaNha)
		{
			if (GetModelSkillByID(skillData.uId) == 1)
			{
				m_ChamVaNha->CheckButton(true);
			}
			m_ChamVaNha->setTag(BOX_TAG_CHAM_VA_NHA);
			m_ChamVaNha->setScale(1.0f);
			m_ChamVaNha->setPosition(ccp(nStartPos.x, nStartPos.y - (m_ChamVaNha->getContentSize().height+30) * curIndex));
			Label* m_ChamVaNhaTxt = Label::createWithTTF("Chạm và nhả", _language_FontPath, 12);
			m_ChamVaNhaTxt->setAnchorPoint(ccp(0, 0.5f));
			m_ChamVaNhaTxt->enableOutline(Color4B::BLACK,1);
			m_ChamVaNhaTxt->setPosition(ccp(40,m_ChamVaNha->getContentSize().height/2));
			m_ChamVaNha->addChild(m_ChamVaNhaTxt);	
			menu->addChild(m_ChamVaNha);
			curIndex++;			
		}
		
		m_HuongNhin = CCMenuItemToggle::createCheckboxToggle(this, menu_selector(KuiSkilldescVN::touchValueToggle), pNormal_Texture, pSelect_Texture);
		if (m_HuongNhin)
		{
			if (GetModelSkillByID(skillData.uId) == 3)
			{
				m_HuongNhin->CheckButton(true);
			}
			m_HuongNhin->setTag(BOX_TAG_HUONG_NHIN);
			m_HuongNhin->setScale(1.0f);
			m_HuongNhin->setPosition(ccp(nStartPos.x, nStartPos.y - (m_HuongNhin->getContentSize().height+30) * curIndex));
			Label* m_HuongNhinTxt = Label::createWithTTF("Hướng nhìn", _language_FontPath, 12);
			m_HuongNhinTxt->setAnchorPoint(ccp(0, 0.5f));
			m_HuongNhinTxt->enableOutline(Color4B::BLACK,1);
			m_HuongNhinTxt->setPosition(ccp(40,m_HuongNhin->getContentSize().height/2));
			m_HuongNhin->addChild(m_HuongNhinTxt);	
			menu->addChild(m_HuongNhin);
			curIndex++;			
		}		
			
	}
}

void KuiSkilldescVN::touchValueToggle(CCObject* pSender)
{
	if (!pSender || !g_pCoreShell)
		return;

	CCMenuItemToggle* pSwitch = (CCMenuItemToggle*)pSender;

	int tag = pSwitch->getTag();
	switch (tag)
	{
		case BOX_TAG_TU_TIM:
		{
			if (pSwitch->IsButtonChecked())
			{
				m_TuTim->CheckButton(true);
				m_KhongMucTieu->CheckButton(false);
				m_ChamVaNha->CheckButton(false);
				m_HuongNhin->CheckButton(false);
				nModelSkill = 0;
				extraCallBackFunc(NULL);
			}
			else
			{
				m_TuTim->CheckButton(true);
				extraCallBackFunc(NULL);
			}
		}
		break;
		case BOX_TAG_KHONG_MUC_TIEU:
		{
			if (pSwitch->IsButtonChecked())
			{
				m_TuTim->CheckButton(false);
				m_KhongMucTieu->CheckButton(true);
				m_ChamVaNha->CheckButton(false);
				m_HuongNhin->CheckButton(false);
				nModelSkill = 2;
				extraCallBackFunc(NULL);
			}
			else
			{
				m_KhongMucTieu->CheckButton(true);
				extraCallBackFunc(NULL);
			}
		}
		break;
		case BOX_TAG_CHAM_VA_NHA:
		{
			if (pSwitch->IsButtonChecked())
			{
				m_TuTim->CheckButton(false);
				m_KhongMucTieu->CheckButton(false);
				m_ChamVaNha->CheckButton(true);
				m_HuongNhin->CheckButton(false);
				nModelSkill = 1;
				extraCallBackFunc(NULL);
			}
			else
			{
				m_ChamVaNha->CheckButton(true);
				extraCallBackFunc(NULL);
			}
		}
		break;
		case BOX_TAG_HUONG_NHIN:
		{
			if (pSwitch->IsButtonChecked())
			{
				m_TuTim->CheckButton(false);
				m_KhongMucTieu->CheckButton(false);
				m_ChamVaNha->CheckButton(false);
				m_HuongNhin->CheckButton(true);
				nModelSkill = 3;
				extraCallBackFunc(NULL);
			}
			else
			{
				m_HuongNhin->CheckButton(true);
				extraCallBackFunc(NULL);
			}
		}		
		break;
	default:
		break;
	}
}



int KuiSkilldescVN::GetModelSkillByID(int skillID)
{
	if (!g_GameWorld) return 0;

	auto* auxiliaryData = ((KgameWorldVN*)g_GameWorld)->GetAuxiliaryData();
	if (!auxiliaryData) return 0;

	for (int s = 0; s < MAX_FUZHUSKILL_COUNT; s++) 
	{
		if (auxiliaryData[s].m_skillidx == skillID)
		{	
			return auxiliaryData[s].m_nModelSkill;
		}
	}
	return 0;
}


void KuiSkilldescVN::mainCallBackFunc(CCObject* pSender) // phim chinh
{
	ISkill* pSkill = g_SkillManager.GetSkill(skillData.uId, 1);

	char nIconName[128];
	ZeroMemory(nIconName, sizeof(nIconName));
	t_sprintf(nIconName,"%s", pSkill->getIconPath().c_str());

	if (g_GameWorld)
	{
		if (Player[CLIENT_PLAYER_INDEX].GetLeftSkill() != skillData.uId)
        {
            //ccMessageBox_new(nIconName);
            g_GameWorld->setattackSprInfo(pSkill->GetSkillId(), skillData.uGenre, nIconName);
        }
		else
			g_GameWorld->setattackSprInfo(0, 0, "");
	}
	needOff = true;
}

void KuiSkilldescVN::extraCallBackFunc(CCObject* pSender) // phim phu / go
{
	ISkill* pSkill = g_SkillManager.GetSkill(skillData.uId, 1);

	char nIconName[128];
	ZeroMemory(nIconName, sizeof(nIconName));
	t_sprintf(nIconName,"%s", pSkill->getIconPath().c_str());

	if (g_GameWorld)
    {
        //ccMessageBox_new("extra skill phim phu");
        g_GameWorld->setaauxiliaryskillInfo(pSkill->GetSkillId(), nModelSkill, skillData.uGenre, nIconName, true);
    }

	needOff = true;
}

void KuiSkilldescVN::addPointCallBackFunc(CCObject* pSender) // tang diem
{
	if (CheckSkill(skillData.uId))
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg("Skill không thể nâng cấp, chỉ có luyện tập mới lên được!!!");
		return;
	}
	if (skillData.uId <= 0 || skillData.uId >= MAX_SKILL)
	{
		Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Skill_Miss_Upgrade_Error"].c_str()).c_str());
		return;
	}

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_TONE_UP_SKILL, CGOG_SKILL_FIGHT, skillData.uId);

}
void KuiSkilldescVN::tutimCallBackFunc(CCObject* pSender)
{
	if (g_GameWorld)
    {
		g_GameWorld->useSkillModel(0);// tu dong tim
	}
	needOff = true;
}
void KuiSkilldescVN::chidinhCallBackFunc(CCObject* pSender)
{
	if (g_GameWorld)
    {
		g_GameWorld->useSkillModel(1);// keo tha danh 1 lan
	}
	needOff = true;
}
void KuiSkilldescVN::dieuhuongCallBackFunc(CCObject* pSender)
{
	if (g_GameWorld)
    {
		g_GameWorld->useSkillModel(2);// chi dinh dieu huong danh lien tuc
	}
	needOff = true;
}
bool KuiSkilldescVN::CheckSkill(int index)
{
	//return FALSE;
	//90:Duong Mon:351, NgaMi:332,Thien nhan: 391.Conlon:394,Ngu Doc:390 / / cong diem skill nhat dinh moi duoc cong
	//120: thien vuong 708,thieu lam 709, duong mon:710,ngu doc: 711, nga my: 712, thuy yen: 713,caibang:714,thien nhan: 715,vodang:716, conlon:717
	//150:thieu lam: 1055, 1056, 1057;thien vuong: 1058,1059,1060 ; ngu doc:1066,1067 ; duong mon: 1069,1070,1071, 1110; nga my: 1061, 1062 ,1114;thuy yen:1063, 1065 ;
	//caibang:1073,1074 ;thien nhan:1075, 1076 , vodang: 1078, 1079, conlon:1080,1081
	int temp[100] = { 380,328,357,359,372,375,318,319,321,339,302,342,361,362,322,323,325,365,368,353,355,336,337,717,716,715,714,713,
		712,711,710,709,708,1055, 1056, 1057,1058,1059,1060,1066,1067,1069,1070,1071, 1110,1061, 1062,1114,1063, 1065,1073,1074,1075, 1076,1078, 1079,1080,1081,0 };
	for (int i = 0; temp[i] != 0; i++)
	{
		if (index == temp[i])
			return true;
	}
	return false;
}


