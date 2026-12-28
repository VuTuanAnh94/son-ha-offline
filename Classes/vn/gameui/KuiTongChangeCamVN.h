//
//  KuiTongChangeCam.h
//  KuiTongChangeCam
//
//  Created by FongKieu
//
//
#ifndef __KuiTongChangeCamVN__
#define __KuiTongChangeCamVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiTongChangeCamVN : public CCLayer {
public:
	KuiTongChangeCamVN();
	~KuiTongChangeCamVN();

	virtual bool init();

	CREATE_FUNC(KuiTongChangeCamVN);


	static KuiTongChangeCamVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;

private:
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);

	void closePopLayer(CCObject* pSender);
	void btnCallBackFunc(CCObject* pSender);
	void btnConfirmCallBackFunc(CCObject* pSender);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);
	void buttonCallBackFunc(CCObject* pSender);

	CCMenuItemSprite* itemChinhPhai;
	CCMenuItemSprite* itemTaPhai;
	CCMenuItemSprite* itemTrungLap;

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	CCSprite* ParentNode_Task;

	int __nSelCamp;
};

#endif /* defined(__KuiTongChangeCamVN__) */
