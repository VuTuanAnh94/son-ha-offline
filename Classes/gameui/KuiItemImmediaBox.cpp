#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiItemImmediaBox.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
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
#include "../gamecore/KSkillManager.h"
#include "../gamecore/KItem.h"
#include "../gamecore/KPlayer.h"
#include "../gameui/KuiItemdesc.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MOVE_TIME 2
KuiItemImmediaBox::KuiItemImmediaBox()
{
	isOpen = false;
	nTouchBool=false;
	m_bScrolling=false;
	__isCanMove=true;
	m_useModel = 0;
	isHaveMove = false;
	nBakChickTime = 0;
	imidspr_bg1=NULL;
	imidspr_bg2=NULL;
	imidspr_bg3=NULL;
	menu=NULL;
	pyincItem=NULL;
	pquxiaItem = NULL;
	pNormalTexture=NULL;;
	pDisabledTexture=NULL;
	for (int i=0;i<IMMEDIA_ITEM_COUNT;i++)  //快捷栏数量
	{
		m_ImmediaItem[i].m_uid      = 0;
		m_ImmediaItem[i].m_nIndex   = i;
	}

	/*m_isClicked=false;
	m_doubleClick=NULL;
	m_selectedNode = NULL;
	isMove = false;*/
}

KuiItemImmediaBox::~KuiItemImmediaBox()
{
	isOpen = false;
}

//创建确定弹出框
KuiItemImmediaBox * KuiItemImmediaBox::create(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiItemImmediaBox * popLayer = KuiItemImmediaBox::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiItemImmediaBox::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	visibleSize = Director::getInstance()->getVisibleSize();
	origin = Director::getInstance()->getVisibleOrigin();
	_pixeSize = Director::getInstance()->getWinSizeInPixels();
	winsize = Director::getInstance()->getWinSize();

	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setContentSize(CCSizeMake(160,160));//设置和窗口的大小
	colorLayer->setPosition(origin.x+visibleSize.width-160,(origin.y+visibleSize.height)/2-60);
	ParentNode_ItemEx = colorLayer;
	this->addChild(colorLayer);
	
	//获得背景图片的大小
	m_size   = ParentNode_ItemEx->getContentSize();
	m_origin_bak=m_origin = ParentNode_ItemEx->getPosition();
	//开启触摸响应
	this->setTouchEnabled(true);
	//this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiItemImmediaBox::addDialogData()
{
	if  (!g_pCoreShell) return;

	//012
	imidspr_bg1= CCSprite::create("ui/state/kbgitem.png");
	CCSize nItEmBoxSize_1 = imidspr_bg1->getContentSize();
	imidspr_bg1->setPosition(ccp(m_size.width-nItEmBoxSize_1.width*0.5-10,m_size.height/2));   //重左下角开始移动
	ParentNode_ItemEx->addChild(imidspr_bg1);


	//345
	imidspr_bg2= CCSprite::create("ui/state/kbgitem.png");
	nItEmBoxSize_1 = imidspr_bg2->getContentSize();
	imidspr_bg2->setPosition(ccp(m_size.width-nItEmBoxSize_1.width*1.5-10,m_size.height/2)); //重左下角开始移动 +nItEmBoxSize_1.height/2
	ParentNode_ItemEx->addChild(imidspr_bg2);

	//678
	imidspr_bg3= CCSprite::create("ui/state/kbgitem.png");
	nItEmBoxSize_1 = imidspr_bg3->getContentSize();
	imidspr_bg3->setPosition(ccp(m_size.width-nItEmBoxSize_1.width*2.5-10,m_size.height/2));   //重左下角开始移动+nItEmBoxSize_1.height/2
	ParentNode_ItemEx->addChild(imidspr_bg3);

}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiItemImmediaBox::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	int m_nWidth,m_nHeight,nFrams;
	char nSprName[128];

	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\取下.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D *pqux = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (pqux)
	{//取下按钮
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//这个市用来标记缓存的 不需要转换编码
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pquxiaItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture,this,menu_selector(KuiItemImmediaBox::mianQuCallback));
		//pquxiaItem->setPosition(ccp(0+10+pquxiaItem->getContentSize().width,m_size.height-21));
		pquxiaItem->setPosition(ccp(0 - 20/* - pquxiaItem->getContentSize().width*/, 0));
		_bak_quxia_pos = pquxiaItem->getPosition();
	}

	
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\隐藏.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D *pyin = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (pyin)
	{//隐藏按钮
		char nSprFilePath[64]={0};
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//这个市用来标记缓存的 不需要转换编码
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0); 
		CCTexture2D *pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,1);
		CCTexture2D *pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		pyincItem = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pDisabledTexture,
			pDisabledTexture,this,menu_selector(KuiItemImmediaBox::mianYinCallback));
		pyincItem->setPosition(ccp(0+10+pquxiaItem->getContentSize().width,0));
	}

	menu = CCMenu::create(pquxiaItem,pyincItem,NULL);
	menu->setPosition(ccp(m_size.width-pyincItem->getContentSize().width*2+5,10));//菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里

	TempUpdataImmediacy();
}


