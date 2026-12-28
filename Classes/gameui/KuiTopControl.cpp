#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiTopControl.h"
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

#include "../gameui/KuiRoleState.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MOVE_TIME 2
KuiTopControl::KuiTopControl()
{
	n_CurNpcIndex = 0;
	isOpen = false;
	nTouchBool=false;
	m_bScrolling=false;
	__isCanMove=true;

	nBakChickTime = 0;
	plifeLabel = NULL; //生命
	pNeiLiLabel = NULL;//内力
	pTiLiLabel = NULL;//体力
	pExpLabel = NULL;//经验
	plevelLabel = NULL;//等级
	pPaiLabel = NULL;//排名

	plife_spr= NULL; //生命
	pNeiLi_spr= NULL;//内力
	pTiLi_spr= NULL;//体力
	pExp_spr= NULL;//经验
	bgSprite = NULL;

	m_RoleStatePadIsOpen=false;
}

KuiTopControl::~KuiTopControl()
{
	isOpen = false;
}

//创建确定弹出框
KuiTopControl * KuiTopControl::create_(int nCurIndex)
{
	KuiTopControl * popLayer = KuiTopControl::create();
	popLayer->n_CurNpcIndex=nCurIndex;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(NULL,NULL);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTopControl::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\新血条面板.spr"); //"\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D *pRole = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	winSize = CCDirector::sharedDirector()->getWinSize();

	//CCSize size_ =  CCDirector::sharedDirector()->getVisibleSize();
	//CCSize size_ = CCDirector::sharedDirector()->getWinSizeInPixels();
	//CCPoint origin_ = CCDirector::sharedDirector()->getVisibleOrigin();

	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
    if  (pRole)
	   colorLayer->setContentSize(CCSizeMake(pRole->getContentSize().width,30));//设置和窗口的大小
	else
	   colorLayer->setContentSize(CCSizeMake(350,30));//设置和窗口的大小

	if (pRole)
	   colorLayer->setPosition((origin.x+visibleSize.width)/2-pRole->getContentSize().width/2,visibleSize.height+origin.y-30);
	else
		colorLayer->setPosition(winSize.width/2-350/2,winSize.height-30);

	ParentNode_ItemEx = colorLayer;
	//获得背景图片的大小
	m_size   = ParentNode_ItemEx->getContentSize();
	m_origin = ParentNode_ItemEx->getPosition();

	if (pRole)
	{//人物属性按钮	
		bgSprite =CCSprite::createWithTexture(pRole);
		bgSprite->setAnchorPoint(ccp(0,0));
		bgSprite->setPosition(ccp(0,m_size.height-bgSprite->getContentSize().height));
		ParentNode_ItemEx->addChild(bgSprite);
	}

	this->addChild(colorLayer);
	

	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiTopControl::addDialogData()
{
	if  (!g_pCoreShell) return;

	CCTexture2D *pCurText=NULL;
	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\生命条.spr");
	g_StrLower(nSprName);
	float nTempOffsetY=2.5;
	pCurText = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (pCurText)
	{//人物属性按钮	
	  plife_spr =CCSprite::createWithTexture(pCurText);
	  plife_spr->setAnchorPoint(ccp(0,0));
	  plife_spr->setPosition(ccp(58,nTempOffsetY));
	  bgSprite->addChild(plife_spr);

	  //plifeLabel = LabelTTF::create("0/0", _language_FontPath, 14);
      plifeLabel = Label::createWithBMFont("fonts/font_14.fnt", "0/0");
	  //plifeLabel =  CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
	  //plifeLabel->setScale(14.00/16.00);
	  plifeLabel->setPosition(ccp(plife_spr->getPosition().x+plife_spr->getContentSize().width/2,-8));
	  bgSprite->addChild(plifeLabel);
	}

	plevelLabel =  CCLabelBMFont::create("255",UI_GAME_FONT_NUMBER);
	plevelLabel->setScale(14.00/16.00);
	plevelLabel->setPosition(ccp(45,nTempOffsetY+5));
	bgSprite->addChild(plevelLabel);

	//pPaiLabel =  CCLabelBMFont::create("999",UI_GAME_FONT_NUMBER); //fix by tuanln
	//pPaiLabel->setScale(14.00/16.00);
	//pPaiLabel->setPosition(ccp(bgSprite->getContentSize().width-16,nTempOffsetY+5));
	//bgSprite->addChild(pPaiLabel);

	pCurText=NULL;
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\内力条.spr");
	g_StrLower(nSprName);
	pCurText = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (pCurText)
	{
		pNeiLi_spr =CCSprite::createWithTexture(pCurText);
		pNeiLi_spr->setAnchorPoint(ccp(0,0));
		pNeiLi_spr->setPosition(ccp(plife_spr->getPositionX()+plife_spr->getContentSize().width+5,nTempOffsetY));
		bgSprite->addChild(pNeiLi_spr);

		//pNeiLiLabel = LabelTTF::create("0/0", _language_FontPath, 14);
		pNeiLiLabel = Label::createWithBMFont("fonts/font_14.fnt", "0/0");
		//pNeiLiLabel =  CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
		//pNeiLiLabel->setScale(14.00/16.00);
		pNeiLiLabel->setPosition(ccp(pNeiLi_spr->getPosition().x+pNeiLi_spr->getContentSize().width/2,-8));
		bgSprite->addChild(pNeiLiLabel);

	}

	pCurText=NULL;
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\体力条.spr");
	g_StrLower(nSprName);
	pCurText = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (pCurText)
	{//人物属性按钮	
		pTiLi_spr =CCSprite::createWithTexture(pCurText);
		pTiLi_spr->setAnchorPoint(ccp(0,0));
		pTiLi_spr->setPosition(ccp(pNeiLi_spr->getPositionX()+plife_spr->getContentSize().width+4,nTempOffsetY));
		bgSprite->addChild(pTiLi_spr);

		pTiLiLabel = Label::createWithBMFont("fonts/font_14.fnt", "0/0");
		//pTiLiLabel = LabelTTF::create("0/0", _language_FontPath, 14);
		//pTiLiLabel =  CCLabelBMFont::create("0/0",UI_GAME_FONT_NUMBER);
		//pTiLiLabel->setScale(14.00/16.00);
		pTiLiLabel->setPosition(ccp(pTiLi_spr->getPosition().x+pTiLi_spr->getContentSize().width/2,-8));
		bgSprite->addChild(pTiLiLabel);
	}

	pCurText=NULL;
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\主界面\\经验条.spr");
	g_StrLower(nSprName);
	pCurText = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (pCurText)
	{//人物属性按钮	
		pExp_spr =CCSprite::createWithTexture(pCurText);
		pExp_spr->setAnchorPoint(ccp(0,0));
		pExp_spr->setPosition(ccp(pTiLi_spr->getPositionX()+plife_spr->getContentSize().width+4,nTempOffsetY));
		bgSprite->addChild(pExp_spr);

		pExpLabel = Label::createWithBMFont("fonts/font_14.fnt", "0/0");
		//pExpLabel = LabelTTF::create("%0", _language_FontPath,14);
		//pExpLabel->enableStroke(ccColor3B::BLACK,1);
		//pExpLabel = LabelTTF::create("0/0",UI_GAME_FONT_NUMBER);
		//pExpLabel->setScale(14.00/16.00);
		pExpLabel->setPosition(ccp(pExp_spr->getPosition().x+pExp_spr->getContentSize().width/2,-8));
		bgSprite->addChild(pExpLabel);
	}

}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiTopControl::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
}

