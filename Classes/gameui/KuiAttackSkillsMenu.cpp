#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "Uiglobaldata.h"
#include "../engine/CXmlStream.h"
#include "KuiAttackSkillsMenu.h"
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
#include "../gamescene/KScenePlaceC.h"
#include "../gamecore/KSubWorld.h"
#include "../gamecore/KSubWorldSet.h"
#include "../gamecore/KPlayer.h"
#include "../gameui/KuiEffect.h"
//#include "../gamecore/KSkillManager.h"
//#include "../gamecore/KItem.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MAX_LOOP_TIME	180
KuiAttackSkillsMenu::KuiAttackSkillsMenu()
{
	isOpen = false;
	for (int i = 0; i < MAX_COUNT_C; i++)
	{
		clipper[i] = NULL;
		content_Map[i] = NULL;
	}
	
	nPartNode         = NULL;	
	nMapPicSpr = NULL;
	pPointLabel = NULL;
	BtnFlag     = NULL;
	__loopTime = 0;
	nDownTime  = 0;
	m_lastPoint = ccp(0,0);
	mask = NULL;
}

KuiAttackSkillsMenu::~KuiAttackSkillsMenu()
{
	isOpen = false;
}

//创建确定弹出框
KuiAttackSkillsMenu * KuiAttackSkillsMenu::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiAttackSkillsMenu * popLayer = KuiAttackSkillsMenu::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiAttackSkillsMenu::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//精灵帧缓存
	//CCSpriteFrameCache * sfCache = CCSpriteFrameCache::sharedSpriteFrameCache();
	//sfCache->addSpriteFramesWithFile("p_tips.plist");
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0,0,0,125);

	mask = Sprite::create("mask.png");
	mask->setAnchorPoint(ccp(0, 0));

	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	bgSize = mask->getContentSize();// CCSizeMake(360, 360);
	colorLayer->setContentSize(bgSize);
	ParentNode_Team= colorLayer;//-1+45  +43
	colorLayer->setPosition(ccp(winSize.width/2-bgSize.width/2,winSize.height/2-bgSize.height/2));
	ParentNode_Team->setZOrder(-1);
	this->addChild(colorLayer);
	//获得背景图片的大小
	CCSize contentSize = colorLayer->getContentSize();
	m_size = contentSize;
	m_origin = colorLayer->getPosition();

	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(Touch::DispatchMode::ONE_BY_ONE);   //禁止多点触摸
	return true;
}


void  KuiAttackSkillsMenu::teseCallBakc(CCNode *pNode)
{

}

