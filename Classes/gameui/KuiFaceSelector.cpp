#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiFaceSelector.h"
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
#include "../gameui/KuiShowSprite.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MOVE_TIME 2

#define	SCHEME_INI_FACE "\\Ui\\Ui3\\表情符号选择窗口.ini"
#define	SCHEME_INI_FACE_DETAIL  "\\Ui\\表情大全.ini"

KuiFaceSelector::KuiFaceSelector()
{
	//n_CurNpcIndex = 0;
	isOpen = false;
	nTouchBool=false;
	m_bScrolling=false;
	__isCanMove=true;

	nBakChickTime = 0;
	//plifeLabel = NULL; //生命
	//pNeiLiLabel = NULL;//内力
	//pTiLiLabel = NULL;//体力
	//pExpLabel = NULL;//经验
	//plevelLabel = NULL;//等级
	//pPaiLabel = NULL;//排名

	//plife_spr= NULL; //生命
	//pNeiLi_spr= NULL;//内力
	//pTiLi_spr= NULL;//体力
	//pExp_spr= NULL;//经验
	//bgSprite = NULL;

	m_RoleStatePadIsOpen=false;
}

KuiFaceSelector::~KuiFaceSelector()
{
	isOpen = false;
}

//创建确定弹出框
KuiFaceSelector * KuiFaceSelector::create_(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiFaceSelector * popLayer = KuiFaceSelector::create();
	//popLayer->n_CurNpcIndex=nCurIndex;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiFaceSelector::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                                     //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	
	winSize = CCDirector::sharedDirector()->getWinSize();

	//CCSize size_ =  CCDirector::sharedDirector()->getVisibleSize();
	//CCSize size_ = CCDirector::sharedDirector()->getWinSizeInPixels();
	//CCPoint origin_ = CCDirector::sharedDirector()->getVisibleOrigin();

	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setContentSize(CCSizeMake(412,234));//设置和窗口的大小
	ParentNode_ItemEx = colorLayer;
	m_size   = ParentNode_ItemEx->getContentSize();
    //colorLayer->setPosition(origin.x+visibleSize.width/2-m_size.width/2,120+origin.y);
    colorLayer->setPosition(origin.x + m_size.width - 30,120+origin.y);
	
    //colorLayer->setPosition(origin.x + m_size.width/2,120+origin.y);
	//获得背景图片的大小
	m_origin = ParentNode_ItemEx->getPosition();
	this->addChild(colorLayer);

	return true;
}

void KuiFaceSelector::addDialogData()
{
	if  (!g_pCoreShell) return;

	CCTexture2D *pCurText=NULL;
	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;

	KIniFile nIni;

	if (nIni.Load(SCHEME_INI_FACE_DETAIL))
	{// 16列  9行
		int  _nCount =0;
		nIni.GetInteger("List","Count",0,&_nCount);
		
		if (_nCount)
		{
			int i;
			float _startX=0;
			float _startY=0;
			float offsetX=26;
			float offsetY=26;

			for (i=0;i<_nCount;i++)
			{
				t_sprintf(nSprName,"%s%02d%s","\\Spr\\Ui3\\表情\\",i + 1,".spr");
				g_StrLower(nSprName);
				float nTempOffsetY=2.5;
				CCNode *nShowLayer;
				if (i<16)
				   nShowLayer = KuiShowSprite::create(nSprName,_startX+offsetX*i,_startY,this,callfuncN_selector(KuiFaceSelector::closeShowSpritePad));
				else
				{
					if (i%16)
					{//没有满行
						nShowLayer = KuiShowSprite::create(nSprName,_startX+offsetX*(i%16),_startY,this,callfuncN_selector(KuiFaceSelector::closeShowSpritePad));
					}
					else
					{//已经满行 需要分行
						_startX = 0;
						_startY +=offsetY;
						nShowLayer = KuiShowSprite::create(nSprName,_startX,_startY,this,callfuncN_selector(KuiFaceSelector::closeShowSpritePad));
					}
				}
				//((KuiShowSprite *)nShowLayer)->setRegisterWithTouchDispatcher(128);
				((KuiShowSprite *)nShowLayer)->setShowTouchEnble(true);
				((KuiShowSprite *)nShowLayer)->setShowTga(i+1);
				((KuiShowSprite *)nShowLayer)->setShowVisible(true);
				ParentNode_ItemEx->addChild(nShowLayer);
				//MessageBox(nSprName, "KuiFaceSelector");
			}
		}
		nIni.Clear();
	}

}

void KuiFaceSelector::closeShowSpritePad(CCNode *_node)
{
	if (_node)
	{
		/*char nTemp[64];
		t_sprintf(nTemp,"%d",_node->getTag());
		ccMessageBox_new(nTemp,"",true);*/
		/*if (g_GameWorld)*/
		if (m_callfun &&  m_callbackListener)
			(m_callbackListener->*m_callfun)(_node);
	}
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiFaceSelector::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
}

//执行上层对象的回调函数，关闭弹出框
void KuiFaceSelector::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void KuiFaceSelector::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}


CCRect KuiFaceSelector::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	return rc;
}

void KuiFaceSelector::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//触摸函数ccTouchBegan，返回true
bool KuiFaceSelector::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0,0,m_size.width,m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	if (m_bScrolling)
		nTouchBool = true;
	else
	{
		nTouchBool = false;
		this->removeFromParent();
	}
		
	return nTouchBool; // true ;//
}

//移动中
void KuiFaceSelector::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

//自定义从调用层移动
void KuiFaceSelector::moveLayer(CCPoint n_location,CCPoint n_LocationInView)
{
	if (!m_bScrolling ||!__isCanMove) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(n_LocationInView));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

void KuiFaceSelector::EndedLayer()
{
	if (!m_bScrolling) return;
	m_bScrolling = false;
}

void   KuiFaceSelector::upRoleInfo(float nMinVer,float nMaxVer,int nKind)
{
    float nTempScalX=0;
	char nTempStr[64];
	switch(nKind)
	{
	case 0:
		{

		}
		break;
	case 1:
		{

		}
		break;
	case 2:
		{

		}
		break;
	case 3:
		{

		}
		break;
	case 4:
		{

		}
		break;
	case 5:
		{

		}
		break;
	default:
		break;
	}
}


void KuiFaceSelector::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
	}
}

