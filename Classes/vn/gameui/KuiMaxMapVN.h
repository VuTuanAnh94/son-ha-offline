//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiMaxMapVN__
#define __KuiMaxMapVN__

#include <gameui/KuiMaxMap.h>

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#define POINT_MAX_COUNT_M	100


class KuiMaxMapVN:public KuiMaxMap/*, protected CThread*/ {
public: 
	//创建
	CREATE_FUNC(KuiMaxMapVN);

	static KuiMaxMapVN* create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
	void addDialogData() override;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun) override;
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);
    void onTouchMoved(CCTouch* pTouch, CCEvent* pEvent);
    void onTouchEnded(CCTouch* pTouch, CCEvent* pEvent);
};

#endif /* defined(__KuiMaxMap__) */
