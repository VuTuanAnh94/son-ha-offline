#include "KuiSelNativePlaceVN.h"
#include "gamecore/KCore.h"
#include "gameui/KuiShowSprite.h"
#include <vn/gameui/Klogin_f_VN.h>
#include <gameui/KuiWarnInfo.h>
#include <vn/gameui/KuiNewPlayerVN.h>

CCScene* KuiSelNativePlaceVN::scene()
{
	// 'scene' is an autorelease object
	CCScene* scene = CCScene::create();

	// 'layer' is an autorelease object
	KuiSelNativePlaceVN* layer = KuiSelNativePlaceVN::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

// on "init" you need to initialize your instance
bool KuiSelNativePlaceVN::init()
{
	if (!CCLayer::init())
	{
		return false;
	}

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	m_sprCount = 0;
	//nTimeCount = 0;
	m_nWidth = 0;
	m_nHeight = 0;
	m_selIndex = 0;
	clicked = false;
	//pWW        =NULL;
	CCAnimate* animate = NULL;
	CCAnimate* Roleanimatea = NULL;
	CCAnimate* Roleanimateb = NULL;
	CCAnimate* Roleanimatec = NULL;
	setTouchEnabled(true);
	this->scheduleUpdate();  //ң�˸��µ��ú���
	//this->setTouchMode(kCCTouchesOneByOne); //��ֹ��㴥��?
	m_Status = LL_S_ROLE_LIST_READY; //�ȴ���ɫ������Ϸ������
	m_Result = LL_R_NOTHING;

	char nSprName[128] = { 0 };
	int nFrams = 0;
	m_CurSelIndex = 0;
	CCMenuItemImage* pCancelItem = NULL;
	CCMenuItemImage* pLoginItem = NULL;
	SelbgSprite = NULL;
	//CCLayer *mainlayer = CCLayer::create(); \Spr\Ui3\�������\��½����_8_ѡ�����ִ�.spr
	actionManager = CCDirector::sharedDirector()->getActionManager();

	pDescLabel = LabelTTF::create("", _language_FontPath, 12);

	t_sprintf(m_szPlayerImgPrefix, "%s", "\\spr\\Ui3\\loginui\\saverole\\role"); 
	t_sprintf(nSprName, "%s", "\\ui\\selnative\\nativebox.spr");//tao nhan vat moi
	g_StrLower(nSprName);
	CCTexture2D* SelCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (SelCur)
	{
		SelbgSprite = CCSprite::createWithTexture(SelCur);
		SelbgSprite->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y + 10));
		m_sprCount++;
		this->addChild(SelbgSprite, 1, m_sprCount);
	}
	//ȷ�ϰ�ť
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_confirm_1.spr");//\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_8_ȷ��.spr);
	g_StrLower(nSprName);
	CCTexture2D* Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Login)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pLoginItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KuiSelNativePlaceVN::mainEnterCallback));
	}
	//ȡ�� �˵���½����
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_cancel_1.spr");//"\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_8_ȡ��.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\�������\\ѡ�浵��ɫ��ť\\��½����_9_ȡ��.spr");
	g_StrLower(nSprName);
	CCTexture2D* Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Cancel)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 2);
		CCTexture2D* pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pCancelItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture, this, menu_selector(KuiSelNativePlaceVN::mExit));
	}

	Sprite* bgSprite = NULL;
	KIniFile loginInfo;
	char picPaht[256];
	int ImgType = 0;//0 Ϊspr 1 Ϊjpg
	ZeroMemory(picPaht, sizeof(picPaht));
	if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\��½���̱�������.ini"))
	{
		loginInfo.GetString("Login2", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login2", "ImgType", 0, &ImgType);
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
				bgSprite = Sprite::createWithTexture(bgSpr);//��½����
			else
				bgSprite = Sprite::create("login_bg.png");//��½����
		}
		else
			bgSprite = Sprite::create("login_bg.png");//��½����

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
		bgSprite = Sprite::create("login_bg.png");//��½����

	//CCSprite *bgSprite=CCSprite::create("loginbg_2-9.jpg");//��½����
	bgSprite->setAnchorPoint(ccp(0, 0));
	float scaleX = visibleSize.width / bgSprite->getContentSize().width;
	bgSprite->setScaleX(scaleX);

	float scaleY_y = visibleSize.height / bgSprite->getContentSize().height;
	bgSprite->setScaleY(scaleY_y);
	bgSprite->setPosition(ccp((_pixeSize.width - bgSprite->getContentSize().width * scaleX) / 2, (_pixeSize.height - bgSprite->getContentSize().height * scaleY_y) / 2));
	m_sprCount++;
	this->addChild(bgSprite, 0, m_sprCount);
	//���涯��Ч��
	CCNode* yeziSpr = KuiShowSprite::create("\\Spr\\Ui3\\�������\\����С����\\Ҷ��Ʈ��.spr", visibleSize.width / 2 - 400, 40, this, callfuncN_selector(KuiSelNativePlaceVN::closeYeziSprPad));
	((KuiShowSprite*)yeziSpr)->setShowVisible(true);
	((KuiShowSprite*)yeziSpr)->setUpTime(true);
	this->addChild(yeziSpr, 10);
	

	CCMenu* pMenu = NULL;
	CCSize nbgsize = SelCur->getContentSize(); //ͼƬ��ȸ߶�? 
	if (Login && Cancel)
	{
		pMenu = CCMenu::create(pLoginItem, pCancelItem, NULL);//
		pMenu->alignItemsHorizontally();                 //�������� Ĭ�ϼ����kDefaultPadding=5??
		pMenu->alignItemsHorizontallyWithPadding(6);    //ָ������??
		m_sprCount++;
		SelbgSprite->addChild(pMenu, 2);
		if (SelCur)
			pMenu->setPosition(ccp(nbgsize.width / 2 + 205, 91));//CCPointMake(0,0)
	}
	pListNode = NULL;
	pListNode = CCNode::create();
	if (pListNode)
	{
		pListNode->setAnchorPoint(ccp(0, 0));
		pListNode->setPosition(ccp(nbgsize.width / 2 + 130, 30));//
		SelbgSprite->addChild(pListNode, 2);
		//��ʼ����ѡ���
		LoadList(nPlaceId);
		CCPoint startPos;
		startPos.x = 5;
		startPos.y = nbgsize.height - 100;
		int offsetY = 0;
		for (int i = 0; i < m_itemsCount; i++)//m_itemsCount
		{
			CCSprite* bgspr = (CCSprite*)pListNode->getChildByTag(i + 1);
			if (!bgspr)
			{
				bgspr = CCSprite::create("ui/textbg.png");
				bgspr->setAnchorPoint(ccp(0, 0));
				if (offsetY == 0)
					offsetY = bgspr->getTextureRect().size.height;
				bgspr->setPosition(ccp(startPos.x, startPos.y - (offsetY + 8) * i));
				pListNode->addChild(bgspr, 1, i + 1);
				char msg[64];
				t_sprintf(msg, "%s", m_pPlaceList[i].szName);
				int nFontSize = 14;
				LabelTTF* tempLabel = LabelTTF::create(msg, _language_FontPath, nFontSize, bgspr->getTextureRect().size, kCCTextAlignmentCenter);//Arial
				tempLabel->setAnchorPoint(ccp(0, 0));
				tempLabel->setPositionY(-nFontSize / 2);
				tempLabel->setColor(Color3B::YELLOW);
				bgspr->addChild(tempLabel);
			}
		}
		//
		if (m_itemsCount > 0)
		{
			CCTexture2D* nPic = NULL;
			nPic = _getinidata.getpicPath(m_pPlaceList[0].szImage);
			if (nPic)
			{
				showSprite = CCSprite::createWithTexture(nPic);
				showSprite->setAnchorPoint(ccp(0, 0));
				showSprite->setPosition(ccp(8, 113));
				SelbgSprite->addChild(showSprite, 2, 1);
			}
		}
	}

	
	return true;
}

