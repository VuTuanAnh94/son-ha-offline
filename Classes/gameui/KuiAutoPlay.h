//
//  PopupLayer.h
//  PopupDemo
//
//  Created by IDEA-MAC03 on 13-10-10.
//
//
#ifndef __KuiAutoPlay__
#define __KuiAutoPlay__

#include <iostream>
#include <cocos2d.h>
#include <cocos-ext.h>
#include <engine/KIniFile.h>
#include <engine/KTabFile.h>
#include <gameui/Uiglobaldata.h>
#include <vn/gameui/combobox/ComboBox.h>
#include <gamecore/KObj.h>
#include <gamecore/KMagicAttrib.h>
#include <gamecore/KItem.h>
#define MAX_SKILL_COUNT	4
#define MAX_ITEMLIST_COUNT	16
#define MAX_TIME_LEAVE_TEAM_LESS_MEMBER 200
#define PLAYER_PICKUP_DISTANCE 48
#define	MAX_ITEM_NAME_AND_ATTRIB 40
#define	MAX_AUTO_LIST 64
#define MAX_USE_TTL 108000
#define	UI_AUTO_FONT	 "fonts/Roboto-Regular.ttf"
#define	UI_AUTO_FONT2	 "fonts/RobotoCondensed-Regular.ttf"

#define	MAX_PERCENT 100
#define			SKILLTREE_MAX_SKILL_COUNT		65
#define			MAX_AUTO_STATESKILL			3

USING_NS_CC;
USING_NS_CC_EXT;
using namespace ui;
enum MOVE_STATUS
{
	status_idle = 0,
	status_movefirst,
	status_move,
	status_stand,
	status_moveattack,
	status_attack,
	status_pickup,
	status_dontmiss,
};
enum ITEM_KEEP_CAUSE
{
	keep_nothing,
	keep_not_equip,
	keep_locked_equip,
	keep_golden_equip,
	keep_violet_equip,
	keep_special_equip,
	keep_save_jewellery,
	keep_save_ring,
	keep_save_lace,
	keep_mask_equip,
	keep_good_horse,
	keep_red_item,
	keep_high_price,
	keep_high_level,
	keep_good_attrib,
	keep_good_attrib1,
	keep_good_attrib2,
	keep_good_attrib3,
	keep_good_attrib4,
	keep_good_attrib5,
};

enum CHECK_BOX_TAG_AUTO {
    BOX_TAG_DC_RANDOM = 1,
    BOX_TAG_QUANH_DIEM,
    BOX_TAG_DANHTHEO_TOADO,
    BOX_TAG_DANHTHEO_BANDO,
    BOX_TAG_CHAT_THEGIOI,
    BOX_TAG_CHAT_PHUCAN,
};

typedef struct
{
	int nIndex;
	int nAttribValue;
} KKeepItemAttr;
typedef struct
{
	BYTE nItemSeries;
	char szItemName[64];
} REDITEM;

typedef struct
{
	BYTE nAttribType;
	char szAttribName[64];
} ItemNameAttr;

typedef struct
{
	BYTE nIdSkill;
	char szSkillName[64];
} ItemSkill;

#define	NUM_BADITEMS	60

class KBadObj
{
public:
	int m_ItemData[NUM_BADITEMS];
	int m_ItemID[NUM_BADITEMS];
public:
	KBadObj(void)
	{
		memset(m_ItemData, 0, sizeof(m_ItemData));
		memset(m_ItemID, 0, sizeof(m_ItemID));
	}
	void Push(int nItemDataID, int nID) // add
	{
		if (!nItemDataID) return;
		for (int i = 0; i < NUM_BADITEMS; i++)
		{
			if (m_ItemData[i] == nItemDataID) return;
		}
		for (int i = 0; i < NUM_BADITEMS - 1; i++)
		{
			m_ItemData[i] = m_ItemData[i + 1];
			m_ItemID[i] = m_ItemID[i + 1];
		}
		m_ItemData[NUM_BADITEMS - 1] = nItemDataID;
		m_ItemID[NUM_BADITEMS - 1] = nID;
	}
	
	BOOL IsBadObj(int nItemDataID, int nID)//seach
	{
		if (!nItemDataID) return TRUE;
		for (int i = 0; i < NUM_BADITEMS; i++)
		{
			if (m_ItemData[i] == nItemDataID && m_ItemID[i] != nID)
				return TRUE;
		}
		return 0;
	}
	
