#include "KTranSenceVN.h"
#include <gamecore/CoreShell.h>
extern iCoreShell*	g_pCoreShell; //??????
//extern KImageStore2 m_ImageStore; //??????
//extern KPakList     g_pPakList;
//extern KPakList * g_pPakList;
#include <list>
#include <vn/gamescence/KgameWorldVN.h>
USING_NS_CC;


CCScene* KTranSenceVN::scene()
{
	// 'scene' is an autorelease object
	CCScene *scene = CCScene::create();

	// 'layer' is an autorelease object
	KTranSenceVN *layer = KTranSenceVN::create();

	// add layer as a child to scene
	scene->addChild(layer);

	// return the scene
	return scene;
}

void KTranSenceVN::loadSuccess()
{
	//this->removeAllChildren();

	//CCScene *loginSuccessScene = KSelPlayer::scene();
	//CCDirector::sharedDirector()->replaceScene(CCTransitionFade::create(0.1f, loginSuccessScene));
	CCDirector::sharedDirector()->replaceScene(KgameWorldVN::scene());
	//CCDirector::sharedDirector()->pushScene(loginSuccessScene);
}