//#include "../gamecore/KCore.h"
#include "KHRocker.h"
#include "../gamecore/GameDataDef.h"
//#include "../gamecore/KPlayer.h"
#include "../gameui/Uiglobaldata.h"
#include "AutoPathFinder.h"

using namespace cocos2d;

void HRocker::updatePos(float dt){
	jsSprite->setPosition(ccpAdd(jsSprite->getPosition(),ccpMult(ccpSub(currentPoint, jsSprite->getPosition()),0.5)));
    //CCLOG("jsSprite 298: %.2f-%.2f", jsSprite->getPosition().x, jsSprite->getPosition().y);
    //if (!active)
        //jsSprite->setPosition(ccp(200,150));
}
//启动摇杆
void HRocker::Active()
{
	if (!active)
	{
		active=true;
		this->schedule(schedule_selector(HRocker::updatePos));                       //添加刷新函数
        jsSprite->setPosition(ccp(200,150));
        CCLOG("jsSprite !active: %.2f-%.2f", jsSprite->getPosition().x, jsSprite->getPosition().y);
		//CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,0,false);
	}else {
	}
}
//解除摇杆
void   HRocker::Inactive()
{
	if (active) 
	{
        active = false;
        isDown = false;   // thêm dòng này
        isRun = false;    // và dòng này
        this->unschedule(schedule_selector(HRocker::updatePos));
        this->setVisible(false); // ?n lu?n rocker khi ng?ng
	}

}

//第二部：计算出两个向量之间的夹角
//因为求出的角度是以π为单位，所以这里要转换成以度为单位
float HRocker::getAngleSigned()
{
    float rad = getRad(centerPoint,currentPoint);
	return 180.f/3.141592654*rad;
}

float HRocker::getRad(CCPoint p1,CCPoint p2)
{
	float xx = p2.x - p1.x;
	float yy = p2.y - p1.y;
	// 斜边
	float xie = sqrt(pow(xx, 2) + pow(yy, 2));
	// yy >= 0 弧度在于 0 到 π 之间。(0~180°)
	// yy < 0 弧度在于 π 到 2π 之间。(180°~360°)
	float rad = yy >= 0 ? (acos(xx / xie)) : (3.141592654 * 2 - acos(xx / xie));
	return rad;
}
//摇杆方位
CCPoint HRocker::getDirection()
{
	return ccpNormalize(ccpSub(centerPoint, currentPoint));
}
//摇杆和中心点的距离
float HRocker::getVelocity()
{
	return ccpDistance(centerPoint, currentPoint);
}
HRocker* HRocker:: HRockerWithCenter(CCPoint aPoint ,float aRadius ,CCSprite* aJsSprite,CCSprite* aJsBg,bool _isFollowRole){
	HRocker *jstick=HRocker::create();
	jstick->initWithCenter(aPoint,aRadius,aJsSprite,aJsBg,_isFollowRole);
	return jstick;
}

