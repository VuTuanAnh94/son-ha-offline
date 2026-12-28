
#ifndef __KuiTeamInfo__
#define __KuiTeamInfo__
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gamecore/KNpcSet.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

#define MAX_COUNT_MEMBER	8

class KuiTeamInfo:public CCLayer{
public: 

	struct memberListData
	{
		CCSprite* m_background; //背景
		CCSprite* m_HeadPic;      //头像 
		CCSprite* m_blood;           //血量
		CCSprite* m_mana;          //蓝 
		LabelTTF * m_Name;       //名字
		unsigned int nNpcIndex;
		memberListData() {Release();};
		void	Release() {	nNpcIndex = 0; m_background = NULL; m_blood = NULL; m_mana = NULL; m_Name = NULL;m_HeadPic=NULL;};
		
		void    setPicPersent()
		{
			 if  (m_background)
			 {
				 if (!m_background->isVisible())
				    return;
			 }
			 else
				 return;

			// ccMessageBox_new("test002","test",true);

			 if  (nNpcIndex)
			 {
				// ccMessageBox_new("test","test",true);

				 int nIndex = NpcSet.SearchID(nNpcIndex);
				 if  (nIndex>0 && nIndex<MAX_NPC)
				 {
					 float nCurLife    = Npc[nIndex].m_CurrentLife;
					 float nCurMaxLife = Npc[nIndex].m_CurrentLifeMax; 
					 float nCurmana     = Npc[nIndex].m_CurrentMana;
					 float nCurMaxmana = Npc[nIndex].m_CurrentManaMax;
					 float nTempScalX=0;
					 if  (m_blood)
					 {
						 nTempScalX =nCurLife/nCurMaxLife;
						 if  (nTempScalX>1)
							 nTempScalX=1;
						 if  (nTempScalX<0)
							 nTempScalX=0;
						 m_blood->setScaleX(nTempScalX);
					 }

					 if  (m_mana)
					 {
						 nTempScalX =nCurmana/nCurMaxmana;
						 if  (nTempScalX>1)
							 nTempScalX=1;
						 if  (nTempScalX<0)
							 nTempScalX=0;
						 m_mana->setScaleX(nTempScalX);
					 }
				 } 
			 }
		};
		void	setHideOrShow(bool isShow)
		{	
			if  (!isShow)
			    nNpcIndex = 0; 

			if  (m_background)
				m_background->setVisible(isShow);

			if  (m_blood)
				m_blood->setVisible(isShow);
			if  (m_mana)
				m_mana->setVisible(isShow);
			if  (m_Name)
				m_Name->setVisible(isShow);
			if  (m_HeadPic)
				m_HeadPic->setVisible(isShow);
		};

		void	Remove(CCLayerColor *nTemp)
		{	
			if  (!nTemp) return;

			 nNpcIndex = 0; 

			if (m_background) 
			{ 	
				m_background->removeAllChildrenWithCleanup(true);
			    nTemp->removeChild(m_background,true);
				//m_background = NULL;
				Release();
			} 
		            
			/*if (m_blood) 
			{ 	
			nTemp->removeChild(m_blood,true);
			m_blood = NULL;
			} 
			if (m_mana) 
			{ 	
			nTemp->removeChild(m_mana,true);
			m_mana = NULL;
			} 
			if (m_Name) 
			{ 	
			nTemp->removeChild(m_Name,true);
			m_Name = NULL;
			} */
		};
	};

	KuiTeamInfo();
	~KuiTeamInfo();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTeamInfo);
	static KuiTeamInfo * create_();
	virtual void update(float delta); 
	bool    isOpen;
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	void UpdateData(KUiPlayerTeam* pInfo=NULL);

	void setTouchBool(bool ver){nTouchBool=ver;};
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数ccTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;

	void Clear();
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	CCSize  bgSize;

	CCLayerColor *ParentNode_Team;
	CCRect getRect(CCNode* pNode,int i);
	//UILayer *m_pUiLayer;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	memberListData m_memberList[MAX_COUNT_MEMBER];

	KUiPlayerTeam	m_UInfo;
	KUiPlayerItem*	m_pPlayersList;

	bool nTouchBool;
};

#endif /* defined(__MyGame__PopLayer__) */