#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "KuiNewPlayer.h"
//#include "Klogin.h"
#include "Klogin_f.h"
#include "KTranSence.h"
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
#include "../gamecore/KNpc.h"
#include "../gamecore/KNpcSet.h"
#include "../gamecore/KPlayer.h"
#include "../gamecore/KPlayerSet.h"
#include "../gamecore/KSubWorldSet.h"
#include "../gamescene/KUpdateLayer.h"
#include "../gameui/KuiSelNativePlace.h"
#include "../gameui/KuiShowSprite.h"
#include "../gameui/KuiWarnInfo.h"
extern iCoreShell*	g_pCoreShell; //全局调用
extern KImageStore2 m_ImageStore; //全局调用
//extern KPakList     g_pPakList;
//extern KPakList * g_pPakList;
#include <list>
USING_NS_CC;
KuiNewPlayer::KuiNewPlayer()
{
  m_Status = LL_S_ROLE_LIST_READY; //等待角色进入游戏服务器
  m_Result = LL_R_NOTHING;
  memset(&m_Info, 0, sizeof(m_Info));
  m_Info.Attribute = series_metal;
  m_Info.Gender    = OBJ_G_MALE;
  m_Info.NativePlaceId = nNativePlaceId;
  memset(&m_propTypeInfoTable, 0, sizeof(m_propTypeInfoTable));
  pLoginItem=NULL;
  m_nWidth   = 0;
  m_nHeight  = 0;
  SelbgSprite = NULL;
}