bool HRocker::onTouchBegan(CCTouch* touch, CCEvent* event)
{//开始移动
    
	if (pCoreShell == NULL)
		return false;

    //add by khanh
    jsSprite->setOpacity(255);
    bgSprite->setOpacity(255);
    
	if (nOpenUiState==BTN_ITME_COM || nOpenUiState==BTN_ITME_WEN || nOpenUiState==BTN_ITME_SHOP || nOpenUiState==BTN_ITME_BAITAN || nOpenUiState==BTN_ITME_GIVE ||nOpenUiState==BTN_ITME_CHAT)
        {
            return false;
        }

	if (!active)
		return false;
	//if (pCoreShell) pCoreShell->setPadCanMove(PAD_KIND_ITEM,false);
	if (isDown)
		return false;

	if (pCoreShell->getTradeState()) return false;

	CCPoint touchPoint = touch->getLocationInView();     //获取触摸的坐标
	touchPoint = CCDirector:: sharedDirector()->convertToGL(touchPoint); //转换屏幕坐标
	//m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	if(!isFollowRole){
		if (ccpDistance(touchPoint, centerPoint) > radius){
			return false;
			this->setVisible(true);
		}
		currentPoint = touchPoint;
	}
	//currentPoint = touchPoint;
	if(isFollowRole)
	{
		CCPoint point = this->convertToNodeSpace(touchPoint);
		//CCRect rect = CCRectMake(0,70,300,200);
		CCRect rect = CCRectMake(55, 40, 300, 250);
//		CCLayerColor* frm = CCLayerColor::create(ccc4(255, 0, 0, 100));
//		frm->setPosition(55, 40);
//		CCSize nColorSize;
//		nColorSize.width = 300;
//		nColorSize.height = 250;
//		frm->setContentSize(nColorSize);
//		this->addChild(frm);
		
		CCLOG("location: x = %f, y = %f", point.x, point.y);
		if (rect.containsPoint(point))
		{
			if (g_fp.getFaceBookState())
				g_fp.reSet(true);
		
			_clientOperation = true; //客户端有人在
			//移动的时候不能用技能
			pCoreShell->resetPeopledx();

			currentPoint = touchPoint;
			isRun  = true;
			this->setVisible(true);
			centerPoint=currentPoint;
			jsSprite->setPosition(currentPoint);
			bgSprite->setPosition(currentPoint);
			isDown=true;
			isFirst=true;
            CCLOG("HRocker.cpp point 128");
		}
		else
		{
			if  (!isDown)
			{
				jsSprite->setPosition(ccp(0,0));
				bgSprite->setPosition(ccp(0,0));
				this->setVisible(false);
			}
			isFirst = true;
            return false;
		}

		//auto director = Director::getInstance();
		//director->getActionManager()->removeAllActionsFromTarget(jsSprite);
		RotateTo* rotateBy = RotateTo::create(0.0,0);
		jsSprite->runAction(rotateBy);
		
	}
//    if(isDown){//add by khanh
//        this->setVisible(false);
//    }
	return true;
}
void  HRocker::onTouchMoved(CCTouch* touch, CCEvent* event)
{//移动中
    
    
	if (pCoreShell == NULL)
		return;

	if (pCoreShell->getTradeState()) return;

	 pCoreShell->setPadCanMove(PAD_KIND_ITEM,false);

	int nBeilv = 3;

	CCPoint touchPoint = touch->getLocationInView();                     //屏幕坐标系 +x 向右 +ｙ向下
    touchPoint = CCDirector:: sharedDirector()->convertToGL(touchPoint); //转换成左下角gl起点坐标(0,0)

	float nDistance = ccpDistance(touchPoint, centerPoint);
	
	this->setVisible(true);
	
	if (nDistance > radius)
	{//超出范围
		currentPoint =ccpAdd(centerPoint,ccpMult(ccpNormalize(ccpSub(touchPoint, centerPoint)), radius));
	}
	else
	{
		if (nDistance <=5) //原地不动的
			return;
		else
			currentPoint = touchPoint;
	}

	if (isFirst)
	{
		isFirst = false;
		return;
	}

	// 旋转
	auto v = ccpSub(touchPoint, centerPoint);// touchPoint - centerPoint;
	float rad = v.getAngle();
	float Rotation = CC_RADIANS_TO_DEGREES(-rad);
	jsSprite->setRotation(Rotation);

	float nVer = getAngleSigned();  //中心点与触摸点的角度 0-360

    float nDestPontX,nDestPontY;
	if (nVer==0)
	{//正右
        nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-nRolePoint.y;
	}
	else if(nVer>0 && nVer<90)
	{//右上
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv);
	}
	else if (nVer==90)
	{//正上
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv);
	}
	else if (nVer>90 && nVer<180)
	{//左上
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv);
	}
	else if (nVer==180)
	{//正左
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-nRolePoint.y;
	}
	else if (nVer>180 && nVer<270)
	{//左下
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv);
	}
	else if (nVer==270)
	{//正下
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv);
	}
	else if (nVer>270 && nVer<360)
	{//右下
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//
		nDestPontY = visibleSize.height-(nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv);
	}
	else if (nVer==360)
	{//正右
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//
		nDestPontY = visibleSize.height-nRolePoint.y;
	}

	pCoreShell->LockSomeoneAction(0);
	pCoreShell->LockObjectAction(0);

	if (pCoreShell)
	{
		//ccpAdd(centerPoint, ccpMult(ccpNormalize(ccpSub(touchPoint, centerPoint)), nDistance*nBeilv));
		isRun  = true;
		moveEndPoint.x = nDestPontX;
		moveEndPoint.y = nDestPontY;
		//pCoreShell->GotoWhere(nDestPontX,nDestPontY,0); //走向鼠标坐标点
	}
	
}

