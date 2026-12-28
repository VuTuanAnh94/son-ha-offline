#ifndef __KuiTongListVN__
#define __KuiTongListVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "gamecore/KCore.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

#define defTONG_ONE_PAGE_TONG_NAME_MAX_NUM 10

class KuiTongListVN : public CCLayer {
public:
	KuiTongListVN();
	~KuiTongListVN();
	virtual bool init();
	CREATE_FUNC(KuiTongListVN);

	static KuiTongListVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool    isOpen;
	void UpdateMemberList(int startNo, int curNum, KTongMemberItem* sInfo);

	void buttonCallBackFunc(CCObject* pSender);
private:
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void btnCallBackFunc(CCObject* pSender);
	bool onTouchBegan(CCTouch* touch, CCEvent* pevent);

	CCObject* m_callbackListener;

	SEL_CallFuncN m_callfun;

	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	CCMenu* pMainMenu;
	CCSprite* ParentNode_Task;

	CCSize btnSize;

	int curPage;
	int curTongNum;
};

#endif /* defined(__KuiTongListVN__) */