//-----------------------------------
//  Created by 横刀向天笑 QQ:25557432
//-----------------------------------

#ifndef __KuiCometoMap__
#define __KuiCometoMap__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "../gameui/KuiShowSprite.h"

#include "../engine/LinkStruct.h"
#include "../gamecore/GameDataDef.h"

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
//#define FIGHT_SKILL_COUNT_PER_PAGE	25
//#define ITEM_CELL_SIZE	28   //每个格子的高度和宽度
#define _MAPMAX_COUNT 20
#define MAX_SELFINFO_ITEMNAME 5
#define MAX_RANK_MESSAGE_LENGTH 128
//发送获取信息请求以后，得不到响应的超时时间
#define GET_RANK_TIME_OUT 10000

enum BTN_PAGE_COUNT
{
	COUNT_PAGE_SHOUYI=1,
	COUNT_PAGE_MOVEMAP,
	COUNT_PAGE_TITLE,
	COUNT_PAGE_PAIMING,
	COUNT_PAGE_ZHANBAO,
};

enum selfInfoObj
{
	PkPlayer,
	NpcKill,
	MaxKill,
	GetItem,
	GetFlag,
};


struct KRankIndexNode : public KRankIndex
{
	char szMsg[MAX_RANK_MESSAGE_LENGTH];
	int  nMsgLen;
	char szUnit[16];
	int  nNode;
	int  nCount;
	int  nIndex;
	KRankIndexNode *next;
	KRankIndexNode *previous;
};

struct KRankNode : public KRankMessage
{
	KRankNode* next;
	KRankNode* previous;
};

class KuiCometoMap:public CCLayer{
public: 
	KuiCometoMap();
	~KuiCometoMap();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(KuiCometoMap);

	static KuiCometoMap * create(CCObject * callbackListener,SEL_CallFuncN callfun);

