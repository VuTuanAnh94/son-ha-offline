#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "KuiSelserver.h"
#include "Klogin_f.h"
#include "Klogin.h"
#include "KSelPlayer.h"
#include "../engine/CXmlStream.h"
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
#include "../engine/dataChecksum.h"
#include "../gamescene/KUpdateLayer.h"
#include "../gameui/KuiWarnInfo.h"
#include "../gameui/KuiShowSprite.h"
//#include "../network/Socket.h"
extern iCoreShell*	g_pCoreShell; //全局调用
extern KImageStore2 m_ImageStore; //全局调用
//extern KPakList     g_pPakList;
//extern KPakList * g_pPakList;
#include <list>
USING_NS_CC;

/*void CcharToDouble(const char* ch, double& res)
{
	sscanf(ch,"%lf",&res);
}
*/
KuiSelserver::KuiSelserver()
{
	m_sprCount = 0;
	m_nWidth   = 0;
	m_nHeight  = 0;
	animate    = NULL;
	nserCount  = 0;
	nCurSelIndex = -1;
	m_bIsPlayerInGame =false;
	pmainListView =NULL;
    __nCount   = 0;
	__nSelIndex = -1;
	__nSerNoIndex = -1;
	__nRegNoIndex = -1;
}

KuiSelserver::~KuiSelserver()
{
	nserlist.Clear();
}

