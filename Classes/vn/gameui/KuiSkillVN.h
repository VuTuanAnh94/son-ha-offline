//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------

#ifndef __KuiskillVN__
#define __KuiskillVN__

#include <gameui/KuiSkill.h>
USING_NS_CC;
USING_NS_CC_EXT;



class KuiskillVN:public Kuiskill{
public: 
	CREATE_FUNC(KuiskillVN);
	static KuiskillVN* create(int m_Kind, CCObject* callbackListener, SEL_CallFuncN callfun);
	//初始化
	virtual bool init();
	//创建
	void UpdateSkill(KUiSkillData* pSkill, int nIndex) override;
protected:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	bool onTouchBegan(CCTouch* pTouch, CCEvent* pEvent);

	
};

#endif /* defined(__MyGame__PopLayer__) */
