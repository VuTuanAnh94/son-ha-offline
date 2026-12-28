#ifndef __GAME_KTRANSENCE_H__
#define __GAME_KTRANSENCE_H__
/*
//��½���桡�����ʺ�����
*/
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/Uiglobaldata.h"
#include<list>
#include "../ImageStore/KImageStore2.h"
#include "../engine/Kgetinidata.h"
//#include "physics_nodes/CCPhysicsSprite.h" 
#include "../network/Thread.h"
#include "../engine/KGbktoUtf8.h"
#include "../engine/KTimer.h"

using namespace cocos2d;
using namespace cocos2d::extension;
using namespace std;

class KTranSence : public CCLayer,protected CThread//,public ui::EditBoxDelegate
{
public:
	// Here's a difference. Method 'init' in cocos2d-x returns bool, instead of returning 'id' in cocos2d-iphone
	KTranSence();
	~KTranSence();
	virtual bool init();  
	/*virtual void onEnter();
    virtual void onExit();
    virtual void onEnterTransitionDidFinish();
   */
	using CThread::Start;
	virtual void update(float delta); 
	
	// there's no 'id' in cpp, so we recommend returning the class instance pointer
	static cocos2d::CCScene* scene();
	CREATE_FUNC(KTranSence);
	//��дdraw()����
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	virtual bool  Run();
	//KImageStore2 m_ImageStore;
private: 
	virtual void loadSuccess();
	//��ȡ�Ļص�����
	void loadingCallBack(CCObject *obj);
	void updateProgress(float dt);
	// a selector callback
	void mianCancelCallback(CCObject* pSender);
	// implement the "static node()" method manually
	//��ȡ��ʼʱ��Ľ�����
	CCSprite *m_pLoadBarStart;
	//��ȡ���ʱ��Ľ�����
	CCProgressTimer *m_pLoadBarEnd;
	//�߳���صĺ���
	//�ܵļ���ͼƬ��
	int m_nAllLoadResources;
	//��ǰ����ͼƬ��
	int m_nLoadedResources;
	//��ȡ����
	float m_fProgressIndex;
	LabelTTF *m_pLabelLoading;
	LabelTTF *m_pLabelPercent;
	//	��Ҫ������m_fWaitTime��Ч����ʱ�򣬽���һ����update()��init()�����ʼ����ע��ȡ��������
	//	float m_fWaitTime
	//====iKNetMsgTargetObject�ӿں���====
	void	AcceptNetMsg(void* pMsgData);	//����������Ϣ
	LOGIN_LOGIC_STATUS			m_Status;  //���ͱ�ʶ����
	LOGIN_LOGIC_RESULT_INFO		m_Result; //���ܱ�ʶ����
	//LabelTTF* pMainLabel;
	//LabelTTF* pBugLabel;
	int       m_nWidth;
	int       m_nHeight;
	int       m_sprCount;
	void  copyData(const char* pFileName);
	bool  isFileExist(const char* pFileName);
	//virtual void onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);

	// default implements are used to call script callback if exist
	virtual bool onTouchBegan(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchCancelled(CCTouch *pTouch, CCEvent *pEvent);

	void    startload();//������ɺ� ִ��ɾ������
	void	ClearAccountPassword(bool bAccount, bool bPassword);
	void	ClearCachedata();
	void    mExit(CCObject* pSender);
private:			//��ɫ�б���
	float m_ScaleX;
	float m_ScaleY;
	int   m_NpcIndex; //�ͻ������ǵ�NPC����
	//char nBugInfo[128];
};

#endif // __GAMEWORLD_SCENE_H__
