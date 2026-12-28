//有按钮的　ｔａｌｋ　对话框
//
#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiProgressbar.h"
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
#include "../gamecore/KSkillManager.h"
#include "../gamecore/KItem.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiProgressbar::KuiProgressbar()
{
	isOpen = false;
	m_StartPos.x=0;
	m_StartPos.y=0;
	ZeroMemory(&proData,sizeof(nJinDuClient));
	proSpr = NULL;
	starttime = 0;
}

KuiProgressbar::~KuiProgressbar()
{
	isOpen = false;
}

//创建确定弹出框
KuiProgressbar * KuiProgressbar::create(KUiJinDuTiaoInfo* pJinDu,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	if (!pJinDu)
		return NULL;

	KuiProgressbar * popLayer = KuiProgressbar::create();
	popLayer->proData.nMsgidx = pJinDu->nMsgIndex;

	popLayer->proData.nTimeVal= pJinDu->nTimes;//总时间
	if (pJinDu->nTimes<=0)
       popLayer->proData.nTimeVal =10;

	t_sprintf(popLayer->ntitle, "%s", pJinDu->nTitle);
	t_sprintf(popLayer->proData.szCallFun, "%s", pJinDu->nCallFuc);
	t_sprintf(popLayer->proData.szParma, "%s", pJinDu->szParma);
	t_sprintf(popLayer->proData.szParmb, "%s", pJinDu->szParmb);
	t_sprintf(popLayer->proData.szParmc, "%s", pJinDu->szParmc);
	popLayer->addDialogData();
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


//初始化
bool KuiProgressbar::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\progressbar\\progressbar_back.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(winSize.width/2,winSize.height/2));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}


void KuiProgressbar::addDialogData()
{
	if  (!g_pCoreShell) return;
	CCSize nSize;
	nSize.width =128;
	nSize.height=24;
	m_StartPos.x =10;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =140-24;//+ITEM_CELL_SIZE/2;
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\progressbar\\progressbar_bit.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	
	if (bgCur==NULL)
		return;

	proSpr = CCSprite::createWithTexture(bgCur);
	proSpr->setAnchorPoint(ccp(0,0));
	proSpr->setPosition(ccp(10,7));
	proSpr->setScaleX(0); //设置缩放为０;
	ParentNode_ItemEx->addChild(proSpr);

	LabelTTF *ptextLabel = LabelTTF::create(translate(ntitle).c_str(),_language_FontPath,14,nSize,kCCTextAlignmentCenter);//Arial
	ptextLabel->setColor(Color3B::YELLOW);
	ptextLabel->setPosition(ccp(m_size.width/2,m_size.height-15));
	ParentNode_ItemEx->addChild(ptextLabel);

	/*cc_timeval m_pStartUpdate;
	CCTime::gettimeofdayCocos2d(&m_pStartUpdate,NULL);
	starttime = m_pStartUpdate.tv_sec*1000+m_pStartUpdate.tv_usec/1000;//毫秒timeGetTime();获得系统运行的时间
	*/
	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
	
	starttime = pInfo.npTime;  //记录打开窗口的秒数

}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiProgressbar::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
}
//执行上层对象的回调函数，关闭弹出框
void KuiProgressbar::buttonCallBackFunc(CCObject * pSender)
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
void KuiProgressbar::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

CCRect KuiProgressbar::getRect(CCNode* pNode,int i)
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
bool KuiProgressbar::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
    buttonCallBackFunc(NULL);
	return true;
}

void KuiProgressbar::update(float delta)
{
	if (isOpen && g_pCoreShell && proSpr)
	{
		KUiPlayerGameTime	pInfo;
		memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
		ZeroMemory(&pInfo,sizeof(pInfo));
		if (g_pCoreShell)
			g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
	   float ncTime=0;
	      ncTime=pInfo.npTime-starttime;	//时间差

       if (ncTime>0 && ncTime<=proData.nTimeVal)
	   {
		 float sX = ncTime/proData.nTimeVal;
		 proSpr->setScaleX(sX);
	     //m_Progress.Set2IntValue(ncTime,proData.nTimeVal);//设置进度
		 if (ncTime==proData.nTimeVal)
		 {//开始发送回调函数执行脚本
			 if (atoi(proData.szParmc)==1) 
			 {//是否循环执行--钓鱼
				 starttime=pInfo.npTime;        //记录执行的时间
				 g_pCoreShell->OperationRequest(GOI_JINDUTIAO_CALLBACK,(unsigned long)&proData,0);
				 proSpr->setScaleX(0);
				 //m_pSelf->m_Progress.Set2IntValue(0,proData.nTimeVal); //设置进度
			 }
             else
			 {//一次行 采集
			     starttime=pInfo.npTime; 
				 g_pCoreShell->OperationRequest(GOI_JINDUTIAO_CALLBACK,(unsigned long)&proData,0);
			     buttonCallBackFunc(NULL);
			 } 
		 }
	   }
	}
}

//void KuiProgressbar::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//}
