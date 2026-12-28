//-----------------------------------
//  Created by 2018.10 横刀向天笑 QQ:25557432 //tuanln
//-----------------------------------
#ifndef __GAMEWORLD_SCENE_H__
#define __GAMEWORLD_SCENE_H__

#include "cocos2d.h"
#include<list>
#include "cocos-ext.h" //用CCPhysicsSprite类需要导入此头文件
#include "../gameui/Uiglobaldata.h"
#include "../ImageStore/KImageStore2.h"
#include "../engine/Kgetinidata.h"
//#include "physics_nodes/CCPhysicsSprite.h" 
#include "../engine/KGbktoUtf8.h"
#include "../engine/KTimer.h"
#include "../engine/KLinkArray.h"
#include "../gamecore/GameDataDef.h"
#include "../gameui/KuiChatList.h"
#include "../gameui/KuiMyMenu.h"
#include "../gameui/KuiMinMap.h"
#include "../gameui/KuiItemImmediaBox.h"
#include "../gameui/KuiEffectMenu.h"
USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
#define MAX_NUM_REGIONS	9
#define MAX_SPR_COUNT  165
#define MAX_TREES_COUNT  100
#define MAX_HOUSE_COUNT  100
#define MAX_ABOVE_COUNT  100
#define MAX_FUZHUSKILL_COUNT 8 //tong so skill phim phu
#define MAX_MSGREV_COUNT 5


#include "../gamescene/KHRocker.h"
#include "../gamescene/KSkillRocker.h"

struct mapRegData
{
	KLinkArray		m_FreeIdxNode;				//	可用表
	KLinkArray		m_UseIdxNode;				//	已用表

	KLinkArray		m_FreeIdxPartNode;			//	可用表
	KLinkArray		m_UseIdxPartNode;			//	已用表

	int             nDrawKind;
	int             nSprCount;
};

struct msgListData
{
	int             nindex;      //当前的索引
	int             nkind;       //信息的类型
	float           offsetY;     //当前高度的偏移
	char            m_msgContent[256];//内容
};

struct skillstickData
{
	KSkillRocker  *skillstick;
	CCSprite      *controlSprite_s;
	CCSprite      *ygSprite_s;
};

struct auxiliarySkillData
{
	//int  nIndex;
	CCLayerColor *timeLoopLayer;
	RunScaleItem* auxiliaryskillSpr;
	Label* cdLabel;  //so giay hien thi hoi ky nang
	CCSprite* auraEffectRing;
	float OffsetX,OffsetY;
	int m_skillidx;
	int m_nModelSkill;
	//int _loopCount;
	unsigned int _nextUseTime;
	float nPer;
};



class KgameWorld : public cocos2d::Layer,public ui::EditBoxDelegate
{
public:
	// Here's a difference. Method 'init' in cocos2d-x returns bool, instead of returning 'id' in cocos2d-iphone
	KgameWorld();
	~KgameWorld();
	virtual bool init();  
	/*virtual void onEnter();
    virtual void onExit();
    virtual void onEnterTransitionDidFinish();
   */
	virtual void update(float delta);
	virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
	// there's no 'id' in cpp, so we recommend returning the class instance pointer
	static cocos2d::CCScene* scene();
	CREATE_FUNC(KgameWorld);
	