KuiNewPlayer::~KuiNewPlayer()
{
}
CCScene* KuiNewPlayer::scene()
{
	// 'scene' is an autorelease object
	CCScene *scene = CCScene::create();

	// 'layer' is an autorelease object
	KuiNewPlayer *layer = KuiNewPlayer::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

// on "init" you need to initialize your instance
bool KuiNewPlayer::init()
{
	//////////////////////////////
	// 1. super init first
	if ( !CCLayer::init() )
	{
		return false;
	}

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	this->setTouchEnabled(true);
	this->scheduleUpdate();  //遥杆更新调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	char nSprName[128]={0};
	int nFrams=0;

	CCMenuItemImage *pCancelItem=NULL;

	Sprite *bgSprite = NULL;
	KIniFile loginInfo;
	char picPaht[256];
	int ImgType = 0;//0 为spr 1 为jpg
	ZeroMemory(picPaht, sizeof(picPaht));
	if (loginInfo.Load("\\ui\\ui3_800\\uinewlogin\\登陆过程背景窗口.ini"))
	{
		loginInfo.GetString("Login2", "Image", "", picPaht, sizeof(picPaht));
		loginInfo.GetInteger("Login2", "ImgType", 0, &ImgType);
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
				bgSprite = Sprite::create("loginbg_2-9.jpg");//登陆背景
		}
		else
			bgSprite = Sprite::create("loginbg_2-9.jpg");//登陆背景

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
		bgSprite = Sprite::create("loginbg_2-9.jpg");//登陆背景

	//CCSprite *bgSprite=CCSprite::create("loginbg_2-9.jpg");//登陆背景

	float scaleX = visibleSize.width/bgSprite->getContentSize().width;
	bgSprite->setScaleX(scaleX);
	float scaleY_y= visibleSize.height/bgSprite->getContentSize().height; 
	bgSprite->setScaleY(scaleY_y);
	bgSprite->setAnchorPoint(ccp(0,0));
	bgSprite->setPosition(ccp((_pixeSize.width - bgSprite->getContentSize().width * scaleX)/ 2,(_pixeSize.height - bgSprite->getContentSize().height * scaleY_y)/ 2));

	this->addChild(bgSprite,0);

	//登陆选择框 \Spr\Ui3\登入界面\选存档人物\角色
	t_sprintf(m_szPlayerImgPrefix,"%s","\\spr\\Ui3\\loginui\\saverole\\role");//\\Spr\\Ui3\\登入界面\\选存档人物\\角色
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_确定.spr");//\\Spr\\Ui3\\登入界面\\登陆界面_7_角色名.spr
	g_StrLower(nSprName);
	CCTexture2D *SelCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (SelCur)
	{
		SelbgSprite=CCSprite::createWithTexture(SelCur);
		/*float scaleY = _pixeSize.height / SelbgSprite->getContentSize().height;
		SelbgSprite->setScaleX(scaleY);
		float scaleY_y = visibleSize.height / SelbgSprite->getContentSize().height;
		SelbgSprite->setScaleY(scaleY_y);*/
		SelbgSprite->setAnchorPoint(ccp(0, 0));
		//SelbgSprite->setPosition(ccp((_pixeSize.width - SelbgSprite->getContentSize().width)/ 2,_pixeSize.height - visibleSize.height-origin.y));
		SelbgSprite->setPosition(ccp((_pixeSize.width - SelbgSprite->getContentSize().width) / 2, /*(_pixeSize.height - SelbgSprite->getContentSize().height) / 2-*/origin.y));
		this->addChild(SelbgSprite,1);
	}

	//确认按钮
	nFrams=0; //"\\spr\\Ui3\\loginui\\saverole\\ok_9_btn.spr"
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\ok_9_btn.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_确定.spr"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_确定.spr");
	g_StrLower(nSprName);
	CCTexture2D *Login = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if  (Login)
	{	
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pLoginItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture,this,menu_selector(KuiNewPlayer::mainEnterCallback));
	}
	//取消 退到登陆界面
	nFrams=0;
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_取消.spr\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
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
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pCancelItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture,this,menu_selector(KuiNewPlayer::mExit));
	}
	
	//界面动画效果
	   CCNode * yeziSpr = KuiShowSprite::create("\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr",visibleSize.width/2-400,40,this,callfuncN_selector(KuiNewPlayer::closeYeziSprPad));
	   ((KuiShowSprite *)yeziSpr)->setShowVisible(true);
	   ((KuiShowSprite*)yeziSpr)->setUpTime(true);
	   this->addChild(yeziSpr,10);

		CCMenu* pMenu=NULL;
		if (Login && Cancel)
		{
			pMenu = CCMenu::create(pLoginItem,pCancelItem,NULL);
			//pMenu->alignItemsInRows(1,2,3,4,NULL);     //四列一行
			//pMenu->alignItemsVertically();             //竖排排列 alignItemsHorizontally
			pMenu->alignItemsHorizontally();             //横排排列 默认间隔是kDefaultPadding=5??
			pMenu->alignItemsHorizontallyWithPadding(7);//指定横间隔??
			//pMenu->alignItemsVertically();             //默认间隔也是kDefaultPadding=5?
			//pMenu->alignItemsInRows(3,2,1,NULL);  ?
			//pMenu->alignItemsVerticallyWithPadding(20);//指定间隔
			pMenu->setPosition(ccp(371,40));//CCPointMake(0,0)
			SelbgSprite->addChild(pMenu,2);
		}
		 CCMenuItemImage* pjinItem=NULL;
		 CCMenuItemImage* pmuItem=NULL;
		 CCMenuItemImage* pshuiItem=NULL;
         CCMenuItemImage* phuoItem=NULL;
		 CCMenuItemImage* ptuItem=NULL;
		//金
		nFrams=0;
		t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_金.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
		g_StrLower(nSprName);
		CCTexture2D *jinTexture = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
		if (jinTexture)
		{
			char nSprFilePath[64]={0};
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
			CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
			CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			pjinItem = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,this,menu_selector(KuiNewPlayer::mSellistCallBack));
			pjinItem->setNewTag(1);
		}
		//木
		nFrams=0;
		t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_木.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
		g_StrLower(nSprName);
		CCTexture2D *muTexture = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
		if (muTexture)
		{
			char nSprFilePath[64]={0};
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
			CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
			CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			pmuItem = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,this,menu_selector(KuiNewPlayer::mSellistCallBack));
			pmuItem->setNewTag(2);
		}
		//水
		nFrams=0;
		t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_水.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
		g_StrLower(nSprName);
		CCTexture2D *shuiTexture = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
		if (shuiTexture)
		{
			char nSprFilePath[64]={0};
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
			CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
			CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			pshuiItem = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,this,menu_selector(KuiNewPlayer::mSellistCallBack));
			pshuiItem->setNewTag(3);
		}
		//火
		nFrams=0;
		t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_火.spr"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
		g_StrLower(nSprName);
		CCTexture2D *huoTexture = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
		if (huoTexture)
		{
			char nSprFilePath[64]={0};
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
			CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
			CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			phuoItem = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,this,menu_selector(KuiNewPlayer::mSellistCallBack));
			phuoItem->setNewTag(4);
		}
		//土
		nFrams=0;
		t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_土.spr\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
		g_StrLower(nSprName);
		CCTexture2D *tuTexture = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
		if (tuTexture)
		{
			char nSprFilePath[64]={0};
			DWORD nFielpahtdwid = g_FileName2Id(nSprName);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
			CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
			CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
			ptuItem = CCMenuItemImage::createWithTexture(
				pNormalTexture,
				pSelectedTexture,
				pSelectedTexture,this,menu_selector(KuiNewPlayer::mSellistCallBack));
			ptuItem->setNewTag(5);
		}
		//选择人物菜单背景
		CCSprite *nMenuBgSpr = NULL;
		nFrams=0;
		t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");//"\\Spr\\Ui3\\登入界面\\新建角色按钮\\登陆界面_7_选择人物.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
		g_StrLower(nSprName);
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo,sizeof(nSprInfo));
		CCTexture2D *muBgTexture = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
		CCSize m_selSize = SelbgSprite->getTextureRect().size;
		float offsetY=0;
		if (muBgTexture)
		{
			offsetY = m_selSize.height/2+muBgTexture->getContentSize().height/2+250;
			nMenuBgSpr = CCSprite::createWithTexture(muBgTexture);
			nMenuBgSpr->setPosition(ccp(m_selSize.width/2,offsetY));
			SelbgSprite->addChild(nMenuBgSpr,1);
		}
		CCMenu *pselMenu = NULL;
		pselMenu = CCMenu::create(pjinItem,pmuItem,pshuiItem,phuoItem,ptuItem,NULL);
		//pMenu->alignItemsInRows(1,2,3,4,NULL);     //四列一行
		//             //竖排排列 alignItemsHorizontally
		//pMenu->alignItemsHorizontally();             //横排排列 默认间隔是kDefaultPadding=5??
		//pMenu->alignItemsHorizontallyWithPadding(7);//指定横间隔??
		//pMenu->alignItemsVertically();               //默认间隔也是kDefaultPadding=5?
		//pMenu->alignItemsInRows(3,2,1,NULL); 
		pselMenu->alignItemsVertically();
		pselMenu->alignItemsVerticallyWithPadding(30); //指定间隔
		pselMenu->setPosition(ccp(m_selSize.width/2,offsetY-10));           //CCPointMake(0,0)
		SelbgSprite->addChild(pselMenu,2);


		ccColor4B color      = ccc4(255,255,255,0);
		colorSize  = CCSizeMake(200,300);
		nRolePoint = ccp(-300,-100);
		nOffsetY   = 60;

			   // static const char* pszAttribute[series_num] = {"金","木","水","火","土"};
			   // static const char* pszGender[2] = { "男", "女" };
			//	char nInfoKey[64]={0};
				char szFileName[128]={0};
				GetRoleImageName(szFileName,m_szPlayerImgPrefix,OBJ_G_MALE,m_Info.Attribute,0);//2 灰色动画 0选中 1 为一性过渡动画
				//男
				m_Info.Gender=OBJ_G_MALE; //选中男的
				//GetRoleImageName(nCurRoleList[i].nSelPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute,0);//2 灰色动画 0选中 1 为一性过渡动画
				//GetRoleImageName(nCurRoleList[i].nSelGuoDuPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute,1);
				colorLayer_1 = CCLayerColor::create(color);//颜色层
				colorLayer_1->setContentSize(colorSize);
				colorLayer_1->setPosition(ccp(visibleSize.width/2-colorSize.width*1.5-20,_pixeSize.height/2-colorSize.height/2+20));
				this->addChild(colorLayer_1);

				CCPoint curPoint = nRolePoint;
				if (m_Info.Attribute==2)
				{//	//1 为男　2为水系  水男
					curPoint.y -=nOffsetY;
				}

				RoleNode_1 = KuiShowSprite::create(szFileName,curPoint.x,curPoint.y,this,callfuncN_selector(KuiNewPlayer::closeRolePad_1));
				((KuiShowSprite *)RoleNode_1)->setShowVisible(true);
				((KuiShowSprite*)RoleNode_1)->setUpTime(true);
				colorLayer_1->addChild(RoleNode_1);

				//女
				GetRoleImageName(szFileName, m_szPlayerImgPrefix,OBJ_G_FEMALE,m_Info.Attribute,2);
				colorLayer_2 = CCLayerColor::create(color);//颜色层
				colorLayer_2->setContentSize(colorSize);
				colorLayer_2->setPosition(ccp(visibleSize.width/2+colorSize.width/2+20,_pixeSize.height/2-colorSize.height/2+20));
				this->addChild(colorLayer_2);

				RoleNode_2 = KuiShowSprite::create(szFileName,nRolePoint.x,nRolePoint.y,this,callfuncN_selector(KuiNewPlayer::closeRolePad_2));
				((KuiShowSprite *)RoleNode_2)->setShowVisible(true);
				((KuiShowSprite*)RoleNode_2)->setUpTime(true);
				colorLayer_2->addChild(RoleNode_2);

		//创建一个输入框
		ui::Scale9Sprite *pBg = ui::Scale9Sprite::create(); 
		proleNameEditBox = ui::EditBox::create(CCSize(112,24),pBg);
		const ccColor3B nfcolor ={255,255,255};
		if (proleNameEditBox)
		{
			proleNameEditBox->setPlaceHolder("role name");
			proleNameEditBox->setFontColor(nfcolor);
			proleNameEditBox->setFontName(_language_FontPath.c_str());
			proleNameEditBox->setFontSize(16);
			proleNameEditBox->setMaxLength(32);
			proleNameEditBox->setPosition(ccp(180,40));
			proleNameEditBox->setInputMode(ui::EditBox::InputMode::ANY);
			proleNameEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
			//pMoneyEditBox->setDelegate(this);
			//pMoneyEditBox->setDefaultTouchPriority(-128);
			SelbgSprite->addChild(proleNameEditBox,2,500);
		}
	//DrawNode* drawNode = ccDrawNode::create();
	return true;
}

