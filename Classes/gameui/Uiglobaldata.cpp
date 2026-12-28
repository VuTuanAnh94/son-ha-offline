
#include "Uiglobaldata.h"
#include "../gamescene/KScenePlaceC.h"
KRoleChiefInfo	m_RoleList[MAX_PLAYER_PER_ACCOUNT];
KItemLink_Bak nlinkItemData;
int   nGlobaluistep = UI_STEP_NONE;
short m_nNumRole  = 0;
m_Choices m_ClientChoices;
int  nPlaceId=-1;
int  _nbPicMapType=0;
int  nNativePlaceId=-1;
RECT maxMapRc;
bool isthisVer=false;
int  nCuraMapIdx=-1;
int  nOpenUiState  = BTN_ITME_NONE;
//int  nDisPlayMoDel = UI_SDISPLAY_MODEL_800;
float  __FontSize=14.0;
ResolutionPolicy  _ShowMoDel = kResolutionShowAll;
int __isAutoAddTong=false;
int __isOpenUseSkill=false;
std::string  _language_FontPath = "";
std::string  _language_FontPath2 = "";
unsigned int m_LeftTime = 0;
unsigned int m_ExtPiont = 0;
unsigned int m_VipType = 0;

float __scaleFactor = 1.0f;

int  __ui_model = UI_MODEL_VN;
int __sound_model = SOUND_MODEL_NOR;

bool  __open_autoact=false;//是否开启自动战斗

int   _ui_store_model =UI_STORE_TYPE_OLD;//储存面板ui类型

bool  _clientOperation=false;//客户端是否有操作了

unsigned char palletes[256][4];

bool _hideBlur = false;

bool bInBackground = false;
bool bSkipBreatheOnce = false;