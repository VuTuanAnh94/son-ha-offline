#pragma once

#include "gameui/KuiCometoMap.h"

using namespace ui;

class KuiCometoMapVN : public KuiCometoMap
{
public:
	bool init() override;
	CREATE_FUNC(KuiCometoMapVN);
	void addDialogData();
	static KuiCometoMapVN* create(CCObject* callbackListener, SEL_CallFuncN callfun);
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void update(float delta) override;
private:
	void   ConstructRankView() override;
};