CCScene* KuiSelserver::scene()
{
	// 'scene' is an autorelease object
	CCScene *scene = CCScene::create();

	// 'layer' is an autorelease object
	KuiSelserver *layer = KuiSelserver::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

bool KuiSelserver::init()
{
	if (!CCLayer::init())
		return false;
	
	setTouchEnabled(true);
	this->scheduleUpdate();  //更新调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	int nFrams = 0;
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
      bgSprite=CCSprite::create("longin_bg.png");//登陆背景

	bgSprite->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));
	float winw = visibleSize.width;   //获取屏幕宽度
	float winh = visibleSize.height;  //获取屏幕高度
	float spx  = bgSprite->getTextureRect().getMaxX();
	float spy  = bgSprite->getTextureRect().getMaxY();
	bgSprite->setScaleX(winw/spx); //设置精灵宽度缩放比例
	bgSprite->setScaleY(winh/spy);
	m_sprCount++;
	this->addChild(bgSprite,0,m_sprCount);


	m_Status = LL_S_WAIT_INPUT_ACCOUNT;
	char nSprName[128]={0};
	

	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr");
	g_StrLower(nSprName);
	CCTexture2D *bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if  (bgCur)
	{		
		CCSprite *ySprite=CCSprite::createWithTexture(bgCur);
		ySprite->setPosition(ccp(visibleSize.width/2 + origin.x-100, visibleSize.height/2 + origin.y));
		m_sprCount++;
		this->addChild(ySprite,2,m_sprCount);

		char nySprFilePath[64]={0};
		CCAnimation*animation = CCAnimation::create();//创建一个动画
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		for (int i=0;i<nFrams;i++)
		{   
			t_sprintf(nySprFilePath,"%u-%d",nFielpahtdwid,i);  
			//ccMessageBox_new(nSprFilePath,"animation");
			animation->addSpriteFrameWithSprName(nySprFilePath);//往这个动画增加纹理帧
		}
		//设置动画帧的时间间隔
		animation->setDelayPerUnit(0.10f);
		//设置播放循环 一直播放 为-1
		animation->setLoops(-1);
		//设置动画结束后恢复到第一帧 setRestoreOriginalFrame
		animation->setRestoreOriginalFrame(TRUE);
		// 创建一个永远循环的动画
		animate = CCAnimate::create(animation);
		//CCRepeatForever* forever = CCRepeatForever::create(animate);
		if (ySprite)
			ySprite->runAction(CCSequence::create(animate,CCCallFunc::create(this, callfunc_selector(KuiSelserver::finish)),NULL));
	}

	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\确定_长.spr");
	g_StrLower(nSprName);
	CCMenuItemImage *pCancelItem=NULL;
	CCMenuItemImage *pLoginItem=NULL;
	CCTexture2D *Login = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if  (Login)
	{	
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pLoginItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture,this,menu_selector(KuiSelserver::mianLoginCallback));
		pLoginItem->setPosition(ccp(258,/*origin.y + */pLoginItem->getContentSize().height/2+36));//一个按钮
	}

	nFrams=0;
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\取消_长.spr");
	g_StrLower(nSprName);
	CCTexture2D *Cancel = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (Cancel)
	{
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pCancelItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture,this,menu_selector(KuiSelserver::mianCancelCallback));
		pCancelItem->setPosition(ccp(258,/*origin.y + */pCancelItem->getContentSize().height/2+6));//一个按钮
	}
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\登陆提示\\使用条约界面.spr");//"\\spr\\Ui3\\loginui\\longi_6_b.spr"
	g_StrLower(nSprName);
	nFrams=0;
	CCTexture2D *Cur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	testSprite = NULL;
	if (Cur)
	{ 
		testSprite=CCSprite::createWithTexture(Cur);
	   if (testSprite)
	   {
		  testSprite->setPosition(ccp(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y-40));
		  this->addChild(testSprite,2);
		  CCSprite *nTitelSpr =CCSprite::create("ui/selserver.png");
		  nTitelSpr->setAnchorPoint(ccp(0,0));
		  nTitelSpr->setPosition(ccp(testSprite->getContentSize().width/2-nTitelSpr->getContentSize().width/2+15,\
				                       testSprite->getContentSize().height-nTitelSpr->getContentSize().height-9));
		  testSprite->addChild(nTitelSpr);

		  CCMenu* pMenu = NULL;
		  if (Login && Cancel)
		  {
			  pMenu = CCMenu::create(pLoginItem, pCancelItem, NULL);
			  pMenu->setAnchorPoint(ccp(0, 0));
			  pMenu->setPosition(CCPointMake(0, 0));
			  testSprite->addChild(pMenu, 2);
		  }
	   }
	   
    }

	//开始添加服务器列表
	if (!nserlist.Load("\\update10\\FsjxClient.ini"))//补丁包里面的版本号 GetDouble
		return true;

	m_pMainLayer = Layer::create();

	if (testSprite)
	    testSprite->addChild(m_pMainLayer);

	pmainListView = ListView::create();
	// set list view direction
	pmainListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	pmainListView->setTouchEnabled(true);
	pmainListView->setBounceEnabled(true);
	pmainListView->setBackGroundImage("loadingStart.png");
	pmainListView->setBackGroundImageScale9Enabled(true);
	//pmainListView->setBackGroundColorOpacity(0);
	pmainListView->setBackGroundImageOpacity(0);
	pmainListView->setSize(CCSizeMake(280, 250));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	pmainListView->setPosition(ccp(115,80));
	pmainListView->addEventListenerListView(this, listvieweventselector(KuiSelserver::selectedMsgListItemEvent));
	m_pMainLayer->addChild(pmainListView);
	pmainListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

	nserlist.GetInteger("List","RegionCount",0,&__nCount);

	btnNewSize=CCSizeMake(280,40);

	for (int i=0;i<__nCount;i++)
	{//添加主按钮
		    char nTempInfo[128],nRegKey[64];
			/* int nIsOpen=0;
			t_sprintf(nRegKey,"%d_IsOpen",i);
			nserlist.GetInteger("List",nRegKey,0,&nIsOpen);*/

			Button* custom_button = Button::create();
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(true);
			custom_button->loadTextures("ui/btn_sel.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			custom_button->setSize(btnNewSize);

			Layout *custom_item = Layout::create();
			custom_item->setSize(btnNewSize);
			custom_button->setPosition(ccp(btnNewSize.width/2,btnNewSize.height/2));
			custom_item->addChild(custom_button);
			pmainListView->pushBackCustomItem(custom_item);
			custom_button->setTag(i+1);
			custom_button->setTagbyKey("-1");//是父节点
			//custom_button->setUserData(SelNode);
			//pmainListView->insertCustomItem(custom_item,SelNode->nIndex+1);
		
			t_sprintf(nRegKey,"Region_%d",i);
			nserlist.GetString("List",nRegKey,"",nTempInfo,sizeof(nTempInfo));

			t_sprintf(nRegKey, "%d_IsOpen", i);
			int nIsOpen = 0;
			nserlist.GetInteger("List", nRegKey, 0, &nIsOpen);
			custom_button->setEnabled(nIsOpen);

			custom_button->setTitleText(translate(nTempInfo).c_str());
			custom_button->setTitleFontSize(16);
			custom_button->setTitleColor(Color3B::YELLOW);
	}
	pmainListView->refreshView();
	pmainListView->jumpToBottom();


	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	t_sprintf(nSprName, "%s", "\\游戏资源\\logo.spr");
	//g_StrLower(nSprName);
	nSprInfo.nIsClear =true;  //需要
	nSprInfo.nModel   =true;  //
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo, TYPE_CONVER_ALL);
	if  (bgCur)
	{
		CCSprite *ySprite=CCSprite::createWithTexture(bgCur);
		ySprite->setScale(0.2);
		ySprite->setOpacity(200);
		ySprite->setPosition(ccp(origin.x+visibleSize.width-ySprite->getContentSize().width/6-10,ySprite->getContentSize().height/6+origin.y+5));
		m_sprCount++;
		this->addChild(ySprite,2,m_sprCount);
	}

	return true;
}


