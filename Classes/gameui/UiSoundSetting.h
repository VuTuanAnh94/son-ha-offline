/*****************************************************************************************
//	界面声音
//	Copyright : Kingsoft 2003
//	Author	:   Wooy(Wu yue)
//	CreateTime:	2003-5-15
------------------------------------------------------------------------------------------
*****************************************************************************************/
#pragma once

#define	SOUND_SETTING_FILE	"\\Settings\\SoundList.txt"

enum UI_SOUND_INDEX_UI
{
	UI_SI_WND_OPENCLOSE = 0,	//弹出或关闭界面时刷的一声
	UI_SI_POPUP_OUTGAME_WND,	//进入游戏外的界面的声音
	UI_SI_OVER_OUTGAME_WND_BTN,	//鼠标移动到游戏外的界面的按钮上
	UI_SI_PICKPUT_ITEM,			//拿起或放置道具到物品拦时的声音
	UI_SI_PLAYER_ATTRIB,		//选人及五行属性声音
	UI_SI_FRIEND_ONLINE,		//好友上线提示声
	UI_SI_USE_CBAY,		//add by tuanln
	UI_SI_USE_ITEM,		//add by tuanln use item
	UI_SOUND_COUNT
};



enum UI_SOUND_INDEX_GAME
{
	GAME_SI_ITEM_LOSE = 0,	    //道具从空中掉到地上的风声
	GAME_SI_EQ_LOSE_Y,	        //衣服掉落的声音
	GAME_SI_EQ_LOSE_W,	        //武器掉落的声音
	GAME_SI_EQ_LOSE_S,			//饰品掉落的声音 
	GAME_SI_EQ_LOSE_YZ,         //银子掉落的声音 
	GAME_SI_EQ_LOSE_QT,		    //其他物品掉落的声音
	GAME_SI_EQ_UP_W,		    //装备武器时的声音
	GAME_SI_EQ_UP_Y,            //装备衣服时的声音
	GAME_SI_EQ_UP_S,            //装备饰品的声音 
	GAME_SI_EQ_UP_LEVEL,        //人物升级声音
	GAME_SI_EQ_UP_SKILL,        //人物学会武功声音
	GAME_SI_OPEN_BOX,           //打开箱子声
	GAME_SI_CLOSE_BOX,          //关闭箱子声
	GAME_SI_USE_ITEM,           //使用物品的声音
	GAME_SOUND_COUNT
};

bool UiSoundLoadSetting();		//载入设定
void UiSoundPlay_Game(UI_SOUND_INDEX_GAME eIndex);
void UiSoundPlay_Ui(UI_SOUND_INDEX_UI eIndex);	//播放指定的声音
void UiSoundPlay(char* SoundFileName);	    //播放指定的声音
