//#include "../gamecore/KCore.h"
#include "KHRocker.h"
#include "../gamecore/GameDataDef.h"
//#include "../gamecore/KPlayer.h"
#include "../gameui/Uiglobaldata.h"
#include "AutoPathFinder.h"
#include "../gamecore/KPlayer.h"

using namespace cocos2d;

void HRocker::updatePos(float dt){
	
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_attack || Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_magic)
		return;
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
       // jsSprite->setPosition(ccp(200,150));
		jsSprite->setPosition(centerPoint);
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
/*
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
	float Rotation = CC_RADIANS_TO_DEGREES(rad);
	jsSprite->setRotation(Rotation);

	float nVer = getAngleSigned();  //中心点与触摸点的角度 0-360
	char msg[128];
    float nDestPontX,nDestPontY;
	if (nVer==0) // H??ng ph?i
	{//正右
        nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y - 10;
		CCLOG("HRocker::onTouchMoved nVer==0:   (%f)  ", nDestPontY);
	}
	else if(nVer>0 && nVer<90) // H??ng lên ph?i
	{//右上
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv - 10;
		CCLOG("HRocker::onTouchMoved nVer>0 && nVer<90:   (%f)  ", nDestPontY);
	}
	else if (nVer==90)// H??ng lên
	{//正上
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv - 10;
		CCLOG("HRocker::onTouchMoved nVer==90:   (%f)  ", nDestPontY);
	}
	else if (nVer>90 && nVer<180) //H??ng lên trái
	{//左上
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv - 10;
		CCLOG("HRocker::onTouchMoved nVer>90 && nVer<180:   (%f)  ", nDestPontY);
	}
	else if (nVer==180) // H??ng xu?ng trái
	{//正左
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = (nRolePoint.y) - 10;
		CCLOG("HRocker::onTouchMoved nVer==180:   (%f)  ", nDestPontY);
	}
	else if (nVer>180 && nVer<270)// H??ng xu?ng trái
	{//左下
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv / 1.0f;
		CCLOG("HRocker::onTouchMoved nVer>180 && nVer<270:   (%f)  ", nDestPontY);
	}
	else if (nVer==270) // H??ng xu?ng
	{//正下
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv / 2;
		CCLOG("HRocker::onTouchMoved nVer==270:   (%f)  ", nDestPontY);
	}
	else if (nVer>270 && nVer<360) // H??ng xu?ng ph?i
	{//右下
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//
		nDestPontY = nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv / 1.0f;
		CCLOG("HRocker::onTouchMoved nVer>270 && nVer<360:   (%f)  ", nDestPontY);
	}
	else if (nVer==360) // H??ng ph?i
	{//正右
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//
		nDestPontY = nRolePoint.y;
		CCLOG("HRocker::onTouchMoved nVer==360:   (%f)  ", nDestPontY);
	}
  
	//pCoreShell->LockSomeoneAction(0);
	//pCoreShell->LockObjectAction(0);

	if (pCoreShell)
	{
		//ccpAdd(centerPoint, ccpMult(ccpNormalize(ccpSub(touchPoint, centerPoint)), nDistance*nBeilv));
		isRun  = true;
		moveEndPoint.x = nDestPontX;
		moveEndPoint.y = nDestPontY;
        g_GameWorld->setRoleDirPosition(moveEndPoint);
		g_GameWorld->setRoleDirRotation(moveEndPoint);
        g_GameWorld->setRoleDirVisible(true);
		//pCoreShell->GotoWhere(nDestPontX,nDestPontY,0); //走向鼠标坐标点
	}
}
*/

