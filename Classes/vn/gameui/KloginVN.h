#ifndef __GAME_KLOGINVN_H__
#define __GAME_KLOGINVN_H__
//---------------------------------------------------------------------------
// File:	Klogin_f_MrTuan.h
// Date:	2021.09.18
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------
#pragma once

#include "cocos2d.h"
#include "cocos-ext.h"
#include <gameui/Klogin.h>

using namespace cocos2d;
using namespace std;

class KloginVN : public Klogin
{

public:
	static Scene* scene();
	CREATE_FUNC(KloginVN);
	bool init() override;
	void mianCancelCallback(CCObject* pSender);
	void mianLoginCallback(CCObject* pSender);
	void exportSaveCallback(CCObject* pSender);
	void importSaveCallback(CCObject* pSender);
	void loadSuccess() override;
};

#endif