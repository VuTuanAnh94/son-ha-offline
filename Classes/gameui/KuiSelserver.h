#ifndef __GAME_KuiSelserver_H__
#define __GAME_KuiSelserver_H__
/*
//登陆界面　输入帐号密码
*/
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/Uiglobaldata.h"
#include<list>
#include "../ImageStore/KImageStore2.h"
#include "../engine/KIniFile.h"
#include "../engine/Kgetinidata.h"
//#include "physics_nodes/CCPhysicsSprite.h" 

#include "../engine/KTimer.h"
#include "../cocos2d/cocos/ui/UIListView.h"

//struct KSeverIndexNode// : public KListIndex
//{
//	char szMsg[128];       //内容
//	int  nMsgLen;		   //长度
//	char szUnit[16];	   //单位
//	int nTaskId;
//	int nType;
//	int nClass;
//	int nTrace;
//	int nIndex;
//	int nCount;
//	KSeverIndexNode *next;
//	KSeverIndexNode *previous;
//};

using namespace cocos2d;
using namespace cocos2d::extension;
using namespace std;
using namespace ui;

class KuiSelserver : public CCLayer//,public ui::EditBoxDelegate
{
public:
	// Here's a difference. Method 'init' in cocos2d-x returns bool, instead of returning 'id' in cocos2d-iphone
	KuiSelserver();
	~KuiSelserver();
	virtual bool init();  
	static cocos2d::CCScene* scene();
	
	CREATE_FUNC(KuiSelserver);
	//重写draw()函数
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	virtual void update(float delta); 
protected: 
	LOGIN_LOGIC_STATUS			m_Status;  //发送标识变量
	LOGIN_LOGIC_RESULT_INFO		m_Result; //接受标识变量

	CCAnimate* animate;

	CCSprite *testSprite;
	int       m_nWidth;
	int       m_nHeight;
	int       m_sprCount;
	void  copyData(const char* pFileName);
	bool  isFileExist(const char* pFileName);
	virtual void  selServerCallBack(int _nRegNoIndex,int _nSerNoIndex,int _nMapidx);
	// a selector callback
	void mianLoginCallback(CCObject* pSender);
	void mianCancelCallback(CCObject* pSender);

	virtual bool onTouchBegan(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchCancelled(CCTouch *pTouch, CCEvent *pEvent);
public:
	void    finish();//动作完成后 执行删除精灵

	//void selectedMainListItemEvent(CCObject* pSender, ListViewEventType type);
    void selectedMsgListItemEvent(CCObject* pSender, ListViewEventType type, Touch*pTouch);
	void removeitems();

	int     nserCount;
	int     nCurSelIndex;
	KIniFile nserlist;
protected:
	Layer *m_pMainLayer;
	ListView* pmainListView;
	int __nCount;
	CCSize btnNewSize;
	int __nSelIndex;
	int __nSerNoIndex;
	int __nRegNoIndex;
	void    closeShowSpritePad(CCNode *_node);
};

#endif // __GAMEWORLD_SCENE_H__