	void Reset()
	{
		memset(m_ItemData, 0, sizeof(m_ItemData));
		memset(m_ItemID, 0, sizeof(m_ItemID));
	}
	
	
};
class KLagNpc
{
public:
	DWORD	m_dwID;
	int		m_CurLife;
	int		m_LifeTime;
public:
	KLagNpc() { m_dwID = 0; m_CurLife = 0; m_LifeTime = 180; }
	KLagNpc(DWORD dwID, int CurLife) { m_dwID = dwID; m_CurLife = CurLife; }
	void SetValue(DWORD dwID, int CurLife) { m_dwID = dwID; m_CurLife = CurLife; m_LifeTime = 180; }
	BOOL IsNull() { return (m_dwID == 0); }
	void operator = (DWORD dwID) { m_dwID = dwID; m_CurLife = 0; }
	void operator = (const KLagNpc& _Right)
	{
		m_dwID = _Right.m_dwID;
		m_CurLife = _Right.m_CurLife;
	}
	BOOL operator == (const KLagNpc& _Right)
	{
		return (m_dwID == _Right.m_dwID && m_CurLife == _Right.m_CurLife);
	}
	BOOL operator != (const KLagNpc& _Right)
	{
		return (m_dwID != _Right.m_dwID || m_CurLife != _Right.m_CurLife);
	}
};
class KAliveNpc
{
public:
	DWORD	m_dwID;
	BOOL	m_bIsGold;
	int		m_nGoldType;
	int		m_CurLife;
	int		m_nPosX;
	int		m_nPosY;
	//int		m_nRegionIdx;
	int		m_nNpcSIdx;
};

class KuiAutoPlay :public CCLayer
{

	DWORD	m_LastNpcID;
	int		m_LastNpcLife, m_nLeaderIdx;

	KLagNpc	m_BadNpc[3];
	KAliveNpc	m_AliveNpc[256];
	KBadObj	g_BadObjs;

	unsigned char m_bDoShoping;
	bool m_bNeedSellItems = false, m_bNeedSaveItems = false, m_bNeedSaveMoney = false, m_bNeedGroceries = false, m_bNeedPharmacy = false, m_bNeedMingWang = false, m_bIsReady = false, m_bNeedDriver = false, m_bNeedFilter  = false, m_bGetCNHK = false;
	bool SellItems();
	bool IsInSellList(const char*);
	bool IsInBlackList(const char*);
	bool IsInRedList(const char*, int);
	bool UseTDP(bool enable);
	bool UseTHP(bool enable);
	void GetSaveItems();
	void GetSaveMoney();
	void GetGroceries();
	void GetPharmacy();
	void GetReputation();
	bool CheckReady();
	void GetDriver();

    void AddComboBox(Layer* _PageLayer, ComboBoxDataList comboBox_List, float width, float height, float positionX, float positionY, std::string title,  std::string type);

	void ChatNham();

	void AutoDefence();
	void SetActiveSkill();

	void ProcessAttack();
	bool IsLagTarget(int);

	void RefreshNpcs();
	bool IsNpcInRange(int nNpcX, int nNpcY);
	int SearchNearestNpc(int nX, int nY, int nRange);

	void DoNgaMiBuff();
	void DoSkillBuff();

	void VLRecover();
	void VLCollect();
	void VLUtil();
	void VLAttack();
	void VLMove();
	void VLMap();
	void VLBasic();
	void VLParty();
	void VLQuest();
public:
	KuiAutoPlay();
	~KuiAutoPlay();

	//��ʼ��
	virtual bool init();

	//����
	CREATE_FUNC(KuiAutoPlay);
	//using CThread::Start;
	static KuiAutoPlay* create(char* title, CCObject* callbackListener, SEL_CallFuncN callfun);
	virtual void update(float delta);
	virtual void draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags);
	void  _removeDelegate(bool isThis);
	void  setAutoPlay(int colse);
	void  OpenAutoPlay();
    void  CheckBoxCallHorse(CCObject* pObject, CheckBoxEventType pEvent);
	bool    isOpen;
	//virtual void Run();
	bool m_bIsAutoInitDone;
	
