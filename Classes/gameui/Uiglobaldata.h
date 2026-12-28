//---------------------------------------------------------------------------
#ifndef Uiglobaldata_H
#define Uiglobaldata_H
//---------------------------------------------------------------------------
#pragma warning (disable: 4512)
#pragma warning (disable: 4786)
#pragma warning (disable: 4244)
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
#define INT int
#endif
#define ACC_FILE_PATH    "accinfo.ini"
#define PIONT_YELLOW_SPR "\\Spr\\obj\\box\\YellowPoint.spr"
#define WEATHERID_NOTHING    255
#define    DIR_DOWN        0
#define    DIR_LEFTDOWN    1
#define    DIR_LEFT        2
#define    DIR_LEFTUP        3
#define    DIR_UP            4
#define    DIR_RIGHTUP        5
#define    DIR_RIGHT        6
#define    DIR_RIGHTDOWN    7
//---------------------------------------------------------------------------
/*#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#define ZeroMemory(Destination,Length) memset((Destination),0,(Length))
#endif*/
#define    CLIENT_IP    "FGSQE8WmCkIEMNXIBSlSt0IbCYIbwIHy"
#ifndef ZeroStruct
#define ZeroStruct(buf)                    ZeroMemory(&(buf), sizeof(buf))
#endif

#define MAX_MELEEWEAPON_PARTICULARTYPE_NUM 100   //武器最大限制
#define MAX_RANGEWEAPON_PARTICULARTYPE_NUM 100   //暗器最大限制

#define  SCHEME_INI_AUTO_SETING "jx50ai/autoset/%u_set.ini"
#define  SCHEME_INI_AUTO_ITEM   "jx50ai/equipName.txt"
#define  SCHEME_INI_AUTO_DAOJU  "jx50ai/itemName.txt"
#define  SCHEME_INI_AUTO_USE    "jx50ai/itemUseName.txt"
#define  SCHEME_INI_AUTO_SKILL  "\\settings\\Ai\\skill.txt"
#define  CONTROL_SCALE 0.5
#define     LIFE_TIME_DISTANCE_DEFAULT        50
#define     AUTO_TIME_SAY_DEFAULT          18
#define     LIFE_TIME_USERITEM_DEFAULT        180


#include "cocos2d.h"
//stdio.h 如果没有这个头文件 会出现一些错误 意外类型的xxx 意思就是没有这个类型的 声明
#include "../engine/KbugInfo.h"
#include "../engine/KEngine.h"
#include "../engine/KGbktoUtf8.h"
//#include "KProtocol.h"
//#include "KMagicDesc.h"
#include <map>
#include "../network/ClientStage.h"
#include "../gamescene/LoginDef.h"



//ui选择进入的状态 哪个界面
#define    MAX_PLAYER_PER_ACCOUNT    3
#define    SERVER_IP_MASK    "wNx0j0IA3_13KLLx2z_wbhAsAjD0e76C" //服务器ip
#define    CLIENT_MASK        "0h706ENyd00gTA_vbiASkuQ02sDKnEHi"  //客户端标示
#define CLIENT_VER_FILE "\\Settings\\Ver\\Xfsverjx.ini"

#define CLIENT_UI_SK_LEVEL "CLIENT_UI_SK_LEVEL"          //当前等级
#define CLIENT_UI_SK_NEXTLEVEL "CLIENT_UI_SK_NEXTLEVEL"  //下一个等级
#define CLIENT_UI_SK_LIMIT     "CLIENT_UI_SK_LIMIT"      //技能限制
#define CLIENT_UI_SK_COST_NEILI "CLIENT_UI_SK_COST_NEILI" //消耗内力
#define CLIENT_UI_SK_COST_TILI "CLIENT_UI_SK_COST_TILI"   //消耗体力
#define CLIENT_UI_SK_COST_LIFE "CLIENT_UI_SK_COST_LIFE"   //消耗生命
#define CLIENT_UI_SK_ATTACKRAND "CLIENT_UI_SK_ATTACKRAND" //攻击范围

#define CLIENT_UI_SK_HORSE "CLIENT_UI_SK_HORSE"   //骑马才能使用该技能
#define CLIENT_UI_SK_NOHORSE "CLIENT_UI_SK_NOHORSE" //骑马不能使用该技能