	//增加技能图标
	virtual void addDialogData();
	virtual void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	//新的排名数据来了
	/*static */void   NewRankArrive(unsigned int uParam, KRankMessage *pRankData);
	//新的索引数据来了
	/*static*/ void   NewIndexArrive(unsigned int uParam, struct KRankIndex *pIndex,bool command=false);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
protected:
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);

	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	void closeShowPad(CCNode *pNode);
	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void movemapCallBack(CCObject* menuItem);
	//上层对象
	CCObject * m_callbackListener;

	void UpdateData();
	//回调函数
	SEL_CallFuncN m_callfun;

	void touchPageBtnEvent(CCObject *pSender, TouchEventType type);
	void touchAwardBtnEvent(CCObject *pSender, TouchEventType type);
	void setBtnTouchEnble(int index,bool enble);
	//对话框背景大小
	CCPoint m_origin;
	CCPoint m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	//对话框背景精灵
	CCSprite * m_bgSprite;
	CCSprite *ParentNode_ItemEx;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);

	POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	int  m_MaxCount;
	int  m_MapCount;
	LabelTTF *m_recommend[_MAPMAX_COUNT];
	LabelTTF *m_TimeInfo;;
	Layer *m_pMainLayer;
	Layout  *m_pWidget;

	Button* btnPageBox_1;//分页按钮
	Button* btnPageBox_2;
	Button* btnPageBox_3;
	Button* btnPageBox_4;
	Button* btnPageBox_5;
    Button* btnPageBox_6;

	Layer * _PageLayer_1;//分页面板
	Layer * _PageLayer_2;
	Layer * _PageLayer_3;
	Layer * _PageLayer_4;
	Layer * _PageLayer_5;

	Button* m_AwardButton_yl;//银两/经验
	Button* m_AwardButton_fs;//声望/福缘
	Button* m_AwardButton_jb;//金币
	Button* m_AwardButton_jf;//积分

	CCSprite * m_timeProcessSprite;
	KuiShowSprite * nShowLayer;

	int _nCurTime; //(单位：分钟)
	int _nMoneyExpTime; //经验和银两 0
	int _nFuYuanTime;   //福缘和声望 1
	int _nJiFenTime;    //积分       3
	int _nJinBiTime;    //金币       2
	
	int _curPage;

	int m_nLeft_Right;

	char m_szFaction[3][32];

	LabelTTF* m_BattleWarTxt;//活动名称
	LabelTTF* m_WinConditionVal;
	LabelTTF* m_ProportionVal;
	LabelTTF* m_LeftTimeVal;
	LabelTTF* m_SelfInfoObj[MAX_SELFINFO_ITEMNAME];
	LabelTTF* m_SelfInfoGrade[MAX_SELFINFO_ITEMNAME];

	LabelTTF* m_SelfCurGradeVal;
	LabelTTF* m_SelfCurDeathVal;
	LabelTTF* m_SelfCurMaxKillVal;

	LabelTTF*m_TopTenPlayFaction[MISSION_STATNUM];
	LabelTTF*m_TopTenPlayNameTxt[MISSION_STATNUM];

	LabelTTF*m_TopTenGradeVal[MISSION_STATNUM];
	LabelTTF*m_TopTenKillNpcVal[MISSION_STATNUM];
	LabelTTF*m_TopTenPkPlayerVal[MISSION_STATNUM];

	LabelTTF*m_TopTenMaxKillVal[MISSION_STATNUM];
	LabelTTF*m_TopTenGetItemVal[MISSION_STATNUM];

	LabelTTF*m_TopTenGetFlagVal[MISSION_STATNUM];
	LabelTTF*m_TopTenDeathVal[MISSION_STATNUM];

	BOOL   LoadRankIni(KIniFile *Ini, int nID); //从INI中载入排名数据

	void   SendGetRankToCore(int nID);          //向Core发送获取排名数据的请求
	void   UpdateRankData(int nID);             //更新指定排名的数据
	void   setBtnTouchEnabled(ListView*listView,bool mEnabled);

	void selectedMainListItemEvent(CCObject* pSender, ListViewEventType type, Touch*pTouch);
	void selectedMsgListItemEvent(CCObject* pSender, ListViewEventType type, Touch*pTouch);

	void selectedListItemEvent_HuoDOng(CCObject* pSender, ListViewEventType type,Touch*pTouch);

	ListView* m_RankListView;
	ListView* m_IndexListView_HuoDong;  //m_IndexList


	ListView* m_IndexListView;  //m_IndexList

	/*static */KIniFile           m_IndexIDIni;
	/*static */KLinkStruct<KRankIndexNode> m_IndexData; //所有索引数据的链表
	/*static */KLinkStruct<KRankNode> m_RankData;       //一项排名数据的链表

	void   ArrangeDefaultData();                //安排默认数据的显示
	void   removeitems();

	/*static */BOOL               m_bIsIndexDataChange;//索引数据改变了吗？
	/*static */BOOL               m_bIsRankDataChange; //排名数据改变了吗？
	KRankIndexNode     *m_pCurrentIndexNode;    //当前正在显示的排名的索引

	CCSize                    btnNewSize;
	CCSize                    btnCurSize;
	int						  m_nLastIndex;
	unsigned int             *m_pLastGettimes;
	unsigned int              m_uLastGetIndexTime;
	unsigned int              m_uLastGetRankTime;

	void   ConstructIndexView();                //把Index的数据(m_data)构造进去m_indexList里面，以显示出来
	virtual void   ConstructRankView();                 //把Rank的排名数据构造进去m_RankList里面，以显示出来

	/*static *//*void   StoreTempData();*/                             //把索引和排名记录进临时文件
	/*static */void   StoreTempIni();                               //把索引和排名记录进临时文件
	/*static */void   StoreNewDataToTempFile(unsigned int uParam,  //把新收到的排名资料存到临时文件
		                                 KRankMessage *pInData);
	/*static */void   StoreNewIndexToTempFile(unsigned int uParam,  //把新收到的索引资料存到临时文件
		                                 KRankIndex *pInData);
	
	/*static */void   AddRank(unsigned int uParam, KRankMessage *pRankData);
	/*static */void   AddIndex(unsigned int uParam, struct KRankIndex *pIndex,bool command=false);

	/*static */int    AttachTempFile();                            //检测临时文件是否存在，不存在则创建
	/*static */void   RemoveTempFile();                            //删除临时文件
	int TDrawOutString(char *szBuf, int nBufLen, int nLineLen, int nFontSize);
	void  onDraw(const Mat4 &transform, uint32_t flags/*,Texture2D *Texture, const Rect& rect*/);
	int   __nSelIndex;
	int   m_nLineLen;           //计算出来的行长度
	unsigned int nBakChickTime;
	bool m_bScrolling;
	CCPoint m_lastPoint;
	CustomCommand _customCommand;
};

#endif /* defined(__MyGame__PopLayer__) */
