#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "KuiSelPlayer_new.h"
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

KuiSelPlayer_new::KuiSelPlayer_new()
{
	RoleNode_1=NULL;
	RoleNode_2=NULL;
	RoleNode_3=NULL;
	m_sprCount = 0;
	m_nWidth   = 0;
	m_nHeight  = 0;
	clicked    = false;
	SelbgSprite =NULL;
	m_Status = LL_S_ROLE_LIST_READY; //等待角色进入游戏服务器
	m_Result = LL_R_NOTHING;
	m_CurSelIndex = 0;
	ZeroMemory(nCurRoleList,sizeof(KRoleInfo_)*MAX_PLAYER_PER_ACCOUNT);
	ZeroMemory(nStateSel,sizeof(KRoleSelState)*MAX_PLAYER_PER_ACCOUNT);
	nDownTime  = 0;
	colorLayer_1=NULL;
	colorLayer_2=NULL;
	colorLayer_3=NULL;
	m_bScrolling=false;
}

KuiSelPlayer_new::~KuiSelPlayer_new()
{

}

Scene* KuiSelPlayer_new::scene()
{
	// 'scene' is an autorelease object
	Scene *scene = Scene::create();

	// 'layer' is an autorelease object
	KuiSelPlayer_new *layer = KuiSelPlayer_new::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

// on "init" you need to initialize your instance
bool KuiSelPlayer_new::init()
{
	//////////////////////////////
	// 1. super init first
	if ( !CCLayer::init() )
	{
		return false;
	}
	
	setTouchEnabled(true);

	char nSprName[128]={0};
	int nFrams=0;
	CCMenuItemImage *pCancelItem=NULL;
	CCMenuItemImage *pLoginItem=NULL;
	CCMenuItemImage *pGameConfigItem=NULL;
	CCMenuItemImage *pOpenRepItem=NULL;

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	pRoela = LabelTTF::create("", _language_FontPath, 12);
	pRoelb = LabelTTF::create("", _language_FontPath, 12);
	pRoelc = LabelTTF::create("", _language_FontPath, 12);
	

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



	//Sprite *bgSprite=Sprite::create("loginbg_2-9.jpg");//登陆背景
	float scaleX = visibleSize.width/bgSprite->getContentSize().width;
	bgSprite->setScaleX(scaleX);
	float scaleY_y= visibleSize.height/bgSprite->getContentSize().height; 
	bgSprite->setScaleY(scaleY_y);

	//使资源居中
	bgSprite->setAnchorPoint(ccp(0,0));
	bgSprite->setPosition(ccp((_pixeSize.width - bgSprite->getContentSize().width * scaleX)/ 2,(_pixeSize.height - bgSprite->getContentSize().height * scaleY_y)/ 2));
	bgSprite->setGlobalZOrder(-1);
	this->addChild(bgSprite,-1);

	//float m_Scalex,m_Scaley; //与背景 屏幕大小的缩放比例
	//登陆选择框 \Spr\Ui3\登入界面\选存档人物\角色
	t_sprintf(m_szPlayerImgPrefix, "%s", "\\spr\\Ui3\\loginui\\saverole\\role"); //"\\Spr\\Ui3\\登入界面\\选存档人物\\角色"  "\\spr\\Ui3\\loginui\\saverole\\role"
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\登入界面\\登陆界面_9_长边框.spr");//"\\Spr\\Ui3\\登入界面\\登陆界面_9_长边框.spr"  "\\spr\\Ui3\\loginui\\longin_9_big_b.spr"
	g_StrLower(nSprName);
	CCTexture2D *SelCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (SelCur)
	{
		SelbgSprite=CCSprite::createWithTexture(SelCur);
		/*float scaleY = _pixeSize.height/SelbgSprite->getContentSize().height;
		SelbgSprite->setScaleX(scaleY);
		float scaleY_y= visibleSize.height/SelbgSprite->getContentSize().height; 
		SelbgSprite->setScaleY(scaleY_y);*/

		SelbgSprite->setAnchorPoint(ccp(0,0));
		SelbgSprite->setPosition(ccp((_pixeSize.width - SelbgSprite->getContentSize().width)/ 2, origin.y));
		m_sprCount++;
		this->addChild(SelbgSprite);
	}

	char	szInfo[128] = "";
	char	szVipInfo[128] = "";
	unsigned int 	dwLifeTime = m_LeftTime;  //账号的剩余时间
	unsigned int  	dwExtPiont = m_ExtPiont;
	int		nDays, nHours, nMinutes;
	nDays = dwLifeTime / 86400;   //有多少天
	dwLifeTime -= nDays * 86400;        //剩余多少秒
	nHours = dwLifeTime / 3600;    //有多少个小时
	dwLifeTime -= nHours * 3600;        //剩余多少秒
	nMinutes = dwLifeTime / 60;      //有多少分钟
	dwLifeTime -= nMinutes * 60;        //剩余多少秒

	if (m_VipType == 0)
	{//包月会员
		t_sprintf(szVipInfo,"%s %s", translate(strCoreInfo["G_SEL_PLAYER_LEFT_TIME"].c_str()).c_str(), translate(strCoreInfo["Label_Time_d_h_m"].c_str()).c_str(), nDays, nHours, nMinutes);
	}
	else if (m_VipType == 1)
	{//点卡会员
		t_sprintf(szVipInfo,"%s", translate(strCoreInfo["G_SEL_PLAYER_POINT"].c_str()).c_str(), dwExtPiont);
	}
	else
	{
		t_sprintf(szVipInfo, translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
	}

	
	_vipInfo = Label::createWithTTF(translate(szVipInfo).c_str(), _language_FontPath, __FontSize, CCSizeMake(0, 0), TextHAlignment::LEFT);
	
	_vipInfo->enableOutline(ccColor4B::BLACK, 1);
	_vipInfo->setPosition(Vec2(SelbgSprite->getContentSize().width/2+220,40));
	SelbgSprite->addChild(_vipInfo);
	//Size size_ = Director::getInstance()->getWinSize();
	/*_camera = Camera::createPerspective(30.0f, winsize.width / winsize.height, 1.0f, 1000.0f);
	_camera->setPosition3D(Vec3(0.0f, 0.0f, 100.0f));
	_camera->lookAt(Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	_camera->setCameraFlag(CameraFlag::USER1);
	this->addChild(_camera);*/

	//_camera = (Camera *)Camera::getDefaultCamera();// getVisitingCamera();
	//CameraFlag aaaa = CameraFlag::DEFAULT;
	//if (_camera)
	//{
	//	//_camera->initPerspective(30.0f, winsize.width / winsize.height, 1.0f, 1000.0f);
	//	//_camera->setPosition3D(Vec3(0.0f, 0.0f, 100.0f));
	//	//_camera->lookAt(Vec3(0.0f, 0.0f, 0.0f), Vec3(0.0f, 1.0f, 0.0f));
	//	aaaa=_camera->getCameraFlag();
	//	//_camera->setCameraFlag(CameraFlag::USER1);
	//    //MessageBox("3D","3D");
	//}

	//auto rootps = PUParticleSystem3D::create("lineStreak.pu", "pu_mediapack_01.material"); //, "pu_mediapack_01.material"
	//rootps->setCameraMask((unsigned short)aaaa); //设置在哪个相机可见
	//rootps->setScale(5.0f);
	//rootps->setPosition(Vec2(visibleSize.width/2, visibleSize.height/2));
	////rootps->runAction(RepeatForever::create(Sequence::create(rotate, nullptr)));
	//rootps->startParticleSystem();
	////rootps->setGlobalZOrder(1000);
	//this->addChild(rootps);



	//确认按钮
	nFrams=0; //"\\spr\\Ui3\\loginui\\saverole\\ok_9_btn.spr"
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\ok_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_确定.spr");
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
			pSelectedTexture,this,menu_selector(KuiSelPlayer_new::mainEnterCallback));
	}
	//新建角色
	nFrams=0;
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\newrole_9_btn.spr");//"\\spr\\Ui3\\loginui\\saverole\\newrole_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_新建角色.spr");
	g_StrLower(nSprName);
	CCTexture2D *GameConfig = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (GameConfig)
	{
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pGameConfigItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture,this,menu_selector(KuiSelPlayer_new::mainNewCallback));
	}
	//删除角色
	nFrams=0;
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\delrole_9_btn.spr");//"\\spr\\Ui3\\loginui\\saverole\\delrole_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_删除角色.spr");
	g_StrLower(nSprName);
	CCTexture2D *Rep = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (Rep)
	{
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		CCTexture2D *pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,2);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pOpenRepItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pSelectedTexture,this,menu_selector(KuiSelPlayer_new::mainDelCallback));
	}
	//取消 退到登陆界面
	nFrams=0;
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\spr\\Ui3\\loginui\\saverole\\cancel_9_btn.spr");//"\\Spr\\Ui3\\登入界面\\选存档角色按钮\\登陆界面_9_取消.spr");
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
			pSelectedTexture,this,menu_selector(KuiSelPlayer_new::mExit));
	}
	
	//界面动画效果 t_sprintf(nSprName, "%s","\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr");
	CCNode * yeziSpr = KuiShowSprite::create("\\Spr\\Ui3\\登入界面\\界面小动画\\叶子飘过.spr",visibleSize.width/2-400,40,this,callfuncN_selector(KuiSelPlayer_new::closeYeziSprPad));
	((KuiShowSprite *)yeziSpr)->setShowVisible(true);
	((KuiShowSprite*)yeziSpr)->setUpTime(true);
	this->addChild(yeziSpr,10);

		CCMenu* pMenu=NULL;
		if (Login && Cancel)
		{
			pMenu = CCMenu::create(pLoginItem,pGameConfigItem,pOpenRepItem,pCancelItem,NULL);
				//pMenu->alignItemsInRows(1,2,3,4,NULL);     //四列一行
				//pMenu->alignItemsVertically();             //竖排排列 alignItemsHorizontally
			pMenu->alignItemsHorizontally();             //横排排列 默认间隔是kDefaultPadding=5??
			pMenu->alignItemsHorizontallyWithPadding(5);//指定横间隔??
				//pMenu->alignItemsVertically();             //默认间隔也是kDefaultPadding=5?
				//pMenu->alignItemsInRows(3,2,1,NULL);  ?
				//pMenu->alignItemsVerticallyWithPadding(20);//指定间隔
			pMenu->setPosition(ccp(246,40));//CCPointMake(0,0)
			SelbgSprite->addChild(pMenu,2);
		}
	    ccColor4B color      = ccc4(255,255,255,0);
		colorSize  = CCSizeMake(200,300);
		nRolePoint = ccp(-300,-100);
		nOffsetY   = 60;
		if (m_nNumRole>0)
		{//如果角色大于零的 就开始创建精灵
			static const char* pszAttribute[series_num] = { "jin","mu","shui","huo","tu" }; //{"金","木","水","火","土"};
			static const char* pszGender[2] = { "man","girl" };//{ "男", "女" };
			for (int i = 0; i < m_nNumRole; i++)
			{
				char nInfo[64]={0};
				char szNoSelFileName[128]={0};
				t_sprintf(nCurRoleList[i].Name,"%s",m_RoleList[i].Name);       //姓名
				nCurRoleList[i].nLevel    = m_RoleList[i].nLevel;
				nCurRoleList[i].Attribute = m_RoleList[i].Attribute;
				nCurRoleList[i].Gender    = m_RoleList[i].Gender;
				t_sprintf(nInfo,"%d%s",m_RoleList[i].nLevel," 级");           //等级
				m_Gender[i]               = m_RoleList[i].Gender;        //性别
				m_Attribute[i]            = m_RoleList[i].Attribute;     //五行属性
				GetRoleImageName(nCurRoleList[i].nNoSelPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute,2);//2 灰色动画 0选中 1 为一性过渡动画
				nFrams=0;
				//g_StrLower(nCurRoleList[i].nNoSelPicPaht);
				//t_sprintf(nCurRoleList[i].nNoSelPicPaht,szNoSelFileName);
				GetRoleImageName(nCurRoleList[i].nSelPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute,0);//2 灰色动画 0选中 1 为一性过渡动画
				GetRoleImageName(nCurRoleList[i].nSelGuoDuPicPaht, m_szPlayerImgPrefix, m_RoleList[i].Gender, m_RoleList[i].Attribute,1);
				//角色1 默认是不选择的spr
				if  (!nCurRoleList[i].nNoSelPicPaht[0]) continue;
				if (i == 0)
				{//颜色层  精灵曾 
					colorLayer_1 = CCLayerColor::create(color);//颜色层
					colorLayer_1->setContentSize(colorSize);
					colorLayer_1->setPosition(ccp(origin.x+visibleSize.width/2-colorSize.width*1.5-20,/*origin.y+*/_pixeSize.height/2-colorSize.height/2+20));
					this->addChild(colorLayer_1);

					CCString* msg = CCString::createWithFormat("%s\n %s,%s,%s", translate(nCurRoleList[i].Name).c_str(), translate(pszGender[m_Gender[i]]).c_str(), translate(nInfo).c_str(), translate(pszAttribute[m_Attribute[i]]).c_str());
					pRoela->setPosition(ccp(180,80));
					pRoela->setString(msg->getCString());//名字
					ccColor3B nColor={255,255,0};
					pRoela->setColor(nColor);
					SelbgSprite->addChild(pRoela,2);

					CCPoint curPoint = nRolePoint;
					if (nCurRoleList[i].Gender==0 &&  nCurRoleList[i].Attribute==2)
					{//	//1 为男　2为水系  水男
						curPoint.y -=nOffsetY;
					}
				
					RoleNode_1 = KuiShowSprite::create(nCurRoleList[i].nNoSelPicPaht,curPoint.x,curPoint.y,this,callfuncN_selector(KuiSelPlayer_new::closeRolePad_1));
					((KuiShowSprite *)RoleNode_1)->setShowVisible(true);
					((KuiShowSprite*)RoleNode_1)->setUpTime(true);
					colorLayer_1->addChild(RoleNode_1);
					nStateSel[i].nSelState =SEL_NO_STATE;
				}
				//角色2
				if (i == 1)
				{
					colorLayer_2 = CCLayerColor::create(color);//颜色层
					colorLayer_2->setContentSize(colorSize);
					this->addChild(colorLayer_2);
					colorLayer_2->setPosition(ccp(origin.x+visibleSize.width/2-colorSize.width/2,/* origin.y+*/_pixeSize.height/2-colorSize.height/2+20));
					
					CCString* msg = CCString::createWithFormat("%s\n %s,%s,%s", translate(nCurRoleList[i].Name).c_str(), translate(pszGender[m_Gender[i]]).c_str(), translate(nInfo).c_str(), translate(pszAttribute[m_Attribute[i]]).c_str());
					pRoelb->setPosition(ccp(400,80));
					pRoelb->setString(msg->getCString());
					ccColor3B nColor={255,255,0};
					pRoelb->setColor(nColor);
					SelbgSprite->addChild(pRoelb,2);
					//开始增加ｓｐｒ
					CCPoint curPoint = nRolePoint;
					if (nCurRoleList[i].Gender==0 &&  nCurRoleList[i].Attribute==2)
					{//	//1 为男　2为水系  水男
						curPoint.y -=nOffsetY;
					}

					RoleNode_2 = KuiShowSprite::create(nCurRoleList[i].nNoSelPicPaht,curPoint.x,curPoint.y,this,callfuncN_selector(KuiSelPlayer_new::closeRolePad_2));
					((KuiShowSprite *)RoleNode_2)->setShowVisible(true);
					((KuiShowSprite*)RoleNode_2)->setUpTime(true);
					colorLayer_2->addChild(RoleNode_2);
					nStateSel[i].nSelState =SEL_NO_STATE;
					//RoleNode_1
				}
				//角色3
				if (i == 2)
				{
					colorLayer_3 = CCLayerColor::create(color);//颜色层
					colorLayer_3->setContentSize(colorSize);
					this->addChild(colorLayer_3);
					colorLayer_3->setPosition(ccp(origin.x+visibleSize.width/2+colorSize.width/2+20,/*origin.y+*/_pixeSize.height/2-colorSize.height/2+20));
					
					CCString* msg = CCString::createWithFormat("%s\n %s,%s,%s", translate(nCurRoleList[i].Name).c_str(), translate(pszGender[m_Gender[i]]).c_str(), translate(nInfo).c_str(), translate(pszAttribute[m_Attribute[i]]).c_str());
					pRoelc->setPosition(ccp(630,80));
					pRoelc->setString(msg->getCString());
					ccColor3B nColor={255,255,0};
					pRoelc->setColor(nColor);
					SelbgSprite->addChild(pRoelc,2);
					CCPoint curPoint = nRolePoint;
					if (nCurRoleList[i].Gender==0 &&  nCurRoleList[i].Attribute==2)
					{//	//1 为男　2为水系  水男
						curPoint.y -=nOffsetY;
					}
					RoleNode_3 = KuiShowSprite::create(nCurRoleList[i].nNoSelPicPaht,curPoint.x,curPoint.y,this,callfuncN_selector(KuiSelPlayer_new::closeRolePad_3));
					((KuiShowSprite *)RoleNode_3)->setShowVisible(true);
					((KuiShowSprite*)RoleNode_3)->setUpTime(true);
					colorLayer_3->addChild(RoleNode_3);
					nStateSel[i].nSelState =SEL_NO_STATE;
				}
			}
		}
	this->scheduleUpdate();  //遥杆更新调用函数
	this->setTouchMode(Touch::DispatchMode::ONE_BY_ONE); //禁止多点触摸

	auto listener = EventListenerTouchOneByOne::create();
	listener->onTouchBegan = CC_CALLBACK_2(KuiSelPlayer_new::onTouchBegan, this);
	listener->onTouchMoved = CC_CALLBACK_2(KuiSelPlayer_new::onTouchMoved, this);
	listener->onTouchEnded = CC_CALLBACK_2(KuiSelPlayer_new::onTouchEnded, this);
	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

	return true;

	//auto listener = EventListenerTouchAllAtOnce::create();
}

