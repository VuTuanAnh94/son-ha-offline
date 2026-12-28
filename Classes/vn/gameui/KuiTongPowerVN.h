//
//  KuiTongInfo.h
//  KuiTongInfo
//
//  Created by FongKieu
//
//
#ifndef __KuiTongPowerVN__
#define __KuiTongPowerVN__


#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "engine/KbugInfo.h"
#include "gamecore/GameDataDef.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiTongPowerVN : public CCLayer
{
public:
	KuiTongPowerVN();
	~KuiTongPowerVN();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTongPowerVN);

	static KuiTongPowerVN* create(char* memberName, int pos, CCObject* callbackListener, SEL_CallFuncN callfun);


	void UpdateMemberPower(bool power[defTONG_MAX_POWER]);
	bool    isOpen;
private:

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	CCSprite* ParentNode_Power;

	int curPos;
	char curName[NAME_LENGHT];
	bool m_memberPower[defTONG_MAX_POWER];
	bool m_isCanSendRequest;
	void addDialogData();

	ControlSwitch* switchControl_Diary;
	ControlSwitch* switchControl_Kick;
	ControlSwitch* switchControl_SwitchSide;
	ControlSwitch* switchControl_GetMoney;
	ControlSwitch* switchControl_ChangeName;
	ControlSwitch* switchControl_ChangePos;

	void valueChanged(CCObject* sender, Control::EventType controlEvent);
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void buttonCallBackFunc(CCObject* pSender);
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);
};

#endif /* defined(__KuiTongPowerVN__) */