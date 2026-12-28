#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiMyMenu.h"
#include "KuiItem.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KPlayer.h"
#include "../engine/KCodec.h"
#include "../engine/KCodecLzo.h"
#include "../engine/KFile.h"
#include "../engine/KFilePath.h"
#include "../engine/KList.h"
#include "../engine/KMemBase.h"
#include "../engine/KMemClass.h"
#include "../engine/KMemStack.h"
#include "../engine/KNode.h"
#include "../engine/KPakFile.h"
#include "../engine/KStrBase.h"
#include "../engine/KPakList.h"
#include "../engine/XPackFile.h"
#include "../gamecore/KSkillManager.h"
#include "../gameui/KuiSkilldesc.h"
#include "../gameui/KCheckbox.h"
#include <vn/gamecore/KCoreVN.h>






extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

int _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIMYMENU = 60;

KuiMyMenu::KuiMyMenu()
{
	isFollowRole =false;
	active = false;
	isRun  = false;
	radius = 60;
	nRolePoint=ccp(0,0);
	nRoleIndex = 0;

	jsSprite=NULL;
	bgSprite=NULL;
	rdSprite=NULL;
	_BackAttackRadius=0;
	_CurSkillId=0;
	_Beilv=0;
	_useSkillModel=0;
	offsetPos = Vec2(0, 0);
	_itemSize= Size(0, 0);
}

KuiMyMenu::~KuiMyMenu()
{
	/*if  (bgSprite)
	    bgSprite->release();
	if (jsSprite)
	    jsSprite->release();*/
}

void KuiMyMenu::updatePos(float dt){
	if  (jsSprite) //tuanln note
	    jsSprite->setPosition(ccpAdd(jsSprite->getPosition(),ccpMult(ccpSub(currentPoint, jsSprite->getPosition()),0.5)));
}
//启动摇杆
void KuiMyMenu::Active()
{
	if (!active)
	{
		active=true;
		this->schedule(schedule_selector(KuiMyMenu::updatePos));                       //添加刷新函数
		//CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,0,false);
	}else {
	}
}
//解除摇杆
void   KuiMyMenu::Inactive()
{
	if (active) {
		active=false;
		this->unschedule(schedule_selector(KuiMyMenu::updatePos));                 //删除刷新
		//CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this);//删除委托
	}else {
	}
}


//第二部：计算出两个向量之间的夹角
//因为求出的角度是以π为单位，所以这里要转换成以度为单位
float KuiMyMenu::getAngleSigned()
{
    float rad = getRad(centerPoint,currentPoint);
	return 180.f/3.141592654*rad;

}

float KuiMyMenu::getRad(CCPoint p1,CCPoint p2)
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
CCPoint KuiMyMenu::getDirection()
{
	return ccpNormalize(ccpSub(centerPoint, currentPoint));
}
//摇杆和中心点的距离
float KuiMyMenu::getVelocity()
{
	return ccpDistance(centerPoint, currentPoint);
}

KuiMyMenu * KuiMyMenu::create(CCMenuItem* item, ...)
{
    va_list args;
    va_start(args,item);
    KuiMyMenu *pRet = new KuiMyMenu();
    if (pRet && pRet->createWithItems(item, args))
    {
        pRet->autorelease();
        va_end(args);
        pRet->setTouchMode(kCCTouchesOneByOne);
        pRet->setTouchEnabled(true);
        pRet->setEnabled(true);
        pRet->ignoreAnchorPointForPosition(true);
        pRet->setAnchorPoint(ccp(0.5f, 0.5f));
        pRet->setLocalZOrder(-1);
        pRet->_selectedItem = nullptr;
        pRet->_state = Menu::State::WAITING;

        pRet->initWithCenter(_KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIMYMENU);
        return pRet;
    }
    va_end(args);
    CC_SAFE_DELETE(pRet);
    return NULL;
}


