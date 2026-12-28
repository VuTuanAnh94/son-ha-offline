//-----------------------------------
//  Created by 2018.10 ºáµ¶ÏòÌìÐ¦ QQ:25557432
//-----------------------------------
#ifndef __GAMEWORLD_SCENEVN_H__
#define __GAMEWORLD_SCENEVN_H__

#include <gamescene/KgameWorld.h>
#include <vn/gameui/KuiMinMapVN.h>
#include "cocos/network/HttpClient.h"

struct NotifyMessage
{
	char pContent[256];
	int nKind;
	unsigned int nParam;
	char strParam[100];
};

class KgameWorldVN : public KgameWorld
{
public:
	CCSprite* pMainCountDownSpr;
	KuiMinMapVN * sminMapLayer;
	// Here's a difference. Method 'init' in cocos2d-x returns bool, instead of returning 'id' in cocos2d-iphone
	
	virtual bool init();
	void draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags) override;
	// there's no 'id' in cpp, so we recommend returning the class instance pointer
	static cocos2d::CCScene* scene();
	CREATE_FUNC(KgameWorldVN);
    
    
	bool CanOpenUI();
	bool CheckOpenUI(int uiID);
	void CloseOpenUI(int uiID);
	void _quitGame(bool offOnline=false) override;
	void ccMessageBox_new(char* title, char* warmtext = nullptr, bool isClear = false, int nShowKind = 1, int nType = 0, int ver = 0) override;
	void update(float delta) override;
	void DrawPrimitives_minmap(int nposX, int nposY, RECT pRc, std::string nJpaPath, int  nbPicMapType) override;
	void setchatDelegate(bool isYes) override;
	bool AMessageArrival(KSystemMessage* pMsg, void* pParam) override;
	void OpenCreatTongSheet() override;
	void closeTongSheetPadCallback(CCNode* pNode) override;

	bool m_AutoAttack;
	CCMenuItemSprite* pNotifyItem;
	std::list<NotifyMessage> m_messageQueue;

	auxiliarySkillData* GetAuxiliaryData() { return auxiliaryskill; };
	CCLayer* GetPlayerFunLayer() { return sfunLayer; };
	bool GetIsRun() { if (joystick) return joystick->getIsRun(); };
	void PostGameMessage(DWORD dwID, int cost, char* Buffer, int nLen, int nItemDwIdx);
	int GetKind_TalkDialog1();
	int GetParam_TalkDialog1();
	void mMessageCallback(CCObject* pSender);
    void openstringBox(const char* pszTitle,int nMinLen, int nMaxLen,const char* pszCallback,const char* pszError,int bNum) override;
	void ChannelMessageArrival(UINT nChannelID, char* szSendName,char* pMsgBuff, unsigned short nMsgLength, bool bSucc,UINT nItemDwidx=0,int nPackage=-1) override;
	void onsendCallback(CCObject* pSender) override;
	void  UpdateItem(KUiObjAtRegion* pItem, int bAdd) override;

	bool InAuxiliary(int nSkillID);
	void UpdateItemImmediacyBox();

	int GetViewPlayerID() { return m_ViewPlayerID; };
	void OpenViewStateDialog(KUiPlayerItem* pDest) override;
	void openGive(char* pszTitle, char* pszInitString, int nNum, char* pszCallback, char* pszError) override;
	void OpenPlayerShopDialog(KUiPlayerItem* pDest) override;
	void ClosePlayerShop() override;
	void MSNMessageArrival(char* szSourceName, char* szSendName, const char* pMsgBuff, unsigned short nMsgLength, bool bSucc, UINT nItemDwidx = 0, bool isClent = false) override;
    void CreateListViewObj();//add by khanh
    void custom_update(float dt);
	void hidechatCallback(CCObject* pSender) override;
	void hideListBoxMenu(CCObject *pSender) override;