void  HRocker::onTouchMoved(CCTouch* touch, CCEvent* event)
{//移动中
    
    
	if (pCoreShell == NULL)
		return;

	if (pCoreShell->getTradeState()) return;

	 pCoreShell->setPadCanMove(PAD_KIND_ITEM,false);

	int nBeilv = 3.5;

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
	float Rotation = CC_RADIANS_TO_DEGREES(rad);
	jsSprite->setRotation(Rotation);

	float nVer = getAngleSigned();  //中心点与触摸点的角度 0-360
	char msg[128];
    float nDestPontX,nDestPontY,nDestPontY_2;
	
	
/*	
	if (nVer==0)
	{//正右
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-nRolePoint.y;
		CCLOG("HRocker::onTouchMoved nVer==0:   (%f)  ", nDestPontY);

	}
	else if(nVer>0 && nVer<90)
	{//右上
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*(nBeilv+2);//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y+(currentPoint.y-centerPoint.y)*(nBeilv));
		CCLOG("HRocker::onTouchMoved nVer>0 && nVer<90:   (%f)  ", nDestPontY);
		
	}
	else if (nVer==90)
	{//正上
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv);
		CCLOG("HRocker::onTouchMoved nVer==90:   (%f)  ", nDestPontY);
	}
	else if (nVer>90 && nVer<180)
	{//左上
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*(nBeilv+2);//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y+(currentPoint.y-centerPoint.y)*nBeilv);
		CCLOG("HRocker::onTouchMoved nVer>90 && nVer<180:   (%f)  ", nDestPontY);
	}
	else if (nVer==180)
	{//正左
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*(nBeilv+2);//目标gl坐标x y不变
		nDestPontY = visibleSize.height-nRolePoint.y;
		CCLOG("HRocker::onTouchMoved nVer==180:   (%f)  ", nDestPontY);
	}
	else if (nVer>180 && nVer<270)
	{//左下
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*(nBeilv+2);//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv);
		CCLOG("HRocker::onTouchMoved nVer>180 && nVer<270:   (%f)  ", nDestPontY);
	}
	else if (nVer==270)
	{//正下
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = visibleSize.height-(nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv);
		CCLOG("HRocker::onTouchMoved nVer==270:   (%f)  ", nDestPontY);
	}
	else if (nVer>270 && nVer<360)
	{//右下
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*(nBeilv+2);//
		nDestPontY = visibleSize.height-(nRolePoint.y-(centerPoint.y-currentPoint.y)*nBeilv);
		CCLOG("HRocker::onTouchMoved nVer>270 && nVer<360:   (%f)  ", nDestPontY);
	}
	else if (nVer==360)
	{//正右
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*nBeilv;//
		nDestPontY = visibleSize.height-nRolePoint.y;
		CCLOG("HRocker::onTouchMoved nVer==360:   (%f)  ", nDestPontY);
	}
 */
	
//	24     32		40
//	--7		8		9
	
	
//	16				48
//	--4				6	


//	8		0		56
//	--1		2		3

	if (nVer >= 337.5f || nVer < 22.5f)
		nDir = 48;  // ph?i
	else if (nVer >= 22.5f && nVer < 67.5f)
		nDir = 40;  // ph?i lên
	else if (nVer >= 67.5f && nVer < 112.5f)
		nDir = 32;  // lên
	else if (nVer >= 112.5f && nVer < 157.5f)
		nDir = 24;  // trái lên
	else if (nVer >= 157.5f && nVer < 202.5f)
		nDir = 16;  // trái
	else if (nVer >= 202.5f && nVer < 247.5f)
		nDir = 8;   // trái xu?ng
	else if (nVer >= 247.5f && nVer < 292.5f)
		nDir = 0;   // xu?ng
	else if (nVer >= 292.5f && nVer < 337.5f)
		nDir = 56;  // ph?i xu?ng
	else
		//nM = 2;   // fallback


	pCoreShell->LockSomeoneAction(0);
	pCoreShell->LockObjectAction(0);

	if (pCoreShell)
	{
		//ccpAdd(centerPoint, ccpMult(ccpNormalize(ccpSub(touchPoint, centerPoint)), nDistance*nBeilv));
		isRun  = true;
		moveEndPoint.x = nDestPontX;
		moveEndPoint.y = nDestPontY;
		
		moveEndPoint_2.x = nDestPontX;
		moveEndPoint_2.y = visibleSize.height-nDestPontY;
        //g_GameWorld->setRoleDirPosition(moveEndPoint_2);
		//g_GameWorld->setRoleDirRotation(moveEndPoint_2);
        //g_GameWorld->setRoleDirVisible(true);
		//pCoreShell->GotoWhere(nDestPontX,nDestPontY,0); //走向鼠标坐标点
		
		nM = 0;
	}
}