void  KuiSelPlayer_new::closeRolePad_1(CCNode* pNode)
{//角色１的回调
	if  (RoleNode_1 && nStateSel[0].nSelState==SEL_NO_STATE) //开始更新动画
	{
		//((KuiShowSprite*)RoleNode_1)->setIsCallBack(true);
		((KuiShowSprite*)RoleNode_1)->upSpriteData(nCurRoleList[0].nSelPicPaht);		
	}
}

void  KuiSelPlayer_new::closeRolePad_2(CCNode* pNode)
{
	if  (RoleNode_2 && nStateSel[1].nSelState==SEL_NO_STATE) //开始更新动画
	{
		//((KuiShowSprite*)RoleNode_1)->setIsCallBack(true);
		((KuiShowSprite*)RoleNode_2)->upSpriteData(nCurRoleList[1].nSelPicPaht);		
	}
}

void  KuiSelPlayer_new::closeRolePad_3(CCNode* pNode)
{
	if  (RoleNode_3 && nStateSel[2].nSelState==SEL_NO_STATE) //开始更新动画
	{
		//((KuiShowSprite*)RoleNode_1)->setIsCallBack(true);
		((KuiShowSprite*)RoleNode_3)->upSpriteData(nCurRoleList[2].nSelPicPaht);		
	}
}

 void  KuiSelPlayer_new::closeYeziSprPad(CCNode* pNode)
 {

 }
