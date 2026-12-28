#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "Kuiskill.h"
#include "KuiItem.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KPlayer.h"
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
#include "../gameui/KuiSkilldesc.h"
#include "../gameui/KCheckbox.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

Kuiskill::Kuiskill()
{
	isOpen = false;
	memset(Skills,0,sizeof(KUiSkillData) * 50);
	nRemainSkillPoint = 0;
	pSkillPointLabel  = NULL;
	pSkillInfoLabel   = NULL;
	colorLayer        = NULL;
	nSkillCount       = 0;
	nCurSelindex      = 0;
}

Kuiskill::~Kuiskill()
{
	isOpen = false;
	nRemainSkillPoint = 0;
	pSkillPointLabel  = NULL;
	colorLayer        = NULL;
	pSkillInfoLabel   = NULL;
}

//创建确定弹出框
Kuiskill * Kuiskill::create(int m_Kind,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	Kuiskill * popLayer = Kuiskill::create();
	//popLayer->setTitle(title);
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool Kuiskill::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	//设置这个层的背景图片，并且设置其位置为屏幕中点
	//CCSpriteFrame * f_tips_box = sfCache->spriteFrameByName("ui/state/skill.png");
	CCSprite * spriteBox = CCSprite::create("ui/state/skill.png");//CCSprite::createWithSpriteFrame(f_tips_box);
	//m_bgSprite = spriteBox;
	ParentNode_Fight = spriteBox;
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2,origin.y+visibleSize.height/2+30));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void Kuiskill::addDialogData()
{
    pSkillPointLabel = LabelTTF::create("", _language_FontPath, 12);//Arial
	pSkillPointLabel->setPosition(ccp(180,50));
	ParentNode_Fight->addChild(pSkillPointLabel,1);

	int NewscrX =0,NewscrY =0;
	CCTexture2D * pNormalTexture   = GetiniData("\\Spr\\Ui3\\状态与装备\\状态加点按钮改.spr",0,0,0,0,&NewscrX,&NewscrY,0,true);
	CCTexture2D * pDisabledTexture = GetiniData("\\Spr\\Ui3\\状态与装备\\状态加点按钮改.spr",1,0,0,0,&NewscrX,&NewscrY,0,true);
	CCTexture2D * pSelectedTexture = GetiniData("\\Spr\\Ui3\\状态与装备\\状态加点按钮改.spr",2,0,0,0,&NewscrX,&NewscrY,0,true);
	CCMenuItemImage * paddPointItem =NULL;
   if (pNormalTexture&&pDisabledTexture&&pSelectedTexture)
   {
	 paddPointItem = CCMenuItemImage::createWithTexture(
		pDisabledTexture,
		pSelectedTexture,
		pNormalTexture,this,menu_selector(Kuiskill::addskillpoint));
	 paddPointItem->setPosition(ccp(0,0));
	 paddPointItem->setAnchorPoint(ccp(0,0));
	 paddPointItem->setScaleX(9.0);
	 paddPointItem->setScaleY(6.0);
	//itemaddmaop->setTag(1);   //设置标志
	 CCMenu *newmenu=CCMenu::create(paddPointItem,NULL);  // 此步很关键，否则只是菜单项，但不能点击
	 newmenu->setAnchorPoint(ccp(0,0));
	 newmenu->setPosition(ccp(m_size.width/2+35,m_size.height/2-90)); //m_size.width-pSelectedTexture->getContentSize().width*3-30,42
	 ParentNode_Fight->addChild(newmenu,1);
   }
    //创建两个按钮  攻击技能 和 右键的设置
   /*CCSprite *LeftSortSpr = KCheckbox::create("ui/btn_sel.png","ui/btn_sel.png","测试按钮");
   if (LeftSortSpr)
   {
	   LeftSortSpr->setAnchorPoint(ccp(0,0));
	   LeftSortSpr->setPosition(ccp(125,100));
	   ParentNode_Fight->addChild(LeftSortSpr,2);
   }*/

	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_FIGHT_SKILLS, (unsigned long)Skills, 0); //获取分页技能数据
	
	int offsetX=15,offsetY=98,i;
	int offsetX_b=207;
	int offsetY_b=98;
	CCTexture2D * bgCur = NULL;
	//int NewscrX = 0, NewscrY = 0;
	bgCur = GetiniData("\\spr\\Ui\\技能图标\\枪法.spr", 0, 0, 0, 0, &NewscrX, &NewscrY, 0, true);

	for (i = 0; i < FIGHT_SKILL_COUNT; i++)  //FIGHT_SKILL_COUNT_PER_PAGE
	{//战斗技能
		//int NewscrX =0,NewscrY =0;
		//bgCur = GetiniData("\\spr\\Ui\\技能图标\\枪法.spr",0,0,0,0,&NewscrX,&NewscrY,0,true);
        //CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
		if  (bgCur)
		{//创建25个默认的精灵
			CCSprite *nSkillSpr =CCSprite::createWithTexture(bgCur);
			nSkillSpr->setAnchorPoint(ccp(0,0));
			nSkillSpr->setPosition(ccp(offsetX,m_size.height-offsetY)); //376
			CCRect CCRectZero = CCRectMake(0,0,5,5);
			CCRectZero.size = bgCur->getContentSize();

			LabelTTF* nSkillPoint = LabelTTF::create("0000", _language_FontPath, 12);//Arial
			nSkillPoint->setPosition(ccp(offsetX+2,m_size.height-offsetY-12));
			nSkillPoint->setAnchorPoint(ccp(0,0));
			nSkillPoint->setColor(Color3B::YELLOW);
			
			if  (i>=0 && i<4)
			{
				offsetX = offsetX+CCRectZero.size.width +3;//设置下一个的偏移
			}
			else if (i==4)
			{//2行
				offsetX = 15;
				offsetY = 110+CCRectZero.size.height;
			}
			else if  (i>4 && i<9)
			{
				offsetX = offsetX+CCRectZero.size.width +3;
			}
			else if (i==9)
			{//3行
				offsetX = 15;
				offsetY = 125+CCRectZero.size.height*2;
			}
			else if  (i>9 && i<14)
			{
				offsetX = offsetX+CCRectZero.size.width +3;
			}
			else if (i==14)
			{//4行
				offsetX = 15;
				offsetY = 140+CCRectZero.size.height*3;
			}
			else if  (i>14 && i<19)
			{
				offsetX = offsetX+CCRectZero.size.width +3;
			}

			else if (i==19)
			{//5行
				offsetX = 15;
				offsetY = 157+CCRectZero.size.height*4;
			}
			else if  (i>19 &&i<24)
			{
				offsetX = offsetX+CCRectZero.size.width +3;
			}
			//第二页
			else if (i==24)
			{//1行
				offsetX =offsetX_b;
				offsetY =offsetY_b;
			}
			else if (i>24 &&i<29)
			{
				offsetX_b = offsetX_b+CCRectZero.size.width +3;//设置下一个的偏移
				offsetX =offsetX_b;
				offsetY =offsetY_b;
			}
			else if (i==29)
			{//2行
				offsetX_b = 215;
				offsetX =offsetX_b;
				offsetY_b = 110+CCRectZero.size.height;
				offsetY = offsetY_b;
			}
			else if  (i>29 && i<34)
			{
				offsetX_b = offsetX_b+CCRectZero.size.width +3;
				offsetX =offsetX_b;
			}
			else if (i==34)
			{//3行
				offsetX_b = 215;
				offsetX =offsetX_b;
				offsetY_b = 125+CCRectZero.size.height*2;
				offsetY = offsetY_b;
			}
			else if  (i>34 && i<39)
			{
				offsetX_b = offsetX_b+CCRectZero.size.width +3;
				offsetX =offsetX_b;
			}
			else if (i==39)
			{//4行
				offsetX_b = 215;
				offsetX =offsetX_b;
				offsetY_b = 140+CCRectZero.size.height*3;
				offsetY = offsetY_b;
			}
			else if  (i>39 && i<44)
			{
				offsetX_b = offsetX_b+CCRectZero.size.width +3;
				offsetX =offsetX_b;
			}
			else if (i==44)
			{//5行
				offsetX_b = 215;
				offsetX =offsetX_b;
				offsetY_b = 157+CCRectZero.size.height*5;
				offsetY = offsetY_b;
			}
			else if  (i>44)
			{
				offsetX_b = offsetX_b+CCRectZero.size.width +3;
				offsetX =offsetX_b;
			}
			
			char nKey[32];
			t_sprintf(nKey,"point_%d",i+1);
			std::string m_Key = nKey;
			nSkillPoint->setTagbyKey(m_Key);
			nSkillPoint->setVisible(false);
			ParentNode_Fight->addChild(nSkillPoint,1);

			nSkillSpr->setVisible(false);//设置隐藏
			ParentNode_Fight->addChild(nSkillSpr,1,i+1);
		}
	}

	for (i = 0; i < FIGHT_SKILL_COUNT; i++)
	{//战斗技能 
		//m_FightSkills[i].HoldObject(Skills[i].uGenre, Skills[i].uId, Skills[i].nLevel, 0);//显示鼠标进过的物品描述，设置容纳对象的类型
		ISkill *pSkill = g_SkillManager.GetSkill(Skills[i].uId,1);
		if (pSkill)
		{//绘画技能图标
			nSkillCount++;
		//开始裁剪
		    CCSprite  *nSkillSpr =(CCSprite *)ParentNode_Fight->getChildByTag(i+1);
			if (nSkillSpr) //改变纹理
			{
				char nKey[32];
				t_sprintf(nKey,"point_%d",i+1);
				std::string m_Key = nKey;
				LabelTTF  *npontLabel =(LabelTTF *)ParentNode_Fight->getChildByTagKey(m_Key);
				//nSkillPoint->setTagbyKey(m_Key);
				if (npontLabel)
				{	
					npontLabel->setVisible(true);
					char nskillinfo[32];
					ZeroMemory(nskillinfo,sizeof(nskillinfo));
					if (pSkill)
					{
						int nAddPoint=g_pCoreShell->GetGameData(GDI_PLAYER_SKILL_ADDPOINT,Skills[i].uId,0);	//额外的技能点
						t_sprintf(nskillinfo,"%d+%d",Skills[i].nLevel,abs(nAddPoint));
					}

					npontLabel->setString(nskillinfo);
				}

				nSkillSpr->setVisible(true);
				//int NewscrX = 0, NewscrY = 0;
				char nIconFile[128];
				t_sprintf(nIconFile,"%s",pSkill->getIconPath().c_str());
				//strcpy(nIconFile, pSkill->getIconPath().c_str());
				CCTexture2D * bgCur_ = GetiniData((char *)nIconFile, 0, 0, 0, 0, &NewscrX, &NewscrY, 0, true);

				if (bgCur_)
				{
					nSkillSpr->initWithTexture(bgCur_);
					nSkillSpr->setAnchorPoint(Point(0,0));
					/*CCRect CCRectZero = CCRectMake(0, 0, 5, 5);
					CCRectZero.size = bgCur->getContentSize();
					nSkillSpr->setTextureRect(CCRectZero);
					nSkillSpr->setTexture(bgCur);*/
				}
				/*else
					MessageBox(G2U(nIconFile).c_str(), "SKILL_okokok");*/
			}
		}
	}
	if  (nSkillCount<=0)
	{//还没有学会技能 就直接设置空手技能为左键
		//Player[CLIENT_PLAYER_INDEX].SetDefaultImmedSkill();
		//ccMessageBox_new("技能为空","技能为空");
		/*
		pSkillList->uGenre = CGOG_SKILL_SHORTCUT;
		pSkillList->uId = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetCurActiveWeaponSkill();//武器空手技能ID!
		pSkillList->nData = 0;
		*/
	}
	m_selMask = Sprite::create("sel_mask.png");
	m_selMask->setAnchorPoint(Vec2(0,0));
	m_selMask->setPosition(Vec2(0, 0));
	m_selMask->setContentSize(bgCur->getContentSize());
	m_selMask->setVisible(false);
	ParentNode_Fight->addChild(m_selMask,100);
}
//返回数组的上标
int Kuiskill::getfreeSkillNode(int skillidx)
{//nSkillCount已经是最大的数
	for (int i = 0; i < nSkillCount; ++i)
	{//战斗技能
		if  (Skills[i].uId>0 && Skills[i].uId==skillidx) //已经有这个技能了相同的技能
			return i;
	}
	nSkillCount++;
	return nSkillCount;
}