//执行上层对象的回调函数，关闭弹出框
void KuiTopControl::buttonCallBackFunc(CCObject * pSender)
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
void KuiTopControl::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


//void KuiTopControl::setRegisterWithTouchDispatcher(int nVer)
//{
//	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,nVer,true);
//}
/*
//重写触摸注册函数，重新给定触摸级别
void KuiTopControl::registerWithTouchDispatcher()
{
	//这里的触摸优先级设置为－128，与CCMenu同级，保证了屏蔽下方的触摸
	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,2, true);
}
*/
CCRect KuiTopControl::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	/*CCPoint nTempPoint;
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
	}*/
	return rc;
}

void KuiTopControl::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//触摸函数onTouchBegan，返回true
bool KuiTopControl::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{

	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0,0,m_size.width,m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	return nTouchBool;
}

//移动中
void KuiTopControl::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

//自定义从调用层移动
void KuiTopControl::moveLayer(CCPoint n_location,CCPoint n_LocationInView)
{
	if (!m_bScrolling ||!__isCanMove) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(n_LocationInView));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

void KuiTopControl::EndedLayer()
{
	if (!m_bScrolling) return;
	m_bScrolling = false;
}

void   KuiTopControl::upRoleInfo(float nMinVer,float nMaxVer,int nKind)
{
    float nTempScalX=0;
	char nTempStr[64];
	switch(nKind)
	{
	case 0:
		{
			if  (plife_spr)
			{
				nTempScalX =nMinVer/nMaxVer;
				if  (nTempScalX>1)
					nTempScalX=1;
				if  (nTempScalX<0)
					nTempScalX=0;
				plife_spr->setScaleX(nTempScalX);
			}
			if (plifeLabel)
			{
				t_sprintf(nTempStr,"%d/%d",(int)nMinVer,(int)nMaxVer);//,100*nTempScalX,"%%"
				plifeLabel->setString(nTempStr);
			}
		}
		break;
	case 1:
		{
			if  (pNeiLi_spr)
			{
				nTempScalX =nMinVer/nMaxVer;
				if  (nTempScalX>1)
					nTempScalX=1;
				if  (nTempScalX<0)
					nTempScalX=0;
				pNeiLi_spr->setScaleX(nTempScalX);
			}
			if (pNeiLiLabel)
			{
				t_sprintf(nTempStr,"%d/%d",(int)nMinVer,(int)nMaxVer);//,100*nTempScalX,"%%"
				pNeiLiLabel->setString(nTempStr);
			}
		}
		break;
	case 2:
		{
			if  (pTiLi_spr)
			{
				nTempScalX =nMinVer/nMaxVer;
				if  (nTempScalX>1)
					nTempScalX=1;
				if  (nTempScalX<0)
					nTempScalX=0;
				pTiLi_spr->setScaleX(nTempScalX);
			}
			if (pTiLiLabel)
			{
				t_sprintf(nTempStr,"%d/%d",(int)nMinVer,(int)nMaxVer);//,100*nTempScalX,"%%"
				pTiLiLabel->setString(nTempStr);
			}
		}
		break;
	case 3:
		{
			if  (pExp_spr)
			{
				nTempScalX =nMinVer/nMaxVer;
				if  (nTempScalX>1)
					nTempScalX=1;
				if  (nTempScalX<0)
					nTempScalX=0;
				pExp_spr->setScaleX(nTempScalX);

				if (pExpLabel)
				{
					//t_sprintf(nTempStr, "%d/%%%0.0f", (int)nMinVer,100*nTempScalX);//%d
					t_sprintf(nTempStr, "%%%0.0f",100 * nTempScalX);
					pExpLabel->setString(nTempStr);
				}
			}	
		}
		break;
	case 4:
		{
			if (plevelLabel)
			{
				t_sprintf(nTempStr,"%d",(int)nMinVer);//,100*nTempScalX,"%%"
				plevelLabel->setString(nTempStr);
			}
		}
		break;
	case 5:
		{
			if (pPaiLabel)
			{
				t_sprintf(nTempStr,"%d",(int)nMinVer);//,100*nTempScalX,"%%"
				pPaiLabel->setString(nTempStr);
			}
		}
		break;
	default:
		break;
	}
}


void KuiTopControl::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuiTopControl::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{

}