//新建立角色
void KuiSelPlayer_new::mainNewCallback(CCObject* pSender)
{
	int nSel;
	if (GetRoleCount(nSel) < MAX_PLAYER_PER_ACCOUNT)
	{//打开新建立角色窗口
		Director::getInstance()->replaceScene(KuiSelNativePlace::scene());
	}
}

int KuiSelPlayer_new::GetRoleCount(int& nAdviceChoice)
{
	nAdviceChoice = 0;
	if (m_ClientChoices.szProcessingRoleName[0])
	{
		for (int i = 0; i < m_nNumRole; ++i)
		{
		//	if (strcmp(m_ClientChoices.szProcessingRoleName, m_RoleList[i].Name) == 0)
			if (g_StrCmp(m_ClientChoices.szProcessingRoleName, m_RoleList[i].Name))
			{
				nAdviceChoice = i;
				break;
			}
		}
	}
	return m_nNumRole;
}
//删除角色
void KuiSelPlayer_new::mainDelCallback(CCObject* pSender)
{
	if (nAcclient) //fix by tuanln mo tinh nang xoa nhan vat
    {
        //nAcclient->Cleanup();
        //m_bIsClientConnecting=false;

        char pzAc[32]={0};
        for (int k = 0; k < 32;k++)
        {
            pzAc[k] = ~m_ClientChoices.Account[k];
        }

        tagDBDelPlayer NetCommand;
        NetCommand.cProtocol = c2s_roleserver_deleteplayer;
        t_sprintf(NetCommand.szRoleName, "%s", nCurRoleList[m_CurSelIndex].Name);
        t_sprintf(NetCommand.szAccountName, "%s", pzAc);
        t_sprintf(NetCommand.Password.szPassword, "%s", "123456");
        nAcclient->SendPackToServer(&NetCommand, sizeof(tagDBDelPlayer));
    }

	//CCDirector::sharedDirector()->replaceScene(KUpdateLayer::scene());
}
//进入游戏
void KuiSelPlayer_new::mainEnterCallback(CCObject* pSender)
{//
	if (nAcclient/* && g_pClient*/)
	{
		if (pSender)
			((CCMenuItemImage *)pSender)->setEnabled(false);

		EnterGame();
	}
}

