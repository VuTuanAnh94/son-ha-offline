
#ifndef __KuiTeamVN__
#define __KuiTeamVN__

#include <gameui/KuiTeam.h>
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

//#define FIGHT_SKILL_COUNT_PER_PAGE	25
//#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度

class KuiTeamVN:public KuiTeam {
public: 
	//初始化
	bool init() override;
	//创建
	CREATE_FUNC(KuiTeamVN);

	static KuiTeamVN* create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);
protected:
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun) override;
	void selectedBoxStateEvent(CCObject* pSender, ui::CheckBoxEventType type) override;
};

#endif /* defined(__MyGame__PopLayer__) */