/*****************************************************************************************
//	????????
//	Copyright : Kingsoft 2003
//	Author	:   Wooy(Wu yue)
//	CreateTime:	2003-5-15
*****************************************************************************************/
#include "../gamecore/KCore.h"
#include "../engine/KIniFile.h"
#include "UiSoundSetting.h"
#include "../gamecore/coreshell.h"
//extern iCoreShell*	g_pCoreShell;

static char s_SoundFileName_ui[UI_SOUND_COUNT][80] = 
{
	"",
	"",
	"",
	"",
	"",
	"",
};

static char s_SoundFileName_game[UI_SOUND_COUNT+8][80] = 
{
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
	"",
};

//?????څ
bool UiSoundLoadSetting()
{
	KIniFile	Setting;
	if (!Setting.Load(SOUND_SETTING_FILE))
		return false;
	char szSection[8];
	int i;
	for (i = 0; i < (int)UI_SOUND_COUNT; i++)
	{

		t_sprintf(szSection,"%d", i);
		Setting.GetString("Ui", szSection, "", s_SoundFileName_ui[i], sizeof(s_SoundFileName_ui[i]));
		std::string tempPath =s_SoundFileName_ui[i];
		size_t pos=0;
#ifdef WIN32
		pos = tempPath.find_first_of("\\");	
#else
		pos = tempPath.find_first_of("/");
#endif
		std::string Path = tempPath.substr(pos+1, tempPath.length());  //????? ???????
		t_sprintf(s_SoundFileName_ui[i], "%s", Path.c_str());
		__replaceNmae(s_SoundFileName_ui[i]);
	}

	for (i = 0; i < (int)UI_SOUND_COUNT+8; i++)
	{

		t_sprintf(szSection,"%d", i);
		Setting.GetString("Game", szSection, "", s_SoundFileName_game[i], sizeof(s_SoundFileName_game[i]));
		std::string tempPath =s_SoundFileName_game[i];
		size_t pos=0;
#ifdef WIN32
		pos = tempPath.find_first_of("\\");	
#else
		pos = tempPath.find_first_of("/");
#endif
		std::string Path = tempPath.substr(pos+1, tempPath.length());  //????? ???????
		t_sprintf(s_SoundFileName_game[i], "%s", Path.c_str());
		__replaceNmae(s_SoundFileName_game[i]);
	}

	Setting.Clear();

	return true;
}

//?????????????
void UiSoundPlay_Game(UI_SOUND_INDEX_GAME eIndex)
{
	if  (__pSound)
	{
		char nTempPaht[256];
		t_sprintf(nTempPaht,"%s%s",m_SDcardDirPath.c_str(),s_SoundFileName_game[eIndex]);
		__pSound->playEffect(nTempPaht,false);
	}
}

//?????????????
void UiSoundPlay_Ui(UI_SOUND_INDEX_UI eIndex)
{
	if  (__pSound)
	{
		char nTempPaht[256];
		t_sprintf(nTempPaht,"%s%s",m_SDcardDirPath.c_str(),s_SoundFileName_ui[eIndex]);
		__pSound->playEffect(nTempPaht,false);
	}
}

//?????????????
void UiSoundPlay(char* SoundFileName)
{
	if  (__pSound)
		__pSound->playEffect(SoundFileName,false);
}