void KuiSelserver::closeShowSpritePad(CCNode *_node)
{
}

void KuiSelserver::selectedMsgListItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	char msg[64];
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
		{
			//if (ptaskMsglistView)
			//	ptaskMsglistView->removeAllItems();

			ListView* listViewEx = static_cast<ListView*>(pSender);
			if (listViewEx)
			{
				__nSelIndex = listViewEx->getCurSelectedIndex();

				Widget *item = listViewEx->getItem(__nSelIndex);  //区编号
				if  (item)
				{
                    Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
                    if  (button && button->GetTagbyKey()=="-1")
					{//父节点
                        CCLOG("KuiSelserver.cpp 395");
						int nCount;
						char nTempInfo[128],nRegKey[64];
						t_sprintf(nRegKey,"Region_%d",button->getTag()-1);
						__nRegNoIndex = button->getTag(); //大区编号
						nserlist.GetInteger(nRegKey,"Count",0,&nCount);
						CCSize nTempSize= CCSizeMake(200,30);
						if (nCount>0 && !button->getCustomState())
						{
							for (int i=0;i<nCount;i++)
							{//gs线路
								char nTitleKey[64];
								int nIsOpen=0;
								t_sprintf(nTitleKey,"%d_IsOpen",i);
								nserlist.GetInteger(nRegKey,nTitleKey,0,&nIsOpen);
								if (!nIsOpen) continue;

								Button* custom_button = Button::create();
								custom_button->setName("TextButton");
								custom_button->setTouchEnabled(true);
                                //add by khanh
                                char nSprName[128] = { 0 };
                                t_sprintf(nSprName, "%s", "\\ui\\selserver\\btn_bg.spr");
                                g_StrLower(nSprName);
                                char nSprFilePath[64] = { 0 };
                                DWORD nFielpahtdwid = g_FileName2Id(nSprName);
                                t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
                                CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
                                t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
                                CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
                                
                                custom_button->loadTexturesByData(pNormalTexture, pSelectedTexture, NULL);
								//custom_button->loadTextures("ui/btn_sel.png", "ui/state/life_pk.png", "");
								custom_button->setScale9Enabled(true);
								custom_button->setSize(nTempSize);

								Layout *custom_item = Layout::create();
								custom_item->setSize(nTempSize);
								custom_button->setPosition(ccp(nTempSize.width/2,nTempSize.height/2 ));
								custom_item->addChild(custom_button);
								//custom_item->setPositionX(btnNewSize.width/2);
								//pmainListView->pushBackCustomItem(custom_item);
								custom_button->setTagbyKey("0");//是父节点
								//custom_button->setUserData(SelNode);
								pmainListView->insertCustomItem(custom_item,__nSelIndex+1+i);
                                pmainListView->setPadding(0, 15, 0, 15);
                                pmainListView->setItemsMargin(10);
								
								t_sprintf(nTitleKey,"%d_Title",i);
								nserlist.GetString(nRegKey,nTitleKey,translate(strCoreInfo["G_TEXT_DATA_ERROR"].c_str()).c_str(), nTempInfo, sizeof(nTempInfo));
								custom_button->setTitleText((nTempInfo));//translate
								custom_button->setTitleFontSize(14);
								/*t_sprintf(nTitleKey,"%d_IsOpen",i);
								nserlist.GetInteger(nRegKey,nTitleKey,0,&nIsOpen);*/
								//custom_button->setEnabled(nIsOpen);
								custom_button->setTempTag(i);
								t_sprintf(nTitleKey,"%d_mapid",i);
								nserlist.GetInteger(nRegKey,nTitleKey,53,&nIsOpen);
								custom_button->setTag(nIsOpen);
                                
								//custom_button->setTitleColor(Color3B::WHITE);
							}
							pmainListView->refreshView();
							button->setCustomState(true);
						}
						else
						{	//如果是打开的 第二次按下 就删除						
							removeitems();
							removeitems();
							removeitems();
							removeitems();
							button->setCustomState(false);
						}
					}	//END button
					else if (button)
					{//子按钮 gs线路按钮
						selServerCallBack(__nRegNoIndex,button->getTempTag(),button->getTag());
					}
				}//END ITEM
			}//END listViewEx
		}
		break;
	case LISTVIEW_ONSELECTEDITEM_END:
		//removeitems();
		break;
	default:
		break;
	}
}

