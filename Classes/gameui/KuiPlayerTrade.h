//-----------------------------------
//  Created by 2018.10 �ᵶ����Ц QQ:25557432
//-----------------------------------
#ifndef __KuiPlayerTrade__
#define __KuiPlayerTrade__
#define ITEM_CELL_SIZE	28   //ÿ�����ӵĸ߶ȺͿ��
#define MAX_ITEM_COUNT  60
#define MAX_TRADE_COUNT  32
#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/KuiEffect.h"
#include <map>
USING_NS_CC;
USING_NS_CC_EXT;

class KuiPlayerTrade:public CCLayer{
public:
	KuiPlayerTrade();
	~KuiPlayerTrade();
	//��ʼ��
	virtual bool init();
	//����
	CREATE_FUNC(KuiPlayerTrade);

	static KuiPlayerTrade * create(KUiPlayerItem* pOther,CCObject * callbackListener,SEL_CallFuncN callfun);
	//char* pszTitle, char* pszInitString,const int nNum,const char* pszCallback,const char* pszError

	void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);     //��������Ʒ�仯
	void	UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd);
	void	UpdateTarGiveItem(KUiObjAtRegion* pObj, int bAdd);
	void	UpdateTradeOperData();
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	void	__ClosePad();
	bool    isOpen;
protected:
	//���Ӽ���ͼ��
	void addDialogData();
	virtual void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//��������onTouchBegan������true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	void  closeItemPadCallback(CCNode *pNode);
	//�رյ�����
	void closePopLayer(CCObject * pSender);

	//ִ���ϲ����Ļص��������رյ�����
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc_fangzhi(CCObject * pSender);
	void btnCallBackFunc_quxia(CCObject * pSender);
	virtual void okCallBackFunc_(CCObject * pSender);
	void tradeCallBackFunc(CCObject * pSender);
	void zhengCallBackFunc(CCObject * pSender);

	//�ϲ����
	CCObject * m_callbackListener;

	//�ص�����
	SEL_CallFuncN m_callfun;
	//���˵İ���
	typedef std::unordered_map<std::string,KUiItemdObject> _ItemData;                             //SkillId,Echance
	_ItemData m_ItemData;
	//���˵���Ʒ��
	typedef std::unordered_map<unsigned int,KUiItemdObject> _giveItemData;                 //SkillId,Echance
	_giveItemData m_giveItemData;
	//�������Ʒ��
	typedef std::unordered_map<unsigned int,KUiItemdObject> _targiveItemData;
	_targiveItemData m_targiveItemData;
	
	bool  m_nIstrue;
	//int AddObject(KUiDraggedObject* pObject, int nCount);        //���˰����Ĳ���

	virtual int AddGiveObject(KUiDraggedObject* pObject, int nindex); //�Լ���� �ɲ���
	virtual int AddtarGiveObject(KUiDraggedObject* pObject, int nindex); //�Լ���� �ɲ���

	//void  UpdateItemData();
	//�Ի��򱳾���С
	CCPoint m_origin;
	CCSize  m_size;
	CCSize  winSize;

	CCSprite *ParentNode_ItemEx;

	CCNode *ParentNode_Item;
	CCNode *ParentNode_Give;
	CCNode *ParentNode_tarGive;

	CCMenuItemSprite * okConfirm;
	CCMenuItemSprite * tradeConfirm;

	CCRect getRectItem(KuiEffect* pNode);
	CCRect getGiveItem(KuiEffect* pNode);
	CCRect gettarGiveItem(KuiEffect* pNode);
	void   OnAdjustedMoney();
	virtual void   OnModififyMoney();
	LabelTTF* pMoneyLabel;
	LabelTTF* ptradeInfo;
	LabelTTF* m_OtherMoney;

	ui::EditBox *m_SelfMoneyBox;

	POINT m_StartPos; //���ӿ�ʼ��ƫ�� ���ƫ�� ���Ͻ�(0,0)
	POINT m_StartPos_g; //���ӿ�ʼ��ƫ�� ���ƫ�� ���Ͻ�(0,0)
	POINT m_StartPos_t; //�Է���Ʒ��

	int inCurSelItemKey;
	bool m_descPadIsOpen;
	int m_itemNum,m_giveNum,m_nNeed,m_targiveNum;

	unsigned int nBakChickTime;
	int  m_nMoney;

	KUiPlayerItem m_OtherData;
	int	 m_bAdjustingMoney;
	int	 m_nTakewithMoney;
	int	 m_nSelfTradeMoney;
	bool __IsLock;//�Լ�ʱ������
	int bOtherLock;//�Է��Ƿ�����


	void    UpdateData();
	void    clearAllColor();
	int       m_nNumObjects;
	ListView *ItemlistView;
	void    selectedItemEvent(CCObject* pSender, ListViewEventType type, Touch*touch);
	virtual void    AddObject(KUiDraggedObject* pObject);
	//typedef std::unordered_map<std::string, KUiItemdObject> _ItemData;                 //SkillId,Echance
	//_ItemData m_ItemData;
	bool  getFreePosition(ReturnData_E *_data);
	void  freeAllPosition(bool clear = false);
	Size m_ItemSize;
	Vec2 touchBeginPos;
	std::string  nstrCurSelItemKey;
	void layerCallBakc(CCNode *pNode);
	CCRect getRect(KuiEffect* pNode);

};

#endif /* defined(__MyGame__PopLayer__) */