private:
	//??????????
	void selectedMainListItemEvent(CCObject* pSender, ListViewEventType type, Touch* pTouch);
	void addDialogData();
	void setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun);
	void valueChanged(CCObject* sender, Control::EventType controlEvent);
	void valueChangedOther(CCObject* pSender);
	
	//��д����ע�ắ�������¸�����������
	//��������ccTouchBegan������true
	bool onTouchBegan(Touch* touch, Event* pevent);
	void touchPageBtnEvent(CCObject* pSender);
	void touchValueToggle(CCObject* pSender);
	void buttonSaveCallBackFunc(CCObject* pSender);
	void SaveConfig();
	void InviteAll();
	void ReplyInvite(int reply);
	void oktouchEvent(CCObject* pSender, TouchEventType type);
	//�رյ�����
	void closePopLayer(CCObject* pSender);

	//ִ���ϲ����Ļص��������رյ�����
	void buttonCallBackFunc(CCObject* pSender);

	//�ϲ����
	CCObject* m_callbackListener;
	vector<pair<int, int>>   path ;
	bool findPathState;

	int				m_bOverTarget;
	int				m_nCount_Attack_OverLook;
	int				m_nLifeOverLook;
	int				m_nCount_Run_OverLook;
	#define		MAX_TIME_OVERLOOK			100
	#define		MAX_TIME_RESET_OVERLOOK		10000	
	void GetMapInfo(int* pIDMap, int* pPlayerX,int* pPlayerY, char* pMapName, size_t bufSize =64 );
	
	int m_QuanhDiemMap;
	int m_QuanhDiemX;
	int m_QuanhDiemY;
	std::string m_QuanhDiemName = "";
	
	
	
	//�ص�����
	SEL_CallFuncN m_callfun;

	void setBtnTouchEnble(int index, bool enble);
	void clearTempSelindex();
	void ShowNodes(bool isAdd = false, int PlayerX = 0, int PlayerY = 0);
	int IDNeed(const char* label);
	int NeedNum(int Kind);
	void CheckInventory();
	void SearchObj(int nRange);
	int CheckObj(KObj pObj, int nPlayerX, int nPlayerY);
	bool FilterItems();
	int KeepTheItem(int nItemIdx, BOOL bForSelling = 0);
	bool ThrowItem(int nHandIdx);
	int CheckItemAttrib(KItem* pItem);
	BOOL CastStateSkill();

	bool CheckThanHanhPhu(bool enable);

	std::string readFile(const char* filename) {  // Đúng: Trả về std::string
		std::string filePath = cocos2d::FileUtils::getInstance()->fullPathForFilename(filename);
		return cocos2d::FileUtils::getInstance()->getStringFromFile(filePath);
	}



    // Callback khi nhấn button mở layer chọn skill
    void onButtonClicked(Ref* sender);
    void skillCallback(Ref* sender);
    void closeSkilldescPadCallback(Ref* sender);
	
	int GetNextSkill(int nType, int nIndex);
	
	MenuItemSprite* 	m_skillButton[3]; // Nút mở menu chọn skill
	int 				m_nSelMagicButton;
	Label* 				m_skillButtonText[3];
    Node* 		ParentNode_ItemEx; // Node chứa menu (giả sử đã được khởi tạo)
	Sprite* 	m_selMask;       // Sprite mask hiển thị khi chọn
    Menu* 		m_sortlistMenu;    // Menu chứa các button skill

	

	
	//�Ի��򱳾���С
	CCPoint m_origin;
	CCSize  m_size;
	CCSize winSize;

	CCSprite* ParentNode_Team;
	CCRect getRect(CCNode* pNode, int i);
	

	CCSize btnSize;


	CCMenuItemToggle* Tab_Page1;
	CCMenuItemToggle* Tab_Page2;
	CCMenuItemToggle* Tab_Page3;
	CCMenuItemToggle* Tab_Page4;
	CCMenuItemToggle* Tab_Page5;
	
	Layer* _PageLayer_1;
	Layer* _PageLayer_2;
	Layer* _PageLayer_3;
	Layer* _PageLayer_44;
	Layer* _PageLayer_5;
	
	//Page_Layer1
	CCMenuItemToggle* m_LifeChecker;
	EditBox* m_LifeEdit1;
	EditBox* m_LifeEdit2;
	EditBox* m_LifeEdit3;
	CCMenuItemToggle* m_ManaChecker;
	EditBox* m_ManaEdit1;
	EditBox* m_ManaEdit2;
	EditBox* m_ManaEdit3;
	
	//Tu Phu
	CCMenuItemToggle* m_TPLifeLessCK;
	EditBox* m_TPLifeEdit;
	CCMenuItemToggle* m_TPLifeCK;
	CCMenuItemToggle* m_TPManaCK;
	CCMenuItemToggle* m_TPDmgEqCK;
	EditBox* m_TPDmgEqEdit;
	CCMenuItemToggle* m_TPFullResposCK;
	ComboBoxDataList comboBox_FullRespos_List;
    std::string selected_Respos = "";

	//Tu dung vat pham
	CCMenuItemToggle* m_TDUseTTLCK;
	CCMenuItemToggle* m_TDUseSkillsCK;
	CCMenuItemToggle* m_TDUseGiaiDocCK;
	
	//Thiết lập sử dụng thần hành phù
	CCMenuItemToggle* m_AIFullAutoCK;
	
	CCMenuItemToggle* m_AIBuyLifeCK;
	CCMenuItemToggle* m_AIBuyManaCK;
	CCMenuItemToggle* m_AIBuyGiaiDocCK;
	ComboBoxDataList comboBox_BuyItem_List;
	EditBox* pBuyBloodEditBox;
	EditBox* pBuyManaEditBox;
	EditBox* pBuyAntidoteEditBox;
    std::string selected_Blood = "";
    std::string selected_Mana = "";
    std::string selected_Antidote = "";
	
	CCMenuItemToggle* m_AIBanRacCK;
	CCMenuItemToggle* m_AISuaDoCK;
	CCMenuItemToggle* m_AIMuaTDPCK;
	
	CCMenuItemToggle* m_AICatDoCK;
	CCMenuItemToggle* m_AIRutTienCK;
	CCMenuItemToggle* m_AICatTienCK;
	
	EditBox* m_AIRutTienEdit;
	EditBox* m_AICatTienEdit;
	
	EditBox* m_AIPassRuongEdit;
	
	CCMenuItemToggle* m_AINhanDVCK;

	CCMenuItemToggle* m_AIXaPhuCK;
	ComboBoxDataList comboBox_XaPhu_List;
    std::string selected_XaPhu = "";


	//Chien dau
	//Page_Layer2
	EditBox* 			m_RadiusEdit;
	CCMenuItemToggle* 	m_FightNearCK;
	EditBox* 			m_FightNearEdit;
	CCMenuItemToggle* 	m_OverTargetCK;
	
	CCMenuItemToggle* 	m_FollowTargetCK;
	
	CCMenuItemToggle* 	m_FightPlayerCK;
	ComboBoxDataList comboBox_SelfPK_List;
    std::string selected_SelfPK = "";

	CCMenuItemToggle* 	m_FightNpcCK;
	


	ComboBoxDataList comboBox_Horse_List;
    std::string selected_HorseAuto1 = "";


	CCMenuItemToggle* 	m_NMBuffCK;
	EditBox* 			m_NMBuffEdit;
	CCMenuItemToggle* 	m_NMBuffToDoiCK;
	

	EditBox* 			m_ChatNhamSoPhutEdit;
	EditBox* 			m_ChatNhamEdit;
	CCMenuItemToggle* 	m_ChatTheGioiCK;
	CCMenuItemToggle* 	m_ChatPhuCanCK;


	//Page_Layer3
	CCMenuItemToggle* 	m_AutoPickUpCK;
	CCMenuItemToggle* 	m_KhongNhatTBCK;
	CCMenuItemToggle* 	m_TrongThanhCK;
	EditBox* 			m_PickUpRangeEdit;
	
	
	CCMenuItemToggle* 	m_KhongBoSotCK;
	CCMenuItemToggle* 	m_TienDacPhamCK;
	
	CCMenuItemToggle* 	m_LocTrangBiCK;	
	CCMenuItemToggle* 	m_GiuTBGiaCaoCK;
	EditBox* 			m_GiuTBGiaCaoEdit;
	CCMenuItemToggle* 	m_GiuDayChuyenNgocBoiCK;
	CCMenuItemToggle* 	m_SapXepHanhTrangCK;
	
	
	ComboBoxDataList comboBox_KeepNumAttribute_List;
    std::string selected_NumAttribute = "";
	
    ListView* listView;
    std::vector<EditBox*> m_AttribValue;  // Lưu trữ EditBox theo thứ tự
	
	int	m_nFltMagicV[MAX_ITEM_NAME_AND_ATTRIB];
	
	


	//ControlSwitch *switchControl_team_leave;
	//ControlSwitch *switchControl_team_kick;


	//Page_Layer4
	CCMenuItemToggle* 	m_DCNgauNhienCK;
	CCMenuItemToggle* 	m_QuanhDiemCK;
	CCMenuItemToggle* 	m_DanhTheoToaDoCK;
	CCMenuItemToggle* 	m_DanhBanDoCK;
	EditBox* 			m_QuanhDiemToaDoEdit;
	EditBox* 			m_PhamViMapEdit;
	
	CCMenuItemToggle* 	m_DanhQuaiTrenDuongCK;
	CCMenuItemToggle* 	m_QuayQuaiCK;
	ListView*	 		m_PathListView;
	Button* 			btn_AddPatchMap;
	Button* 			btn_DelPatchMap;
	
	ListView* 			pPathListView;
	Button* 			btn_AddLocation;
	Button* 			btn_DelLocation;

