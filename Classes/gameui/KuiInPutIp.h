
#ifndef __KuiInPutIp__
#define __KuiInPutIp__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

//#define FIGHT_SKILL_COUNT_PER_PAGE	25
//#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
#define TIME_OUT     5           //定义超时时限
class KuiInPutIp:public CCLayer{
public: 
	KuiInPutIp();
	~KuiInPutIp();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiInPutIp);

	static KuiInPutIp * create(CCObject * callbackListener,SEL_CallFuncN callfun);
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	virtual void editBoxEditingDidBegin(ui::EditBox *editBox); //开始时的函数
	virtual void editBoxEditingDidEnd(ui::EditBox *editBox);   //结束时的函数
	virtual void editBoxReturn(ui::EditBox *editBox);          //输入完后点击回车时的处理
	virtual void editBoxTextChanged(ui::EditBox *editBox, const std::string &text); //文字更改函数

	bool    isOpen;
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender,int ver);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;

	int  FilterTextColor(char* pMsgBuff, unsigned short nMsgLength);
	void mianLoginCallback(CCObject* pSender);
	void mianCancelCallback(CCObject* pSender);
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_ItemEx;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);
	//LabelTTF* pMoneyLabel;
	//LabelTTF* pXuLabel;
	CCLayerColor * colorLayer;
	CCAction* red;

	int  m_AnswerCount;
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	ui::EditBox * AccNode;
	ui::EditBox * PasNode;
	SOCKET s;
	unsigned int nport;
	std::string  naccIp;
	std::string m_WritablePath;
	
};

#endif /* defined(__MyGame__PopLayer__) */