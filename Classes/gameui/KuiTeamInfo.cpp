#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "Uiglobaldata.h"
#include "../engine/CXmlStream.h"
#include "KuiTeamInfo.h"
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
#include "../gamecore/KPlayer.h"
//#include "../gamescene/KScenePlaceC.h"
//#include "../gamecore/KSubWorld.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiTeamInfo::KuiTeamInfo()
{
	isOpen = false;
	ZeroMemory(m_memberList,sizeof(memberListData)*MAX_COUNT_MEMBER);
	memset(&m_UInfo, 0, sizeof(KUiPlayerTeam));
	m_pPlayersList = NULL;
	nTouchBool=false;
}

KuiTeamInfo::~KuiTeamInfo()
{
	isOpen = false;

	Clear();
}

void KuiTeamInfo::Clear()
{

	memset(&m_UInfo, 0, sizeof(KUiPlayerTeam));

	if (m_pPlayersList)
	{
			free(m_pPlayersList);
			m_pPlayersList = NULL;
	}
}

//创建确定弹出框
KuiTeamInfo * KuiTeamInfo::create_()
{
	KuiTeamInfo * popLayer = KuiTeamInfo::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(NULL,NULL);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTeamInfo::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0,0,0,0);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	bgSize  = CCSizeMake(120,250);
	colorLayer->setContentSize(bgSize); //整个屏幕
	ParentNode_Team= colorLayer;         //-1+45  +43
	colorLayer->setPosition(ccp(origin.x+10,visibleSize.height+origin.y-362));
	this->addChild(colorLayer);
	//获得背景图片的大小
	CCSize contentSize = colorLayer->getContentSize();
	m_size = contentSize;
	m_origin = colorLayer->getPosition();

	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiTeamInfo::addDialogData()
{
	if  (!g_pCoreShell) return;


	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D* nPicTexture=NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\组队预览\\background.spr");
	g_StrLower(nSprName);

	nPicTexture = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (nPicTexture==NULL)
		return ;

    CCTexture2D* nLifeTexture=NULL;
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\组队预览\\blood.spr");
	g_StrLower(nSprName);
	nLifeTexture = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);


	CCTexture2D* nManaTexture=NULL;
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\组队预览\\mana.spr");
	g_StrLower(nSprName);
	nManaTexture = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);

	CCTexture2D* nHeadTexture=NULL;
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\组队预览\\男1.spr");
	g_StrLower(nSprName);
	nHeadTexture = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);

	float offsetU=30;
	for (int k=0;k<MAX_COUNT_MEMBER;k++)
	{//开始显示ui 

		m_memberList[k].m_background = CCSprite::createWithTexture(nPicTexture);


		m_memberList[k].m_HeadPic =CCSprite::createWithTexture(nHeadTexture);
		//m_memberList[k].m_HeadPic->setColor(Color3B::YELLOW);
		m_memberList[k].m_HeadPic->setAnchorPoint(ccp(0,0));
		m_memberList[k].m_HeadPic->setPosition(ccp(1,1));
		m_memberList[k].m_background->addChild(m_memberList[k].m_HeadPic);

		
		m_memberList[k].m_Name = LabelTTF::create("test name",_language_FontPath,14);
		//m_memberList[k].m_Name->setColor(Color3B::YELLOW);
		m_memberList[k].m_Name->setAnchorPoint(ccp(0,0));
		m_memberList[k].m_Name->setPosition(ccp(26,14));
		m_memberList[k].m_background->addChild(m_memberList[k].m_Name);

		m_memberList[k].m_blood = CCSprite::createWithTexture(nLifeTexture);
		m_memberList[k].m_blood->setAnchorPoint(ccp(0,0));
		m_memberList[k].m_blood->setPosition(ccp(26,5));
		m_memberList[k].m_background->addChild(m_memberList[k].m_blood);

		m_memberList[k].m_mana = CCSprite::createWithTexture(nManaTexture);
		m_memberList[k].m_mana->setAnchorPoint(ccp(0,0));
		m_memberList[k].m_mana->setPosition(ccp(26,2));
		m_memberList[k].m_background->addChild(m_memberList[k].m_mana);

		m_memberList[k].setHideOrShow(true); //隐藏
		m_memberList[k].m_background->setAnchorPoint(ccp(0,0));
		m_memberList[k].m_background->setPosition(ccp(0,m_size.height-offsetU*(k+1)));
		ParentNode_Team->addChild(m_memberList[k].m_background);
		//m_memberList[k].Remove(ParentNode_Team);
	}
	//CCsprinte

	m_bScrolling = false;
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiTeamInfo::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiTeamInfo::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

