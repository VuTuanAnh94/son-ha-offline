#ifndef __KuiTongInfoVN__
#define __KuiTongInfoVN__

#include <iostream>
#include <cocos2d.h>
#include <cocos-ext.h>
#include "Engine/LinkStruct.h"
#include "gamecore/KCore.h"



using namespace cocos2d;
using namespace ui;

USING_NS_CC;
USING_NS_CC_EXT;

#define MAX_NAME_MESSAGE_LENGTH 128

struct KMemberIndexNode// : public KListIndex
{
	char name[MAX_NAME_MESSAGE_LENGTH];
	int  nFigure;
	int  nIndex;
	int  nPos;
	KMemberIndexNode* next;
	KMemberIndexNode* previous;
};

class KuiTongInfoVN : public CCLayer
{
public:
	KuiTongInfoVN();
	~KuiTongInfoVN();

	CREATE_FUNC(KuiTongInfoVN);

	bool    isOpen;

	virtual bool init();

	static KuiTongInfoVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);
	void UpdateMemberList(BYTE startNo, BYTE curNum, KTongMemberItem* sItem, BYTE idx, int type = -1);
	void UpdateInfo(KClientTongInfo* sInfo);
	void UpdateTongAnnounce(string annouce);
	void UpdateMemberPower(bool m_btPower[defTONG_MAX_POWER]);
	void UpdatePlayerPower(bool m_btPower[defTONG_MAX_POWER]);
	void RefeshTongInfo();

private:

	bool m_popupPadIsOpen;
	char curName[NAME_LENGHT];
	int curFigure;
	int curPos;
	int __nSelIndex;

	int m_nCurMemberPage;
	int m_nCurMemberNum;
	int m_nCurSearchType;

	bool m_nIsMyTong;

	bool m_btPlayerPower[defTONG_MAX_POWER];

	KClientTongInfo curTongInfo;

	KLinkStruct<KMemberIndexNode> m_IndexData;

	CCSize  winSize;
	CCPoint m_origin;
	CCSize  m_size;
	ccColor3B textColor;

	CCObject* m_callbackListener;
	SEL_CallFuncN m_callfun;

	RichText* m_announceLB;

	LabelTTF* searchTypeLB;

	LabelTTF* guildNew;
	LabelTTF* masterNew;
	LabelTTF* factionNew;
	LabelTTF* levelNew;
	LabelTTF* peopleNew;

	LabelTTF* moneyCreditNew;
	LabelTTF* moneyReserveNew;

	LabelTTF* myMoneyReserveNew;
	LabelTTF* myMoneyReserveWeekNew;

	ListView* pmainListView;
	CCSprite* ParentNode_Task;
	Layer* m_pMainUiLayer;

	CCMenuItemImage* m_btnMaster;
	CCMenuItemImage* m_btnKick;
	CCMenuItemImage* m_btnChange;
	CCMenuItemImage* m_btnRenBoy;
	CCMenuItemImage* m_btnRenGirl;
	CCMenuItemImage* m_btnRenMy;
	CCMenuItemImage* m_btnSwitchSide;
	CCMenuItemImage* m_btnCreateMap;
	CCMenuItemImage* m_btnDeclareWar;
	CCMenuItemImage* m_btnDelegate;
	CCMenuItemImage* m_btnDisMiss;
	CCMenuItemImage* m_btnBetray;
	CCMenuItemImage* m_btnGiveRole;
	CCMenuItemImage* m_btnDiary;
	CCMenuItemImage* m_btnSearch;
	CCMenuItemImage* m_btnOnOff;
	CCMenuItemImage* m_btnMoneyCredit_Save;
	CCMenuItemImage* m_btnMoneyCredit_TakeOut;

	void addDialogData();
	void HideShowFunc(bool flag);
	void CheckRoleCanDo(int type, int figure, bool isHave);
	void LoadTongFunc();
	void ClearInfo();

	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);
	void onTouchMoved(CCTouch* pTouch, CCEvent* pEvent);
	void onTouchEnded(CCTouch* pTouch, CCEvent* pEvent);

	void selectedMainListItemEvent(CCObject* pSender, ListViewEventType type, Touch* pTouch);
	void selectedMainScrollEvent(CCObject* pSender, ScrollviewEventType type);

	void UseMasterCallback(CCObject* pSender);
	void UseKickCallback(CCObject* pSender);
	void UseChangeCallback(CCObject* pSender);
	void UseRenBoyCallback(CCObject* pSender);
	void UseRenGirlCallback(CCObject* pSender);
	void UseRenMyCallback(CCObject* pSender);
	void UseChangeCamCallback(CCObject* pSender);
	void UseCreateMapCallback(CCObject* pSender);
	void UseDecWarCallback(CCObject* pSender);
	void TongDelegateCallBack(CCObject* pSender);
	void SaveMoneyCallback(CCObject* pSender);
	void TongBetrayCallback(CCObject* pSender);
	void DecentralizeCallback(CCObject* pSender);
	void TongDiaryCallback(CCObject* pSender);
	void TongSearchCallback(CCObject* pSender);
	void DisMissCallback(CCObject* pSender);
	void OnOffCallback(CCObject* pSender);

	void EnterMapCallback(CCObject* pSender);
	void RefeshListCallback(CCObject* pSender);
	void OpenListCallBackFunc(CCObject* pSender);
	void buttonCallBackFunc(CCObject* pSender);

	void CloseListCallBackFunc(CCNode* pNode);
	void closeChangeCallback(CCNode* pNode);

	void oktouchEvent(CCObject* pSender, TouchEventType type);
	void DoSaveMoneyCallback(CCNode* pNode);
	void DoGetMoneyCallback(CCNode* pNode);
};

#endif