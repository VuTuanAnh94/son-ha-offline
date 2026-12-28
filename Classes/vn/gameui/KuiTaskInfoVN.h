//
//  KuiTaskInfo.h
//  KuiTaskInfo
//
//  Created by 2018.10 横刀向天笑 QQ:25557432.
//
//
#ifndef __KuiTaskInfoVN__
#define __KuiTaskInfoVN__

#include <gameui/KuiTaskInfo.h>
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuiTaskInfoVN:public KuiTaskInfo {
public: 
	
	//初始化
	bool init() override;
	//创建
	CREATE_FUNC(KuiTaskInfoVN);

	static KuiTaskInfoVN* create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	void addDialogData() override;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun) override;
};

#endif /* defined(__KuiTaskInfo__) */