void  KuiNewPlayer::closeYeziSprPad(CCNode* pNode)
{

}


int KuiNewPlayer::GetRoleCount(int& nAdviceChoice)
{
	nAdviceChoice = 0;
	if (m_ClientChoices.szProcessingRoleName[0])
	{
		for (int i = 0; i < m_nNumRole; i++)
		{
			//if (strcmp(m_ClientChoices.szProcessingRoleName, m_RoleList[i].Name) == 0)
			if (g_StrCmp(m_ClientChoices.szProcessingRoleName, m_RoleList[i].Name))
			{
				nAdviceChoice = i;
				break;
			}
		}
	}
	return m_nNumRole;
}
//如果此函数返回值大于零,则表明传入的字符串极可能是繁体
long KuiNewPlayer::_GetBig5Count(char *str)
{
	int lnBIG5 = 0;//用於统计可能是繁体字的汉字个数
	int lnGB = 0;//用於统计可能是简体字的汉字个数
	int liTranLen = strlen(str);

	for(int liT = 0; liT<liTranLen-1; liT++)
	{
		//尾字节40-7E是BGI5码特有的,如果扫描到这种编码说明此字元串是繁体(经测试:有例外,可能是汉字的最後一个编码与英文编码组合而成的)
		if((BYTE)(BYTE)str[liT]>=161 && (BYTE)(BYTE)str[liT]<=254 && (BYTE)(BYTE)str[liT+1]>=64 && (BYTE)(BYTE)str[liT+1]<=126)
		{
			//ccMessageBox_new("1","TEST");
			lnBIG5++;
		}

		if((BYTE)(BYTE)str[liT]>=129 && (BYTE)(BYTE)str[liT]<=160 && (BYTE)(BYTE)str[liT+1]>=64 && (BYTE)(BYTE)str[liT+1]<=126)
		{
			//ccMessageBox_new("2","TEST");
			lnBIG5++;
		}

		/*if((BYTE)(BYTE)str[liT]>=129 && (BYTE)(BYTE)str[liT]<=160 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
		{
			ccMessageBox_new("3","TEST");
			lnBIG5++;
		}*/

		//首字节A4-A9在GB中为日文假名,希腊字母,俄文字母和制表符,正常文本中很少出现,而这个范围是BIG5的常用汉字,所以认为这是BIG5码
		if((BYTE)(BYTE)str[liT]>=164 && (BYTE)(BYTE)str[liT]<=169 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
		{
			//ccMessageBox_new("4","TEST");
			lnBIG5++;
		}

		//GB中首字节AA-AF没有定义,所以首字节位於AA-AF之间,尾字节位於A1-FE的编码几乎100%是BIG5(经测试:没有100%),认为是BIG5码
		/*if((BYTE)(BYTE)str[liT]>=170 && (BYTE)(BYTE)str[liT]<=175 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
			lnBIG5 ++;
		*/
		//首字节C6-D7,尾字节A1-FE在GB中属於一级字库,是常用汉字,而在BIG5中,C6-C7没有明确定义,但通常用来放日文假名和序号,C8-D7属於罕用汉字区,所以可认为是GB码
		//if((BYTE)(BYTE)str[liT]>=196 && (BYTE)(BYTE)str[liT]<=215 && (BYTE)(BYTE)str[liT+1]>=161 && (BYTE)(BYTE)str[liT+1]<=254)
		//	lnGB ++;
	}

	//如果扫描完整个字元串,可能是简体字的数目比可能是繁体字的数目多就认为是简体字不转简(不一定准确)
	//return lnBIG5-lnGB;
	return lnBIG5;
}

/*void KuiNewPlayer::isSimpleOrComplex(std::string str, std::string encode) 
{

if (str.equals(new std::string(str.getBytes(encode), encode))) {
	//System.out.println(str + "---是简体");

}else{
	//System.out.println(str + "---是繁体");
}
*/
//进入游戏
void KuiNewPlayer::mainEnterCallback(CCObject* pSender)
{//
	char str[128] = { 0 };

	if (nAcclient/* && g_pClient*/)
	{
	//开始创建角色
	//开始获取编辑框的内容和 检测字符串
		if  (!proleNameEditBox->getText())
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_NULL_STRING"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		    return;
		}
		//char msg[64];
		//t_sprintf(msg,"地图:%d",m_Info.NativePlaceId);
		//ccMessageBox_new(msg,"提示:");

		char nRoleName[32];
		t_sprintf(nRoleName, "%s", proleNameEditBox->getText());

		int len=0;
	    len = strlen(nRoleName);
		if (len<6 || len>24)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_MIN"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
			return;
		}

		//开始检测禁止的字符串
		//开始检测字符的合法性
		std::string strcheck ="check";
		strcheck +=nRoleName;
		int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0,biaodian=0;

		//std::string strcheck = G2U(strcheck_.c_str());

		for (int i = 0; i < strcheck.length(); i++)
		{
			if (isdigit((unsigned char)strcheck[i]))                        //是否为十进制数字
				count++;
			else if (isspace((unsigned char)strcheck[i]))             //空格
				++spaceNum;
			else if (isupper((unsigned char)strcheck[i]))
				//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper  
				++letter;
			else if (islower((unsigned char)strcheck[i]))
				//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
				++xiaoxie;
			//else if ((unsigned char)strcheck[i] > 0x80)                //中文
			else if(strcheck[i]&0x80)//if(strcheck[0]>=0x80)
				++chineseNum;    //中文
			else//其他得 特殊符号
				++other;
		}

		/*char mesInfo[128];
		t_sprintf(mesInfo, "0:%d,1:%d,2:%d,3:%d,4:%d,5:%d,6:%d", strcheck.length(), count, spaceNum , letter, xiaoxie, chineseNum, other);
		MessageBox(mesInfo,strcheck.c_str());
		return;*/

		
		if (spaceNum>0 || count >0 || other>0)
		{ 	//system("pause");
			t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_STRING"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str,"提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			return;
		} 

		t_sprintf(m_Info.Name, "%s", nRoleName);//将uf8 专成 中文编码然后发送
        //t_sprintf(m_Info.Name,nRoleName);
		if (CreateRole())
		{
			if (pLoginItem)
			    pLoginItem->setEnabled(false);
		}
	}
}

