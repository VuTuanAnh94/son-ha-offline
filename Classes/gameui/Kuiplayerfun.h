
#ifndef __Kuiplayerfun__
#define __Kuiplayerfun__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
#include "ui/CocosGUI.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;

enum  SelfChannel   //个人频道
{
	ch_Team = 0,
	ch_Faction,
	ch_Tong,
	ch_Screen,//附近聊天
	ch_Msgr,
	ch_GM
};

enum CHANNELRESOURCE
{
	CH_NEARBY,
	CH_TEAM,
	CH_WORLD,
	CH_FACTION,
	CH_TONG,
	CH_SYSTEM,
	CH_CITY,
	CH_MSGR,
	CH_CHATROOM,
};

enum LISTAG_CHAT
{
	CH_ALL_LIST=1,
	CH_FUJING_LIST,
	CH_SHIJIE_LIST,
	CH_CHENGSHI_LIST,
	CH_DUIWU_LIST,
	CH_SILIAO_LIST,
	CH_BANGPAI_LIST,
	CH_FACTION_LIST,
	CH_TONGZHI_LIST,
	CH_COUNT_LIST,
};

#define MAX_CHANNELRESOURCE 8  //频道总数量

#define MAX_COLOR_COUNT 9

struct KChannelResourceInfo
{
	char cTitle[32];
	char cShortTitle[MAX_CHANNELRESOURCE][32];
	KRColor uTextColor;
	KRColor uTextBorderColor;
	WORD nMenuPicIndex;
	WORD nMenuPicHeight;
	char cMenuText[32];
	WORD nMenuDeactivatePicIndex;
	WORD nMenuDeactivatePicHeight;
	char cMenuDeactivateText[32];
	KRColor uMenuBkColor;
	WORD nTextPicIndex;
	char cFormatName[32];	        //用于频道订阅
	int nNeverClose;
	char szSoundFileName[80];
	unsigned int uSendMsgInterval;	//用于发送消息的时间间隔(毫秒)
	unsigned int uSendMsgNum;	    //用于缓存待发送消息最大数目,最大10句

};

struct KChannelActivateInfo
{
	DWORD nChannelID;               //频道ID
	BYTE cost;
	bool bSubscribe;
	int ResourceIndex;	            //-1表示无资源
	unsigned int uLastSendMsgTime;	//上次发消息的时间
	unsigned int uLeftSendMsgNum;	//已经缓存的代发消息
	unsigned int uBufferOffset;	    //可用空间的起始位置
	char Buffer[1024 * 10];         //存放消息的
};

struct KMSN_ChannelInfo
{
	KRColor uTextColorSelf;
	KRColor uTextBorderColorSelf;
	WORD nSelfTextPicIndex;
	KRColor uTextBKColorSelf;

	KRColor uTextFriendColor;
	KRColor uTextBorderFriendColor;
	WORD nFriendMenuPicIndex;
	WORD nFriendMenuPicHeight;
	KRColor uFriendMenuBkColor;
	WORD nFriendTextPicIndex;
	char szFriendSoundFileName[80];

	KRColor uTextColorUnknown;
	KRColor uTextBorderColorUnknown;
	WORD nStrangerMenuPicIndex;
	WORD nStrangerMenuPicHeight;
	KRColor uStrangerMenuBkColor;
	WORD nStrangerTextPicIndex;
};

struct KPlayer_Chat_Tab
{
	char	szChatTabName[32];	 //频道名字？
	int		nId;
};

struct KPlayer_Item_Link
{
     unsigned int _ItenDwIdx;
	 char _scrSendName[64];
	 char _typeName[64];
};

#define MAX_CHAT_TAB 9   //聊天频道数量

class Kuiplayerfun:public CCLayer,public ui::EditBoxDelegate
{
public: 
	Kuiplayerfun();
	~Kuiplayerfun();
	//初始化
	virtual bool init();
	//创建
	CREATE_FUNC(Kuiplayerfun);

	static Kuiplayerfun * create(CCObject * callbackListener,SEL_CallFuncN callfun);
	
	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);

	bool    isOpen;
	/*void	UpdateData(KUiPlayerTeam* pInfo);*/

	void	QueryAllChannel();
	void	ReplaceChannelName(char* szDest, size_t nDestSize, char* szSrc);
	int	    ReleaseActivateChannelAll();
	void	OpenChannel(char* channelName, DWORD nChannelID, BYTE cost);
	int	    PushChannelData(DWORD dwID, const char* Buffer, int nLen);
	int	    GetChannelData(DWORD& dwID, BYTE& cost, char*& Buffer, int& nLen,int& nIiemDwIdx);
	int   	PopChannelData(DWORD dwID);	
	void    _removeDelegate(bool isThis);
	DWORD   GetChannelCount(); // 取得频道的数量
	int	    GetChannelIndex(DWORD dwID);
	int	    GetChannelIndex(char* channelName);
	bool    IsChannelType(int nChannelIndex, SelfChannel type);
	char*   GetChannelTitle(int nChannelIndex);
	DWORD   GetChannelID(int nChannelIndex);
	int     GetChannelResourceIndex(int nChannelIndex);
	int     CheckChannel(int nChannelIndex, bool b);
	bool    GetChannelSubscribe(int nChannelIndex);
	int		NewChannelMessageArrival(DWORD nChannelID, char* szSendName,char* pMsgBuff, unsigned short nMsgLength,DWORD nItemDwidx=0,char *scrSendName=NULL,int nPackage=-1);
	void    ShowMSNMessage(char* szName, const char* pMsgBuff, unsigned short nMsgLength,DWORD nItemDwidx,bool isClient=false);
	int	    FindActivateChannelIndex(DWORD nChannelID);

	void    setCanMove(bool ver){__isCanMove =ver;};
	
