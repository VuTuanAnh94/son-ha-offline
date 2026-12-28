#include "KloginVN.h"
#include <gamecore/KCore.h>
#include <gamecore/CoreShell.h>

#if (CC_TARGET_PLATFORM == CC_PLATFORM_ADNROID)
#include "jni/Java_org_cocos2dx_lib_Cocos2dxHelper.h"
#endif
#include <vn/gameui/Klogin_f_VN.h>
#include <gameui/KuiWarnInfo.h>
#include <vn/gameui/KuiSelPlayerVN.h>
#include <offline_db/SaveTransferBridge.h>
#include <cstdint>

extern iCoreShell* g_pCoreShell;
extern KImageStore2 m_ImageStore;
static bool g_loginInProgress = false;

CCScene* KloginVN::scene()
{
	// 'scene' is an autorelease object
	CCScene* scene = CCScene::create();

	// 'layer' is an autorelease object
	KloginVN* layer = KloginVN::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

bool KloginVN::init()
{
	if (!CCLayer::init())
	{
		return false;
	}
	_clientOperation = false;//设置客户端无操作
	//加载ref的模式
	_mapRefModel = GAME_MAP_REF_CLASS;
	KIniFile ver;
	if (ver.Load("\\Settings\\Ver\\Xfsverjx.ini"))
	{
		ver.GetInteger("CilentVer", "mapRefModel", GAME_MAP_REF_CLASS, &_mapRefModel);
		ver.Clear();
	}

	m_sprCount = 0;
	nTimeCount = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	//pWW        =NULL;
	animate = NULL;
	m_bIsPlayerInGame = false;
	setTouchEnabled(true);
	m_Status = LL_S_WAIT_INPUT_ACCOUNT;
	char nSprName[128] = { 0 };
	int nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\login\\btn_login.spr");
	g_StrLower(nSprName);
	CCMenuItemImage* pCancelItem = NULL;
	CCMenuItemImage* pLoginItem = NULL;
	CCTexture2D* Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Login)
	{
		char nSprFilePath[64] = { 0 };
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pLoginItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KloginVN::mianLoginCallback));
	}

	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\login\\btn_logout.spr");
	g_StrLower(nSprName);
	CCTexture2D* Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Cancel)
	{
		char nSprFilePath[64] = { 0 };
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pCancelItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KloginVN::mianCancelCallback));
	}

	Sprite* bgSprite = NULL;
	KIniFile loginInfo;
	char picPaht[256];
	int ImgType = 0;//0 为spr 1 为jpg
	ZeroMemory(picPaht, sizeof(picPaht));
	if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\登陆过程背景窗口.ini"))
	{
		loginInfo.GetString("Login", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login", "ImgType", 0, &ImgType);
		if (picPaht[0])
		{
			g_StrLower(picPaht);
			Texture2D* bgSpr = NULL;
			switch (ImgType)
			{
			case 0:
				bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_ALL);
				break;
			case 1:
				bgSpr = _getinidata.getpicPath(picPaht, TYPE_CONVER_ALL);
				break;
			default:
				break;
			}

			if (bgSpr)
				bgSprite = Sprite::createWithTexture(bgSpr);//登陆背景
			else
				bgSprite = Sprite::create("login_bg.png");//登陆背景
		}
		else
			bgSprite = Sprite::create("login_bg.png");//登陆背景

		//LOGO
		Sprite* logoSprite = NULL;
		ZeroMemory(picPaht, sizeof(picPaht));
		loginInfo.GetString("Login_Butterfly_2", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login_Butterfly_2", "ImgType", 0, &ImgType);

		if (picPaht[0])
		{
			g_StrLower(picPaht);
			Texture2D* bgSpr = NULL;
			switch (ImgType)
			{
			case 0:
				bgSpr = _getinidata.findinidata_new(picPaht, 0, &m_nWidth, &m_nHeight, &nFrams, TYPE_CONVER_ALL);
				break;
			case 1:
				bgSpr = _getinidata.getpicPath(picPaht, TYPE_CONVER_ALL);
				break;
			default:
				break;
			}

			if (bgSpr)
				logoSprite = Sprite::createWithTexture(bgSpr);

			if (logoSprite)
			{
				logoSprite = Sprite::createWithTexture(bgSpr);
				logoSprite->setAnchorPoint(Vec2(0, 0));
				logoSprite->setScale(0.8);
				logoSprite->setPosition(Vec2(origin.x + logoSprite->getContentSize().width, origin.y + visibleSize.height - logoSprite->getContentSize().height));
				this->addChild(logoSprite, 2, m_sprCount);
			}
		}
		loginInfo.Clear();
	}
	else
		bgSprite = Sprite::create("login_bg.png");//登陆背景


	if (bgSprite != nullptr)
	{
		bgSprite->setPosition(Vec2(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
		float winw = visibleSize.width;
		float winh = visibleSize.height;
		float spx = bgSprite->getTextureRect().getMaxX();
		float spy = bgSprite->getTextureRect().getMaxY();
		if (spx > 0.0f && spy > 0.0f)
		{
			bgSprite->setScaleX(winw / spx);
			bgSprite->setScaleY(winh / spy);
		}
		m_sprCount++;
		this->addChild(bgSprite, 0, m_sprCount);
	}
	else
	{
		auto fallbackBg = LayerColor::create(Color4B(20, 20, 30, 255));
		fallbackBg->setContentSize(visibleSize);
		this->addChild(fallbackBg, 0);
	}

	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr");
	g_StrLower(nSprName);
	Texture2D* bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (bgCur)
	{
		Sprite* ySprite = Sprite::createWithTexture(bgCur);
		ySprite->setPosition(ccp(visibleSize.width / 2 + origin.x - 100, visibleSize.height / 2 + origin.y));
		m_sprCount++;
		this->addChild(ySprite, 2, m_sprCount);
		char nySprFilePath[64] = { 0 };
		Animation* animation = Animation::create();
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		for (int i = 0; i < nFrams; i++)
		{
			t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, i);
			animation->addSpriteFrameWithSprName(nySprFilePath);
		}
		animation->setDelayPerUnit(0.10f);
		animation->setLoops(-1);
		animation->setRestoreOriginalFrame(TRUE);
		animate = Animate::create(animation);
		if (ySprite)
			ySprite->runAction(Sequence::create(animate, NULL, NULL));//CallFunc::create(this, callfunc_selector(Klogin::finish))
	}
	t_sprintf(nSprName, "%s", "\\ui\\login\\loginbox.spr");//"\\spr\\Ui3\\loginui\\longi_6_b.spr"
	g_StrLower(nSprName);
	nFrams = 0;
	CCTexture2D* Cur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	testSprite = NULL;
	if (Cur)
	{
		testSprite = CCSprite::createWithTexture(Cur);

		if (testSprite)
		{
			char nTempStr[64];
			ZeroMemory(nTempStr, sizeof(nTempStr));
			KIniFile accinfo;
			accinfo.Load(ACC_FILE_PATH, true);

			testSprite->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y - 50));
			m_sprCount++;
			this->addChild(testSprite, 2, m_sprCount);

			ui::Scale9Sprite* pAccBg = ui::Scale9Sprite::create();  //"boxgb.png"
			ui::EditBox* pAuiEditBox = ui::EditBox::create(CCSize(200, 24), pAccBg);
			const ccColor3B nfcolor = { 255,255,255 };
			if (pAuiEditBox)
			{

				pAuiEditBox->setFontName(_language_FontPath.c_str());
				pAuiEditBox->setFontColor(nfcolor);
				pAuiEditBox->setFontSize(16);
				pAuiEditBox->setMaxLength(30);
				pAuiEditBox->setPositionX(testSprite->getPositionX() + 25);
				pAuiEditBox->setPositionY(testSprite->getPositionY() + 38);
				accinfo.GetString("info", "acc", "", nTempStr, sizeof(nTempStr));
				pAuiEditBox->setText(nTempStr);
				this->addChild(pAuiEditBox, 2, 1000);
			}

			ui::Scale9Sprite* pPassBg = ui::Scale9Sprite::create(); //"boxgb.png"
			ui::EditBox* pPassEditBox = ui::EditBox::create(CCSize(200, 24), pPassBg);
			if (pPassEditBox)
			{
				//pEditBox->setContentSize()
				//pPassEditBox->setText("input your password");
				pPassEditBox->setFontName(_language_FontPath.c_str());
				pPassEditBox->setFontColor(nfcolor);
				pPassEditBox->setFontSize(16);
				pPassEditBox->setInputFlag(ui::EditBox::InputFlag::PASSWORD);
				pPassEditBox->setMaxLength(30);
				//pEditBox->setPosition(ccp(testSprite->getPositionX(), testSprite->getPositionX()));
				pPassEditBox->setPositionX(testSprite->getPositionX() + 25);
				pPassEditBox->setPositionY(testSprite->getPositionY());
				//m_sprCount++;
				accinfo.GetString("info", "pas", "", nTempStr, sizeof(nTempStr));
				pPassEditBox->setText(nTempStr);
				this->addChild(pPassEditBox, 2, 999);

				
			}
			accinfo.Clear();

			MenuVN* pMenu = NULL;
			if (Login && Cancel)
			{
				pLoginItem->setPositionX(testSprite->getPositionX() - 70);
				pLoginItem->setPositionY(testSprite->getPositionY() - 80);
				pCancelItem->setPositionX(testSprite->getPositionX() + 70);
				pCancelItem->setPositionY(testSprite->getPositionY() - 80);

				pMenu = MenuVN::create(pLoginItem, pCancelItem, NULL);
				pMenu->setPosition(CCPointMake(0, 0));//
				m_sprCount++;
				this->addChild(pMenu, 2, m_sprCount);
			}
		}
	}


	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	//t_sprintf(nSprName, "%s", "\\游戏资源\\logo.spr");//fix by tuanln logo game
	t_sprintf(nSprName, "%s", "\\spr\\ui3\\logo_vn.png");
	nSprInfo.nIsClear = true;  //???
	nSprInfo.nModel = true;  //
	//bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo, TYPE_CONVER_UTF2GBK);
	bgCur = _getinidata.getpicPath(nSprName);
	if (bgCur)
	{
		CCSprite* ySprite = CCSprite::createWithTexture(bgCur);
		ySprite->setScale(0.4);
		ySprite->setOpacity(200);
		ySprite->setPosition(ccp(origin.x + visibleSize.width - ySprite->getContentSize().width / 6 - 10, ySprite->getContentSize().height / 6 + origin.y + 5));
		m_sprCount++;
		this->addChild(ySprite, 2, m_sprCount);
	}

	nTestCount = 0;

	LabelTTF* exportLabel = LabelTTF::create("Xu岷 Save", _language_FontPath, 16);
	exportLabel->setColor(Color3B::YELLOW);
	CCMenuItemLabel* exportItem =
		CCMenuItemLabel::create(exportLabel, this,
			menu_selector(KloginVN::exportSaveCallback));
	exportItem->setPosition(origin.x + 70, origin.y + 25);

	LabelTTF* importLabel = LabelTTF::create("Nh岷璸 Save", _language_FontPath, 16);
	importLabel->setColor(Color3B::YELLOW);
	CCMenuItemLabel* importItem =
		CCMenuItemLabel::create(importLabel, this,
			menu_selector(KloginVN::importSaveCallback));
	importItem->setPosition(origin.x + 70, origin.y + 50);

	Menu* saveMenu = Menu::create(exportItem, importItem, NULL);
	saveMenu->setPosition(Vec2::ZERO);
	this->addChild(saveMenu, 5);

	this->scheduleUpdate();
	//this->setTouchMode(kCCTouchesOneByOne); //????????
	return true;
}


