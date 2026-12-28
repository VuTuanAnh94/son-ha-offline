//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432 tuanln
//-----------------------------------
#ifndef __KuiRoleState__
#define __KuiRoleState__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/KuiEffect.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
//#define FIGHT_SKILL_COUNT_PER_PAGE	25
#define ITEM_CELL_SIZE	27   //每个格子的高度和宽度
#define R_ITEM_COUNT   15

#define	MAX_MERIDIAN_PIONT_DAN 8
#define	MAX_MERIDIAN_PIONT_OTHER 16

class KuiRoleState:public CCLayer{
public: 
	
	struct MeridianItem
	{
		CCMenuItemImage *nPointItem;
		CCMenuItemFont  *nFontItem;
		MeridianItem() {nPointItem = NULL;nFontItem=NULL;};
	};

	enum BTN_PAGE_KIND
	{
		PAGE_KIND_SHUXING=1, //属性
		PAGE_KIND_ZHUANGBEI,//装备
		PAGE_KIND_JINGMAI,      //经脉
		PAGE_KIND_TITILE,          //称号
		PAGE_KIND_COUNT,
	};
	//Meridian
	enum BTN_MERIDIAN_KIND
	{
		MERIDIAN_KIND_DANTIAN=0, 
		MERIDIAN_KIND_DUMAI, 
		MERIDIAN_KIND_RENMAI,
		MERIDIAN_KIND_CHONGMAI,
		MERIDIAN_KIND_DAIMAI,
		MERIDIAN_KIND_YINWEIMAI,
		MERIDIAN_KIND_YANGWEIMAI,
		MERIDIAN_KIND_YINQIAOMAI,
		MERIDIAN_KIND_YANGQIAOMAI,
	};

	KuiRoleState();
	~KuiRoleState();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiRoleState);

	static KuiRoleState * create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
	void    setCanMove(bool ver){__isCanMove =ver;};
	void    setDialodPosition(CCPoint nDialogPositong);