void Kuiskill::UpdateSkill(KUiSkillData* pSkill, int nIndex)
{
	if (pSkill)
	{
			//if (pSkill->uGenre == CGOG_SKILL_LIVE)
				//m_pSelf->m_LiveSkillPad.UpdateSkill(pSkill, nIndex);
			//else 
		if (pSkill->uGenre == CGOG_SKILL_FIGHT)
		{
			//ccMessageBox_new("技能更新","技能更新");
			/*char skillinfo[64];
			sprintf(skillinfo,"%d",nIndex);
			ccMessageBox_new(skillinfo,"技能更新");
			*/
			//int nPage = nIndex/FIGHT_SKILL_COUNT_PER_PAGE; //第几页 
			//    nIndex = nIndex%FIGHT_SKILL_COUNT_PER_PAGE;//索引

			
			if (pSkill==NULL || nIndex<0 || nIndex >=FIGHT_SKILL_COUNT)
				return;
			//ccMessageBox_new("技能更新","技能更新");
			//Skills[i].uId
			 CCSprite  *nSkillSpr =(CCSprite *)ParentNode_Fight->getChildByTag(nIndex+1);
			 if (nSkillSpr)
			 {//如果存在就增加
				 nSkillSpr->setVisible(true);
				 Skills[nIndex].uId     = pSkill->uId;
				 Skills[nIndex].nLevel  = pSkill->nLevel;
				 Skills[nIndex].uGenre  = pSkill->uGenre;

				 char nKey[32];
				 t_sprintf(nKey,"point_%d",nIndex+1);
				 std::string m_Key = nKey;
				 LabelTTF  *npontLabel =(LabelTTF *)ParentNode_Fight->getChildByTagKey(m_Key);
				 if (npontLabel)
				 {	
					 npontLabel->setVisible(true);
					 char nskillinfo[32];
					 ZeroMemory(nskillinfo,sizeof(nskillinfo));
					 if (pSkill)
					 {
						 int nAddPoint=g_pCoreShell->GetGameData(GDI_PLAYER_SKILL_ADDPOINT,Skills[nIndex].uId,0);	//额外的技能点
						 t_sprintf(nskillinfo,"%d+%d",Skills[nIndex].nLevel,abs(nAddPoint));
					 }
					 npontLabel->setString(nskillinfo);
				 }

				 int NewscrX =0,NewscrY =0;
				 char nIconFile[128];
				 ISkill *mSkill = g_SkillManager.GetSkill(Skills[nIndex].uId,1);
				 if (!mSkill)
				 {
					 return;
				 }

				 char nskillinfo[128];	//fix by tuanln tu dong update skill level khi tang skill
				 ZeroMemory(nskillinfo, sizeof(nskillinfo));
				 t_sprintf(nskillinfo, "%s (lv %d)", mSkill->GetSkillName(), pSkill->nLevel); //end add
				 pSkillInfoLabel->setString(translate(nskillinfo).c_str());
					 
				 t_sprintf(nIconFile,"%s",mSkill->getIconPath().c_str());
				 //strcpy(nIconFile, mSkill->getIconPath().c_str());
				 CCTexture2D * bgCur=GetiniData(nIconFile,0,0,0,0,&NewscrX,&NewscrY,0,true);
				 if (bgCur)
				 {
					 nSkillSpr->initWithTexture(bgCur);
					 nSkillSpr->setAnchorPoint(Point(0, 0));
					 /*CCRect CCRectZero = CCRectMake(0,0,5,5);
					 CCRectZero.size = bgCur->getContentSize();
					 nSkillSpr->setTextureRect(CCRectZero);
					 nSkillSpr->setTexture(bgCur);*/
				 }
			 }
			//Skills[nIndex].
		}
				//m_pSelf->m_FightSkillPad.UpdateSkill(pSkill, nIndex); //更新某个位置的技能
	}
}
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void Kuiskill::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	CCSprite * sprite_tips_btn_confirm_normal =  CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
	//CCSpriteFrame * f_tips_btn_confirm_select = sfCache->spriteFrameByName("btn_confirm_select.png");
	CCSprite * sprite_tips_btn_confirm_select =  CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_select);
	CCMenuItemSprite * itemConfirm = CCMenuItemSprite::create(sprite_tips_btn_confirm_normal, sprite_tips_btn_confirm_select, this, menu_selector(Kuiskill::buttonCallBackFunc));
	itemConfirm->setPosition(ccp(0,0));
	CCPoint bgSpritePoint = ParentNode_Fight->getPosition();
	CCMenu * menu = CCMenu::create(itemConfirm,NULL);
	//menu->setPosition(ccp(bgSpritePoint.x-m_size.width/2,bgSpritePoint.y-m_size.height/2));//菜单位置设置为弹出框左下
	menu->setPosition(ccp(m_size.width/2,20));//菜单位置设置为弹出框左下
	ParentNode_Fight->addChild(menu);         //加到父层里
}