#define CLIENT_UI_SK_ONE "CLIENT_UI_SK_ONE" //第一式
#define CLIENT_UI_SK_TWO "CLIENT_UI_SK_TWO" //第二式
#define CLIENT_UI_SK_THREE "CLIENT_UI_SK_THREE" //第三式
#define CLIENT_UI_SK_FOUR  "CLIENT_UI_SK_FOUR" //第四式

#define CLIENT_UI_SK_NEED "CLIENT_UI_SK_NEED"
#define CLIENT_UI_SK_EXP "CLIENT_UI_SK_EXP"
#define CLIENT_UI_SK_ENC "CLIENT_UI_SK_ENC"
#define CLIENT_UI_SK_NULL "CLIENT_UI_SK_NULL"
#define CLIENT_UI_SK_HURT "CLIENT_UI_SK_HURT"


#define CLIENT_UI_SK_METAL "CLIENT_UI_SK_METAL"
#define CLIENT_UI_SK_MOOD "CLIENT_UI_SK_MOOD"
#define CLIENT_UI_SK_WATER "CLIENT_UI_SK_WATER"
#define CLIENT_UI_SK_FIRE "CLIENT_UI_SK_FIRE"
#define CLIENT_UI_SK_EARTH "CLIENT_UI_SK_EARTH"

#define CLIENT_UI_ITEM_NULL "CLIENT_UI_ITEM_NULL" //未镶嵌
#define CLIENT_UI_ITEM_FOREVER "CLIENT_UI_ITEM_FOREVER"
#define CLIENT_UI_ITEM_BROKEN "CLIENT_UI_ITEM_BROKEN"    //add by tuanln
#define CLIENT_UI_ITEM_COUNT "CLIENT_UI_ITEM_COUNT"
#define CLIENT_UI_ITEM_NEEDFIX "CLIENT_UI_ITEM_NEEDFIX"
#define CLIENT_UI_ITEM_LIFE "CLIENT_UI_ITEM_LIFE"

#define CLIENT_UI_ITEM_SHUXING "CLIENT_UI_ITEM_SHUXING"
#define CLIENT_UI_ITEM_POS_X "CLIENT_UI_ITEM_POS_X"

#define CLIENT_UI_SEX_METAL "CLIENT_UI_SEX_METAL"
#define CLIENT_UI_SEX_WOOD "CLIENT_UI_SEX_WOOD"
#define CLIENT_UI_SEX_WATER "CLIENT_UI_SEX_WATER"
#define CLIENT_UI_SEX_FIRE "CLIENT_UI_SEX_FIRE"
#define CLIENT_UI_SEX_EARTH "CLIENT_UI_SEX_EARTH"
#define CLIENT_UI_BANG "CLIENT_UI_BANG"
#define CLIENT_UI_NOBANG "CLIENT_UI_NOBANG"

#define CLIENT_UI_LOCK_0 "CLIENT_UI_LOCK_0"
#define CLIENT_UI_LOCK_1 "CLIENT_UI_LOCK_1"

#define CLIENT_UI_Unit_1 "CLIENT_UI_Unit_1"
#define CLIENT_UI_Unit_2 "CLIENT_UI_Unit_2"
#define CLIENT_UI_Unit_3 "CLIENT_UI_Unit_3"
#define CLIENT_UI_Unit_4 "CLIENT_UI_Unit_4"
#define CLIENT_UI_Unit_5 "CLIENT_UI_Unit_5"
#define CLIENT_UI_Unit_6 "CLIENT_UI_Unit_6"
#define CLIENT_UI_Unit_7 "CLIENT_UI_Unit_7"
#define CLIENT_UI_Unit_8 "CLIENT_UI_Unit_8"
#define CLIENT_UI_Unit_9 "CLIENT_UI_Unit_9"
#define CLIENT_UI_Unit_10 "CLIENT_UI_Unit_10"
#define CLIENT_UI_Unit_11 "CLIENT_UI_Unit_11"
#define CLIENT_UI_Unit_12 "CLIENT_UI_Unit_12"
#define CLIENT_UI_HAVE_EQ "CLIENT_UI_HAVE_EQ"

