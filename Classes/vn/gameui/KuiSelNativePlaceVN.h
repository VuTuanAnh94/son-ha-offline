//---------------------------------------------------------------------------
// File:	ClassKuiSelNativePlace_MrTuan.h
// Date:	2021.09.18
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------
#ifndef __KuiSelNativePlaceVN__
#define __KuiSelNativePlaceVN__
//----------------------------
#pragma once


#include "gameui/KuiSelNativePlace.h"
class KuiSelNativePlaceVN : public KuiSelNativePlace
{
public:
	virtual bool init();
	static cocos2d::CCScene* scene();
	CREATE_FUNC(KuiSelNativePlaceVN);


private:
	void mExit(CCObject* pSender) override;
	void mainEnterCallback(CCObject* pSender) override;
};

#endif