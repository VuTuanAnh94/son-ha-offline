//
//  KuiTongDiaryVN.h
//  KuiTongDiaryVN
//
//  Created by FongKieu
//
//
#ifndef __KuiTongDiaryVN__
#define __KuiTongDiaryVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiTongDiaryVN :public CCLayer {
public:
	KuiTongDiaryVN();
	~KuiTongDiaryVN();

	virtual bool init();

	CREATE_FUNC(KuiTongDiaryVN);

	static KuiTongDiaryVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	EditBox* pDiaryEditBox;

	bool    isOpen;

	void buttonCallBackFunc(CCObject* pSender);
	void confirmCallBackFunc(CCObject* pSender);
private:
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	void closePopLayer(CCObject* pSender);

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	CCSprite* ParentNode_Diary;
};

#endif /* defined(__KuiTongDiaryVN__) */
