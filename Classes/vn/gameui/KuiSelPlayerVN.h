#ifndef __KuiSelPlayerVN__
#define __KuiSelPlayerVN__
//---------------------------------------------------------------------------
// File:	KuiSelPlayer_MrTuan.h
// Date:	2021.09.18
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------
#pragma once


#include <gameui/KuiSelPlayer_new.h>

using namespace cocos2d;
using namespace std;

class KuiSelPlayerVN : public KuiSelPlayer_new
{
public:
	virtual bool init();
	static cocos2d::Scene* scene();
	CREATE_FUNC(KuiSelPlayerVN);
	void onBack() override;
	void onSuccess() override;
	void mainNewCallback(CCObject* pSender) override;
	void mExit(CCObject* pSender) override;
};
#endif
