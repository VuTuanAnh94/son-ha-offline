//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiEffectMenu__
#define __KuiEffectMenu__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;

class KuiEffectMenu:public CCMenu{
public: 
	KuiEffectMenu();
	~KuiEffectMenu();
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	//初始化
	static KuiEffectMenu* create(CCMenuItem* item, ...);
	static KuiEffectMenu* menuWithItem(CCMenuItem* item);

	void    setSpritePiont(CCPoint aPoint, Size offsetSize);
	void    setSpriteVisible(bool ver);
	void    setSpriteOpacity(int ver);

	bool    getIsRun(){return isRun;};
	void    setIsRun(bool nisRun){isRun=nisRun;};
	void    setRoleIndex(int nIdx){nRoleIndex=nIdx;};
	void    setRolePoint(CCPoint nPoint){nRolePoint=nPoint;};
	void    setSpriteOrder(int ver);
	void    setDialogPosition(Vec2 _pos);
	void    setEffect(char *picPath,int _farms,int kind);
	void     setUseModel(int ver) {
		_useModel = ver;
	};
	void    _setEffectSize(Size ver) {
		_picSize = ver;
	};
	Size    _getEffectSize() {
		return _picSize;
	};
private:
	void   onUpdateEffect_2(float dt);
	float   getAngleSigned();
	float   getRad(CCPoint p1,CCPoint p2);

	bool onTouchBegan(CCTouch* touch, CCEvent* event);
	void onTouchEnded(CCTouch* touch, CCEvent* event);
	void onTouchCancelled(CCTouch *touch, CCEvent* event);
	void onTouchMoved(CCTouch* touch, CCEvent* event);
	CCActionManager* actionManager;
	CCAnimation     *animation_Effect;
	CCSprite           *_Effect_State;
	CCPoint nRolePoint;
	int     nRoleIndex;
	bool    isRun;

	int     _useModel;
	Size _itemSize;
	Size _picSize;
};

#endif /* defined(__KuiEffectMenu__) */
