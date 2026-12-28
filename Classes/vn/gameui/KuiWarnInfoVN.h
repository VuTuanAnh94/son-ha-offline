//-----------------------------------
//  Created by 2018.10 �ᵶ����Ц QQ:25557432
//-----------------------------------
#ifndef __KuiWarnInfoVN__
#define __KuiWarnInfoVN__

#include <gameui/KuiWarnInfo.h>


USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
class KuiWarnInfoVN:public KuiWarnInfo {
public:
	int delay;

	CREATE_FUNC(KuiWarnInfoVN);
	static KuiWarnInfoVN* ccMessageBox_new(char* title, char* nWarnText = NULL, int nShowKind = 1, int nType = 0, int ver = 0);
	void addDialogData(char* title);
	void sendAccInfoToRelink() override;
	void EnterGame() override;
};

#endif /* defined(__KuiWarnInfo__) */