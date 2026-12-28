#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuiTopControlVN.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MOVE_TIME 2

//´´½¨È·¶¨µ¯³ö¿ò tuanlnv2
KuiTopControlVN * KuiTopControlVN::create_(int nCurIndex)
{
	KuiTopControlVN* popLayer = KuiTopControlVN::create();
	popLayer->n_CurNpcIndex=nCurIndex;
	popLayer->addDialogData();
	//ÉèÖÃ°´Å¥
	popLayer->setcoloseButton(NULL,NULL);
	popLayer->isOpen = true;
	return popLayer;
}

//³õÊ¼»¯
bool KuiTopControlVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}
	//Ìí¼ÓÄ£Ì¬±³¾°

/*	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;

	CCTexture2D* pRole = NULL;
	CCTexture2D* pRoleBlur = NULL;
	t_sprintf(nSprName, "%s", "\\ui\\blood\\statebar.spr");
	g_StrLower(nSprName);
	pRole = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pRole)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pRole = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pRoleBlur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
	}

	winSize = CCDirector::sharedDirector()->getWinSize();

	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor* colorLayer = CCLayerColor::create(color);//ÑÕÉ«²ã
	if (pRole)
		colorLayer->setContentSize(CCSizeMake(pRole->getContentSize().width, 35));//ÉèÖÃºÍ´°¿ÚµÄ´óÐ¡
	else
		colorLayer->setContentSize(CCSizeMake(191, 35));//ÉèÖÃºÍ´°¿ÚµÄ´óÐ¡

	if (pRole)
		colorLayer->setPosition(origin.x + 10, visibleSize.height - 40);
	else
		colorLayer->setPosition(origin.x + 10, winSize.height - 40);

	ParentNode_ItemEx = colorLayer;
	//»ñµÃ±³¾°Í¼Æ¬µÄ´óÐ¡
	m_size = ParentNode_ItemEx->getContentSize();
	m_origin = ParentNode_ItemEx->getPosition();

	if (pRole)
	{//ÈËÎïÊôÐÔ°´Å¥	
		bgSprite = CCSprite::createWithTexture(pRole);
		bgSprite->setAnchorPoint(ccp(0, 0));
		bgSprite->setPosition(ccp(0, m_size.height - bgSprite->getContentSize().height));
		ParentNode_ItemEx->addChild(bgSprite);
	}

	if (pRoleBlur)
	{//ÈËÎïÊôÐÔ°´Å¥	
		CCSprite* bgBur = CCSprite::createWithTexture(pRoleBlur);
		bgBur->setAnchorPoint(ccp(0, 0));
		bgBur->setPosition(ccp(53, m_size.height - bgSprite->getContentSize().height / 2));
		ParentNode_ItemEx->addChild(bgBur);
	}
	this->addChild(colorLayer);
*/

	// Load texture từ Resources
	CCTexture2D* tex = CCTextureCache::sharedTextureCache()->addImage("ui_vn/KuiTopControl/rolestate.png");

	// Tạo sprite frame từ texture (không dùng spriteFrameByName)
	CCSpriteFrame* pRoleCache = nullptr;
	if (tex)
	{
	    CCSize s = tex->getContentSize();
	    pRoleCache = CCSpriteFrame::createWithTexture(tex, CCRectMake(0, 0, s.width, s.height));
	}

	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor* colorLayer = CCLayerColor::create(color);

	if (pRoleCache) 
	{
	    colorLayer->setContentSize(CCSizeMake(pRoleCache->getRect().size.width, 35));
	} 
	else 
	{
	    colorLayer->setContentSize(CCSizeMake(191, 35));
	}



	colorLayer->setPosition(origin.x + 10, winSize.height - 40);
	ParentNode_ItemEx = colorLayer;

	m_size = ParentNode_ItemEx->getContentSize();
	m_origin = ParentNode_ItemEx->getPosition();

	if (pRoleCache)
	{
		//bgSprite = CCSprite::createWithTexture(pRoleCache);
		bgSprite = CCSprite::createWithSpriteFrame(pRoleCache);
		bgSprite->setAnchorPoint(ccp(0, 0));
		bgSprite->setPosition(ccp(0, m_size.height - bgSprite->getContentSize().height));
		ParentNode_ItemEx->addChild(bgSprite);
	}
	this->addChild(colorLayer);

	//¿ªÆô´¥ÃþÏìÓ¦
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //µ÷ÓÃº¯Êý
	//this->setTouchMode(kCCTouchesOneByOne); //½ûÖ¹¶àµã´¥Ãþ
	return true;
}

