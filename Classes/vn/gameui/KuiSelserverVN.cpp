#include "KuiSelserverVN.h"
#include <gamecore/KCore.h>
#include <gameui/KuiWarnInfo.h>
#include <engine/dataChecksum.h>
#include <vn/gameui/KloginVN.h>
#include <vn/gameui/Klogin_f_VN.h>
#include <gamescene/KgameWorld.h>
#include <vn/gameui/KuiWarnInfoVN.h>
#include <cstdint>

static bool g_serverSelectionInProgress = false;

CCScene* KuiSelserverVN::scene()
{
	// 'scene' is an autorelease object
	CCScene* scene = CCScene::create();

	// 'layer' is an autorelease object
	KuiSelserverVN* layer = KuiSelserverVN::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

bool KuiSelserverVN::init()
{
	if (!CCLayer::init())
		return false;
	g_serverSelectionInProgress = false;

	setTouchEnabled(true);
	this->scheduleUpdate();  //���µ��ú���
	this->setTouchMode(kCCTouchesOneByOne); //��ֹ��㴥��
	int nFrams = 0;
	Sprite* bgSprite = NULL;
	KIniFile loginInfo;
	char picPaht[256];
	int ImgType = 0;//0 Ϊspr 1 Ϊjpg
	ZeroMemory(picPaht, sizeof(picPaht));
	if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\��½���̱�������.ini"))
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

	bgSprite->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
	float winw = visibleSize.width;   //��ȡ��Ļ���
	float winh = visibleSize.height;  //��ȡ��Ļ�߶�
	float spx = bgSprite->getTextureRect().getMaxX();
	float spy = bgSprite->getTextureRect().getMaxY();
	bgSprite->setScaleX(winw / spx); //���þ��������ű���
	bgSprite->setScaleY(winh / spy);
	m_sprCount++;
	this->addChild(bgSprite, 0, m_sprCount);


	m_Status = LL_S_WAIT_INPUT_ACCOUNT;
	char nSprName[128] = { 0 };


	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\�������\\����С����\\Ҷ��Ʈ��.spr");
	g_StrLower(nSprName);
	Texture2D* bgCur = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (bgCur)
	{
		Sprite* ySprite = Sprite::createWithTexture(bgCur);
		ySprite->setPosition(ccp(visibleSize.width / 2 + origin.x - 100, visibleSize.height / 2 + origin.y));
		m_sprCount++;
		this->addChild(ySprite, 2, m_sprCount);

		char nySprFilePath[64] = { 0 };
		CCAnimation* animation = CCAnimation::create();//����һ������
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		for (int i = 0; i < nFrams; i++)
		{
			t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, i);
			//ccMessageBox_new(nSprFilePath,"animation");
			animation->addSpriteFrameWithSprName(nySprFilePath);//�����������������֡
		}
		//���ö���֡��ʱ����
		animation->setDelayPerUnit(0.10f);
		//���ò���ѭ�� һֱ���� Ϊ-1
		animation->setLoops(-1);
		//���ö���������ָ�����һ֡ setRestoreOriginalFrame
		animation->setRestoreOriginalFrame(TRUE);
		// ����һ����Զѭ���Ķ���
		animate = CCAnimate::create(animation);
		//CCRepeatForever* forever = CCRepeatForever::create(animate);
		if (ySprite)
			ySprite->runAction(CCSequence::create(animate, CCCallFunc::create(this, callfunc_selector(KuiSelserverVN::finish)), NULL));
	}

	t_sprintf(nSprName, "%s", "\\ui\\selserver\\btn_confirm_giant.spr");
	g_StrLower(nSprName);
	CCMenuItemSprite* pCancelItem = NULL;
	CCMenuItemImage* pLoginItem = NULL;
//	Texture2D* Login = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
//	if (Login)
//	{
//		char nSprFilePath[64] = { 0 };
//		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
//		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
//		Texture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
//		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
//		Texture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
//		pLoginItem = CCMenuItemImage::createWithTexture(
//			pNormalTexture,
//			pSelectedTexture,
//			pSelectedTexture, this, menu_selector(KuiSelserverVN::mianLoginCallback));
//		pLoginItem->setPosition(ccp(259,/*origin.y + */pLoginItem->getContentSize().height / 2 + 34));//һ����ť
//	}
/*
	nFrams = 0;
	t_sprintf(nSprName, "%s", "\\ui\\selserver\\btn_cancel_giant.spr");
	g_StrLower(nSprName);
	Texture2D* Cancel = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (Cancel)
	{
		char nSprFilePath[64] = { 0 };
		uint32_t nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		Texture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		Texture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pCancelItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiSelserverVN::mianCancelCallback));
		pCancelItem->setPosition(ccp(259,pCancelItem->getContentSize().height / 2 + 7));//һ����ť
	}
*/


	Texture2D* normal_text = _getinidata.getpicPath("\\ui\\btn_select\\textbg_1.png");
	Texture2D* select_text = _getinidata.getpicPath("\\ui\\btn_select\\textbg_2.png");
	pCancelItem = CCMenuItemSprite::create(CCSprite::createWithTexture(normal_text), CCSprite::createWithTexture(select_text), NULL, this, menu_selector(KuiSelserverVN::mianCancelCallback));
	Label* btnSaveBox_Label = Label::createWithTTF("Hủy Bỏ", _language_FontPath, 15);
	btnSaveBox_Label->setAnchorPoint(ccp(0.5f, 0.5f));
	btnSaveBox_Label->enableOutline(Color4B::BLACK,1);
	btnSaveBox_Label->setPosition(ccp(pCancelItem->getContentSize().width/2,pCancelItem->getContentSize().height/2));
	pCancelItem->addChild(btnSaveBox_Label,1);


	if (!nserlist.Load("\\update10\\FsjxClient.ini"))
	{
		selServerCallBack(1, 0, 53);
		return true;
	}

	m_pMainLayer = Layer::create();

	// === Load khung nền selserverbox ===
	bgCur = _getinidata.getpicPath("\\spr\\ui3\\uiselserver\\selserverbox.png");
	selserverbox = nullptr;

	if (bgCur)
	{
		selserverbox = CCSprite::createWithTexture(bgCur);
		if (selserverbox)
		{
			selserverbox->setPosition(ccp(visibleSize.width / 2 + origin.x, visibleSize.height / 2 + origin.y));
			this->addChild(selserverbox, 1);

			MenuVN* pMenu = MenuVN::create(pCancelItem, nullptr);
			pMenu->setPosition(ccp(selserverbox->getContentSize().width / 2,pCancelItem->getContentSize().height / 2 + 20));
			selserverbox->addChild(pMenu, 2);

			selserverbox->addChild(m_pMainLayer);
		}
	}

	// === Tạo danh sách nút server bên trong selserverbox ===
	Size btnSize = Size(240, 33);       // Kích thước mỗi nút server
	int btnPerRow = 3;                  // Số nút mỗi hàng
	int spacingX = 10;
	int spacingY = 10;

	int serverCount = 0;
	nserlist.GetInteger("Region_0", "Count", 0, &serverCount);
	if (serverCount <= 0)
	{
		selServerCallBack(1, 0, 53);
		return true;
	}

	if (selserverbox)
	{
		Size boxSize = selserverbox->getContentSize();
		Vec2 boxPos = selserverbox->getPosition();

		// Gốc trái dưới của selserverbox (vì position là center)
		float boxOriginX = boxPos.x - boxSize.width / 2;
		float boxOriginY = boxPos.y - boxSize.height / 2;

		// Tổng chiều rộng cần thiết cho 1 hàng
		float totalWidth = btnPerRow * btnSize.width + (btnPerRow - 1) * spacingX;

		// Điểm bắt đầu vẽ nút theo X và Y
		float startX = boxOriginX + (boxSize.width - totalWidth) / 2 - 130;
		float startY = boxOriginY + boxSize.height - 150; // cách top 60px (tuỳ chỉnh)

		for (int i = 0; i < serverCount; ++i)
		{
			int row = i / btnPerRow;
			int col = i % btnPerRow;

			float posX = startX + col * (btnSize.width + spacingX) + btnSize.width / 2;
			float posY = startY - row * (btnSize.height + spacingY) - btnSize.height / 2;

			// Lấy thông tin từ ini
			char keyTitle[64], title[128];
			sprintf(keyTitle, "%d_Title", i);
			nserlist.GetString("Region_0", keyTitle, "Unknown", title, sizeof(title));

			char keyOpen[64];
			int isOpen = 0;
			sprintf(keyOpen, "%d_IsOpen", i);
			nserlist.GetInteger("Region_0", keyOpen, 0, &isOpen);

			auto btn = ui::Button::create("ui/selectsv.png", "ui/selectsv1.png");
			btn->setScale9Enabled(true);
			btn->setContentSize(btnSize);
/*			btn->setTitleText(title);
			btn->setTitleFontSize(16);
			btn->setTitleColor(Color3B::YELLOW);
*/			
			btn->setEnabled(isOpen);
			btn->setPosition(Vec2(posX, posY));

			btn->setTag(i); // Tuyến index
			btn->addClickEventListener(CC_CALLBACK_1(KuiSelserverVN::onServerButtonClicked, this));

			// Tạo Label có viền đen thay vì dùng setTitleText
			auto label = Label::createWithTTF(title, _language_FontPath, 16); // bạn có thể đổi font nếu cần
			label->setTextColor(Color4B::GREEN);
			label->enableOutline(Color4B::BLACK, 1); // viền đen độ dày = 2
			label->setPosition(Vec2(btnSize.width / 2, btnSize.height / 2));
			btn->addChild(label);

			m_pMainLayer->addChild(btn);
		}
	}


	return true;
}

