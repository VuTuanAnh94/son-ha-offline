#pragma once
#include "../gamescence/KgameWorldVN.h"
#include "cocos2d.h"

using namespace ui;

enum CITY_MAP_ID
{
	city_phuongtuong = 1,
	city_tuongduong = 78,
	city_bienkinh = 37,
	city_thanhdo = 11,
	city_daily = 162,
	city_duongchau = 80,
	city_laman = 176,
	//Small Towns
	city_longmon = 121,
	city_vinhlac = 99,
	city_balang = 53,
	city_chutien = 100,
	city_giangtan = 20,
	city_thachco = 153,
	city_daohuong = 101,
	city_longtuyen = 174,
	//Ban do Tin su
	city_phongky1 = 387,
	city_phongky2,
	city_phongky3,
	city_sonmieu1,
	city_sonmieu2,
	city_sonmieu3,
	city_baokho1,
	city_baokho2,
	city_baokho3,
	// Vi Son dao
	city_visondao = 342,
	//Khu vuc Bang
	city_banghoimin = 586,
	city_banghoimax = 604,
};

enum UI_TONG_RENAME //doi hieu, nam, nu
{
	UI_TONG_RENAME_BOY = 0,
	UI_TONG_RENAME_GIRL,
	UI_TONG_RENAME_CUSTOM,
};
enum TONG_MEMBER_CHANGE // kick, chuyen vi
{
	UI_TONG_CHANGE_MASTER = 0,
	UI_TONG_CHANGE_KICK,
};

extern KUiPlayerBar* g_UiPlayerBar;

RichText* CustomRichLabel(std::string str, std::string fontName, int fontSize, CCSize size, Color3B baseColor);
string MoneyDescType(int nSeries);