	void setSkillNextUseTime(unsigned int ntime, int skillIDx);
	KTimer start;
    VIEW_ITEM_SYNC itemPlayerShop;//add by khanh
    void startplayershopCallback(int p_dwNpcID, char p_StatusName[8]);
	virtual void setIsPaint(bool ver);
	void setUpChatChannel();
	void KickOutGame();
	void useSkillModel(int chedodanh); 
	void MoveObject(int ObjKind,int nIndex,bool nIsClear,int nPosX=0,int nPosY=0,int nPosZ=0);
	void setUiplayerPos(int nIndex,int nPosX,int nPosY,int nPosZ);
	void RemoveObject(int ObjKind,int nIndex);
	void ClearOtherNode(int ObjKind,int nIndex);
	void ClearObjNode(int ObjKind,int nIndex);
	void setInRect_temp(Texture2D *Texture, int _nFlipX, int _nFlipY, const Rect& rect,bool used=false,bool updata=false);
	void SetHorseState(int nNpcIndex);
	void SetPiFengState(int  nNpcIndex);
	void setDialogEnble(bool ver);
	//(int nPrimitiveCount, KRepresentUnit* pPrimitives, unsigned int uGenre, int bSinglePlaneCoord) 
	void getIniDataForGame(int nPrimitiveCount,KRepresentUnit* pPrimitives,unsigned int uGenre, int bSinglePlaneCoord,long xReg=0,long yReg=0,int m_converType=0,int m_AdjustColorKind=0, float _scaleVer=0.0f);
	void gotoWorldFarme(int eStatus, char *picPath,int _nNpcIndex, int _nMissleId, int nSrcX, int  nSrcY, int nPZ);
	//void onDraw(int nPrimitiveCount, KRepresentUnit* pPrimitives, unsigned int uGenre, int bSinglePlaneCoord, long xReg = 0, long yReg = 0, int m_converType = 0, int m_AdjustColorKind = 0);
	//CCTexture2D * ccgetTxtData(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh);
	//CCTexture2D * ccgetTxtData_g(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh);
	void DrawPrimitives_State(int nNpcIndex,int nstateIdx,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord);
	void DrawPrimitives_MenuState(int nNpcIndex,int nstateIdx,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord);
	void DrawShadow(int nNpcIndex,int nPos, KRUImage* pPrimitives);
	void DrawPrimitives(int nNpcIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord);
	void DrawPrimitives_obj(int nObjIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,ccColor3B nObjColor,char *nObjName,char *_clientObjName);
	void DrawSpecial_miss(int nMissIndex,int eStatus,int nNpcIndex,unsigned int nNpcDwidx,int nPos,KRUImage* pPrimitives,bool isClear ,unsigned int uGenre,int nOrDer,int bSinglePlaneCoord, int m_converType);
	void DrawPrimitives_miss(int nMissIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord, int m_converType);
	void DrawPrimitives_map(int nRegIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,POINT nRegPiont,POINT nRegRbMpsPoint);
	
	bool checkAndPaint_full(POINT nRegPiont,int nSceneId);
	void Draw_Full_map(int nRegIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,POINT nRegPiont,POINT nRegRbMpsPoint,int m_converType=0);
	bool checkAndPaint_part(POINT nRegPiont,int nSceneId);
	void Draw_Part_map(int nRegIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,POINT nRegPiont,POINT nRegRbMpsPoint,int m_converType=0);
	void DrawPrimitives_BigMap(int nRegIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,POINT nRegPiont);
	void DrawPrimitives_BigMap_Tree(int nRegIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,POINT nRegPiont);
	void DrawPrimitives_BigMap_house(int nRegIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,POINT nRegPiont);
	void _DrawPrimitives_BigMap(int nRegIndex,int nPos, KRUImage* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord,POINT nRegPiont);
	void DrawPrimitives_RolePoint(int nRegIndex,int nPos, KRepresentUnit* pPrimitives, unsigned int uGenre, int bpartNo,int nOrDer,int bSinglePlaneCoord);
	virtual void DrawPrimitives_minmap(int nposX,int nposY, RECT pRc,std::string nJpaPath,int  nbPicMapType);
	//CCNode *GetMainWorldNode(int nNodeKind);
	void DrawPrimitives_NpcBlood(int nNpcIndex,int bloodindex,char *strBloodNo,int nNpcMpsX,int nNpcMpsY,int nOffsetY,bool isClear);
	virtual void DrawPrimitives_NpcOther(int nNpcIndex,int m_Kind,bool isClear = false);
	void DrawPrimitives_NpcOther_New(int nNpcIndex, int m_Kind, bool isClear);
	void DrawAboveHead(int index,POINT nRegionIndex,int nCount,KRUImage* pPrimitives,int nKind,int bSinglePlaneCoord=false);
	void setBuWeiHide(int nNpcIndex,bool isHide,int isthis);
	//void drawLittleMap(int nTmpIdx);

