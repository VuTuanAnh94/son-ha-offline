#include <engine/KbugInfo.h>
#include <gamecore/KCore.h>
#include <engine/CXmlStream.h>
#include "KuiSkillVN.h"
#include <gameui/KuiItem.h>
#include <engine/KIniFile.h>
#include <gamecore/CoreShell.h>
#include <gamecore/KPlayer.h>
#include <engine/KCodec.h>
#include <engine/KCodecLzo.h>
#include <engine/KFile.h>
#include <engine/KFilePath.h>
#include <engine/KList.h>
#include <engine/KMemBase.h>
#include <engine/KMemClass.h>
#include <engine/KMemStack.h>
#include <engine/KNode.h>
#include <engine/KPakFile.h>
#include <engine/KStrBase.h>
#include <engine/KPakList.h>
#include <engine/XPackFile.h>
#include <gamecore/KSkillManager.h>
#include <vn/gameui/KuiSkilldescVN.h>
#include <gameui/KCheckbox.h>
#include "engine/Text.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

/*
 Mod by tuanln
 Bang UI SKill F5
 Date: 18/01/2021
 */

KuiskillVN* KuiskillVN::create(int m_Kind, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiskillVN* popLayer = KuiskillVN::create();
	//popLayer->setTitle(title);
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiskillVN::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	//设置这个层的背景图片，并且设置其位置为屏幕中点
	//CCSpriteFrame * f_tips_box = sfCache->spriteFrameByName("ui/state/skill.png");
	CCSprite* spriteBox = NULL;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));

	t_sprintf(nSprName, "%s", "\\ui\\skill\\skillbox.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return false;
	spriteBox = CCSprite::createWithTexture(bgCur);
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

void KuiskillVN::addDialogData()
{
    pSkillPointLabel = LabelTTF::create("", _language_FontPath, 12);//Arial
	pSkillPointLabel->setPosition(ccp(180,50));
	ParentNode_Fight->addChild(pSkillPointLabel,1);

	int NewscrX =0,NewscrY =0;
	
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
	
	int i;
	CCTexture2D* bgCur = NULL;

	int offsetX = 9, offsetY = 75;
	int offsetX_b = 207;
	int offsetY_b = 98;
	//int NewscrX = 0, NewscrY = 0;
	bgCur = GetiniData("\\spr\\Ui\\技能图标\\枪法.spr", 0, 0, 0, 0, &NewscrX, &NewscrY, 0, true);

	pSkillPointLabel->setPosition(ccp(99, 47));	//fix by tuanln label skill ben trai khung F5

	for (i = 0; i < FIGHT_SKILL_COUNT; i++)  //FIGHT_SKILL_COUNT_PER_PAGE
	{//战斗技能
		//int NewscrX =0,NewscrY =0;
		//bgCur = GetiniData("\\spr\\Ui\\技能图标\\枪法.spr",0,0,0,0,&NewscrX,&NewscrY,0,true);
		//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
		if (bgCur)
		{//创建25个默认的精灵
			CCSprite* nSkillSpr = CCSprite::createWithTexture(bgCur);
			nSkillSpr->setAnchorPoint(ccp(0, 0));
			nSkillSpr->setPosition(ccp(offsetX, m_size.height - offsetY)); //376
			CCRect CCRectZero = CCRectMake(0, 0, 5, 5);
			float scale = 33 / nSkillSpr->getContentSize().width;
			nSkillSpr->setScale(scale);
			CCRectZero.size = CCSize(37, 48);

			LabelTTF* nSkillPoint = LabelTTF::create("0000", _language_FontPath, 12, CCSize(37, 16), kCCTextAlignmentCenter);//Arial
			nSkillPoint->setAnchorPoint(ccp(0, 0));
			nSkillPoint->setPosition(ccp(offsetX - 1, m_size.height - offsetY - 16));
			nSkillPoint->setColor(Color3B::YELLOW);

			if (i >= 0 && i < 9)
			{
				offsetX = offsetX + CCRectZero.size.width;//设置下一个的偏移
			}
			else if (i == 9)
			{//2行
				offsetX = 9;
				offsetY = 75 + CCRectZero.size.height;
			}
			else if (i > 9 && i < 19)
			{
				offsetX = offsetX + CCRectZero.size.width;
			}
			else if (i == 19)
			{//3行
				offsetX = 9;
				offsetY = 75 + CCRectZero.size.height * 2;
			}
			else if (i > 19 && i < 29)
			{
				offsetX = offsetX + CCRectZero.size.width;
			}
			else if (i == 29)
			{//4行
				offsetX = 9;
				offsetY = 75 + CCRectZero.size.height * 3;
			}
			else if (i > 29 && i < 39)
			{
				offsetX = offsetX + CCRectZero.size.width;
			}

			else if (i == 39)
			{//5行
				offsetX = 9;
				offsetY = 75 + CCRectZero.size.height * 4;
			}
			else if (i > 39 && i < 49)
			{
				offsetX = offsetX + CCRectZero.size.width;
			}
			//第二页
			else if (i == 49)
			{//1行
				offsetX = 9;
				offsetY = 75 + CCRectZero.size.height * 5;
			}
			else if (i > 49)
			{
				offsetX = offsetX + CCRectZero.size.width;
			}


			char nKey[32];
			t_sprintf(nKey, "point_%d", i + 1);
			std::string m_Key = nKey;
			nSkillPoint->setTagbyKey(m_Key);
			nSkillPoint->setVisible(false);
			ParentNode_Fight->addChild(nSkillPoint, 1);

			nSkillSpr->setVisible(false);//设置隐藏
			ParentNode_Fight->addChild(nSkillSpr, 1, i + 1);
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
						int level = Skills[i].nLevel;// - nAddPoint
						t_sprintf(nskillinfo,"%d", level);//+%d, abs(nAddPoint)

						int colorIndex = getColorIndex("water");
						if (nAddPoint > 0)
							npontLabel->setColor(ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue));
						else
							npontLabel->setColor(Color3B::WHITE);
					}

					npontLabel->setString(translate(nskillinfo).c_str());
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
bool KuiskillVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
    CCLOG("KuiskillVN 279");
	CCPoint point = ParentNode_Fight->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCSprite* SkillNode = NULL;
	bool isThis = false;
	for (int i = 0; i < FIGHT_SKILL_COUNT; i++)
	{
		SkillNode = (CCSprite*)ParentNode_Fight->getChildByTag(i + 1);
		if (SkillNode && SkillNode->isVisible())
		{
			if (getRect(SkillNode, i + 1).containsPoint(location))
			{//点中了
				//SkillNode->runAction(red);  
				//SkillNode->setColor(Color3B::RED);

				if (m_selMask)
				{
					//if (!m_selMask->isVisible())
					m_selMask->setVisible(true);
					m_selMask->setPosition(SkillNode->getPosition());
				}

				if (g_GameWorld)
				{
					ISkill* pSkill = g_SkillManager.GetSkill(Skills[i].uId, 1);
					char nIconName[128], nskillinfo[128];
					ZeroMemory(nIconName, sizeof(nIconName));
					ZeroMemory(nskillinfo, sizeof(nskillinfo));
					if (pSkill)
						t_sprintf(nskillinfo, "%s (lv %d)", pSkill->GetSkillName(), Skills[i].nLevel);

					if (!pSkillInfoLabel)
					{
						pSkillInfoLabel = LabelTTF::create("", _language_FontPath, 12);//Arial
						pSkillInfoLabel->setPosition(ccp(210, 40)); //fix by tuanln lable skill F5 ben phai
						pSkillInfoLabel->setAnchorPoint(ccp(0, 0));
						pSkillInfoLabel->setColor(Color3B::YELLOW);
						ParentNode_Fight->addChild(pSkillInfoLabel, 1);
					}
					pSkillInfoLabel->setString(translate(nskillinfo).c_str());

					KUiItemdObject skillData;
					ZeroMemory(&skillData, sizeof(KUiItemdObject));
					skillData.nRect = getRect(SkillNode, 0);
					skillData.uId = Skills[i].uId;
					skillData.uGenre = Skills[i].uGenre;
					skillData.nindex = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(Skills[i].uId);
					//int nList = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.FindSame(Skills[i].uId);
					skillData.DataH = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetAddPoint(skillData.nindex);
					skillData.DataW = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SkillList.GetEnChance(skillData.nindex);

					CCLayer* sDescLayer = KuiSkilldescVN::create(Skills[i].uId, Skills[i].nLevel, skillData, this, callfuncN_selector(KuiskillVN::closeSkilldescPadCallback));
					this->addChild(sDescLayer, 2);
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

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiskillVN::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	CCSprite* sprite_tips_btn_confirm_normal = NULL;
	CCSprite* sprite_tips_btn_confirm_select = NULL;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));

	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	t_sprintf(nSprName, "%s", "\\ui\\item\\btn_close_big.spr");
	g_StrLower(nSprName);
	CCTexture2D* pItems = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pItems)
	{
		char nSprFilePath[64] = { 0 };

		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		if (bgCur)
			sprite_tips_btn_confirm_normal = CCSprite::createWithTexture(bgCur);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		bgCur = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		if (bgCur)
			sprite_tips_btn_confirm_select = CCSprite::createWithTexture(bgCur);
	}
	CCMenuItemSprite* itemConfirm = CCMenuItemSprite::create(sprite_tips_btn_confirm_normal, sprite_tips_btn_confirm_select, this, menu_selector(KuiskillVN::buttonCallBackFunc));
	itemConfirm->setPosition(ccp(0, 0));
	CCPoint bgSpritePoint = ParentNode_Fight->getPosition();
	CCMenu* menu = CCMenu::create(itemConfirm, NULL);
	//menu->setPosition(ccp(bgSpritePoint.x-m_size.width/2,bgSpritePoint.y-m_size.height/2));//菜单位置设置为弹出框左下
	menu->setPosition(ccp(m_size.width / 2, 17));//菜单位置设置为弹出框左下
	ParentNode_Fight->addChild(menu);         //加到父层里
	
	
}

void KuiskillVN::UpdateSkill(KUiSkillData* pSkill, int nIndex)
{
	if (pSkill == NULL || nIndex < 0 || nIndex >= FIGHT_SKILL_COUNT)
		return;
	
	if (pSkillInfoLabel == NULL)
		return;
		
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


			if (pSkill == NULL || nIndex < 0 || nIndex >= FIGHT_SKILL_COUNT)
				return;
			//ccMessageBox_new("技能更新","技能更新");
			//Skills[i].uId
			CCSprite* nSkillSpr = (CCSprite*)ParentNode_Fight->getChildByTag(nIndex + 1);
			if (nSkillSpr)
			{//如果存在就增加
				nSkillSpr->setVisible(true);
				Skills[nIndex].uId = pSkill->uId;
				Skills[nIndex].nLevel = pSkill->nLevel;
				Skills[nIndex].uGenre = pSkill->uGenre;

				char nKey[32];
				t_sprintf(nKey, "point_%d", nIndex + 1);
				std::string m_Key = nKey;
				LabelTTF* npontLabel = (LabelTTF*)ParentNode_Fight->getChildByTagKey(m_Key);
				if (npontLabel)
				{
					npontLabel->setVisible(true);
					char nskillinfo[32];
					ZeroMemory(nskillinfo, sizeof(nskillinfo));
					if (pSkill)
					{
						int nAddPoint = g_pCoreShell->GetGameData(GDI_PLAYER_SKILL_ADDPOINT, Skills[nIndex].uId, 0);	//额外的技能点
						int level = Skills[nIndex].nLevel - abs(nAddPoint);
						t_sprintf(nskillinfo, "%d+%d", level, abs(nAddPoint));
					}
					npontLabel->setString(nskillinfo);
				}

				int NewscrX = 0, NewscrY = 0;
				char nIconFile[128];
				ISkill* mSkill = g_SkillManager.GetSkill(Skills[nIndex].uId, 1);
				if (!mSkill)
				{
					return;
				}

				char nskillinfo[128];	//fix by tuanln tu dong update skill level khi tang skill
				ZeroMemory(nskillinfo, sizeof(nskillinfo));
				t_sprintf(nskillinfo, "%s (lv %d)", mSkill->GetSkillName(), pSkill->nLevel); //end add
				pSkillInfoLabel->setString(translate(nskillinfo).c_str());

				t_sprintf(nIconFile, "%s", mSkill->getIconPath().c_str());
				//strcpy(nIconFile, mSkill->getIconPath().c_str());
				CCTexture2D* bgCur = GetiniData(nIconFile, 0, 0, 0, 0, &NewscrX, &NewscrY, 0, true);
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