void KuiItemImmediaBox::mianYinCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if  (imidspr_bg2 && imidspr_bg3)
	{
		TempUpdataImmediacy();

		if  (imidspr_bg2->isVisible())
			imidspr_bg2->setVisible(false);
		else
			imidspr_bg2->setVisible(true);

		CCPoint nspr_point_1 =ParentNode_ItemEx->getPosition();
		CCSize nItEmBoxSize_1 = imidspr_bg1->getContentSize();
		if  (imidspr_bg3->isVisible())
		{//隐藏
			ParentNode_ItemEx->setContentSize(CCSizeMake(70,160));//设置和窗口的大小
			m_size = CCSizeMake(70,160);
			ParentNode_ItemEx->setPositionX(nspr_point_1.x+90);
			imidspr_bg1->setPosition(ccp(m_size.width-nItEmBoxSize_1.width*0.5-10,m_size.height/2));   //重左下角开始移动
			menu->setPosition(ccp(m_size.width-pyincItem->getContentSize().width*2+5,10));
			imidspr_bg3->setVisible(false);
			//pquxiaItem->setPosition();
			//_bak_quxia_pos
			pquxiaItem->setVisible(false);
			pquxiaItem->setEnabled(false);
		}
		else
		{//显示
			ParentNode_ItemEx->setContentSize(CCSizeMake(160,160));//设置和窗口的大小
			m_size = CCSizeMake(160,160);
			ParentNode_ItemEx->setPositionX(nspr_point_1.x-90);
			imidspr_bg1->setPosition(ccp(m_size.width-nItEmBoxSize_1.width*0.5-10,m_size.height/2));   //重左下角开始移动
			menu->setPosition(ccp(m_size.width-pyincItem->getContentSize().width*2+5,10));
			imidspr_bg3->setVisible(true);
			pquxiaItem->setVisible(true);
			pquxiaItem->setEnabled(true);
		}

	}

}


void  KuiItemImmediaBox::TempUpdataImmediacy()
{
	for (int i=0;i<IMMEDIA_ITEM_COUNT;i++)
	{
		int nItemindex = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetImmediacyItemIndex(i);
		if (nItemindex<=0)
			UpdateImmediaItem(i,CGOG_NOTHING,0);
		else
			UpdateImmediaItem(i,CGOG_ITEM,nItemindex);
	}
}