	void _setBuWeiHide(int nNpcIndex,bool isHide,int isthis);
	void taskCilentMsgArrival(KNewsMessage* pMsg, int pTime,int nIsBtn);
	void taskCilentFindPathArrival(KTaskPathInfo* pMsg,int pTime,int nIsBtn);

	void taskTraceMsgArrival(KNewsMessage* pMsg, int pTime, int nIsBtn);
	void taskTraceFindPathArrival(KTaskPathInfo* pMsg, int pTime, int nIsBtn);

	virtual void  setattackSprInfo(int nSkillIdx,int uGenre,char * icoPath,bool isSave=true);
	void	setaauxiliaryskillInfo(int nSkillIdx, int nModelSkill, int uGenre,char * icoPath, bool isRemove=false);	
	//聊天系统
	virtual void ChannelMessageArrival(UINT nChannelID, char* szSendName,char* pMsgBuff, unsigned short nMsgLength, bool bSucc,UINT nItemDwidx=0,int nPackage=-1);
	 //私聊显示(显示对方的信息)（密）
	virtual void MSNMessageArrival(char* szSourceName, char* szSendName, const char* pMsgBuff, unsigned short nMsgLength, bool bSucc,UINT nItemDwidx=0,bool isClent=false);
	 void NotifyChannelID(char* ChannelName, UINT channelid, BYTE cost);
	 virtual bool AMessageArrival(KSystemMessage* pMsg, void* pParam);

	 //聊天
	 void QueryAllChannel();
	 //---------------------------------
	 void CreatNpcDialog(KUiQuestionAndAnswer* pContent, KUiNpcSpr* pImage=NULL,int nIsTimeClose=0);
	 void CreatTalkDialog(KUiInformationParam* pWordDataList, int nCount);
	 void CreatNpcShopDialog();
	 bool GetuiItemIfVisible(){return m_itemsPadIsOpen;};
	 bool GetuiItemExIfVisible(){return m_itemExPadIsOpen;};
	 bool GetuistoreIfVisible(){return m_storeboxPadIsOpen;};

	 void upItemDataUi(KUiObjAtRegion* pItem, KUiObjAtRegion*pdescItem,int nPlace);
	 virtual void UpdateItem(KUiObjAtRegion* pItem, int bAdd);//物品变化更新
	 void UpdateItemEx(KUiObjAtRegion* pItem, int bAdd);//物品变化更新
	virtual void UpdateStoreBox(KUiObjAtRegion* pItem, int bAdd);
	virtual void UpdateExBox(KUiObjAtRegion* pItem, int bAdd,int exBoxIndex);
	 virtual void openstringBox(const char* pszTitle,int nMinLen, int nMaxLen,const char* pszCallback,const char* pszError,int bNum);
	virtual void openStorebox();
	 virtual void openNpcshop(int nshopidx);
	 void openProgressbar(KUiJinDuTiaoInfo* pJinDu=NULL);
	 void openlaotou(unsigned long uparam);
	 virtual void openGive(char* pszTitle, char* pszInitString,int nNum,char* pszCallback,char* pszError);
	 virtual void OpenViewStateDialog(KUiPlayerItem* pDest);
	 virtual void OpenPlayerShopDialog(KUiPlayerItem* pDest);
	 virtual void OpenPlayerTradeDialog(KUiPlayerItem* pDest);
	 void OpenItenLinkDialog(KUiLianItem*  pDest);
	 void OpenFlyNewsDialog_a(KNewsMessage* pMsg, SYSTEMTIME* pTime);
	 void OpenFlyNewsDialog_b(KNewsMessage* pMsg, SYSTEMTIME* pTime);
	 virtual void OpenCreatTongSheet();
	 void OpenComItemDialog();
	 void OpenWenItemDialog();
	 virtual void OpenSelNpcDialog(int nTargetIndex,int nRelation);
	 void openMaxMap();
	 void closeMaxMap();


