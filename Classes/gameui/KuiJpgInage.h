
#ifndef __KuiJpgInage__
#define __KuiJpgInage__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuiJpgInage:public CCLayer{
public: 
	KuiJpgInage();
	~KuiJpgInage();
	//初始化
	virtual bool init(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder);
	//创建
	//CREATE_FUNC(KuiJpgInage);
	//static KuiJpgInage* create();
	static KuiJpgInage * create(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder,CCObject * callbackListener,SEL_CallFuncN callfun);
	virtual void update(float delta); 
	virtual void draw();

	void setDialogTagKey(std::string nKey);
	std::string getDialogTagKey();
	void setDialogPosition(CCPoint _ccPoint);
	void setDialogSize(CCSize _ccSize);
	void setDialogColor(ccColor4B _ccColor);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	CCPoint getDialogPosition();
	CCSize  getDialogSize();
	bool    isOpen;
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	//void registerWithTouchDispatcher();

	//触摸函数ccTouchBegan，返回true
	bool ccTouchBegan(CCTouch * touch,CCEvent * pevent);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender,int ver);

	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;

	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCLayerColor  *ParentNode_ItemEx;
	CCRect getRect(CCNode* pNode,int i);
	//CCLabelTTF* pMoneyLabel;
	//CCLabelTTF* pXuLabel;
	CCLayerColor * colorLayer;
	CCAction* red;
	std::string m_WritablePath;
	int  _drawBorder;
	CCMotionStreak *streakMove_1;
	CCMotionStreak *streakMove_2;
//	CCNode* explosion;
	float m_fAngle;  
	int   loop;
	float m_fAngle_2;  
	int   loop_2;

	CCSize  _cursprSzie;
	CCPoint _cursprPos;
	
};

#endif /* defined(__MyGame__PopLayer__) */