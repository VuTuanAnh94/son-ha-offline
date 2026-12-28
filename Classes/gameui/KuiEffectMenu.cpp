#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiEffectMenu.h"
//#include "KuiItem.h"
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
//#include "../gameui/KCheckbox.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiEffectMenu::KuiEffectMenu()
{
	isRun  = false;
	nRolePoint=ccp(0,0);
	nRoleIndex = 0;

	_useModel = UI_EffectUse_Auto;
	_itemSize= Size(0, 0);
	_picSize = Size(0, 0);
	actionManager=NULL;
	animation_Effect = NULL;
	_Effect_State = NULL;
}

KuiEffectMenu::~KuiEffectMenu()
{
  if (actionManager && _Effect_State)
	  actionManager->removeAllActionsFromTarget(_Effect_State);

  //this->unschedule(schedule_selector(KuiEffectMenu::onUpdateEffect_2));
}

//第二部：计算出两个向量之间的夹角
//因为求出的角度是以π为单位，所以这里要转换成以度为单位
float KuiEffectMenu::getAngleSigned()
{
 //   float rad = getRad(centerPoint,currentPoint);
	//return 180.f/3.141592654*rad;
	return 0;
}

float KuiEffectMenu::getRad(CCPoint p1,CCPoint p2)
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


KuiEffectMenu * KuiEffectMenu::create(CCMenuItem* item, ...)
{
	va_list args;
	va_start(args,item);
	KuiEffectMenu *pRet = new KuiEffectMenu();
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
		pRet->actionManager = CCDirector::sharedDirector()->getActionManager();
		pRet->isRun = true;
		return pRet;
	}
	va_end(args);
	CC_SAFE_DELETE(pRet);
	return NULL;
}

KuiEffectMenu* KuiEffectMenu::menuWithItem(CCMenuItem* item)
{
	return create(item, NULL);
}


bool KuiEffectMenu::onTouchBegan(CCTouch* touch, CCEvent* event)
{
	if (g_GameWorld && g_pCoreShell && g_pCoreShell->getTradeState()) return false;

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
		_itemSize = _selectedItem->getContentSize();

		//if (_useSkillModel==0) //如果是自动 才执行
		//	_selectedItem->activate();//执行回调函数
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

		CCPoint touchPoint = touch->getLocationInView();     //获取触摸的坐标
		touchPoint = CCDirector::sharedDirector()->convertToGL(touchPoint); //转换屏幕坐标

		//屏蔽底层触摸
		return true;
	}
	//穿透到底层
	return false;
}

void KuiEffectMenu::onTouchMoved(CCTouch* touch, CCEvent* event)
{
	if (g_GameWorld && g_pCoreShell && g_pCoreShell->getTradeState()) return;
	
	CC_UNUSED_PARAM(event);
	CCAssert(_state == Menu::State::TRACKING_TOUCH, "[Menu onTouchMoved] -- invalid state");

	CCPoint touchPoint = touch->getLocationInView();                     //屏幕坐标系 +x 向右 +ｙ向下

	touchPoint = CCDirector:: sharedDirector()->convertToGL(touchPoint); //转换成左下角gl起点坐标(0,0)
	
	//CCMenuItem *currentItem = this->itemForTouch(touch);
	MenuItem *currentItem = this->getItemForTouch(touch, _selectedWithCamera);

	if (currentItem != _selectedItem)
	{
		if (_selectedItem)//原来那个释放
			_selectedItem->unselected();

		_selectedItem = currentItem;

		if (_selectedItem)
			_selectedItem->selected();

		return;
	}
}

void KuiEffectMenu::onTouchEnded(CCTouch* touch, CCEvent* event)
{

	if (g_GameWorld && g_pCoreShell && g_pCoreShell->getTradeState()) return;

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
//弹起执行回调函数
		_selectedItem->activate();//执行回调函数
		//setSpriteVisible(true);
		setSpritePiont(_selectedItem->getPosition(), _selectedItem->getContentSize());
	}

	_state = Menu::State::WAITING;
	_selectedWithCamera = nullptr;
}

void KuiEffectMenu::onTouchCancelled(CCTouch *touch, CCEvent* event)
{

	CCASSERT(_state == Menu::State::TRACKING_TOUCH, "[Menu ccTouchCancelled] -- invalid state");

	this->retain();
	if (_selectedItem)
		_selectedItem->unselected();

	_state = Menu::State::WAITING;
	this->release();

}


void  KuiEffectMenu::setSpriteOpacity(int ver)
{

}

void  KuiEffectMenu::setSpriteVisible(bool ver)
{
	if (_Effect_State)
		_Effect_State->setVisible(ver);		
}
//整个层的位置
void  KuiEffectMenu::setDialogPosition(Vec2 _pos)
{
	if (this)
		this->setPosition(_pos);
}

void  KuiEffectMenu::setSpriteOrder(int ver)
{
	if  (ver<=0)
	{

	}
	else
	{

	}
}