protected:
	//增加技能图标
	virtual void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	virtual void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);

	void buttonEqCallBackFunc(CCObject * pSender);
	void buttonxiuCallBackFunc(CCObject * pSender);
	void addCallBackFunc(CCObject * pSender);
	void layerCallBakc(CCNode *pNode);

	//上层对象
	CCObject * m_callbackListener;
	KTabFile nVipInfo;
	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCPoint m_origin_bak; 
	//CCPoint diff;
	CCSize  m_size;
	CCSize winSize;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_Team;

	virtual CCRect getRect(KuiEffect* pNode);
	void closedescPadCallback(CCNode *pNode);

	LabelTTF* pRoleName;
	LabelTTF* pRoleTitle;
	LabelTTF* pRoleTitle_1;
	LabelTTF* pRoleVip;
	CCLabelBMFont* pFuYuan;
	CCLabelBMFont* pShenWang;
	CCLabelBMFont* proelLevel;
	LabelTTF* pPaiMing; //CCLabelBMFont* pPaiMing; fix by tuanln

	CCLabelBMFont* pLife;
	CCLabelBMFont* pMana;
	CCLabelBMFont* pTili;

	LabelTTF* pSex;
	CCLabelBMFont* pExp;
	CCLabelBMFont* pLeftAct;
	CCLabelBMFont* pRigthAct;

	CCLabelBMFont* pMingZhong;
	CCLabelBMFont* pShanBi;
	CCLabelBMFont* pRunSpeed;
	CCLabelBMFont* pActpeed;
	CCLabelBMFont* pMicCount;

	CCLabelBMFont* pLiLiang;
	CCLabelBMFont* pWauGong;
	CCLabelBMFont* pNeiGong;
	CCLabelBMFont* pShenFa;

	CCLabelBMFont* pPuFang;
	CCLabelBMFont* pBingFang;
	CCLabelBMFont* pLeiFang;
	CCLabelBMFont* pHuoFang;
	CCLabelBMFont* pDuFang;

	CCLabelBMFont* pLucky;
	CCLabelBMFont* pPk;

	LabelTTF* pZhuanSheng;
	LabelTTF* pZhuanShengLevel;

	ui::EditBox * liEditBox;
	ui::EditBox * waiEditBox;
	ui::EditBox * shenEditBox;
	ui::EditBox * neiEditBox;

	CCNode * ItemBoxNode;
	int  m_nMoney;
	int  m_nXu;
	int  m_nNumObjects;
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	void UpdateAllEquips();
	void UpdateEquip(KUiObjAtRegion* pEquip, int bAdd);
	virtual void addpicBox(int index,int nItemIndx,bool isAdd);
	bool m_descPadIsOpen;
	int  m_itemIndexBox[R_ITEM_COUNT];
	int  m_CurSelItemIndex;
	void UpdateBaseData();
	void BreatheUpdateInfo();
	virtual void BreathAttributeUpdate();
	int  __RemainPoint;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	//unsigned int nBakChickTime;
	bool __isCanMove;
	CCSprite * m_ExeProcessSprite;
	int _VipLevel;
	bool nIsOpenTxt;

	Label*pRoleVipPer;

	void touchPageBtnEvent(CCObject *pSender, TouchEventType type);

	void touchMeridianBtnEvent(CCObject *pSender, TouchEventType type);

	Button* btnPageBox_1;//分页按钮
	Button* btnPageBox_2;
	Button* btnPageBox_3;
	Button* btnPageBox_4;
	Button* btnPageBox_5;

	Layer * _PageLayer_1;//分页面板
	Layer * _PageLayer_2;
	Layer * _PageLayer_3;
	Layer * _PageLayer_4;
	Layer * _PageLayer_5;

	Layer *m_pMainLayer;
	Layout  *m_pWidget;
	int     _curPage;

	Layer *m_pBtnLayer_3;


	Button* btnMeridian; //气盈丹田
	Button* btnMeridian_0;//督脉
	Button* btnMeridian_1;//任脉
	Button* btnMeridian_2;//冲脉
	Button* btnMeridian_3;//带脉
	Button* btnMeridian_4;//阴维脉
	Button* btnMeridian_5;//阳维脉
	Button* btnMeridian_6;//阴跷脉
	Button* btnMeridian_7;//阳跷脉

    CCMenu * pcontrolMenu_DanTian;//丹田小黄点控制菜单
	CCMenu * pcontrolMenu_Meridian;  //督脉小黄点控制菜单
	CCMenu * pcontrolMenu_Meridian_Font;  //督脉小黄点控制菜单
	void pointCallback_dan(CCObject* pSender);
	void pointCallback_Meridian(CCObject* pSender);
	void pointCallback_Meridian_Font(CCObject* pSender);

	MeridianItem pPointItem_Dan[MAX_MERIDIAN_PIONT_DAN];
	MeridianItem pPointItem_Meridian[MAX_MERIDIAN_PIONT_OTHER];
	int     _curMeridianPage;

	Label* zhenYuanLabel; //真元
	Label* bingJiaLabel;  //兵甲

	int           mZhenYuan[17];         //真元
	int           mHuMaiDan[17];        //护脉丹
	int           mBingJia[17];             //兵甲

	void setPadTouchEnabled(bool ver);
	int  setMeridianLevelInfo(int type);
	void getPosText(int n);
	int             m_IsAllDone[10];
	int             m_IsUse[16];
	int             m_Count;
	KUiJinMaiDesc _curMeridian;
	unsigned int nDownTime;
	void ClearVal();
	void onRead(const Mat4 &transform, uint32_t flags/*,Texture2D *Texture, const Rect& rect*/);
	CustomCommand _customCommand;
	bool isOpenJinMai;

	bool isMove;
	void	UpdateItemOrDer(unsigned int itemIndex, unsigned int uGenre, int nIsLock);
	virtual void onTouchItem(CCTouch *pTouch);
	bool checkTouchItem(CCTouch *pTouch);
	bool _isTouchItem;
	Node *handNode;        // 手上的物品的节点
};

#endif /* defined(__MyGame__PopLayer__) */