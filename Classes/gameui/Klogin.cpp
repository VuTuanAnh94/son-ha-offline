#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../gameui/Uiglobaldata.h"
#include "Klogin.h"
#include "Klogin_f.h"
#include "KSelPlayer.h"
#include "KuiSelPlayer_new.h"
#include "../engine/CXmlStream.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
//#include "../gameui/PopupLayer.h"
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
#include "../gamecore/KSubWorldSet.h"
#include "../gamescene/KUpdateLayer.h"
#include "../gameui/KuiWarnInfo.h"
#include "../gameui/KuiShowSprite.h"
#include "vn/gameui/KuiWarnInfoVN.h"

#ifndef WIN32
#include <ctype.h>
#endif
extern iCoreShell*	g_pCoreShell; //??????
extern KImageStore2 m_ImageStore; //??????
//extern KPakList     g_pPakList;
//extern KPakList * g_pPakList;
#include <list>
USING_NS_CC;

void CcharToDouble(const char* ch, double& res)
{
	sscanf(ch,"%lf",&res);
}

CCScene* Klogin::scene()
{
	// 'scene' is an autorelease object
	CCScene *scene = CCScene::create();

	// 'layer' is an autorelease object
	Klogin *layer = Klogin::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

// on "init" you need to initialize your instance
bool Klogin::init()
{
	//////////////////////////////
	// 1. super init first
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
		ver.GetInteger("CilentVer","mapRefModel",GAME_MAP_REF_CLASS, &_mapRefModel);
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
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\okbtn\\loginui_6_ok.spr");
	g_StrLower(nSprName);
	CCMenuItemImage *pCancelItem = NULL;
	CCMenuItemImage *pLoginItem = NULL;
	CCTexture2D *Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Login)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pLoginItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(Klogin::mianLoginCallback));
		pLoginItem->setPosition(ccp(origin.x + visibleSize.width - pLoginItem->getContentSize().width / 2 - 200,
			origin.y + pLoginItem->getContentSize().height / 2 + 20));//??????
	}

	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\okbtn\\loginui_6_cancel.spr");
	g_StrLower(nSprName);
	CCTexture2D *Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Cancel)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pCancelItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(Klogin::mianCancelCallback));
		pCancelItem->setPosition(ccp(origin.x + visibleSize.width - pCancelItem->getContentSize().width / 2,
			origin.y + pCancelItem->getContentSize().height / 2 + 20));//??????
	}

	//const char * strTiele = CXmlStream::GetStringByKeyFromFile("string.xml","title"); //Resources ???????????,????????????????????

	int nCount = 0;
	char nTitLeInfo[128];
	//__String* msg = __String::createWithFormat("%s\n %.4f,%.4f \n %.4f,%.4f","最新jx1手游端,真正的口袋版",origin.x,origin.y,visibleSize.width,visibleSize.height);

	//GLfloat linewidthRange[2] = {0.0f,0.0f};
	//glGetFloati_v(GL_ALIASED_LINE_WIDTH_RANGE,0, linewidthRange);//支持的最大行宽在linewidthRange [1]中。
	t_sprintf(nTitLeInfo,"%s\n %.2f/%.2f/%.2f \n %.2f/%.2f",translate(strCoreInfo["Version_Test"].c_str()).c_str(), origin.x, origin.y, __scaleFactor, visibleSize.width, visibleSize.height);
	pMainLabel = Label::createWithTTF(translate(nTitLeInfo).c_str(), _language_FontPath,16);
	//t_sprintf(nTitLeInfo,"%s\n %.2f/%.2f/%.2f \n %.2f/%.2f","最新jx1手游端,真正的口袋版", origin.x, origin.y, __scaleFactor, visibleSize.width, visibleSize.height);
	//pMainLabel = Label::createWithTTF(G2U(nTitLeInfo).c_str(), _language_FontPath,16);
    pMainLabel->enableOutline(Color4B::BLACK,2);
	pMainLabel->setPosition(Vec2(origin.x + visibleSize.width/2,origin.y + visibleSize.height - pMainLabel->getContentSize().height/2-10));
	this->addChild(pMainLabel, 1);

	Sprite *bgSprite = NULL;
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
			Texture2D *bgSpr = NULL;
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
				bgSprite = Sprite::create("longin_bg.png");//登陆背景
		}
		else
			bgSprite = Sprite::create("longin_bg.png");//登陆背景

		//LOGO
		Sprite *logoSprite = NULL;
		ZeroMemory(picPaht, sizeof(picPaht));
		loginInfo.GetString("Login_Butterfly_2", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login_Butterfly_2", "ImgType", 0, &ImgType);

		if (picPaht[0])
		{
			g_StrLower(picPaht);
			Texture2D *bgSpr = NULL;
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
		bgSprite = Sprite::create("longin_bg.png");//登陆背景


	bgSprite->setPosition(Vec2(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));
	float winw = visibleSize.width;
	float winh = visibleSize.height;
	float spx  = bgSprite->getTextureRect().getMaxX();
	float spy  = bgSprite->getTextureRect().getMaxY();
	bgSprite->setScaleX(winw/spx);
	bgSprite->setScaleY(winh/spy);
	m_sprCount++;
	this->addChild(bgSprite,0,m_sprCount);
	
		t_sprintf(nSprName, "%s","\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr");
		g_StrLower(nSprName);
		Texture2D *bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
		if  (bgCur)
		{		
		Sprite *ySprite=Sprite::createWithTexture(bgCur);
		ySprite->setPosition(ccp(visibleSize.width/2 + origin.x-100, visibleSize.height/2 + origin.y));
		m_sprCount++;
		this->addChild(ySprite,2,m_sprCount);
		char nySprFilePath[64]={0};
		Animation*animation = Animation::create();
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		for (int i=0;i<nFrams;i++)
		{   
			t_sprintf(nySprFilePath,"%u-%d",nFielpahtdwid,i);  
			animation->addSpriteFrameWithSprName(nySprFilePath);
		}
		animation->setDelayPerUnit(0.10f);
		animation->setLoops(-1);
		animation->setRestoreOriginalFrame(TRUE);
		animate = Animate::create(animation);
		if (ySprite)
			ySprite->runAction(Sequence::create(animate,NULL,NULL));//CallFunc::create(this, callfunc_selector(Klogin::finish))
		}
		t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\登陆界面_6_边框.spr");//"\\spr\\Ui3\\loginui\\longi_6_b.spr"
		g_StrLower(nSprName);
		nFrams=0;
		CCTexture2D *Cur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
		testSprite = NULL;
		if (Cur)
		{ 
			testSprite=CCSprite::createWithTexture(Cur);

			if (testSprite)
			{
			char nTempStr[64];
			ZeroMemory(nTempStr,sizeof(nTempStr));
			KIniFile accinfo;
			accinfo.Load(ACC_FILE_PATH,true);
			 
			testSprite->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y-50));
			m_sprCount++;
			this->addChild(testSprite,2,m_sprCount);

			ui::Scale9Sprite *pAccBg = ui::Scale9Sprite::create();  //"boxgb.png"
			ui::EditBox *pAuiEditBox = ui::EditBox::create(CCSize(200,24),pAccBg);
			const ccColor3B nfcolor ={255,255,255};
			if (pAuiEditBox)
			{

				pAuiEditBox->setFontName(_language_FontPath.c_str());
				pAuiEditBox->setFontColor(nfcolor);
				pAuiEditBox->setFontSize(16);
				pAuiEditBox->setMaxLength(8);
				pAuiEditBox->setPositionX(testSprite->getPositionX()+20);
				pAuiEditBox->setPositionY(testSprite->getPositionY()+38);
				accinfo.GetString("info","acc","",nTempStr,sizeof(nTempStr));
				pAuiEditBox->setText(nTempStr);
				this->addChild(pAuiEditBox,2,1000);
			}
		
			ui::Scale9Sprite *pPassBg = ui::Scale9Sprite::create(); //"boxgb.png"
			ui::EditBox *pPassEditBox = ui::EditBox::create(CCSize(200,24),pPassBg);
			if (pPassEditBox)
			{
				//pEditBox->setContentSize()
				//pPassEditBox->setText("input your password");
				pPassEditBox->setFontName(_language_FontPath.c_str());
				pPassEditBox->setFontColor(nfcolor);
				pPassEditBox->setFontSize(16);
				pPassEditBox->setInputFlag(ui::EditBox::InputFlag::PASSWORD);
				pPassEditBox->setMaxLength(16);
				//pEditBox->setPosition(ccp(testSprite->getPositionX(), testSprite->getPositionX()));
				pPassEditBox->setPositionX(testSprite->getPositionX()+20);
				pPassEditBox->setPositionY(testSprite->getPositionY());
				//m_sprCount++;
				accinfo.GetString("info","pas","",nTempStr,sizeof(nTempStr));
				pPassEditBox->setText(nTempStr);
				this->addChild(pPassEditBox,2,999);
			}
			accinfo.Clear();

			CCMenu* pMenu=NULL;
			if (Login && Cancel)
			{
				pLoginItem->setPositionX(testSprite->getPositionX()-75);
				pLoginItem->setPositionY(testSprite->getPositionY()-80); //?????
				pCancelItem->setPositionX(testSprite->getPositionX()+75);//????
				pCancelItem->setPositionY(testSprite->getPositionY()-80);

				pMenu = CCMenu::create(pLoginItem,pCancelItem,NULL);
				pMenu->setPosition(CCPointMake(0,0));//
				m_sprCount ++;
				this->addChild(pMenu,2,m_sprCount);
			}
			}
		}


		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo,sizeof(nSprInfo));
		t_sprintf(nSprName, "%s", "\\游戏资源\\logo.spr");
		nSprInfo.nIsClear =true;  //???
		nSprInfo.nModel   =true;  //
		bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo,TYPE_CONVER_UTF2GBK);
		if  (bgCur)
		{
			CCSprite *ySprite=CCSprite::createWithTexture(bgCur);
			ySprite->setScale(0.2);
			ySprite->setOpacity(200);
			ySprite->setPosition(ccp(origin.x+visibleSize.width-ySprite->getContentSize().width/6-10,ySprite->getContentSize().height/6+origin.y+5));
			m_sprCount++;
			this->addChild(ySprite,2,m_sprCount);
		}

	nTestCount = 0;

	this->scheduleUpdate();
	//this->setTouchMode(kCCTouchesOneByOne); //????????
	return true;
}