//循环更新虚函数 默认自动调用
void KuiSelPlayer_new::update(float delta)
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
			if  (Msg == s2c_login || Msg == s2c_roleserver_getrolelist_result || Msg == s2c_notifypl_ayerlogin_hfkqotivbhd || Msg == s2c_rolenewdelresponse) {
//#ifndef WIN32

//#endif
				AcceptNetMsg(pMsg);
			}
		}
	}
	//----处理来自游戏服务器的数据----
	if (m_bIsGameSevConnecting && g_pClient)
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
//#ifndef WIN32

//#endif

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

CCRect KuiSelPlayer_new::getRect(CCNode* pNode)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition();
	rc.size       = pNode->getContentSize();
	return rc;
}


void KuiSelPlayer_new::onBack() {
	Director::getInstance()->replaceScene(Klogin_f::scene());
}

void KuiSelPlayer_new::onSuccess() {

	Director::getInstance()->replaceScene(KgameWorld::scene());
}


void KuiSelPlayer_new::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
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
		{
			m_bIsPlayerInGame =false;
			m_bIsGameSevConnecting=false;
			g_pClient->setBreakTheead(true);
			g_pClient->setBufferEmpty();
			g_pClient->Cleanup();
			
			delete g_pClient;
			g_pClient=NULL;
		}
		if  (m_Result==LL_R_INVALID_PROTOCOLVERSION)
		{//版本不队
			char str[128], str1[128];
			t_sprintf(str1, "%s", translate(strCoreInfo["G_TITLE_HELP"].c_str()).c_str());
			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
			//this->addChild(KuiWarnInfo::ccMessageBox_new("版本不对","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
		}
		onBack();
		return;
	}

	if (m_Status == LL_S_ENTERING_GAME)
	{//马上跳转画面
		onSuccess();
		return;
	}
}