void KuiTeamInfo::UpdateData(KUiPlayerTeam* pInfo)
{
	Clear();

	for (int k=0;k<MAX_COUNT_MEMBER;k++)
	{//开始显示ui 
		m_memberList[k].setHideOrShow(false); //隐藏
	}
	
	if (pInfo)
		m_UInfo = *pInfo;
	else if (!g_pCoreShell->TeamOperation(TEAM_OI_GD_INFO, (unsigned long)&m_UInfo, 0))
	{
		memset(&m_UInfo, 0, sizeof(m_UInfo));
	}

	if (m_UInfo.cNumMember > 0)
	{
		m_pPlayersList = (KUiPlayerItem*)malloc(sizeof(KUiPlayerItem) * (m_UInfo.cNumMember));

		if (m_pPlayersList)
		{
			int nCount = g_pCoreShell->TeamOperation(TEAM_OI_GD_MEMBER_LIST,
				(unsigned long)m_pPlayersList,m_UInfo.cNumMember); //获取队伍的 人数

		   char  HeadImage[128]={0};
		   int m_nWidth,m_nHeight,nFrams;
		   CCTexture2D* nPicTexture=NULL;
		   SPRFRAMSINFO nSprInfo;
		   ZeroMemory(&nSprInfo,sizeof(nSprInfo));

           if  (nCount == m_UInfo.cNumMember)
			  for (int i=0;i<nCount;i++)
			  {//开始显示ui 
				   m_memberList[i].nNpcIndex = m_pPlayersList[i].uId;

				  if  (m_memberList[i].m_Name)
					  m_memberList[i].m_Name->setString(translate(U2V(m_pPlayersList[i].Name).c_str()).c_str());

				  //第一个显示队长
				  if (i==0 && m_pPlayersList[0].uId)//为队长
				  {//队长画旗帜  \spr\Ui4\主界面\组队预览\d队旗.spr
					   m_memberList[i].m_Name->setColor(Color3B::YELLOW);
				  }

				  int nNum;
				  if (g_pCoreShell->GetGameData(GDI_PLAYER_IS_MALE, 0,m_pPlayersList[i].uId))  // 获取是男或女
				  {
					  nNum=GetRandomNumber(1,24);
					  t_sprintf(HeadImage, "%s%d%s", "\\spr\\Ui4\\主界面\\组队预览\\男",nNum,".spr");
				  }
				  else
				  {	
					  nNum=GetRandomNumber(1,11);
					  t_sprintf(HeadImage, "%s%d%s", "\\spr\\Ui4\\主界面\\组队预览\\女",nNum,".spr");
				  }

				  g_StrLower(HeadImage);
				  nPicTexture = _getinidata.findinidata_one(HeadImage,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);

				  if  (nPicTexture && m_memberList[i].m_HeadPic)
				  {
				       m_memberList[i].m_HeadPic->setTexture(nPicTexture);
				  }

				  m_memberList[i].setHideOrShow(true); //隐藏
			  }
		}
		else
			m_UInfo.cNumMember = 0; //队伍成员
	}

}
//关闭弹出框
void KuiTeamInfo::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


CCRect KuiTeamInfo::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数ccTouchBegan，返回true
bool KuiTeamInfo::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	//buttonCallBackFunc(NULL);

	CCPoint point = ParentNode_Team->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	
	for (int k = 0; k < MAX_COUNT_MEMBER; k++)
	{//开始显示ui 
		if (m_memberList[k].m_background &&m_memberList[k].m_background->isVisible())
		{//显示中得
			CCRect rect = CCRectMake(m_memberList[k].m_background->getPosition().x, m_memberList[k].m_background->getPosition().y, m_memberList[k].m_background->getContentSize().width, m_memberList[k].m_background->getContentSize().height);
			bool _bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
			if (_bScrolling&&g_GameWorld)
			{
				//int nNpxIndex=NpcSet.SearchName((char *)m_memberList[k].m_Name->getString().c_str());
				//在附近就可以查询得 
				int nNpxIndex = NpcSet.SearchID(m_memberList[k].nNpcIndex);
				if (nNpxIndex > 0 && nNpxIndex < MAX_NPC && nNpxIndex!=Player[CLIENT_PLAYER_INDEX].m_nIndex)
					g_GameWorld->OpenSelNpcDialog(nNpxIndex, -1);	

				if (nNpxIndex <= 0)
				{//输入名字

				}
				//ccMessageBox_new((char *)m_memberList[k].m_Name->getString().c_str(), "TEST");
				return true;
			}
		}
	}
	
	return nTouchBool;
}
//移动中
void KuiTeamInfo::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	
}
//移动结束
void KuiTeamInfo::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

}


void KuiTeamInfo::update(float delta)
{
	if (g_GameWorld && isOpen && g_pCoreShell)
	{
		for (int k=0;k<MAX_COUNT_MEMBER;k++)
		{//渲染　血量　和　内力多少
			//ccMessageBox_new("test001","test",true);
			m_memberList[k].setPicPersent(); 
		}
	}
}