private:
	bool touched;
	void DrawPrimitives_NpcOther(int nNpcIndex, int m_Kind, bool isClear = false) override;

	void saveMessage(char* pContent, int nKind, unsigned int nParam = 0, char* strParam = NULL);


	void hideItemCallback(CCObject* pSender) override;
	void mOptionsCallback(CCObject* pSender) override;
	void mItemsCallback(CCObject* pSender) override;
	void OpenSelNpcDialog(int nTargetIndex, int nRelation) override;
	void autoCallback_(CCObject* pSender) override;
	void setchatCurChannel(char* name) override;
	void playerfunCallback(CCObject* pSender) override;
	void mSkillsCallback(CCObject* pSender) override;
	void mQizCallback(CCObject* pSender) override;
	void maxmapCallBackFunc(CCObject* pSender)override;

	void setIsPaint(bool ver) override;
	void  openNpcshop(int nshopidx) override;
	void  mRoleStatusCallback(CCObject* pSender);
	void mTaskCallback(CCObject* pSender);
	void mTeamCallback(CCObject* pSender);
	void  closeplayerfunPadCallback(CCNode* pNode);
	void  UpdateExBox(KUiObjAtRegion* pItem, int bAdd, int exBoxIndex)  override;
	void  UpdateStoreBox(KUiObjAtRegion* pItem, int bAdd) override;
	void mFactionCallback(CCObject* pSender) override;
	void  openStorebox() override;
	void mFriendCallback(CCObject* pSender);
	void mSelectNPCCallback(CCObject* pSender);
	void closeFriendCallback(CCNode* pNode);
	void Reconnect();
	void cleanClient();
	void ActiveAuto(CCObject *pSender);

	void onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event) override;
	void onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event) override;
    bool isTouchInSpecificArea(const cocos2d::Vec2& touchPos);//add by khanh
    void playerfunCallbackMain();//add by khanh
    void viewplayershopCallback(int p_dwNpcID, char p_playername[64], char p_shopname[64]); //add by khanh
    std::string convertListToJsonString(const std::vector<std::string>& list);
    void stopplayershopCallback(int p_dwNpcID, char p_StatusName[8]);
    void  UpdateTradeOperData() override;
	void  UpdateTradeEnd() override;
	void  OnTarChangedItem(KUiObjAtRegion* pObj, int bAdd) override;
	void  OnSelfChangedItem(KUiObjAtRegion* pObj, int bAdd) override;

	void  OpenPlayerTradeDialog(KUiPlayerItem* pDest) override;
	void mianHorseCallback(CCObject* pSender) override;
	void huodongCallback(CCObject* pSender) override;
	
	void buttonFinish();
	bool m_FriendPadIsOpen;

	int _nReconnectTime;
	CCSprite* pExp_spr;
	Label * pExpLabel;//add by tuanln
    Label * npcExpLabel;//add by khanh
	

    ProgressTimer* 	_progressTimer;
    Label* 			_percentageLabel;
	int    m_ViewPlayerID;
    
	CCSprite* _MainButton_State;

    CCMenuItemSprite* pHideMenu;
    CCMenuItemSprite* pRunItem;
    CCMenuItemSprite* pPKItem;
    CCMenuItemSprite* pExchangeItem;
	
   ClippingNode* clippingNode;
   Sprite* squareSprite;        // Lưu sprite bên trong clippingNode

};

#endif // __GAMEWORLD_SCENE_H__


#ifndef __KUiPlayerBar__
#define __KUiPlayerBar__

#include "cocos2d.h"

class KUiPlayerBar : public KgameWorld
{
public:
    KUiPlayerBar();  // Constructor
    ~KUiPlayerBar(); // Destructor
    
    // Khai báo phương thức init (phải trả về bool)
    virtual bool init();  
    
    // Phương thức tạo đối tượng
    static KUiPlayerBar* create()
    {
        KUiPlayerBar* ret = new KUiPlayerBar();
        if (ret && ret->init()) {
            ret->autorelease();  // Chú ý gọi autorelease
            return ret;
        } else {
            delete ret;
            return nullptr;
        }
    }
	
	CCSprite* pMainCountDownSpr;	
	KuiMinMapVN * sminMapLayer;	
	void 	custom_update(float dt);	
	
