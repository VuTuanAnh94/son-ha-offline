//---------------------------------------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//---------------------------------------------------------------
#ifndef __KuigetStringVN__
#define __KuigetStringVN__

#include <gameui/KuigetStringInUI.h>
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

class KuigetStringVN:public KuigetStringInUI
{
public: 
	
	
	//创建
	CREATE_FUNC(KuigetStringVN);
	virtual void update(float delta); 
	static KuigetStringVN* create(char* pszTitle,int nMinLen, int nMaxLen,const char* pszCallback,const char* pszError,int bNum,CCObject * callbackListener,SEL_CallFuncN callfun,int outKind=0);

	void addDialogData(char* pszTitle);
	
};

#endif /* defined(__MyGame__PopLayer__) */