#define CLIENT_UI_DYNAMIC_SHOP "CLIENT_UI_DYNAMIC_SHOP"

#define CLIENT_UI_DE_COST_NEILI "CLIENT_UI_DE_COST_NEILI"
#define CLIENT_UI_DE_COST_LIFE "CLIENT_UI_DE_COST_LIFE"
#define CLIENT_UI_DE_COST_TILI "CLIENT_UI_DE_COST_TILI"
#define CLIENT_UI_DE_COST_MONEY "CLIENT_UI_DE_COST_MONEY"

#define CLIENT_UI_DE_SEX_1 "CLIENT_UI_DE_SEX_1"  //男
#define CLIENT_UI_DE_SEX_2 "CLIENT_UI_DE_SEX_2"  //女

#define CLIENT_UI_DE_ERROR "CLIENT_UI_DE_ERROR"
#define CLIENT_UI_DE_ALL "CLIENT_UI_DE_ALL"

#define CLIENT_UI_DE_ADD "CLIENT_UI_DE_ADD"
#define CLIENT_UI_DE_DEL "CLIENT_UI_DE_DEL"


#define CLIENT_UI_WARNING_1 "CLIENT_UI_WARNING_1"
#define CLIENT_UI_WARNING_2 "CLIENT_UI_WARNING_2"
#define CLIENT_UI_WARNING_3 "CLIENT_UI_WARNING_3"
#define CLIENT_UI_WARNING_4 "CLIENT_UI_WARNING_4"
#define CLIENT_UI_WARNING_5 "CLIENT_UI_WARNING_5"

#define CLIENT_CROE_JINMAI_1 "CLIENT_CROE_JINMAI_1" //筋脉
#define CLIENT_CROE_JINMAI_2 "CLIENT_CROE_JINMAI_2" //筋脉
#define CLIENT_CROE_JINMAI_3 "CLIENT_CROE_JINMAI_3" //筋脉

#define CLIENT_UI_MUSIC_O "CLIENT_UI_MUSIC_O"
#define CLIENT_UI_MUSIC_C "CLIENT_UI_MUSIC_C"


struct KItemLink_Bak {
    unsigned int nItemDwIdx;                    //属性类型
    std::string strName;                    //属性参数
    int nColor;

    KItemLink_Bak() {
        strName = "";
        nColor = 0;
        nItemDwIdx = 0;
    };

    void clear() {
        strName = "";
        nColor = 0;
        nItemDwIdx = 0;
    };

    void setName(std::string ver) {
        strName = ver;
    };

    void setID(unsigned int ver) {
        nItemDwIdx = ver;
    };

    void setColor(int ver) {
        nColor = ver;
    };
};

#ifndef WIN32
typedef struct _SYSTEMTIME {
    WORD wYear;
    WORD wMonth;
    WORD wDayOfWeek;
    WORD wDay;
    WORD wHour;
    WORD wMinute;
    WORD wSecond;
    WORD wMilliseconds;
} SYSTEMTIME;
typedef struct _FILETIME {
    DWORD dwLowDateTime;
    DWORD dwHighDateTime;
} FILETIME;
#endif

struct KRoleChiefInfo {
    char Name[NAME_LENGHT];        //姓名
    unsigned char Gender;            //性别	be one of the SSC_CHARACTER_GENDER value
    unsigned char Attribute;        //五行属性
    //	unsigned   short	NativeRevID;
    union { //联合变量 一次只能赋值一个
        unsigned short NativePlaceId;    //出生地ID
        short nLevel;            //等级
    };
};


enum UI_EffectUse_TYPE {
    UI_EffectUse_Auto, //挂机
    UI_EffectUse_Skill, //技能
    UI_EffectUse_Count,
};

enum UI_EffectPic_TYPE {
    UI_EffectPic_Pak_Jpg, //jpg png
    UI_EffectPic_Pak_Png, //jpg png
    UI_EffectPic_Pak_Spr,       //spr
    UI_EffectPic_Pak_None,
};

enum UI_STORE_TYPE {
    UI_STORE_TYPE_OLD,
    UI_STORE_TYPE_NEW,
};

