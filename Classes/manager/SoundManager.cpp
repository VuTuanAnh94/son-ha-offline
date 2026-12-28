#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "SoundManager.h"
#include "SimpleAudioEngine.h"
//#include "../common/MShare.h"

int s_FireFlower_1 = -1;
int s_FireFlower_2 = -1;
int s_FireFlower_3 = -1;
int s_HeroLogIn = -1;
int s_HeroLogOut = -1;
int s_hero_shield = -1;
int s_SelectBoxFlash = -1;
int s_Flashbox = -1;
int s_Openbox = -1;
int s_powerup = -1;
int s_hit_ZRJF_M = -1;
int s_hit_ZRJF_w = -1;
int s_cboZs1_start_m = -1;
int s_cboZs1_start_w = -1;
int s_cboZs2_start = -1;
int s_cboZs3_start_m = -1;
int s_cboZs3_start_w = -1;
int s_cboZs4_start = -1;
int s_cboFs1_start = -1;
int s_cboFs1_target = -1;
int s_cboFs2_start = -1;
int s_cboFs2_target = -1;
int s_cboFs3_start = -1;
int s_cboFs3_target = -1;
int s_cboFs4_start = -1;
int s_cboFs4_target = -1;
int s_cboDs1_start = -1;
int s_cboDs1_target = -1;
int s_cboDs2_start = -1;
int s_cboDs2_target = -1;
int s_cboDs3_start = -1;
int s_cboDs3_target = -1;
int s_cboDs4_start = -1;
int s_cboDs4_target = -1;


SoundManager* SoundManager::_instance = NULL;

SoundManager* SoundManager::GetInstance()
{
	if (_instance == NULL)
		_instance = new SoundManager();
	return _instance;
}

void SoundManager::Init()
{
	/*
		Create a System object and initialize
	*/
	m_result = FMOD::System_Create(&m_fmodSystem);
	m_result = m_fmodSystem->getVersion(&m_version);

	m_result = m_fmodSystem->init(32, FMOD_INIT_NORMAL, m_extradriverdata);

}

SoundManager::SoundManager()
{
	m_nNewsound = 0;
	m_fmodSystem = NULL;
	m_version = 0;
	m_channel = NULL;
	m_result = FMOD_RESULT_FORCEINT;
	m_extradriverdata = 0;
	m_soundObjList.clear();
	m_soundList.clear();
	m_soundChannel.clear();
	m_waitReleaseList.clear();
	volume = 0.5f;  // 初始音量50%
	Init();
}


SoundManager::~SoundManager()
{
}

void SoundManager::PlaySound(int idx)
{
	try
	{
		if (_openSound)
		{
			if ((idx >= 0) && (idx < m_nNewsound))
			{
				if (m_soundList[idx] != "")
				{
					if (m_soundObjList.find(m_soundList[idx]) == m_soundObjList.end())
					{//如果不存在 就添加
						string resPath =  FileUtils::getInstance()->getWritablePath();
						bool isExist = FileUtils::getInstance()->isFileExist(resPath+"ogg/"+m_soundList[idx]);
						if (isExist)
						{
							FMOD::Sound* tmpSound = AddSound(m_soundList[idx]);
							
							if (tmpSound != nullptr)
							{
								m_result = m_fmodSystem->playSound(tmpSound, NULL, false, NULL);
								m_fmodSystem->update();
							}
						}
					}
					else
					{
						m_result = m_fmodSystem->playSound(m_soundObjList[m_soundList[idx]], NULL, false, NULL);
						
						m_fmodSystem->update();
					}
				}
			}
		}
	}
	catch (...)
	{
		log("PlaySound");
	}
}

void SoundManager::MyPlaySound(string fileName)
{
	if (_openSound)
	{
#ifndef WIN32
		__replaceNmae((char *)fileName.c_str());
#endif
		if (m_soundObjList.find(fileName) == m_soundObjList.end())
		{//如果没有
			string resPath = m_SDcardDirPathNoLine + fileName;//FileUtils::getInstance()->getWritablePath();
			//bool isExist = FileUtils::getInstance()->isFileExist(resPath/*+"ogg"*/+fileName);
		//	MessageBox(resPath.c_str(), "MyPlaySound-111");
			if (g_isFileExist(resPath.c_str()))
			{
				FMOD::Sound* tmpSound = AddSound(fileName);
				if (tmpSound)
				{
				//	MessageBox(resPath.c_str(), "MyPlaySound-333");
					FMOD::Channel* channel = NULL;
					m_result = m_fmodSystem->playSound(tmpSound, NULL, false, &channel);

					if (channel)
						channel->setVolume(volume);

					m_soundChannel.insert(pair<string, FMOD::Channel*>(fileName, channel));
					m_fmodSystem->update();
				}
			}
		}
		else
		{
			//MessageBox(fileName.c_str(), "MyPlaySound");
			FMOD::Channel* channel = NULL;
			m_result = m_fmodSystem->playSound(m_soundObjList[fileName], NULL, false, &channel);
			
			if (channel)
				channel->setVolume(volume);

			FMOD::Channel* temp = m_soundChannel[fileName];
			if (temp)
				m_soundChannel[fileName] = channel;
			else
				m_soundChannel.insert(pair<string, FMOD::Channel*>(fileName, channel));

			m_fmodSystem->update();
		}
	}
}