void KuiSelserverVN::onServerButtonClicked(Ref* sender)
{
	auto button = dynamic_cast<ui::Button*>(sender);
	if (!button) return;

	int serverIndex = button->getTag(); // Index tuyến con trong Region_0

	char titleKey[64], addressKey[64], mapKey[64];
	char title[128], address[128];
	int mapId = 0;

	sprintf(titleKey, "%d_Title", serverIndex);
	sprintf(addressKey, "%d_Address", serverIndex);
	sprintf(mapKey, "%d_mapid", serverIndex);

	nserlist.GetString("Region_0", titleKey, "Unknown", title, sizeof(title));
	nserlist.GetString("Region_0", addressKey, "0.0.0.0", address, sizeof(address));
	nserlist.GetInteger("Region_0", mapKey, 0, &mapId);
/*
	CCLOG("Đã chọn server: %s (%s), mapId=%d", title, address, mapId);
*/
	// Gọi callback với regionIndex = 1 (vì Region_0), tuyếnIndex, mapId
	selServerCallBack(1, serverIndex, mapId);
}

void KuiSelserverVN::selServerCallBack(int _nRegNoIndex, int _nSerNoIndex, int _nMapidx)
{
	if (g_serverSelectionInProgress)
		return;
	g_serverSelectionInProgress = true;
	char str[128] = { 0 };
	this->addChild(KuiWarnInfo::ccMessageBox_new("Đang kết nối đến máy chủ"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);

	// Offline mode: bỏ toàn bộ kiểm tra phiên bản và tải danh sách internet.
	if (nAcclient)
	{
		if (nAcclient->FsGameServerConnectTo("127.0.0.1", 56722))
		{
			m_ClientChoices.nServerRegionIndex = 1;
			m_ClientChoices.nSerNoIndex = 0;
			m_ClientChoices.nMapidx = 53;
			nAcclient->setBreakTheead(false);
			nAcclient->Startup();
			m_bIsClientConnecting = true;
			strcpy(m_ClientChoices.nServerRegionName, "Sơn Hà Offline");
			CCDirector::sharedDirector()->replaceScene(KloginVN::scene());
			return;
		}

		nAcclient->Cleanup();
		g_serverSelectionInProgress = false;
		m_bIsClientConnecting = false;
		nAcclient->setBreakTheead(true);
		this->addChild(KuiWarnInfo::ccMessageBox_new(
			"Không thể kết nối Server Offline tại 127.0.0.1:56722",
			"Error"),
			ORDER_UI_DIALOD,
			OBJ_NODE_WARNING);
		return;
	}
	g_serverSelectionInProgress = false;

	//	CCMenuItemLabel *nCerBox  = (CCMenuItemLabel * )menuItem;
	KIniFile nClentMak;
	if (!nClentMak.Load(CLIENT_VER_FILE))
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		//this->addChild(KuiWarnInfo::ccMessageBox_new("�汾����", "��ʾ"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		return;
	}

	char nstrmak[64] = { 0 }, bstrmak[64] = { 0 };
	ZeroMemory(nstrmak, sizeof(nstrmak));
	ZeroMemory(bstrmak, sizeof(bstrmak));
	nClentMak.GetString("CilentVer", "mobilemak", "0yUDTM0xXm7ZrAjDj7Gf00Mw72fwnrBv", nstrmak, sizeof(nstrmak));
	nClentMak.Clear();

	dataChecksum njjj;
	char nstrps[64] = { 0 };
	ZeroMemory(nstrps, sizeof(nstrps));
	njjj.SimplyDecrypt(bstrmak, nstrmak);
	njjj.SimplyDecrypt(nstrps, CLIENT_MASK);

	if (!strstr(nstrps, bstrmak))
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		//this->addChild(KuiWarnInfo::ccMessageBox_new("�汾����", "��ʾ"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);

		return;
	}

	if (nAcclient)
	{
		KIniFile dwmask;
		std::string fielDir = "";
#ifdef WIN32
		fielDir = std::string("data/paklist.ini");
#else
		fielDir = std::string("data\\paklist.ini");
#endif
		char nTempstr[128];
		t_sprintf(nTempstr, "%s", fielDir.c_str());

		if (!_clientNoNetWork && !dwmask.Load(nTempstr))
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_LOAD_FILE"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			//this->addChild(KuiWarnInfo::ccMessageBox_new("���ӷ�����ʧ��", "��ʾ"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}
		dwmask.Clear();

		char downUrlmask[64];
		ZeroMemory(downUrlmask, sizeof(downUrlmask));
		//dwmask.GetString("list","accinfo","",downUrlmask,sizeof(downUrlmask));

		char cckey[32];
		t_sprintf(cckey, "Region_%d", _nRegNoIndex - 1);   //�ĸ�����
		char nAddKey[32];
		t_sprintf(nAddKey, "%d_Address", _nSerNoIndex); //�ĸ�gs
		nserlist.GetString(cckey, nAddKey, "", downUrlmask, sizeof(downUrlmask));
		//----��ʼд������ 
		KIniFile accinfo;
		if (accinfo.Load(ACC_FILE_PATH, true))
		{
			accinfo.WriteInteger2("info", "reginfo", _nRegNoIndex, _nSerNoIndex);
			accinfo.WriteString("info", "reginfoip", downUrlmask);
			accinfo.Save(ACC_FILE_PATH);
			accinfo.Clear();
		} 
		dataChecksum nurlMask;
		char downPath[64] = { 0 };
		ZeroMemory(downPath, sizeof(downPath));
		nurlMask.SimplyDecrypt(downPath,downUrlmask);//ip ma hoa
        //strcpy(downUrlmask, "103.137.184.163");
		//t_sprintf(downPath, downUrlmask);//ip thuc

/*      //KONIS - detect and extract IP/PORT
        dataChecksum KoNiSHelper;
        std::string ip;
        int port;
        KoNiSHelper.extractIpAndPort(downPath, ip, port);
        char ipCharArray[64] = { 0 };
        std::strcpy(ipCharArray, ip.c_str());
        //KONIS - detect and extract IP/PORT
*/
		if (nAcclient->FsGameServerConnectTo(downPath, 56722))//56722 6666 port sv
		{//�����ʺŷ�����
			//�������������߳�
//            _nRegNoIndex = 1;
//            strcpy(downUrlmask, "103.137.184.163");//"45.119.86.70"
			m_ClientChoices.nServerRegionIndex = _nRegNoIndex;
            m_ClientChoices.nSerNoIndex = _nSerNoIndex;
			m_ClientChoices.nMapidx = _nMapidx;
			nAcclient->setBreakTheead(false);
			nAcclient->Startup();//�������������߳�
			m_bIsClientConnecting = true;
		}
		else
		{
			nAcclient->Cleanup();
			m_bIsClientConnecting = false;
			nAcclient->setBreakTheead(true);
			t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());
			//this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			this->addChild(KuiWarnInfo::ccMessageBox_new(str, "Error"), ORDER_UI_DIALOD, OBJ_NODE_WARNING); //tuanln note
			return;
		}
	}
	else
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_ERROR_GAMESERVER_CONNECT_FAILED"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		//this->addChild(KuiWarnInfo::ccMessageBox_new("���ӷ�����ʧ��(SERVER)", "��ʾ"), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
	}
    //ccMessageBox_new("get name server");
    //CCLOG("get name server");
    char nTitleKey[64];
    char nTempInfo[128],nRegKey[64];
    t_sprintf(nRegKey,"Region_%d", _nRegNoIndex -1);
    t_sprintf(nTitleKey,"%d_Title", _nSerNoIndex);
    nserlist.GetString(nRegKey, nTitleKey,translate(strCoreInfo["G_TEXT_DATA_ERROR"].c_str()).c_str(), nTempInfo, sizeof(nTempInfo));
    
    strcpy(m_ClientChoices.nServerRegionName, nTempInfo);
    //CCLOG("get name server: %s", nTempInfo);
    
    //strcpy(g_GameWorld->mCurServerName, nTempInfo);
	CCDirector::sharedDirector()->replaceScene(KloginVN::scene());
}

void KuiSelserverVN::mianCancelCallback(CCObject* pSender)
{
	m_ClientChoices.nServerRegionIndex = -1;
	if (nAcclient)
	{
		m_bIsClientConnecting = false;
		m_bIsPlayerInGame = false;
		nAcclient->Cleanup();
		nAcclient->setBreakTheead(true);

	}
	CCDirector::sharedDirector()->replaceScene(Klogin_f_VN::scene());
}