enum UI_STEP_STATE {
    UI_STEP_NONE,
    UI_STEP_STOP,
    UI_STEP_START,
};

enum UI_DISPLAY_MODEL  //display
{
    UI_SDISPLAY_MODEL_800,
    UI_SDISPLAY_MODEL_900,
    UI_SDISPLAY_MODEL_1000,
    UI_SDISPLAY_MODEL_1024,
    UI_SDISPLAY_MODE_COUNT,
};


enum UI_BTN_STATE {
    BTN_STATE_OK = 1,
    BTN_STATE_CLOSE,
    BTN_STATE_COUNT,
};

enum PAK_CONVER_TYPE {
    TYPE_CONVER_ALL = 0,
    TYPE_CONVER_UTF2GBK,
    TYPE_CONVER_GBK2UTF,
    TYPE_CONVER_COUNT,
};

enum UI_EQ_KIND {//游戏ui中的父节点
    UI_EQ_PART_HEAD = 1, //头10
    UI_EQ_PART_BOBY = 6,
    UI_EQ_PART_LEFTHD,
    UI_EQ_PART_RIGTHHD,
    UI_EQ_PART_LEFTHD_W,
    UI_EQ_PART_RIGTHHD_W,
    UI_EQ_PART_HORSE_Q = 13,
    UI_EQ_PART_HORSE_Z,
    UI_EQ_PART_HORSE_H,
    UI_EQ_PART_PIFENG = 17,
    UI_EQ_PART_NPC,
    UI_EQ_PART_NPC_STATE,
    UI_EQ_PART_SHADOW, //Shadow
    UI_NPC_PART_OTHER,
    UI_EQ_PART_COUNT,
};

enum UI_ITEM_DESC_SHOWTPEY {
    ITEM_DESC_TPEY_NONE = 0,
    ITEM_DESC_TPEY_SHOWMONEY, //显示价格的
    ITEM_DESC_TPEY_HAVE_EQ,        //已经装备的显示
    ITEM_DESC_TPEY_LINK,                 //链接
    ITEM_DESC_TPEY_SHOP,               //商店
    ITEM_DESC_TPEY_MASK,               //面具
    ITEM_DESC_TPEY_COUNT,

};

enum BTN_ITME_KIND {
    BTN_ITME_NONE,      //什么都没有
    BTN_ITME_BAOFU,     //包袱
    BTN_ITME_ZIMUDAI,   //字母代
    BTN_ITME_KUOZHAN,   //扩展
    BTN_ITME_GIVE,      //给与
    BTN_ITME_QIANGHUA,  //强化
    BTN_ITME_SKILL,     //技能
    BTN_ITME_SHOP,      //商城
    BTN_ITME_ZHUANGBEI, //装备着的
    BTN_ITME_BAITAN,    //摊位
    BTN_ITME_SAVE,      //储物箱
    BTN_ITME_CHAT,      //互动面板
    BTN_ITME_COM,       //打造
    BTN_ITME_WEN,       //文纲
    BTN_ITME_COUNT,
};


enum PAD_KIND {
    PAD_KIND_ITEM, //名称
    PAD_KIND_ROLE,
    PAD_KIND_ITEMEX,
    PAD_KIND_CHUWUXIANG,
    PAD_KIND_TEAM,
};

enum NPC_PART_OTHER_KEY {
    NPC_NAME, //名称
    NPC_LIFE, //生命条
    NPC_LIFE_BG,
    NPC_TITLE,//称号
    NPC_TONG, //帮会名
    NPC_TIME, //存活时间
    NPC_SEX,  //五行
    PLAYER_AUTO,  //挂机
    PLAYER_TAN,   //摆摊
    PLAYER_PIFENG,   //PIFENG
    PLAYER_SPRCHENGHAO,   //PIFENG
    PLAYER_TITLE,    //TITLE
    PLAYER_REBORN,
    PLAYER_SHOWMSG,
    PLAYER_TAN_ZUO,   //摆摊
    PLAYER_TAN_YOU,   //摆摊
    PLAYER_TAN_CEBTER,   //摆摊
    PLAYER_SIT_HORSE,   //骑马或坐下
    PLAYER_VIP,
    PLAYER_GM,
    KEY_COUNT,
};

