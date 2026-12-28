#ifndef __GAME_KLOGIN_F_VN_H__
#define __GAME_KLOGIN_F_VN_H__

//---------------------------------------------------------------------------
// File:	Klogin_f_MrTuan.h
// Date:	2021.09.18
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------
#pragma once
#include <gameui/Klogin_f.h>
#include <vn/extensions/2d/CCMenu.h>

using namespace cocos2d;
using namespace std;

class Klogin_f_VN : public Klogin_f
{
public:
	MenuVN* pMenu;

	static Scene* scene();
	CREATE_FUNC(Klogin_f_VN);
	bool init() override;
protected:
	void mianLoginCallback(CCObject* pSender) override;
	void mianCancelCallback(CCObject* pSender) override;
};

#endif