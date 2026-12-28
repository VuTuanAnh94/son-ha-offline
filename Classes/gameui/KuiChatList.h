
#ifndef __KuiChatList__
#define __KuiChatList__

#include <iostream>
#include "cocos2d.h"
#include "cocos-ext.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#include "Kuiplayerfun.h"
#include "vn/extensions/2d/CCMenu.h"
//#define FIGHT_SKILL_COUNT_PER_PAGE	25

class KuiChatList:public CCLayer{
public: 
	KuiChatList();
	~KuiChatList();
	//初始化
	virtual bool init();
	//创建 
	CREATE_FUNC(KuiChatList);

	static KuiChatList * create(Size listSize,CCObject * callbackListener,SEL_CallFuncN callfun);
	static KuiChatList* Chat_ListBoxMenu(CCObject * callbackListener, SEL_CallFuncN callfun);
	void AddChat_ListBoxMenu();
	//增加技能图标
	void addDialogData();
	void addmsg(char * sendName,char * contentt,int nKind=-1,int nColor=0,unsigned int nItemDwidx=0,char*scrSendName=NULL,int nPackage=-1);
	int	 NewChannelMessageArrival(DWORD nChannelID, char* szSendName,char* pMsgBuff, unsigned short nMsgLength,DWORD nItemDwidx=0,char *scrSendName=NULL,int nPackage=-1);
	void setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun);

	virtual void update(float delta); 
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	virtual void _removeDelegate(bool isThis);
    virtual void selectedPlayersListItemEvent(CCObject* pSender, ListViewEventType type, Touch* pTouch);
	bool    isOpen;
	void _setPlayerFun(Kuiplayerfun * ver){nPlayerFun=ver;};

	void _setPosition(Vec2 pos);
	Size  _getSize() { return bgSize; };
	Vec2 _getPosition();
    std::string replaceMessage(const std::string& inputString, const std::string& target, const std::string& replacement);//add by khanh
    void selectedItemEvent(Ref* pSender, ListViewEventType type, Touch* pTouch);
	
    void GoiChatItem(CCObject* pSender);
protected:
	Kuiplayerfun *nPlayerFun;
	

	//触摸函数onTouchBegan，返回true
	bool onTouchBegan(CCTouch * touch,CCEvent * pevent);

	void buttonCallBackFunc(CCObject * pSender);
	//关闭弹出框
	void closePopLayer(CCObject * pSender);
	void checkboxValueChanged(CCObject* pSender);
    static CCMenuItemSprite* createMenuItem(const std::string& text, CCTexture2D* shared_Texture1, CCTexture2D* shared_Texture2, SEL_MenuHandler callback, CCObject* target);
	
	void TinVang(CCObject* pSender);	
	void GanDay(CCObject* pSender);	
	void BieuCam(CCObject* pSender);
	void AnHopThoai(CCObject* pSender);
	void Dong(CCObject* pSender);


	void FaceCallBackPad(CCNode *_node);	
	//上层对象
	CCObject * m_callbackListener;

	//回调函数
	SEL_CallFuncN m_callfun;
	//对话框背景大小
	CCPoint m_origin;
	CCSize  m_size;
	CCSize winSize;
	//对话框背景精灵
	//CCSprite * m_bgSprite;
	//KUiSkillData Skills[FIGHT_SKILL_COUNT];
	CCRect getRect(CCNode* pNode,int i);
	//LabelTTF* pMoneyLabel;
	//LabelTTF* pXuLabel;
	//CCLayerColor * colorLayer;
	CCAction* red;

	//int  m_nMoney;
	//int  m_nXu;
	//int  m_nNumObjects;
	//POINT m_StartPos; //格子开始的偏移 相对偏移 左上角(0,0)
	Sprite* ParentNode_Team;
	
	Layout  *m_pTatCa;  
	Layout  *m_pHeThong;
	
	
	CCMenuItemToggle* pTatCa;
	CCMenuItemToggle* pTheGioi;
	CCMenuItemToggle* pMat;
	CCMenuItemToggle* pToDoi;
	CCMenuItemToggle* pBangHoi;
	CCMenuItemToggle* pHeThong;	
	
	MenuVN *pListMenu;	
	
	CCLayerColor* Chat_ListBox;
	CCNode * picSelbtn;	
	
	//CCArray* m_array;
	ListView* listView;
	CCSize btnSize;
	CCSize bgSize;
	CCSize _listSize;
	void touchBtnEventBtn(CCObject *pSender, TouchEventType type);
	ccColor3B _colorTable[MAX_COLOR_COUNT]; //颜色不能超过10种: 0----9
    
    //add by khanh
    int   __nSelIndex;
    int   __playrSelIndex;
    int   __playerListCount;
    int   __NearbyListCount;
    int __CurSelPad;
    CCMenuItemFont* elementRenderer_Bak;
    Color3B elementRenderer_BakColor;
    bool isPadOpened;
};

#endif /* defined(__MyGame__PopLayer__) */