//取下快捷栏物品按钮
void KuiItemImmediaBox::mianQuCallback(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	if (!pSender) return;

	if (m_useModel<=0)
		m_useModel=1;
	else
		m_useModel=0;

	//CCMenuItem * nCurMenu= (CCMenuItem *)pSender;
	CCMenuItemImage * nCurMenu= (CCMenuItemImage *)pSender;

	if  (nCurMenu)
	{
		switch(m_useModel)
		{
		case 0:
			{//所住状态 不能取下
				if (pNormalTexture)
				{
					CCSpriteFrame * nTempFrame=CCSpriteFrame::createWithTexture(pNormalTexture);
					nCurMenu->setNormalSpriteFrame(nTempFrame);
					nCurMenu->setSelectedSpriteFrame(nTempFrame);
					//this->addChild(KuiWarnInfo::ccMessageBox_new("快捷栏:锁住状态,不能取下,禁止移动","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_ImmediaBox_Blocked"].c_str()).c_str());
				}
			}
			break;
		case 1:
			{//取下状态
				if (pDisabledTexture)
				{
					CCSpriteFrame * nTempFrame=CCSpriteFrame::createWithTexture(pDisabledTexture);
					nCurMenu->setNormalSpriteFrame(nTempFrame);
					nCurMenu->setSelectedSpriteFrame(nTempFrame);
					Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(translate(strCoreInfo["Item_ImmediaBox_Unblocked"].c_str()).c_str());
					//this->addChild(KuiWarnInfo::ccMessageBox_new("快捷栏:取下状态,可以取下,可以移动!","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
				}
			}
			break;
		default:
			break;
		}
	}
}

//执行上层对象的回调函数，关闭弹出框
void KuiItemImmediaBox::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void KuiItemImmediaBox::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


CCRect KuiItemImmediaBox::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	CCPoint nTempPoint;
	if (i>=0 && i<=2) 
	{//012
	     nTempPoint    = imidspr_bg1->getPosition();
		 rc.origin.x   = nTempPoint.x-17.5; //起点最左边
		 rc.origin.y   = nTempPoint.y+rc.size.height/2-i*35; //最上边    //- rc.origin.y
	}
	else if (i>2 && i<=5)//345
	{
		nTempPoint    = imidspr_bg2->getPosition();
		rc.origin.x   = nTempPoint.x-17.5; //起点最左边
		rc.origin.y   = nTempPoint.y+rc.size.height/2-(i-3)*35; //最上边    //- rc.origin.y
	    // imidspr_bg2->getPosition();
	}
	else
	{//678
		nTempPoint    = imidspr_bg3->getPosition();
		rc.origin.x   = nTempPoint.x-17.5; //起点最左边
		rc.origin.y   = nTempPoint.y+rc.size.height/2-(i-6)*35; //最上边    //- rc.origin.y
	}
	return rc;
}

void KuiItemImmediaBox::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

	Point curPos = ParentNode_ItemEx->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_ItemEx->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void KuiItemImmediaBox::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling ||!__isCanMove) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

//自定义从调用层移动
void KuiItemImmediaBox::moveLayer(CCPoint n_location,CCPoint n_LocationInView)
{
	if (!m_bScrolling ||!__isCanMove) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(n_LocationInView));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

void KuiItemImmediaBox::EndedLayer()
{

	Point curPos = ParentNode_ItemEx->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_ItemEx->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;
}