	void	ccMessageBox_new(char* title, char* warmtext = nullptr, bool isClear = false, int nShowKind = 1, int nType = 0, int ver = 0);	
	void	UpdateItem(KUiObjAtRegion* pItem, int bAdd);
	void	_quitGame(bool offOnline=false);
	
	
	void	UpdateItemImmediacyBox();	
	void	setattackSprInfo(int nSkillIdx, int uGenre,char* icoPath, bool isSave = true);	
	void	setaauxiliaryskillInfo(int nSkillIdx, int nModelSkill, int uGenre,char * icoPath, bool isRemove=false);	
	
	
	void DrawPrimitives_minmap(int nposX, int nposY, RECT pRc, std::string nJpaPath, int  nbPicMapType);	
	CCMenuItemSprite* pNotifyItem;
	std::list<NotifyMessage> m_messageQueue;	
	void mMessageCallback(CCObject* pSender);	
	
	
	
private:
	virtual void mRoleStatusCallback(CCObject* pSender);
	virtual void mQizCallback(CCObject* pSender);
	virtual void mItemsCallback(CCObject* pSender);
	virtual void mFactionCallback(CCObject* pSender);	
	virtual void mTaskCallback(CCObject* pSender);
	virtual void mTeamCallback(CCObject* pSender);	
	virtual void mOptionsCallback(CCObject* pSender);
	virtual void mSkillsCallback(CCObject* pSender);
	virtual void mFriendCallback(CCObject* pSender);
	//menu ben trai
	void 	mianPkCallback(CCObject* pSender);
	void 	mianRunCallback(CCObject* pSender);	
	void 	mSelectNPCCallback(CCObject* pSender);	
	void 	mianExcCallback(CCObject* pSender);
	void 	mianSitCallback(CCObject* pSender);		
	
	void ActiveAuto(CCObject* pSender);	
	
	
	void  closeFriendCallback(CCNode* pNode);
	void  closeItemPadCallback(CCNode *pNode);
	void  closeImmediaPadCallback(CCNode *pNode);	
	void  closeescPadCallback(CCNode* pNode);


	bool m_FriendPadIsOpen;
	bool m_skilPadIsOpen;
	bool m_itemsPadIsOpen;
	bool m_playerSellPadIsOpen;
	bool m_teamPadIsOpen;
	bool m_RoleStatePadIsOpen;
	bool m_itemExPadIsOpen;
	bool m_NpcDialogPadIsOpen;
	bool m_talkDialogPadIsOpen;
	bool m_shopDialogPadIsOpen;
	bool m_storeboxPadIsOpen;
	bool m_npcshopPadIsOpen;
	bool m_getstringPadIsOpen;
	bool m_talkDialogPadIsOpen_1;
	bool m_ProgressPadIsOpen;
	bool m_movemapPadIsOpen;
	bool m_sortskilPadIsOpen_r;
	bool m_sortskilPadIsOpen_l;
	bool m_laotouPadIsOpen;
	bool m_givePadIsOpen;
	bool m_autoPadIsOpen;
	bool m_cavePadIsOpen;
	bool m_playerfunPadIsOpen;
	bool m_viewPadIsOpen;
	bool m_tanweoPadIsOpen;
	bool m_tradePadIsOpen;
	bool m_dyshopPadIsOpen;
	bool m_maxMapPadIsOpen;
	bool m_itemLinkPadIsOpen;
	bool m_taskPadIsOpen;
	bool m_tongPadIsOpen;
	bool m_escPadIsOpen;
	bool m_tongCreatPadIsOpen;
	bool m_minMapPadIsOpen;
	bool m_comItemPadIsOpen;
	bool m_gamgItemPadIsOpen;
	bool m_npcSelPadIsOpen;
	bool m_warnPadIsOpen;
	bool m_duanPadIsOpen;

	void Reconnect();
	void cleanClient();
	void buttonFinish();
	
	
    // Các thành viên khác của lớp, ví dụ như các nút bấm
	CCMenu* pTopControlMenu; //角色 背包
	CCMenu* pminMapMenu;	

	int _nReconnectTime;
	CCSprite* pExp_spr;
	Label * pExpLabel;//add by tuanln
    Label * npcExpLabel;//add by khanh
	

    ProgressTimer* 	_progressTimer;
    Label* 			_percentageLabel;
	int    m_ViewPlayerID;
    
	CCSprite* _MainButton_State;

    CCMenuItemSprite* pHideMenu;
    CCMenuItemSprite* pRunItem;
    CCMenuItemSprite* pPKItem;
    CCMenuItemSprite* pExchangeItem;
	
   ClippingNode* clippingNode;
   Sprite* squareSprite;        // Lưu sprite bên trong clippingNode	
	
	
	
};

#endif // __KUiPlayerBar__