void SoundManager::MyStopSound(string fileName)
{

#ifndef WIN32
	__replaceNmae((char *)fileName.c_str());
#endif

	if (m_soundChannel.find(fileName) == m_soundChannel.end())
	{
		return;
	}
	else
	{
		m_soundChannel[fileName]->stop();
	}
}

void SoundManager::LoadSoundList(string flname)
{
	unsigned char* fhandle = NULL;
	bool isExist = FileUtils::getInstance()->isFileExist(flname);
	if (isExist)
	{
		ssize_t size = 0;
		fhandle = FileUtils::getInstance()->getFileData(flname, "rb", &size);
		string sfile = (char*)fhandle;
		delete[] fhandle;
		fhandle = NULL;
		vector<string> strlist = split(sfile, "\r\n");
		for (int i = 0; i < strlist.size();i++)
		{
			vector<string> sslist = split(strlist[i], ":\t");
			if (sslist.size() > 1)
			{
				m_soundList.insert(pair<int, string>(atoi(sslist[0].c_str()), sslist[1]));
			}
			else
			{
				m_soundList.insert(pair<int, string>(atoi(sslist[0].c_str()), ""));
			}
		}
		map<int, string>::iterator it2 = m_soundList.end();
		it2--;
		log("%d", it2->first);
		m_nNewsound = it2->first;
		m_nNewsound++;

		m_soundList.insert(pair<int, string>(m_nNewsound,"newysound1.ogg")); //+0
		m_soundList.insert(pair<int, string>(m_nNewsound + 1,"newysound2.ogg")); //+1
		m_soundList.insert(pair<int, string>(m_nNewsound + 2,"newysound-mix.ogg")); //+2
		m_soundList.insert(pair<int, string>(m_nNewsound + 3,"HeroLogin.ogg")); //+3
		m_soundList.insert(pair<int, string>(m_nNewsound + 4,"HeroLogout.ogg")); //+4
		m_soundList.insert(pair<int, string>(m_nNewsound + 5,"S1-1.ogg")); //+5
		m_soundList.insert(pair<int, string>(m_nNewsound + 6,"S1-2.ogg")); //+6
		m_soundList.insert(pair<int, string>(m_nNewsound + 7,"S1-3.ogg")); //+7
		m_soundList.insert(pair<int, string>(m_nNewsound + 8,"Openbox.ogg")); //+8
		m_soundList.insert(pair<int, string>(m_nNewsound + 9, SelectBoxFlash_ground)); //+9 //点宝箱声音
		m_soundList.insert(pair<int, string>(m_nNewsound + 10, Flashbox)); //+10
		m_soundList.insert(pair<int, string>(m_nNewsound + 11, heroshield_ground)); //+11
		m_soundList.insert(pair<int, string>(m_nNewsound + 12,"powerup.ogg")); //+12
		m_soundList.insert(pair<int, string>(m_nNewsound + 13,"M56-0.ogg")); //+13
		m_soundList.insert(pair<int, string>(m_nNewsound + 14,"M56-3.ogg")); //+14
		m_soundList.insert(pair<int, string>(m_nNewsound + 15,"cboZs1_start_m.ogg")); //+15
		m_soundList.insert(pair<int, string>(m_nNewsound + 16,"cboZs1_start_w.ogg")); //+16
		m_soundList.insert(pair<int, string>(m_nNewsound + 17,"cboZs2_start.ogg")); //+17
		m_soundList.insert(pair<int, string>(m_nNewsound + 18,"cboZs3_start_m.ogg")); //+18
		m_soundList.insert(pair<int, string>(m_nNewsound + 19,"cboZs3_start_w.ogg")); //+19
		m_soundList.insert(pair<int, string>(m_nNewsound + 20,"cboZs4_start.ogg")); //+20
		m_soundList.insert(pair<int, string>(m_nNewsound + 21,"cboFs1_start.ogg")); //+21
		m_soundList.insert(pair<int, string>(m_nNewsound + 22,"cboFs1_target.ogg")); //+22
		m_soundList.insert(pair<int, string>(m_nNewsound + 23,"cboFs2_start.ogg")); //+23
		m_soundList.insert(pair<int, string>(m_nNewsound + 24,"cboFs2_target.ogg")); //+24
		m_soundList.insert(pair<int, string>(m_nNewsound + 25,"cboFs3_start.ogg")); //+25
		m_soundList.insert(pair<int, string>(m_nNewsound + 26,"cboFs3_target.ogg")); //+26
		m_soundList.insert(pair<int, string>(m_nNewsound + 27,"cboFs4_start.ogg")); //+27
		m_soundList.insert(pair<int, string>(m_nNewsound + 28,"cboFs4_target.ogg")); //+28
		m_soundList.insert(pair<int, string>(m_nNewsound + 29,"cboDs1_start.ogg")); //+29
		m_soundList.insert(pair<int, string>(m_nNewsound + 30,"cboDs1_target.ogg")); //+30
		m_soundList.insert(pair<int, string>(m_nNewsound + 31,"cboDs2_start.ogg")); //+31
		m_soundList.insert(pair<int, string>(m_nNewsound + 32,"cboDs2_target.ogg")); //+32
		m_soundList.insert(pair<int, string>(m_nNewsound + 33,"cboDs3_start.ogg")); //+33
		m_soundList.insert(pair<int, string>(m_nNewsound + 34,"cboDs3_target.ogg")); //+34
		m_soundList.insert(pair<int, string>(m_nNewsound + 35,"cboDs4_start.ogg")); //+35
		m_soundList.insert(pair<int, string>(m_nNewsound + 36,"cboDs4_target.ogg")); //+36

		s_FireFlower_1 = m_nNewsound;
		s_FireFlower_2 = m_nNewsound + 1;
		s_FireFlower_3 = m_nNewsound + 2;
		s_HeroLogIn = m_nNewsound + 3;
		s_HeroLogOut = m_nNewsound + 4;
		s_Openbox = m_nNewsound + 8;
		s_SelectBoxFlash = m_nNewsound + 9;
		s_Flashbox = m_nNewsound + 10;
		s_hero_shield = m_nNewsound + 11;
		s_powerup = m_nNewsound + 12;
		s_hit_ZRJF_M = m_nNewsound + 13;
		s_hit_ZRJF_w = m_nNewsound + 14;
		s_cboZs1_start_m = m_nNewsound + 15;
		s_cboZs1_start_w = m_nNewsound + 16;
		s_cboZs2_start = m_nNewsound + 17;
		s_cboZs3_start_m = m_nNewsound + 18;
		s_cboZs3_start_w = m_nNewsound + 19;
		s_cboZs4_start = m_nNewsound + 20;
		s_cboFs1_start = m_nNewsound + 21;
		s_cboFs1_target = m_nNewsound + 22;
		s_cboFs2_start = m_nNewsound + 23;
		s_cboFs2_target = m_nNewsound + 24;
		s_cboFs3_start = m_nNewsound + 25;
		s_cboFs3_target = m_nNewsound + 26;
		s_cboFs4_start = m_nNewsound + 27;
		s_cboFs4_target = m_nNewsound + 28;
		s_cboDs1_start = m_nNewsound + 29;
		s_cboDs1_target = m_nNewsound + 30;
		s_cboDs2_start = m_nNewsound + 31;
		s_cboDs2_target = m_nNewsound + 32;
		s_cboDs3_start = m_nNewsound + 33;
		s_cboDs3_target = m_nNewsound + 34;
		s_cboDs4_start = m_nNewsound + 35;
		s_cboDs4_target = m_nNewsound + 36;
		m_nNewsound = m_nNewsound + 37;
	}
}

FMOD::Sound* SoundManager::AddSound(string filename)
{
	FMOD::Sound* tmpSound = NULL;
	ssize_t size;
	string resPath = m_SDcardDirPathNoLine + filename; // /*FileUtils::getInstance()->getWritablePath()+ "ogg"*/
	m_result = m_fmodSystem->createSound(resPath.c_str(), FMOD_DEFAULT, 0, &tmpSound);  //FMOD_DEFAULT
	//log("result:%d", m_result);
	//m_result = m_fmodSystem->createStream(resPath.c_str(), FMOD_DEFAULT, 0, &tmpSound);
   // MessageBox(resPath.c_str(),"AddSound--2222");
	if (FMOD_OK == m_result)
    {
		tmpSound->setMode(FMOD_LOOP_OFF);
		m_soundObjList.insert(pair<string, FMOD::Sound *>(filename, tmpSound)); //+0
		return tmpSound;
	}
	return NULL;
}

void SoundManager::ReleaseSound()
{
	//判断是否播放完毕  完毕的都释放
	for (int i =0; i < m_waitReleaseList.size();i++)
	{
		//m_waitReleaseList[i]
	}
	
}