void KuiTopControlVN::addDialogData()
{
	if (!g_pCoreShell) return;

/*	CCTexture2D* pCurText = NULL;
	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;

	int m_CurSelIndex = 0;

	KIniFile accinfo;
	if (accinfo.Load(ACC_FILE_PATH, true))
	{
		accinfo.GetInteger("info", "selno", 0, &m_CurSelIndex);
		accinfo.Clear();
	}

	if(m_RoleList[m_CurSelIndex].Gender)
		t_sprintf(nSprName, "%s", "\\ui\\avatar\\1.spr");
	else
		t_sprintf(nSprName, "%s", "\\ui\\avatar\\2.spr");

	g_StrLower(nSprName);
	pCurText = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCurText)
	{//ÈËÎïÊôÐÔ°´Å¥
		nHeadNode = CCSprite::createWithTexture(pCurText);
		nHeadNode->setPosition(ccp(40, 40));
		bgSprite->addChild(nHeadNode);
	}
	int nTempOffsetX = 58;
	int padding = 14;
	t_sprintf(nSprName, "%s", "\\ui\\blood\\blood.spr");
	nTempOffsetX = 82;
    
    //hp player Text
	g_StrLower(nSprName);
	float nTempOffsetY = 31.5;
	pCurText = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCurText)
	{//ÈËÎïÊôÐÔ°´Å¥	
		plife_spr = CCSprite::createWithTexture(pCurText);
		plife_spr->setAnchorPoint(ccp(0, 0));
		plife_spr->setPosition(ccp(nTempOffsetX, nTempOffsetY));
		bgSprite->addChild(plife_spr);

		plifeLabel = LabelTTF::create("0/0", _language_FontPath, 13);
		//plifeLabel =  CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
		//plifeLabel->setScale(14.00/16.00);
		plifeLabel->enableStroke(ccColor3B::BLACK, 2.5);
		plifeLabel->setPosition(ccp(plife_spr->getPosition().x + plife_spr->getContentSize().width / 2, nTempOffsetY + 6));
		bgSprite->addChild(plifeLabel);
	}

	plevelLabel = CCLabelBMFont::create("255", UI_GAME_FONT_NUMBER);
	plevelLabel->setScale(16.00 / 16.00);

	plevelLabel->setPosition(ccp(15, 15));

	bgSprite->addChild(plevelLabel);

	pNameLabel = LabelTTF::create("Ten NV", _language_FontPath, 14);
	pNameLabel->setColor(ccColor3B::GREEN);
	pNameLabel->setAnchorPoint(ccp(0, 0.5));
	pNameLabel->enableStroke(ccColor3B::BLACK, 2.5);
	pNameLabel->setPosition(ccp(85, nTempOffsetY + 22));
	bgSprite->addChild(pNameLabel);

	//t_sprintf(nSprName, "%s ?", translate(strCoreInfo["Label_Rank"].c_str()).c_str());
	t_sprintf(nSprName, "%s", translate(strCoreInfo["Label_Rank"].c_str()).c_str()); //fix by tuanln

	pRankLabel = LabelTTF::create(nSprName, _language_FontPath, 14);
	pRankLabel->setColor(ccColor3B::GREEN);
	pRankLabel->setAnchorPoint(ccp(0, 0.5));
	pRankLabel->enableStroke(ccColor3B::BLACK, 2.5);
	pRankLabel->setPosition(ccp(85, nTempOffsetY + 38));
	bgSprite->addChild(pRankLabel);

	//pPaiLabel = CCLabelBMFont::create("999", UI_GAME_FONT_NUMBER);
	//pPaiLabel->setScale(14.00 / 16.00);
	//pPaiLabel->setPosition(ccp(bgSprite->getContentSize().width - 16, nTempOffsetY + 22));
	//bgSprite->addChild(pPaiLabel);
	//pPaiLabel->setVisible(false);

	pPaiLabel = LabelTTF::create(nSprName, _language_FontPath, 14);
	pPaiLabel->setColor(ccColor3B::YELLOW);
	pPaiLabel->setAnchorPoint(ccp(0, 0.5));
	pPaiLabel->enableStroke(ccColor3B::BLACK, 2.5);
	pPaiLabel->setPosition(ccp(135, nTempOffsetY + 38));
	bgSprite->addChild(pPaiLabel);

	pCurText = NULL;

	t_sprintf(nSprName, "%s", "\\ui\\blood\\mana.spr");

	g_StrLower(nSprName);
	pCurText = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCurText)
	{
		pNeiLi_spr = CCSprite::createWithTexture(pCurText);
		pNeiLi_spr->setAnchorPoint(ccp(0, 0));
		pNeiLi_spr->setPosition(ccp(nTempOffsetX, nTempOffsetY - padding));
		bgSprite->addChild(pNeiLi_spr);

		pNeiLiLabel = LabelTTF::create("0/0", _language_FontPath, 13);
		//pNeiLiLabel =  CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
		//pNeiLiLabel->setScale(14.00/16.00);
		pNeiLiLabel->enableStroke(ccColor3B::BLACK, 2.5);
		pNeiLiLabel->setPosition(ccp(pNeiLi_spr->getPosition().x + pNeiLi_spr->getContentSize().width / 2, nTempOffsetY + 6 - padding));
		bgSprite->addChild(pNeiLiLabel);

	}

	pCurText = NULL;

	t_sprintf(nSprName, "%s", "\\ui\\blood\\stamina.spr");

	g_StrLower(nSprName);
	pCurText = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCurText)
	{//ÈËÎïÊôÐÔ°´Å¥	
		pTiLi_spr = CCSprite::createWithTexture(pCurText);
		pTiLi_spr->setAnchorPoint(ccp(0, 0));
		pTiLi_spr->setPosition(ccp(nTempOffsetX, nTempOffsetY - padding * 2));
		bgSprite->addChild(pTiLi_spr);

		pTiLiLabel = LabelTTF::create("0/0", _language_FontPath, 13);
		//pTiLiLabel =  CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
		//pTiLiLabel->setScale(14.00/16.00);
		pTiLiLabel->enableStroke(ccColor3B::BLACK, 2.5);
		pTiLiLabel->setPosition(ccp(pTiLi_spr->getPosition().x + pTiLi_spr->getContentSize().width / 2, nTempOffsetY + 6 - padding * 2));
		bgSprite->addChild(pTiLiLabel);
	}
*/	

	char nPngFilePath[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	int m_CurSelIndex = 0;

	KIniFile accinfo;
	if (accinfo.Load(ACC_FILE_PATH, true))
	{
		accinfo.GetInteger("info", "selno", 0, &m_CurSelIndex);
		accinfo.Clear();
	}

	if (m_RoleList[m_CurSelIndex].Gender)
		t_sprintf(nPngFilePath, "%s", "KuiTopControl/AvatarNu.png");
	else
		t_sprintf(nPngFilePath, "%s", "KuiTopControl/AvatarNam.png");

	//CCTexture2D* pCurText = CCTextureCache::sharedTextureCache()->addImage(nPngFilePath);
	CCSpriteFrame* pCurText = CCSpriteFrameCache::sharedSpriteFrameCache()->spriteFrameByName(nPngFilePath);
	if (pCurText)
	{
		//nHeadNode = CCSprite::createWithTexture(pCurText);
		nHeadNode = CCSprite::createWithSpriteFrame(pCurText);
		nHeadNode->setPosition(ccp(35, 37));
		bgSprite->addChild(nHeadNode);
	}

	int nTempOffsetX = 72;
	int padding = 16;
	float nTempOffsetY = 34;
	// ================= BLOOD ====================
	t_sprintf(nPngFilePath, "%s", "ui_vn/KuiTopControl/blood.png");

	// Load trực tiếp PNG, không dùng SpriteFrameCache
	Sprite* spBlood = Sprite::create(nPngFilePath);
	if (spBlood)
	{
		plife_spr = spBlood;
		plife_spr->setAnchorPoint(ccp(0, 0));
		plife_spr->setPosition(ccp(nTempOffsetX, nTempOffsetY));
		bgSprite->addChild(plife_spr);

		// plifeLabel = Label::createWithBMFont("fonts/font_12.fnt", "0/0");
		plifeLabel = Label::createWithTTF("0/0", _language_FontPath, 12);
		plifeLabel->enableOutline(Color4B::BLACK, 1);
		plifeLabel->setPosition(ccp(plife_spr->getPosition().x + plife_spr->getContentSize().width/2,
									nTempOffsetY + 6));
		plifeLabel->setGlobalZOrder(0);
		bgSprite->addChild(plifeLabel);
	}


// ================= MANA ====================
	t_sprintf(nPngFilePath, "%s", "ui_vn/KuiTopControl/mana.png");

	Sprite* spMana = Sprite::create(nPngFilePath);
	if (spMana)
	{
		pNeiLi_spr = spMana;
		pNeiLi_spr->setAnchorPoint(ccp(0, 0));
		pNeiLi_spr->setPosition(ccp(nTempOffsetX, nTempOffsetY - padding));
		bgSprite->addChild(pNeiLi_spr);

		// pNeiLiLabel = Label::createWithBMFont("fonts/font_12.fnt", "0/0");
		pNeiLiLabel = Label::createWithTTF("0/0", _language_FontPath, 12);
		pNeiLiLabel->enableOutline(Color4B::BLACK, 1);

		pNeiLiLabel->setPosition(ccp(pNeiLi_spr->getPosition().x + pNeiLi_spr->getContentSize().width/2,
									 nTempOffsetY + 6 - padding));
		pNeiLiLabel->setGlobalZOrder(0);
		bgSprite->addChild(pNeiLiLabel);
	}


// ================= STAMINA ====================
	t_sprintf(nPngFilePath, "%s", "ui_vn/KuiTopControl/stamina.png");

	Sprite* spStamina = Sprite::create(nPngFilePath);
	if (spStamina)
	{
		pTiLi_spr = spStamina;
		pTiLi_spr->setAnchorPoint(ccp(0, 0));
		pTiLi_spr->setPosition(ccp(nTempOffsetX, nTempOffsetY - padding * 2));
		bgSprite->addChild(pTiLi_spr);

		// pTiLiLabel = Label::createWithBMFont("fonts/font_12.fnt", "0/0");
		pTiLiLabel = Label::createWithTTF("0/0", _language_FontPath, 12);
		pTiLiLabel->enableOutline(Color4B::BLACK, 1);


		pTiLiLabel->setPosition(ccp(pTiLi_spr->getPosition().x + pTiLi_spr->getContentSize().width/2,
									 nTempOffsetY + 6 - padding * 2));
		pTiLiLabel->setGlobalZOrder(0);
		bgSprite->addChild(pTiLiLabel);
	}
		plevelLabel = CCLabelBMFont::create("255", UI_GAME_FONT_NUMBER);
		plevelLabel->setAnchorPoint(ccp(0.5,0));
		plevelLabel->setColor(ccColor3B::GREEN);
		plevelLabel->setPosition(ccp(117, nTempOffsetY +17));
		plevelLabel->setGlobalZOrder(0);	
		bgSprite->addChild(plevelLabel);
		// pRankLabel = Label::createWithBMFont("fonts/font_12.fnt", "0");
		pRankLabel = Label::createWithTTF("0/0", _language_FontPath, 12);
		pRankLabel->enableOutline(Color4B::BLACK, 1);
		pRankLabel->setAnchorPoint(ccp(0.5,0));
		pRankLabel->setColor(ccColor3B::GREEN);
		pRankLabel->setPosition(ccp(188, nTempOffsetY +17));
		pRankLabel->setGlobalZOrder(0);	
		bgSprite->addChild(pRankLabel);
	}
void KuiTopControlVN::upRoleInfo(float nMinVer, float nMaxVer, int nKind, char* str)
{
	float nTempScalX = 0;
	char nTempStr[64];
	switch (nKind)
	{
	case 0:
	{
		if (plife_spr)
		{
			nTempScalX = nMinVer / nMaxVer;
			if (nTempScalX > 1)
				nTempScalX = 1;
			if (nTempScalX < 0)
				nTempScalX = 0;
			plife_spr->setScaleX(nTempScalX);
		}
		if (plifeLabel)
		{
			t_sprintf(nTempStr, "%d/%d", (int)nMinVer, (int)nMaxVer);//,100*nTempScalX,"%%"
			plifeLabel->setString(nTempStr);
		}
	}
	break;
	case 1:
	{
		if (pNeiLi_spr)
		{
			nTempScalX = nMinVer / nMaxVer;
			if (nTempScalX > 1)
				nTempScalX = 1;
			if (nTempScalX < 0)
				nTempScalX = 0;
			pNeiLi_spr->setScaleX(nTempScalX);
		}
		if (pNeiLiLabel)
		{
			t_sprintf(nTempStr, "%d/%d", (int)nMinVer, (int)nMaxVer);//,100*nTempScalX,"%%"
			pNeiLiLabel->setString(nTempStr);
		}
	}
	break;
	case 2:
	{
		if (pTiLi_spr)
		{
			nTempScalX = nMinVer / nMaxVer;
			if (nTempScalX > 1)
				nTempScalX = 1;
			if (nTempScalX < 0)
				nTempScalX = 0;
			pTiLi_spr->setScaleX(nTempScalX);
		}
		if (pTiLiLabel)
		{
			t_sprintf(nTempStr, "%d/%d", (int)nMinVer, (int)nMaxVer);//,100*nTempScalX,"%%"
			pTiLiLabel->setString(nTempStr);
		}
	}
	break;
	case 3:
	{
		if (pExp_spr)
		{
			nTempScalX = nMinVer / nMaxVer;
			if (nTempScalX > 1)
				nTempScalX = 1;
			if (nTempScalX < 0)
				nTempScalX = 0;
			pExp_spr->setScaleX(nTempScalX);

			if (pExpLabel)
			{
				//t_sprintf(nTempStr, "%d/%%%0.0f", (int)nMinVer,100*nTempScalX);//%d
				t_sprintf(nTempStr, "%%%0.0f", 100 * nTempScalX);
				pExpLabel->setString(nTempStr);
			}
		}
	}
	break;
	case 4:
	{
		if (plevelLabel)
		{
			if(nMinVer > 0)
				t_sprintf(nTempStr, "%d", (int)nMinVer);//,100*nTempScalX,"%%"
			else
				t_sprintf(nTempStr, "%s", RANK_WORLD_ZERO);//fix by tuanln

			plevelLabel->setString(nTempStr);
		}
	}
	break;
	case 5:
	{
		if (pRankLabel)
		{
			if (nMinVer)
			{
				t_sprintf(nTempStr, "%d", (int)nMinVer);//,100*nTempScalX,"%%"
				pRankLabel->setString(nTempStr);
			}
		}
	}
	break;
	case 6:
	{
		if (pNameLabel)
		{
			t_sprintf(nTempStr, "%s", translate(U2V(str).c_str()).c_str());//,100*nTempScalX,"%%"
			pNameLabel->setString(nTempStr);
		}
	}
	break;
	case 7:
	{
		/*if (pPaiLabel)
		{
			if(nMinVer > 0)
				t_sprintf(nTempStr, "%d", (int)nMinVer);//,100*nTempScalX,"%%"
			else
				t_sprintf(nTempStr, "%s", RANK_WORLD_ZERO);//fix by tuanln

			pPaiLabel->setString(nTempStr);
		}*/
	}
	break;
	default:
	break;
	}
}
