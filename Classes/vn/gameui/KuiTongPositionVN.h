//
//  KuiTongCreate.h
//  KuiTongCreate
//
//  Created by FongKieu
//
//
#ifndef __KuiTongPositionVN__
#define __KuiTongPositionVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiTongPositionVN :public CCLayer {
public:
	KuiTongPositionVN();
	~KuiTongPositionVN();

	virtual bool init();

	CREATE_FUNC(KuiTongPositionVN);

	static KuiTongPositionVN* create(char* memName, int figure, int pos, KClientTongInfo tonginfo, CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;

	void buttonCallBackFunc(CCObject* pSender);
	void confirmCallBackFunc(CCObject* pSender);
private:
	void addDialogData(char* memName, int figure, int pos, KClientTongInfo tonginfo);
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void closePopLayer(CCObject* pSender);
	void btnCallBackFunc(CCObject* pSender);
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	char curName[NAME_LENGHT];
	unsigned char title;
	int m_nCurFigure;
	int m_nCurPos;

	int m_nCurDirectorNum;
	int m_nCurManagerNum;
	int m_nCurMemberNum;

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	
	CCSprite* ParentNode_Positon;

	CCMenuItemImage* m_btnStudent;
	CCMenuItemImage* m_btnCatain;
	CCMenuItemImage* m_btnElder;

};

#endif /* defined(__KuiTongCreate__) */