void KuiSelserver::removeitems()
{
	if  (!pmainListView) return;
	/*CCArray *items = pmainListView->getItems();
	if  (!items)  return;
	int items_count = items->count();*/

	Vector<Widget*> items = pmainListView->getItems();
	int items_count = items.size();

	for (int i=0;i<items_count;i++)
	{
		Widget *item = pmainListView->getItem(i);
		if  (item)
		{
			Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
			if  (button)
			{
				///KTaskIndexNode *nCurData = (KTaskIndexNode *)button->getUserData();
				if (button->GetTagbyKey()!="-1")
				   pmainListView->removeItem(i);
				else if (button->GetTagbyKey()=="-1")
				{
				   if  (button->getCustomState())
				        button->setCustomState(false);
				}

				//if (!nCurData)
				//pmainListView->removeItem(i);
			}
			else
				pmainListView->removeItem(i);
		}
		pmainListView->refreshView();
	}
}

void KuiSelserver::selServerCallBack(int _nRegNoIndex,int _nSerNoIndex,int _nMapidx)
{
	char str[128];

	//	CCMenuItemLabel *nCerBox  = (CCMenuItemLabel * )menuItem;
		KIniFile nClentMak;
		if (!nClentMak.Load(CLIENT_VER_FILE))
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			return;
		}

		char nstrmak[64]={0},bstrmak[64]={0};
		ZeroMemory(nstrmak,sizeof(nstrmak));
		ZeroMemory(bstrmak,sizeof(bstrmak));
		nClentMak.GetString("CilentVer","mobilemak","0yUDTM0xXm7ZrAjDj7Gf00Mw72fwnrBv",nstrmak,sizeof(nstrmak));
		nClentMak.Clear();

		dataChecksum njjj;
		char nstrps[64]={0};
		ZeroMemory(nstrps,sizeof(nstrps));
		njjj.SimplyDecrypt(bstrmak,nstrmak);
		njjj.SimplyDecrypt(nstrps,CLIENT_MASK);

		if (!strstr(nstrps,bstrmak))
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);

			return;
		}

		if (nAcclient)
		{
			   KIniFile dwmask;
			   std::string fielDir ="";
#ifdef WIN32
			   fielDir = std::string("data/paklist.ini");
#else
			   fielDir = std::string("data\\paklist.ini");
#endif
			   char nTempstr[128];
			   t_sprintf(nTempstr, "%s", fielDir.c_str());

			   if (!_clientNoNetWork && !dwmask.Load(nTempstr))
			   {
				   t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());
				    this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					return;
			    }
			    dwmask.Clear();

				char downUrlmask[64];
				ZeroMemory(downUrlmask,sizeof(downUrlmask));
				//dwmask.GetString("list","accinfo","",downUrlmask,sizeof(downUrlmask));
				
				char cckey[32];
				t_sprintf(cckey,"Region_%d",_nRegNoIndex-1);   //哪个大区
				char nAddKey[32];
				t_sprintf(nAddKey,"%d_Address",_nSerNoIndex); //哪个gs
				nserlist.GetString(cckey,nAddKey,"",downUrlmask,sizeof(downUrlmask));
				//----开始写入数据 
				KIniFile accinfo;
				if (accinfo.Load(ACC_FILE_PATH, true))
				{
					accinfo.WriteInteger2("info", "reginfo", _nRegNoIndex, _nSerNoIndex);
					accinfo.WriteString("info", "reginfoip", downUrlmask);
					accinfo.Save(ACC_FILE_PATH);
					accinfo.Clear();
				}
				dataChecksum nurlMask;
				char donwPath[64]={0};
				ZeroMemory(donwPath,sizeof(donwPath));
				nurlMask.SimplyDecrypt(donwPath,downUrlmask);
				
				//t_sprintf(donwPath, downUrlmask);
				if (nAcclient->FsGameServerConnectTo(donwPath, 56722))//6666 56722
				{//连接帐号服务器
					//创建接收数据线程
					m_ClientChoices.nServerRegionIndex = _nRegNoIndex;
					m_ClientChoices.nMapidx            = _nMapidx;
					nAcclient->setBreakTheead(false);
					nAcclient->Startup();//启动接收数据线程
					m_bIsClientConnecting=true;
				}
				else
				{
					nAcclient->Cleanup();
					m_bIsClientConnecting=false;
					nAcclient->setBreakTheead(true);
					t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());
					this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					return;
				}
	   }
		else
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		}
    //lay ten server tai day
    
    CCDirector::sharedDirector()->replaceScene( Klogin::scene());
}