int  KuiNewPlayer::CreateRole()
{
	if (!m_bIsClientConnecting || !nAcclient || m_ClientChoices.nServerRegionIndex<=0)
		return false;

	int nRet = false;
	m_Result = LL_R_NOTHING;

	if (m_Status == LL_S_ROLE_LIST_READY && m_nNumRole < MAX_PLAYER_PER_ACCOUNT &&
		m_Info.Attribute >= 0 && m_Info.Attribute < series_num)
	{
		int nNameLen = strlen(m_Info.Name);	//by tuanln can kiem tra name len dang UTF8 vi du int length = cc_utf8_strlen(nTempBuff);
		if (nNameLen >= 1 && nNameLen < sizeof(m_Info.Name))
		{
			char	Data[sizeof(TProcessData) + sizeof(NEW_PLAYER_COMMAND)];
			TProcessData*	pNetCommand = (TProcessData*)&Data;
			NEW_PLAYER_COMMAND* pInfo = (NEW_PLAYER_COMMAND*)pNetCommand->pDataBuffer;
			pInfo->m_btRoleNo = m_Info.Gender;    //男女
			pInfo->m_btSeries = m_Info.Attribute; //五行
			pInfo->m_NativePlaceId = m_Info.NativePlaceId; //出生地图ID

			memcpy(pInfo->m_szName, m_Info.Name, nNameLen);
			pInfo->m_szName[nNameLen] = '\0';
            //PathFileExists();
			pNetCommand->nProtoId = c2s_newplayer;     //发往bishop
			pNetCommand->nDataLen = sizeof(NEW_PLAYER_COMMAND) - sizeof(pInfo->m_szName) + nNameLen + 1/* sizeof( '\0' ) */;
			pNetCommand->ulIdentity = 0;
			//第几个服务器
			pNetCommand->uSelServer = m_ClientChoices.nServerRegionIndex;//KUiSelServer::GetCurServer();
			//帐号服务器
			nAcclient->SendPackToServer(&Data, sizeof(TProcessData) - sizeof(pNetCommand->pDataBuffer) + pNetCommand->nDataLen);
            //赋值给本地储蓄的角色名
			memcpy(m_ClientChoices.szProcessingRoleName, m_Info.Name, nNameLen);
			m_ClientChoices.szProcessingRoleName[nNameLen] =0;

			m_Status = LL_S_CREATING_ROLE;
			m_Result = LL_R_NOTHING;
			nRet = true;
			//ccMessageBox_new("发包成功","发包成功");
		}
	}
	return nRet;
}

