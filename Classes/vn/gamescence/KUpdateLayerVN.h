//---------------------------------------------------------------------------
// File:	KUpdateLayer.h
// Date:	2021.09.18
// Code:	FongKieu
// Desc:	Header File
//---------------------------------------------------------------------------
#ifndef	KUPDATELAYER_VN_H
#define	KUPDATELAYER_VN_H
#pragma once
//---------------------------------------------------------------------------
#include "../../gamescene/KUpdateLayer.h"

#include "cocos2d.h"
#include "ui/UIVideoPlayer.h"
#include "ui/CocosGUI.h"

#include "../../engine/KPakList.h"
#include "../../engine/KDownLoadFile.h"
USING_NS_CC;
#include "cocos-ext.h"
#include "SimpleAudioEngine.h"
USING_NS_CC_EXT;

class KUpdateLayerVN : public KUpdateLayer
{
public:

	static Scene* scene() {
		Scene* scene = Scene::create();
		scene->addChild(KUpdateLayerVN::create());
		return scene;
	};

	static KUpdateLayerVN* create() {
		KUpdateLayerVN* pLayer = new KUpdateLayerVN();
		if (pLayer && pLayer->init())
		{
			pLayer->autorelease();
			return pLayer;
		}
		delete pLayer;
		return NULL;
	};

	bool init() override;
	void loadSuccess() override;
	bool checkGameVersion();
	void enterOfflineLogin(float dt);
};

#endif