bool KuiSelPlayer_new::onTouchBegan(CCTouch * touch, CCEvent *pEvent)
{
	//CCSetIterator it = pTouches->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	//CCPoint location = touch->getLocation();//目的的坐标?屏幕点击处
	CCPoint point = this->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(touch->getLocationInView()));
	//CCRect rect = CCRectMake(0,0, visibleSize.width, visibleSize.height);
	//m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	//有三个层
	for (int i = 0;i < 3; i++)
	{ 

		switch(i)
		{
		case 0:
			{
				if  (colorLayer_1 && getRect(colorLayer_1).containsPoint(point))
				{
					if  (RoleNode_1 && nStateSel[i].nSelState==SEL_NO_STATE) //开始更新动画
					{
						m_CurSelIndex=i;
						((KuiShowSprite*)RoleNode_1)->setIsCallBack(true);
						((KuiShowSprite*)RoleNode_1)->upSpriteData(nCurRoleList[i].nSelGuoDuPicPaht);		
					}
					if  (RoleNode_2) //开始更新动画
					{
						((KuiShowSprite*)RoleNode_2)->setIsCallBack(false);
						nStateSel[1].nSelState=SEL_NO_STATE;
						((KuiShowSprite*)RoleNode_2)->upSpriteData(nCurRoleList[1].nNoSelPicPaht);		
					}

					if  (RoleNode_3) //开始更新动画
					{
						((KuiShowSprite*)RoleNode_3)->setIsCallBack(false);
						nStateSel[2].nSelState=SEL_NO_STATE;
						((KuiShowSprite*)RoleNode_3)->upSpriteData(nCurRoleList[2].nNoSelPicPaht);		
					}

					if (nDownTime)
					{ 
						m_CurSelIndex=i;
						long long nBackTime = nDownTime;
						nDownTime = getCurTime();
						if ((nDownTime-nBackTime) < 200)
						{//是双击
							nDownTime =0;
							EnterGame();
							return true;
						}
						else
							nDownTime =getCurTime();
					}
					else
						nDownTime= getCurTime();
				}
			}
			break;
		case 1:
			{
				if  (colorLayer_2 && getRect(colorLayer_2).containsPoint(point))
				{
					if  (RoleNode_1) //开始更新动画
					{
						((KuiShowSprite*)RoleNode_1)->setIsCallBack(false);
						nStateSel[0].nSelState=SEL_NO_STATE;
						((KuiShowSprite*)RoleNode_1)->upSpriteData(nCurRoleList[0].nNoSelPicPaht);		
					}
					if  (RoleNode_2 && nStateSel[i].nSelState==SEL_NO_STATE) //开始更新动画
					{
						m_CurSelIndex=i;
						((KuiShowSprite*)RoleNode_2)->setIsCallBack(true);
						((KuiShowSprite*)RoleNode_2)->upSpriteData(nCurRoleList[i].nSelGuoDuPicPaht);		
					}

					if  (RoleNode_3) //开始更新动画
					{
						((KuiShowSprite*)RoleNode_3)->setIsCallBack(false);
						nStateSel[2].nSelState=SEL_NO_STATE;
						((KuiShowSprite*)RoleNode_3)->upSpriteData(nCurRoleList[2].nNoSelPicPaht);		
					}

					if (nDownTime)
					{ 
						m_CurSelIndex=i;
						long long nBackTime = nDownTime;
						nDownTime = getCurTime();
						if ((nDownTime-nBackTime) < 200)
						{//是双击
							nDownTime =0;
							EnterGame();
							return true;
						}
						else
							nDownTime =getCurTime();
					}
					else
						nDownTime= getCurTime();
				}
			}
			break;
		case 2:
			{
				if  (colorLayer_3 && getRect(colorLayer_3).containsPoint(point))
				{
					if  (RoleNode_1) //开始更新动画
					{
						((KuiShowSprite*)RoleNode_1)->setIsCallBack(false);
						nStateSel[0].nSelState=SEL_NO_STATE;
						((KuiShowSprite*)RoleNode_1)->upSpriteData(nCurRoleList[0].nNoSelPicPaht);		
					}
					if  (RoleNode_2) //开始更新动画
					{
						((KuiShowSprite*)RoleNode_2)->setIsCallBack(false);
						nStateSel[1].nSelState=SEL_NO_STATE;
						((KuiShowSprite*)RoleNode_2)->upSpriteData(nCurRoleList[1].nNoSelPicPaht);		
					}

					if  (RoleNode_3 && nStateSel[i].nSelState==SEL_NO_STATE) //开始更新动画
					{
						m_CurSelIndex=i;
						((KuiShowSprite*)RoleNode_3)->setIsCallBack(true);
						((KuiShowSprite*)RoleNode_3)->upSpriteData(nCurRoleList[i].nSelGuoDuPicPaht);		
					}

					if (nDownTime)
					{ 
						m_CurSelIndex=i;
						long long nBackTime = nDownTime;
						nDownTime = getCurTime();
						if ((nDownTime-nBackTime) < 200)
						{//是双击
							nDownTime =0;
							EnterGame();
							return true;
						}
						else
							nDownTime =getCurTime();
					}
					else
						nDownTime= getCurTime();
				}
			}
			break;
		default:
			break;
		}
	}

	return true;
}