void KloginVN::mianCancelCallback(CCObject* pSender)
{
	if (nAcclient)
	{
		m_bIsClientConnecting = false;
		m_bIsPlayerInGame = false;
		nAcclient->Cleanup();
		nAcclient->setBreakTheead(true);

	}
	CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
}

void KloginVN::exportSaveCallback(CCObject* pSender)
{
	SaveTransferBridge::exportSave();
}

void KloginVN::importSaveCallback(CCObject* pSender)
{
	SaveTransferBridge::importSave();
}


void KloginVN::mianLoginCallback(CCObject* pSender)
{
	if (g_loginInProgress)
		return;
	g_loginInProgress = true;
	
	ui::EditBox* AccNode = (ui::EditBox*)this->getChildByTag(1000);
	ui::EditBox* PasNode = (ui::EditBox*)this->getChildByTag(999);
	std::string strAcc;
	std::string strPas;
	//ui::EditBox *pPassEditBox
	if (AccNode && PasNode)
	{
		strAcc = AccNode->getText();
		strPas = PasNode->getText();

		if (strAcc.length() > 16 || strAcc.length() <= 0 || strPas.length() > 16 || strPas.length() <= 0)
		{
			g_loginInProgress = false;
			char str[128] = { 0 };
			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_MIN"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
		//???????????????
		std::string strcheck = "check";
		strcheck += strAcc;
		strcheck += strPas;
		int count = 0, spaceNum = 0, chineseNum = 0, other = 0, letter = 0, xiaoxie = 0;

		//std::string strcheck= G2U(strcheck_.c_str());

		for (int i = 0; i < strcheck.length(); i++)
		{
			if (isdigit((unsigned char)strcheck[i]))           //是否为十进制数字
				count++;
			else if (isspace((unsigned char)strcheck[i]))//空格
				++spaceNum;
			else if (isupper((unsigned char)strcheck[i]))
            {
                //else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 部分手机是小写 例如 小米 三星
                ++letter;
                
            }
			else if (islower((unsigned char)strcheck[i]))
				//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 部分手机是大写 例如 小米 三星  
				++xiaoxie;
			//else if ((unsigned char)strcheck[i] > 0x80) //中文
			else if (strcheck[i] & 0x80)//if(strcheck[0]>=0x80)
				++chineseNum;    //中文
			else//其他得 特殊符号
				++other;
		}

		if (spaceNum > 0 || chineseNum > 0 || other > 0 )//|| letter > 0
		{//空格 中文 特殊字符 大写字母
			g_loginInProgress = false;
			char str[128] = { 0 };
			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_STRING"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			//this->addChild(KuiWarnInfo::ccMessageBox_new("含有非法字符,请检查姓名,密码\n不能含有中文,空格,大写字母和特殊符号!"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			//this->addChild(KuiWarnInfo::ccMessageBox_new("账号/密码 只能为小写字母！"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			return;
		}
	}
	else
	{
		g_loginInProgress = false;
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		
		//this->addChild(KuiWarnInfo::ccMessageBox_new("数据错误"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	KIniFile accinfo;
	if (accinfo.Load(ACC_FILE_PATH, true))
	{
		char nTempStr[64];
		t_sprintf(nTempStr, "%s", strAcc.c_str());
		accinfo.WriteString("info", "acc", nTempStr);

		t_sprintf(nTempStr, "%s", strPas.c_str());
		accinfo.WriteString("info", "pas", nTempStr);
		accinfo.WriteInteger("info", "map", m_ClientChoices.nMapidx);

		accinfo.Save(ACC_FILE_PATH);
		accinfo.Clear();
	}


	if (m_bIsClientConnecting && nAcclient)
	{
		if (m_ClientChoices.nServerRegionIndex <= 0)
		{
			g_loginInProgress = false;
			char str[128] = { 0 };
			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_SERVER"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			//this->addChild(KuiWarnInfo::ccMessageBox_new("请选择正确的服务器登录！"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}

		m_nNumRole = 0;                          //????????????0
		memset(&m_RoleList, 0, sizeof(m_RoleList));//??????嵥????
		ClearAccountPassword(true, true);        //??????????????

		BYTE Buff[sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE];
		RandMemSet(sizeof(Buff), (BYTE*)Buff);		// random memory for make a cipher
		char pszAccount[32] = { 0 };
		t_sprintf(pszAccount, "%s", strAcc.c_str());

        (*(PROTOCOL_MSG_TYPE*)Buff) = c2s_login; //c2s_login_fhgyrinhkmvnsheypo;
		KLoginAccountInfo* pInfo = (KLoginAccountInfo*)&Buff[PROTOCOL_MSG_SIZE];

		pInfo->Size = sizeof(KLoginAccountInfo);
		pInfo->Param = LOGIN_A_LOGIN | LOGIN_R_REQUEST;
		strncpy(pInfo->Account, pszAccount, sizeof(pInfo->Account));

		pInfo->Account[sizeof(pInfo->Account) - 1] = '\0';
		//KSG_PASSWORD pcPassword;
		KSG_StringToMD5String(pInfo->Password.szPassword, strPas.c_str());
		//pInfo->Password      = pcPassword;
		pInfo->nSelSererIdx = m_ClientChoices.nServerRegionIndex;//KUiSelServer::GetCurServer();
		pInfo->nEnterMapIdx = m_ClientChoices.nMapidx;
        pInfo->ProtocolVersion = KPROTOCOL_VERSION;       //  ????Э??汾?????У????????
		
		if (pInfo->ProtocolVersion!=KPROTOCOL_VERSION)
		{
			char str[128] = { 0 };
			t_sprintf(str, "Debug log %d %d", pInfo->ProtocolVersion, KPROTOCOL_VERSION);
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		}
		
		
		m_Status = LL_S_ACCOUNT_CONFIRMING; //  ?????????????
        CCLOG("pszAccount 441: %s", pszAccount);
		SetAccountPassword(pszAccount, &pInfo->Password);
		// if (!nAcclient->SendMsg(Buff, sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE))
		if (!nAcclient->SendPackToServer(Buff, sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE))  //sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE
		{
			g_loginInProgress = false;
			if (nAcclient)
			{
				nAcclient->Cleanup();
				nAcclient->setBreakTheead(true);
				m_bIsClientConnecting = false;
			}
            CCLOG("LOAD SCENE Klogin_f_VN 451");
			CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
		}
        //CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
	}
	
	
}


void KloginVN::loadSuccess() {
	g_loginInProgress = false;
	CCDirector::sharedDirector()->replaceScene(KuiSelPlayerVN::scene());
}