//循环更新虚函数 默认自动调用
void KuiNewPlayer::update(float delta)
{
    size_t nSize = 0;
	const char* pBuffer = NULL;
	if (m_bIsClientConnecting)
	{ //账号服务器
		while (true)
		{
			if (!nAcclient)
				break;
			//无限循环从服务器获取数据小包
			nSize = 0;
			pBuffer = NULL;

			pBuffer = (const char*)nAcclient->GetPackFromServer(nSize);
			if (!(pBuffer && nSize))
				break;
			PROTOCOL_MSG_TYPE*	pMsg = (PROTOCOL_MSG_TYPE*)pBuffer;
			PROTOCOL_MSG_TYPE	Msg  = *pMsg;  //协议头			
			//CCAssert(Msg > s2c_multiserverbegin || Msg < s2c_end,"");
			if  (Msg == s2c_login || Msg == s2c_roleserver_getrolelist_result ||Msg == s2c_notifypl_ayerlogin_hfkqotivbhd || Msg == s2c_rolenewdelresponse)
			     AcceptNetMsg(pMsg);
		}
	}
	//----处理来自游戏服务器的数据----
	if (/*m_bIsGameSevConnecting && */g_pClient)
	{
		while (true)
		{
			if (!g_pClient)	//GS的数据包
				break;
			//无限循环从服务器获取数据小包
			nSize  = 0;
			pBuffer = NULL;
			pBuffer = (const char*)g_pClient->GetPackFromServer(nSize);

			if (!(pBuffer && nSize))
				break;
			PROTOCOL_MSG_TYPE *pMsg = (PROTOCOL_MSG_TYPE*)pBuffer; //当前包
			
			while(pMsg < (PROTOCOL_MSG_TYPE*)(pBuffer + nSize))
			{//帅选数据包
				PROTOCOL_MSG_TYPE Msg = *pMsg;
				// 跨服务器的协议
				if (Msg == s2c_notifyplayerexchange)
				{//转换地图或转服
					//ProcessSwitchGameSvrMsg(pMsg);
					break;
				}
				else if (g_pCoreShell)
				{
					if  (Msg <= s2c_clientbegin ||  Msg >= s2c_end || g_pCoreShell->GetProtocolSize(Msg)==0)
						break;

					g_pCoreShell->NetMsgCallbackFunc(pMsg);          //接受从服务器发来的协议消息

					if (g_pCoreShell->GetProtocolSize(Msg) > 0)
						pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + g_pCoreShell->GetProtocolSize(Msg));
					else //没有限制长度的 -1
						pMsg = (PROTOCOL_MSG_TYPE*)(((char*)pMsg) + PROTOCOL_MSG_SIZE + (*(unsigned short*)(((char*)pMsg) + PROTOCOL_MSG_SIZE)));			
				}
			}
		}
	}
}

CCRect KuiNewPlayer::getRect(CCNode* pNode)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition();
	rc.size       = pNode->getContentSize();
	return rc;
}

void KuiNewPlayer::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{   

	if (m_Result != LL_R_NOTHING)
	{
		if (nAcclient)
		{
			m_bIsPlayerInGame =false;
			m_bIsClientConnecting=false;
			nAcclient->setBreakTheead(true);
			nAcclient->setBufferEmpty();
			nAcclient->Cleanup();	
		}

		if (g_pClient)
		{;
			m_bIsPlayerInGame =false;
			m_bIsGameSevConnecting=false;
			g_pClient->setBreakTheead(true);
			g_pClient->setBufferEmpty();
			g_pClient->Cleanup();
			
			delete g_pClient;
			g_pClient=NULL;
		}
		isthisVer = false;
		CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
		return;
	}

	if (m_Status == LL_S_ENTERING_GAME)
	{//马上跳转画面
		CCDirector::sharedDirector()->replaceScene(KTranSence::scene());
		//CCDirector::sharedDirector()->replaceScene(KgameWorld::scene());
		return;
	}
}
//
bool KuiNewPlayer::isFileExist(const char* pFileName)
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

void KuiNewPlayer::copyData(const char* pFileName)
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

/*
void KuiNewPlayer::onEnter()
{

}

void KuiNewPlayer::onExit()
{

}
//进入后 有 过渡完成
void KuiNewPlayer::onEnterTransitionDidFinish()
{

}*/