void KuiSelPlayer_new::onTouchMoved(CCTouch * touch, CCEvent *pEvent)
{

}
//弹起
void KuiSelPlayer_new::onTouchEnded(CCTouch * touch, CCEvent *pEvent)
{

}

void KuiSelPlayer_new::mExit(CCObject* pSender){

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
		
		//delete g_pClient;
		//g_pClient=NULL;
	}
	//退到 开始登陆界面
	CCDirector::sharedDirector()->replaceScene(Klogin_f::scene());
}

void KuiSelPlayer_new::GetRoleImageName(char* pszName, const char* pszPrefix, unsigned char bGender, unsigned char bAttribute, int nIndex)
{
	//CCAssert(pszName && bAttribute >= series_metal && bAttribute < series_num,"");
	if  (!pszName || bAttribute < series_metal || bAttribute >= series_num)
		return;
	//1 为男　2为水系
	static const char* pszAttribute[series_num] = { "jin","mu","shui","huo","tu" }; //{"金","木","水","火","土"};
	static const char* pszGender[2] = { "man","girl" };//{ "男", "女" };
	t_sprintf(pszName,"%s_%s_%s_%d.spr", pszPrefix, pszAttribute[bAttribute],
		(bGender ? pszGender[1] : pszGender[0]), nIndex);  //spr格式 门派 人物spr  角色_系_性别_性别编码
}