//触摸函数onTouchBegan，返回true
bool KuiItemImmediaBox::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0,0,m_size.width,m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	//CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCSprite * SkillNode =NULL;
	CCLayerColor *nCurColorlayer = NULL;
	bool isthis = false;

	bool nReg=false;
	for (int nBoxIndex = 0;nBoxIndex < IMMEDIA_ITEM_COUNT; nBoxIndex++)
	{ 
		int itemIndex = m_ImmediaItem[nBoxIndex].m_uid;
		if (itemIndex> 0 && itemIndex<MAX_ITEM)
		{
			CCSprite  *nIiemTempSpr=NULL;
			CCLayerColor *bgcolorLayer=NULL;
			char nKey[32];
			t_sprintf(nKey,"immed_%d",nBoxIndex+1);
			std::string nitemKey = nKey;
			t_sprintf(nKey,"color_%d",nBoxIndex+1);
			std::string ncolorKey = nKey;
			if (nBoxIndex>=0 && nBoxIndex<=2) 
			{//012
				nIiemTempSpr = (CCSprite *)imidspr_bg1->getChildByTagKey(nitemKey);
				bgcolorLayer = (CCLayerColor *)imidspr_bg1->getChildByTagKey(ncolorKey);
			}
			else if (nBoxIndex>2 && nBoxIndex<=5)//345
			{
				if  (!imidspr_bg3->isVisible())
					continue;

				nIiemTempSpr = (CCSprite *)imidspr_bg2->getChildByTagKey(nitemKey);
				bgcolorLayer = (CCLayerColor *)imidspr_bg2->getChildByTagKey(ncolorKey);
			}
			else 
			{
				if  (!imidspr_bg3->isVisible())
					continue;
				nIiemTempSpr = (CCSprite *)imidspr_bg3->getChildByTagKey(nitemKey);
				bgcolorLayer = (CCLayerColor *)imidspr_bg3->getChildByTagKey(ncolorKey);
			}

			if  (nIiemTempSpr && bgcolorLayer)
			{
				if (getRect(bgcolorLayer,nBoxIndex).containsPoint(point))
				{//点中了
					UiSoundPlay_Game(GAME_SI_USE_ITEM);

					if  (m_useModel==1) 
					{//取下状态就不能使用
			
						KUiPlayerGameTime	pInfo;
						memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
						ZeroMemory(&pInfo, sizeof(pInfo));
						if (g_pCoreShell)
							g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
						unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数
						unsigned int nBakChickTime = bgcolorLayer->getCustomTag();

						if (nBakChickTime > 0 && nCurChicktime - nBakChickTime <= 2)
							break;

						bgcolorLayer->setCustomTag(nCurChicktime);

						KUiObjAtContRegion	Obj;
						Obj.Obj.uGenre    = CGOG_ITEM;
						Obj.Obj.uId       = itemIndex;
						Obj.Region.h      = nBoxIndex;
						Obj.Region.v      = 0;
						Obj.Region.Width  = Item[itemIndex].GetWidth();
						Obj.Region.Height = Item[itemIndex].GetHeight();
						Obj.eContainer    = UOC_IMMEDIA_ITEM;
						if (g_pCoreShell)
							g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_equipment);

						break;
					}
					nIiemTempSpr->setColor(Color3B::RED);
					//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(Item[itemIndex].GetName());
					KUiObjAtRegion Info;
					Info.Obj.uGenre = CGOG_ITEM;
					Info.Obj.uId  = itemIndex;
					Info.Region.h = nBoxIndex;
					Info.Region.v = 0;
					Info.Region.Width = Info.Region.Height = 0;
					if (g_pCoreShell)
						g_pCoreShell->OperationRequest(GOI_USE_ITEM,(long)&Info, UOC_IMMEDIA_ITEM);

					TempUpdataImmediacy();
					
				}
				else
				    nIiemTempSpr->setColor(Color3B::WHITE);           //默认颜色
			}	
		}
	}

	return nTouchBool;
}


//void KuiItemImmediaBox::update(float delta)
//{
//}
//
//void KuiItemImmediaBox::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//}

//更新快捷栏的物品
void  KuiItemImmediaBox::UpdateImmediaItem(int nIndex, unsigned int uGenre, unsigned int uId)
{
	//ccMessageBox_new("快捷兰","快捷兰");
	if (nIndex >= 0 && nIndex < IMMEDIA_ITEM_COUNT)
	{//绘画图标
		if (uGenre == CGOG_NOTHING)//删除
		{
			m_ImmediaItem[nIndex].m_uid =0;
			HoldObject_(CGOG_NOTHING,nIndex,0,false);
		}
		else	//增加
		{
			m_ImmediaItem[nIndex].m_uid = uId;
			HoldObject_(CGOG_IME_ITEM,nIndex,uId,true);
		}
	}
}