void HRocker::onTouchEnded(Touch* touch, Event* event) 
{
    if (pCoreShell && pCoreShell->getTradeState()) return;
    if (pCoreShell) pCoreShell->setPadCanMove(PAD_KIND_ITEM, true);

	isRun = false;
    isDown = false;

    //if (pCoreShell)
	//{
    //    pCoreShell->SetNpcCurPos();
		//pCoreShell->setSand();
	//} 
	
	//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].ProcNetCommand(do_stand);
	//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_stand); 
 
   // if (pCoreShell)
	//{
		//pCoreShell->SetNpcCurPos();
		
		//int nDesX,nDesY,nDmap;
		//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetMpsPos(&nDesX, &nDesY,&nDmap);
		//g_ScenePlace.GetSceneFocus(nDmap,nDesX,nDesY);
		
		//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_run, nDesX, nDesY);
		//SendClientCmdRun(nDesX, nDesY);
		
	//}
	//nM = 1;
	//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].GetNormalNpcStandDir(sNpcCell.nCurFrame);
	//Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_DirRole = nDir;
	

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
   //g_GameWorld->setAttackSprVisible(false);
}

void HRocker::onTouchCancelled(Touch* touch, Event* event) 
{
    if (pCoreShell && pCoreShell->getTradeState()) return;
    if (pCoreShell) pCoreShell->setPadCanMove(PAD_KIND_ITEM, true);

	isRun = false;
    isDown = false;

 //   Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_DirRole = nDir;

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
	jsSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
	bgSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
    jsSprite->setOpacity(100);
    bgSprite->setOpacity(100);
    this->addChild(bgSprite);
    this->addChild(jsSprite);

	_touchListener = EventListenerTouchOneByOne::create();
	_touchListener->setSwallowTouches(true);
	_touchListener->onTouchBegan = CC_CALLBACK_2(HRocker::onTouchBegan, this);
	_touchListener->onTouchMoved = CC_CALLBACK_2(HRocker::onTouchMoved, this);
	_touchListener->onTouchEnded = CC_CALLBACK_2(HRocker::onTouchEnded, this);
	//fix loi dinh phim di chuyen tren ios
	_touchListener->onTouchCancelled = CC_CALLBACK_2(HRocker::onTouchCancelled, this);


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
 /*       // Ki?m tra kho?ng cách gi?a ?i?m hi?n t?i và ?i?m cu?i
        float distance = ccpDistance(currentPoint, centerPoint); // Kho?ng cách t? ?i?m trung tam ??n ?i?m hi?n t?i

        // N?u kho?ng cách ?? l?n m?i b?t ??u di chuy?n
        if (distance > 5)  // 5 pixels là kho?ng cách kéo t?i thi?u (có th? thay ??i giá tr? này)
        {
			//CCPoint myPos;
			//g_GameWorld->getRoleDirPosition(myPos);
            pCoreShell->GotoWhere(moveEndPoint.x, moveEndPoint.y, 0);
        }*/
		
        float distance = ccpDistance(currentPoint, centerPoint); // Kho?ng cách t? ?i?m trung tam ??n ?i?m hi?n t?i

        // N?u kho?ng cách ?? l?n m?i b?t ??u di chuy?n
        if (distance > 5)  // 5 pixels là kho?ng cách kéo t?i thi?u (có th? thay ??i giá tr? này)
        {	//ngoai cong - noi cong
			if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_attack || Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Doing == do_magic)
			{
				pCoreShell->LockSomeoneAction(0); //reset muc tieu de npc di chuyen
				//pCoreShell->LockObjectAction(0); 	//reset muc tieu de npc di chuyen
				return;
			} 
	
			if (nDir < 0)
				nDir = 0;

			if (nDir > 63)
				nDir = 63;

			if (nM < 0)
				nM = 0;

			if (nM > 2)
				nM = 2;
			
			if (pCoreShell)
				pCoreShell->Goto(nDir, nM);
		}
		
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

//////////////////

#include "KHRocker.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KPlayer.h"


extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

namespace{
    const float BOUNDARY_DISTANCE = 50;
}
Joystick* Joystick::create(Point pos)
{
    Joystick *node = new (std::nothrow)Joystick();
    if(node )
    {
        node->_mainPosition = pos;
        node->init();
        node->autorelease();
        return node;
    }
    
    CC_SAFE_DELETE(node);
    return nullptr;
}


