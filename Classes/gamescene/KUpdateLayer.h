//---------------------------------------------------------------------------
// Sword3 Engine (c) 1999-2000 by Kingsoft
//
// File:	KList.h
// Date:	2000.08.08
// Code:	WangWei(Daphnis)
// Desc:	Header File
//---------------------------------------------------------------------------
#ifndef	KUPDATELAYER_H
#define	KUPDATELAYER_H
#pragma once
//---------------------------------------------------------------------------
#include "cocos2d.h"
#include "ui/UIVideoPlayer.h"
#include "ui/CocosGUI.h"

#include "../engine/KPakList.h"
#include "../engine/KDownLoadFile.h"
USING_NS_CC;
#include "cocos-ext.h"
#include "SimpleAudioEngine.h"
USING_NS_CC_EXT;
#include "../../extensions/assets-manager/ZipArchive.h"
//#include "../network/ODSocket.h"
#include "../network/ClientStage.h"
#include "../network/Thread.h"
#include "LoginDef.h"

//#include "../tools/ZipArchive.h"

#define MUSICLIST_PATH  "data/musiclist.txt"

//using namespace CocosDenshion;

struct Kpaklistdata
{
	char    pakName[128];
	int     _pakreload;
	bool    _isbreak;
};
class KUpdateLayer:public Layer/*, public AssetsManagerDelegateProtocol*/,protected CThread
{
public:
	KUpdateLayer();
	~KUpdateLayer();
	static Scene* scene(){
		Scene* scene = Scene::create();
		scene->addChild(KUpdateLayer::create());
		return scene;
	};

	static KUpdateLayer* create(){
		KUpdateLayer* pLayer = new KUpdateLayer;
		if (pLayer && pLayer->init())
		{
			pLayer->autorelease();
			return pLayer;
		}
		delete pLayer;
		return NULL;
	};
	
	virtual bool init();
	//using CThread::Start;
	//CThread UpThread;
	//virtual void onEnter(); //如果开启 update 失效

	void reset(CCObject* pSender);					// ���ð汾
	void getClientVersion(CCObject* pSender);	    // ��ȡ��ǰ�ͻ��˰汾��
	void checkUpdate(CCObject* pSender);		    // ����Ƿ��а汾����
	void updates(CCObject* pSender);				// ���°汾
	void enterScene(CCObject* pSender);				// ���볡�������δ������Ļ�м����ʾ̾�ŵ�ͼƬ�����º����ʾ��һ��ͼƬ
	//ODSocket * sock_client;
	virtual void update(float delta);
	virtual bool Run();

	cocos2d::extension::ZipArchive m_Za;
	void updateProgress(float dt);
	void complete(float dt);

protected:
	void initDownloadDir();
	void creatDownloadDir(std::string nTempPath);

	void deleteDir(std::string dir);

	downloadFile *downPtr;
	Sprite *m_pLoadBarStart;
	ProgressTimer *m_pLoadBarEnd;

	int m_nAllLoadResources;

	int m_nLoadedResources;
	int m_nLoadedFinish;
    int nPakNumTitle;
    int nPakNumCurTitle;
    
	float m_fProgressIndex;
	LabelTTF *m_pLabelLoading;
	LabelTTF *m_pLabelPercent;
	void    startload();
	void    downLoadAllMapmusic(char *pMusicName,int m_converType=0);
	void    downLoadUiSound(char *pMusicName);
	LabelTTF* m_label;
	Label * mLabel;
	std::string m_downloadDir;
	std::string m_WritablePath;
	void copyData(const char* pFileName);
	int isFileExist(const char* pFileName);
	float GetPercentDownload();	//add by tuanln
	virtual void loadSuccess();
	void loadingCallBack(CCObject *obj);
	void loadingCallBack_new(const char * nFileNane,int nTalSize,int nCurSize);
	enum UpdataState
	{
		STATE_NONE_UP,
		STATE_RUN_UP,
		STATE_FLS_UP,
		STATE_ON_FIEL_UP,
		STATE_ON_URLFIEL_UP,
		STATE_ON_NET_UP,
		STATE_LOAD_LISTDATA,
		STATE_DWON_LISTDATA,
		STATE_LOAD_PAK,
		STATE_LOAD_MUSIC,
		STATE_DWON_MUSIC,
		STATE_DWON_SOUND,
		STATE_NUM_COUNT,
	};
	size_t writelen;
	std::string nCurpFileName;
	int nPakCount;
    char downUrlmask[64];
	int nDownState;
	Kpaklistdata* pListData;
	int  pakDownCount;
	int  isOpenDown;
	//int  pakreload;
	unsigned int errorLoop;
	bool isHaveClient;
	bool isOver;
	bool m_IsInPutIpPadIsOpen;
	void startInPutCallback(Node *pNode);

#ifndef CC_PLATFORM_WIN32
	cocos2d::ui::VideoPlayer *videoPlayer;
	void videoEventCallback(Ref* sender, cocos2d::ui::VideoPlayer::EventType eventType);
#endif
	void videoPlayOverCallback();
    void menuTanCallback(CCObject* pSender);
    CCMenu *operatio_Menu;
	void    mExit(CCObject* pSender);


	bool CheckZipComplete();
	void LoadingResources();
};

#endif