KuiMyMenu* KuiMyMenu::initWithCenter(int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE){

	visibleSize = Director::getInstance()->getVisibleSize(); //CCDirector::sharedDirector()->getVisibleSize();//可见的
	//pCoreShell = NULL;
	//__GameWorld = NULL;
	moveEndPoint = ccp(0,0);

	if(!isFollowRole){
		centerPoint =ccp(250 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE * 2, 170.0f - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE); //visibleSize.width
	}else{
		centerPoint =ccp(250 + KONIS_OFFSET_TOP_FOR_WIDE_DEVICE * 2, 170.0f - KONIS_OFFSET_TOP_FOR_WIDE_DEVICE);  //中心坐标 visibleSize.width
	}

	currentPoint = centerPoint;// ccpSub(centerPoint, offsetPos); //移动后当前的坐标


	bgSprite = CCSprite::create("useskill_b.png");
	bgSprite->setPosition(centerPoint);   //背景spr
    bgSprite->setOpacity(100);
    //bgSprite->setScale(0.8f);
    //bgSprite->setScale(1.2f);
    bgSprite->setVisible(false);
	this->addChild(bgSprite);

	jsSprite = CCSprite::create("useskill_z.png");//useskill_z.png
	jsSprite->setAnchorPoint(Vec2(0, 0));
	//jsSprite->setPosition(centerPoint);//中心spr
    jsSprite->setVisible(false);
	this->addChild(jsSprite);
	//dong thoi hien ca 2 o KuiMyMenu
		
	rdSprite = CCSprite::create("ui/radius_skill.png");
	rdSprite->setAnchorPoint(Vec2(0.5f, 0.5f));
	rdSprite->setPosition(Vec2(visibleSize.width/2,visibleSize.height/2));//中心spr
	rdSprite->setOpacity(150);
    rdSprite->setVisible(false);
	this->addChild(rdSprite);

	if(isFollowRole){
		//this->setVisible(false);
		setSpriteVisible(false);
	}
	//ham chay lien tuc
	this->schedule(CC_SCHEDULE_SELECTOR(KuiMyMenu::updateMode));
	this->Active();//激活摇杆
	//禁止多点触摸
	return this;
}


KuiMyMenu* KuiMyMenu::menuWithItem(CCMenuItem* item, int KONIS_OFFSET_TOP_FOR_WIDE_DEVICE)
{
    _KONIS_OFFSET_TOP_FOR_WIDE_DEVICE_KUIMYMENU = KONIS_OFFSET_TOP_FOR_WIDE_DEVICE;
	return create(item);
}