//金木水火土 按钮回调
void KuiNewPlayer::mSellistCallBack(CCObject* pSender){
	if (!pSender) return;
	CCMenuItemImage* nCurSelItem = (CCMenuItemImage*)pSender;
	int nSelSeries = nCurSelItem->getNewTag();
	m_Info.Attribute = nSelSeries-1; //0 1 2 3 4
	char szFileName[128]={0};
	if (m_Info.Gender==OBJ_G_MALE) //男
	{//开始更新为 选中状态
		GetRoleImageName(szFileName,m_szPlayerImgPrefix,OBJ_G_MALE,m_Info.Attribute,1);//2 灰色动画 0选中 1 为一性过渡动画
		if (RoleNode_1&&szFileName[0])
		{
			((KuiShowSprite*)RoleNode_1)->setIsCallBack(true);
			((KuiShowSprite*)RoleNode_1)->upSpriteData(szFileName);
		}
		//女为灰色
		GetRoleImageName(szFileName,m_szPlayerImgPrefix,OBJ_G_FEMALE,m_Info.Attribute,2);
		if (RoleNode_2&&szFileName[0])
			((KuiShowSprite*)RoleNode_2)->upSpriteData(szFileName);
	}
	else
	{//开始更新为 选中状 女
		GetRoleImageName(szFileName,m_szPlayerImgPrefix,OBJ_G_FEMALE,m_Info.Attribute,1);
		if (RoleNode_2&&szFileName[0])
		{
			((KuiShowSprite*)RoleNode_2)->setIsCallBack(true);
			((KuiShowSprite*)RoleNode_2)->upSpriteData(szFileName);
		}

		GetRoleImageName(szFileName,m_szPlayerImgPrefix,OBJ_G_MALE,m_Info.Attribute,2);//2 灰色动画 0选中 1 为一性过渡动画
		if (RoleNode_1&&szFileName[0])
			((KuiShowSprite*)RoleNode_1)->upSpriteData(szFileName);
	}

}
void KuiNewPlayer::onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{
	//CCSetIterator it = pTouches->begin();
	//CCTouch* touch = (CCTouch*)(*it);	
	for (auto &item : touches)
	{
		auto touch = item;
		if (touch)
		{
			CCPoint point = this->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(touch->getLocationInView()));
			char szFileName[128] = { 0 };
			for (int i = 0; i < 2; i++)
			{
				switch (i)
				{
				case 0:
				{//男
					if (colorLayer_1 && getRect(colorLayer_1).containsPoint(point))
					{
						m_Info.Gender = OBJ_G_MALE;
						GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_MALE, m_Info.Attribute, 1);
						if (RoleNode_1&&szFileName[0])
						{
							((KuiShowSprite*)RoleNode_1)->setIsCallBack(true);
							((KuiShowSprite*)RoleNode_1)->upSpriteData(szFileName);
						}
						//女的更新为灰色
						GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_FEMALE, m_Info.Attribute, 2);
						if (RoleNode_2&&szFileName[0])
						{
							((KuiShowSprite*)RoleNode_2)->setIsCallBack(false);
							((KuiShowSprite*)RoleNode_2)->upSpriteData(szFileName);
						}
					}
				}
				break;
				case 1:
				{//女
					if (colorLayer_2 && getRect(colorLayer_2).containsPoint(point))
					{
						m_Info.Gender = OBJ_G_FEMALE;
						GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_FEMALE, m_Info.Attribute, 1);
						if (RoleNode_2&&szFileName[0])
						{
							((KuiShowSprite*)RoleNode_2)->setIsCallBack(true);
							((KuiShowSprite*)RoleNode_2)->upSpriteData(szFileName);
						}
						//男的更新为灰色
						GetRoleImageName(szFileName, m_szPlayerImgPrefix, OBJ_G_MALE, m_Info.Attribute, 2);
						if (RoleNode_1&&szFileName[0])
						{
							((KuiShowSprite*)RoleNode_1)->setIsCallBack(false);
							((KuiShowSprite*)RoleNode_1)->upSpriteData(szFileName);
						}
					}
				}
				break;
				default:
					break;
				}
			}
		}
	}
}


void KuiNewPlayer::closeRolePad_1(CCNode* pNode)
{//男
	char szFileName[128]={0};
	GetRoleImageName(szFileName,m_szPlayerImgPrefix,OBJ_G_MALE,m_Info.Attribute,0);
	if (RoleNode_1&&szFileName[0])
	{
		((KuiShowSprite*)RoleNode_1)->upSpriteData(szFileName);
	}
}

void KuiNewPlayer::closeRolePad_2(CCNode* pNode)
{//女
	char szFileName[128]={0};
	GetRoleImageName(szFileName,m_szPlayerImgPrefix,OBJ_G_FEMALE,m_Info.Attribute,0);
	if (RoleNode_2&&szFileName[0])
	{
		((KuiShowSprite*)RoleNode_2)->upSpriteData(szFileName);
	}
}