    virtual void OnSelfChangedItem(KUiObjAtRegion* pObj, int bAdd);
    virtual void OnTarChangedItem(KUiObjAtRegion* pObj, int bAdd);
	 virtual void UpdateTradeOperData();
    virtual void UpdateTradeEnd();	//交易结束

	 void UpPlayerShopData();
	 virtual void ClosePlayerShop();
	 void FreeAllSprite();
	 void UpdateSkill(KUiSkillData* pSkill, int nIndex);
	 void removespriteByIdx(int nNpcIndex,int nStateIdx,bool isAll=false);
	 void removeMenuByIdx(int nNpcIndex,int nStateIdx);
	 bool CheckImmediacyBox(int nGenre, int DetailType,int Part);
	 void UpdateImmediaItem(int nIndex, unsigned int uGenre, unsigned int uId);	//变更物品摆换
	 void UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd);
	 void UpdateComItem(KUiObjAtRegion* pItem, int bAdd,int nBoxKind);

	 void UpdateDataTeam(KUiPlayerTeam* pInfo);
	 void UpDataToTeamInfo(KUiPlayerTeam* pInfo=NULL);

	 virtual void setchatDelegate(bool isYes);
	virtual void setchatCurChannel(char  *name);
	 void setchatInputText(const char  *text);
	const char* getchatInputText();
	 int  getMapIdx(){return nMapidx;};
	 void setPingTime(unsigned int ver){__pingTime=ver;};
	 void setPadCanMove(int _PadIndex,bool ver);
	 CCNode   *ParentNode_map;//
	 CCNode   *ParentNode_Bigmap;
	 CCNode   *ParentNode_objabove;
	 void setAttackSprVisible(bool ver);
	 void setAttackSprPosition(CCPoint nPos);
	 void getAttackSprPosition(CCPoint& nPos);
	 void getAttackSprContentSize(Size& size);	 
	Vec2 getAttackSprAnchorPoint(); 
	float getAttackSprScale();     
	 
	
	 void setRoleDirVisible(bool ver);
	 void setRoleDirPosition(CCPoint nPos);
	 void getRoleDirPosition(CCPoint& nPos);
	 void setRoleDirRotation(CCPoint moveEndPoint);
	 
	 int  getUseSkillModel(){return m_useSkillModel;};
	 void customSkillAttack(int nSkillid,float xPos,float yPos);
	 bool setInputMsg(char * strInfo);
	 virtual void _quitGame(bool offOnline=false);
	 virtual void ccMessageBox_new(char *title,char *warmtext=nullptr,bool isClear=false,int nShowKind=1, int nType=0, int ver=0);
	 void removeShowMssg(int  nNpcIndex);


	void  NewRankArrive(unsigned int uParam, KRankMessage *pRankData);
	void  onsendCallback_(char *nMsgInfo);

	void  open2CloseItemPad(bool __open);

	void  OpenWindow_DuanZhao(int nType=0);

    void getCurChannelName(char* name, char nSprName[128]);
	bool getPadCondition(int nIndex); 
	void auxiliaryskillCallback(CCObject* pSender);
	
	virtual void hidechatCallback(CCObject* pSender);	
	virtual void hideListBoxMenu(CCObject* pSender);	
	
	Node *getTaskTraceNode() {
		return taskTraceNode;
	}
    char mCurChannelSpr[128];//add by khanh
    char mCurChannelName[32]; //add by khanh
    char mCurServerName[128]; //add by khanh
    char mPlayerShopName[64]; //add by khanh
    char mItemName[80]; //add by khanh
    int  mPlayerShopIndex; //add by khanh
    int  m_nPlayerShopObjCount;
    bool mViewPlayerShop;
    bool mCurStatusChatList;

    int  m_PlayerShopUID;
	bool m_PaintDinhGia;	
	

	
	
	virtual bool getPaintDinhGia();
	virtual void setPaintDinhGia(bool isCheck);


    Layout *m_pLayer_main;
    ListView* pListView_fujing_main; //附近聊天信息
    ListView* pListView_shijie_main;
    ListView* pListView_chengshi_main;
    ListView* pListView_duiwu_main;
    ListView* pListView_siliao_main;
    ListView* pListView_bangpai_main;
    ListView* pListView_faction_main; //门派
    ListView* pListView_tongzhi_main; //通知
    std::string replaceMessageMain(const std::string& inputString, const std::string& target, const std::string& replacement);
    void addExpLabel(KSystemMessage *pMsg);
	
	void scaleKgameWorld(float scale);

	
