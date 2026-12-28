#ifndef __KuiSelPlayer_new__
#define __KuiSelPlayer_new__
/*
//登陆界面 选择人物 创建 删除等
*/
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/Uiglobaldata.h"
#include<list>
#include "../ImageStore/KImageStore2.h"
#include "../engine/Kgetinidata.h"
//#include "physics_nodes/CCPhysicsSprite.h" 

#include "../engine/KGbktoUtf8.h"
#include "../engine/KTimer.h"

using namespace cocos2d;
//using namespace cocos2d::extension;
using namespace std;
struct KRoleInfo_
{
	char				Name[NAME_LENGHT];		//姓名
	unsigned	char	Gender;			//性别	be one of the SSC_CHARACTER_GENDER value
	unsigned	char	Attribute;		//五行属性
	unsigned short	    NativePlaceId;	//出生地ID
	short			    nLevel;			//等级
	char                nNoSelPicPaht[128];//灰色
	char                nSelPicPaht[128];  //选中
	char                nSelGuoDuPicPaht[128];//过渡
};

enum SEL_STATE
{//游戏ui中的父节点
	SEL_NO_STATE=0,
	SEL_YES_STATE,
	SEL_GUO_STATE,
};

struct KRoleSelState
{
    int nSelState;
};

class KuiSelPlayer_new : public cocos2d::Layer,public Rect
{
public:
	KuiSelPlayer_new();
	~KuiSelPlayer_new();
	virtual bool init();  
	virtual void update(float delta);
	static cocos2d::Scene* scene();

	CREATE_FUNC(KuiSelPlayer_new);
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	KImageStore2 m_ImageStore;
	
protected: 
    LabelTTF* pRoela;
	LabelTTF* pRoelb;
	LabelTTF* pRoelc;
	//====iKNetMsgTargetObject接口函数====
	void	AcceptNetMsg(void* pMsgData);	//接受网络消息
	bool clicked;  //是否双击
	LOGIN_LOGIC_STATUS			m_Status;  //发送标识变量
	LOGIN_LOGIC_RESULT_INFO		m_Result; //接受标识变量
	KRoleInfo_  nCurRoleList[MAX_PLAYER_PER_ACCOUNT];
	int       m_nWidth;
	int       m_nHeight;
	int       m_sprCount;
	CCRect getRect(CCNode* pNode);
	void  buttonCallback(CCNode *pNode);
	void  EnterGame();
	int   GetRoleCount(int& nAdviceChoice);
	// a selector callback
	void mainEnterCallback(CCObject* pSender);
	virtual void mainNewCallback(CCObject* pSender);
	void mainDelCallback(CCObject* pSender);
	void GetRoleImageName(char* pszName, const char* pszPrefix, unsigned char bGender, unsigned char bAttribute, int nIndex);

    void  closeYeziSprPad(CCNode* pNode);
	void  closeRolePad_1(CCNode* pNode);
	void  closeRolePad_2(CCNode* pNode);
	void  closeRolePad_3(CCNode* pNode);

	bool onTouchBegan(CCTouch * touch, CCEvent *pEvent);
	void onTouchMoved(CCTouch * touch, CCEvent *pEvent);
	void onTouchEnded(CCTouch * touch, CCEvent *pEvent);

	void ProcessToLoginGameServResponse(tagNotifyPlayerLogin* pResponse);//准备登陆游戏服务器的响应
	virtual void mExit(CCObject* pSender);
	virtual void onBack();
	virtual void onSuccess();

	unsigned char	m_Gender[MAX_PLAYER_PER_ACCOUNT];
	unsigned char	m_Attribute[MAX_PLAYER_PER_ACCOUNT];
	char		    m_szLoginBg[32];
	char		    m_szPlayerImgPrefix[128];
	int             m_CurSelIndex;
	int   m_NpcIndex; //客户端主角的NPC索引
	char nBugInfo[128];
	CCNode   *RoleNode_1;
	CCNode   *RoleNode_2;
	CCNode   *RoleNode_3;
	CCLayerColor * colorLayer_1;
	CCLayerColor * colorLayer_2;
	CCLayerColor * colorLayer_3;
	CCSprite *SelbgSprite;
	CCPoint   nRolePoint;
	float     nOffsetY;
	bool      m_bScrolling;
	CCSize    colorSize;
	KRoleSelState nStateSel[MAX_PLAYER_PER_ACCOUNT];
	long long getCurTime();
	long long nDownTime;
	cocos2d::Camera *_camera;
	Label * _vipInfo;
	
};

#endif // __KuiSelPlayer_new__
