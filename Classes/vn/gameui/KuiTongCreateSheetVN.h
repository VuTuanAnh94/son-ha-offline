#pragma once
#ifndef __KuiTongCreateSheetVN__
#define _KuiTongCreateSheetVN__

#include <gameui/KuiTongCreateSheet.h>

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiTongCreateSheetVN : public KuiTongCreateSheet
{
public:
	CREATE_FUNC(KuiTongCreateSheetVN);

	static KuiTongCreateSheetVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);

	bool init();
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
private:
	virtual void btnCallBackFunc(CCObject* pSender) override;
};

#endif