void KuiSelPlayer_new::AcceptNetMsg(void* pMsgData) //循环接受处理消息
{
	if (pMsgData == NULL)  //数据包为空 则返回
		return;

//#ifndef WIN32
//#endif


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
		//ProcessCreateRoleResponse((tagNewDelRoleResponse*)pMsgData); //创建角色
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
//	功能：准备登陆游戏服务器的响应---无限线程接包-有问题 空包
//	状态切换：LL_S_WAIT_TO_LOGIN_GAMESERVER -> LL_S_ENTERING_GAME
//--------------------------------------------------------------------------
void KuiSelPlayer_new::ProcessToLoginGameServResponse(tagNotifyPlayerLogin* pResponse)
{
	char str[128], str1[128];

	t_sprintf(str1, "%s", translate(strCoreInfo["G_TITLE_HELP"].c_str()).c_str());

	//ccMessageBox_new("收包成功","提示");
	if (pResponse->cProtocol == s2c_notifypl_ayerlogin_hfkqotivbhd)  ///bishop 传过来的协议头
	{
//#ifndef WIN32
//#endif
		char pzAc[32]={0};
		for (int k = 0; k < 32;k++)
		{
			pzAc[k] = ~m_ClientChoices.Account[k];
		}	

		if (!pResponse->bPermit && pResponse->nIPAddr==0 && pResponse->nPort==3)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号

			t_sprintf(str, "%s", translate(strCoreInfo["G_NEW_PLAYER_INVALID_BUSY"].c_str()).c_str());

#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
			return;
		}

		if (!pResponse->bPermit && pResponse->nIPAddr==0 && pResponse->nPort==1)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号

			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_ACCOUNT_LOGGED"].c_str()).c_str());

#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
			return;
		}

		if (!pResponse->bPermit && pResponse->nIPAddr==0 && pResponse->nPort==2)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号

			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_SERVER_OFF"].c_str()).c_str());

#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
			return;
		}

		if (!pResponse->bPermit)
		{
			m_Result = LL_R_OPNE_ACCOUNT; //卡号 正在尝试打开账号

			t_sprintf(str, "%s", translate(strCoreInfo["G_LOGIN_TIMEOUT"].c_str()).c_str());

#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
			return;
		}

		/*	if (strcmp((const char*)pResponse->szRoleName, m_ClientChoices.szProcessingRoleName) == 0
				&& strcmp((const char*)pResponse->szAccountName, pzAc) == 0)*/
		if (g_StrCmp((const char*)pResponse->szRoleName, m_ClientChoices.szProcessingRoleName)&&
			g_StrCmp((const char*)pResponse->szAccountName, pzAc))
		{
			if (NULL==g_pClient)
			{
				const size_t bufferSize           = 1024;   //Scoket决定发包的大小 分配的内存(m_bufferSize > 0) ? m_bufferSize : (1024*64);
				const size_t bufferSize_Cache     = 1024*512; //分配的内存 读包 接包的缓存大小
				const size_t maxFreeBuffers	      = 1024;        //Scoket保留的数量
				const size_t maxFreeBuffers_Cache = 2;        //读包 接包的缓存 保留的数量
				g_pClient     = new CGameClient(maxFreeBuffers,maxFreeBuffers_Cache,bufferSize_Cache,bufferSize,1); //2,2   8
			}
			if (g_pClient)
			{
				const unsigned char* pIpAddress = (const unsigned char*)&pResponse->nIPAddr;
				char Address[128]={0}; //IP地址
				t_sprintf(Address, "%d.%d.%d.%d", pIpAddress[0], pIpAddress[1],pIpAddress[2], pIpAddress[3]);

				//MessageBox(Address, "1111:");

				if (g_pClient->FsGameServerConnectTo(Address,pResponse->nPort))
				{
					g_pClient->setBreakTheead(false);
				    g_pClient->Startup();                      //
					m_bIsGameSevConnecting = true;	             //服务器已经链接
					g_pClient->setSocketStates(true);            //设置已经连接
					tagLogicLogin ll;
					ll.cProtocol = c2s__loginfs_kfjghtueodnchsf; //通知GS服务器开始登陆	  赋值我网络号号给角色	
					GUID* pGuid = &pResponse->guid;//服务器端唯一的标示
					memcpy(&ll.guid,pGuid,sizeof(GUID));

					if (!g_pClient->SendPackToServer(&ll,sizeof(tagLogicLogin)))
					{
						m_Result = LL_R_CONNECT_SERV_BUSY; //卡号 正在尝试打开账号
						g_pClient->setBreakTheead(true);
						g_pClient->setBufferEmpty();
						g_pClient->Cleanup();

						t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());

#ifdef WIN32
						MessageBox(str, str1);
#else
						MessageBox(str, str1);
#endif
						return;
					}
//#ifndef WIN32
//#endif
					//开始断开网关的连接
					if (nAcclient)
					{
						m_bIsClientConnecting =false;
						nAcclient->setBreakTheead(true);
						nAcclient->setBufferEmpty();
						nAcclient->Cleanup(true); //只杀掉线程，不断开连接
						nAcclient->Shutdown();	
					}
					m_Status = LL_S_ENTERING_GAME;//正在进入游戏中
					m_Result = LL_R_NOTHING;      //连接成功了
					//MessageBox("收包成功", "提示:");
				}
				else
				{//连接失败
					m_Result = LL_R_CONNECT_FAILED;

					t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());

#ifdef WIN32
					MessageBox(str, str1);
#else
					MessageBox(str, str1);
#endif
				}
			}
		}
		else
		{
			m_Result = LL_R_SERVER_SHUTDOWN; //提示服务器满员或离线中

			t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_CANNOT_CONNECT"].c_str()).c_str());

#ifdef WIN32
			MessageBox(str, str1);
#else
			MessageBox(str, str1);
#endif
		}
	}
}

