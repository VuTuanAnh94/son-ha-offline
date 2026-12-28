#ifndef __KuiTalkDialog1VN_H__
#define __KuiTalkDialog1VN_H__

#include <gameui/KuiTalkDialog1.h>

using namespace cocos2d;
using namespace std;

#pragma once

class KuiTalkDialog1VN : public KuiTalkDialog1
{
public:
	static KuiTalkDialog1VN* createVN(char* pContent, char* OkbtnStr, char* NobtnStr, int nKind, CCObject* callbackListener, SEL_CallFuncN callfun, unsigned int nParam = 0, char* strParam = NULL);
	CREATE_FUNC(KuiTalkDialog1VN);
	int getParam() { return __nParam; };
private:
	void addDialogData(char* pContent, int nKind) override;
	void setcoloseButton(char* OkbtnStr, char* NobtnStr, CCObject* callbackListener, SEL_CallFuncN callfun) override;
	void touchEvent(CCObject* pSender, TouchEventType type) override;
};

#endif