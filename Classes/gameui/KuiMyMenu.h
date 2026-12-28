
#ifndef __KuiMyMenu__
#define __KuiMyMenu__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuiMyMenu:public CCMenu{
public: 
	KuiMyMenu();
	~KuiMyMenu();
	//初始化
	//virtual bool init();
	//创建
	//CREATE_FUNC(KuiMyMenu);
	/** creates a CCMenu with it's items */
	static KuiMyMenu* create(CCMenuItem* item, ...);
	static KuiMyMenu* menuWithItem(CCMenuItem* item, int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE);
	// 重写registerWithTouchDispatcher
	//virtual 

	CCPoint getMoveEndPos(){return moveEndPoint;};
	void    setSpritePiont(CCPoint aPoint, Size offsetSize);
	void    setSpriteVisible(bool ver);
	void    setSpriteOpacity(int ver);

	bool    getIsRun(){return isRun;};
	void    setIsRun(bool nisRun){isRun=nisRun;};
	void    setRoleIndex(int nIdx){nRoleIndex=nIdx;};
	void    setRolePoint(CCPoint nPoint){nRolePoint=nPoint;};
	void    setSpriteOrder(int ver);
	void    setDialogPosition(Vec2 _pos);
private:
	//启动摇杆
	void Active();
	//解除摇杆
	void Inactive();
	void updatePos(float dt);  //CCTime
	void updateMode(float dt);  //CCTime
	CCPoint getDirection();
	float   getAngleSigned();
	float   getRad(CCPoint p1,CCPoint p2);
	float   getVelocity();
	//重写触摸注册函数，重新给定触摸级别
	//
	KuiMyMenu * initWithCenter(int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE);

	bool onTouchBegan(CCTouch* touch, CCEvent* event);
	void onTouchEnded(CCTouch* touch, CCEvent* event);
	void onTouchCancelled(CCTouch *touch, CCEvent* event);
	void onTouchMoved(CCTouch* touch, CCEvent* event);

	int	 GetModelSkillByID(int skillID);

	CCPoint nRolePoint;
	int     nRoleIndex;

	CCPoint moveEndPoint;
	CCPoint centerPoint; //摇杆中心
	CCPoint currentPoint;//摇杆当前位置
	bool    isRun;
	bool    active;//是否激活摇杆
	float   radius;//摇杆半径
	CCSprite *jsSprite;
	CCSprite *bgSprite;
	CCSprite *rdSprite;
	bool    isFollowRole;//是否跟随用户点击
	Vec2  offsetPos;
	int     _BackAttackRadius;
	int     _CurSkillId;
	float   _Beilv;
	int     _useSkillModel;
	Size _itemSize;
};

#endif /* defined(__MyGame__PopLayer__) */