//执行上层对象的回调函数，关闭弹出框
void Kuiskill::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = dynamic_cast<CCNode *>(pSender);
	
	node->setTag(3000);//设置tag，在调用层可以获取到

	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}
	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void Kuiskill::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}


////重写触摸注册函数，重新给定触摸级别
//void Kuiskill::registerWithTouchDispatcher()
//{
//	//这里的触摸优先级设置为－128，与CCMenu同级，保证了屏蔽下方的触摸
//	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,2, true);
//}

CCRect Kuiskill::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void Kuiskill::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_Fight->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Fight->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;
}

//移动中
void Kuiskill::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_Fight->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_Fight->setPosition(ccpAdd(ParentNode_Fight->getPosition(),diff));
	m_origin      = ParentNode_Fight->getPosition();
	m_lastPoint = point;
}

//触摸函数onTouchBegan，返回true
bool Kuiskill::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Fight->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width,m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCSprite * SkillNode =NULL;
	bool isThis = false;
	for (int i = 0; i < FIGHT_SKILL_COUNT; i++)
	{
		SkillNode = (CCSprite *)ParentNode_Fight->getChildByTag(i+1);
		if  (SkillNode && SkillNode->isVisible())
		{
			if (getRect(SkillNode,i+1).containsPoint(location))
			{//点中了
				//SkillNode->runAction(red);  
				//SkillNode->setColor(Color3B::RED);

				if (m_selMask)
				{
					//if (!m_selMask->isVisible())
					m_selMask->setVisible(true);
					m_selMask->setPosition(SkillNode->getPosition());
				}
				
				if  (g_GameWorld)
				{
					ISkill *pSkill = g_SkillManager.GetSkill(Skills[i].uId,1);
					char nIconName[128] ,nskillinfo[128];
					ZeroMemory(nIconName,sizeof(nIconName));
					ZeroMemory(nskillinfo,sizeof(nskillinfo));
					if (pSkill)
						t_sprintf(nskillinfo,"%s %d%s",pSkill->GetSkillName(),Skills[i].nLevel,translate(strCoreInfo["Label_Level"].c_str()).c_str());
					
					if (!pSkillInfoLabel)
					{
						pSkillInfoLabel = LabelTTF::create("", _language_FontPath, 12);//Arial
						pSkillInfoLabel->setPosition(ccp(245,43));
						pSkillInfoLabel->setAnchorPoint(ccp(0,0));
						pSkillInfoLabel->setColor(Color3B::YELLOW);
						ParentNode_Fight->addChild(pSkillInfoLabel,1);
					}
					pSkillInfoLabel->setString(translate(nskillinfo).c_str());

					//KSkill * pOrdinSkill = NULL;
					//         pOrdinSkill = (KSkill *)pSkill;
					////if (pSkill && Skills[i].nLevel>0 && Skills[i].uId !=15 && Skills[i].uId !=210 && Skills[i].uId !=40 && (pSkill->GetSkillStyle() == SKILL_SS_Missles || pSkill->GetSkillStyle() == SKILL_SS_Melee || Skills[i].uId ==53))
					//if (pSkill && pOrdinSkill && (pOrdinSkill->GetSkillLRInfo() == BothSkill || pOrdinSkill->GetSkillLRInfo() == leftOnlySkill))
					//{//攻击技能（除断魂和轻功）//Skills[i].uId
					//	t_sprintf(nIconName,"%s",pSkill->getIconPath().c_str());
					//	//strcpy(nIconName,pSkill->getIconPath().c_str());
					//	g_GameWorld->setattackSprInfo(pSkill->GetSkillId(),Skills[i].uGenre,nIconName);
					//}

					KUiItemdObject skillData;
					ZeroMemory(&skillData,sizeof(KUiItemdObject));
					skillData.nRect  = getRect(SkillNode,0);
					skillData.uId    = Skills[i].uId;
					skillData.uGenre = Skills[i].uGenre;
					skillData.nindex = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(Skills[i].uId);
					//int nList = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(Skills[i].uId);
					skillData.DataH  = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetAddPoint(skillData.nindex);
					skillData.DataW  = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetEnChance(skillData.nindex);

					CCLayer * sDescLayer = KuiSkilldesc::create(Skills[i].uId,Skills[i].nLevel,skillData,this,callfuncN_selector(Kuiskill::closeSkilldescPadCallback));
					this->addChild(sDescLayer,2);
					nCurSelindex = Skills[i].uId;
					isThis = true;
				}
				//colorLayer->setContentSize(SkillNode->getContentSize());
				//colorLayer->setPosition(SkillNode->getPosition());
			}
			else
			{
				if (!isThis)
					nCurSelindex = 0;
				SkillNode->setColor(Color3B::WHITE);           //默认颜色

				//if (m_selMask->isVisible())
				//	m_selMask->setVisible(false);
			}
		}
	}

	if (m_bScrolling)
		return true;
	else
		return false;
}