enum LOGIN_LOGIC_STATUS//发送的消息
{
    LL_S_IDLE = 0,                    //空闲
    LL_S_WAIT_INPUT_ACCOUNT,        //等待传账号密码
    LL_S_ACCOUNT_CONFIRMING,        //等待账号密码验证
    LL_S_WAIT_ROLE_LIST,            //等待接收角色列表数据
    LL_S_ROLE_LIST_READY,            //角色列表就绪
    LL_S_CREATING_ROLE,                //正在新建角色
    LL_S_WAIT_TO_DEL,                //等待验证删除
    LL_S_DELETING_ROLE,                //正在删除角色
    LL_S_WAIT_TO_LOGIN_GAMESERVER,    //等待登陆游戏服务器
    LL_S_ENTERING_GAME,                //正在进入游戏
    LL_S_IN_GAME,                    //游戏运行时
};

enum LOGIN_LOGIC_RESULT_INFO //返回的消息
{
    LL_R_NOTHING,                    //无结果信息
    LL_R_CONNECT_FAILED,            //连接失败
    LL_R_CONNECT_SERV_BUSY,            //服务器忙
    LL_R_CONNECT_TIMEOUT,            //连接超时未获得响应
    LL_R_ACCOUNT_PWD_ERROR,            //账号/密码错误
    LL_R_ACCOUNT_FREEZE,            //账号冻结
    LL_R_ACCOUNT_LOCKED,            //账号被锁定
    LL_R_INVALID_ROLENAME,            //(新建)角色的名字不合法
    LL_R_SERVER_SHUTDOWN,            //游戏服务器已满或正在维护中
    LL_R_INVALID_PROTOCOLVERSION,    //版本号较旧，需要升级到新的客户端
    LL_R_INVALID_PASSWORD,            //（删除角色时）提供的密码错误
    LL_R_ACCOUNT_CONFIRM_SUCCESS,    //账号验证成功
    LL_R_CREATE_ROLE_SUCCESS,        //创建角色成功
    LL_R_LOGIN_TO_GAMESERVER,        //开始了与游戏世界服务器的连接
    LL_R_ACCOUNT_NOT_ENOUGH_POINT,    //账号点数不足
    LL_R_DENGLUQI_XFSJX,            //专用登录器
    LL_R_WAIGUA_XFSJX,                //外挂检测
    LL_R_CHANNEL_ROLE,              //却换角色
    LL_R_FORBITOPEN_GAMECLIENT,        //限制多开
    LL_R_DIANNAO_GUANLIYUAN,        //管理员身份
    LL_R_OPNE_ACCOUNT,              //打开账号
};


enum BTN_PAGE_COMITEM {
    COMBTN_PAGE_HECHENG = 1,
    COMBTN_PAGE_HECHENG_A,
    COMBTN_PAGE_HECHENG_B,
    COMBTN_PAGE_HECHENG_C,
    COMBTN_PAGE_TIQU,
    COMBTN_PAGE_DAZHAO,
    COMBTN_PAGE_XIANGQIAN,
    COMBTN_PAGE_TUPU,
    COMTN_PAGE_OTHER,
};

enum BTN_PAGE_AUTO {
    AUTOBTN_PAGE_BASE = 1,
    AUTOBTN_PAGE_ART,
    AUTOBTN_PAGE_ITEM_1,
    AUTOBTN_PAGE_ITEM_2,
    AUTOBTN_PAGE_OTHER,
};

enum LIST_VIEW_TAG {
    LIST_VIEW_ITEM = 1,
    LIST_VIEW_TOOL,
    LIST_VIEW_USE,
    LIST_VIEW_OTHER,
};