bool KuiMyMenu::onTouchBegan(CCTouch* touch, CCEvent* event)
{
	//先执行遥杆
	//ccMessageBox_new("KuiMyMenu::onTouchBegan","CCTouch");

    jsSprite->setVisible(false);
	rdSprite->setVisible(false);
	
	if (!active)
		return false;

	if (g_GameWorld && g_pCoreShell && g_pCoreShell->getTradeState()) return false;

	//_useSkillModel=g_GameWorld->getUseSkillModel();//0 为自动 1 为手动

	//-------------------------------------------------
	auto camera = Camera::getVisitingCamera();

	if (_state != Menu::State::WAITING || !_visible || !_enabled || !camera)
	{
		onTouchEnded(touch, event);
		return false;
	}


	for (Node *c = this->_parent; c != nullptr; c = c->getParent())
	{
		if (c->isVisible() == false)
			return false;
	}

	_selectedItem = this->getItemForTouch(touch, camera);

	if (_selectedItem)
	{
		//CCLOG("GetModelSkillByID(): %d",GetModelSkillByID(_selectedItem->getTag()));
		_useSkillModel = GetModelSkillByID(_selectedItem->getTag());	
		
		_itemSize = _selectedItem->getContentSize();
		if (_useSkillModel==0) //如果是自动 才执行
			_selectedItem->activate();//执行回调函数

		_selectedWithCamera = camera;
		_state = Menu::State::TRACKING_TOUCH;

		if (isCheckBox && _selectedItem->GetTagbyKey()=="box")//
		{
			if (_selectedItem->isSelected())
				_selectedItem->unselected();
			else
				_selectedItem->selected();
		}
		else
			_selectedItem->selected();

		//setSpriteOrder(0); ccpAdd(centerPoint,ccpMult(ccpNormalize(ccpSub(touchPoint, centerPoint))
		setSpritePiont(_selectedItem->getPosition(), _selectedItem->getContentSize());

		CCPoint touchPoint = touch->getLocationInView();     //获取触摸的坐标
		touchPoint = CCDirector::sharedDirector()->convertToGL(touchPoint); //转换屏幕坐标

		if (!isFollowRole) 
		{
			//CCLOG("DEBUG ZOOM isFollowRole: = 0 ");
			//float realRadius = radius * __scaleFactor;
			//if (ccpDistance(touchPoint, centerPoint) > realRadius) {
			//	return false;
			//}
		}

		setSpriteOpacity(105);

		if (_useSkillModel==1) //如果不是自动 才执行
		{
			setSpriteVisible(true);
			g_GameWorld->setAttackSprPosition(ccp(visibleSize.width/2,visibleSize.height/2));//nRolePoint
			g_GameWorld->setAttackSprVisible(true);
		}
		else if (_useSkillModel==2) //如果不是自动 才执行
		{
			setSpriteVisible(true);
			g_GameWorld->setAttackSprPosition(ccp(visibleSize.width/2,visibleSize.height/2));//nRolePoint
			g_GameWorld->setAttackSprVisible(true);
		}
/*		else if (_useSkillModel == 3) // hướng nhìn đánh thẳng theo nhân vật
		{
			_CurSkillId = _selectedItem->getTag();
			if (_CurSkillId <= 0 || _CurSkillId >= MAX_SKILL) return false;

			ISkill* pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
			if (pOrdinSkill && !pOrdinSkill->IsAura())
				_BackAttackRadius = pOrdinSkill->getBackAttackRadius();

			_Beilv = _BackAttackRadius / radius;

			int nDir = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Dir;
			Vec2 dirVec;
			CCLOG("CAC HUONG: nDir: %d",nDir);
			switch (nDir)
			{
				case 0:  dirVec = Vec2(0, -1); break;      // Xuống			
				case 8:  dirVec = Vec2(-1, -1); break;     // Trái xuống
				case 16: dirVec = Vec2(-1, 0); break;      // Trái
				case 24: dirVec = Vec2(-1, 1); break;      // Trái lên
				case 32: dirVec = Vec2(0, 1); break;       // Lên
				case 40: dirVec = Vec2(1, 1); break;       // Phải lên
				case 48: dirVec = Vec2(1, 0); break;       // Phải
				case 56: dirVec = Vec2(1, -1); break;      // Phải xuống
				default: dirVec = Vec2(0, -1); break;       // Mặc định là Xuống
			}
			dirVec.normalize();
			Vec2 adjustedDirVec = Vec2(dirVec.x * 0.9, dirVec.y * 0.45f);
			Vec2 screenCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2);
			Vec2 screenAttackPos = screenCenter + adjustedDirVec * _BackAttackRadius;	
			
			screenAttackPos.y += 40;  // chỉ trừ tọa độ Y				
			moveEndPoint = screenAttackPos;
		}
*/


		else if (_useSkillModel == 3) // hướng nhìn đánh thẳng theo nhân vật
		{
			_CurSkillId = _selectedItem->getTag();
			if (_CurSkillId <= 0 || _CurSkillId >= MAX_SKILL) return false;

			ISkill* pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
			if (pOrdinSkill && !pOrdinSkill->IsAura())
				_BackAttackRadius = pOrdinSkill->getBackAttackRadius();

			_Beilv = _BackAttackRadius / radius;

			int nDir = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Dir;
			Vec2 dirVec;
			CCLOG("CAC HUONG: nDir: %d",nDir);
			switch (nDir)
			{
			case 0:  dirVec = Vec2(0, -1); break;          // Xuống
			case 1:
			case 2:
			case 3:
			case 4:  dirVec = Vec2(-0.5f, -1.0f); break;   // Hơi trái xuống
			case 5:
			case 6:
			case 7:
			case 8:  dirVec = Vec2(-1, -1); break;         // Trái xuống
			case 9:
			case 10:
			case 11:
			case 12: dirVec = Vec2(-1.0f, -0.5f); break;   // Hơi xuống trái
			case 13:
			case 14:
			case 15:
			case 16: dirVec = Vec2(-1, 0); break;          // Trái
			case 17:
			case 18:
			case 19:
			case 20: dirVec = Vec2(-1.0f, 0.5f); break;    // Hơi lên trái
			case 21:
			case 22:
			case 23:
			case 24: dirVec = Vec2(-1, 1); break;          // Trái lên
			case 25:
			case 26:
			case 27:
			case 28: dirVec = Vec2(-0.5f, 1.0f); break;    // Hơi trái lên
			case 29:
			case 30:
			case 31:
			case 32: dirVec = Vec2(0, 1); break;           // Lên
			case 33:
			case 34:
			case 35:
			case 36: dirVec = Vec2(0.5f, 1.0f); break;     // Hơi phải lên
			case 37:
			case 38:
			case 39:
			case 40: dirVec = Vec2(1, 1); break;           // Phải lên
			case 41:
			case 42:
			case 43:
			case 44: dirVec = Vec2(1.0f, 0.5f); break;     // Hơi lên phải
			case 45:
			case 46:
			case 47:
			case 48: dirVec = Vec2(1, 0); break;           // Phải
			case 49:
			case 50:
			case 51:
			case 52: dirVec = Vec2(1.0f, -0.5f); break;    // Hơi xuống phải
			case 53:
			case 54:
			case 55:
			case 56: dirVec = Vec2(1, -1); break;          // Phải xuống
			case 57:
			case 58:
			case 59:
			case 60: dirVec = Vec2(0.5f, -1.0f); break;    // Hơi phải xuống
			case 61:
			case 62:
			case 63:
			default: dirVec = Vec2(0, -1); break;          // Mặc định xuống
		}

			dirVec.normalize();
			Vec2 adjustedDirVec = Vec2(dirVec.x * 0.9, dirVec.y * 0.45f);
			Vec2 screenCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2);
			Vec2 screenAttackPos = screenCenter + adjustedDirVec * _BackAttackRadius;	
			
			screenAttackPos.y += 40;  // chỉ trừ tọa độ Y				
			moveEndPoint = screenAttackPos;
		}


/*
if (_useSkillModel == 3) // hướng nhìn đánh thẳng theo nhân vật
{
	_CurSkillId = _selectedItem->getTag();
	if (_CurSkillId <= 0 || _CurSkillId >= MAX_SKILL) return false;

	ISkill* pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
	if (pOrdinSkill && !pOrdinSkill->IsAura())
		_BackAttackRadius = pOrdinSkill->getBackAttackRadius();

	_Beilv = _BackAttackRadius / radius;

	int nDir = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Dir;
	float angleDeg = nDir * 360.0f / 64.0f; // vì nDir chạy từ 0–63, chia đều 360°
	float angleRad = CC_DEGREES_TO_RADIANS(angleDeg);

	Vec2 dirVec = Vec2(cosf(angleRad), sinf(angleRad));
	dirVec.normalize();

	CCLOG("CAC HUONG: nDir: %d, angle: %.2f", nDir, angleDeg);

	Vec2 adjustedDirVec = Vec2(dirVec.x * 0.9f, dirVec.y * 0.45f);
	Vec2 screenCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2);
	Vec2 screenAttackPos = screenCenter + adjustedDirVec * _BackAttackRadius;

	screenAttackPos.y += 40;  // chỉ trừ tọa độ Y				
	moveEndPoint = screenAttackPos;
}
*/

/*
else if (_useSkillModel == 3)
{
	_CurSkillId = _selectedItem->getTag();
	if (_CurSkillId <= 0 || _CurSkillId >= MAX_SKILL) return false;

	ISkill* pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
	if (pOrdinSkill && !pOrdinSkill->IsAura())
		_BackAttackRadius = pOrdinSkill->getBackAttackRadius();

	_Beilv = _BackAttackRadius / radius;

	// Dùng cachedDir thay vì đọc nDir liên tục
	int nDir =  Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Dir;

	float angleDeg = (nDir / 64.0f) * 360.0f;
	float angleRad = CC_DEGREES_TO_RADIANS(angleDeg);
	Vec2 dirVec = Vec2(cosf(angleRad), sinf(angleRad));
	dirVec.normalize();

	Vec2 adjustedDirVec = Vec2(dirVec.x * 0.9f, dirVec.y * 0.45f);
	Vec2 screenCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2);
	Vec2 screenAttackPos = screenCenter + adjustedDirVec * _BackAttackRadius;

	screenAttackPos.y += 40;
	moveEndPoint = screenAttackPos;

	CCLOG("CAC HUONG: nDir: %d, angle: %.2f", nDir, angleDeg);
}
*/

/*
else if (_useSkillModel == 3) // hướng nhìn đánh thẳng theo nhân vật
{
    _CurSkillId = _selectedItem->getTag();
    if (_CurSkillId <= 0 || _CurSkillId >= MAX_SKILL) return false;

    ISkill* pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
    if (pOrdinSkill && !pOrdinSkill->IsAura())
        _BackAttackRadius = pOrdinSkill->getBackAttackRadius();

    _Beilv = _BackAttackRadius / radius;

    int nDir = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Dir;
    CCLOG("CAC HUONG: nDir: %d", nDir);

    // Bảng ánh xạ từng nDir sang hướng đã chỉnh tỉ lệ
    std::map<int, Vec2> nDirToOffset = {
		{0,  Vec2(1.0f, 0.0f)},
		{2,  Vec2(0.98f, 0.2f)},
		{5,  Vec2(0.92f, 0.38f)},
		{6,  Vec2(0.88f, 0.47f)},
		{7,  Vec2(0.86f, 0.52f)},
		{8,  Vec2(0.71f, 0.71f)},    // góc 45°
		{9,  Vec2(0.78f, 0.63f)},
		{10, Vec2(0.74f, 0.68f)},
		{11, Vec2(0.7f, 0.73f)},
		{16, Vec2(0.0f, 1.0f)},
		{19, Vec2(-0.29f, 0.96f)},
		{23, Vec2(-0.7f, 0.73f)},
		{24, Vec2(-0.71f, 0.71f)},
		{25, Vec2(-0.76f, 0.65f)},
		{27, Vec2(-0.83f, 0.55f)},
		{30, Vec2(-0.92f, 0.38f)},
		{32, Vec2(-1.0f, 0.0f)},
		{37, Vec2(-0.93f, -0.37f)},
		{38, Vec2(-0.89f, -0.45f)},
		{40, Vec2(-0.71f, -0.71f)},  // góc 225°
		{41, Vec2(-0.66f, -0.75f)},
		{47, Vec2(-0.1f, -0.99f)},
		{48, Vec2(0.0f, -1.0f)},     // góc 270°
		{51, Vec2(0.2f, -0.98f)},
		{55, Vec2(0.55f, -0.83f)},
		{56, Vec2(0.71f, -0.71f)},
		{57, Vec2(0.78f, -0.63f)},
		{58, Vec2(0.84f, -0.54f)},
		{61, Vec2(0.95f, -0.3f)},
	};


    Vec2 adjustedDirVec = Vec2(0, -0.45f); // mặc định Xuống

    auto it = nDirToOffset.find(nDir);
    if (it != nDirToOffset.end())
        adjustedDirVec = it->second;

    Vec2 screenCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2);
    Vec2 screenAttackPos = screenCenter + adjustedDirVec * _BackAttackRadius;
    screenAttackPos.y += 40; // căn chỉnh lệch lên

    moveEndPoint = screenAttackPos;
}
*/




/*
else if (_useSkillModel == 3)
{
    _CurSkillId = _selectedItem->getTag();
    if (_CurSkillId <= 0 || _CurSkillId >= MAX_SKILL) return false;

    ISkill* pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
    if (pOrdinSkill && !pOrdinSkill->IsAura())
        _BackAttackRadius = pOrdinSkill->getBackAttackRadius();

    _Beilv = _BackAttackRadius / radius;

    int nDir = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Dir;
	// 2. Hướng tấn công
	Vec2 dirVec;
	switch (nDir)
	{
				case 0:  dirVec = Vec2(0, -1); break;      // Xuống
				case 8:  dirVec = Vec2(-1, -1); break;     // Trái xuống
				case 16: dirVec = Vec2(-1, 0); break;      // Trái
				case 24: dirVec = Vec2(-1, 1); break;      // Trái lên
				case 32: dirVec = Vec2(0, 1); break;       // Lên
				case 40: dirVec = Vec2(1, 1); break;       // Phải lên
				case 48: dirVec = Vec2(1, 0); break;       // Phải
				case 56: dirVec = Vec2(1, -1); break;      // Phải xuống
				default: dirVec = Vec2(0, 1); break;       // Mặc định là lên
	}
	// Step 1: Hướng
	dirVec.normalize();
	Vec2 adjustedDirVec = Vec2(dirVec.x, dirVec.y * 0.7f); // scaleY lại cho đúng ellipse

	// Step 2: Tâm màn hình
	Vec2 screenCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2);

	// Step 3: Tính vị trí điểm tấn công
	Vec2 screenAttackPos = screenCenter + adjustedDirVec * _BackAttackRadius;

	// Step 4: Lấy offset từ sprite
	Size sprSize;
	g_GameWorld->getAttackSprContentSize(sprSize);
	float scale = g_GameWorld->getAttackSprScale();
	Vec2 anchor = g_GameWorld->getAttackSprAnchorPoint();

	// Tính offset theo anchor và scale
	Vec2 offset(sprSize.width * scale * anchor.x,
				sprSize.height * scale * anchor.y * 0.7f); // scaleY lại!

	// Step 5: Trừ offset theo hướng
	Vec2 offsetDir = Vec2(adjustedDirVec.x * offset.x,
						  adjustedDirVec.y * offset.y);

	// Step 6: Gán vị trí chính xác
	Vec2 finalPos = screenAttackPos - offsetDir;
	//g_GameWorld->setAttackSprPosition(ccp(finalPos.x,finalPos.y));
	//g_GameWorld->setAttackSprVisible(true);
	moveEndPoint.x = finalPos.x;
	moveEndPoint.y = finalPos.y-50;

	}
*/
/*
else if (_useSkillModel == 3)
{
    _CurSkillId = _selectedItem->getTag();
    if (_CurSkillId <= 0 || _CurSkillId >= MAX_SKILL) return false;

    ISkill* pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
    if (pOrdinSkill && !pOrdinSkill->IsAura())
        _BackAttackRadius = pOrdinSkill->getBackAttackRadius();

    _Beilv = _BackAttackRadius / radius;

    int nDir = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Dir;

    // Step 1: Hướng tấn công
    Vec2 dirVec;
    switch (nDir)
    {
        case 0:  dirVec = Vec2(0, -1); break;
        case 8:  dirVec = Vec2(-1, -1); break;
        case 16: dirVec = Vec2(-1, 0); break;
        case 24: dirVec = Vec2(-1, 1); break;
        case 32: dirVec = Vec2(0, 1); break;
        case 40: dirVec = Vec2(1, 1); break;
        case 48: dirVec = Vec2(1, 0); break;
        case 56: dirVec = Vec2(1, -1); break;
        default: dirVec = Vec2(0, 1); break;
    }

    dirVec.normalize();
    
    // Áp dụng tỷ lệ biến dạng trên trục Y do elip kéo dẹt
    Vec2 adjustedDirVec = Vec2(dirVec.x, dirVec.y * 0.6f);

    // Step 2: Tâm màn hình
    Vec2 screenCenter = Vec2(visibleSize.width / 2, visibleSize.height / 2);

    // Step 3: Tính vị trí thô theo hướng
    Vec2 screenAttackPos = screenCenter + adjustedDirVec * _BackAttackRadius;

    // Step 4: Lấy kích thước và anchor của sprite
    Size sprSize;
    g_GameWorld->getAttackSprContentSize(sprSize);
    float scale = g_GameWorld->getAttackSprScale();
    Vec2 anchor = g_GameWorld->getAttackSprAnchorPoint();

    // Step 5: Tính offset theo hướng, scale và anchor
    float offsetX = sprSize.width * scale * anchor.x;
    float offsetY = sprSize.height * scale * anchor.y * 0.6f;  // scaleY theo elip
    Vec2 offsetVec = adjustedDirVec.getNormalized() * sqrtf(offsetX * offsetX + offsetY * offsetY);

    // Step 6: Trừ offset để sprite nằm đúng trung tâm tấn công
    Vec2 finalPos = screenAttackPos - offsetVec;

    // Step 7: Set kết quả
    g_GameWorld->setAttackSprPosition(finalPos);
    g_GameWorld->setAttackSprVisible(true);

	// Tính khoảng lùi theo hướng tấn công, tỷ lệ theo màn hình
	float backOffset = (visibleSize.height * 0.03f);
	Vec2 retreat = adjustedDirVec.getNormalized() * (-backOffset);
	// Lùi theo hướng, sau đó lùi thêm trục Y
	Vec2 tempPos = finalPos + retreat;
	tempPos.y -= 50;  // chỉ trừ tọa độ Y

	moveEndPoint = tempPos;

}
*/

		else
		{
			bgSprite->setVisible(true);
		}
		currentPoint = ccpSub(_selectedItem->getPosition(), _selectedItem->getContentSize()/2);// touchPoint;// ccpSub(touchPoint, offsetPos);

		if(isFollowRole){
			centerPoint = currentPoint;
			bgSprite->setPosition(currentPoint);  //this->getChildByTag(1000)
			jsSprite->setPosition(currentPoint);	
		}
		//获取技能的范围
		
		if (_useSkillModel==1) //如果不是自动 才执行
		{
		  _CurSkillId = _selectedItem->getTag();
		  if (_CurSkillId<=0 || _CurSkillId>=MAX_SKILL) return false;
		  ISkill * pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
		  if (pOrdinSkill && !pOrdinSkill->IsAura())
			_BackAttackRadius = pOrdinSkill->getBackAttackRadius();

		  _Beilv=_BackAttackRadius/radius;
		}
		else if (_useSkillModel==2) //如果不是自动 才执行
		{
		  _CurSkillId = _selectedItem->getTag();
		  if (_CurSkillId<=0 || _CurSkillId>=MAX_SKILL) return false;
		  ISkill * pOrdinSkill = g_SkillManager.GetSkill(_CurSkillId, 1);
		  if (pOrdinSkill && !pOrdinSkill->IsAura())
			_BackAttackRadius = pOrdinSkill->getBackAttackRadius();

		  _Beilv=_BackAttackRadius/radius;
		}
		//theo factor
/*		if (rdSprite)
		{
			CCSize size = rdSprite->getContentSize();		
			CCPoint centerPoint = ccp(visibleSize.width / 2, visibleSize.height / 2);
			rdSprite->setAnchorPoint(ccp(0.5f, 0.5f)); // tâm hình
			float originalRadius = rdSprite->getContentSize().width / 2.0f;
			float scaleFactor = (_BackAttackRadius / originalRadius) * __scaleFactor;
			rdSprite->setScale(scaleFactor);
			rdSprite->setPosition(ccp(centerPoint.x + 20, centerPoint.y - 20));
			rdSprite->setVisible(true);
		}
*/

		if (rdSprite)
		{
			CCPoint centerPoint = ccp(visibleSize.width / 2, visibleSize.height / 2);
			rdSprite->setAnchorPoint(ccp(0.5f, 0.5f)); // tam ?nh
			float originalRadius = rdSprite->getContentSize().width / 2.0f;
			float scaleFactor = _BackAttackRadius / originalRadius;
			rdSprite->setScale(scaleFactor);
			rdSprite->setPosition(Vec2(centerPoint.x+20, centerPoint.y+20)); // ??t ngay gi?a màn hình
			rdSprite->setVisible(true);
		}



		
		//屏蔽底层触摸
		return true;
	}
    //bgSprite->setVisible(true);
    //jsSprite->setVisible(true);
	//穿透到底层
	return false;
}

