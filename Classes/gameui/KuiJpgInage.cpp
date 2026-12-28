
#include "gamecore/KCore.h"
#include "gameui/Uiglobaldata.h"
#ifndef WIN32
#include <sys/select.h>
#include <ctype.h>
//typedef struct fd_set FD_SET;
#endif
#include "network/Socket.h"

#include "engine/KbugInfo.h"
#include "engine/CXmlStream.h"
#include "KuiJpgInage.h"
#include "Klogin_f.h"
#include "engine/Text.h"
#include "engine/KIniFile.h"
#include "gamecore/CoreShell.h"
//#include "engine/KPalette.h"
#include "engine/KCodec.h"
#include "engine/KCodecLzo.h"
#include "engine/KFile.h"
#include "engine/KFilePath.h"
#include "engine/KList.h"
#include "engine/KMemBase.h"
#include "engine/KMemClass.h"
#include "engine/KMemStack.h"
#include "engine/KNode.h"
#include "engine/KPakFile.h"
#include "engine/KStrBase.h"
#include "engine/KPakList.h"
#include "engine/XPackFile.h"
#include "engine/dataChecksum.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiJpgInage::KuiJpgInage()
{
	isOpen = false;
	colorLayer        = NULL;
	red               = NULL;
	_drawBorder=-1;
	loop=0;
	loop_2=0;
}

KuiJpgInage::~KuiJpgInage()
{
	isOpen = false;
	colorLayer        = NULL;
}

//创建确定弹出框
KuiJpgInage * KuiJpgInage::create(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	//KuiJpgInage * popLayer = KuiJpgInage::create();
	KuiJpgInage *popLayer = new KuiJpgInage(); 
	if (popLayer && popLayer->init(_ccPoint,_ccSize,_ccColor,_doBorder)) 
	{ 
		popLayer->autorelease();
		//return pRet;
	}
	else
	{
		if  (popLayer)
		{
			delete popLayer;
			popLayer = NULL;
			return NULL;
		}
	}

	if  (!popLayer) return NULL;

	popLayer->_drawBorder = _doBorder;
	//popLayer->setTitle(title);
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiJpgInage::init(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder)
{
	if ( !CCLayer::init() ){
		return false;
	}
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	//精灵帧缓存
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	//CCSprite * spriteBox = CCSprite::create("temp/inputip.png");
	//ParentNode_ItemEx = spriteBox;
	//spriteBox->setPosition(ccp(winSize.width/2,winSize.height/2-spriteBox->getContentSize().height/2));
	//ccColor4B color = ccc4(112, 128, 144, 150);
	colorLayer = CCLayerColor::create(_ccColor);//颜色层
	colorLayer->setPosition(_ccPoint);
	colorLayer->setContentSize(_ccSize);//设置和窗口的大小
	ParentNode_ItemEx = colorLayer;
	this->addChild(colorLayer);
	
	_cursprSzie =_ccSize;
	_cursprPos  =_ccPoint;
	m_size   = _ccSize;
	m_origin = _ccPoint;
	
	return true;
}


void KuiJpgInage::setDialogTagKey(std::string nKey)
{
	ParentNode_ItemEx->setTagbyKey(nKey);
}

std::string KuiJpgInage::getDialogTagKey()
{
	return ParentNode_ItemEx->GetTagbyKey();
}

void KuiJpgInage::setDialogColor(ccColor4B _ccColor)
{
	ccColor3B nCurColor;
	nCurColor.r = _ccColor.r;
    nCurColor.g = _ccColor.g;
	nCurColor.b = _ccColor.b;
	ParentNode_ItemEx->setOpacity(_ccColor.a);
	ParentNode_ItemEx->setColor(nCurColor);
}

void KuiJpgInage::setDialogPosition(CCPoint _ccPoint)
{
	ParentNode_ItemEx->setPosition(_ccPoint);
	//_cursprPos  =ParentNode_ItemEx->getPosition();
	//m_origin    =ParentNode_ItemEx->getPosition();
}

CCPoint KuiJpgInage::getDialogPosition()
{
	return ParentNode_ItemEx->getPosition();
	//_cursprPos  =ParentNode_ItemEx->getPosition();
	//m_origin    =ParentNode_ItemEx->getPosition();
}

CCSize KuiJpgInage::getDialogSize()
{
	return ParentNode_ItemEx->getContentSize();
}

void KuiJpgInage::setDialogSize(CCSize _ccSize)
{
	ParentNode_ItemEx->setContentSize(_ccSize);//设置和窗口的大小
	m_size   = ParentNode_ItemEx->getContentSize();
	_cursprSzie =ParentNode_ItemEx->getContentSize();
}

void KuiJpgInage::addDialogData()
{

}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiJpgInage::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

}
//执行上层对象的回调函数，关闭弹出框
void KuiJpgInage::buttonCallBackFunc(CCObject * pSender,int ver)
{
	CCNode * node = NULL;
	if (pSender)
	{
		node = dynamic_cast<CCNode *>(pSender);
		node->setTag(ver);
	}
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->runAction(Sequence::create(DelayTime::create(0.2f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
}

//关闭弹出框
void KuiJpgInage::closePopLayer(CCObject * pSender)
{
	this->runAction(Sequence::create(DelayTime::create(0.2f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
}

//重写触摸注册函数，重新给定触摸级别
/*void KuiJpgInage::registerWithTouchDispatcher()
{
	//这里的触摸优先级设置为－128，与CCMenu同级，保证了屏蔽下方的触摸
	//CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,2, true);
}
*/
CCRect KuiJpgInage::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}
//触摸函数ccTouchBegan，返回true
bool KuiJpgInage::ccTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	//CCSetIterator it = pTouch->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	//containsPoint(convertTouchToNodeSpaceAR(touch))
	//CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	//case SMCT_UI_RENASCENCE:	             //选择重生	
    //buttonCallBackFunc(NULL);
	return true;
}

void KuiJpgInage::update(float delta)
{
	if (isOpen)
	{

	}
}

void KuiJpgInage::draw()
{
	if (isOpen)
	{
	}
}
