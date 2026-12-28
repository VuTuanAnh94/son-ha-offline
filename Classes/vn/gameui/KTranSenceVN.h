#ifndef __GAME_KTRANSENCEVN_H__
#define __GAME_KTRANSENCEVN_H__
/*
//��½���桡�����ʺ�����
*/

#include "gameui/KTranSence.h"

class KTranSenceVN : public KTranSence//,public ui::EditBoxDelegate
{
public:
	static cocos2d::CCScene* scene();
	CREATE_FUNC(KTranSenceVN);
protected: 
	void loadSuccess() override;
	
};

#endif // __GAMEWORLD_SCENE_H__
