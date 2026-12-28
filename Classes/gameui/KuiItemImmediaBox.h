
#ifndef __KuiItemImmediaBox__
#define __KuiItemImmediaBox__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"

//快捷物品描绘 
class _KImmediaItem
{
public:
	int m_nIndex;
	int m_uid;
	_KImmediaItem() :m_nIndex(-1){} //, m_TextColor(0xFFFFFF00)
};

USING_NS_CC;
USING_NS_CC_EXT;

#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度

class KuiItemImmediaBox:public CCLayer{
public: 
	KuiItemImmediaBox();
	~KuiItemImmediaBox();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiItemImmediaBox);

	static KuiItemImmediaBox * create(CCObject * callbackListener,SEL_CallFuncN callfun);
	
	//virtual void update(float delta); 
	//virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;

	void    UpdateImmediaItem(int nIndex, unsigned int uGenre, unsigned int uId);
	void    setCanMove(bool ver){__isCanMove =ver;};
	void    setTouchBool(bool ver){nTouchBool=ver;};
	bool    getScrolling(){return m_bScrolling;};
	void    moveLayer(CCPoint n_location,CCPoint n_LocationInView);
	void    EndedLayer();
	//void    setRegisterWithTouchDispatcher(int nVer);
	bool    CheckImmediacyBox(int nGenre, int DetailType, int Part);
	int       getUseModel(){return m_useModel;};
	Vec2   getcurPosition();
	void     clearItemData();
protected:
	//增加技能图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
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
	CCPoint m_origin, m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	CCLayerColor *ParentNode_ItemEx;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);
	unsigned int nBakChickTime;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;
	bool nTouchBool;
	float offsetX;
	float offsetY;
	CCSprite *imidspr_bg1;
	CCSprite *imidspr_bg2;
	CCSprite *imidspr_bg3;
	CCMenu * menu;
	void mianYinCallback(CCObject* pSender);
	void mianQuCallback(CCObject* pSender);
	void TempUpdataImmediacy();

	void  HoldObject_(int nType,int nBoxIndex,int nItemidx,bool isAdd);
#define	IMMEDIA_ITEM_COUNT	9    //宏声明 技能框
	_KImmediaItem m_ImmediaItem[IMMEDIA_ITEM_COUNT];
	int m_ImmediaItemSelIndex;
	CCMenuItemImage *pyincItem;
	CCMenuItemImage *pquxiaItem;
	Point _bak_quxia_pos;
	int  m_useModel;
	CCTexture2D *pNormalTexture;  //锁住
	CCTexture2D *pDisabledTexture;//取下

	bool isHaveMove;
	//bool m_isClicked;
	//Node* m_doubleClick;
	//Node* m_selectedNode;
	//bool isMove;
	//void ClickCallback(float dt, Node* node);			//点击回调
};

#endif /* defined(__MyGame__PopLayer__) */