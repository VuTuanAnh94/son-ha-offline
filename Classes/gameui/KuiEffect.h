
#ifndef __KuiEffect__
#define __KuiEffect__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

#define ITEM_COUNT  3
#define MOVE_TIME 2
#define CELL_ITEM_COUNT  20

#define CELL_ITEM_COUNT_E  20
#define ITEM_COUNT_E  3

#define ITEM_COUNT_VN  5
#define MOVE_TIME_VN 2
#define CELL_ITEM_COUNT_VN  20

#define CELL_ITEM_COUNT_E_VN  12
#define ITEM_COUNT_E_VN  5

struct ReturnData_E
{
	int        cellIndex;      //当前的索引
	int        itemIndex;     //信息的类型
};

struct ReturnData
{
	int        cellIndex;      //当前的索引
	int        itemIndex;     //信息的类型
};

class KuiEffect:public CCLayer{
public: 
	KuiEffect();
	~KuiEffect();
	//初始化
	virtual bool init(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder);
	//创建
	//CREATE_FUNC(KuiEffect);
	//static KuiEffect* create();
	static KuiEffect * create(CCPoint _ccPoint,CCSize _ccSize,ccColor4B _ccColor,int _doBorder,CCObject * callbackListener,SEL_CallFuncN callfun);
	/*virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);*/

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
	//void    setEffectColor_BG(ccColor3B color);
	void    upItemColor(int colorIndex=0);
	void    addChild_e(Node *_node, int order=0);
	void    removeAllChildren_e();
	Node* findChildByKey(std::string nkey);
	void   setVisible_e(bool ver);
	bool   isVisible_e();

	void  setTempString_e(std::string ver);
	std::string  getTempString_e();
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	void onUpdateEffect(float dt);
	void onUpdateEffect_2(float dt);
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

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

	//CCLayerColor * colorLayer;

	int  _drawBorder;
	CCMotionStreak *streakMove_1;
	CCMotionStreak *streakMove_2;

	float m_fAngle;  
	int   loop;
	float m_fAngle_2;  
	int   loop_2;

	CCSize  _cursprSzie;
	CCPoint _cursprPos;
	CCDrawNode* drawNode;
	CCPoint point[4];

	ccColor4F  m_sColor; //填充颜色
	ccColor4F  m_sColor_; //边框颜色
	ccColor3B  m_streakColor;
	std::string nColorPath;
};

#endif /* defined(__MyGame__PopLayer__) */