void KuiSelserver::mianCancelCallback(CCObject* pSender)
{
	m_ClientChoices.nServerRegionIndex =-1;
	if (nAcclient)
	{
		m_bIsClientConnecting=false;
		m_bIsPlayerInGame =false;
		nAcclient->Cleanup();
		nAcclient->setBreakTheead(true);
		
	}
	CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
}

void KuiSelserver::mianLoginCallback(CCObject* pSender)
{

}

//循环更新虚函数 默认自动调用
void KuiSelserver::update(float delta)
{
}


void KuiSelserver::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}
//
bool KuiSelserver::isFileExist(const char* pFileName)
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

void KuiSelserver::copyData(const char* pFileName)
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

void KuiSelserver::finish()
{

}

bool KuiSelserver::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	return true;
}
void KuiSelserver::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{

}

void KuiSelserver::onTouchCancelled(CCTouch *pTouch, CCEvent *pEvent)
{

}

void KuiSelserver::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{//convertTouchToNodeSpace
   /*CCPoint touchLocation = convertTouchToNodeSpace(pTouch);
   if(CCRect::CCRectContainsPoint(getRect(pSprite), touchLocation))
	{
	   printf("我被点中了!\n");
	}*/
}
/*
//键盘弹出后输入框获得焦点时触发
void KuiSelserver::editBoxEditingDidBegin(ui::EditBox *editBox)
{
	CCLog("begin");
}

//键盘隐藏后输入框失去焦点时触发
void KuiSelserver::editBoxEditingDidEnd(ui::EditBox *editBox)
{
	CCLog("end");
}

//输入框内文本变化时触发
void KuiSelserver::editBoxTextChanged(ui::EditBox *editBox, const std::string &text)
{
	CCLog("change");
}

//按下返回键或点击键盘外的位置时触发（点击当前输入框时不触发）
void KuiSelserver::editBoxReturn(ui::EditBox *editBox)
{
	CCLog("return");
}*/