void KuiNewPlayer::onTouchesMoved(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{

}

void KuiNewPlayer::onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{

}

void KuiNewPlayer::onTouchesCancelled(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{

}

void KuiNewPlayer::mExit(CCObject* pSender){
	nPlaceId=-1;
	nNativePlaceId =-1;
	isthisVer = false;
	if (nAcclient)
	{//断开连接
		m_bIsClientConnecting=false;
		m_bIsPlayerInGame  = false;
		nAcclient->setBreakTheead(true);
		nAcclient->setBufferEmpty();
		nAcclient->Cleanup();
		
	}

	if (g_pClient)
	{
		m_bIsPlayerInGame  = false;
		m_bIsGameSevConnecting=false;
		g_pClient->setBreakTheead(true);
		g_pClient->setBufferEmpty();
		g_pClient->Cleanup();
		
		delete g_pClient;
		g_pClient=NULL;
	}
	//退到 开始登陆界面
	CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
}

void KuiNewPlayer::GetRoleImageName(char* pszName, const char* pszPrefix, unsigned char bGender, unsigned char bAttribute, int nIndex)
{
	//CCAssert(pszName && bAttribute >= series_metal && bAttribute < series_num,"");
	if  (!pszName || bAttribute < series_metal || bAttribute >= series_num)
		return;

	static const char* pszAttribute[series_num] = { "jin","mu","shui","huo","tu" }; // {"金","木","水","火","土"};
	static const char* pszGender[2] = {"man","girl"};// { "男", "女" };
	t_sprintf(pszName,"%s_%s_%s_%d.spr", pszPrefix, pszAttribute[bAttribute],
		(bGender ? pszGender[1] : pszGender[0]), nIndex);  //spr格式 门派 人物spr  角色_系_性别_性别编码
}

void KuiNewPlayer::AcceptNetMsg(void* pMsgData) //循环接受处理消息
{
	if (pMsgData == NULL)  //数据包为空 则返回
		return;
	//ccMessageBox_new("回调成功","GetPackFromServer");
	switch(m_Status)       //发送数据包标识变量
	{
	case LL_S_ACCOUNT_CONFIRMING:  //账号验证
		//ProcessAccountLoginResponse((KLoginStructHead*) (((char*)pMsgData) + PROTOCOL_MSG_SIZE));
		break;
	case LL_S_WAIT_ROLE_LIST:      //等待角色清单
		//ProcessRoleListResponse((TProcessData*)pMsgData);   //接收协议角色信息
		break;
	case LL_S_CREATING_ROLE:       //创建角色
		ProcessCreateRoleResponse((tagNewDelRoleResponse*)pMsgData); //创建角色
		break;
	case LL_S_DELETING_ROLE:       //删除角色
		//ProcessDeleteRoleResponse((tagNewDelRoleResponse*)pMsgData);
		break;
	case LL_S_WAIT_TO_DEL:         //已经取消等待 删除角色
		//ProcessGetRoleResponse((tagNotifyPlayerLogin*)pMsgData);
		break;
	case LL_S_WAIT_TO_LOGIN_GAMESERVER:  //等待链接到服务器
		ProcessToLoginGameServResponse((tagNotifyPlayerLogin*)pMsgData); //调用链接到服务器的函数
		break;
	}
}

//--------------------------------------------------------------------------
//	功能：新建角色列表的响应  接BISHOP 返回的结果
//	状态切换：LL_S_CREATING_ROLE -> LL_S_ROLE_LIST_READY
//--------------------------------------------------------------------------
void KuiNewPlayer::ProcessCreateRoleResponse(tagNewDelRoleResponse* pResponse)
{
	//_ASSERT(m_Status == LL_S_DELETING_ROLE && pResponse != NULL);
//    int rolenewdelresponse = sizeof(tagNewDelRoleResponse);

    int rolenewdelresponse = s2c_rolenewdelresponse;
    int cProtocol = pResponse->cProtocol & PROTOCOL_MSG_SIZE;
	if (pResponse->cProtocol == rolenewdelresponse)
	{
		//	if (strcmp(pResponse->szRoleName, m_Choices.szProcessingRoleName) == 0)	//to be check/* 刘鹏调试版 */
		{//如果和本地的角色不相同 就直接退出
			if (pResponse->bSucceeded)
			{//等待进入游戏
				//g_NetConnectAgent.UpdateClientRequestTime(false);
				m_ClientChoices.bIsRoleNewCreated = true;
				m_Status = LL_S_WAIT_TO_LOGIN_GAMESERVER;
				m_Result = LL_R_NOTHING;
				this->addChild(KuiWarnInfo::ccMessageBox_new("Tạo nhân vật thành công, đang vào game!",""),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			}
			else
			{//创建失败 返回角色列表 还是直接退出？
				//g_NetConnectAgent.UpdateClientRequestTime(true);	//时间归零
				if (pLoginItem)
					pLoginItem->setEnabled(true);

				m_Status = LL_S_ROLE_LIST_READY;
				m_Result = LL_R_INVALID_ROLENAME;
				
				char str[128], str1[128];
				//hien khong the tao nhan vat
				t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_CREATE_FAIL"].c_str()).c_str());
				t_sprintf(str1, "%s", translate(strCoreInfo["G_TITLE_HELP"].c_str()).c_str());
#ifdef WIN32
				MessageBox(str, str1);
#else
				MessageBox(str, str1);
#endif
			}
		}
	}
}

//--------------------------------------------------------------------------
//	功能：准备登陆游戏服务器的响应---无限线程接包-有问题 空包
//	状态切换：LL_S_WAIT_TO_LOGIN_GAMESERVER -> LL_S_ENTERING_GAME
//--------------------------------------------------------------------------
void KuiNewPlayer::ProcessToLoginGameServResponse(tagNotifyPlayerLogin* pResponse)
{
	char str[128], str1[128];

	t_sprintf(str1, "%s", translate(strCoreInfo["G_TITLE_HELP"].c_str()).c_str());

	if (pResponse->cProtocol == s2c_notifypl_ayerlogin_hfkqotivbhd)  ///bishop 传过来的协议头
	{	
		char pzAc[32]={0};
		for (int k = 0; k < 32;k++)
		{
			pzAc[k] = ~m_ClientChoices.Account[k];
		}	

		if (!pResponse->bPermit &&(pResponse->nIPAddr==0 || pResponse->nPort==0))
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号

			t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_BUSY"].c_str()).c_str());

			//this->addChild(KuiWarnInfo::ccMessageBox_new("当前服务器处理预建立角色状态,不能登陆","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
			return;
		}

		if (!pResponse->bPermit)
		{
			//ReturnToIdle();
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号

			t_sprintf(str, "%s", translate(strCoreInfo["G_CONNECT_GAMESERVER_IS_CONNECTING"].c_str()).c_str());

			//this->addChild(KuiWarnInfo::ccMessageBox_new("正在尝试打开账号","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
			return;
		}

/*		if (!isthisVer)
		{
			m_Result = LL_R_INVALID_PROTOCOLVERSION; //卡号 正在尝试打开账号

			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());

			//this->addChild(KuiWarnInfo::ccMessageBox_new("版本不对","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
			return;
		}
*/

		if (!isthisVer)
		{
			m_Result = LL_R_INVALID_PROTOCOLVERSION;
			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
			MessageBox(str, str1);
			return;
		}

		/*if (strcmp((const char*)pResponse->szRoleName, m_ClientChoices.szProcessingRoleName) == 0
			&& strcmp((const char*)pResponse->szAccountName, pzAc) == 0)*/
		if (g_StrCmp((const char*)pResponse->szRoleName, m_ClientChoices.szProcessingRoleName)&&
			g_StrCmp((const char*)pResponse->szAccountName, pzAc))
		{
			//g_NetConnectAgent.UpdateClientRequestTime(true); //时间归零
			if (NULL==g_pClient)
			{
				const size_t bufferSize           = 1024;   //Scoket决定发包的大小 分配的内存(m_bufferSize > 0) ? m_bufferSize : (1024*64);
				const size_t bufferSize_Cache     = 1024*512; //分配的内存 读包 接包的缓存大小
				const size_t maxFreeBuffers	      = 1024;        //Scoket保留的数量
				const size_t maxFreeBuffers_Cache = 2;        //读包 接包的缓存 保留的数量
				g_pClient     = new CGameClient(maxFreeBuffers,maxFreeBuffers_Cache,bufferSize_Cache,bufferSize,1); //2,2   8
			}
			
		    if (g_pClient)
			{//(const unsigned char*)&pResponse->nIPAddr
				const unsigned char* pIpAddress = (const unsigned char*)&pResponse->nIPAddr;
				char Address[128]={0}; //IP地址
				t_sprintf(Address, "%d.%d.%d.%d", pIpAddress[0], pIpAddress[1],pIpAddress[2], pIpAddress[3]);
			    if (g_pClient->FsGameServerConnectTo(Address,pResponse->nPort))
				{
					g_pClient->setBreakTheead(false);
					g_pClient->Startup();
					m_bIsGameSevConnecting = true;	             //服务器已经链接
					
					tagLogicLogin ll;
					ll.cProtocol = c2s__loginfs_kfjghtueodnchsf; //通知GS服务器开始登陆	  赋值我网络号号给角色
					
					GUID* pGuid = &pResponse->guid;//服务器端唯一的标示
					memcpy(&ll.guid,pGuid,sizeof(GUID));
					//ll.model = 0; 
					if (!g_pClient->SendPackToServer(&ll,sizeof(tagLogicLogin)))
					{
						m_Result = LL_R_CONNECT_SERV_BUSY; //卡号 正在尝试打开账号

						t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());

						//this->addChild(KuiWarnInfo::ccMessageBox_new("连接服务器失败","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
#ifdef WIN32
						MessageBox(str, str1);
#else
						MessageBox(str, str1);
#endif
						return;
					}
					//开始断开网关的连接
					if (nAcclient)
					{
						m_bIsClientConnecting =false;
						nAcclient->setBreakTheead(true);
						nAcclient->setBufferEmpty();
						nAcclient->Cleanup(true); //只杀掉线程，不断开连接
						nAcclient->Shutdown();
						
						//nAcclient->Release();
						//delete nAcclient;
						//nAcclient = NULL;
					}

					/*if (nAcclient)
					{
						nAcclient->Cleanup();
						nAcclient->Release();
						nAcclient = NULL;
					}*/
					m_Status = LL_S_ENTERING_GAME;//正在进入游戏中
					m_Result = LL_R_NOTHING;  //连接成功了
				}
				else
				{//连接失败
					m_Result = LL_R_CONNECT_FAILED;

					t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());

					//this->addChild(KuiWarnInfo::ccMessageBox_new("连接服务器失败","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
#ifdef WIN32
					MessageBox(str, str1);
#else
					MessageBox(str, str1);
#endif
				}
			}
			// 断开与网关的连接
			//g_NetConnectAgent.DisconnectClient();
		}
		else
		{
			//ReturnToIdle();
			m_Result = LL_R_SERVER_SHUTDOWN; //提示服务器满员或离线中

			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());

			//this->addChild(KuiWarnInfo::ccMessageBox_new("连接服务器失败","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
		}
	}
}