bool Joystick::init()
{

    setJoystickRadius(100);
	
    _bgSprite = Sprite::create("yaoganz.png");
    this->addChild(_bgSprite);
    _bgSprite->setPosition(_mainPosition);
	
    _joystickSprite = Sprite::create("yaoganx.png");
    this->addChild(_joystickSprite);
    _joystickSprite->setVisible(false);
    _joystickSprite->setPosition(_mainPosition);
    
    

    
    
    auto listener = EventListenerTouchAllAtOnce::create();
    
    listener->onTouchesMoved = CC_CALLBACK_2(Joystick::onTouchesMoved, this);
    listener->onTouchesBegan = CC_CALLBACK_2(Joystick::onTouchesBegan, this);
    listener->onTouchesEnded = CC_CALLBACK_2(Joystick::onTouchesEnded, this);
    
    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);

    
    
    
    return true;
}

void Joystick::onTouchesBegan(const std::vector<Touch*>& touches, Event* event)
{
    for(int i = 0 ; i < touches.size(); i ++)
    {
        if(touches.at(i)->getLocation().distanceSquared(_mainPosition) < _radiusSq)
        {
            _touchToTrack = i;
            _joystickSprite->setVisible(true);
            _bgSprite->setVisible(true);
            setIsActive(true);

        }
    }

}

void Joystick::onTouchesMoved(const std::vector<Touch*>& touches, Event* event)
{
    
    // L?y kích th??c màn hình và thi?t l?p nRolePoint (tam màn hình)
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 nRolePoint(visibleSize.width * 0.5f,
                    visibleSize.height * 0.5f);

    for (auto t : touches)
    {
        // 1) L?y v? trí touch theo GL-coords (y t?ng lên trên)
        Vec2 touchPoint = t->getLocation();

        // 2) Gi?i h?n trong ph?m vi joystick (_mainPosition là tam joystick)
        if ((touchPoint - _mainPosition).lengthSquared() <= _radiusSq)
        {
            // C?p nh?t UI
            _joystickSprite->setVisible(true);
            _joystickSprite->setPosition(convertToNodeSpace(touchPoint));
            joystickBoundaryUpdate();

            // Các b??c còn l?i: yên tam c? 5px, radius… b?n ?? có trong HRocker
            const float radius = sqrtf(_radiusSq);
            const float nBeilv  = 3.0f;

            // Gi?i h?n currentPoint trong vòng tròn
            Vec2 currentPoint;
            float dist = (touchPoint - _mainPosition).length();
            if (dist > radius)
                currentPoint = _mainPosition + (touchPoint - _mainPosition).getNormalized() * radius;
            else
                currentPoint = touchPoint;

            static bool isFirst = true;
            if (isFirst)
            {
                isFirst = false;
                return;
            }

            // Tính rad và nVer (0..360)
            auto getRad = [](const Vec2& p1, const Vec2& p2) {
                float xx = p2.x - p1.x;
                float yy = p2.y - p1.y;
                float len = sqrtf(xx*xx + yy*yy);
                return yy >= 0
                    ? acosf(xx/len)
                    : (2 * M_PI - acosf(xx/len));
            };
            float rad  = getRad(_mainPosition, currentPoint);
            float nVer = CC_RADIANS_TO_DEGREES(rad);

            // Tính nDestPontX, nDestPontY theo ?úng c?ng th?c b?n ??a
            float nDestPontX, nDestPontY;
            if (nVer ==   0)
            {
                nDestPontX = nRolePoint.x + (currentPoint.x - _mainPosition.x)*nBeilv;
                nDestPontY = visibleSize.height - nRolePoint.y;
            }
            else if (nVer > 0   && nVer <  90)
            {
                nDestPontX = nRolePoint.x + (currentPoint.x - _mainPosition.x)*nBeilv;
                nDestPontY = visibleSize.height - (nRolePoint.y + (currentPoint.y - _mainPosition.y)*nBeilv);
            }
            else if (nVer ==  90)
            {
                nDestPontX = nRolePoint.x;
                nDestPontY = visibleSize.height - (nRolePoint.y + (currentPoint.y - _mainPosition.y)*nBeilv);
            }
            else if (nVer > 90  && nVer < 180)
            {
                nDestPontX = nRolePoint.x - (_mainPosition.x - currentPoint.x)*nBeilv;
                nDestPontY = visibleSize.height - (nRolePoint.y + (currentPoint.y - _mainPosition.y)*nBeilv);
            }
            else if (nVer == 180)
            {
                nDestPontX = nRolePoint.x - (_mainPosition.x - currentPoint.x)*nBeilv;
                nDestPontY = visibleSize.height - nRolePoint.y;
            }
            else if (nVer > 180 && nVer < 270)
            {
                nDestPontX = nRolePoint.x - (_mainPosition.x - currentPoint.x)*nBeilv;
                nDestPontY = visibleSize.height - (nRolePoint.y - (_mainPosition.y - currentPoint.y)*nBeilv);
            }
            else if (nVer == 270)
            {
                nDestPontX = nRolePoint.x;
                nDestPontY = visibleSize.height - (nRolePoint.y - (_mainPosition.y - currentPoint.y)*nBeilv);
            }
            else if (nVer > 270 && nVer < 360)
            {
                nDestPontX = nRolePoint.x + (currentPoint.x - _mainPosition.x)*nBeilv;
                nDestPontY = visibleSize.height - (nRolePoint.y - (_mainPosition.y - currentPoint.y)*nBeilv);
            }
            else // nVer == 360
            {
                nDestPontX = nRolePoint.x + (currentPoint.x - _mainPosition.x)*nBeilv;
                nDestPontY = visibleSize.height - nRolePoint.y;
            }

            // Cu?i cùng g?i di chuy?n
            g_pCoreShell->LockSomeoneAction(0);
            g_pCoreShell->LockObjectAction(0);
			
			CCPoint moveEndPoint = Vec2(nDestPontX, nDestPontY);
			
            g_pCoreShell->GotoWhere(nDestPontX, nDestPontY, 0);
            g_GameWorld->setAttackSprPosition(moveEndPoint);
            g_GameWorld->setAttackSprVisible(true);
        }
    }
}