protected:
    
	char     _strPing[64];
    
	CCNode   *ParentNode_rolestate;
	CCNode   *ParentNode_chat;
	CCNode   *ParentNode_npc;
	CCNode   *ParentNode_npc_state;//状态
	CCNode   *ParentNode_npcother;
	CCNode   *ParentNode_npcblood;
	CCNode   *ParentNode_player;
	CCNode   *ParentNode_miss;
	CCNode   *ParentNode_miss_Special;
	CCNode   *ParentNode_item;    //9个快捷栏
	CCNode   *ParentNode_obj;
	CCNode   *ParentNode_ShortSkill;

	CCNode   *ParentNode_minmap;

	HRocker   *joystick;

	CCLabelBMFont* plifeLabel;

	CCMenuItemSprite *ChannelSpr;
	void closeDialog(bool isclear=false);
	CCTexture2D * ccgetTxtData(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh,int *nIsClear,int m_converType=0);
	CCTexture2D * ccgetTxtData_g(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh,int m_converType=0);
	CCTexture2D * ccgetTxtData_p(char *sprPath,int nFramIndex,int nMpsX,int nMpsY,int nMpsZ,int *mScreeX,int *mScreeY,int bRenderFlag,int bSinglePlaneCoord,int *mHeadw,int *mHeadh,int *nIsClear,int m_converType=0);
	CCNode *PaintPifeng(int m_PifengType,CCNode *nNpcOtherNode,int nMpsX,int nMpsY);
	CCNode *PaintHonor(int nbtRankFFId,CCNode *nNpcOtherNode,int nMpsX,int nMpsY);
	int  FilterTextColor(char* pMsgBuff, unsigned short nMsgLength);
	bool ProcessSwitchGameSvrMsg(void* pMsgData);
	void qiangItemCallback(CCObject* pSender);
	void playerSellCallback(CCObject* pSender);
	virtual void playerfunCallback(CCObject* pSender);
	virtual void hideItemCallback(CCObject* pSender);
	//void mianYinCallback(CCObject* pSender);
	void mianSortSillCallback(CCObject* pSender);
	virtual void huodongCallback(CCObject* pSender);
	virtual void autoCallback_(CCObject* pSender);
	CCLayer* autoCallback(CCObject* pSender,bool open=false);
	void caveCallback(CCObject* pSender);
	
	int  getIndexBySkillID(int nSkillIdx);
	//交易
	virtual void mianExcCallback(CCObject* pSender);
	
	virtual  void onsendCallback(CCObject* pSender);
	//PK
	virtual void mianPkCallback(CCObject* pSender);
	virtual void mSkillsCallback(CCObject* pSender);
	virtual void mOptionsCallback(CCObject* pSender);
	void mTaskCallback(CCObject* pSender);
	void mPaimaiCallback(CCObject* pSender);
	virtual void mQizCallback(CCObject* pSender);
	virtual void mFactionCallback(CCObject* pSender);
	void mTeamCallback(CCObject* pSender);
	void mItemExCallback(CCObject* pSender);
	virtual void mItemsCallback(CCObject* pSender);
	void mRoleStatusCallback(CCObject* pSender);
	void mianSkillCallback(CCObject* pSender);
	virtual void useModelCallback(CCObject* pSender);
	void mRunModelCallback(CCObject* pSender);
	void hideMenuCallback(CCObject* pSender);
	void hideTaskCallback(CCObject* pSender);
	void fixedattackCallback(CCObject* pSender);
	void menuCallback(CCObject* pSender);
	virtual void mianHorseCallback(CCObject* pSender);
	virtual void mianSitCallback(CCObject* pSender);
	virtual void mianRunCallback(CCObject* pSender);
	void pickCallback(CCObject* pSender);
	virtual void maxmapCallBackFunc(CCObject* pSender);
	void startOpenAuto(CCObject* pSender);

	void  copyData(const char* pFileName);
	bool  isFileExist(const char* pFileName);
	void  buttonCallback(CCNode *pNode);
	void  buttonSkillCallback(CCNode *pNode);
	void  closeSkillPadCallback(CCNode *pNode);
	void  closeItemPadCallback(CCNode *pNode);
	void  closeTeamPadCallback(CCNode *pNode);
	void  closeRolePadCallback(CCNode *pNode);
	void  closeItemExPadCallback(CCNode *pNode);
	void  closeNpcDialogPadCallback(CCNode *pNode);
	void  closeTaikDialogPadCallback(CCNode *pNode);
	void  closestorePadCallback(CCNode *pNode);
	void  closeNewDialogPadCallback(CCNode *pNode);
	void  NpcshopPadCallback(CCNode *pNode);
	void  getStringPadCallback(CCNode *pNode);
	void  progressPadCallback(CCNode *pNode);
	void  closemapPadCallback(CCNode *pNode);
	void  closesortskillPad_r(CCNode *pNode);
	void  closesortskillPad_l(CCNode *pNode);
	void  closeLaoPadCallback(CCNode *pNode);
	void  closegivePadCallback(CCNode *pNode);
	void  closeChatlistPad(CCNode *pNode);
	void  closeplayerfunPadCallback(CCNode *pNode);
	void  autoPadCallback(CCNode *pNode);
	void  cavePadCallback(CCNode *pNode);
	void  closeViewPadCallback(CCNode *pNode);
	void  closesellItemPadCallback(CCNode *pNode);
	void  playershopPadCallback(CCNode *pNode);
	void  closetradePadCallback(CCNode *pNode);
	void  closeDyshopPadCallback(CCNode *pNode);
	void  closeMaxMapPadFunc(CCNode* pNode);
	void  closeLinkPadCallback(CCNode* pNode);
	void  closeShowSpritePad(CCNode* pNode);
	void  closetaskPadCallback(CCNode* pNode);
	void  closeTongPadCallback(CCNode *pNode);
	void  closeescPadCallback(CCNode *pNode);
	virtual void  closeTongSheetPadCallback(CCNode *pNode);
	void  closeMinMapPadCallback(CCNode *pNode);
	void  closeImmediaPadCallback(CCNode *pNode);
	void  closetasktracePadCallback(CCNode *pNode);
	
	void  closeflyMsgPadCallback_a(CCNode *pNode);
	void  closeflyMsgPadCallback_b(CCNode *pNode);
	void  closeComPadCallback(CCNode *pNode);
	void  closeGangdPadCallback(CCNode *pNode);
	void  closeNpcselPadCallback(CCNode *pNode);
	void  closewarnPadCallback(CCNode *pNode);
	void  closeDuanPadCallback(CCNode *pNode);
	void  closeSpecialPad(CCNode* pNode);

	void  attackFinish();
	void  lifeFinish();

	/*virtual void onTouchesBegan(CCSet *pTouches, CCEvent *pEvent);
	virtual void onTouchesMoved(CCSet *pTouches, CCEvent *pEvent);
	virtual void onTouchesEnded(CCSet *pTouches, CCEvent *pEvent);
	virtual void onTouchesCancelled(CCSet *pTouches, CCEvent *pEvent);*/

	//多点触摸
	virtual void onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	void onTouchesMoved(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	virtual void onTouchesEnded(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);
	void onTouchesCancelled(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event);

	void   setadjustColor(int nIndex,CCSprite *nResSpr);
	void   selchatlistItemEvent(CCObject* pSender,ui::ListViewEventType type);

	int    m_NpcIndex;                    //客户端主角的NPC索引

	unsigned int nLoopCount;

	POINT	m_MapPos;
    SIZE	m_MapSize;
	char nMapName[64];
	char nMapKind[32];
	int  nMapStartLeft;
	int  nMapStartTop;
	int  nMapidx,nPosX,nPosY;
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
	//CCRenderTexture *nRegCanvas; //创建一个区域画板
	//CCMenuItemSprite *pMainSkillItem; //主技能按钮
	RunScaleItem *pMainSkillItem;
	CCMenuItemImage *psortSkillItem_l;
	CCMenu* sortskillMenu;
	CCMenu* pcontrolMenu;
	CCMenu* pTopControlMenu; //角色 背包
	CCMenu* pFixedMenu;  //固定的常驻菜单
	CCMenu* pminMapMenu;
	KuiMyMenu* KskillMenu;//右键技能菜单
	CCSprite *attackSpr_dir;
	
	CCSprite *role_dir;
	
	auxiliarySkillData auxiliaryskill[MAX_FUZHUSKILL_COUNT];
	//接受信息的最大数量的数据缓存，超过将删除
	msgListData       m_msgChannelData[MAX_MSGREV_COUNT];
	CCPoint           screenPoint;
	int               mainattackSkill;
	ui::EditBox *inputEditBox;
	int  nCurChannelMsgCount;

	KuiChatList * chatLayer;
	KuiChatList * LayerChatBoxMenu;


	int chatoffsetY;
	bool isHave;
	CCLayer * sfunLayer;

	char	m_cPreMsgCounter;
	char	m_cLatestMsgIndex;
#define	MAX_RECENT_MSG_COUNT	8
	char	m_RecentMsg[MAX_RECENT_MSG_COUNT][512];
	int m_nCurChannel;
#define	MAX_RECENTPLAYER_COUNT	10
	char m_RecentPlayerName[MAX_RECENTPLAYER_COUNT][32];
	int m_nRecentPlayerName;

	char m_szSelfName[64];	//自己的名字
	int  AddRecentPlayer(const char* szName);
	void ReplaceSpecialName(char* szDest, size_t nDestSize, char* szSrc);
	int  GetChannelIndex(const char* pTitle);
	void OnSendChannelMessage(DWORD nChannelID, const char* Buffer, int nLen);			//发送频道聊天到服务器
	void OnSendSomeoneMessage(const char* Name, const char* Buffer, int nLen,BOOL nIsItemLink=FALSE);
	void InputCurrentChannel(int nIndex, bool bFocus);
	int  IsHasCost(BYTE cost, int nMoney, int nLevel, int nMana, int nFullMana, int&nUseMoney, int&nUseLevel, int&nUseMana);
	void OnDirectSendChannelMessage(DWORD nChannelID, BYTE cost, const char* Buffer, int nLen,int nItemDwIdx=0);
	bool IsSelfName(char* szName)
	{
		if (szName)
		{
			return g_StrCmp(m_szSelfName, szName);// (strcmp(m_szSelfName,szName) == 0);   //对比两个字符串 相同 ==0
		}
		return false;
	}
#define SECOND_AUTODELMSG 20000
	unsigned int	m_uAutoDelMsgInterval;	//自动删除消息的间隔时间，单位毫秒
	unsigned int	m_uLastDelMsgTime;		//上次删除消息时的时间
	unsigned int    __pingTime;
	unsigned int    m_uLastSwitchTime;
	unsigned int    m_recontnetTime;
	CCAnimation     *animation_attack;
	CCSprite        *_Maniattack_State;

	CCActionManager* actionManager;
	int             m_useSkillModel;

	KuiMinMap * sminMapLayer;
	KuiItemImmediaBox * _ItemImmediaBoxLayer;
	CCLayer *sFlyMsgLayer_a;
	CCLayer *sFlyMsgLayer_b;

	KCriticalSection    m_OutGameLock;
	bool IsHideControlBtn;
	CCLayer *nTopControlNode;
	CCLayer *nSkillStateControlNode;
	CCSprite *nHeadNode;

	CCLayer *teamInfo;
	int IsChangeTong;
	int _openAutoPlyer;

	//开始进入编辑
	virtual void editBoxEditingDidBegin(cocos2d::ui::EditBox* editBox);
	//结束编辑
	virtual void editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox);
	//编辑框文本改变
	virtual void editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text);
	//当触发return后的回调函数
	virtual void editBoxReturn(cocos2d::ui::EditBox* editBox);

	CustomCommand _customCommand;

	Sprite *mainBackGround;

	Node *ParentNode_main;
	Label *timeLabel;
	Label *_npcTimeLabel;
    Label *_npcExpLabel;
    Label *_npcExpLabel1;
    Label *_npcExpLabel2;
    Label *_npcExpLabel3;
    Label *_npcExpLabel4;
    int _mCurExpLabel; //add by khanh
    int _mViewSellItem; //add by khanh
	/*cocos2d::ui::LoadingBar**/Sprite  *m_xuetiao;
	/*cocos2d::ui::LoadingBar**/ Sprite *m_lantiao;
	//Sprite  *m_xuetiao_top;
	//Sprite  *m_lantiao_top;
	SpriteBatchNode  *lifeBatchNode;
	SpriteBatchNode  *LifeBGBatchNode;
	
	SpriteBatchNode  *NameBatchNode;//NPC
	
	
	CCGLProgram * nGameShader_NpcBlur;
	GLint m_nUniformColor_NpcBlur;


	CCMenu* pFixedMenu_Ui;  //固定的常驻菜单
	/*CCGLProgram * nGameShader_Ice;
	GLint m_nUniformColor_Ice;

	CCGLProgram * nGameShader_Green;
	GLint m_nUniformColor_Green;

	CCGLProgram * nGameShader_Black;
	GLint m_nUniformColor_Black;*/
	Node *taskTraceNode;

	CCAnimation *animation_life_a;
	Size _bakLifeTextureSize_a;
	CCAnimation *animation_life_b;
	Size _bakLifeTextureSize_b;
	CCAnimation *animation_lan_a;
	Size _bakLanTextureSize_a;
	CCAnimation *animation_lan_b;
	Size _bakLanTextureSize_b;

	KuiEffectMenu *KautoMenu;
	/*CCAnimation *animation_life_top;
	Size _bakLifeTextureSize_top;

	CCAnimation *animation_lan_top;
	Size _bakLanTextureSize_top;*/
	class BatchLable* mBatchLable;
	
};


class BatchLable : public cocos2d::Label
{
public:
	static BatchLable* GetInstance();
	BatchLable* InitializeWithTTF(std::string font, int fontsize);
	void ClearAllSubLable();
	int DrawSubLable(int x, int y, ccColor3B fcolor, int bcolor, const std::string& str, int WDiv2 = 0, int HDiv2 = 0);
protected:
	//virtual bool alignText();
	virtual bool updateQuads();
	int updateQuadsTest(int x, int y, Color3B fcolor, int bcolor);
	virtual void draw(Renderer *renderer, const Mat4 &transform, uint32_t flags) override;
};

#endif // __GAMEWORLD_SCENE_H__
