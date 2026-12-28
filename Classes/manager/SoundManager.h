#pragma once
#include "cocos2d.h"
#include <string>

#ifndef WIN32
#include "common.h"
#endif

#include "../../fmod/api/inc/fmod.hpp"
//#include "fmod.hpp"

using namespace std;
USING_NS_CC;

const char bmg_intro[] = "Log-in-long2.ogg";
const char bmg_select[] = "main_theme.ogg";
const char bmg_field[] = "Field2.ogg";
const char bmg_gameover[] = "game over2.ogg";
const char HeroLogin_ground[] = "HeroLogin.ogg";
const char HeroHeroLogout_ground[] = "HeroLogout.ogg";
const char Protechny_ground[] = "newysound-mix.ogg"; //�̻�����

const char heroshield_ground[] = "hero-shield.ogg"; //�����������?

const char SelectBoxFlash_ground[] = "SelectBoxFlash.ogg"; //�㱦������

const char Openbox_ground[] = "Openbox.ogg"; //�򿪱�������

const char longswordhit_ground[] = "longsword-hit.ogg"; //����ն 20080302

const char powerup_ground[] = "powerup.ogg";  //������������ 20080311

const char darewin_ground[] = "dare-win.ogg"; //�����ڶ�������

const char spring_ground[] = "spring.ogg"; //Ȫˮ���� 20080624

const char Protechny_ground2[] = "box2exchange.ogg"; //ץ������

const char Flight_ground[] = "cyclone.ogg";//���е�����

const char Flashbox[] = "Flashbox.ogg";
const char Magic134round[] = "qianxing_shifang.ogg";//Ǳ��

const char Magic134round_1[] = "qianxing_run.ogg";//Ǳ��

const char Magic135round[] = "yanlongbo.ogg";//������

const char Magic137round[] = "shuangyue.ogg";//˪��

const char Magic138round[] = "huoliankuangwu.ogg";//��������

const char Magic141round[] = "rushhit.ogg";//���鲽

const char Magic141round_1[] = "rushmove.ogg";//���鲽

const int s_walk_ground_l = 1;
const int s_walk_ground_r = 2;
const int s_run_ground_l = 3;
const int s_run_ground_r = 4;
const int s_walk_stone_l = 5;
const int s_walk_stone_r = 6;
const int s_run_stone_l = 7;
const int s_run_stone_r = 8;
const int s_walk_lawn_l = 9;
const int s_walk_lawn_r = 10;
const int s_run_lawn_l = 11;
const int s_run_lawn_r = 12;
const int s_walk_rough_l = 13;
const int s_walk_rough_r = 14;
const int s_run_rough_l = 15;
const int s_run_rough_r = 16;
const int s_walk_wood_l = 17;
const int s_walk_wood_r = 18;
const int s_run_wood_l = 19;
const int s_run_wood_r = 20;
const int s_walk_cave_l = 21;
const int s_walk_cave_r = 22;
const int s_run_cave_l = 23;
const int s_run_cave_r = 24;
const int s_walk_room_l = 25;
const int s_walk_room_r = 26;
const int s_run_room_l = 27;
const int s_run_room_r = 28;
const int s_walk_water_l = 29;
const int s_walk_water_r = 30;
const int s_run_water_l = 31;
const int s_run_water_r = 32;
const int s_hit_short = 50;
const int s_hit_wooden = 51;
const int s_hit_sword = 52;
const int s_hit_do = 53;
const int s_hit_axe = 54;
const int s_hit_club = 55;
const int s_hit_long = 56;
const int s_hit_fist = 57;
const int s_struck_short = 60;
const int s_struck_wooden = 61;
const int s_struck_sword = 62;
const int s_struck_do = 63;
const int s_struck_axe = 64;
const int s_struck_club = 65;
const int s_struck_body_sword = 70;
const int s_struck_body_axe = 71;
const int s_struck_body_longstick = 72;
const int s_struck_body_fist = 73;
const int s_struck_armor_sword = 80;
const int s_struck_armor_axe = 81;
const int s_struck_armor_longstick = 82;
const int s_struck_armor_fist = 83;

//s_powerup_man         = 80;
//s_powerup_woman       = 81;
//s_die_man             = 82;
//s_die_woman           = 83;
//s_struck_man          = 84;
//s_struck_woman        = 85;
//s_firehit             = 86;
//s_struck_magic        = 90;

const int s_strike_stone = 91;
const int s_drop_stonepiece = 92;
const int s_rock_door_open = 100;
const int s_intro_theme = 102;
const int s_meltstone = 101;
const int s_main_theme = 102;
const int s_norm_button_click = 103;
const int s_rock_button_click = 104;
const int s_glass_button_click = 105;
const int s_money = 106;
const int s_eat_drug = 107;
const int s_click_drug = 108;
const int s_spacemove_out = 109;
const int s_spacemove_in = 110;
const int s_click_weapon = 111;
const int s_click_armor = 112;
const int s_click_ring = 113;
const int s_click_armring = 114;
const int s_click_necklace = 115;
const int s_click_helmet = 116;
const int s_click_grobes = 117;
const int s_itmclick = 118;
const int s_yedo_man = 130;
const int s_yedo_woman = 131;
const int s_longhit = 132;
const int s_widehit = 133;
const int s_rush_l = 134;
const int s_rush_r = 135;
const int s_firehit_ready = 136;
const int s_firehit = 137;
const int s_man_struck = 138;
const int s_wom_struck = 139;
const int s_man_die = 144;
const int s_wom_die = 145;
extern int s_FireFlower_1;
extern int s_FireFlower_2;
extern int s_FireFlower_3;
extern int s_HeroLogIn;
extern int s_HeroLogOut;
extern int s_hero_shield;
extern int s_SelectBoxFlash;
extern int s_Flashbox;
extern int s_Openbox;
extern int s_powerup;
extern int s_hit_ZRJF_M;
extern int s_hit_ZRJF_w;
extern int s_cboZs1_start_m;
extern int s_cboZs1_start_w;
extern int s_cboZs2_start;
extern int s_cboZs3_start_m;
extern int s_cboZs3_start_w;
extern int s_cboZs4_start;
extern int s_cboFs1_start;
extern int s_cboFs1_target;
extern int s_cboFs2_start;
extern int s_cboFs2_target;
extern int s_cboFs3_start;
extern int s_cboFs3_target;
extern int s_cboFs4_start;
extern int s_cboFs4_target;
extern int s_cboDs1_start;
extern int s_cboDs1_target;
extern int s_cboDs2_start;
extern int s_cboDs2_target;
extern int s_cboDs3_start;
extern int s_cboDs3_target;
extern int s_cboDs4_start;
extern int s_cboDs4_target;

class SoundManager
{
public:
	SoundManager();
	~SoundManager();
private:
	static SoundManager* _instance;
public:
	static SoundManager* GetInstance();

	void Init();

	void PlaySound(int idx);
	void MyPlaySound(string fileName);
	void MyStopSound(string fileName);

	void LoadSoundList(string flname);

	FMOD::Sound* AddSound(string filename);

	void ReleaseSound();

	FMOD::System     *m_fmodSystem;
	unsigned int      m_version;

	map<string ,FMOD::Sound*> m_soundObjList;
	map<string, FMOD::Channel*> m_soundChannel;
	vector<FMOD::Sound*> m_waitReleaseList;

	map<int, string> m_soundList;
	FMOD::Channel    *m_channel;
	FMOD_RESULT       m_result;
	void             *m_extradriverdata;

	int m_nNewsound;
	float volume;
};