void KuiMyMenu::onTouchMoved(CCTouch* touch, CCEvent* event)
{
	if (g_GameWorld && g_pCoreShell && g_pCoreShell->getTradeState()) return;
	
	if (_useSkillModel==3)
		return;
	
	CC_UNUSED_PARAM(event);
	CCAssert(_state == Menu::State::TRACKING_TOUCH, "[Menu onTouchMoved] -- invalid state");

	CCPoint touchPoint = touch->getLocationInView();                     //屏幕坐标系 +x 向右 +ｙ向下

	touchPoint = CCDirector:: sharedDirector()->convertToGL(touchPoint); //转换成左下角gl起点坐标(0,0)
	
	touchPoint = ccpSub(touchPoint, ccpAdd(offsetPos, _itemSize/2));

	//_itemSize//ban kinh di chuyen
	float nDistance = ccpDistance(touchPoint, centerPoint);
	//touchPoint.y = touchPoint.y - _itemSize.height / 2;
/*	if (nDistance > 60)
	{//超出范围
		currentPoint =ccpAdd(centerPoint,ccpMult(ccpNormalize(ccpSub(touchPoint, centerPoint)), 60));
	}
	else 
	{
		currentPoint = touchPoint;
	}
*/	

//	float realJoystickRadius = radius * __scaleFactor;
	float realJoystickRadius = radius * 0.9f;
	if (nDistance > realJoystickRadius)
	{
		currentPoint = ccpAdd(centerPoint, ccpMult(ccpNormalize(ccpSub(touchPoint, centerPoint)), realJoystickRadius));
	}
	else 
	{
		currentPoint = touchPoint;
	}

	//CCMenuItem *currentItem = this->itemForTouch(touch);
	MenuItem *currentItem = this->getItemForTouch(touch, _selectedWithCamera);

	if (currentItem != _selectedItem)
	{
		if (_selectedItem)
		{
			_selectedItem->unselected();
		}
		_selectedItem = currentItem;
		if (_selectedItem)
		{
			_selectedItem->selected();
		}
		//---如果不相同的按钮就返回
		return;
	}
	
	//开始检测技能移动的位置 关联技能数据
	//currentPoint 当前触摸的位置 centerPoint中心圆点的原始位置
	float nVer = getAngleSigned();  //中心点与触摸点的角度
	float nDestPontX,nDestPontY;
	
	if (nVer==0)
	{//正右
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*_Beilv;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y/2.0f;
	}
	else if(nVer>0 && nVer<90)
	{//右上
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*_Beilv;//目标gl坐标x y不变
		nDestPontY = (nRolePoint.y+(currentPoint.y-centerPoint.y)*_Beilv/2.0f);
	}
	else if (nVer==90)
	{//正上
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = (nRolePoint.y+(currentPoint.y-centerPoint.y)*_Beilv/2.0f);
	}
	else if (nVer>90 && nVer<180)
	{//左上
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*_Beilv;//目标gl坐标x y不变
		nDestPontY = (nRolePoint.y+(currentPoint.y-centerPoint.y)*_Beilv/2.0f);
	}
	else if (nVer==180)
	{//正左
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*_Beilv;//目标gl坐标x y不变
		nDestPontY = nRolePoint.y/2.0f;
	}
	else if (nVer>180 && nVer<270)
	{//左下
		nDestPontX = nRolePoint.x-(centerPoint.x-currentPoint.x)*_Beilv;//目标gl坐标x y不变
		nDestPontY = (nRolePoint.y-(centerPoint.y-currentPoint.y)*_Beilv/2.0f);
	}
	else if (nVer==270)
	{//正下
		nDestPontX = nRolePoint.x;//目标gl坐标x y不变
		nDestPontY = (nRolePoint.y-(centerPoint.y-currentPoint.y)*_Beilv/2.0f);
	}
	else if (nVer>270 && nVer<360)
	{//右下
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*_Beilv;//
		nDestPontY = (nRolePoint.y-(centerPoint.y-currentPoint.y)*_Beilv/2.0f);
	}
	else if (nVer==360)
	{//正右
		nDestPontX = nRolePoint.x+(currentPoint.x-centerPoint.x)*_Beilv;//
		nDestPontY = nRolePoint.y/2.0f;
	}
	isRun  = false;
	moveEndPoint.x = nDestPontX;
	moveEndPoint.y = nDestPontY+40;
	if (_useSkillModel==1) //如果不是自动 才执行
	{
		g_GameWorld->setAttackSprPosition(moveEndPoint);
	}
	else if (_useSkillModel==2) //如果不是自动 才执行
	{
		g_GameWorld->setAttackSprPosition(moveEndPoint);
	}

	//int nX = nDestPontX;
	//int nY = nDestPontY;
	//int nZ = 0;

	//SubWorld[0].GetMpsByLocalPosition(nX, nY, nZ);  //将屏幕坐标 换成 转成像素坐标
	//g_pCoreShell->setNpcDir(nX,nY);
	//g_pCoreShell->GotoWhere(nDestPontX,nDestPontY,0); //走向鼠标坐标点
	
}

