//---------------------------------------------------------------------------
// File:	ClassKuiSelNativePlace_MrTuan.h
// Date:	2021.09.18
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------
#pragma once

#include "gameui/KuiNewPlayer.h"

class KuiNewPlayerVN : public KuiNewPlayer
{
public:
	virtual bool init();
	static cocos2d::CCScene* scene();
	CREATE_FUNC(KuiNewPlayerVN);

protected:
	void mExit(CCObject* pSender) override;
	void draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags) override;
	void mSellistCallBack(CCObject* pSender) override;
	void mainEnterCallback(CCObject* pSender) override;
};

