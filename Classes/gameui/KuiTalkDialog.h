//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiTalkDialog__
#define __KuiTalkDialog__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuiTalkDialog:public CCLayer{
public: 
	KuiTalkDialog();
	~KuiTalkDialog();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiTalkDialog);

	static KuiTalkDialog * create(KUiInformationParam* pWordDataList, int nCount,CCObject * callbackListener,SEL_CallFuncN callfun);
	//void   setRegisterWithTouchDispatcher(int nVer);

	//virtual void update(float delta); 
	//virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
	void	Show(char* pInformation, int nInforLen, const char* pBtnLabel, unsigned int uParam = 0);//显示窗口
private:

	//增加技能图标
	void addDialogData(KUiInformationParam* pWordDataList, int nCount);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;

	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	//对话框背景精灵
//	CCSprite * m_bgSprite;
	CCSprite *ParentNode_ItemEx;

	CCRect getRect(CCNode* pNode,int i);
	//LabelTTF* pMoneyLabel;
	//LabelTTF* pInformationLabel;
	//CCLayerColor * colorLayer;
	int  m_AnswerCount;
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)

	KUiInformationParam*	m_pWordDataList;
	int						m_nNumWordData;
	int						m_nCurrentWord;
	void      changeMsg();
	ui::RichText* chatRickText;
	CCSize nRenderSize;
	
};

#endif /* defined(__MyGame__PopLayer__) */