void KuiMyMenu::onTouchEnded(CCTouch* touch, CCEvent* event)
{
    CCLOG("KuiMyMenu::onTouchEnded 391");
    //bgSprite->setVisible(true);
    
	if (g_GameWorld && g_pCoreShell && g_pCoreShell->getTradeState()) return;

	currentPoint = centerPoint;
	

	if(isFollowRole){
	
	   //setSpriteVisible(false);
	}
	isRun = true;
	//setSpriteVisible(false);
	setSpritePiont(ccp(visibleSize.width + offsetPos.x,-200.0f), Size(0,0));


	g_GameWorld->setAttackSprVisible(false);
	//this->Inactive();
	//ccMessageBox_new("移动结束","移动结束");
	
	/*CC_UNUSED_PARAM(touch);
	CC_UNUSED_PARAM(event);*/
    CCASSERT(_state == Menu::State::TRACKING_TOUCH, "[Menu ccTouchEnded] -- invalid state");

	if (_selectedItem)
	{
		if (isCheckBox)
		{//如果是使box
			if  (_selectedItem->GetTagbyKey()!="box")
				_selectedItem->unselected();
		}
		else
			_selectedItem->unselected();

		//m_pSelectedItem->activate();//执行回调函数
	}

	_state = Menu::State::WAITING;
	_selectedWithCamera = nullptr;

	//手动控制开始攻击
	if (_useSkillModel==1) //dieu huong danh 1 lan
	{
		g_GameWorld->customSkillAttack(_CurSkillId,moveEndPoint.x, visibleSize.height-moveEndPoint.y+40);	
		_Beilv=0;
		_BackAttackRadius=0;
		_useSkillModel=0;
		_CurSkillId=0;
		//CCLOG("KuiMyMenu:: _useSkillModel==1");
	}
	else if (_useSkillModel==2) //dieu huong danh lien tuc
	{
		_Beilv=0;
		_BackAttackRadius=0;
		_useSkillModel=0;
		_CurSkillId=0;
	}
	else if (_useSkillModel==3) //dieu huong danh 1 lan
	{
		g_GameWorld->customSkillAttack(_CurSkillId,moveEndPoint.x, visibleSize.height-moveEndPoint.y+40);	
		_Beilv=0;
		_BackAttackRadius=0;
		_useSkillModel=0;
		_CurSkillId=0;
	}	
    //jsSprite->setVisible(true);
	setSpriteVisible(false);
}

