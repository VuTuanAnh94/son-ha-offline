#ifndef __KuiWenGamgItem__
#define __KuiWenGamgItem__


#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
#define MAX_ITEM_COUNT  60
#define MAX_GIVE_COUNT  24
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
//#define FIGHT_SKILL_COUNT_PER_PAGE	25
//#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度

class KuiWenGamgItem :public CCLayer {
public:
	KuiWenGamgItem();
	~KuiWenGamgItem();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiWenGamgItem);

	static KuiWenGamgItem * create(CCObject * callbackListener, SEL_CallFuncN callfun);
	//char* pszTitle, char* pszInitString,const int nNum,const char* pszCallback,const char* pszError
	//void    setRegisterWithTouchDispatcher(int ver);
	void	UpdateCurComItem(KUiObjAtRegion* pItem, int bAdd);
	bool	getPadCondition(int nIndex);
	virtual void update(float delta);
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
private:
	//图标
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener, SEL_CallFuncN callfun);

	//重写触摸注册函数，重新给定触摸级别
	//

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	void  closeItemPadCallback(CCNode *pNode);
	void  btnCallBackFunc_quxia(CCObject * pSender);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;

	typedef std::unordered_map<std::string, KUiItemdObject> _ItemData;                     //SkillId,Echance
	_ItemData m_ItemData;

	//typedef std::map<std::string,KUiItemdObject> _giveItemData;                 //SkillId,Echance
	//_giveItemData m_giveItemData;

	bool  m_nIstrue;
	int   AddObject(KUiDraggedObject* pObject, int nIndex, Layer * _PageLayer);
	int   AddObject_UpData(KUiDraggedObject* pObject, int nIndex, Layer * _PageLayer);
	int   AddObject_Alts(KUiDraggedObject* pObject, int nIndex, Layer * _PageLayer);
	void  layerCallBakc(CCNode *pNode);
	void  changePage();
	CCPoint m_origin, m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	CCSprite *ParentNode_ItemEx;

	CCRect getRectItem(CCNode* pNode);

	std::string nstrCurSelItemKey;
	bool m_descPadIsOpen;
	unsigned int nBakChickTime;
	void touchPageBtnEvent(CCObject *pSender, TouchEventType type);

	void touchOperatioEvent(CCObject *pSender, TouchEventType type);

	void setBtnTouchEnble(int index, bool enble);
	int  _curPage;
	int  _curPartPage;
	Layer *m_pMainLayer;
	Layer * _PageLayer_1;//分页面板
	Layer * _PageLayer_2;
	Layer * _PageLayer_3;
	Layer * _PageLayer_4;
	Layer * _PageLayer_5;

	Button* btnPageBox_1;//分页按钮
	Button* btnPageBox_2;
	Button* btnPageBox_3;
	Button* btnPageBox_4;
	Button* btnPageBox_5;

	bool m_bScrolling;
	CCPoint m_lastPoint;
	ItemCounmd  nItemCom;
	//unsigned int nDownTime;
	Button* custom_button;
	KIniFile _descIni;
	LabelTTF* pDesclabel;
	char nMsgInfo[512];
	CCMenu *operatio_Menu;
	void menuTanCallback(CCObject* pSender);

	LabelTTF* plabel_Box1;
	LabelTTF* plabel_Box2;
	LabelTTF* plabel_Box3;
	CCSize nTempSize;
	//提取
	Label* plabel_blue_Box_t;
	Label* plabel_x_Box_t; //玄晶
	Label* plabel_k_Box_t; //属性原矿
	Label* plabel_c_Box_t; //多容器材料

						   //打造
	Label* plabel_blue_Box_d;
	Label* plabel_x_Box_d; //玄晶

						   //镶嵌
	Label* plabel_blue_Box_x;
	Label* plabel_x_Box_x; //玄晶
	Label* plabel_k_Box_x; //属性原矿
	Label* plabel_c_Box_x; //多容器材料

						   //图谱
	Label* plabel_x_Box_tp; //玄晶
	Label* plabel_t_Box_tp; //图谱
	Label* plabel_c_Box_tp; //多容器材料
	Label* plabel_item_Box_1;
	Label* plabel_item_Box_2;
	Label* plabel_item_Box_3;
	Label* plabel_item_Box_4;
	Label* plabel_item_Box_5;
	Label* plabel_item_Box_6;
};

#endif /* defined(__MyGame__PopLayer__) */