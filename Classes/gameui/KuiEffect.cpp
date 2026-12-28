
#include "../gamecore/KCore.h"
#include "../gameui/Uiglobaldata.h"
#ifndef WIN32
#include <sys/select.h>
#include <ctype.h>
//typedef struct fd_set FD_SET;
#endif
#include "../network/Socket.h"

#include "../engine/KbugInfo.h"
#include "../engine/CXmlStream.h"
#include "KuiEffect.h"
#include "Klogin_f.h"
#include "../engine/Text.h"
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
#include "../engine/dataChecksum.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiEffect::KuiEffect()
{
	isOpen = false;
	//colorLayer        = NULL;
	_drawBorder=-1;
	loop=0;
	loop_2=0;
	drawNode = NULL;

	m_sColor =ccc4f(0.0, 0.0, 0.0, 0.0); //填充颜色
	m_sColor_=ccc4f(0.0, 0.0, 0.0, 0.0); //边框颜色
	m_streakColor=Color3B::WHITE;
	nColorPath="";
}

KuiEffect::~KuiEffect()
{
	isOpen = false;
	//colorLayer        = NULL;
}

/*
KuiEffect*  KuiEffect::create() 
{
	KuiEffect *pRet = new KuiEffect(); 
	if (pRet && pRet->init()) 
	{ 
		pRet->autorelease();
		return pRet;
	}
	else
	{
		delete pRet;
		pRet = NULL;
		return NULL;
	}
}
*/
//创建确定弹出框
KuiEffect * KuiEffect::create(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	//KuiEffect * popLayer = KuiEffect::create();
	KuiEffect *popLayer = new KuiEffect(); 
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

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiEffect::init(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder)
{
	if ( !CCLayer::init() ){
		return false;
	}
	//开启触摸响应
	this->setTouchEnabled(true);
	//this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	//精灵帧缓存
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ParentNode_ItemEx = CCLayerColor::create(_ccColor);//颜色层
	ParentNode_ItemEx->setPosition(_ccPoint);
	ParentNode_ItemEx->setContentSize(_ccSize);//设置和窗口的大小
	//ParentNode_ItemEx = colorLayer;
	this->addChild(ParentNode_ItemEx);
	
	_cursprSzie =_ccSize;
	_cursprPos  = Point(0,0);// _ccPoint;
	m_size        =_ccSize;
	m_origin      = Point(0, 0); //_ccPoint;
	
	return true;
}


void KuiEffect::setDialogTagKey(std::string nKey)
{
	ParentNode_ItemEx->setTagbyKey(nKey);
}

std::string KuiEffect::getDialogTagKey()
{
	return ParentNode_ItemEx->GetTagbyKey();
}

void KuiEffect::setDialogColor(ccColor4B _ccColor)
{
	ccColor3B nCurColor;
	nCurColor.r = _ccColor.r;
    nCurColor.g = _ccColor.g;
	nCurColor.b = _ccColor.b;
	ParentNode_ItemEx->setOpacity(_ccColor.a);
	ParentNode_ItemEx->setColor(nCurColor);
}

void KuiEffect::setDialogPosition(CCPoint _ccPoint)
{
	ParentNode_ItemEx->setPosition(_ccPoint);
	//_cursprPos  =ParentNode_ItemEx->getPosition();
	//m_origin    =ParentNode_ItemEx->getPosition();
}

CCPoint KuiEffect::getDialogPosition()
{
	return ParentNode_ItemEx->getPosition();
	//_cursprPos  =ParentNode_ItemEx->getPosition();
	//m_origin    =ParentNode_ItemEx->getPosition();
}

CCSize KuiEffect::getDialogSize()
{
	return ParentNode_ItemEx->getContentSize();
}

void KuiEffect::setDialogSize(CCSize _ccSize)
{
	ParentNode_ItemEx->setContentSize(_ccSize);//设置和窗口的大小
	m_size   = ParentNode_ItemEx->getContentSize();
	_cursprSzie =ParentNode_ItemEx->getContentSize();
}

void KuiEffect::addDialogData()
{
	point[0] = ccp(m_origin.x,m_origin.y); //起点
	point[1] = ccp(m_origin.x,m_origin.y+m_size.height); //接着
	point[2] = ccp(m_origin.x+m_size.width,m_origin.y+m_size.height); //接着
	point[3] = ccp(m_origin.x+m_size.width,m_origin.y); //最后一个点

	if  (_drawBorder>0)
	{
		/*point[0] = ccp(100, 100); //起点
		point[1] = ccp(100, 200); //接着
		point[2] = ccp(200, 200); //接着
		point[3] = ccp(200, 100); //接着
		*/
        switch (_drawBorder)
		{
		case 1:
			{//紫边框 255,0,255
               m_sColor_=ccc4f(1.0,0.0,1.0,0.5);
			   m_streakColor =Color3B::MAGENTA;
			   nColorPath="color/magenta.png";
			}
			break;
		case 2:
			{//黄色边框  //255,255,0
				m_sColor_=ccc4f(1.0,1.0,0.0,0.5);
				m_streakColor =Color3B::YELLOW;
				nColorPath="color/yellow.png";
			}
			break;
		case 3:
			{//白色边框 255,255,255
               m_sColor_=ccc4f(1.0,1.0,1.0,0.5);
			    m_streakColor =Color3B::WHITE;
				nColorPath="color/white.png";
			}
			break;
		case 4:
			{//绿色边框 0,255,0
               m_sColor_=ccc4f(0.0,1.0,0.0,0.5);
			   m_streakColor =Color3B::GREEN;
			   nColorPath="color/green.png";
			}
			break;
		default:
			break;
		}
		//绘制空心多边形
		//填充颜色：Color4F(1, 0, 0, 0), 透明
		//轮廓颜色：Color4F(0, 1, 0, 1), 绿色
		drawNode = CCDrawNode::create();
		ParentNode_ItemEx->addChild(drawNode);
		drawNode->drawPolygon(point,4, m_sColor, 1, m_sColor_);                                                //绘画边框

		streakMove_1=CCMotionStreak::create(2.0f, 1.0f,2.0f,m_streakColor,nColorPath.c_str()); //动态边框
		streakMove_1->setPosition(m_origin);
		ParentNode_ItemEx->addChild(streakMove_1, 1);

		streakMove_2=CCMotionStreak::create(2.0f, 1.0f,2.0f,m_streakColor,nColorPath.c_str()); //动态边框
		streakMove_2->setPosition(ccp(m_origin.x+m_size.width,m_origin.y+m_size.height));
		ParentNode_ItemEx->addChild(streakMove_2, 1);
	}

	m_fAngle=0.0f;
	m_fAngle_2=0.0f;
	this->schedule(schedule_selector(KuiEffect::onUpdateEffect),0.0f);
	this->schedule(schedule_selector(KuiEffect::onUpdateEffect_2),0.0f);
	//获取登陆器的服务器的连接数据
	//m_WritablePath = CCFileUtils::sharedFileUtils()->getWritablePath();
	
}

//void   KuiEffect::setEffectColor_BG(ccColor3B color)
//{ 
//	if (ParentNode_ItemEx)
//		ParentNode_ItemEx->setColor(color);
//}
void    KuiEffect::removeAllChildren_e()
{
	if (ParentNode_ItemEx)
	{
		ParentNode_ItemEx->setTempString("");
		ParentNode_ItemEx->removeAllChildren();
	}
}

void  KuiEffect::setTempString_e(std::string ver)
{
	if (ParentNode_ItemEx)
		return 	ParentNode_ItemEx->setTempString(ver);
}

std::string  KuiEffect::getTempString_e()
{
	if (ParentNode_ItemEx)
		return 	ParentNode_ItemEx->getTempString();

	return "";
}


bool   KuiEffect::isVisible_e()
{
	if (ParentNode_ItemEx)
	  return 	ParentNode_ItemEx->isVisible();

	return false;
}
void    KuiEffect::setVisible_e(bool ver)
{
	if (ParentNode_ItemEx)
		ParentNode_ItemEx->setVisible(ver);
}

void    KuiEffect::addChild_e(Node *_node,int order)
{
	if (ParentNode_ItemEx)
		ParentNode_ItemEx->addChild(_node, order);
}

Node* KuiEffect::findChildByKey(std::string nkey)
{

	if (ParentNode_ItemEx)
		return ParentNode_ItemEx->getChildByTagKey(nkey);

	return NULL;
}

void KuiEffect::upItemColor(int colorIndex)
{
	//ccMessageBox_new("test","",true);

	if  (colorIndex<=0)
	{//没有边框的
		if (drawNode)
		{
			ParentNode_ItemEx->removeChild(drawNode,true);
			drawNode = NULL;
		}
		if  (streakMove_1)
		{
			ParentNode_ItemEx->removeChild(streakMove_1,true);
			streakMove_1 = NULL;
		}
		if  (streakMove_2)
		{
			ParentNode_ItemEx->removeChild(streakMove_2,true);
			streakMove_2 = NULL;
		}
		return;
	}

	switch (colorIndex)
	{
	case 1:
		{//紫边框 255,0,255
			m_sColor_=ccc4f(1.0,0.0,1.0,0.5);
			m_streakColor =Color3B::MAGENTA;
			nColorPath="color/magenta.png";
		}
		break;
	case 2:
		{//黄色边框  //255,255,0
			m_sColor_=ccc4f(1.0,1.0,0.0,0.5);
			m_streakColor =Color3B::YELLOW;
			nColorPath="color/yellow.png";
		}
		break;
	case 3:
		{//白色边框 255,255,255
			m_sColor_=ccc4f(1.0,1.0,1.0,0.5);
			m_streakColor =Color3B::WHITE;
			nColorPath="color/white.png";
		}
		break;
	case 4:
		{//绿色边框 0,255,0
			m_sColor_=ccc4f(0.0,1.0,0.0,0.5);
			m_streakColor =Color3B::GREEN;
			nColorPath="color/green.png";
		}
		break;
	default:
		break;
	}

	if (_drawBorder==colorIndex) //如果已经是相同颜色的边框 就直接返回
	{
		if  (!drawNode)
		{
			drawNode = CCDrawNode::create();
			ParentNode_ItemEx->addChild(drawNode);
			drawNode->drawPolygon(point,4, m_sColor, 1, m_sColor_);                               //绘画边框
		}
		
		if  (!streakMove_1)
		{
			streakMove_1=CCMotionStreak::create(2.0f, 1.0f,2.0f,m_streakColor,nColorPath.c_str()); //动态边框
			streakMove_1->setPosition(m_origin);
			ParentNode_ItemEx->addChild(streakMove_1, 1);
		}

		if  (!streakMove_2)
		{
			streakMove_2=CCMotionStreak::create(2.0f, 1.0f,2.0f,m_streakColor,nColorPath.c_str()); //动态边框
			streakMove_2->setPosition(ccp(m_origin.x+m_size.width,m_origin.y+m_size.height));
			ParentNode_ItemEx->addChild(streakMove_2, 1);
		}
		return;
	}


	if (_drawBorder>0)
	{//原来是有边框就先删除
		if (drawNode)
		{
			ParentNode_ItemEx->removeChild(drawNode,true);
			drawNode = NULL;
		}
		if  (streakMove_1)
		{
			ParentNode_ItemEx->removeChild(streakMove_1,true);
			streakMove_1 = NULL;
		}
		if  (streakMove_2)
		{
			ParentNode_ItemEx->removeChild(streakMove_2,true);
			streakMove_2 = NULL;
		}
	}

	drawNode = CCDrawNode::create();
	ParentNode_ItemEx->addChild(drawNode);
	drawNode->drawPolygon(point,4, m_sColor, 1, m_sColor_);                                               //绘画边框

	streakMove_1=CCMotionStreak::create(2.0f, 1.0f,2.0f,m_streakColor,nColorPath.c_str()); //动态边框
	streakMove_1->setPosition(m_origin);
	ParentNode_ItemEx->addChild(streakMove_1, 1);

	streakMove_2=CCMotionStreak::create(2.0f, 1.0f,2.0f,m_streakColor,nColorPath.c_str()); //动态边框
	streakMove_2->setPosition(ccp(m_origin.x+m_size.width,m_origin.y+m_size.height));
	ParentNode_ItemEx->addChild(streakMove_2, 1);

	_drawBorder = colorIndex;
	//ccMessageBox_new("test","",true);
}


void KuiEffect::onUpdateEffect(float dt)
{
	//角度增加1.0f  
	if  (_drawBorder<=0) return;

	m_fAngle += 1.0f;  
	//计算拖尾的位置  
	CCPoint _curStreakPos;
	if  (loop>=4)
	{
		loop=0;
	}

	switch(loop)
	{
	case 0:
		{
			_curStreakPos.x=_cursprPos.x;
			_curStreakPos.y=_cursprPos.y+m_fAngle;
			if  (_curStreakPos.y>=_cursprPos.y+_cursprSzie.height)
			{
				loop=1;
				m_fAngle=0;
			}
		}
		break;
	case 1:
		{
			_curStreakPos.x=_cursprPos.x+m_fAngle;
			_curStreakPos.y=_cursprPos.y+_cursprSzie.height;
			if  (_curStreakPos.x>=_cursprPos.x+_cursprSzie.width)
			{
				loop=2;
				m_fAngle=0;
			}
		}
		break;
	case 2:
		{
			_curStreakPos.x=_cursprPos.x+_cursprSzie.width;
			_curStreakPos.y=_cursprPos.y+_cursprSzie.height-m_fAngle;
			if  (_curStreakPos.y<=_cursprPos.y)
			{
				loop=3;
				m_fAngle=0;
			}
		}
		break;
	case 3:
		{
			_curStreakPos.x=_cursprPos.x+_cursprSzie.width-m_fAngle;
			_curStreakPos.y=_cursprPos.y;
			if  (_curStreakPos.x<=_cursprPos.x)
			{
				loop=0;
				m_fAngle=0;
			}
		}
		break;
	default:
		{
			loop=0;
			m_fAngle=0;
		}
		break;
	}

	if  (streakMove_1)
	{
		streakMove_1->setPosition(_curStreakPos);//(CCDirector::sharedDirector()->convertToGL(_curStreakPos)
		//explosion->setPosition(_curStreakPos);
	}
}


void KuiEffect::onUpdateEffect_2(float dt)
{
	/*if (getDialogTagKey() == "3")
	{
		ccMessageBox_new("3", NULL, true);
	}*/

	if  (_drawBorder<=0) return;
	//角度增加1.0f  
	m_fAngle_2 += 1.0f;  
	//计算拖尾的位置  
	CCPoint _curStreakPos;
	if  (loop_2>=4)
	{
		loop_2=0;
	}

	switch(loop_2)
	{
	case 0:
		{
			_curStreakPos.x=_cursprPos.x+_cursprSzie.width;
			_curStreakPos.y=_cursprPos.y+_cursprSzie.height-m_fAngle_2;
			if  (_curStreakPos.y<=_cursprPos.y)
			{
				loop_2=1;
				m_fAngle_2=0;
			}
		}
		break;
	case 1:
		{
			_curStreakPos.x=_cursprPos.x+_cursprSzie.width-m_fAngle_2;
			_curStreakPos.y=_cursprPos.y;
			if  (_curStreakPos.x<=_cursprPos.x)
			{
				loop_2=2;
				m_fAngle_2=0;
			}
		}
		break;
	case 2:
		{
			_curStreakPos.x=_cursprPos.x;
			_curStreakPos.y=_cursprPos.y+m_fAngle_2;
			if  (_curStreakPos.y>=_cursprPos.y+_cursprSzie.height)
			{
				loop_2=3;
				m_fAngle_2=0;
			}
	
		}
		break;
	case 3:
		{
			_curStreakPos.x=_cursprPos.x+m_fAngle_2;
			_curStreakPos.y=_cursprPos.y+_cursprSzie.height;
			if  (_curStreakPos.x>=_cursprPos.x+_cursprSzie.width)
			{
				loop_2=0;
				m_fAngle_2=0;
			}
		}
		break;
	default:
		{
			loop_2=0;
			m_fAngle_2=0;
		}
		break;
	}

	if  (streakMove_2)
	{
		streakMove_2->setPosition(_curStreakPos);//(CCDirector::sharedDirector()->convertToGL(_curStreakPos)
		//explosion->setPosition(_curStreakPos);
	}
}
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiEffect::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

}
//执行上层对象的回调函数，关闭弹出框
void KuiEffect::buttonCallBackFunc(CCObject * pSender,int ver)
{
	CCNode * node = NULL;
	if (pSender)
	{
		node = dynamic_cast<CCNode *>(pSender);
		node->setTag(ver);
	}
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void KuiEffect::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuiEffect::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiEffect::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	//CheckBox
	return true;
}

//void KuiEffect::update(float delta)
//{
//	if (isOpen)
//	{
//
//	}
//}
//
//void KuiEffect::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//	if (isOpen)
//	{
//	}
//}