void KuiMyMenu::updateMode(float dt)
{
	if (_useSkillModel==2) //dieu huong danh lien tuc
	{
		g_GameWorld->customSkillAttack(_CurSkillId,moveEndPoint.x, visibleSize.height-moveEndPoint.y+40);	
	}
	else if (_useSkillModel==3) //dieu huong danh lien tuc
	{
		g_GameWorld->customSkillAttack(_CurSkillId,moveEndPoint.x, visibleSize.height-moveEndPoint.y+40);	
	}	
}

void KuiMyMenu::onTouchCancelled(CCTouch *touch, CCEvent* event)
{
	/*CC_UNUSED_PARAM(touch);
	CC_UNUSED_PARAM(event);*/

	CCASSERT(_state == Menu::State::TRACKING_TOUCH, "[Menu ccTouchCancelled] -- invalid state");

	this->retain();
	if (_selectedItem)
	{
		_selectedItem->unselected();
	}
	_state = Menu::State::WAITING;
	this->release();
    jsSprite->setVisible(true);
    rdSprite->setVisible(true);
}


void  KuiMyMenu::setSpriteOpacity(int ver)
{
	if (bgSprite && bgSprite->getOpacity()!= ver)
		bgSprite->setOpacity(ver);
	/*if (jsSprite && jsSprite->getOpacity() != ver)
		jsSprite->setOpacity(ver);*/
}