void Joystick::onTouchesEnded(const std::vector<Touch*>& touches, Event* event)
{
    for(int i = 0 ; i < touches.size(); i ++)
    {
        if(touches.at(i)->getLocation().distanceSquared(_mainPosition) < _radiusSq)
        {
			g_GameWorld->setAttackSprVisible(false);
            _joystickSprite->setVisible(false);
            _bgSprite->setVisible(false);
            setIsActive(false);
			
        }
    }
}

void Joystick::setIsActive(bool active)
{
    _isActive = active;
    if(_didSetChangeCommand)
    {
        _onActiveChange();
    }
}

void Joystick::setOnActiveChange(const std::function<void()> &func)
{
    _onActiveChange = func;
    _didSetChangeCommand = true;
}

void Joystick::joystickBoundaryUpdate()
{
    if(_joystickSprite->getPosition().distance(_mainPosition) > BOUNDARY_DISTANCE)
    {
        float angle = -(_joystickSprite->getPosition() - _mainPosition).getAngle() + CC_DEGREES_TO_RADIANS(90);
        _joystickSprite->setPosition(Point(_mainPosition.x  + BOUNDARY_DISTANCE*sinf((angle )), _mainPosition.y + BOUNDARY_DISTANCE *cosf((angle  ))));
    }
}


float Joystick::getDirection() const
{
    if(_isActive)
    {
        return  180 - CC_RADIANS_TO_DEGREES( (-_joystickSprite->getPosition() + _mainPosition).getAngle());
    }
    else{
        return 0.0f;
    }
}

void Joystick::setJoystickRadius(float radius)
{
    _radiusSq = radius * radius;
}

bool Joystick::getIsActive() const
{
    return _isActive;
}

float Joystick::getIntensity()
{
    if(_isActive)
    {
        
        return (_joystickSprite->getPosition().distance(_mainPosition)/BOUNDARY_DISTANCE) * 100;
    }
    else
        
    {
        return 0.0f;
    }
    
}
