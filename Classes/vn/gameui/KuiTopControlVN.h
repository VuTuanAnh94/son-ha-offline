
#ifndef __KuiTopControlVN__
#define __KuiTopControlVN__

#include <gameui/KuiTopControl.h>


//快捷物品描绘 
//class KImmediaItem_
//{
//public:
//	int m_nIndex;
//	int m_uid;
//	KImmediaItem_() :m_nIndex(-1){}
//};

USING_NS_CC;
USING_NS_CC_EXT;

class KuiTopControlVN:public KuiTopControl {
public: 
	
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTopControlVN);

	static KuiTopControlVN* create_(int nCurIndex=0);
	void addDialogData();
	void upRoleInfo(float nMinVer, float nMaxVer, int nKind, char* str = "");
private:
	CCSprite* nHeadNode;
	Label* pNameLabel;//经
	Label* pRankLabel;//经
};

#endif /* defined(__MyGame__PopLayer__) */