void  KuiMyMenu::setSpriteVisible(bool ver)
{
	if (bgSprite)
		bgSprite->setVisible(ver);
	if (jsSprite)
		jsSprite->setVisible(ver);
	if (rdSprite)
		rdSprite->setVisible(ver);

}

void  KuiMyMenu::setDialogPosition(Vec2 _pos)
{
	if (this)
	{
		this->setPosition(_pos);
		offsetPos = _pos;
	}
}

void  KuiMyMenu::setSpriteOrder(int ver)
{
	if  (ver<=0)
	{
		if (bgSprite)
			bgSprite->setZOrder(0);
		if (jsSprite)
			jsSprite->setZOrder(0);
	}
	else
	{
		if (bgSprite)
			bgSprite->setZOrder(ver);
		if (jsSprite)
			jsSprite->setZOrder(ver);
	}
}
 
void  KuiMyMenu::setSpritePiont(CCPoint aPoint, Size offsetSize)
{
	this->Active();
	centerPoint  = ccpSub(aPoint, offsetSize/2);
	currentPoint = ccpSub(aPoint, offsetSize / 2);// centerPoint;              //移动后当前的坐标
	if (bgSprite)
		bgSprite->setPosition(aPoint);   //背景spr
	if (jsSprite)
		jsSprite->setPosition(currentPoint);   //中心spr
}

int KuiMyMenu::GetModelSkillByID(int skillID)
{
	if (!g_GameWorld) return 0;

	auto* auxiliaryData = ((KgameWorldVN*)g_GameWorld)->GetAuxiliaryData();
	if (!auxiliaryData) return 0;

	for (int s = 0; s < MAX_FUZHUSKILL_COUNT; s++) 
	{
		if (auxiliaryData[s].m_skillidx == skillID)
		{	
			return auxiliaryData[s].m_nModelSkill;
		}
	}
	return 0;
}