void Klogin::closeShowSpritePad(CCNode *_node)
{
}

void Klogin::mianCancelCallback(CCObject* pSender)
{
	if (nAcclient)
	{
		m_bIsClientConnecting=false;
		m_bIsPlayerInGame =false;
		nAcclient->Cleanup();
		nAcclient->setBreakTheead(true);
		
	}
	CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
}

void Klogin::mianLoginCallback(CCObject* pSender)
{
	ui::EditBox * AccNode =  (ui::EditBox *)this->getChildByTag(1000);
	ui::EditBox * PasNode =  (ui::EditBox *)this->getChildByTag(999);
	std::string strAcc;
	std::string strPas;

	char str[128] = { 0 };

	//ui::EditBox *pPassEditBox
	if (AccNode && PasNode)
	{
		strAcc = AccNode->getText();
		strPas = PasNode->getText();

		if (strAcc.length()>16 || strAcc.length()<=0 || strPas.length()>16 || strPas.length()<=0)
		{
		t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_MIN"].c_str()).c_str());
		    this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		    //this->addChild(KuiWarnInfo::ccMessageBox_new("账号/密码 必须在1-16位以内"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			return;
		}
		//???????????????
		std::string strcheck="check";
		strcheck +=strAcc;
		strcheck +=strPas;
		int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0;

		//std::string strcheck= G2U(strcheck_.c_str());

		for (int i = 0; i < strcheck.length(); i++)
		{
			if (isdigit((unsigned char)strcheck[i]))           //是否为十进制数字
				count++;
			else if (isspace((unsigned char)strcheck[i]))//空格
				++spaceNum;
			else if (isupper((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 部分手机是小写 例如 小米 三星  
				++letter;
			else if (islower((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 部分手机是大写 例如 小米 三星  
				++xiaoxie;
			//else if ((unsigned char)strcheck[i] > 0x80) //中文
			else if(strcheck[i]&0x80)//if(strcheck[0]>=0x80)
				++chineseNum;    //中文
			else//其他得 特殊符号
				++other;
		}

		if (spaceNum>0 || chineseNum >0 || other>0 || letter>0)
		{//空格 中文 特殊字符 大写字母
			//this->addChild(KuiWarnInfo::ccMessageBox_new("含有非法字符,请检查姓名,密码\n不能含有中文,空格,大写字母和特殊符号!"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_STRING"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			//this->addChild(KuiWarnInfo::ccMessageBox_new("账号/密码 只能为小写字母！"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			return;
		} 
	}
	else
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		//this->addChild(KuiWarnInfo::ccMessageBox_new("数据错误"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}

	KIniFile accinfo;
	if (accinfo.Load(ACC_FILE_PATH,true))
	{
		char nTempStr[64];
		t_sprintf(nTempStr, "%s", strAcc.c_str());
		accinfo.WriteString("info","acc",nTempStr);

		t_sprintf(nTempStr, "%s", strPas.c_str());
		accinfo.WriteString("info","pas",nTempStr);
		accinfo.WriteInteger("info", "map", m_ClientChoices.nMapidx);

		accinfo.Save(ACC_FILE_PATH);
		accinfo.Clear();
	}

	if (m_bIsClientConnecting && nAcclient)
	{
		if  (m_ClientChoices.nServerRegionIndex<=0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_SERVER"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
//			this->addChild(KuiWarnInfo::ccMessageBox_new("请选择正确的服务器登录！"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			return;
		}

		m_nNumRole = 0;                          //????????????0
		memset(&m_RoleList,0,sizeof(m_RoleList));//???????????
		ClearAccountPassword(true, true);        //??????????????
		
		BYTE Buff[sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE];
		RandMemSet(sizeof(Buff),(BYTE*)Buff);		// random memory for make a cipher
		char pszAccount[32]={0};
		t_sprintf(pszAccount, "%s", strAcc.c_str());

        (*(PROTOCOL_MSG_TYPE*)Buff) = c2s_login;//c2s_login_fhgyrinhkmvnsheypo;
		KLoginAccountInfo* pInfo = (KLoginAccountInfo*)&Buff[PROTOCOL_MSG_SIZE];

		pInfo->Size  = sizeof(KLoginAccountInfo);
		pInfo->Param = LOGIN_A_LOGIN | LOGIN_R_REQUEST;
		strncpy(pInfo->Account,pszAccount,sizeof(pInfo->Account));
		
		pInfo->Account[sizeof(pInfo->Account) - 1] = '\0';
		//KSG_PASSWORD pcPassword;
		KSG_StringToMD5String(pInfo->Password.szPassword,strPas.c_str());
		//pInfo->Password      = pcPassword;
		pInfo->nSelSererIdx    = m_ClientChoices.nServerRegionIndex;//KUiSelServer::GetCurServer();
		pInfo->nEnterMapIdx    = m_ClientChoices.nMapidx;
		pInfo->ProtocolVersion = KPROTOCOL_VERSION;       //  ????Э??汾?????У????????
		m_Status               = LL_S_ACCOUNT_CONFIRMING; //  ?????????????
        CCLOG("pszAccount 489: %s", pszAccount);
        CCLOG("Password 489: %s", &pInfo->Password);
		SetAccountPassword(pszAccount, &pInfo->Password);
	   // if (!nAcclient->SendMsg(Buff, sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE))
		if (!nAcclient->SendPackToServer(Buff,sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE))  //sizeof(KLoginAccountInfo) + PROTOCOL_MSG_SIZE
		{
			if (nAcclient)
			{
				nAcclient->Cleanup();
				nAcclient->setBreakTheead(true);
				m_bIsClientConnecting=false;
			}
			CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
		}
	}
}

void Klogin::mianSkillCallback(CCObject* pSender)
{

}

void Klogin::loadSuccess()
{
	//this->removeAllChildren();

	//CCScene *loginSuccessScene = KSelPlayer::scene();
	//CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.1f, loginSuccessScene));
	CCDirector::sharedDirector()->replaceScene(KuiSelPlayer_new::scene());
	//CCDirector::sharedDirector()->pushScene(loginSuccessScene);
}

//????????麯?? ??????????
void Klogin::update(float delta)
{
	if  (m_Status == LL_S_ROLE_LIST_READY)
	{
		m_Status = LL_S_IDLE;
		//CCDirector::sharedDirector()->replaceScene(KSelPlayer::scene());
		//CCDirector::sharedDirector()->replaceScene(KuiSelPlayer_new::scene());
		loadSuccess();
		return;
	} 
    size_t nSize;
	const char* pBuffer = NULL;
	if (m_bIsClientConnecting)
	{ //????????
		while (true)
		{
			if (!nAcclient)
				break;

			pBuffer = (const char*)nAcclient->GetPackFromServer(nSize);

			if (!(pBuffer && nSize))
				break;

			PROTOCOL_MSG_TYPE*	pMsg = (PROTOCOL_MSG_TYPE*)pBuffer;
			PROTOCOL_MSG_TYPE	Msg  = *pMsg;  //Э???			

			//CCAssert(Msg > s2c_multiserverbegin || Msg < s2c_end,"");
			if  (Msg == s2c_login || Msg == s2c_roleserver_getrolelist_result ||Msg == s2c_notifypl_ayerlogin_hfkqotivbhd || Msg == s2c_rolenewdelresponse)
			     AcceptNetMsg(pMsg);
//			if (m_MsgTargetObjs[Msg])
	//		   (m_MsgTargetObjs[Msg])->AcceptNetMsg(pMsg);  //???????緢?????????
		}
	}
	int newX = 0;
	int newY = 0;
	//?ж????????????????
    //CCPoint nCurPoint= joystick->getDirection();
	//float n = joystick->getAngleSigned();
	/*char nPiontInfo[64]={0};
	t_sprintf(nPiontInfo,"%f",n);
	pMainLabel->setString(nPiontInfo);
    */
	switch(newY)
	{
	case 1:
		break;
	case  2:
		break;
	case 3:
		break;
	case 4:
		break;
	default:
		break;
	}
}


void Klogin::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	/*nTestCount ++;
	char nPiontInfo[64]={0};
	t_sprintf(nPiontInfo,"%d",nTestCount);
	pMainLabel->setString(nPiontInfo);*/
	//???????С
	//CCSize mysize      = CCDirector::sharedDirector()->getVisibleSize();
	//CCPoint origin     = CCDirector::sharedDirector()->getVisibleOrigin();
	//??
	//?????
	/*ccPointSize(1);
	ccDrawColor4B(255, 25, 200, 250);
	ccDrawSolidRect(ccp(origin.x, origin.y), ccp(origin.x+mysize.width, origin.y+mysize.height), ccc4f(0, 0, 0, 0.5f));
	*/
	/*for (int i=0;i<=mysize.width;i++)
		for(int j=0;j<=mysize.height;j++)
		{
			CCPoint nPos;
			nPos.x = i;
			nPos.y = j;
            ccDrawPoint(nPos);
		}*/
/*
	//?????
	ccPointSize(30);
	ccDrawColor4B(255, 0, 0, 100);
	CCPoint Pointarray[] = {ccp(200, 150), ccp(200, 200), ccp(280, 150), ccp(280, 200)};
	ccDrawPoints(Pointarray, 4);


	//???
	glLineWidth(3);
	ccDrawColor4B(255, 255, 255, 130);
	ccDrawLine(ccp(10, 300), ccp(200, 300) );


	//?
	glLineWidth(3);
	ccDrawColor4B(255, 255, 100, 190);
	ccDrawCircle(ccp(50, 250), 40, 3.14/2, 360, true, 1, 0.5);
	*/

	//????
	//????
/*	glLineWidth(5);
	ccDrawColor4B(24, 25, 200, 140);
	//ccDrawRect(ccp(10, 150), ccp(110, 200));
	//???
	ccDrawSolidRect(ccp(origin.x, origin.y), ccp(origin.x+mysize.width, origin.y+mysize.height), ccc4f(0, 0, 0, 0.5f));
*/
/*
	//?????
	//????
	glLineWidth(10);
	ccDrawColor4B(240, 225, 100, 130);
	CCPoint Polyarray[] = {ccp(20, 20), ccp(50, 0), ccp(250, 100), ccp(300, 100), ccp(250, 50)};
	ccDrawPoly(Polyarray, 5, 1); 

	//???
	CCPoint Polyarray2[] = {ccp(250,30), ccp(280,300), ccp(450,0), ccp(410,130), ccp(420,50)};
	ccDrawSolidPoly(Polyarray2, 5, ccc4f(142, 245, 70, 0.3f)); 

	
	//??????????
	//???
	glLineWidth(5);
	ccDrawColor4B(100, 100, 100, 255);
	ccDrawQuadBezier(ccp(0,320), ccp(160,100), ccp(480,320), 100); 

	//????
	glLineWidth(5);
	ccDrawColor4B(200, 200, 200, 255);
	ccDrawCubicBezier(ccp(0,0), ccp(160,300), ccp(320,20), ccp(480,320), 100);*/
}
//
bool Klogin::isFileExist(const char* pFileName)
{
	if( !pFileName ) return false;
	//strFilePathName is :/data/data/ + package name
	std::string filePath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();
	
	filePath += pFileName;

	FILE *fp = fopen(filePath.c_str(),"r");
	if(fp)
	{
		fclose(fp);
		fp=NULL;
		return true;
	}
	return false;
}

void Klogin::copyData(const char* pFileName)
{
	std::string strPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(pFileName);
	ssize_t len = 0;
	unsigned char * data = NULL;
	data = CCFileUtils::sharedFileUtils()->getFileData(strPath.c_str(),"r",&len);
	std::string destPath = CCFileUtils::sharedFileUtils()->getWritablePath();//getWriteablePath();
	destPath += pFileName;
	FILE *fp = fopen(destPath.c_str(),"w+");
	fwrite(data,sizeof(unsigned char),len,fp);
	fclose(fp);
	fp=NULL;
	delete [] data;
	data = NULL;
}

void Klogin::finish()
{
   if (!nisgetinfo)
	  mExit(NULL);
}
/*
void Klogin::onEnter()
{

}

void Klogin::onExit()
{

}
//????? ?? ???????
void Klogin::onEnterTransitionDidFinish()
{

}*/

bool Klogin::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	return true;
}
void Klogin::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{

}

void Klogin::onTouchCancelled(CCTouch *pTouch, CCEvent *pEvent)
{

}
// default implements are used to call script callback if exist
void Klogin::onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{

}
void Klogin::onTouchesMoved(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{

}

void Klogin::onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{

}
void Klogin::onTouchesCancelled(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{

}

void Klogin::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{//convertTouchToNodeSpace
   /*CCPoint touchLocation = convertTouchToNodeSpace(pTouch);
   if(CCRect::CCRectContainsPoint(getRect(pSprite), touchLocation))
	{
	   printf("?????????!\n");
	}*/
}

void Klogin::AcceptNetMsg(void* pMsgData) //?????????????
{
	if (pMsgData == NULL)  //???????? ????
		return;
	//ccMessageBox_new("??????","GetPackFromServer");
	switch(m_Status)       //????????????????
	{
	case LL_S_ACCOUNT_CONFIRMING:  //??????
		ProcessAccountLoginResponse((KLoginStructHead*) (((char*)pMsgData) + PROTOCOL_MSG_SIZE));
		break;
	case LL_S_WAIT_ROLE_LIST:      //?????????
		ProcessRoleListResponse((TProcessData*)pMsgData);   //????Э???????
		break;
	case LL_S_CREATING_ROLE:       //???????
		//ProcessCreateRoleResponse((tagNewDelRoleResponse*)pMsgData); //???????
		break;
	case LL_S_DELETING_ROLE:       //??????
		//ProcessDeleteRoleResponse((tagNewDelRoleResponse*)pMsgData);
		break;
	case LL_S_WAIT_TO_DEL:         //??????
		//ProcessGetRoleResponse((tagNotifyPlayerLogin*)pMsgData);
		break;
	case LL_S_WAIT_TO_LOGIN_GAMESERVER:  //??????????????
		//ProcessToLoginGameServResponse((tagNotifyPlayerLogin*)pMsgData); //????????????????????
		break;
	}
}

void Klogin::SetAccountPassword(const char* pszAccount, const KSG_PASSWORD* pcPassword)
{
	int i;
	if (pszAccount)
	{
		strncpy(m_ClientChoices.Account, pszAccount, sizeof(m_ClientChoices.Account));
		for (i = 0; i < 32; ++i)
			m_ClientChoices.Account[i] = ~m_ClientChoices.Account[i];
	}

	if (pcPassword)
	{
		m_ClientChoices.Password = *pcPassword;
		for (i = 0; i < KSG_PASSWORD_MAX_SIZE; ++i)
			m_ClientChoices.Password.szPassword[i] = ~m_ClientChoices.Password.szPassword[i];
	}
}

void Klogin::GetAccountPassword(char* pszAccount, KSG_PASSWORD* pPassword)
{
	int i;
	if (pszAccount)
	{
		memcpy(pszAccount, m_ClientChoices.Account, sizeof(m_ClientChoices.Account));
		for (i = 0; i < 32; ++i)
			pszAccount[i] = ~pszAccount[i];
	}
	if (pPassword)
	{
		*pPassword = m_ClientChoices.Password;
		for (i = 0; i < KSG_PASSWORD_MAX_SIZE; ++i)
			pPassword->szPassword[i] = ~pPassword->szPassword[i];
	}
}

void Klogin::ClearAccountPassword(bool bAccount, bool bPassword)
{
	if (bAccount)
		memset(m_ClientChoices.Account, 0xff, sizeof(m_ClientChoices.Account));
	if (bPassword)
		memset(&m_ClientChoices.Password, 0xff, sizeof(m_ClientChoices.Password));
}


void Klogin::updateExitCountdown(float dt) {
    m_nExitCountdown--;
    if (m_nExitCountdown <= 0) {
        CCDirector::sharedDirector()->end();
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
        exit(0);
#endif
    }
}

void Klogin::ProcessAccountLoginResponse(KLoginStructHead* pResponse)
{
	//_ASSERT(m_Status == LL_S_ACCOUNT_CONFIRMING && pResponse != NULL);
	
	int nResult = ((pResponse->Param) & ~LOGIN_ACTION_FILTER);//fix version update 
	if (nResult == LOGIN_R_INVALID_PROTOCOLVERSION)
	{
		m_Result = LL_R_INVALID_PROTOCOLVERSION;
		m_Status = LL_S_IDLE;
		
		KLoginAccountInfo* pInfo = (KLoginAccountInfo*)pResponse;

		if (pInfo->ProtocolVersion != KPROTOCOL_VERSION)
		{
			char nTempChar[128];
			t_sprintf(nTempChar, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
			
			MessageBox(nTempChar, "Canh Bao");
			m_nExitCountdown = 2;
			CCDirector::sharedDirector()->getScheduler()->scheduleSelector(
				schedule_selector(Klogin::updateExitCountdown),
				this, 
				1.0f, 
				false
			);
		}
	}
	else
	{
		char str[128] = { 0 };
		int login_a_login = LOGIN_A_LOGIN;
		int login_a_result = (pResponse->Param & LOGIN_ACTION_FILTER);
		if ((login_a_result == login_a_login) &&	//???????????
			pResponse->Size >= sizeof(KLoginAccountInfo))				//??????????С?????
		{
			KLoginAccountInfo* pInfo = (KLoginAccountInfo*)pResponse;
			char	szAccount[32]={0};
			KSG_PASSWORD Password;
			GetAccountPassword(szAccount, &Password); 
			//if (strcmp(pInfo->Account,  szAccount)  == 0 && strcmp(pInfo->Password.szPassword, Password.szPassword) == 0)
			if (g_StrCmp(pInfo->Account, szAccount) && g_StrCmp(pInfo->Password.szPassword, Password.szPassword))
			{
				KIniFile nBVer;
				double mBver,mBishopver;
				if (!nBVer.Load("\\Settings\\Ver\\Xfsverjx.ini"))
				{ 
					isthisVer = false;
					m_Result = LL_R_INVALID_PROTOCOLVERSION; 
					//ReturnToIdle();//
					nBVer.Clear();
					t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
					this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					
					m_nExitCountdown = 2;
					CCDirector::sharedDirector()->getScheduler()->scheduleSelector(
						schedule_selector(Klogin::updateExitCountdown),
						this, 
						1.0f, 
						false
					);
					
					return;
				}
				nBVer.GetDouble("CilentVer","ver",0.1,&mBver);  //???????汾?? GetDouble
				CcharToDouble(pInfo->nBishopver,mBishopver)	;  //bishiop????????汾
										
				if  (pInfo->nSelSererIdx<=0)
				{//???з??????????????
				  if (mBishopver!=mBver)
					isthisVer = false;
				  else
					isthisVer = true;
				}
				else
				{
				  if (m_ClientChoices.nServerRegionIndex==pInfo->nSelSererIdx)
				  {//?????????????????
					  if (mBishopver!=mBver)
						  isthisVer = false;
					  else
						  isthisVer = true;
				  }
				  else //????????? ??????
					  isthisVer = true;
				}
				//------------?????--------------
				if (pInfo->nForbitopennum)
				{
				}
				nBVer.Clear();
				//???????????
				if (pInfo->ProtocolVersion!=KPROTOCOL_VERSION)
				{
					t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
					this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);

					m_nExitCountdown = 2;
					CCDirector::sharedDirector()->getScheduler()->scheduleSelector(
						schedule_selector(Klogin::updateExitCountdown),
						this, 
						1.0f, 
						false
					);

					m_Result = LL_R_INVALID_PROTOCOLVERSION;  //版本问题
					return;
				}
				//----------------------------------
				int nResult = ((pResponse->Param) & ~LOGIN_ACTION_FILTER);
				if (nResult == LOGIN_R_SUCCESS)
				{
					//g_NetConnectAgent.UpdateClientRequestTime(false);
					m_Status = LL_S_WAIT_ROLE_LIST;			  //????????????
					//m_Result = LL_R_ACCOUNT_CONFIRM_SUCCESS;  //???
					m_LeftTime = pInfo->nLeftTime;
					m_VipType = pInfo->nVipType;
					m_ExtPiont = pInfo->nExtPiont;
					this->addChild(KuiWarnInfo::ccMessageBox_new("Dang lay thong tin nhan vat"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
				}
				else
				{
					LOGIN_LOGIC_RESULT_INFO eResult = LL_R_NOTHING;
					switch(nResult)
					{
					case LOGIN_R_ACCOUNT_OR_PASSWORD_ERROR:
						m_Status = LL_S_WAIT_INPUT_ACCOUNT;
						t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_ACCOUNT"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					//	this->addChild(KuiWarnInfo::ccMessageBox_new("账号密码错误....","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						break;
					case LOGIN_R_ACCOUNT_EXIST:
						t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_NO_ACCOUNT"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					//	this->addChild(KuiWarnInfo::ccMessageBox_new("账号不存在","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						m_Status = LL_S_WAIT_INPUT_ACCOUNT;
						break;
					case LOGIN_R_FREEZE:
						t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_FREEZE"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
	//					this->addChild(KuiWarnInfo::ccMessageBox_new("账号被冻结","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						m_Status = LL_S_WAIT_INPUT_ACCOUNT;
						break;
					case LOGIN_R_INVALID_PROTOCOLVERSION:
							t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					//	this->addChild(KuiWarnInfo::ccMessageBox_new("无效的版本","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						break;
					case LOGIN_R_FAILED:
						t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_FAIL"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						//this->addChild(KuiWarnInfo::ccMessageBox_new("登录失败","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						break;
					case LOGIN_R_TIMEOUT:
						t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_TIMEOUT"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						//this->addChild(KuiWarnInfo::ccMessageBox_new("登录超时","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						m_Status = LL_S_WAIT_INPUT_ACCOUNT;
						break;
					case LOGIN_R_NO_IN_PROGRESS:
							t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_NO_IN_PROGRESS"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						//this->addChild(KuiWarnInfo::ccMessageBox_new("本服务器为收费服务,非VIP禁止进入！", "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
						m_Status = LL_S_WAIT_INPUT_ACCOUNT;
						break;
					case LOGIN_R_VALID:
						t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_INVALID_IP"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					//	this->addChild(KuiWarnInfo::ccMessageBox_new("账号IP被冻结！", "提示"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
						m_Status = LL_S_WAIT_INPUT_ACCOUNT;
						break;		
					default:
						t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_FAIL"].c_str()).c_str());
						this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						//this->addChild(KuiWarnInfo::ccMessageBox_new("其他问题,禁止进入","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
						break;
					}

					if (m_Status != LL_S_WAIT_INPUT_ACCOUNT)
					{//???????
						//ReturnToIdle();
					}
					m_Result = eResult;
				}
			}
			memset(szAccount, 0, sizeof(szAccount));
			memset(&Password, 0, sizeof(Password));
		}
	}
}


//--------------------------------------------------------------------------
//	?????????б???
//	???л?????? LL_S_WAIT_ROLE_LIST -> LL_S_ROLE_LIST_READY
//			  ??? ??????
//--------------------------------------------------------------------------
void Klogin::ProcessRoleListResponse(TProcessData* pResponse)
{
	//_ASSERT(m_Status == LL_S_WAIT_ROLE_LIST && pResponse != NULL);
	if (pResponse->nProtoId == s2c_roleserver_getrolelist_result)
	{
		m_nNumRole = pResponse->pDataBuffer[0];
		if (m_nNumRole > MAX_PLAYER_PER_ACCOUNT)
			m_nNumRole = MAX_PLAYER_PER_ACCOUNT;
		else if (m_nNumRole < 0)
			m_nNumRole = 0;

		RoleBaseInfo* pList = (RoleBaseInfo*)&pResponse->pDataBuffer[1];
		for (int i = 0; i < m_nNumRole; ++i)
		{
			if (pList->szName[0])
			{//strcpy

				//#ifdef WIN32
				t_sprintf(m_RoleList[i].Name,"%s",pList->szName);
				//#else
				//    t_sprintf(m_RoleList[i].Name,"%s",UTEXT(pList->szName, 1).c_str());
				//#endif

				m_RoleList[i].Attribute = pList->Series;
				m_RoleList[i].Gender = pList->Sex;
				m_RoleList[i].nLevel = pList->Level;
//#ifdef WIN32
//				MessageBox(pList->szName, "提示:");
//#else
//				MessageBox(UTEXT(pList->szName, 1).c_str(), UTEXT("提示:", 1).c_str());
//#endif

				pList ++;

			}
			else
			{
				m_nNumRole = i;
				break;
			}
		}
		//g_NetConnectAgent.UpdateClientRequestTime(true);
		m_Status = LL_S_ROLE_LIST_READY;

		///ccMessageBox_new("??????????????","ProcessRoleListResponse");
		//m_Result = LL_R_NOTHING;
		/*if (m_bInAutoProgress)
		{//???????????
			int nAdviceChoice;
			GetRoleCount(nAdviceChoice);
			SelectRole(nAdviceChoice);
		}*/
	}
}

void Klogin::mExit(CCObject* pSender){
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT) || (CC_TARGET_PLATFORM == CC_PLATFORM_WP8)
	ccMessageBox_new("You pressed the close button. Windows Store Apps do not implement a close button.","Alert");
#else
	CCDirector::sharedDirector()->end();
#if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	exit(0);
#endif
#endif

}
/*
//????????????????????????
void Klogin::editBoxEditingDidBegin(ui::EditBox *editBox)
{
	CCLog("begin");
}

//?????????????????????????
void Klogin::editBoxEditingDidEnd(ui::EditBox *editBox)
{
	CCLog("end");
}

//?????????????????
void Klogin::editBoxTextChanged(ui::EditBox *editBox, const std::string &text)
{
	CCLog("change");
}

//???·???????????????λ?????????????????????????????
void Klogin::editBoxReturn(ui::EditBox *editBox)
{
	CCLog("return");
}*/