long long KuiSelPlayer_new::getCurTime()
{
    timeval  m_pEndtime;
    gettimeofday(&m_pEndtime,NULL);
    return m_pEndtime.tv_sec*1000 + m_pEndtime.tv_usec/1000;  //毫秒
}

void KuiSelPlayer_new::EnterGame()
{
//#ifndef WIN32
//#endif
	/*if (!isthisVer)
	{
		m_Result = LL_R_INVALID_PROTOCOLVERSION;
		return;
	}*/
	
	if (m_bIsClientConnecting && nAcclient)
	{//帐号服务器如果是可以用的
		if (m_Status == LL_S_ROLE_LIST_READY && m_CurSelIndex >= 0 && m_CurSelIndex < m_nNumRole)
		{
			tagDBSelPlayer	NetCommand;
			NetCommand.cProtocol = c2s_dbplayerselect;	
#ifdef WINX86 //模拟器
			t_sprintf(NetCommand.szRoleName,"%s",UTEXT(nCurRoleList[m_CurSelIndex].Name, 1).c_str());
			t_sprintf(m_ClientChoices.szProcessingRoleName,"%s", UTEXT(nCurRoleList[m_CurSelIndex].Name, 1).c_str());
#else 
			t_sprintf(NetCommand.szRoleName,"%s", nCurRoleList[m_CurSelIndex].Name);
			t_sprintf(m_ClientChoices.szProcessingRoleName,"%s",nCurRoleList[m_CurSelIndex].Name);
#endif
			nAcclient->SendPackToServer(&NetCommand, sizeof(tagDBSelPlayer));
			m_Status = LL_S_WAIT_TO_LOGIN_GAMESERVER;	 //链接服务器
			m_Result = LL_R_NOTHING;
			KIniFile accinfo;
			if (accinfo.Load(ACC_FILE_PATH,true))
			{
				accinfo.WriteInteger("info","selno", m_CurSelIndex);
				accinfo.WriteString("info","role",nCurRoleList[m_CurSelIndex].Name);
				accinfo.Save(ACC_FILE_PATH);
				accinfo.Clear();
			}
			//#ifdef WIN32
			//			MessageBox("连接服务器成功。。", "提示:");
			//#else
			//			MessageBox(UTEXT("连接服务器成功。。", 1).c_str(), UTEXT("提示:", 1).c_str());
			//#endif
//#ifndef WIN32
//#endif
		}
//		else
//		{
//			m_Result = LL_R_CONNECT_TIMEOUT;
//			//m_Result = LL_R_CONNECT_FAILED; //链接失败！
//#ifdef WIN32
//			MessageBox("连接服务器失败(ERROR)", "提示:");
//#else
//			MessageBox(UTEXT("连接服务器失败(ERROR)", 1).c_str(), UTEXT("提示:", 1).c_str());
//#endif
//		}
	}
}