enum CHECK_BOX_TAG {
    BOX_TAG_BASE = 1,
    BOX_TAG_ART,
    BOX_TAG_ITEM_1,
    BOX_TAG_ITEM_2,
    BOX_TAG_SHIQU,
    BOX_TAG_SAVE_M,
    BOX_TAG_TEAM_1,
    BOX_TAG_TEAM_2,
    BOX_TAG_TEAM_3,
    BOX_TAG_FENJIE,
    BOX_TAG_YANSHI,
    BOX_TAG_YABIAO,
    BOX_TAG_BAOLIU,
    BOX_TAG_USEITEM,
    BOX_TAG_DING,
    BOX_TAG_LUXIAN,
    BOX_TAG_LUZHI,
    BOX_TAG_GENSHUI,
    BOX_TAG_MIAOSHA,
    BOX_TAG_SOUND,
    BOX_TAG_JULI,
    BOX_TAG_SHADOM,
    BOX_TAG_TITLE,
    BOX_TAG_HIDENPC,
    BOX_TAG_HIDEMIS,
    BOX_TAG_HIDEMINMAP,
    BOX_TAG_BG_MUSIC,
    BOX_TAG_TONG_RU,
    BOX_TAG_USE_SKILL,
    BOX_TAG_HIDENAME,
    BOX_TAG_MONEY,
    BOX_TAG_TOOL,
    BOX_TAG_ITEM,
    BOX_TAG_TUPU,
    BOX_TAG_TUPU_ITEM,
    BOX_TAG_SKILL_01,
    BOX_TAG_SKILL_02,
    BOX_TAG_SKILL_03,
    BOX_TAG_SKILL_04,
    BOX_TAG_HIDEBLUR,
    BOX_TAG_OTHER,
};

enum LANGUAGE_KIND   //display
{
    LANGUAGE_KIND_CN = 1,
    LANGUAGE_KIND_VN,
    LANGUAGE_KIND_COUNT,
};

enum UI_MODEL  //display
{
    UI_MODEL_NOR = 0,
    UI_MODEL_CHUANQI,
    UI_MODEL_VN,
    UI_MODEL_COUNT,
};

enum SOUND_MODEL {
    SOUND_MODEL_NOR = 0,
    SOUND_MODEL_FMOD,
    SOUND_MODEL_COUNT,
};

struct nOpenTaskNo {
    int nTaskNo;                      //主任务号
    int nStateTaskNo;              //状态任务号
    int nFinishTaskNo;             //完成任务号
    int nTsakIndex;                  //任务索引

    int nMapIdx;
    int nXpos;
    int nYpos;
};


struct HandNode {
    Node *handItemNode;
    int nItenIndex;
};

struct KLoginServer {
    char Title[32];        //服务器文字说明
    unsigned char Address[4];        //服务器ip地址
};

struct m_Choices {
    char nServerRegionName[128];
    int nServerRegionIndex;            //服务器区域索引
    int nSerNoIndex;
    KLoginServer AccountServer;                //当前使用的服务器
    char Account[32];                //当前账号
    KSG_PASSWORD Password;                    //当前账号的密码
    char szProcessingRoleName[32];    //当前处理的角色的名字
    bool bRememberAccount;            //是否纪录登陆账号
    bool bRememberAll;                //是否纪录全部的登陆选择
    bool bAutoLoginEnable;            //是否允许自动登陆
    bool bIsRoleNewCreated;            //当前角色是否为新建的角色
    bool bLoaded;                    //是否已加载选择纪录
    int nMapidx;
};

extern m_Choices m_ClientChoices;
extern short m_nNumRole;            //角色数量
extern int nGlobaluistep;
extern KRoleChiefInfo m_RoleList[MAX_PLAYER_PER_ACCOUNT];

extern KItemLink_Bak nlinkItemData;

extern int nPlaceId;               //选择的出生地
extern int nNativePlaceId;         //地图编号
extern RECT maxMapRc;
extern int _nbPicMapType;
extern bool isthisVer;
extern int nCuraMapIdx;            //选择的出生地

extern int nOpenUiState;           //打开ui的状态类型

//extern int  nDisPlayMoDel;           //显示模式

extern ResolutionPolicy _ShowMoDel;             //显示模式
extern float __FontSize;

extern int __isAutoAddTong;
extern int __isOpenUseSkill;
//语言
extern std::string _language_FontPath;
extern std::string _language_FontPath2;

extern unsigned int m_LeftTime;
extern unsigned int m_ExtPiont;
extern unsigned int m_VipType;
extern float __scaleFactor; //缩放因子只限制 人物和 技能  光环效果