protected:
	//增加技能图标
	void setBtnTouchEnabled(ListView*listView,bool mEnabled);
	void addDialogData();
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);
	//void selectedItemEvent(CCObject* pSender, ListViewEventType type);
	virtual void selectedPlayersListItemEvent(CCObject* pSender, ListViewEventType type,Touch*pTouch);
	void selectedBoxStateEvent(CCObject* pSender, CheckBoxEventType type);
	//重写触摸注册函数，重新给定触摸级别
	//void oktouchEvent(CCObject *pSender, TouchEventType type);
	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);
	void onTouchMoved(CCTouch *pTouch, CCEvent *pEvent);
	void onTouchEnded(CCTouch *pTouch, CCEvent *pEvent);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);

	//执行上层对象的回调函数，关闭弹出框
	void buttonCallBackFunc(CCObject * pSender);
	void btnCallBackFunc(CCObject * pSender);
	
	void Clear();

	void touchPageBtnEvent(CCObject *pSender, TouchEventType type);
	//上层对象
	CCObject * m_callbackListener;
	Button* btnPageBox_q;//全部
	Button* btnPageBox_fj;//附近
	Button* btnPageBox_s;//世界
	Button* btnPageBox_c;//城市
	Button* btnPageBox_d;//队伍
	Button* btnPageBox_sl; //私聊
	Button* btnPageBox_f;//门派
	Button* btnPageBox_b;//帮派
	Button* btnPageBox_t;//通知 提示
	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin, m_origin_bak;
	CCSize  m_size;
	CCSize  winSize;
	CCSize  bgSize;
	//对话框背景精
	CCSprite *ParentNode_Team;
	CCRect getRect(CCNode* pNode,int i);
	Layout *m_pLayer;
	ListView* pListView_all;
	ListView* pListView_fujing; //附近聊天信息
	ListView* pListView_shijie;
	ListView* pListView_chengshi;
	ListView* pListView_duiwu;
	ListView* pListView_siliao;
    ListView* pListView_bangpai;
	ListView* pListView_faction; //门派
	ListView* pListView_tongzhi; //通知

	CheckBox* checkBox;
	CCSize btnSize;
	//KUiPlayerTeam	    m_Info;
	//KUiPlayerItem*	m_pPlayersList;
	//KUiPlayerItem*	m_pNearbyPlayersList;
	int   __nSelIndex;
	int   __playrSelIndex;
	int   __playerListCount;
	int   __NearbyListCount;

	ui::EditBox *pfindEditBox;
	//聊天系统
	KChannelResourceInfo m_ChannelsResource[MAX_CHANNELRESOURCE];
	int m_nChannelsResource;
	char m_DefaultChannelSendName[32];
	int m_nDefaultChannelResource;
	KChannelActivateInfo* m_pActivateChannel;
	int m_nActivateChannels;  //已经激活的频道菜单
	unsigned int m_uLastDelMsgTime;
	int	 IsNeverCloseActivateChannel(int nChannelIndex);
	bool ReplaceSpecialField(char* szDest, char* szSrc);
	int	 FindActivateChannelResourceIndex(char* cTitle);
	int	 FindChannelResourceIndex(char* cTitle);
	int	 FindActivateChannelIndexByKey(char* cKey);
	BYTE FindActivateChannelCost(DWORD nChannelID);
	void SendQueryChannelID(int nChannelResourceIndex);
	void SendChannelSubscribe(int nChannelIndex, bool b);
	int	 AddActivateChannel(const KChannelActivateInfo& Item);	//返回增加Item的Index
	int	 FindActivateChannelIndexById(DWORD nChannelID);
	int	 FindActivateChannelIndex(char* cTitle);
	
    void addchatmsg(char * typeName,char * sendName,char * contentt,ListView*listView,int nKind,int nColor=0,unsigned int nItemDwidx=0,char*scrSendName=NULL,int nPackage=0);
    void checkboxValueChanged(CCObject* pSender);

	
	void closeShowSpritePad(CCNode* pNode);
	bool m_bScrolling;
	CCPoint m_lastPoint;
	bool __isCanMove;

	virtual void setchatCurChannel(char  *name);

	CCNode * picSelbtn;
	void touchBtnEventBtn(CCObject *pSender, TouchEventType type);
	void menuTtsCallback(CCObject* pSender);
	void menuNameCallback(CCObject* pSender);
	ccColor3B _colorTable[MAX_COLOR_COUNT]; //颜色不能超过10种: 0----9
	int __CurSelPad;
	bool isPadOpenSelPlayerChat;

	//开始进入编辑
	virtual void editBoxEditingDidBegin(cocos2d::ui::EditBox* editBox);
	//结束编辑
	virtual void editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox);
	//编辑框文本改变
	virtual void editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text);
	//当触发return后的回调函数
	virtual void editBoxReturn(cocos2d::ui::EditBox* editBox);
	//KPlayer_Item_Link _Indo;
	CCMenuItemFont* elementRenderer_Bak;
	Color3B elementRenderer_BakColor;
	void finish();
	void closeShowPad(CCNode *pNode);
	
	bool isPadOpened;
	
	CCMenuItemToggle* pTatCa;
	CCMenuItemToggle* pTheGioi;
	CCMenuItemToggle* pMat;
	CCMenuItemToggle* pToDoi;
	CCMenuItemToggle* pBangHoi;
	CCMenuItemToggle* pHeThong;
	
};

#endif /* defined(__Kuiplayerfun__) */
