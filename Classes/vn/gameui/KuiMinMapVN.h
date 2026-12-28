//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------
#ifndef __KuiMinMapVN__
#define __KuiMinMapVN__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

#include "../../gamescene/AutoPathFinder.h"
#include "../../network/Thread.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;


#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	#include "gameui/Kuiplayerfun.h"
#elif (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
	#include "Kuiplayerfun.h"
#endif
 
 
#define POINT_MAX_COUNT	100

class KuiMinMapVN:public CCLayer/*, protected CThread*/ {
public: 
	KuiMinMapVN();
	~KuiMinMapVN();
	//初始化
	virtual bool init();

	///using CThread::Start;

	//创建
	CREATE_FUNC(KuiMinMapVN);

	static KuiMinMapVN * create(unsigned int n_mapInDex,CCObject * callbackListener,SEL_CallFuncN callfun);
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	
//	void   setRegisterWithTouchDispatcher(int nVer);
	bool   isOpen;
	void   setTouchBool(bool ver){nTouchBool=ver;};
	bool   getScrolling(){return m_bScrolling;};
	void   moveLayer(CCPoint n_location,CCPoint n_LocationInView);
	void   EndedLayer();

	void    setMapNameAndPoint(char *nMapNmae,char *nPoint);
	void    upDataMap(int nRoleMpsX,int nRoleMpsY,int nMapidx,unsigned int nFielpahtdwid);
	//void    draw_(int nNpcIdx);
	void    setIsShow(bool ver) {isShow = ver;};
	//virtual bool Run();
	void    setMaxNode(Node *curNode) {
		_maxMapNode = curNode;
	}
	void     setMpsPos(float x, float y);

	Vec2   getcurPosition();

	SpriteBatchNode * getBatchNode() {
		return pointBatchNode;
	};
protected:
	
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	void  onRead(const Mat4 &transform, uint32_t flags/*,Texture2D *Texture, const Rect& rect*/);
	void  setInRect_temp(const Mat4 &transform, uint32_t flags, Texture2D *Texture, const Rect& rect);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	Node *ParentNode_Team;

	CCRect getRect(CCNode* pNode,int i);

	//CCAction* red;
	

	//Layer *m_pLayer;
	//ui::EditBox *pstrEditBox_d;

	CCSize bgSize;
	CCSize nTextureSize;
	CCSprite *nMapPicSpr;
	bool m_bScrolling;
    float nRoleDisX;
    float nRoleDisY;
	CCPoint m_lastPoint;
	CCClippingNode *clipper;
	//CCSprite *nPartNode;
	CCSprite *BtnFlag;
	CCSprite *content_Map;
	unsigned int __loopTime;
	//CCLabelBMFont *pPointLabel;

	CCLabelBMFont *pMainPointLabel;
	Label    *pMapNameLabel;
	Label    *ptestLabel;
	bool  nTouchBool;
	unsigned int   nmapInDex;
	unsigned int   nDownTime;
	bool     isShow;
	CustomCommand _customCommand/*[POINT_MAX_COUNT]*/;
	//int    msgCount;
	bool IsSpr;
	float nTempOffSetX;
	float nTempOffSetY;
	Image *_mapImageInfo;
	Node *_maxMapNode;
	SpriteBatchNode  *pointBatchNode;
	DrawNode* _npcDrawNode;
};

#endif /* defined(__KuiMinMapVN__) */


class KUILoadingScreen : public CCLayerColor {
public:
    CCSprite* bgSprite;
    Label* m_pLabelLoading;
    Label* m_pLabelPercent;
    CCSprite* m_pLoadBarStart;
    CCProgressTimer* m_pLoadBarEnd;

    float m_nAllLoadResources;
    float m_nLoadedResources;

    virtual bool init() {
        if (!CCLayerColor::initWithColor(ccc4(0,0,0,200))) return false;

        CCSize winsize = CCDirector::sharedDirector()->getWinSize();
        CCPoint origin = CCDirector::sharedDirector()->getVisibleOrigin();

        // background
        bgSprite = CCSprite::create("transence.png");
        bgSprite->setPosition(ccp(winsize.width/2 + origin.x, winsize.height/2 + origin.y));
        float spx = bgSprite->getTextureRect().getMaxX();
        float spy = bgSprite->getTextureRect().getMaxY();
        bgSprite->setScaleX(winsize.width/spx);
        bgSprite->setScaleY(winsize.height/spy);
        this->addChild(bgSprite);

        // animation (tùy bạn có muốn lặp hay không)
        CCAnimation* animation = CCAnimation::create();
        for (int i=0; i<5; i++) {
            animation->addSpriteFrameWithFileName("transence.png");
        }
        animation->setDelayPerUnit(0.20f);
        animation->setLoops(1);
        animation->setRestoreOriginalFrame(true);
        CCAnimate *animate = CCAnimate::create(animation);
        bgSprite->runAction(animate);

        // Label status
        m_pLabelLoading = Label::create("Đang giải phóng...", "Arial", 20);
        m_pLabelPercent = Label::create("0%", "Arial", 20);
        m_pLabelLoading->setPosition(ccp(winsize.width/2, winsize.height/4 - 70));
        m_pLabelPercent->setPosition(ccp(winsize.width/2 + 100, winsize.height/4 - 70));
        this->addChild(m_pLabelLoading, 1);
        this->addChild(m_pLabelPercent, 1);

        // thanh load nền
        m_pLoadBarStart = CCSprite::create("loadingStart.png");
        m_pLoadBarStart->setPosition(ccp(winsize.width/2, winsize.height/4 - 50));
        float sx = m_pLoadBarStart->getTextureRect().getMaxX();
        m_pLoadBarStart->setScaleY(2.0f);
        m_pLoadBarStart->setScaleX(winsize.width/sx);
        this->addChild(m_pLoadBarStart);

        // thanh progress
        CCSprite* m_pLoadEndSpr = CCSprite::create("loadingEnd.png");
        sx = m_pLoadEndSpr->getTextureRect().getMaxX();
        m_pLoadBarEnd = CCProgressTimer::create(m_pLoadEndSpr);
        m_pLoadBarEnd->setPercentage(0.0f);
        m_pLoadBarEnd->setPosition(m_pLoadBarStart->getPosition());
        m_pLoadBarEnd->setType(kCCProgressTimerTypeBar);
        m_pLoadBarEnd->setBarChangeRate(ccp(1, 0));
        m_pLoadBarEnd->setMidpoint(ccp(0, 0));
        m_pLoadBarEnd->setScaleX(winsize.width/sx);
        m_pLoadBarEnd->setScaleY(2.0f);
        this->addChild(m_pLoadBarEnd);

        m_nAllLoadResources = 100; // giả sử 100 bước
        m_nLoadedResources  = 0;

        return true;
    }

    void setStatus(const char* text) {
        m_pLabelLoading->setString(text);
    }

    void setPercent(float percent) {
        char buf[16];
        sprintf(buf, "%.0f%%", percent);
        m_pLabelPercent->setString(buf);
        m_pLoadBarEnd->setPercentage(percent);
    }

    void stepLoading(float step = 5.0f) {
        m_nLoadedResources += step;
        if (m_nLoadedResources > m_nAllLoadResources)
            m_nLoadedResources = m_nAllLoadResources;
        float percent = (m_nLoadedResources / m_nAllLoadResources) * 100.0f;
        setPercent(percent);
    }

    CREATE_FUNC(KUILoadingScreen);
};

