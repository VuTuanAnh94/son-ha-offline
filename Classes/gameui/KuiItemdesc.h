
#ifndef __KuiItemdesc__
#define __KuiItemdesc__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/KuiBtnControl.h"
USING_NS_CC;
USING_NS_CC_EXT;

#define	BUY_SELL_SCALE_DE	1
class KuiItemdesc:public CCLayer{
public: 
	KuiItemdesc();
	~KuiItemdesc();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiItemdesc);

	static KuiItemdesc * create(KUiItemdObject nItemData,CCObject * callbackListener,SEL_CallFuncN callfun,int nShowKind,int nBtnKind=-1);
	static KuiItemdesc * create(int nshopIndex,KUiItemdObject nItemData,CCObject * callbackListener,SEL_CallFuncN callfun,int nBtnKind=-1);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	CCPoint getLayerPos();
	void       setLayerPos(Point _pos);
	void       setLayerPosY(float y);
	void       setLayerPosX(float x);
	Size       getLayerSize();
	float       getBak_x(){return bak_x;};
	bool       isOpen;
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
protected:
	//增加技能图标
	void addDialogData();
	void addshopdesc(int nshopIndex);
	
	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent *pEvent);
    void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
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
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCLayerColor  *ParentNode_Team;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);
	Label* ptitleLabel;//标题
	Label* potherLabel;//其他不要求颜色设置的
	//CCNode* pdescLabel;     //需要配置颜色的;
	Label*pdescLabel;
	Label*pdescLabel_1;
	Label*pdescLabel_2;
	Label *pHaveLabel;
	Label* pbaseLabel; //基本属性
	RichText* pdescRichText;
	//CCNode* prqLabel;     //需求属性
	//CCNode* pmagicLabel;    //魔法属性
	CCLayerColor * colorLayer;

	//int  m_ItemIndex;
	KUiItemdObject m_ItemData;
	//int  m_nMoney;
	//int  m_nXu;
	//int  m_nNumObjects;
	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	int   m_ShowKind;
	int   _BtnKind;

	Label *magicLabel[6];
	Label *ReqLabel[6];

	Label *goldSetLabel[10];

	CCSprite *IcoSor;
	float bak_x;
	void closeShowSpritePad(CCNode* pNode);

	CCSprite *picSprite;
	int   nFrams;
	int   _curFarms;
	int	  _nInterval;		        //帧间隔
	unsigned int _nFlipTime;		//当前帧切换出来的时间
	char picPath[128];
	int nBakChickTime;
	int m_nWidth,m_nHeight;
	CCTexture2D *FramText2D;
	SPRFRAMSINFO nSprInfo;
};

#endif /* defined(__MyGame__PopLayer__) */