extern int __ui_model;

extern int __sound_model;

extern bool __open_autoact;//是否开启自动战斗

extern int _ui_store_model;//储存面板ui类型

extern bool _clientOperation;//客户端是否有操作了

extern bool _hideBlur;           //隐藏残影

extern bool bInBackground;
extern bool bSkipBreatheOnce;  


extern unsigned char palletes[256][4];

static string Itoa(int value) {
    std::stringstream in;
    in << value;
    string str = in.str();
    return str;
}

static void
string_replace(std::string &strBig, const std::string &strsrc, const std::string &strdst) {
    std::string::size_type pos = 0;
    std::string::size_type srclen = strsrc.size();
    std::string::size_type dstlen = strdst.size();

    while ((pos = strBig.find(strsrc, pos)) != std::string::npos) {
        strBig.replace(pos, srclen, strdst);
        pos += dstlen;
    }
}

//字符串分割函数
static vector<string> split(string str, string pattern) {
    vector<string> ret;
    if (pattern.empty()) return ret;
    size_t start = 0, index = str.find_first_of(pattern, 0);
    while (index != str.npos) {
        if (start != index)
            ret.push_back(str.substr(start, index - start));
        start = index + 1;
        index = str.find_first_of(pattern, start);
    }
    if (!str.substr(start).empty())
        ret.push_back(str.substr(start));
    return ret;
}


static void addGray(CCSprite *sp) {
    do {
        CCGLProgram *pProgram = CCShaderCache::sharedShaderCache()->programForKey(
                GLProgram::SHADER_NAME_POSITION_GRAYSCALE/*GLProgram::kCCShader_PositionTexture_uColor_gray*/);
        sp->setShaderProgram(pProgram);
        /*CHECK_GL_ERROR_DEBUG();

        sp->getShaderProgram()->addAttribute(GLProgram::ATTRIBUTE_NAME_POSITION, GLProgram::VERTEX_ATTRIB_POSITION);
        sp->getShaderProgram()->addAttribute(GLProgram::ATTRIBUTE_NAME_COLOR, GLProgram::VERTEX_ATTRIB_COLOR);
        sp->getShaderProgram()->addAttribute(GLProgram::ATTRIBUTE_NAME_TEX_COORD, GLProgram::VERTEX_ATTRIB_TEX_COORD);
        CHECK_GL_ERROR_DEBUG();

        sp->getShaderProgram()->link();
        CHECK_GL_ERROR_DEBUG();

        sp->getShaderProgram()->updateUniforms();
        CHECK_GL_ERROR_DEBUG();*/
    } while (0);
}

static void removeGray(CCSprite *sp) {
    do {
        CCGLProgram *pProgram = CCShaderCache::sharedShaderCache()->programForKey(
                GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR);
        sp->setShaderProgram(pProgram);
        //CHECK_GL_ERROR_DEBUG();

        ///*sp->getShaderProgram()->addAttribute(kCCAttributeNamePosition, kCCVertexAttrib_Position);
        //sp->getShaderProgram()->addAttribute(kCCAttributeNameColor, kCCVertexAttrib_Color);
        //sp->getShaderProgram()->addAttribute(kCCAttributeNameTexCoord, kCCVertexAttrib_TexCoords);*/
        //sp->getShaderProgram()->addAttribute(GLProgram::ATTRIBUTE_NAME_POSITION, GLProgram::VERTEX_ATTRIB_POSITION);
        //sp->getShaderProgram()->addAttribute(GLProgram::ATTRIBUTE_NAME_COLOR, GLProgram::VERTEX_ATTRIB_COLOR);
        //sp->getShaderProgram()->addAttribute(GLProgram::ATTRIBUTE_NAME_TEX_COORD, GLProgram::VERTEX_ATTRIB_TEX_COORD);
        //CHECK_GL_ERROR_DEBUG();

        //sp->getShaderProgram()->link();
        //CHECK_GL_ERROR_DEBUG();

        //sp->getShaderProgram()->updateUniforms();
        //CHECK_GL_ERROR_DEBUG();
    } while (0);
}

#endif
