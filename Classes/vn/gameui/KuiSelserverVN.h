#ifndef __GAME_KuiSelserverVN_H__
#define __GAME_KuiSelserverVN_H__
//---------------------------------------------------------------------------
// File:	KuiSelserver_MrTuan.h
// Date:	2021.09.18
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------
#pragma once

#include "../../gameui/KuiSelserver.h"

using namespace cocos2d;
using namespace ui;

class KuiSelserverVN : public KuiSelserver
{
public:
	static Scene* scene();
	CREATE_FUNC(KuiSelserverVN);
	bool init() override;
protected:
	void selServerCallBack(int _nRegNoIndex, int _nSerNoIndex, int _nMapidx) override;
	void mianCancelCallback(CCObject* pSender);
	void onServerButtonClicked(Ref* sender);
	CCSprite *selserverbox;	
};

#endif