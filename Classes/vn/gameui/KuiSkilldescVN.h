
#ifndef __KuiSkilldescVN__
#define __KuiSkilldescVN__

#include <gameui/KuiSkilldesc.h>
USING_NS_CC;
USING_NS_CC_EXT;

enum CHECK_BOX_TAG_MODEL_SKILL {
    BOX_TAG_TU_TIM = 0,
    BOX_TAG_KHONG_MUC_TIEU,
    BOX_TAG_CHAM_VA_NHA,
	BOX_TAG_HUONG_NHIN,
};

class KuiSkilldescVN:public KuiSkilldesc{
public:
	CREATE_FUNC(KuiSkilldescVN);

	static KuiSkilldescVN* create(int nskillId, int nLevel, KUiItemdObject nKillData, CCObject* callbackListener, SEL_CallFuncN callfun, int nKind = 0, int nBtnKind = -1);
private:
	bool needOff;
	void mainCallBackFunc(CCObject* pSender);
	void extraCallBackFunc(CCObject* pSender);
	void addPointCallBackFunc(CCObject* pSender);
	void tutimCallBackFunc(CCObject* pSender);
	void dieuhuongCallBackFunc(CCObject* pSender);
	void chidinhCallBackFunc(CCObject* pSender);
	
	void touchValueToggle(CCObject* pSender);	
	int	GetModelSkillByID(int skillID);
	
	//增加技能图标
	void addDialogData();
	
	
	RichText* pNextLabel_RT;
	RichText* pbaseLabel_RT;

	RichText* pScriptLabel_n_RT;
	RichText* pScriptLabel_RT;
	bool CheckSkill(int index);
	
	CCMenuItemToggle* 	m_TuTim;	
	CCMenuItemToggle* 	m_KhongMucTieu;		
	CCMenuItemToggle* 	m_ChamVaNha;	
	CCMenuItemToggle* 	m_HuongNhin;	
	int	  nModelSkill; 
	
};

#endif /* defined(__MyGame__PopLayer__) */