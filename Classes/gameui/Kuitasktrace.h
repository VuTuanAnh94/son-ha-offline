
#ifndef __Kuitasktrace__
#define __Kuitasktrace__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

struct	nTraceTaskFindPath
{
	int nTsakType;	    //内容
	int	nMsgidx;		//买卖价钱，正值为卖价格，负值表示买入的价格为(-nPrice)
	int	nMapIdx;
	int nXpos;
	int nYpos;
	int nFigthModel;
};



class Kuitasktrace:public CCLayer{
public: 
	Kuitasktrace();
	~Kuitasktrace();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(Kuitasktrace);

	static Kuitasktrace * create(CCObject * callbackListener,SEL_CallFuncN callfun);
	
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;

	void    setCanMove(bool ver){__isCanMove =ver;};
	void    setCurPosition(Vec2 pos);
	void    setCurVisible(bool ver);
	bool    getCurVisible();
	Vec2   getcurPosition();
	Size    getcurSize();

	void addmsgIntolist(char * contentt,int taskIdex,int model);
	void upTaskdata(int taskNo);
	int    checkTaskNo(int taskNo);
	void openTaskNoTrace(nOpenTaskNo *traceInfo);
	void closeTaskNoTrace(int nTsakIndex);
	
    void setSelIndex(int idx) { __playrSelIndex = idx; }
	int  getSelIndex() const { return __playrSelIndex; }
	void addmsgTraceBtnInfo(KTaskPathInfo* pMsg);
	
	void Clear();
private:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	void selectedPlayersListItemEvent(CCObject* pSender, ListViewEventType type, Touch*pTouch);
	void selectedBoxStateEvent(CCObject* pSender, ui::CheckBoxEventType type);

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc(CCObject * pSender);
	
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	CCSprite *ParentNode_Team;
	CCRect getRect(CCNode* pNode,int i);

	ListView* pTaskListView;
	ui::CheckBox* checkBox;

	int   __nSelIndex;
	int   __playrSelIndex;
	int   __playerListCount;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;

	char m_LastContent[1024];

	typedef std::unordered_map<int, nOpenTaskNo> _traceTaskNo;
	_traceTaskNo traceTaskNo;
	
	typedef std::unordered_map<int,nTraceTaskFindPath> _FindPath;
	_FindPath nFindPath;
	
};

#endif /* defined(___Kuitasktrace___) */