void Kuiskill::closeSkilldescPadCallback(CCNode *pNode)
{

}

void Kuiskill::closeDescCallback(CCNode *pNode)
{
	//ccMessageBox_new("成功","成功");
}

void Kuiskill::addskillpoint(CCObject* pSender)
{//增加技能
	if (nCurSelindex<=0 || nCurSelindex>=MAX_SKILL)
	{
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Skill_Miss_Upgrade_Error"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	   nRemainSkillPoint--;	 //使用技能点数
	if (pSkillPointLabel)
	{
		char nPointCount[32];
		t_sprintf(nPointCount,"%d",nRemainSkillPoint);
		pSkillPointLabel->setString(nPointCount);
	}
	if (g_pCoreShell)
	  g_pCoreShell->OperationRequest(GOI_TONE_UP_SKILL,CGOG_SKILL_FIGHT,nCurSelindex);
	//CCLayer * sItemsLayer = KuiItem::create("",this,callfuncN_selector(Kuiskill::closeDescCallback));
	//ParentNode_Fight->addChild(sItemsLayer,2,OBJ_NODE_ITEM);
	//ccMessageBox_new("成功","成功");
}

void Kuiskill::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
	   nRemainSkillPoint = g_pCoreShell->GetGameData(GDI_FIGHT_SKILL_POINT, 0, 0);
	   if (pSkillPointLabel)
	   {
		   char nPointCount[32];
		   t_sprintf(nPointCount,"%d",nRemainSkillPoint);
		  // pSkillPointLabel->setColor(ccWit)
		   pSkillPointLabel->setString(nPointCount);
	   }
	}
}