CCAnimation* KuiNewPlayer::creatSpranimation(int nindex,int isLoop,bool isforever)
{
	char szFileName[128];
	int nFrams=0;
	char nInfoKey[32];
	t_sprintf(nInfoKey,"%d_%d_%d",m_Info.Attribute,m_Info.Gender,nindex);//五行,男女，那个动画
	CCAnimation*animation=NULL;
	animation = CCAnimationCache::sharedAnimationCache()->animationByName(nInfoKey);
	if (animation)
	{
		//ccMessageBox_new("存在","存在");
		return animation;
	}

	GetRoleImageName(szFileName, m_szPlayerImgPrefix,m_Info.Gender,m_Info.Attribute,nindex);
	g_StrLower(szFileName);
	_getinidata.findinidata_new(szFileName,0,&m_nWidth,&m_nHeight,&nFrams);
	char nySprFilePath[64]={0};
    animation = CCAnimation::create();//创建一个动画
	DWORD nFielpahtdwid = g_FileName2Id(szFileName);
	int j;
	for (j=0;j<nFrams;j++)
	{   
		t_sprintf(nySprFilePath,"%u-%d",nFielpahtdwid,j);  
		animation->addSpriteFrameWithSprName(nySprFilePath);//往这个动画增加纹理帧
	}
	//设置动画帧的时间间隔
	animation->setDelayPerUnit(0.10f);
	//设置播放循环 一直播放 为-1
	animation->setLoops(isLoop);
	//设置动画结束后恢复到第一帧 setRestoreOriginalFrame
	animation->setRestoreOriginalFrame(isforever);
	// 创建一个永远循环的动画
	//Roleanimatea = CCAnimate::create(animation);
	//加入动画缓存
	CCAnimationCache::sharedAnimationCache()->addAnimation(animation,nInfoKey); //加入缓存
	return animation;
}