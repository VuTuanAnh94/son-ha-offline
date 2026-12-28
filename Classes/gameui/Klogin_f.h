#ifndef __GAME_KLOGIN_F_H__
#define __GAME_KLOGIN_F_H__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/Uiglobaldata.h"
#include<list>
#include "../ImageStore/KImageStore2.h"
#include "../engine/Kgetinidata.h"
//#include "physics_nodes/CCPhysicsSprite.h" 
//#include "audio\include\AudioEngine.h"
#include "../engine/KTimer.h"
//#include "../gamescene/KSkillRocker.h"

using namespace cocos2d;
//using namespace cocos2d::extension;
using namespace std;
//using namespace cocos2d::experimental;


class Klogin_f : public cocos2d::Layer//,public ui::EditBoxDelegate
{
public:

	virtual bool init();  

	virtual void update(float delta); 
	// there's no 'id' in cpp, so we recommend returning the class instance pointer
	static Scene* scene();
	CREATE_FUNC(Klogin_f);
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	KImageStore2 m_ImageStore;
	//CCSize visibleSize;
	//CCPoint origin;
protected: 
	//CCTexture2D* m_pTexture;
	//LabelTTF* pMainLabel;
	
	Sprite *testSprite;
	int       nTestCount;
	UINT      nTimeCount;
	int       m_nWidth;
	int       m_nHeight;
	int       m_sprCount;
	void  copyData(const char* pFileName);
	bool  isFileExist(const char* pFileName);
	void  buttonCallback(CCNode *pNode);
	//unsigned long g_FileName2Id_(char * lpFileName);
	//virtual void onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	virtual void mianLoginCallback(CCObject* pSender);
	virtual void mianCancelCallback(CCObject* pSender);
	void accRegCallback(CCObject* pSender);
	// default implements are used to call script callback if exist
	virtual bool onTouchBegan(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchCancelled(CCTouch *pTouch, CCEvent *pEvent);

	void closeAccCallback(CCNode *pNode);
	void closeOptionCallback(CCNode *pNode);

	void finish();
	void mExit(CCObject* pSender);
	bool m_AccPadIsOpen;
	Layer *mainlayer;
	Menu* pMenu;
	void closeShowSpritePad(CCNode *_node);
	//class BatchLable* mBatchLable;
	bool _one;

	SpriteBatchNode  *lifeBatchNode;
};


//class BatchLable : public cocos2d::Label
//{
//public:
//	static BatchLable* GetInstance();
//	BatchLable* InitializeWithTTF(std::string font, int fontsize);
//	void ClearAllSubLable();
//	void DrawSubLable(int x, int y, int fcolor, int bcolor, const std::string& str, int WDiv2 = 0, int HDiv2 = 0);
//protected:
//	//virtual bool alignText();
//	virtual bool updateQuads();
//	bool updateQuadsTest(int x, int y, int fcolor, int bcolor);
//	virtual void draw(Renderer *renderer, const Mat4 &transform, uint32_t flags) override;
//};


#endif // __GAMEWORLD_SCENE_H__
