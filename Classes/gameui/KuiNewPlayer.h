#ifndef __KuiNewPlayer__
#define __KuiNewPlayer__
/*
//��½���� ѡ������ ���� ɾ����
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
struct KRoleInfonew
{
	char				Name[64];		//����
	unsigned	char	Gender;			//�Ա�	be one of the SSC_CHARACTER_GENDER value
	unsigned	char	Attribute;		//��������
	unsigned short	NativePlaceId;	//������ID
	short			nLevel;			//�ȼ�		
};
class KuiNewPlayer : public cocos2d::CCLayer,public CCRect//,public ui::EditBoxDelegate
{
public:
	// Here's a difference. Method 'init' in cocos2d-x returns bool, instead of returning 'id' in cocos2d-iphone
	KuiNewPlayer();
	~KuiNewPlayer();
	virtual bool init();  
	virtual void update(float delta); 
	// there's no 'id' in cpp, so we recommend returning the class instance pointer
	static cocos2d::CCScene* scene();
	CREATE_FUNC(KuiNewPlayer);
	//��дdraw()����
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	KImageStore2 m_ImageStore;
protected: 
	void	AcceptNetMsg(void* pMsgData);	//����������Ϣ
	LOGIN_LOGIC_STATUS			m_Status;  //���ͱ�ʶ����
	LOGIN_LOGIC_RESULT_INFO		m_Result; //���ܱ�ʶ����
	KRoleInfonew  m_Info;
	CCMenuItemImage *pLoginItem;
	int       m_nWidth;
	int       m_nHeight;
	int       m_sprCount;
	CCRect getRect(CCNode* pNode);
	void  copyData(const char* pFileName);
	bool  isFileExist(const char* pFileName);
	void  buttonCallback(CCNode *pNode);
	int   GetRoleCount(int& nAdviceChoice);
	// a selector callback
	virtual void mainEnterCallback(CCObject* pSender);

	void GetRoleImageName(char* pszName, const char* pszPrefix, unsigned char bGender, unsigned char bAttribute, int nIndex);
	long _GetBig5Count(char *str);

	//��㴥��
	void onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	void onTouchesMoved(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	void onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	void onTouchesCancelled(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);

	void ProcessCreateRoleResponse(tagNewDelRoleResponse* pResponse);	//�½���ɫ�б����Ӧ
	void ProcessToLoginGameServResponse(tagNotifyPlayerLogin* pResponse);//׼����½��Ϸ����������Ӧ
	CCAnimation* creatSpranimation(int nindex,int isLoop=-1,bool isforever=true);
	virtual void mExit(CCObject* pSender);
	virtual void mSellistCallBack(CCObject* pSender);
	int  CreateRole();

	void  closeYeziSprPad(CCNode* pNode);
	void  closeRolePad_1(CCNode* pNode);
	void  closeRolePad_2(CCNode* pNode);

	char		    m_szLoginBg[32];
	char		    m_szPlayerImgPrefix[128];
	CCSprite *SelbgSprite;
	ui::EditBox *proleNameEditBox;
	struct PROPTYPEINFO
	{
		int					nShowTextLen;
		char				propertyShow[256];		//����˵��
		char				szMaleImg[128];
		char				szFemaleImg[128];
		char				szMaleSound[128];
		char				szSeriesImg[128];
		char				szFemaleSound[128];
	}m_propTypeInfoTable[series_num];

	CCLayerColor * colorLayer_1; //��
	CCLayerColor * colorLayer_2; //Ů

	CCNode   *RoleNode_1;  //��
	CCNode   *RoleNode_2;  //Ů

	CCSize  colorSize;
	CCPoint nRolePoint;
	float   nOffsetY;
};

#endif // __GAMEWORLD_SCENE_H__