void KuiSelNativePlaceVN::mExit(CCObject* pSender) {
	nPlaceId = -1;
	nNativePlaceId = -1;
	if (nAcclient)
	{//�Ͽ�����
		m_bIsClientConnecting = false;
		m_bIsPlayerInGame = false;
		nAcclient->setBreakTheead(true);
		nAcclient->setBufferEmpty();
		nAcclient->Cleanup();

	}

	if (g_pClient)
	{
		m_bIsPlayerInGame = false;
		m_bIsGameSevConnecting = false;
		g_pClient->setBreakTheead(true);
		g_pClient->setBufferEmpty();
		g_pClient->Cleanup();

		//delete g_pClient;
		//g_pClient=NULL;
	}
	//�˵� ��ʼ��½����
	CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
}

void KuiSelNativePlaceVN::mainEnterCallback(CCObject* pSender)
{//
	if (nAcclient/* && g_pClient*/)
	{
		if (m_selIndex != -1)
		{//��ʼ���봴����ɫ����
			if (m_pPlaceList && m_selIndex >= 0)
			{//��ʼ������ɫ
				nNativePlaceId = m_pPlaceList[m_selIndex].nId;
				CCDirector::sharedDirector()->replaceScene(KuiNewPlayerVN::scene());
			}
		}
		else {
			char str[128] = {0};
			t_sprintf(str, "%s", translate(strCoreInfo["NativeError"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			//	this->addChild(KuiWarnInfo::ccMessageBox_new("��ѡ��һ��", "��ʾ"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		}
	}
}
