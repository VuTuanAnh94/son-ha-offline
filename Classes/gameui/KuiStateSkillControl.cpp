#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiStateSkillControl.h"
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
KuiStateSkillControl::KuiStateSkillControl()
{
	n_CurNpcIndex = 0;
	isOpen = false;
	nTouchBool=false;
	m_bScrolling=false;
	__isCanMove=true;

	nBakChickTime = 0;
	m_RoleStatePadIsOpen=false;

	skillBuffData.clear();
}

KuiStateSkillControl::~KuiStateSkillControl()
{
	isOpen = false;
	skillBuffData.clear();
}

//创建确定弹出框
KuiStateSkillControl * KuiStateSkillControl::create_(int nCurIndex)
{
	KuiStateSkillControl * popLayer = KuiStateSkillControl::create();
	popLayer->n_CurNpcIndex=nCurIndex;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(NULL,NULL);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiStateSkillControl::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setContentSize(CCSizeMake(1,1));//设置和窗口的大小   //(250,100));
	colorLayer->setPosition(origin.x+85,visibleSize.height+origin.y-170);
	//colorLayer->setVisible(false);
	ParentNode_ItemEx = colorLayer;
	//获得背景图片的大小
	m_size   = ParentNode_ItemEx->getContentSize();
	m_origin = ParentNode_ItemEx->getPosition();

	this->addChild(colorLayer,-1);
	
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiStateSkillControl::addDialogData()
{
	KIniFile  stateIni;
	//if (stateIni.Load("\\ui\\ui3_800\\技能状态列表.ini"))
	if (stateIni.Load("\\ui\\ui3\\UiStateSkillControl.ini"))
	{
		int i=0,count = 0;
		stateIni.GetInteger("BuffList", "BuffCount", 0, &count);
		skillIcondata nTempData;
		char nKey[64];
        
		for (i=0;i<count;i++)
		{
			ZeroMemory(&nTempData, sizeof(skillIcondata));
			t_sprintf(nKey, "Buff_%d_ID",i );
			stateIni.GetInteger("BuffList",nKey,0,&nTempData.buffid);
			t_sprintf(nKey, "Buff_%d_IsDebuff", i);
			stateIni.GetInteger("BuffList", nKey, 0, &nTempData.IsDebuff);
			t_sprintf(nKey, "Buff_%d_Name", i);
			stateIni.GetString("BuffList", nKey,"", nTempData.buffName,sizeof(nTempData.buffName));
			t_sprintf(nKey, "Buff_%d_Image", i);
			stateIni.GetString("BuffList", nKey, "", nTempData.buffPath, sizeof(nTempData.buffPath));
			t_sprintf(nKey, "Buff_%d_Desc", i);
			stateIni.GetString("BuffList", nKey, "", nTempData.buffdesc, sizeof(nTempData.buffdesc));
			skillBuffData.insert(make_pair(nTempData.buffid, nTempData));
		}
		stateIni.Clear();
	}
}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiStateSkillControl::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
}

//执行上层对象的回调函数，关闭弹出框
void KuiStateSkillControl::buttonCallBackFunc(CCObject * pSender)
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
void KuiStateSkillControl::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

void KuiStateSkillControl::setLayerVisible(bool ver)
{
	if  (ParentNode_ItemEx)
		ParentNode_ItemEx->setVisible(ver);
}

CCRect KuiStateSkillControl::getRect(CCNode* pNode,int i)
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

void KuiStateSkillControl::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//触摸函数ccTouchBegan，返回true
bool KuiStateSkillControl::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
    CCLOG("KuiStateSkillControl 191");
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0,0,m_size.width,m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	return nTouchBool;
}

//移动中
void KuiStateSkillControl::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

//自定义从调用层移动
void KuiStateSkillControl::moveLayer(CCPoint n_location,CCPoint n_LocationInView)
{
	if (!m_bScrolling ||!__isCanMove) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(n_LocationInView));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}

void KuiStateSkillControl::EndedLayer()
{
	if (!m_bScrolling) return;
	m_bScrolling = false;
}

void   KuiStateSkillControl::upRoleInfo(float nMinVer,float nMaxVer,int nKind)
{

}


void KuiStateSkillControl::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuiStateSkillControl::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if  (!isOpen || n_CurNpcIndex<=0 || n_CurNpcIndex>=MAX_NPC/* || !ParentNode_ItemEx->isVisible()*/) return;

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	
	KStateNode* pNode;
	pNode = (KStateNode *)Npc[n_CurNpcIndex].m_StateSkillList.GetHead(); //第一个节点的 技能
	//KStateNode *mNode =(KStateNode *)m_StateSkillList.GetStatusNode(5);  //第5个节点的技能
	int nMunTime=-1;
	int nCount=0;
	float nStartX = origin.x+90;
	float nStartY = visibleSize.height+origin.y-32;
	float nOffSetX= 26;
	char nIconName[128], _nIconName[128];

	while(pNode)
	{
		if (pNode->m_SkillID>0 && pNode->m_LeftTime>0)
		{//ID相同 如果有这个技能
		//	ISkill *pSkill = g_SkillManager.GetSkill(pNode->m_SkillID,1);
			//if  (pSkill)
		//	{
		//		if (!pSkill->getIconPath().empty())
		//			t_sprintf(_nIconName, "%s", pSkill->getIconPath().c_str());

			    if (skillBuffData.count(pNode->m_SkillID))
					t_sprintf(_nIconName, "%s", skillBuffData[pNode->m_SkillID].buffPath);
				else
					t_sprintf(_nIconName, "%s", "\\spr\\others\\问号.spr");

				g_StrLower(_nIconName);

				CCTexture2D *pPic = _getinidata.findinidata_new(_nIconName,0,&m_nWidth,&m_nHeight,&nFrams);
				if  (pPic)
				{
					CCRect ccRectTexture2D=CCRectMake(0,0,0,0);
					ccRectTexture2D = CCRectMake(nStartX+nOffSetX*nCount,nStartY-pPic->getContentSize().height,pPic->getContentSize().width/**0.6*/,pPic->getContentSize().height/**0.6*/);
					pPic->getInRect(ccRectTexture2D);

					if  (!ParentNode_ItemEx->isVisible())
						ParentNode_ItemEx->setVisible(true);

					nCount++;
				}
		//	}
		}
		pNode = (KStateNode *)pNode->GetNext();
	}

	if  (nCount==0 && ParentNode_ItemEx->isVisible())
	     ParentNode_ItemEx->setVisible(false);
}