//	ComboBoxDataList 	comboBox_Follow_List;
//   std::string 		selected_Follow = "";
 
	CCMenuItemToggle* 	m_TheoSauDTCK;	
	EditBox* 			m_KhoangCachTheoSauEdit;
	
	CCMenuItemToggle* 	m_TuDongMoiCK;
	ComboBoxDataList 	comboBox_Team_ListA;
    std::string 		selected_AutoInvite = "";
	
	CCMenuItemToggle* 	m_LoiMoiCK;
	ComboBoxDataList 	comboBox_Team_ListB;
    std::string 		selected_AutoAccept = "";

	CCMenuItemToggle* 	m_TuKichMemCK;
	EditBox* 			m_KichMemSoPhutEdit;

	CCMenuItemToggle* 	m_TuRoiNhomCK;
	EditBox* 			m_RoiNhomSoMemEdit;
	EditBox* 			m_RoiNhomSoPhutEdit;
	

	
	
	


	//Page_Layer5


	char nMapName[64];
	int  nMapidx;
	int  nPosX;
	int  nPosY;
	char nMapKind[32];

	//EndPage
	KIniFile nAutoNeiGua;
	KTabFile nAutoKeepEquipAttr;
	KTabFile mFileItemNameAttr;
	KTabFile nAutom_RedItems;
	KTabFile nAutom_szBlackItems;
	KTabFile nAutoUseItemDouble;
	KTabFile nAutoNeedSell;
	KTabFile nAutoAvoidTeam;
	KTabFile nAutoSkill;

	char nFilePath[256];

	ItemSkill m_nSelMagic[128];
	ItemNameAttr nItemNameAttr[MAX_ITEM_NAME_AND_ATTRIB];
	KKeepItemAttr m_KeepItemAttr[MAX_AUTO_LIST];
	REDITEM m_RedItems[MAX_AUTO_LIST];
	char m_szBlackItems[MAX_AUTO_LIST][64];
	char m_NeedSell[MAX_AUTO_LIST][64];
	char m_UseItemDouble[MAX_AUTO_LIST][64];
	char m_AvoidTeam[MAX_AUTO_LIST][64];
	int   nTempSelItemIndex;
	int   nTempSeltoolIndex;
	int   nTempSeluseIndex;
	int   nLastInvited;
	int   curSelectedIndex;
	int	  nListKickTime[MAX_TEAM_MEMBER];
	int   nLastNumItem;
	int m_nDropIndex;
	int oldSelPage;
	unsigned int m_uLifeTime, m_uManaTime, m_uPoisonTime, m_PortalTime, m_uTTLTime, m_THPTime;
	unsigned int m_uLessTeamMem, m_uKickMem;

	unsigned int m_uMoneyTime;
	unsigned int nUseItemLoopTime;
	unsigned int g_nServiceLoop;

	int m_nLastdZ, m_nLagCount, m_nTotalLagCount; 
	int m_nPreNode, m_nCurNode, m_nCurNodeStep;
	
	int				m_nSupportSkills[MAX_AUTO_STATESKILL];
	KUiSkillData	m_Skills[SKILLTREE_MAX_SKILL_COUNT];
	int   			_sortCount_r;
};	

#endif