void KuiAttackSkillsMenu::addDialogData()
{
	if  (!g_pCoreShell) return;

	int nRoleMpsX,nRoleMpsY,nMapidx;
	nMapidx = g_GameWorld->getMapIdx();
	g_ScenePlace.GetSceneFocus(nMapidx,nRoleMpsX,nRoleMpsY);
	nRoleDisX = nRoleMpsX-maxMapRc.left*512;     //人物距离原点的距离 offx  宽度
	nRoleDisY = nRoleMpsY-maxMapRc.top*1024;     //人物距离原点的距离 offy  高度

	CCTexture2D* nPicTexture=NULL;
	char nSprFileKey[64]={0};
	char mjpgPath[256];
	t_sprintf(mjpgPath, "%s", maxMapPicPath.c_str());
	DWORD nFielpahtdwid = g_FileName2Id(mjpgPath);
	t_sprintf(nSprFileKey,"%u-%d",nFielpahtdwid,0);
	nPicTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFileKey);

	if  (!nPicTexture)
	{
		if  (_nbPicMapType==1)
			nPicTexture = CCTextureCache::sharedTextureCache()->addImage(maxMapPicPath.c_str());

		if (!nPicTexture)
			return;
	}

	nTextureSize = nPicTexture->getContentSize();

	int i = 0;
	Size nClipSize = Size(360, 360);
	float oFFsetX = 0;

	for (i = 0; i < MAX_COUNT_C; i++)
	{
		clipper[i] = CCClippingNode::create();//创建一个可显示区域
		clipper[i]->setTag(i+1);
		clipper[i]->setContentSize(nClipSize);
		clipper[i]->setAnchorPoint(ccp(0, 0));
		clipper[i]->setPosition(ccp(/*m_size.width / 2 - nClipSize.width/2+*/ oFFsetX, m_size.height / 2 - nClipSize.height / 2));
		oFFsetX += 70;
		ParentNode_Team->addChild(clipper[i]);

		//绘画一个可视圆形区域
		/*CCDrawNode *stencil = CCDrawNode::create();
		stencil->setAnchorPoint(ccp(0, 0));
		stencil->drawSolidCircle(Vec2(clipper[i]->getContentSize().width / 2, clipper[i]->getContentSize().height / 2), 30, CC_DEGREES_TO_RADIANS(90), 50, 1.0f, 1.0f, Color4F(0.0f, 1.0f, 0.0f, 1.0f));
		stencil->setPosition(Vec2(0, 0));
		clipper[i]->setStencil(stencil);*/

		clipper[i]->setAlphaThreshold(0.0f);
		clipper[i]->setStencil(mask);

		//绘制地图
		content_Map[i] = CCSprite::createWithTexture(nPicTexture);
		content_Map[i]->setTag(2);
		//content_Map->setAnchorPoint(ccp(0,0));
		content_Map[i]->setPosition(ccp(clipper[i]->getContentSize().width / 2, clipper[i]->getContentSize().height / 2));
		clipper[i]->addChild(content_Map[i]);
   }


}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiAttackSkillsMenu::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiAttackSkillsMenu::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParent();
}

//关闭弹出框
void KuiAttackSkillsMenu::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuiAttackSkillsMenu::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiAttackSkillsMenu::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Team->getContentSize().width*/, m_size.height/* ParentNode_Team->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	m_origin = ParentNode_Team->getPosition();

	for (int i = 0; i < MAX_COUNT_C; i++)
	{
		CCPoint point_ = clipper[i]->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
		CCRect rect = CCRectMake(/*clipper->getPosition().x, clipper->getPosition().y*/0, 0, clipper[i]->getContentSize().width, clipper[i]->getContentSize().height);
		bool m_bScrolling_ = rect.containsPoint(point_); //如果在范围内 就可以拖动

		if (m_bScrolling_)
		{//在范围内就可以 打开大地图
			CCFadeTo* fadeto88 = CCFadeTo::create(0.5, 88);
			CCFadeTo* fadeto255 = CCFadeTo::create(1, 255);
			CCActionInterval* fadeaction = CCSequence::create(fadeto88, fadeto255, NULL);
			content_Map[i]->runAction(CCRepeatForever::create(fadeaction));
			break;
		}
	}
	
	if (!m_bScrolling)
		return false;  //可以穿透

	return true;
}
//移动中
void KuiAttackSkillsMenu::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;

	CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff = ccpSub(point, m_lastPoint);
	ParentNode_Team->setPosition(ccpAdd(ParentNode_Team->getPosition(), diff));
	m_origin = ParentNode_Team->getPosition();
	m_lastPoint = point;

}
//移动结束
void KuiAttackSkillsMenu::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	m_origin = ParentNode_Team->getPosition();
}

void KuiAttackSkillsMenu::update(float delta)
{
	//if (g_GameWorld && isOpen && g_pCoreShell)
	//{
	//	
}

void KuiAttackSkillsMenu::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//_customCommand[0].init(_globalZOrder);//, transform, flags
	//_customCommand[0].func = CC_CALLBACK_0(KuiAttackSkillsMenu::onDraw, this, transform, flags/*, bgCur, nTempRc*/);
	////_customCommand.isMany = true;
	//renderer->addCommand(&_customCommand[0]);
	//return;
}