void HRocker::onTouchEnded(Touch* touch, Event* event) 
{
    if (pCoreShell && pCoreShell->getTradeState()) return;
    if (pCoreShell) pCoreShell->setPadCanMove(PAD_KIND_ITEM, true);

	isRun = false;
    isDown = false;

    if (pCoreShell)
	{
        pCoreShell->SetNpcCurPos();
		//pCoreShell->setSand();
	}

    jsSprite->setOpacity(100);
    bgSprite->setOpacity(100);

    currentPoint = centerPoint;
    isFirst = true;

    if (isFollowRole)
        this->setVisible(false);

    bakPos = 0;

    Director::getInstance()->getActionManager()->removeAllActionsFromTarget(jsSprite);

    if (!isDown)
        this->setVisible(true);
	
    jsSprite->setRotation(0);
    this->setVisible(false);
}

void HRocker::setTouchEnabled(bool enabled) 
{
    if (_touchListener) {
        if (enabled) {
            _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
        } else {
            _eventDispatcher->removeEventListener(_touchListener);
        }
    }
}

HRocker* HRocker::initWithCenter(Vec2 aPoint ,float aRadius ,Sprite* aJsSprite, Sprite* aJsBg, bool _isFollowRole) {
    isFollowRole = _isFollowRole;
    active = false;
    isRun  = false;
    isDown = false;
    radius = aRadius;
    bakPos = 0;
    visibleSize = Director::getInstance()->getVisibleSize();
    pCoreShell = NULL;
    moveEndPoint = Vec2(0, 0);

    centerPoint = isFollowRole ? Vec2(200, 150) : aPoint;
    currentPoint = centerPoint;

    jsSprite = aJsSprite;
    bgSprite = aJsBg;
    jsSprite->setPosition(centerPoint);
    bgSprite->setPosition(centerPoint);
    jsSprite->setOpacity(100);
    bgSprite->setOpacity(100);
    this->addChild(bgSprite);
    this->addChild(jsSprite);

	_touchListener = EventListenerTouchOneByOne::create();
	_touchListener->setSwallowTouches(true);
	_touchListener->onTouchBegan = CC_CALLBACK_2(HRocker::onTouchBegan, this);
	_touchListener->onTouchMoved = CC_CALLBACK_2(HRocker::onTouchMoved, this);
	_touchListener->onTouchEnded = CC_CALLBACK_2(HRocker::onTouchEnded, this);

    this->schedule(CC_SCHEDULE_SELECTOR(HRocker::updateMovement));

	_eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);

    this->Active();
    return this;
}

void HRocker::updateMovement(float dt)
{
    // Ki?m tra n?u ng??i dùng th?c s? ?ang kéo và ?? di chuy?n ?? xa
    if (isRun && pCoreShell)
    {
        // Ki?m tra kho?ng cách gi?a ?i?m hi?n t?i và ?i?m cu?i
        float distance = ccpDistance(currentPoint, centerPoint); // Kho?ng cách t? ?i?m trung tam ??n ?i?m hi?n t?i

        // N?u kho?ng cách ?? l?n m?i b?t ??u di chuy?n
        if (distance > 5)  // 5 pixels là kho?ng cách kéo t?i thi?u (có th? thay ??i giá tr? này)
        {
            pCoreShell->GotoWhere(moveEndPoint.x, moveEndPoint.y, 0);
        }
    }
	else
	{
		//pCoreShell->setSand();
		//pCoreShell->SetNpcCurPos();
	}
}

bool HRocker::isTouchInSpecificArea(const cocos2d::Vec2& touchPos)
{

	cocos2d::Vec2 topLeft = cocos2d::Vec2(40, 20); //
	cocos2d::Vec2 bottomRight = cocos2d::Vec2(250, 250); //
	CCLOG("touchPos.x: %.2f", touchPos.x);
	CCLOG("touchPos.y: %.2f", touchPos.y);
	if (touchPos.x >= topLeft.x && touchPos.x <= bottomRight.x &&
		touchPos.y >= bottomRight.y  && touchPos.y <= topLeft.y)
		//diemnhan y >= 205 va y <= 450
	{
		CCLOG("isTouchInSpecificArea 1");
		return true;
	}


	return false;
}