void Kuiskill::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}

CCTexture2D * Kuiskill::GetiniData(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord, int m_converType)
{
	    if  (sprPath==NULL)
			return NULL;

	    char nSprName[128]={0};
		ZeroMemory(nSprName,sizeof(nSprName));
		t_sprintf(nSprName,"%s",sprPath);
		//strcpy(nSprName,sprPath);
		g_StrLower(nSprName);
		int m_nWidth,m_nHeight,nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo,sizeof(nSprInfo));
		//if ((bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))==NULL)
		bgCur = _getinidata.findinidata_one(nSprName,nFramIndex,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
		
		if (bgCur==NULL)
			return NULL;

#define CENTERX		160
#define	CENTERY		192

		int nX = nMpsX;  //位置
		int nY = nMpsY;  //位置

		if (bSinglePlaneCoord == false)//转换成屏幕坐标 
			SubWorld[0].GetLocalPositionByMps(nX,nY,nMpsZ);

		if (bRenderFlag & RUIMAGE_RENDER_FLAG_REF_SPOT)
		{//渲染模式
		//****to be modify****
		  int nCenterX = nSprInfo.pHCenterX; //重心的水平位移
		  int nCenterY = nSprInfo.pHCenterY; //重心的垂直位移

		   if (nCenterX || nCenterY)
		   {
			 nX -= nCenterX;
			 nY -= nCenterY;
		   }
		   else if (nSprInfo.pHwidth > CENTERX)
		   {
			  nX -= CENTERX;
			  nY -= CENTERY;
		   }
		}

		if ((bRenderFlag & RUIMAGE_RENDER_FLAG_FRAME_DRAW) == 0)
		{//帧内有偏移的
			nX += nSprInfo.pFoffsetX;
			nY += nSprInfo.pFoffsetY;
		}
		//开始裁剪
		
		*mScreeX = nX;
		*mScreeY = nY;
	return bgCur;
}