void  KuiEffectMenu::setSpritePiont(CCPoint aPoint, Size offsetSize)
{
	Vec2 centerPoint = ccpSub(aPoint, offsetSize / 2);
	Vec2 currentPoint = ccpSub(aPoint, offsetSize / 2);// centerPoint;              //移动后当前的坐标
	
	if (_Effect_State)
		_Effect_State->setPosition(aPoint);   //背景spr
	//if (_Effect_State)
	//	_Effect_State->setPosition(currentPoint);   //中心spr
}

void    KuiEffectMenu::setEffect(char *picPath, int _farms, int kind)
{
	animation_Effect = CCAnimation::create();
	_Effect_State = CCSprite::create();
	_Effect_State->setVisible(false);
	this->addChild(_Effect_State);
	char nTempPath[128];
	int j,m_nWidth, m_nHeight,nFrams = 0;
	CCTexture2D *picCur = NULL;
	switch (kind)
	{
		case UI_EffectPic_Pak_Jpg://包中的 JPG
		{
			for (j = 0; j < _farms; j++)
			{	
				t_sprintf(nTempPath, "%s_%d.jpg", picPath, j);
				g_StrLower(nTempPath);
				picCur = _getinidata.getpicPath(nTempPath,TYPE_CONVER_ALL);  //把纹理加载到内存
				if (picCur)
				{
					unsigned long nFielpahtdwid = g_FileName2Id(nTempPath);
					char nkeystr[64];
					t_sprintf(nkeystr, "%u-%d", nFielpahtdwid, 0);
					animation_Effect->addSpriteFrameWithsStrKey(nkeystr);
				}						
			}
		}
		break;
		case UI_EffectPic_Pak_Png://包中的 png
		{
			for (j = 0; j < _farms; j++)
			{
				t_sprintf(nTempPath, "%s_%d.png", picPath, j);
				g_StrLower(nTempPath);
				picCur = _getinidata.getpicPath(nTempPath,TYPE_CONVER_ALL);  //把纹理加载到内存
				if (picCur)
				{
					unsigned long nFielpahtdwid = g_FileName2Id(nTempPath);
					char nkeystr[64];
					t_sprintf(nkeystr, "%u-%d", nFielpahtdwid,0);
					animation_Effect->addSpriteFrameWithsStrKey(nkeystr);
				}
			}
		}
		break;
		case UI_EffectPic_Pak_Spr:      //包中 SPR
		{
			g_StrLower(picPath);
			picCur = _getinidata.findinidata_new(picPath, 0, &m_nWidth, &m_nHeight, &nFrams,TYPE_CONVER_ALL);
			if (picCur)
			{
				unsigned long nFielpahtdwid = g_FileName2Id(picPath);
				for ( j = 0; j< nFrams;j++)
				{
					char nkeystr[64];
					t_sprintf(nkeystr, "%u-%d", nFielpahtdwid,j);
					animation_Effect->addSpriteFrameWithsStrKey(nkeystr);//往这个动画增加纹理帧
				}
			}
		}
		break;
		default:
		{//默认资源 png
			for ( j = 0; j < _farms; j++)
			{
				t_sprintf(nTempPath, "%s_%d.png", picPath, j);
				animation_Effect->addSpriteFrameWithFileName(nTempPath);
			}
		}
		break;
	}

	animation_Effect->setDelayPerUnit(0.05f);
	animation_Effect->setLoops(-1);
	animation_Effect->setRestoreOriginalFrame(TRUE);
	animation_Effect->retain();

	if (_Effect_State && animation_Effect)
		_Effect_State->runAction(CCSequence::create(CCAnimate::create(animation_Effect), NULL/*CCCallFunc::create(this, callfunc_selector(KgameWorld::attackFinish))*/, NULL));

	//启动一个计时器 来更新
	//this->schedule(schedule_selector(KuiEffectMenu::onUpdateEffect_2), 0.0f);
	//this->schedule(schedule_selector(KuiEffectMenu::onUpdateEffect_2));
}

void KuiEffectMenu::onUpdateEffect_2(float dt)
{

}

void KuiEffectMenu::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	if (!isRun || !g_pCoreShell) return;

	switch (_useModel)
	{
		case UI_EffectUse_Auto:
		{//挂机动画显示
			if (g_pCoreShell->GetAutoplayid() && _Effect_State)
			{
				/*if (_selectedItem)
					_selectedItem->selected();*/

				if (!_Effect_State->isVisible())
				  _Effect_State->setVisible(true);
			}		
			else
			{
				if (_Effect_State)
				{
					/*if (_selectedItem)
						_selectedItem->unselected();*/

					if (_Effect_State->isVisible())
						_Effect_State->setVisible(false);
				}
			}

		}
		break;
		case UI_EffectUse_Skill:
		{

		}
		break;
		default:
			break;
	}
}