void  KuiItemImmediaBox::HoldObject_(int nType,int nBoxIndex,int nItemidx,bool isAdd)
{
	if (!ParentNode_ItemEx) return;

	if  (!imidspr_bg1 || !imidspr_bg2 || !imidspr_bg3) return;

	char nKey[32];
	t_sprintf(nKey,"immed_%d",nBoxIndex+1);
	std::string nitemKey = nKey;
	t_sprintf(nKey,"color_%d",nBoxIndex+1);
	std::string ncolorKey = nKey;
	t_sprintf(nKey,"stack_%d",nBoxIndex+1);
	std::string nstackKey = nKey;

	if  (!isAdd)
	{//删除
		if (nBoxIndex>=0 && nBoxIndex<=2) //012
		{
			imidspr_bg1->removeChildByTagKey(nitemKey,true);
			imidspr_bg1->removeChildByTagKey(ncolorKey,true);
			imidspr_bg1->setCustomTag(0);
			imidspr_bg1->removeChildByTagKey(nstackKey,true);
		}
		else if (nBoxIndex>2 && nBoxIndex<=5)//345
		{
			imidspr_bg2->removeChildByTagKey(nitemKey,true);
			imidspr_bg2->removeChildByTagKey(ncolorKey,true);
			imidspr_bg2->setCustomTag(0);
			imidspr_bg2->removeChildByTagKey(nstackKey,true);
		}
		else//678
		{
			imidspr_bg3->removeChildByTagKey(nitemKey,true);
			imidspr_bg3->removeChildByTagKey(ncolorKey,true);
			imidspr_bg3->setCustomTag(0);
			imidspr_bg3->removeChildByTagKey(nstackKey,true);
		}
		m_ImmediaItemSelIndex = -1;
		return;
	}

	if  (nItemidx<=0 || nItemidx>=MAX_ITEM) return;
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	if  (Item[nItemidx].GetImagePath())
		t_sprintf(nSprName, "%s", Item[nItemidx].GetImagePath());
	else
		t_sprintf(nSprName, "%s", "\\spr\\others\\问号.spr");

	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite *nIiemTempSpr = NULL;
	CCLayerColor *bgcolorLayer =NULL;
	ccColor4B color = ccc4(0, 93, 57, 120);// ccc4(112, 128, 144, 125); //112, 128, 144
	CCSize colorsize;
	colorsize.width  = 35;
	colorsize.height = 35;
	CCSize bgsize    = imidspr_bg1->getContentSize();
	CCSize nTextsize = bgCur->getContentSize();
	offsetX    = 5;
    offsetY    = 4;
	float offScaleX  = 1.2;//colorsize.width/nTextsize.width;
	float offScaleY  = 1.2;//colorsize.height/nTextsize.height;
	int  nAllstackCount = 0;
	nTextsize.width  *=offScaleX;
	nTextsize.height *=offScaleY;
	char strStack[32];
	if (nBoxIndex>=0 && nBoxIndex<=2) 
	{//012
		nIiemTempSpr = (CCSprite *)imidspr_bg1->getChildByTagKey(nitemKey);
		bgcolorLayer = (CCLayerColor *)imidspr_bg1->getChildByTagKey(ncolorKey);
		if (g_pCoreShell)
			nAllstackCount = g_pCoreShell->GetGameData(GDI_IMMEDIATEITEM_NUM,nBoxIndex,nItemidx);
		t_sprintf(strStack,"%d",nAllstackCount+Item[nItemidx].GetStackNum());

		if (!nIiemTempSpr)
		{
			//nIiemTempSpr = CCSprite::createWithTexture(bgCur);
			nIiemTempSpr=CCSprite::createWithTexture(bgCur);
			nIiemTempSpr->setAnchorPoint(ccp(0,0));
			nIiemTempSpr->setPosition(ccp(0,0));
			nIiemTempSpr->setScale(offScaleX);
			nIiemTempSpr->setTagbyKey(nitemKey);
			imidspr_bg1->addChild(nIiemTempSpr,1);
		
			if (!bgcolorLayer)
			{
				bgcolorLayer = CCLayerColor::create(color);//颜色层
				bgcolorLayer->setAnchorPoint(ccp(0,0));
				bgcolorLayer->setContentSize(colorsize);//设置和窗口的大小
				bgcolorLayer->setTagbyKey(ncolorKey);
				imidspr_bg1->addChild(bgcolorLayer);
				CCSize stackSize;
				stackSize.width  = colorsize.width;
				stackSize.height = 12;

				LabelTTF *stackCountlabel = LabelTTF::create(strStack,_language_FontPath, 12,stackSize,kCCTextAlignmentRight);//Arial
				stackCountlabel->setAnchorPoint(ccp(0,0));
				stackCountlabel->setPosition(ccp(0,0));
				stackCountlabel->setTagbyKey(nstackKey);
				stackCountlabel->setColor(Color3B::YELLOW);
				bgcolorLayer->addChild(stackCountlabel);
			}

			LabelTTF *tempstackCount= (LabelTTF *)bgcolorLayer->getChildByTagKey(nstackKey);
			if  (tempstackCount)
				tempstackCount->setString(strStack);

			if (nBoxIndex==0)
			{
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-colorsize.height-offsetY));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));

			}
			if (nBoxIndex==1)
			{
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-(colorsize.height+offsetY)*2));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));
			}
			if (nBoxIndex==2)
			{
				//nIiemTempSpr->setPosition(ccp(bgsize.width/2,bgsize.height-colorsize.height*2));
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-(colorsize.height+offsetY)*3));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));
			}
		}
		else
		{
			LabelTTF *tempstackCount= (LabelTTF *)bgcolorLayer->getChildByTagKey(nstackKey);
			if  (tempstackCount)
				tempstackCount->setString(strStack);
		}
	}
	else if (nBoxIndex>2 && nBoxIndex<=5)
	{//345
		nIiemTempSpr = (CCSprite *)imidspr_bg2->getChildByTagKey(nitemKey);
		bgcolorLayer = (CCLayerColor *)imidspr_bg2->getChildByTagKey(ncolorKey);
		if (g_pCoreShell)
			nAllstackCount = g_pCoreShell->GetGameData(GDI_IMMEDIATEITEM_NUM,nBoxIndex,nItemidx);
		t_sprintf(strStack,"%d",nAllstackCount+Item[nItemidx].GetStackNum());
		if (!nIiemTempSpr)
		{
			//nIiemTempSpr = CCSprite::createWithTexture(bgCur);
			nIiemTempSpr=CCSprite::createWithTexture(bgCur);
			nIiemTempSpr->setAnchorPoint(ccp(0,0));
			nIiemTempSpr->setPosition(ccp(0,0));
			nIiemTempSpr->setScale(offScaleX);
			nIiemTempSpr->setTagbyKey(nitemKey);
			imidspr_bg2->addChild(nIiemTempSpr,1);

			if (!bgcolorLayer)
			{
				bgcolorLayer = CCLayerColor::create(color);//颜色层
				bgcolorLayer->setAnchorPoint(ccp(0,0));
				bgcolorLayer->setContentSize(colorsize);//设置和窗口的大小
				bgcolorLayer->setTagbyKey(ncolorKey);
				imidspr_bg2->addChild(bgcolorLayer);
				CCSize stackSize;
				stackSize.width  = colorsize.width;
				stackSize.height = 12;

				LabelTTF *stackCountlabel = LabelTTF::create(strStack,_language_FontPath, 12,stackSize,kCCTextAlignmentRight);//Arial
				stackCountlabel->setAnchorPoint(ccp(0,0));
				stackCountlabel->setPosition(ccp(0,0));
				stackCountlabel->setTagbyKey(nstackKey);
				stackCountlabel->setColor(Color3B::YELLOW);
				bgcolorLayer->addChild(stackCountlabel);
			}

			LabelTTF *tempstackCount= (LabelTTF *)bgcolorLayer->getChildByTagKey(nstackKey);
			if  (tempstackCount)
				tempstackCount->setString(strStack);

			if (nBoxIndex==3)
			{
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-colorsize.height-offsetY));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));

			}
			if (nBoxIndex==4)
			{
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-(colorsize.height+offsetY)*2));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));
			}
			if (nBoxIndex==5)
			{
				//nIiemTempSpr->setPosition(ccp(bgsize.width/2,bgsize.height-colorsize.height*2));
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-(colorsize.height+offsetY)*3));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));
			}
		}
		else
		{
			LabelTTF *tempstackCount= (LabelTTF *)bgcolorLayer->getChildByTagKey(nstackKey);
			if  (tempstackCount)
				tempstackCount->setString(strStack);
		}

	}
	else
	{//678
		nIiemTempSpr = (CCSprite *)imidspr_bg3->getChildByTagKey(nitemKey);
		bgcolorLayer = (CCLayerColor *)imidspr_bg3->getChildByTagKey(ncolorKey);
		if (g_pCoreShell)
			nAllstackCount = g_pCoreShell->GetGameData(GDI_IMMEDIATEITEM_NUM,nBoxIndex,nItemidx);
		t_sprintf(strStack,"%d",nAllstackCount+Item[nItemidx].GetStackNum());
		if (!nIiemTempSpr)
		{
			//nIiemTempSpr = CCSprite::createWithTexture(bgCur);
			nIiemTempSpr=CCSprite::createWithTexture(bgCur);
			nIiemTempSpr->setAnchorPoint(ccp(0,0));
			nIiemTempSpr->setPosition(ccp(0,0));
			nIiemTempSpr->setScale(offScaleX);
			nIiemTempSpr->setTagbyKey(nitemKey);
			imidspr_bg3->addChild(nIiemTempSpr,1);

			if (!bgcolorLayer)
			{
				bgcolorLayer = CCLayerColor::create(color);//颜色层
				bgcolorLayer->setAnchorPoint(ccp(0,0));
				bgcolorLayer->setContentSize(colorsize);//设置和窗口的大小
				bgcolorLayer->setTagbyKey(ncolorKey);
				imidspr_bg3->addChild(bgcolorLayer);
				CCSize stackSize;
				stackSize.width  = colorsize.width;
				stackSize.height = 12;

				LabelTTF *stackCountlabel = LabelTTF::create(strStack,_language_FontPath, 12,stackSize,kCCTextAlignmentRight);//Arial
				stackCountlabel->setAnchorPoint(ccp(0,0));
				stackCountlabel->setPosition(ccp(0,0));
				stackCountlabel->setTagbyKey(nstackKey);
				stackCountlabel->setColor(Color3B::YELLOW);
				bgcolorLayer->addChild(stackCountlabel);
			}

			LabelTTF *tempstackCount= (LabelTTF *)bgcolorLayer->getChildByTagKey(nstackKey);
			if  (tempstackCount)
				tempstackCount->setString(strStack);

			if (nBoxIndex==6)
			{
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-colorsize.height-offsetY));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));

			}
			if (nBoxIndex==7)
			{
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-(colorsize.height+offsetY)*2));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));
			}
			if (nBoxIndex==8)
			{
				//nIiemTempSpr->setPosition(ccp(bgsize.width/2,bgsize.height-colorsize.height*2));
				bgcolorLayer->setPosition(ccp(offsetX,bgsize.height-(colorsize.height+offsetY)*3));
				CCPoint nclorPos = bgcolorLayer->getPosition();
				nIiemTempSpr->setPosition(ccp(nclorPos.x+colorsize.width/2-nTextsize.width/2,nclorPos.y+colorsize.height/2-nTextsize.height/2));
			}
		}
		else
		{
			LabelTTF *tempstackCount= (LabelTTF *)bgcolorLayer->getChildByTagKey(nstackKey);
			if  (tempstackCount)
				tempstackCount->setString(strStack);
		}
	}
}

//掉线处理
void     KuiItemImmediaBox::clearItemData()
{

	//if (isHaveMove) 
	//	return;

	isHaveMove = true;

	for (int i = 0; i < IMMEDIA_ITEM_COUNT; i++)
	{//清除物品
		UpdateImmediaItem(i,CGOG_NOTHING, 0);
	}

}


Vec2   KuiItemImmediaBox::getcurPosition()
{
	if  (ParentNode_ItemEx)
	     return  Vec2(ParentNode_ItemEx->getPosition().x- m_size.width/2, ParentNode_ItemEx->getPosition().y+ m_size.height);
	return  Vec2(0,0);
}

bool KuiItemImmediaBox::CheckImmediacyBox(int nGenre, int DetailType, int Part)
{
	bool nReg=false;
	for (int i = 0; i < IMMEDIA_ITEM_COUNT; i++)
	{ 
		int index = m_ImmediaItem[i].m_uid;
		if (index> 0 && index<MAX_ITEM)
		{
			if (Item[index].GetGenre()==nGenre && Item[index].GetDetailType() ==DetailType && Item[index].GetParticular() == Part)
			{
				nReg =  true;
				break;
			}
		} 
	}
	return nReg;
}