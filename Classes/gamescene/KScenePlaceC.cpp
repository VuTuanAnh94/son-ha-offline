// ������ͼ���ͻ��˰棩
// Copyright : Kingsoft 2002
// Author    : Wooy (wu yue)
// CreateTime: 2002-11-11
// ---------------------------------------------------------------------------------------
// ***************************************************************************************
#include "../gamecore/KCore.h"
#include "../engine/KEngine.h"
#include "KScenePlaceC.h"
//#include <crtdbg.h>
#include "KIpotLeaf.h"
#include "SceneMath.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/Kplayer.h"
#include "../gamecore/ImgRef.h"
//#include "../../Represent/iRepresent/iRepresentShell.h"
#include "../engine/Text.h"
#include "ObstacleDef.h"
#include <math.h>
#include "../gamecore/ImgRef.h"
//�����ӵ�
#include "../gamecore/KSubWorld.h"



#ifndef WIN32
#include <assert.h>
#endif

//#include "KSubWorldSet.h"
extern KImageStore2 m_ImageStore;
//	bool		g_bShowGameInfo = FALSE;	    //�Ƿ���ʾ��Ϸ����������Ϣ  ����ģʽ��ʾ����
	int			g_nMapIndex = 0;			    //����������ֵ
	//int			g_bShowObstacle = FALSE;		//�Ƿ���ʾ�ϰ�
//	bool        g_iShowPaint    = FALSE;
//#endif
KScenePlaceC	g_ScenePlace;
//====�Ƿ�Ԥ���Ƶر��====
static bool		l_bPrerenderGround = TRUE;	///TURE

//�ڷų�����ͼ�ļ���Ŀ¼
#define	ALL_PALCE_ROOT_FOLDER	"\\maps"
//�ж��������������Ƿ������Խ�������Ϊ���ĵ�һ����Χ��
#define INSIDE_AREA(h, v, range)	\
	( ((h) - m_FocusRegion.x) * ((h) - m_FocusRegion.x) <= (range * range) &&   \
		((v) - m_FocusRegion.y) * ((v) - m_FocusRegion.y) <= (range * range) )

#define GET_IN_PROCESS_AREA_REGION(h, v)		\
	( m_pInProcessAreaRegions[((v) - m_FocusRegion.y + 1) * SPWP_PROCESS_RANGE + (h) - m_FocusRegion.x + 1])

//***********************************************************************************************
// EnvironmentLight���ʵ��
DWORD ChaZhiColor(KLColor &cLight1, KLColor &cLight2, float f2)
{
	if(f2 < 0.0f || f2 > 1.0f)
		return 0xff000000;

	float f1 = 1.0f - f2;
	unsigned int r, g, b;
	r = (unsigned int)(cLight2.r * f2 + cLight1.r * f1);
	g = (unsigned int)(cLight2.g * f2 + cLight1.g * f1);
	b = (unsigned int)(cLight2.b * f2 + cLight1.b * f1);
	return 0xff000000 | (r<<16) | (g<<8) | b;
}

EnvironmentLight::EnvironmentLight()
{
	for(int i=0; i<7; i++)
		m_cLight[i].r = m_cLight[i].g = m_cLight[i].b = 0x00000040;

	m_cLight[0].r = 0x18, m_cLight[0].g = 0x18, m_cLight[0].b = 0x18;
	m_cLight[1].r = 0x18, m_cLight[1].g = 0x18, m_cLight[1].b = 0x28;
	m_cLight[2].r = 0x38, m_cLight[2].g = 0x38, m_cLight[2].b = 0x3b;
	m_cLight[3].r = 0x40, m_cLight[3].g = 0x40, m_cLight[3].b = 0x40;
	m_cLight[4].r = 0x58, m_cLight[4].g = 0x58, m_cLight[4].b = 0x58;
	m_cLight[5].r = 0x38, m_cLight[5].g = 0x30, m_cLight[5].b = 0x28;
	m_cLight[6].r = 0x30, m_cLight[6].g = 0x2a, m_cLight[6].b = 0x28;
}

// ���õ�nIdx����ɫ
void EnvironmentLight::SetLight(const KLColor &cLight, int nIdx)
{
	m_cLight[nIdx] = cLight;
}

// ���õ�nIdx����ɫ
void EnvironmentLight::SetLight(BYTE r, BYTE g, BYTE b, int nIdx)
{
	m_cLight[nIdx].r = r;
	m_cLight[nIdx].g = g;
	m_cLight[nIdx].b = b;
}

// ��������7����ɫ
void EnvironmentLight::SetLight(KLColor *pLight)
{
	for(int i=0; i<7; i++)
		m_cLight[i] = pLight[i];
}

// ȡ�þ�һ�쿪ʼnMinutes����ʱ�Ļ�������ɫ
DWORD EnvironmentLight::GetEnvironmentLight(int nMinutes)
{
	if(nMinutes < 660)
	{
		if(nMinutes < 300)
		{
			if(nMinutes >= 0 && nMinutes < 60)
				return m_cLight[0].GetColor();
			else if(nMinutes >= 60 && nMinutes < 180)
				return ChaZhiColor(m_cLight[0], m_cLight[1], (nMinutes - 60) / 120.0f);
			else if(nMinutes >= 180 && nMinutes < 300)
				return m_cLight[1].GetColor();
		}
		else
		{
			if(nMinutes >= 300 && nMinutes < 420)
				return ChaZhiColor(m_cLight[1], m_cLight[2], (nMinutes - 300) / 120.0f);
			else if(nMinutes >= 420 && nMinutes < 540)
				return ChaZhiColor(m_cLight[2], m_cLight[3], (nMinutes - 420) / 120.0f);
			else if(nMinutes >= 540 && nMinutes < 660)
				return ChaZhiColor(m_cLight[3], m_cLight[4], (nMinutes - 540) / 120.0f);
		}
	}
	else
	{
		if(nMinutes < 1020)
		{
			if(nMinutes >= 660 && nMinutes < 780)
				return m_cLight[4].GetColor();
			else if(nMinutes >= 780 && nMinutes < 900)
				return ChaZhiColor(m_cLight[4], m_cLight[3], (nMinutes - 780) / 120.0f);
			else if(nMinutes >= 900 && nMinutes < 1020)
				return ChaZhiColor(m_cLight[3], m_cLight[5], (nMinutes - 900) / 120.0f);
		}
		else
		{
			if(nMinutes >= 1020 && nMinutes < 1140)
				return ChaZhiColor(m_cLight[5], m_cLight[6], (nMinutes - 1020) / 120.0f);
			else if(nMinutes >= 1140 && nMinutes < 1260)
				return ChaZhiColor(m_cLight[6], m_cLight[0], (nMinutes - 1140) / 120.0f);
			else if(nMinutes >= 1260 && nMinutes < 1440)
				return m_cLight[0].GetColor();
		}
	}  
	return 0xff000000;
}

//*************************************************************************************************

//##ModelId=3DDB39150334
POINT KScenePlaceC::m_RangePosTable[SPWP_MAX_NUM_REGIONS] =
{
	{0, 0}, {1, 0}, {2, 0}, {3, 0}, {4, 0}, {5, 0}, {6, 0},
	{0, 1}, {1, 1}, {2, 1}, {3, 1}, {4, 1}, {5, 1}, {6, 1},
	{0, 2}, {1, 2}, {2, 2}, {3, 2}, {4, 2}, {5, 2}, {6, 2},
	{0, 3}, {1, 3}, {2, 3}, {3, 3}, {4, 3}, {5, 3}, {6, 3},
	{0, 4}, {1, 4}, {2, 4}, {3, 4}, {4, 4}, {5, 4}, {6, 4},
	{0, 5}, {1, 5}, {2, 5}, {3, 5}, {4, 5}, {5, 5}, {6, 5},
	{0, 6}, {1, 6}, {2, 6}, {3, 6}, {4, 6}, {5, 6}, {6, 6},
};

//##ModelId=3DDB39BA029B
int	KScenePlaceC::m_PRIIdxTable[SPWP_MAX_NUM_REGIONS] =
{
	24, 31, 30, 23, 16, 17, 18, 
	25, 32, 39, 38, 37, 36, 29,
	22, 15, 8,  9,  10, 11, 12,
	19, 26, 33, 40, 47, 46, 45,
	44, 43, 42, 35, 28, 21, 14,
	7,  0,  1,  2,  3,  4,  5,
	6,  13, 20, 27, 34, 41, 48,
};

const KPrevLoadPosItem KScenePlaceC::m_PrevLoadPosOffset[3][3] = 
{
    {
        { 5, {{-2,  0}, {-2, -1}, {-2, -2}, {-1, -2}, { 0, -2}} },  // ���Ͻ�(-1, -1)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
        { 3, {{-1, -2}, { 0, -2}, { 1, -2}, { 0,  0}, { 0,  0}} },  // ���Ϸ�( 0, -1)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
        { 5, {{ 0, -2}, { 1, -2}, { 2, -2}, { 2, -1}, { 2,  0}} },  // ���Ͻ�( 1, -1)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
    },
    {
        { 3, {{-2, -1}, {-2,  0}, {-2,  1}, { 0,  0}, { 0,  0}} },  // ����(-1,  0)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
        { 0, {{ 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}, { 0,  0}} },  // ԭ  ��( 0,  0)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
        { 3, {{ 2, -1}, { 2,  0}, { 2,  1}, { 0,  0}, { 0,  0}} },  // ���ҷ�( 1,  0)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
    },
    {
        { 5, {{-2,  0}, {-2,  1}, {-2,  2}, {-1,  2}, { 0,  2}} },  // ���½�(-1,  1)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
        { 3, {{-1,  2}, { 0,  2}, { 1,  2}, { 0,  0}, { 0,  0}} },  // ���·�( 0,  1)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
        { 5, {{ 0,  2}, { 1,  2}, { 2,  2}, { 2,  1}, { 2,  0}} },  // ���½�( 1,  1)�Ķ�Ӧ��ҪԤ���ص�Region����Ŀ���������
    },
};



//##ModelId=3DBE3B53008C
KScenePlaceC::KScenePlaceC()
{
	m_hLoadAndPreprocessThread = NULL;
	m_bInited = false;
	m_bLoading = false;
	m_bEnableWeather = true;
	m_bFollowWithMap = false;
	m_FocusPosition.x = m_FocusPosition.y = 0;//SPWP_FARAWAY_COORD;
	m_FocusRegion.x = m_FocusRegion.y = 0;
	m_FocusMoveOffset.cx = m_FocusMoveOffset.cy = 0;
	m_bPreprocessEvent = false;
	m_hLoadRegionEvent = NULL;
	m_hSwitchLoadFinishedEvent = NULL;
	m_nFirstToLoadIndex = -1;
	m_szPlaceRootPath[0] = 0;
	ZeroMemory(m_szPlaceRootPath,sizeof(m_szPlaceRootPath));
	ZeroMemory(m_szSceneName,sizeof(m_szSceneName));
	ZeroMemory(m_szMapType,sizeof(m_szMapType));
	//m_szSceneName[0] = 0;
	//m_szMapType[0] = 0;

	m_nSceneId = SPWP_NO_SCENE;
	m_RepresentArea.left = m_RepresentArea.right = m_RepresentArea.top = m_RepresentArea.bottom = 0;
	m_RepresentExactHalfSize.cx = m_RepresentExactHalfSize.cy = 0;
	m_MapFocusOffset.x = m_MapFocusOffset.y = 0;

	for (int i = 0; i < SPWP_MAX_NUM_REGIONS; i++)
		m_pRegions[i] = &m_RegionObjs[i];
	memset(&m_pInProcessAreaRegions, 0, sizeof(m_pInProcessAreaRegions));
	memset(&m_RegionGroundImages, 0, sizeof(m_RegionGroundImages));
	m_nNumGroundImagesAvailable = 0;

	m_bRenderGround = false;
	m_pfunRegionLoadedCallback = NULL;
	m_nHLSpecialObjectBioIndex = SPWP_NO_HL_SPECAIL_OBJECT;
	
	m_pObjsAbove = NULL;
	m_nNumObjsAbove = 0;
	m_IsOneload  = true;
	m_TreesCount = 0;
	m_HouseCount = 0;
	m_AboveCount = 0;
	m_IsClearMap = false;
	m_ClearState = 0;

	m_ispaint    =false;
	memset(&m_sMapRect, 0, sizeof(this->m_sMapRect));
	m_nMapWidth = 0;
	m_nMapHeight = 0;
	m_ObstacleInfo = NULL;
	IsInitFindPath = false;
	blackLoop = 0;
    nStartMpsPosX = 0;
	nStartMpsPosY= 0;
}

//##ModelId=3DD17A770383
KScenePlaceC::~KScenePlaceC()
{
	m_ispaint = false;
	Terminate();
	//mapPionts.clear();
	//regPionts.clear();
	IsInitFindPath = false;
}

#ifndef WIN32

//CEvent *g_hSwitchLoadFinishedEvent = NULL;

CEvent *KScenePlaceC::CreateEvent(bool bManualReset, bool bInitialState)
{
	CEvent *pEvent = new CEvent(bManualReset, bInitialState);
	assert(pEvent);

	bool bRet = pEvent->CreateEvent();
	assert(bRet);

	return pEvent;
}

unsigned int KScenePlaceC::WaitForSingleObject(CEvent *pEvent, int cms)
{
	assert(pEvent);
	if( pEvent->Wait(cms) )
	{
		return 0;
	}

	return 258;
}

bool KScenePlaceC::CloseHandle(CEvent *pEvent)
{
	if (pEvent)
		delete pEvent;
	return  true;
}

bool KScenePlaceC::SetEvent(CEvent *pEvent)
{
	if (pEvent)
		return  pEvent->Set();
	return  false;
}

bool KScenePlaceC::ResetEvent(CEvent *pEvent)
{
	if (pEvent)
		return  pEvent->Reset();
	return  false;
}
#endif
//##ModelId=3DCAAE3703A6
void KScenePlaceC::ClosePlace()
{
	m_ispaint = false;

	if (m_szPlaceRootPath[0] == 0)
		return;

	m_nSceneId = SPWP_NO_SCENE;

	m_Map.Free(); //С��ͼ�Ĵ���
	SetLoadingStatus(false);

	if (g_GameWorld)
		g_GameWorld->FreeAllSprite();

#ifdef WIN32
	ResetEvent(m_hSwitchLoadFinishedEvent);
	ResetEvent(m_hLoadRegionEvent);	//��Ҫ�����޸�m_FocusRegion֮ǰ��Ҫ�����߳̾Ϳ������������ִ��֮���˳������ˡ�
	EnterCriticalSection(&m_RegionListAdjustCritical);
	EnterCriticalSection(&m_LoadCritical);
	m_nFirstToLoadIndex = -1;
	int i;
	for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
		m_pInProcessAreaRegions[i] = NULL;//�������

	LeaveCriticalSection(&m_LoadCritical);
	LeaveCriticalSection(&m_RegionListAdjustCritical);

	EnterCriticalSection(&m_ProcessCritical);
	ClearPreprocess(true);
	for (i = 0; i < SPWP_MAX_NUM_REGIONS; i++)
		m_RegionObjs[i].Clear();//�������
	LeaveCriticalSection(&m_ProcessCritical);
#else
	ResetEvent(m_hSwitchLoadFinishedEvent);
	ResetEvent(m_hLoadRegionEvent);	//��Ҫ�����޸�m_FocusRegion֮ǰ��Ҫ�����߳̾Ϳ������������ִ��֮���˳������ˡ�
	pthread_mutex_lock(&m_RegionListAdjustCritical);
	pthread_mutex_lock(&m_LoadCritical);
	m_nFirstToLoadIndex = -1;
	int i;
	for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
		m_pInProcessAreaRegions[i] = NULL;//�������

	pthread_mutex_unlock(&m_LoadCritical);
	pthread_mutex_unlock(&m_RegionListAdjustCritical);

	pthread_mutex_lock(&m_ProcessCritical);
	ClearPreprocess(true);
	for (i = 0; i < SPWP_MAX_NUM_REGIONS; i++)
		m_RegionObjs[i].Clear();//�������
	pthread_mutex_unlock(&m_ProcessCritical);
#endif

	m_nHLSpecialObjectBioIndex = SPWP_NO_HL_SPECAIL_OBJECT;
	m_szPlaceRootPath[0] = 0;
	ZeroMemory(m_szPlaceRootPath,sizeof(m_szPlaceRootPath));
	ZeroMemory(m_szSceneName,sizeof(m_szSceneName));
	ZeroMemory(m_szMapType,sizeof(m_szMapType));
	//m_szSceneName[0] = 0;
	//m_szMapType[0] = 0;
	m_bPreprocessEvent = false;
	m_bRenderGround = false;

	/*if(m_pWeather)
	{
		delete m_pWeather;
		m_pWeather = NULL;
	}*/

	//����ͼ��ʱ��ȫ��ɾ������
}

#ifndef WIN32
void KScenePlaceC::_LoadProcess()
{
	DWORD g_nServiceLoop = 0;
	DWORD dwRetCode = 0;
	while(true)
	{
		//ccMessageBox_new("�߳�������","�߳�������");
		    /*if (++g_nServiceLoop >=800000000)
		    {
			    g_nServiceLoop = 0;
		    }
		    if (g_nServiceLoop & 0x1)
			   usleep(100000); //΢�� ����=1000΢��  sleep Ϊ��
		*/
        
        if(m_hLoadRegionEvent)//tuanln note fix okay
        {
            dwRetCode = WaitForSingleObject(m_hLoadRegionEvent, 1000);
        }
		
        if (dwRetCode == WAIT_OBJECT_0)
		{
			if (m_FocusRegion.x == SPWP_FARAWAY_COORD)
				continue;

			KScenePlaceRegionC*	pRegion = NULL;
			pthread_mutex_lock(&m_RegionListAdjustCritical);
			if (m_nFirstToLoadIndex >= 0)
				pRegion = m_pRegions[m_nFirstToLoadIndex];
			pthread_mutex_unlock(&m_RegionListAdjustCritical);

			if (pRegion)
			{
				pthread_mutex_lock(&m_LoadCritical);
				pRegion->LoadRe(m_szPlaceRootPath);	 //�ͻ��˵����ϰ�
				pthread_mutex_unlock(&m_LoadCritical);
				ARegionLoaded(pRegion);

			}
		}
		else if (dwRetCode == WAIT_TIMEOUT)
		{
			//m_PreLoadPosItem.m_nNum = 0;
			if (m_nSceneId == SPWP_NO_SCENE)
				continue;

			if (m_nFirstToLoadIndex >= 0)
				continue;   // ˵�����ڼ��ع�����

			PreLoadProcess();
		}
	}
}

bool KScenePlaceC::Run()
{
	m_bInited = true;
	_LoadProcess();
	return true;
}
#endif
//##ModelId=3DCAA6A703DB
bool KScenePlaceC::Initialize()
{
	if (m_bInited)
		return true;
#ifdef WIN32
	/*
	HANDLECreateEvent(
	LPSECURITY_ATTRIBUTESlpEventAttributes,// ��ȫ����
	BOOLbManualReset,// ��λ��ʽ
	BOOLbInitialState,// ��ʼ״̬
	LPCTSTRlpName // ��������
	);
	
	*/
	m_hSwitchLoadFinishedEvent = CreateEvent(NULL, FALSE, FALSE, NULL);
	m_hLoadRegionEvent         = CreateEvent(NULL, TRUE, FALSE, NULL);

	if (m_hSwitchLoadFinishedEvent && m_hLoadRegionEvent)
	{
		InitializeCriticalSection(&m_RegionListAdjustCritical);
		InitializeCriticalSection(&m_LoadCritical);
		InitializeCriticalSection(&m_ProcessCritical);
		DWORD	ThreadId;
		//�����߳�
		std::thread t(&KScenePlaceC::LoadProcess, this);
		t.detach();
		m_hLoadAndPreprocessThread = t.native_handle();
		//CreateThread(NULL, 0,LoadThreadEntrance, this, 0, &ThreadId);
		
		if (m_hLoadAndPreprocessThread)
		{
			m_bInited = true;
			return true;
		}

		m_bInited = true;
		return true;

		DeleteCriticalSection(&m_ProcessCritical);
		DeleteCriticalSection(&m_LoadCritical);
		DeleteCriticalSection(&m_RegionListAdjustCritical);
	}
	CloseHandle(m_hLoadRegionEvent);
	m_hLoadRegionEvent = NULL;
	CloseHandle(m_hSwitchLoadFinishedEvent);
	m_hSwitchLoadFinishedEvent = NULL;

	return false;
#else
	m_hSwitchLoadFinishedEvent = CreateEvent(false,false);
	m_hLoadRegionEvent         = CreateEvent(true, false);

	if (m_hSwitchLoadFinishedEvent && m_hLoadRegionEvent)
	{
	  pthread_mutex_init(&m_RegionListAdjustCritical,NULL);
	  pthread_mutex_init(&m_LoadCritical,NULL);
	  pthread_mutex_init(&m_ProcessCritical,NULL);
	//DWORD	ThreadId;
	//�����߳�
	 // Start();
	  std::thread t(&KScenePlaceC::Run, this);
	  t.detach();
	//  m_hLoadAndPreprocessThread = t.native_handle(); 
	}
    return true;

	/*pthread_mutex_destroy(&m_ProcessCritical);
	pthread_mutex_destroy(&m_LoadCritical);
	pthread_mutex_destroy(&m_RegionListAdjustCritical);*/
#endif

}

//##ModelId=3DCAA64C01DA   ÿ��һ�ε�ͼ ��һ��
bool KScenePlaceC::OpenPlace(int nPlaceIndex)
{
	if (m_bInited == false)
		return false;

	//ClosePlace();

	KIniFile	Ini,cIni;
	char		mIndex[32]={0};
	char		Buff[128]={0};
	char        mMaptype[32]={0};
	char        nTempStr[128];
	ZeroMemory(nTempStr,sizeof(nTempStr));

	/*if (_clientlanguage!=1)
		t_sprintf(nTempStr,"\\settings\\vn\\MapList.ini");
	else*/
	t_sprintf(nTempStr, "%s", "\\settings\\MapList.ini");

	if (!cIni.Load(nTempStr))
		return false;

	t_sprintf(mIndex,"%d",nPlaceIndex);
	t_sprintf(mMaptype,"%d",nPlaceIndex);

	if (!cIni.GetString("List",mIndex,"",Buff,sizeof(Buff)))  //��ͼ·��  ��������ı���
	{
	    cIni.Clear();
		return false;
	}
	//return false;
	ZeroMemory(m_szPlaceRootPath,sizeof(m_szPlaceRootPath));
	t_sprintf(m_szPlaceRootPath,"%s\\%s",ALL_PALCE_ROOT_FOLDER,Buff);
	strcat(mIndex,"_name");
	strcat(mMaptype,"_MapType");
	//MessageBox(UTEXT(m_szPlaceRootPath,1).c_str(),"TESE");// ��󲻴�б�ܵ�·��
	//return false;
	if (!cIni.GetString("List",mIndex,"",m_szSceneName,sizeof(m_szSceneName)))
	{//���û�����ֵ� ����·���н�ȡ ����
		char* pName = strstr(Buff, "\\");  //strchr
		if (pName)
		{
			while(strstr(pName, "\\"))
				pName = strstr(pName,"\\") + 1; //ȥ��б��
			strcpy(m_szSceneName, pName);
		}
		else
			strcpy(m_szSceneName,Buff);
	}

	if (!cIni.GetString("List",mMaptype,"", m_szMapType, sizeof(m_szMapType)))
       t_sprintf(m_szMapType, "%s", "Others");

    cIni.Clear();
//---------------------------------------------------ʯ���������д��� ��˿���д� 
//ȡ�ó����Ļ�������Ϣ
	char m_sztempRootPath[256];
	ZeroMemory(m_sztempRootPath,sizeof(m_sztempRootPath));
	int nValue = t_sprintf(m_sztempRootPath,"\\maps\\%s.wor",Buff); //����	  ����
	try
	{
	  if (!Ini.Load(m_sztempRootPath))
		return false; 
	}
    catch (...)
	{
		return false;
	}
//---------------------------------------------------
	m_nSceneId = nPlaceIndex;
	g_nMapIndex = nPlaceIndex;		//����������ֵ
	//���Ӷ���ʼ��С��ͼ �д���
	m_Map.Load(&Ini, m_nSceneId,m_szPlaceRootPath); //��ʼ��С��ͼ
	int nIsInDoor;
	Ini.GetInteger("MAIN", "IsInDoor", 0, &nIsInDoor);
	m_ObjectsTree.SetIsIndoor(nIsInDoor != 0);
	memset(&m_sMapRect, 0, sizeof(this->m_sMapRect));
	Ini.GetRect("MAIN", "rect", &m_sMapRect);
	Ini.Clear(); 

	m_FocusRegion.x = m_FocusRegion.y = -SPWP_LOAD_EXTEND_RANGE;
	m_FocusMoveOffset.cx = m_FocusMoveOffset.cy = 0;
	int	nImageIndex = 0,i;

	for (i = 0; i < SPWP_MAX_NUM_REGIONS; i++)
		m_RegionObjs[i].ToLoad(-m_RangePosTable[i].x, -m_RangePosTable[i].y);
	//ȡ��?
	initMapInfo();

	return true;
}

//POINT KScenePlaceC::getMpsPos(int x, int y)
//{
//	POINT nTempPos = { 0,0 };
//	//��������
//	//_mapPionts::iterator it;
//	//for (it = mapPionts.begin(); it != mapPionts.end(); ++it)
//	//{
//	//		if (it->second.index_x==x && it->second.index_y==y)
//	//		{
//	//			nTempPos.x = it->second.centerMpsX;
//	//			nTempPos.y = it->second.centerMpsY;
//	//			return nTempPos;
//	//		}
//	//}
//	char key[64];
//	t_sprintf(key, "%d_%d", x, y);
//	reg_pos nTemp = regPionts[key];
//	nTempPos.x= nTemp.centerMpsX;
//	nTempPos.y= nTemp.centerMpsY;
//	return nTempPos;
//}

POINT KScenePlaceC::checkPos(int posX, int posY)
{
	POINT nTempPos = { -1,-1 };
	//��������
	//_regPionts::iterator it;
	//for (it = regPionts.begin(); it != regPionts.end(); ++it)
	//{
	//	if (posX >= it->second.centerMpsX-16 && posX <= it->second.centerMpsX+16 &&
	//		posY >= it->second.centerMpsY-16 && posY <= it->second.centerMpsY +16)
	//		{//�������������
	//			nTempPos.x = it->second.index_x;
	//			nTempPos.y = it->second.index_y;
	//			return nTempPos;
	//		}
	//}
	if (posX - nStartMpsPosX >= 0)
		nTempPos.x = ((posX - nStartMpsPosX) >> 5)+1; //ȡǰһ����

	if (posY - nStartMpsPosY >= 0)
		nTempPos.y = ((posY - nStartMpsPosY) >> 5)+1;//ȡǰһ����

	return nTempPos;
}

void KScenePlaceC::initMapInfo()
{
	IsInitFindPath = false;
	//������
	if (m_ObstacleInfo)
	{
		for (int i = 0; i < m_nMapWidth * m_nMapHeight; i++)
		{
			if (!m_ObstacleInfo[i])
				continue;
			delete[]m_ObstacleInfo[i];
			m_ObstacleInfo[i] = NULL;
		}
		delete[]m_ObstacleInfo;
		m_ObstacleInfo = NULL;
	}



	//mapPionts.clear();
	//regPionts.clear();
	//m_MapRc.left = m_sMapRect.left;       //1  Ϊ��Ӧ�����ļ�������� dat�ļ��� ��ʼ���
	//m_MapRc.top = m_sMapRect.top;       //2  Ϊ������ļ��п�ʼ���
	//m_MapRc.right = m_sMapRect.right;     //3  Ϊ��Ӧ�����ļ�������� dat�ļ��� �������
	//m_MapRc.bottom = m_sMapRect.bottom; //4  Ϊ������ļ��н������

	int i, j;
	m_nMapWidth = m_sMapRect.right - m_sMapRect.left + 1;	     // dat �ļ�
	m_nMapHeight = m_sMapRect.bottom - m_sMapRect.top + 1;   //�ļ���

	int High_point   = m_nMapHeight* REGION_GRID_HEIGHT;
	int Width_point = m_nMapWidth * REGION_GRID_WIDTH;

	SubWorld[0].m_nWorldRegionWidth  = m_nMapWidth;
	SubWorld[0].m_nWorldRegionHeight = m_nMapHeight;

	SubWorld[0].m_nRegionBeginX = m_sMapRect.left;
	SubWorld[0].m_nRegionBeginY = m_sMapRect.top;
	SubWorld[0].m_nRegionEndX    = m_sMapRect.right;
	SubWorld[0].m_nRegionEndY    = m_sMapRect.bottom;

	//this->m_pbyLoadFlag = (BYTE*)new BYTE[m_nMapWidth * m_nMapHeight];
	//memset(m_pbyLoadFlag, 0, sizeof(BYTE) * m_nMapWidth * m_nMapHeight);

	this->m_ObstacleInfo = (int**)new LPVOID[m_nMapWidth * m_nMapHeight];//�ж��ٸ�����

	for (i = 0; i < m_nMapWidth * m_nMapHeight; i++)
	{
		this->m_ObstacleInfo[i] = NULL;
	}

	for (i = m_sMapRect.left; i < m_sMapRect.right + 1; i++)
	{//x 
		for (j = m_sMapRect.top; j < m_sMapRect.bottom + 1; j++)
		{//y
			KRegion::LoadLittleMapData(i, j, SubWorld[0].m_szMapPath,GetBarrierBuf(i, j));
			SetHaveLoad(i, j);
		}
	}

	g_fp.InitFaceBook(Width_point, High_point,m_sMapRect);

}


int KScenePlaceC::GetObstacleByMap(int nCellX, int nCellY)
{
	if (!m_ObstacleInfo) return 0;

	char nTempStr[128];
	int 	nX, nY;

	nX = nCellX / 512;
	nY = nCellY /1024;

	if (nX < m_sMapRect.left ||
		nX > m_sMapRect.right ||
		nY < m_sMapRect.top ||
		nY > m_sMapRect.bottom)
		return NULL;

	int  nCellIdx = (nY - m_sMapRect.top) * m_nMapWidth + nX - m_sMapRect.left;//��������

	if (nCellIdx < 0) return 1;

	int  *nTempPtr = m_ObstacleInfo[nCellIdx];

	if (nTempPtr) return 0;

	//for (i = 0; i < REGION_GRID_HEIGHT; ++i)
	//{
	//	for (j = 0; j < REGION_GRID_WIDTH; ++j)
	//	{
	//		if (/*(BYTE)*/nTempTable[j][i])
	//			lpbtObstacle[i * REGION_GRID_WIDTH + j] = /*(BYTE)*/nTempTable[j][i];
	//		else
	//			lpbtObstacle[i * REGION_GRID_WIDTH + j] = 0;
	//	}
	//}

	//if (nTempPtr)
	//	lInfo = nTempPtr[nMapY * 16 + nMapX];

	int i, j;
	for (i = 0; i <REGION_GRID_HEIGHT; ++i)
	{
		for (j = 0; j < REGION_GRID_WIDTH; ++j)
		{
			if (nTempPtr[i * 16 + j]) return 1;
		}
	}

	/*t_sprintf(nTempStr, "--GetCellObstacle:%d(%d %d) ---(%d:%d)%d", nCellIdx, nCellX, nCellY, nMapX, nMapY, lInfo);
	g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "GetCellObstacle");*/
		return 0;
}


int KScenePlaceC::GetCellObstacle(int nCellX, int nCellY)
{
	if (!m_ObstacleInfo) return 0;
//	int		nCellIdx = (nCellY / 32 - pHeader->startCellY / 32) * pHeader->widthInCell / 32 + nCellX / 32 - pHeader->startCellX / 32;
	char nTempStr[128];
	int 	lInfo=0,nMpsX, nMpsY, nMapX, nMapY, nX, nY;

	nMpsX = nCellX * 256;
	nMpsY = nCellY * 512;

	nX = nCellX/2;
	nY = nCellY/2;

	if (nX < m_sMapRect.left ||
		nX > m_sMapRect.right ||
		nY < m_sMapRect.top ||
		nY > m_sMapRect.bottom)
		return NULL;

	int  nCellIdx = (nY - m_sMapRect.top ) * m_nMapWidth + nX - m_sMapRect.left ;//��������

	/*t_sprintf(nTempStr, "--GetCellObstacle:(%d %d %d) ---(%d %d)--", nCellIdx, nCellX, nCellY, nX, nY);
	g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "GetCellObstacle");*/

	if (nCellIdx < 0) return 1;

	POINT nTempOS = SubWorld[0].getCellPos(nMpsX, nMpsY);

	nMapX = nTempOS.x;// (nCellX / 1024);
	nMapY = nTempOS.y;// (nCellY/1024) ;

	int  *nTempPtr = m_ObstacleInfo[nCellIdx];

	CCAssert(nMapX >= 0 && nMapX < 16 && nMapY >= 0 && nMapY < 32, "");
	//for (i = 0; i < REGION_GRID_HEIGHT; ++i)
	//{
	//	for (j = 0; j < REGION_GRID_WIDTH; ++j)
	//	{
	//		if (/*(BYTE)*/nTempTable[j][i])
	//			lpbtObstacle[i * REGION_GRID_WIDTH + j] = /*(BYTE)*/nTempTable[j][i];
	//		else
	//			lpbtObstacle[i * REGION_GRID_WIDTH + j] = 0;
	//	}
	//}

	if (nTempPtr)
	  lInfo = nTempPtr[nMapY * 16 + nMapX];

	//int i, j;
	//for (i = nMapY; i < REGION_GRID_WIDTH; ++i)
	//{
	//	for (j = nMapX; j < REGION_GRID_WIDTH; ++j)
	//	{
	//		//if (/*(BYTE)*/nTempTable[j][i])
	//		//	lpbtObstacle[i * REGION_GRID_WIDTH + j] = /*(BYTE)*/nTempTable[j][i];
	//		//else
	//		//	lpbtObstacle[i * REGION_GRID_WIDTH + j] = 0;
	//		if (nTempPtr[i * 16 + j]) return 1;
	//		//nTempPtr[nMapY * 16 + nMapX];
	//	}
	//}

	/*t_sprintf(nTempStr, "--GetCellObstacle:%d(%d %d) ---(%d:%d)%d", nCellIdx, nCellX, nCellY, nMapX, nMapY, lInfo);
	g_LogFile.gTraceLogFile(nTempStr, strlen(nTempStr), "GetCellObstacle");*/

	if (lInfo)
		return 1;
	else
		return 0;
	//return	lInfo /*pObstacle[nCellIdx]*/;
}
//---------------------------------------------------------------------------
//	���ܣ����ĳ��region���ϰ����ݵĴ洢��ַ
//---------------------------------------------------------------------------
int*	KScenePlaceC::GetBarrierBuf(int nX, int nY)
{
	if (nX < m_sMapRect.left ||
		nX > m_sMapRect.right ||
		nY < m_sMapRect.top ||
		nY > m_sMapRect.bottom)
		return NULL;

	if (/*!m_pbyLoadFlag || */!m_ObstacleInfo)
		return NULL;
	//m_nMapWidth =m_sMapRect.right - m_sMapRect.left + 1;	     // dat �ļ�
	int nRegion = (nY - m_sMapRect.top) * m_nMapWidth + nX - m_sMapRect.left;//��������
	// (100-89)*(114-82)+100-82=11*33+100-82=381
	//if (m_pbyLoadFlag[nRegion])
	//	return NULL;

	if (!m_ObstacleInfo[nRegion])
	{//�½��������� �ϰ�����
		m_ObstacleInfo[nRegion] = (int*)new int[REGION_GRID_WIDTH * REGION_GRID_HEIGHT];
		memset(m_ObstacleInfo[nRegion], 0, sizeof(int) * REGION_GRID_WIDTH * REGION_GRID_HEIGHT);
	}

	return m_ObstacleInfo[nRegion];
}

//---------------------------------------------------------------------------
//	���ܣ��趨������ĳ��region���ϰ�����
//---------------------------------------------------------------------------
void	KScenePlaceC::SetHaveLoad(int nX, int nY)
{
	/*if (nX < m_sMapRect.left ||
		nX > m_sMapRect.right ||
		nY < m_sMapRect.top ||
		nY > m_sMapRect.bottom)
		return;
	if (m_pbyLoadFlag)
		m_pbyLoadFlag[(nY - m_sMapRect.top) * m_nMapWidth + nX - m_sMapRect.left] = 1;*/
}


//##ModelId=3DBCE7B70358
void KScenePlaceC::SetFocusPosition(int nX, int nY, int nZ,bool isClearAll)	  //���ý�����������
{
	if (m_bInited == false || m_szPlaceRootPath[0] == 0 ||
		(m_FocusPosition.x == nX &&	m_FocusPosition.y == nY))
		return;

	if (m_bFollowWithMap)
	{
		m_OrigFocusPosition.x = nX;
		m_OrigFocusPosition.y = nY;
		return;
	}

	//if(m_pWeather)
		//m_pWeather->SetFocusPos(nX, nY);

	//����z������
	m_FocusPosition.x = nX;//��������
	m_FocusPosition.y = nY;//��������

	POINT	pos; //���ǵ�ǰ����������
	pos.x = m_FocusPosition.x / KScenePlaceRegionC::RWPP_AREGION_WIDTH;
	pos.y = m_FocusPosition.y / KScenePlaceRegionC::RWPP_AREGION_HEIGHT;

	SubWorld[0].LookAt(nX, nY, 0);
	//���������滭����Ĵ�Сλ��
	m_RepresentArea.right  -= m_RepresentArea.left;//��ȥԭ����
	m_RepresentArea.bottom -= m_RepresentArea.top; //��ȥԭ����
	m_RepresentArea.left    = m_FocusPosition.x - m_RepresentExactHalfSize.cx;
	m_RepresentArea.top     = m_FocusPosition.y - m_RepresentExactHalfSize.cy;
	m_RepresentArea.right  += m_RepresentArea.left;
	m_RepresentArea.bottom += m_RepresentArea.top;

	if (pos.x == m_FocusRegion.x && pos.y == m_FocusRegion.y)
	{//С��ͼ ͬ������
		m_Map.SetFocusPosition(m_FocusPosition.x + m_MapFocusOffset.x,m_FocusPosition.y + m_MapFocusOffset.y, false);
		return;
	}

    POINT OffsetPos;
    // ��������ƶ���RegionΪ���λ�ƽ��е�Ԥ��
    OffsetPos.x = pos.x - m_FocusRegion.x + 1;
    OffsetPos.y = pos.y - m_FocusRegion.y + 1; 

    if (
        (OffsetPos.x >= 0) &&
        (OffsetPos.x <  3) &&
        (OffsetPos.y >= 0) &&
        (OffsetPos.y <  3)
    )
    {
        const KPrevLoadPosItem *pcPosOffsetItem = NULL;
        pcPosOffsetItem = &m_PrevLoadPosOffset[OffsetPos.y][OffsetPos.x];
        m_PreLoadPosItem.m_nNum = 0;

        int i = 0;
#ifdef WIN32
        EnterCriticalSection(&m_RegionListAdjustCritical);
#else
        pthread_mutex_lock(&m_RegionListAdjustCritical);
#endif
        for (i = 0; i < (pcPosOffsetItem->m_nNum); i++)
        {
            // ��������ƶ���RegionΪ���λ�ƽ��е�Ԥ��
            m_PreLoadPosItem.m_Pos[m_PreLoadPosItem.m_nNum].x = pos.x + pcPosOffsetItem->m_Pos[i].x; 
            m_PreLoadPosItem.m_Pos[m_PreLoadPosItem.m_nNum].y = pos.y + pcPosOffsetItem->m_Pos[i].y;

            m_PreLoadPosItem.m_nNum++;   
        }
#ifdef WIN32
        LeaveCriticalSection(&m_RegionListAdjustCritical);
#else
        pthread_mutex_unlock(&m_RegionListAdjustCritical);
#endif
    }
    else
    {
        // ����ǳ���Ԥ���صķ�Χ����գ�����Ҫ����
        m_PreLoadPosItem.m_nNum = 0;
    }
	//С��ͼ
	m_Map.SetFocusPosition(m_FocusPosition.x + m_MapFocusOffset.x,m_FocusPosition.y + m_MapFocusOffset.y, true);

	m_FocusMoveOffset.cx += pos.x - m_FocusRegion.x;  //ƫ���˶��ٸ�����
	m_FocusMoveOffset.cy += pos.y - m_FocusRegion.y;  //

	m_FocusRegion.x   = pos.x;  //�����µ����ڵ�����ֵ
	m_FocusRegion.y   = pos.y;

	m_ObjectsTree.SetLightenAreaLeftTopPos(
		(m_FocusRegion.x  - 1) * KScenePlaceRegionC::RWPP_AREGION_WIDTH,
		(m_FocusRegion.y  - 1) * KScenePlaceRegionC::RWPP_AREGION_HEIGHT);

	ClearPreprocess(false);

	if (m_FocusMoveOffset.cx >= SPWP_TRIGGER_RANGE  ||
		m_FocusMoveOffset.cx <= -SPWP_TRIGGER_RANGE ||
		m_FocusMoveOffset.cy >= SPWP_TRIGGER_RANGE  ||
		m_FocusMoveOffset.cy <= -SPWP_TRIGGER_RANGE)
	{

		if (m_FocusMoveOffset.cx >= SPWP_TRIGGER_LOADING_RANGE ||
			m_FocusMoveOffset.cx <= -SPWP_TRIGGER_LOADING_RANGE ||
			m_FocusMoveOffset.cy >= SPWP_TRIGGER_LOADING_RANGE  ||
			m_FocusMoveOffset.cy <= -SPWP_TRIGGER_LOADING_RANGE)
		{//���ü���״̬
			SetLoadingStatus(true);
		}
		//�ı���ص�����app����
		ChangeLoadArea();

		m_FocusMoveOffset.cx = 0;
		m_FocusMoveOffset.cy = 0;
	}
	ChangeProcessArea(isClearAll);
}

void KScenePlaceC::SetRepresentAreaSize(int nWidth, int nHeight)
{
	m_RepresentExactHalfSize.cx = nWidth / 2 + SPWP_REPRESENT_RECT_WINDAGE_X;
	m_RepresentExactHalfSize.cy = nHeight + SPWP_REPRESENT_RECT_WINDAGE_T * 2;
	m_RepresentArea.right = m_RepresentArea.left + nWidth +
		SPWP_REPRESENT_RECT_WINDAGE_X + SPWP_REPRESENT_RECT_WINDAGE_X;
	m_RepresentArea.bottom = m_RepresentArea.top + 
		(nHeight + SPWP_REPRESENT_RECT_WINDAGE_T + SPWP_REPRESENT_RECT_WINDAGE_B) * 2;
}

void KScenePlaceC::FocusToPlayer()
{
    int nNpcIdx = Player[CLIENT_PLAYER_INDEX].m_nIndex;

    if (nNpcIdx <= 0 || nNpcIdx >= MAX_NPC)
        return;

    int posX = Npc[nNpcIdx].m_MapX * SubWorld[0].m_nCellWidth + Npc[nNpcIdx].m_OffX;
    int posY = Npc[nNpcIdx].m_MapY * SubWorld[0].m_nCellHeight + Npc[nNpcIdx].m_OffY;
    this->SetFocusPosition(posX, posY, 0, false);

}


void KScenePlaceC::GetFocusPosition(int& nX, int& nY, int& nZ)
{
	nX = m_FocusPosition.x;
	nY = m_FocusPosition.y;
	nZ = 0;
}

//##ModelId=3DCD58AC00BC
void KScenePlaceC::Terminate()
{
	if (m_bInited == false)
		return ;

	ClosePlace();

	m_Map.Terminate();

	//�������߳��˳�ִ��
	m_FocusRegion.x = SPWP_FARAWAY_COORD;
#ifdef WIN32
	SetEvent(m_hLoadRegionEvent);
	//�ȴ����̹߳ر�

	/*DWORD	dwExitCode;
	if (GetExitCodeThread(m_hLoadAndPreprocessThread, &dwExitCode) && dwExitCode == STILL_ACTIVE)
		WaitForSingleObject(m_hLoadAndPreprocessThread, INFINITE);*/

	CloseHandle(m_hLoadAndPreprocessThread);
	m_hLoadAndPreprocessThread = NULL;
	
	DeleteCriticalSection(&m_ProcessCritical);
	DeleteCriticalSection(&m_LoadCritical);
	DeleteCriticalSection(&m_RegionListAdjustCritical);

	CloseHandle(m_hSwitchLoadFinishedEvent);
	m_hSwitchLoadFinishedEvent = NULL;
	CloseHandle(m_hLoadRegionEvent);
	m_hLoadRegionEvent = NULL;
#else
	SetEvent(m_hLoadRegionEvent);
	pthread_mutex_destroy(&m_ProcessCritical);
	pthread_mutex_destroy(&m_LoadCritical);
	pthread_mutex_destroy(&m_RegionListAdjustCritical);

	CloseHandle(m_hSwitchLoadFinishedEvent);
	m_hSwitchLoadFinishedEvent = NULL;
	CloseHandle(m_hLoadRegionEvent);
	m_hLoadRegionEvent = NULL;
#endif
	m_bPreprocessEvent = false;

	for (int i = 0; i < m_nNumGroundImagesAvailable; i++)
	{
	    m_ImageStore.FreeImage(m_RegionGroundImages[i].szImage);
		m_RegionGroundImages[i].szImage[0] = 0;
		m_RegionGroundImages[i].uImage = 0;
	}
	m_nNumGroundImagesAvailable = 0;
	m_bInited = false;
	CCTextureCache::sharedTextureCache()->removeUnusedTextures();

	//---------Ѱ·��---------------
	if (m_ObstacleInfo)
	{
		for (int i = 0; i < m_nMapWidth * m_nMapHeight; i++)
		{
			if (!m_ObstacleInfo[i])
				continue;
			delete[]m_ObstacleInfo[i];
			m_ObstacleInfo[i] = NULL;
		}
		delete[]m_ObstacleInfo;
		m_ObstacleInfo = NULL;
	}

	//if (m_pbyLoadFlag)
	//{
	//	delete[]m_pbyLoadFlag;
	//	m_pbyLoadFlag = NULL;
	//}

	memset(&m_sMapRect, 0, sizeof(this->m_sMapRect));
	m_nMapWidth = 0;
	m_nMapHeight = 0;
}

// Ԥ���ص�ͼ�ϵ�ͼ��
void KScenePlaceC::PreLoadProcess()
{
    if (m_PreLoadPosItem.m_nNum == 0)
        return;

    int i = 0;
    int j = 0;
    m_nPrevLoadFileCount = 0;
#ifdef WIN32
    EnterCriticalSection(&m_RegionListAdjustCritical);
#else
    pthread_mutex_lock(&m_RegionListAdjustCritical);
#endif
    for (i = 0; i < SPWP_MAX_NUM_REGIONS; i++)
    {
        int nRegionX = 0;
        int nRegionY = 0;
        
        if (!m_pRegions[i])
            continue;

        m_pRegions[i]->GetRegionIndex(nRegionX, nRegionY);

        for (j = 0; j < m_PreLoadPosItem.m_nNum; j++)
        {
            if (
                (m_PreLoadPosItem.m_Pos[j].x == nRegionX) &&
                (m_PreLoadPosItem.m_Pos[j].y == nRegionY)
            )
            {
                break;
            }
        }

        if (j >= m_PreLoadPosItem.m_nNum)
            continue;   // ���û���ҵ�ƥ������������һ��

        
        KBuildinObj *pObjsList = NULL;
        unsigned uNumObjs      = 0;

        m_pRegions[i]->GetBIOSBuildinObjs(pObjsList, uNumObjs); 

        for (NULL; uNumObjs > 0; uNumObjs--, pObjsList++)
        {
            memcpy(
                m_PrevLoadFileNameAndFrames[m_nPrevLoadFileCount].szName, 
                pObjsList->szImage, 
                MAX_RESOURCE_FILE_NAME_LEN
            );   
            m_PrevLoadFileNameAndFrames[m_nPrevLoadFileCount].nFrame = pObjsList->nFrame;

            m_nPrevLoadFileCount++;
            if (m_nPrevLoadFileCount >= MAX_PREV_LOAD_FILE_COUNT)
                break;
        }
        if (m_nPrevLoadFileCount >= MAX_PREV_LOAD_FILE_COUNT)
            break;
    }
    m_PreLoadPosItem.m_nNum = 0;
#ifdef WIN32
    LeaveCriticalSection(&m_RegionListAdjustCritical);
#else
    pthread_mutex_unlock(&m_RegionListAdjustCritical);
#endif
    if (m_nPrevLoadFileCount == 0)
        return;
    
   /* for (i = 0; i < m_nPrevLoadFileCount; i++)
    {
        KRPosition2 Offset;
        KRPosition2 Size;
        m_ImageStore.GetImageFrameParam(
            m_PrevLoadFileNameAndFrames[i].szName,
			            ISI_T_SPR,
            m_PrevLoadFileNameAndFrames[i].nFrame,
            &Offset,
            &Size
        );
	
    }*/

}

//##ModelId=3DCB6BC90345
void KScenePlaceC::LoadProcess()
{
#ifdef WIN32
    DWORD dwRetCode = 0;

	while(true)
	{
		//ccMessageBox_new("�߳�������","�߳�������");
        dwRetCode = WaitForSingleObject(m_hLoadRegionEvent, 1000);
        if (dwRetCode == WAIT_OBJECT_0)
        {
			if (m_FocusRegion.x == SPWP_FARAWAY_COORD)
				continue;
				//break;
			KScenePlaceRegionC*	pRegion = NULL;
			EnterCriticalSection(&m_RegionListAdjustCritical);
			if (m_nFirstToLoadIndex >= 0)
				pRegion = m_pRegions[m_nFirstToLoadIndex];
			LeaveCriticalSection(&m_RegionListAdjustCritical);

			if (pRegion)
			{//������������ ��������
				EnterCriticalSection(&m_LoadCritical);
			//	::MessageBox(m_szPlaceRootPath, "LoadProcess");
				pRegion->LoadRe(m_szPlaceRootPath);	 //�ͻ��˵����ϰ�
				LeaveCriticalSection(&m_LoadCritical);
				/*if (pRegion->getStatus() == 3)         //�ѽ��������
				   ARegionLoaded(pRegion);
				else
					continue;
				*/
				ARegionLoaded(pRegion);
			}
		}
        else if (dwRetCode == WAIT_TIMEOUT)
        {
            if (m_nSceneId == SPWP_NO_SCENE)
                continue;

            if (m_nFirstToLoadIndex >= 0)
                continue;   // ˵�����ڼ��ع�����

            PreLoadProcess();
			//m_PreLoadPosItem.m_nNum = 0;
        }
		//�������������ϰ���ͼ����

	}
#endif
}

//##ModelId=3DCCD131018C
#ifdef WIN32
DWORD WINAPI KScenePlaceC::LoadThreadEntrance(void* pParam)
{
	if (pParam)
		((KScenePlaceC*)pParam)->LoadProcess();
	return 0;
}
#endif
//##ModelId=3DBDBC7200B4
void KScenePlaceC::SetRegionsToLoad()
{
	if (m_FocusMoveOffset.cx == 0 && m_FocusMoveOffset.cy == 0)
		return;
#ifdef WIN32
	EnterCriticalSection(&m_RegionListAdjustCritical);
#else
	pthread_mutex_lock(&m_RegionListAdjustCritical);
#endif

	//�������ڼ����е�����
	KScenePlaceRegionC* pMayLoadingRegion = NULL;
	if (m_nFirstToLoadIndex >= 0)
		pMayLoadingRegion = m_pRegions[m_nFirstToLoadIndex];

	KScenePlaceRegionC* pTempRegions[SPWP_MAX_NUM_REGIONS];
	int nFirst = 0;
	int nLast = SPWP_MAX_NUM_REGIONS - 1;
	int i, nBourn, nX, nY;
	
	if (m_nFirstToLoadIndex < 0)
		nBourn = SPWP_MAX_NUM_REGIONS;
	else
		nBourn	= m_nFirstToLoadIndex;

	for (i = 0; i < nBourn; i++)
	{
		m_pRegions[i]->GetRegionIndex(nX, nY);
		if (INSIDE_AREA(nX, nY, SPWP_LOAD_EXTEND_RANGE))
			pTempRegions[nFirst++] = m_pRegions[i];
		else
			pTempRegions[nLast--] = m_pRegions[i];
	}

	//�����µ��¸���ʼ��������������ָ���б��е�����
	m_nFirstToLoadIndex = (nFirst < SPWP_MAX_NUM_REGIONS) ? nFirst : -1;

	for (i = nBourn; i < SPWP_MAX_NUM_REGIONS; i++)
	{
		m_pRegions[i]->GetRegionIndex(nX, nY);
		if (INSIDE_AREA(nX, nY, SPWP_LOAD_EXTEND_RANGE))
			pTempRegions[nFirst++] = m_pRegions[i];
		else
			pTempRegions[nLast--] = m_pRegions[i];
	}

	int nNewLoadIdx[SPWP_MAX_NUM_REGIONS];
	int nCount = 0;

	if (m_FocusMoveOffset.cx * m_FocusMoveOffset.cx > SPWP_LOAD_EXTEND_RANGE * SPWP_LOAD_EXTEND_RANGE * 4 ||
		m_FocusMoveOffset.cy * m_FocusMoveOffset.cy > SPWP_LOAD_EXTEND_RANGE * SPWP_LOAD_EXTEND_RANGE * 4 )
	{
		memcpy(nNewLoadIdx, m_PRIIdxTable, sizeof(m_PRIIdxTable));
		nCount = SPWP_MAX_NUM_REGIONS;
	}
	else
	{
		int nBeginX, nEndX, nBeginY, nEndY;
		if (m_FocusMoveOffset.cx > 0)
		{
			nBeginX = SPWP_LOAD_EXTEND_RANGE * 2 + 1 - m_FocusMoveOffset.cx;
			nEndX   = SPWP_LOAD_EXTEND_RANGE * 2;
		}
		else
		{
			nBeginX = 0;
			nEndX = -m_FocusMoveOffset.cx - 1;
		}
		
		if (m_FocusMoveOffset.cy > 0)
		{
			nBeginY = SPWP_LOAD_EXTEND_RANGE * 2 + 1 - m_FocusMoveOffset.cy;
			nEndY   = SPWP_LOAD_EXTEND_RANGE * 2;
		}
		else
		{
			nBeginY = 0;
			nEndY = -m_FocusMoveOffset.cy - 1;
		}

		for (i = 0; i < SPWP_MAX_NUM_REGIONS; i++)
		{
			if (
				(m_RangePosTable[m_PRIIdxTable[i]].x >= nBeginX 
				&& m_RangePosTable[m_PRIIdxTable[i]].x <= nEndX)
				||
				(m_RangePosTable[m_PRIIdxTable[i]].y >= nBeginY 
				&& m_RangePosTable[m_PRIIdxTable[i]].y <= nEndY)
				)
			{
				nNewLoadIdx[nCount++] = m_PRIIdxTable[i];
			}
		}
	}

	//CCAssert(nFirst + nCount == SPWP_MAX_NUM_REGIONS,"");
	if (nFirst + nCount != SPWP_MAX_NUM_REGIONS)
		return;

	for (i = 0; i < nCount; i++)
	{
		if (pMayLoadingRegion == pTempRegions[nFirst + i])
		{
			//ȷ��û�������������ִ�м��أ��������ȴ�������������ؽ���
#ifdef WIN32
			EnterCriticalSection(&m_LoadCritical);
			LeaveCriticalSection(&m_LoadCritical);
#else
			pthread_mutex_lock(&m_LoadCritical);
			pthread_mutex_unlock(&m_LoadCritical);
#endif
			//���е��˴�����ʱ����Ϊ��һ������ռ�����ϣ����ǻ�δ����������
			//ָ���б���¸����������������������
			//����Ĵ������������δ���ش���
		}

		pTempRegions[nFirst + i]->ToLoad(m_FocusRegion.x + m_RangePosTable[nNewLoadIdx[i]].x - SPWP_LOAD_EXTEND_RANGE,
			m_FocusRegion.y + m_RangePosTable[nNewLoadIdx[i]].y - SPWP_LOAD_EXTEND_RANGE);
	}
	memcpy(m_pRegions, pTempRegions, sizeof(m_pRegions));
#ifdef WIN32
	LeaveCriticalSection(&m_RegionListAdjustCritical);
	if (nCount)
		SetEvent(m_hLoadRegionEvent);
#else
	pthread_mutex_unlock(&m_RegionListAdjustCritical);
	if (nCount)
		SetEvent(m_hLoadRegionEvent);
#endif
}

//##ModelId=3DCAA6B90196
unsigned long KScenePlaceC::AddObject(unsigned int uGenre, int nId, int x, int y, int z,
									 int eLayerParam,bool isLock)
{
	POINT	ri;
	KIpotRuntimeObj* pLeaf = NULL;
	ri.x = x >> 9;// / KScenePlaceRegionC::RWPP_AREGION_WIDTH; //��������
	ri.y = y >> 10;// / KScenePlaceRegionC::RWPP_AREGION_HEIGHT;//��������

	if (eLayerParam && INSIDE_AREA(ri.x, ri.y, 1))
	{//��������ǵ���������ķ�Χ��
		pLeaf = (KIpotRuntimeObj*)malloc(sizeof(KIpotRuntimeObj));

		if (pLeaf)
		{
			pLeaf->eLeafType = pLeaf->IPOTL_T_RUNTIME_OBJ;
			pLeaf->uGenre = uGenre;
			pLeaf->nId = nId;
			pLeaf->oPosition.x = x;  //��������
			pLeaf->oPosition.y = y + POINT_LEAF_Y_ADJUST_VALUE;
			pLeaf->nPositionZ = z;
			pLeaf->pAheadBrother = NULL;
			pLeaf->pBrother = NULL;
			pLeaf->pLChild = NULL;
			pLeaf->pRChild = NULL;
			pLeaf->pParentLeaf = NULL;
			pLeaf->pParentBranch = NULL;
			pLeaf->eLayerParam = eLayerParam;
#ifdef WIN32
			EnterCriticalSection(&m_ProcessCritical);
#else
			if (isLock)
	           pthread_mutex_lock(&m_ProcessCritical);
#endif
			m_ObjectsTree.AddLeafPoint(pLeaf);
#ifdef WIN32
			LeaveCriticalSection(&m_ProcessCritical);
#else
			if (isLock)
	          pthread_mutex_unlock(&m_ProcessCritical);
#endif
		} 
	}

	return ((unsigned long)pLeaf);
}

//##ModelId=3DCAA7000085
unsigned long KScenePlaceC::MoveObject(unsigned int uGenre, int nId,  int x, int y, int z,
									  unsigned long& uRtoid, int eLayerParam,bool isLock)
{

	if (uRtoid == 0)
	{
		uRtoid = AddObject(uGenre, nId, x, y, z, eLayerParam, isLock);
		return uRtoid;
	}

	KScenePlaceRegionC* pRegion = NULL;
	KIpotRuntimeObj* pLeaf = (KIpotRuntimeObj*)uRtoid;
	POINT	ri;
	ri.x = x >> 9;// / KScenePlaceRegionC::RWPP_AREGION_WIDTH;
	ri.y = y >> 10;// / KScenePlaceRegionC::RWPP_AREGION_HEIGHT;

	if (eLayerParam && INSIDE_AREA(ri.x, ri.y, 1))
	{
		pLeaf->uGenre = uGenre;
		pLeaf->nId = nId;
		pLeaf->nPositionZ = z;
		pLeaf->eLayerParam = eLayerParam;

		if (pLeaf->oPosition.x != x || pLeaf->oPosition.y != y + POINT_LEAF_Y_ADJUST_VALUE)
		{
#ifdef WIN32
			    EnterCriticalSection(&m_ProcessCritical);
#else
			if (isLock)
     		    pthread_mutex_lock(&m_ProcessCritical);
#endif
				if (pLeaf)
				   m_ObjectsTree.PluckRto(pLeaf);  //��ɾ��

				pLeaf->oPosition.x = x;
				pLeaf->oPosition.y = y + POINT_LEAF_Y_ADJUST_VALUE;

				if (pLeaf)
				   m_ObjectsTree.AddLeafPoint(pLeaf);
#ifdef WIN32
			    LeaveCriticalSection(&m_ProcessCritical);
#else
				if (isLock)
				   pthread_mutex_unlock(&m_ProcessCritical);
#endif
		}
	}
	else
	{
#ifdef WIN32
		  EnterCriticalSection(&m_ProcessCritical);
#else
		if (isLock)
		  pthread_mutex_lock(&m_ProcessCritical);
#endif
		  if (pLeaf)
		      m_ObjectsTree.PluckRto(pLeaf);
#ifdef WIN32
		  LeaveCriticalSection(&m_ProcessCritical);
#else
		  if (isLock)
		    pthread_mutex_unlock(&m_ProcessCritical);
#endif
		  if (pLeaf)
		  {  
			free(pLeaf);
		    pLeaf = NULL;
		  }  
		
		uRtoid = 0;
	}
	return uRtoid;
}

//##ModelId=3DCAA70603E3
void KScenePlaceC::RemoveObject(unsigned int uGenre, int nId, unsigned long& uRtoid,bool isLock)
{
	if (uRtoid)
	{
#ifdef WIN32
		EnterCriticalSection(&m_ProcessCritical);
		m_ObjectsTree.PluckRto((KIpotRuntimeObj*)uRtoid);
		LeaveCriticalSection(&m_ProcessCritical);
		free ((KIpotRuntimeObj*)uRtoid);
		uRtoid = NULL;
#else
		if (isLock)
		   pthread_mutex_lock(&m_ProcessCritical);
		m_ObjectsTree.PluckRto((KIpotRuntimeObj*)uRtoid);
		if  (isLock)
		    pthread_mutex_unlock(&m_ProcessCritical);
		free ((KIpotRuntimeObj*)uRtoid);
		uRtoid = NULL;
#endif
	}

}
//����ѭ������
void KScenePlaceC::Breathe()
{

	//LoadProcess_New();
	//DWORD dwLight;
	//��ȡ�����ĵƹ���ɫ
	//dwLight = m_EnLight.GetEnvironmentLight(m_nCurrentTime);
/*
	if(m_pWeather)
		m_pWeather->FilterAmbient(dwLight);
*/
	//SetAmbient(dwLight);

	if (m_bLoading)
	{
#ifdef WIN32
		WaitForSingleObject(m_hSwitchLoadFinishedEvent, SPWP_SWITCH_SCENE_TIMEOUT);
#else
		WaitForSingleObject(m_hSwitchLoadFinishedEvent, SPWP_SWITCH_SCENE_TIMEOUT);
#endif
		m_bRenderGround = true;
	}

	if (m_bPreprocessEvent)
	{
		m_bPreprocessEvent = false;
		Preprocess();
	}

	m_ObjectsTree.Breathe();

}

//##ModelId=3DCD7F0A0071 ve background map 
void KScenePlaceC::Paint()
{//������ �Ļ滭����
	
	if (!m_ispaint)
	{
		if  (g_GameWorld)
		    g_GameWorld->ParentNode_map->removeAllChildren();
		//g_GameWorld->ParentNode_Bigmap->removeAllChildren();
		//g_GameWorld->ParentNode_objabove->removeAllChildren();
		blackLoop++;
		return;
	}

	IR_UpdateTime();

	if (!g_GameWorld)
		return;

	//blackLoop++;

	if (m_bInited == false || m_szPlaceRootPath[0] == 0)
		return;

	if (m_bRenderGround)
	{
		m_bRenderGround = false;
		//PrerenderGround(false); //�滭·��
	}
#ifdef WIN32
	EnterCriticalSection(&m_ProcessCritical);
#else
	pthread_mutex_lock(&m_ProcessCritical);
#endif
	bool bPrerenderGroundImg = PaintBackGround();	//�Ƿ��˱���ͼ

    if (!bPrerenderGroundImg)    //�������
    {
        PaintBackGroundCloud();  //��������
    }
	   

	blackLoop = 0;

	unsigned int i;
	int g_nServiceLoop=0;
	for (i = 0; i <SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)  //SPWP_NUM_REGIONS_IN_PROCESS_AREA
	{//�滭��ͼ
		if (m_pInProcessAreaRegions[i])
		{//��Ͳ� ���� · ��Ƥ ˮ��
//	    	m_pInProcessAreaRegions[i]->PaintGround(i,1,m_nSceneId); //ȫ��
//		    m_pInProcessAreaRegions[i]->PaintGround(i,0,m_nSceneId); //����
//            m_pInProcessAreaRegions[i]->PaintBuildinObj(&m_RepresentArea, i, m_IsClearMap);
			
            m_pInProcessAreaRegions[i]->PaintGround_old(bPrerenderGroundImg, 0);
            //ve nen nen dat
		}
	}
	
	m_ObjectsTree.Paint(&m_RepresentArea,IPOT_RL_COVER_GROUND);//���ϵ���Ʒ
	m_ObjectsTree.Paint(&m_RepresentArea,IPOT_RL_OBJECT);	 //���� ���� ���� ��ľ��

	if (!nIsHideTreeAndBuilding)//ve tren dau cay coi nha tren dau
	{
		for (i = 0; i < m_nNumObjsAbove; i++)
		{///�ϲ�  һЩ�ݶ�
			KScenePlaceRegionC::PaintAboveHeadObj_old(m_pObjsAbove[i],&m_RepresentArea);
		}
	}
	//ve tren dau cay coi nha tren dau
	m_ObjectsTree.Paint(&m_RepresentArea, IPOT_RL_INFRONTOF_ALL);  //���� �ƺŵ�  ��BUG
	
	// ������������
	//if(m_pWeather)
	//	m_pWeather->Render(g_pRepresent);

	PaintOverCloud();	 //�滭 �ϲ���

#ifdef WIN32
	LeaveCriticalSection(&m_ProcessCritical);
#else
	pthread_mutex_unlock(&m_ProcessCritical);
#endif

//�滭�ϰ�
 //   for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	//{//�滭 �ͻ��� 9������� �ϰ���
	//   if (m_pInProcessAreaRegions[i])
	//	 m_pInProcessAreaRegions[i]->PaintObstacle();
	//}

}

BOOL KScenePlaceC::GetMapNextMovePos()
{
	int nReg=FALSE;
	for (int i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	{
		if (m_pInProcessAreaRegions[i])
		{
			if (m_pInProcessAreaRegions[i]->GetNextMapPos())
			{
				nReg=TRUE;
				break;
			}
		}
	}
	return nReg;
}




//##ModelId=3DCE68BB0238
void KScenePlaceC::ChangeLoadArea()
{
	SetRegionsToLoad();
}
//����س�
void KScenePlaceC::ClearProcessArea()
{
	if (g_GameWorld)
		g_GameWorld->FreeAllSprite();
	//����ͼ��ʱ��ȫ��ɾ������
}

//##ModelId=3DBF946D0053
void KScenePlaceC::ChangeProcessArea(bool isClearAll)
{
	KRUImage*	pImage = NULL;
	/*RECT	rc;
	rc.left = (m_FocusRegion.x - 1) * KScenePlaceRegionC::RWPP_AREGION_WIDTH;
	rc.top  = (m_FocusRegion.y - 1) *  KScenePlaceRegionC::RWPP_AREGION_HEIGHT;
	rc.right  = rc.left + SPWP_PROCESS_RANGE * KScenePlaceRegionC::RWPP_AREGION_WIDTH;
	rc.bottom = rc.top  + SPWP_PROCESS_RANGE * KScenePlaceRegionC::RWPP_AREGION_HEIGHT;
	*/
#ifdef WIN32
	EnterCriticalSection(&m_ProcessCritical);
#else
	pthread_mutex_lock(&m_ProcessCritical);
#endif
	int h,v,i;
	for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	{//�����������
		if (m_pInProcessAreaRegions[i])
		{//#define INSIDE_AREA(h, v, range) ( ((h) - m_FocusRegion.x) * ((h) - m_FocusRegion.x) <= (range * range) && ((v) - m_FocusRegion::y) * ((v) - m_FocusRegion::y) <= (range * range) )
			  m_pInProcessAreaRegions[i]->GetRegionIndex(h, v);
			  if (/*!isClearAll && */INSIDE_AREA(h, v, 1) == 0)
			  {//ֻ��һ������û�����
				m_pInProcessAreaRegions[i]->LeaveProcessArea(); //�뿪ԭ��������
				/*	char nRegKey[32]={0};
				   if (g_GameWorld)
				   {
						t_sprintf(nRegKey,"%d_%d-%d-dimian",m_nSceneId,h,v);
						std::string nfullKey = nRegKey;
						CCNode *nTenpNode=NULL;
						nTenpNode = (g_GameWorld->ParentNode_map)->getChildByTagKey(nRegKey);
						if (nTenpNode && nTenpNode->isVisible())
							nTenpNode->setVisible(false);
						(g_GameWorld->ParentNode_map)->removeChildByTagKey(nfullKey,true);
						nTenpNode =NULL;
						t_sprintf(nRegKey,"%d_%d-%d-part",m_nSceneId,h,v);
						std::string  nPartKey = nRegKey;
						nTenpNode = (g_GameWorld->ParentNode_map)->getChildByTagKey(nPartKey);
						if (nTenpNode && nTenpNode->isVisible())
							nTenpNode->setVisible(false);

						//(g_GameWorld->ParentNode_map)->removeChildByTagKey(nPartKey,true);
				   }*/
			  }
			   m_pInProcessAreaRegions[i] = NULL;
		}
	}
#ifdef WIN32
	EnterCriticalSection(&m_RegionListAdjustCritical);
#else
    pthread_mutex_lock(&m_RegionListAdjustCritical);
#endif
	int nNum;
	if (m_nFirstToLoadIndex < 0)
		nNum = SPWP_MAX_NUM_REGIONS;
	else
		nNum = m_nFirstToLoadIndex;
	for (i = 0; i < nNum; i++)
	{
		m_pRegions[i]->GetRegionIndex(h, v);

		if (INSIDE_AREA(h, v, 1))
		{
			GET_IN_PROCESS_AREA_REGION(h, v) = m_pRegions[i];
			pImage = m_pRegions[i]->GetPrerenderGroundImage();
			if (pImage == NULL && l_bPrerenderGround)
			{//�Ƿ�������Ⱦ
				pImage = GetFreeGroundImage();
				//_ASSERT(pImage);
				//if (!pImage)
				//	continue;
			}
			m_pRegions[i]->EnterProcessArea(pImage); //�����������
		}
	}
#ifdef WIN32
	LeaveCriticalSection(&m_RegionListAdjustCritical);
	LeaveCriticalSection(&m_ProcessCritical);
#else
    pthread_mutex_unlock(&m_RegionListAdjustCritical);
	pthread_mutex_unlock(&m_ProcessCritical);
#endif

	if (m_nFirstToLoadIndex < 0 || m_nFirstToLoadIndex >= SPWP_PROCESS_PRERENDER_REGION_COUNTER_TRIGGER)
	{
		m_bPreprocessEvent = true;
		m_bRenderGround = true;
	}
}

void KScenePlaceC::PrerenderGround(bool bForce)
{
#ifdef WIN32
	EnterCriticalSection(&m_RegionListAdjustCritical);
	for (int i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	{
		if (m_pInProcessAreaRegions[i])
			m_pInProcessAreaRegions[i]->PrerenderGround(bForce);
	}
	LeaveCriticalSection(&m_RegionListAdjustCritical);
#else
pthread_mutex_lock(&m_RegionListAdjustCritical);
for (int i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
{
	if (m_pInProcessAreaRegions[i])
		m_pInProcessAreaRegions[i]->PrerenderGround(bForce);
}
pthread_mutex_unlock(&m_RegionListAdjustCritical);
#endif
}

//##ModelId=3DBFA1460230
void KScenePlaceC::Preprocess()
{
	unsigned int i, j, dx, dy, nTotalLineObj = 0;

	struct
	{
		KIpotBuildinObj*	pObjsPoint;
		KIpotBuildinObj*	pObjsLine;
		KIpotBuildinObj*	pObjsTree;
		KBuildinObj*		pObjsAbove;
		unsigned int		nNumObjsPoint;
		unsigned int		nNumObjsLine;
		unsigned int		nNumObjsTree;
		unsigned int		nNumObjsAbove;
	}RegionRtoData[SPWP_NUM_REGIONS_IN_PROCESS_AREA] = { 0 };
#ifdef WIN32
	EnterCriticalSection(&m_ProcessCritical);
#else
    pthread_mutex_lock(&m_ProcessCritical);
#endif

	ClearPreprocess(false);

	m_ObjectsTree.SetPermanentBranchPos(
		m_FocusPosition.x - KScenePlaceRegionC::RWPP_AREGION_WIDTH * 2,
		m_FocusPosition.x + KScenePlaceRegionC::RWPP_AREGION_WIDTH * 2,
		m_FocusPosition.y - KScenePlaceRegionC::RWPP_AREGION_HEIGHT * 2);

	//--------��ȡ�ڽ�������б�----------
	for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	{
		if (m_pInProcessAreaRegions[i])
		{
			m_pInProcessAreaRegions[i]->GetBuildinObjs(
				RegionRtoData[i].pObjsPoint, RegionRtoData[i].nNumObjsPoint,
				RegionRtoData[i].pObjsLine, RegionRtoData[i].nNumObjsLine,
				RegionRtoData[i].pObjsTree, RegionRtoData[i].nNumObjsTree);
			nTotalLineObj += RegionRtoData[i].nNumObjsLine;
			//��ȡ�������ĸ߿�����
			RegionRtoData[i].nNumObjsAbove = m_pInProcessAreaRegions[i]->
				GetAboveHeadLayer(RegionRtoData[i].pObjsAbove);
			m_nNumObjsAbove += RegionRtoData[i].nNumObjsAbove;
		}
	}

	//--------����߿ն���---------
	if (m_nNumObjsAbove)
	{
		m_pObjsAbove = (KBuildinObj**)malloc(sizeof(KBuildinObj*) * m_nNumObjsAbove);
		m_nNumObjsAbove = 0;
		if (m_pObjsAbove)
		{
			for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
			{
				while(RegionRtoData[i].nNumObjsAbove)
				{
					RegionRtoData[i].nNumObjsAbove--;
					KBuildinObj* pBio = &RegionRtoData[i].pObjsAbove[RegionRtoData[i].nNumObjsAbove];
					for (j = 0; j < m_nNumObjsAbove; j++)
					{
						KBuildinObj* pBio2 = m_pObjsAbove[j];
						if ((pBio->oPos1.y < pBio2->oPos1.y) ||
							(pBio->oPos1.y == pBio2->oPos1.y &&
								(pBio->oPos1.z < pBio2->oPos1.z)))
						{
							break;
						}
					}
					for (unsigned int k = m_nNumObjsAbove; k > j; k--)
						m_pObjsAbove[k] = m_pObjsAbove[k - 1];
					m_pObjsAbove[j] = &RegionRtoData[i].pObjsAbove[RegionRtoData[i].nNumObjsAbove];
					m_nNumObjsAbove ++;
				}
			}
		}			
	}

	//--------��������ʽ����Ķ���---------
	class TreeObjSet : public KNode
	{
	public:
		float	fAngleXY;
		float	fNodicalY;
		int		nLength2;
		POINT	oLP1, oLP2;
		KIpotBuildinObj*	pObjs;
	};

	KList		List;
	TreeObjSet	*pNode1 = NULL, *pNode2 = NULL;
	KIpotBuildinObj* pObj = NULL;

	//---��ͬ��һ��ֱ���ϵ�����һ��--
	for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	{
		for (j = 0; j < RegionRtoData[i].nNumObjsTree; j++)
		{
			pObj = &RegionRtoData[i].pObjsTree[j];
			
			pNode1 = (TreeObjSet*)List.GetHead();
			while (pNode1)
			{
				if (SM_IsLineLinkable(pObj->pBio->fAngleXY,
					pObj->pBio->fNodicalY,
					pNode1->fAngleXY, pNode1->fNodicalY))
				{
					break;
				}
				pNode1 = (TreeObjSet*)pNode1->GetNext();
			};

			if (pNode1 == NULL)
			{
				if ((pNode1 = new TreeObjSet) == NULL)
				{
					i = SPWP_NUM_REGIONS_IN_PROCESS_AREA;
					break;
				}
				pNode1->pObjs = pObj;
				pNode1->oLP1 = pObj->oPosition;
				pNode1->oLP2 = pObj->oEndPos;
				pNode1->fAngleXY  = pObj->fAngleXY  = pObj->pBio->fAngleXY;
				pNode1->fNodicalY = pObj->fNodicalY = pObj->pBio->fNodicalY;
				List.AddHead(pNode1);
				continue;
			}
			
			pObj->fAngleXY  = pNode1->fAngleXY;
			pObj->fNodicalY = pNode1->fNodicalY;

			int x = pObj->oPosition.x;

			if (x <  pNode1->pObjs->oPosition.x)
			{
				pObj->pBrother = pNode1->pObjs;
				pNode1->pObjs = pObj;
			}
			else
			{
				KIpotBuildinObj* pSortStop = pNode1->pObjs;
				while(pSortStop->pBrother)
				{
					if (x < ((KIpotBuildinObj*)pSortStop->pBrother)->oPosition.x)
						break;
					pSortStop = (KIpotBuildinObj*)pSortStop->pBrother;
				};
				pObj->pBrother = pSortStop->pBrother;
				pSortStop->pBrother = pObj;
			}
			if (pNode1->oLP1.x > pObj->oPosition.x)
				pNode1->oLP1 = pObj->oPosition;
			if (pNode1->oLP2.x < pObj->oEndPos.x)
				pNode1->oLP2 = pObj->oEndPos;
		}
	}
	
	//----��������ϰ���������----
	pNode1 = (TreeObjSet*)List.GetHead();
	while(pNode1)
	{
		dx = pNode1->oLP1.x - pNode1->oLP2.x;
		dy = pNode1->oLP1.y - pNode1->oLP2.y;
		pNode1->nLength2 = dx * dx + dy * dy;
		pNode1 = (TreeObjSet*)pNode1->GetNext();
	};

	KList		List2;
	while(pNode1 = (TreeObjSet*)List.GetHead())
	{
		pNode2 = (TreeObjSet*)pNode1->GetNext();
		while(pNode2)
		{
			if (pNode1->nLength2 < pNode2->nLength2)
				pNode1 = pNode2;
			pNode2 = (TreeObjSet*)pNode2->GetNext();
		};
		pNode1->Remove();
		List2.AddTail(pNode1);
	};
	
	//----�Ѱ�����ʽ����Ķ�����������-----
	while(pNode1 = (TreeObjSet*)List2.RemoveHead())
	{
		while(pObj = pNode1->pObjs)
		{
			pNode1->pObjs = (KIpotBuildinObj*)pObj->pBrother;
			pObj->pBrother = NULL;
			m_ObjectsTree.AddBranch(pObj);
		}
		delete pNode1;	
		pNode1=NULL;
	};

	//----���߷�ʽ����Ķ�����и����߳�������-----
	if (nTotalLineObj)
	{
		struct LineObjItem//---�����߷�ʽ����Ķ���-----
		{
			int		nLength2;
			KIpotBuildinObj*	pObj;
		};
		LineObjItem* pNodeList = (LineObjItem*)malloc(sizeof(LineObjItem) * nTotalLineObj);
		nTotalLineObj = 0;
		if (pNodeList)
		{
			for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
			{
				for (j = 0; j < RegionRtoData[i].nNumObjsLine; j++)
				{
					KIpotBuildinObj* pObj = &RegionRtoData[i].pObjsLine[j];
					dx = pObj->oEndPos.x - pObj->oPosition.x;
					dy = pObj->oEndPos.y - pObj->oPosition.y;
					int nLength2 = dx * dx + dy * dy;
					unsigned int k;
					for (k = 0; k < nTotalLineObj; k++)
					{
						if (nLength2 > pNodeList[k].nLength2)
						{
							for (unsigned int j = nTotalLineObj; j > k; j--)
								pNodeList[j] = pNodeList[j - 1];
							pNodeList[k].pObj = pObj;
							pNodeList[k].nLength2 = nLength2;
							break;
						}
					}
					if (k == nTotalLineObj)
					{
						pNodeList[nTotalLineObj].pObj = pObj;
						pNodeList[nTotalLineObj].nLength2 = nLength2;
					}
					nTotalLineObj++;
				}
			}
			//----���߷�ʽ����Ķ�����������-----
			for (i = 0; i < nTotalLineObj; i++)
			{
				m_ObjectsTree.AddLeafLine(pNodeList[i].pObj);
			}
			free(pNodeList);
			pNodeList = NULL;
		}
	}

	//----�ѵ㷽ʽ����Ķ�����������-----
	for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	{
		for (j = 0; j < RegionRtoData[i].nNumObjsPoint; j++)
		{
			m_ObjectsTree.AddLeafPoint(&RegionRtoData[i].pObjsPoint[j]);
		}
	}

	
	//----�ѳ����ڽ���Դ������-----
	/*KBuildInLightInfo* pLights = NULL;
	for (i = 0; i < SPWP_NUM_REGIONS_IN_PROCESS_AREA; i++)
	{

		if (m_pInProcessAreaRegions[i])
		{
			j = m_pInProcessAreaRegions[i]->GetBuildinLights(pLights);  //�ڽ���Դ
			if (j)
				m_ObjectsTree.AddBuildinLight(pLights, j);			
		}
	}*/

	RECT	KeepArea;
	KeepArea.left = (m_FocusRegion.x - 1) * KScenePlaceRegionC::RWPP_AREGION_WIDTH - SPWP_RTO_HALF_RANGE;
	KeepArea.right = KeepArea.left + KScenePlaceRegionC::RWPP_AREGION_WIDTH * SPWP_PROCESS_RANGE + SPWP_RTO_HALF_RANGE * 2;
	KeepArea.top = (m_FocusRegion.y - 1) * KScenePlaceRegionC::RWPP_AREGION_HEIGHT - SPWP_RTO_HALF_RANGE;
	KeepArea.bottom = KeepArea.top + KScenePlaceRegionC::RWPP_AREGION_HEIGHT * SPWP_PROCESS_RANGE + SPWP_RTO_HALF_RANGE * 2;
	m_ObjectsTree.StrewRtoLeafs(KeepArea);
#ifdef WIN32
	LeaveCriticalSection(&m_ProcessCritical);
#else
    pthread_mutex_unlock(&m_ProcessCritical);
#endif
}

//##ModelId=3DCCBD7B0239
void KScenePlaceC::ClearPreprocess(int bIncludeRto)
{
	if (m_pObjsAbove)
	{
		free(m_pObjsAbove);
		m_pObjsAbove = NULL;

		/*char nRegKey[32]={0};//����9��������ܽ��
		t_sprintf(nRegKey,"above-0");
		std::string nCurRegKey = nRegKey;
		if (g_GameWorld)
			g_GameWorld->ParentNode_objabove->removeChildByTagKey(nCurRegKey,true);
		*/
	}
	m_nNumObjsAbove = 0;
#ifdef WIN32
	EnterCriticalSection(&m_ProcessCritical);
	if (bIncludeRto == false)
		m_ObjectsTree.Fell();
	else
		m_ObjectsTree.Clear();
	LeaveCriticalSection(&m_ProcessCritical);
#else
//	pthread_mutex_lock(&m_ProcessCritical);//ԭ����ע������
	if (bIncludeRto == false)
		m_ObjectsTree.Fell();
	else
		m_ObjectsTree.Clear();
//	pthread_mutex_unlock(&m_ProcessCritical);//ԭ����ע������
#endif

}

void KScenePlaceC::ProjectDistToSpaceDist(int& nXDistance, int& nYDistance)
{
	nYDistance = nYDistance + nYDistance;
}

void KScenePlaceC::ViewPortCoordToSpaceCoord(int& nX, int& nY, int nZ)
{
	if (g_GameWorld)//��Ļ����---��������
	    SubWorld[0].GetMpsByLocalPosition(nX, nY, nZ);
	else
	{
		nX = nX + m_RepresentArea.left + SPWP_REPRESENT_RECT_WINDAGE_X;
		nY = (nY + ((nZ * 887) >> 10)) * 2 + m_RepresentArea.top  + SPWP_REPRESENT_RECT_WINDAGE_T * 2;
	}
}

void KScenePlaceC::GetRegionLeftTopPos(int nRegionX, int nRegionY, int& nLeft, int& nTop)
{
	nLeft = nRegionX * KScenePlaceRegionC::RWPP_AREGION_WIDTH;
	nTop  = nRegionY * KScenePlaceRegionC::RWPP_AREGION_HEIGHT;
}

void KScenePlaceC::ARegionLoaded(KScenePlaceRegionC* pRegion)
{//��½ʱ�����ڵ�����
	//CCAssert(pRegion,"");
	if (pRegion==NULL)
		return;

	//����ռ�����ϵ���������Ԥ����Χ�򴥷�Ԥ�����ź�
	int	h, v;
#ifdef WIN32
	EnterCriticalSection(&m_RegionListAdjustCritical);
#else
	pthread_mutex_lock(&m_RegionListAdjustCritical);
#endif
	int nCount;
	if (m_nFirstToLoadIndex >= 0)		
	{
		nCount = m_nFirstToLoadIndex;
		if (m_pRegions[m_nFirstToLoadIndex] == pRegion)
		{
			m_nFirstToLoadIndex++;
			if (m_nFirstToLoadIndex == SPWP_MAX_NUM_REGIONS)
				m_nFirstToLoadIndex = -1;
		}
	}
	else
	{
		nCount = SPWP_MAX_NUM_REGIONS - 1;
	}
	for (h = 0; h < nCount; h++)
	{
		pRegion->SetNestRegion(m_pRegions[h]);
		m_pRegions[h]->SetNestRegion(pRegion);
	}
#ifdef WIN32
	LeaveCriticalSection(&m_RegionListAdjustCritical);
	if (m_nFirstToLoadIndex < 0)//�Ѿ�������� �������ź�
		ResetEvent(m_hLoadRegionEvent);
#else
    pthread_mutex_unlock(&m_RegionListAdjustCritical);
	if (m_nFirstToLoadIndex < 0)//�Ѿ�������� �������ź�
		ResetEvent(m_hLoadRegionEvent);
#endif

	if (nCount >= SPWP_PROCESS_PRERENDER_REGION_COUNTER_TRIGGER)
	{
		SetLoadingStatus(false);
		m_bRenderGround = true;
	}

	KRUImage* pImage = NULL;
	pRegion->GetRegionIndex(h, v);
	if (INSIDE_AREA(h, v, 1))
	{
#ifdef WIN32
		EnterCriticalSection(&m_ProcessCritical);
#else
        pthread_mutex_lock(&m_ProcessCritical);
#endif
		if (l_bPrerenderGround)
			pImage = GetFreeGroundImage();
//		_ASSERT(pImage);
		//if (pImage)
		   pRegion->EnterProcessArea(pImage);

		 GET_IN_PROCESS_AREA_REGION(h, v) = pRegion;

		if (nCount >= 8)
			m_bPreprocessEvent = true;
#ifdef WIN32
		LeaveCriticalSection(&m_ProcessCritical);
#else
        pthread_mutex_unlock(&m_ProcessCritical);
#endif
	}

	//����highlight��special object
	if (m_nHLSpecialObjectBioIndex != SPWP_NO_HL_SPECAIL_OBJECT &&
		h == m_nHLSpecialObjectRegionX && v == m_nHLSpecialObjectRegionY)
	{
#ifdef WIN32
		EnterCriticalSection(&m_ProcessCritical);
		pRegion->SetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
		LeaveCriticalSection(&m_ProcessCritical);
#else
        pthread_mutex_lock(&m_ProcessCritical);
		pRegion->SetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
        pthread_mutex_unlock(&m_ProcessCritical);
#endif
	}

	if (m_pfunRegionLoadedCallback)
		m_pfunRegionLoadedCallback(h, v);
}

KRUImage* KScenePlaceC::GetFreeGroundImage()
{
	for (int i = 0; i < m_nNumGroundImagesAvailable; i++)
	{
		if (m_RegionGroundImages[i].GROUND_IMG_OCCUPY_FLAG == false)
			return (&m_RegionGroundImages[i]);
	}
	return NULL;
}

long KScenePlaceC::GetObstacleInfo(int nX, int nY)
{
	POINT	ri;
	ri.x = nX / KScenePlaceRegionC::RWPP_AREGION_WIDTH;		//��������
	ri.y = nY / KScenePlaceRegionC::RWPP_AREGION_HEIGHT;    //��������
	
	if (INSIDE_AREA(ri.x, ri.y, 1))
	{
		KScenePlaceRegionC* pRegion = GET_IN_PROCESS_AREA_REGION(ri.x, ri.y);
		if (pRegion)
			return pRegion->GetObstacleInfo(nX, nY);
	}
	return Obstacle_Normal;
}

long KScenePlaceC::GetObstacleInfoMin(int nX, int nY, int nOffX, int nOffY)
{
	POINT	ri;
	ri.x = nX / KScenePlaceRegionC::RWPP_AREGION_WIDTH;
	ri.y = nY / KScenePlaceRegionC::RWPP_AREGION_HEIGHT;
	
	if (INSIDE_AREA(ri.x, ri.y, 1))
	{
		KScenePlaceRegionC* pRegion = GET_IN_PROCESS_AREA_REGION(ri.x, ri.y);
		if (pRegion)
			return pRegion->GetObstacleInfoMin(nX, nY, nOffX, nOffY);
	}
	return Obstacle_Normal;
}

void KScenePlaceC::RepresentShellReset()
{
	m_bRenderGround = true;
	for (int i = 0; i < m_nNumGroundImagesAvailable; i++)
		m_RegionGroundImages[i].GROUND_IMG_OK_FLAG = false;
}

//���ó�����һ�����򱻼�����Ϻ�Ļص�����
void  KScenePlaceC::SetRegionLoadedCallback(funScenePlaceRegionLoadedCallback pfunCallback)
{
	m_pfunRegionLoadedCallback = pfunCallback;
}

void  KScenePlaceC::SetHightLightSpecialObject(int nRegionX, int nRegionY, int nBioIndex)
{
	KScenePlaceRegionC* pRegion = NULL;
#ifdef WIN32
	EnterCriticalSection(&m_RegionListAdjustCritical);
#else
	pthread_mutex_lock(&m_RegionListAdjustCritical);
#endif
	{
		if (m_nHLSpecialObjectBioIndex != SPWP_NO_HL_SPECAIL_OBJECT)
		{
			pRegion = GetLoadedRegion(m_nHLSpecialObjectRegionX, m_nHLSpecialObjectRegionY);
			if (pRegion)
			{
#ifdef WIN32
				EnterCriticalSection(&m_ProcessCritical);
				pRegion->UnsetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
				LeaveCriticalSection(&m_ProcessCritical);
#else
				pthread_mutex_lock(&m_ProcessCritical);
				pRegion->UnsetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
				pthread_mutex_unlock(&m_ProcessCritical);
#endif
			}
		}

		m_nHLSpecialObjectRegionX = nRegionX;
		m_nHLSpecialObjectRegionY = nRegionY;
		m_nHLSpecialObjectBioIndex = nBioIndex;

		if (m_nHLSpecialObjectBioIndex != SPWP_NO_HL_SPECAIL_OBJECT)
		{
			pRegion = GetLoadedRegion(m_nHLSpecialObjectRegionX, m_nHLSpecialObjectRegionY);
			if (pRegion)
			{
#ifdef WIN32
				EnterCriticalSection(&m_ProcessCritical);
				pRegion->SetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
				LeaveCriticalSection(&m_ProcessCritical);
#else
				pthread_mutex_lock(&m_ProcessCritical);
				pRegion->SetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
				pthread_mutex_unlock(&m_ProcessCritical);
#endif
			}
		}
	}
#ifdef WIN32
	LeaveCriticalSection(&m_RegionListAdjustCritical);
#else
    pthread_mutex_unlock(&m_RegionListAdjustCritical);
#endif
}

void  KScenePlaceC::UnsetHightLightSpecialObject()
{
	if (m_nHLSpecialObjectBioIndex != SPWP_NO_HL_SPECAIL_OBJECT)
	{
#ifdef WIN32
		EnterCriticalSection(&m_RegionListAdjustCritical);
		KScenePlaceRegionC* pRegion = GetLoadedRegion(m_nHLSpecialObjectRegionX, m_nHLSpecialObjectRegionY);
		if (pRegion)
		{
			EnterCriticalSection(&m_ProcessCritical);
			pRegion->UnsetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
			LeaveCriticalSection(&m_ProcessCritical);
		}
		LeaveCriticalSection(&m_RegionListAdjustCritical);
#else
		pthread_mutex_lock(&m_RegionListAdjustCritical);
		KScenePlaceRegionC* pRegion = GetLoadedRegion(m_nHLSpecialObjectRegionX, m_nHLSpecialObjectRegionY);
		if (pRegion)
		{
			pthread_mutex_lock(&m_ProcessCritical);
			pRegion->UnsetHightLightSpecialObject(m_nHLSpecialObjectBioIndex);
			pthread_mutex_unlock(&m_ProcessCritical);
		}
        pthread_mutex_unlock(&m_RegionListAdjustCritical);
#endif


		m_nHLSpecialObjectBioIndex = SPWP_NO_HL_SPECAIL_OBJECT;
	}
}

KScenePlaceRegionC*	KScenePlaceC::GetLoadedRegion(int h, int v)
{
#ifdef WIN32
	EnterCriticalSection(&m_RegionListAdjustCritical);
#else
     pthread_mutex_lock(&m_RegionListAdjustCritical);
#endif
	int nCount;
	KScenePlaceRegionC* pRegion = NULL;
	if (m_nFirstToLoadIndex < 0)
		nCount = SPWP_MAX_NUM_REGIONS;
	else
		nCount = m_nFirstToLoadIndex;
	for (int i = 0; i < nCount; i++)
	{
		int rh, rv;
		m_pRegions[i]->GetRegionIndex(rh, rv);
		if (rh == h && rv == v)
		{
			pRegion = m_pRegions[i];
			break;
		}
	}
#ifdef WIN32
	LeaveCriticalSection(&m_RegionListAdjustCritical);
#else
    pthread_mutex_unlock(&m_RegionListAdjustCritical);
#endif
	return pRegion;
}
//��ȡ���������ƺ�ID ����
void KScenePlaceC::GetSceneNameAndFocus(char* pszName,
										int& nId, 
										int& nX, 
										int& nY,
										char* pszType)
{
	if (pszName==NULL) return;
	strcpy(pszName, m_szSceneName);
    strcpy(pszType,m_szMapType);
	nId = m_nSceneId;
	nX = (m_FocusPosition.x) / 32;
	nY = (m_FocusPosition.y) / 64;
}

void KScenePlaceC::GetSceneFocus(int& nId, int& nX, int& nY)
{
	nId = m_nSceneId;
	nX = m_FocusPosition.x;
	nY = m_FocusPosition.y;
}

void KScenePlaceC::SetAmbient(DWORD dwAmbient)
{
	m_ObjectsTree.SetAmbient(dwAmbient);
}

void KScenePlaceC::SetCurrentTime(DWORD dwCurrentTime)
{
	m_nCurrentTime = (dwCurrentTime/100)%1440;
	m_ObjectsTree.SetCurrentTime(m_nCurrentTime);
}

void KScenePlaceC::SetEnvironmentLight(int idx, BYTE r, BYTE g, BYTE b)
{
	m_EnLight.SetLight(r, g, b, idx);
}

void KScenePlaceC::EnableBioLights(bool bEnable)
{
	m_ObjectsTree.EnableBioLights(bEnable);
}

void KScenePlaceC::EnableDynamicLights(bool bEnable)
{
	m_ObjectsTree.EnableDynamicLights(bEnable);
}

void KScenePlaceC::ChangeWeather(int nWeatherID)
{
	/*if (m_bEnableWeather == false)
		return;
	if(m_pWeather)
	{
		if(nWeatherID == WEATHERID_NOTHING)
			m_pWeather->ShutDown();
		else
			return;
	}
	else
	{
		if(nWeatherID == WEATHERID_NOTHING)
			return;
		else
		{
			m_pWeather = new KWeatherRain;
			if(!m_pWeather->ReadInfoFromIniFile(nWeatherID))
			{
				delete m_pWeather;
				m_pWeather = NULL;
			}
		}
	}*/
}


/*void KScenePlaceC::LoadSymbol(int nSubWorldID)
{
	if (nSubWorldID)
		m_Map.LoadSymbol(nSubWorldID);
	else
		m_Map.LoadSymbol(SubWorld[0].m_SubWorldID);
}
 */


void KScenePlaceC::ClearBgInfo()
{
	m_nBGNum = 0;
	m_nOCNum = 0;
	m_nBCNum = 0;
	
	memset(m_pBGImg, 0, sizeof(m_pBGImg));
	m_bBGImg = false;
	memset(&m_pOCImg, 0, sizeof(m_pOCImg));
	m_bOCImg = false;
	memset(&m_pBCImg, 0, sizeof(m_pBCImg));
	m_bBCImg = false;

}

void KScenePlaceC::LoadIni(KIniFile *pIni)
{
	m_nBGNum = 0;
	m_nOCNum = 0;
	m_nBCNum = 0;

	memset(m_pBGImg, 0, sizeof(m_pBGImg));
	m_bBGImg = false;
	memset(&m_pOCImg, 0, sizeof(m_pOCImg));
	m_bOCImg = false;
	memset(&m_pBCImg, 0, sizeof(m_pBCImg));
	m_bBCImg = false;

	if (pIni)
	{
		int nCount = 0;
		    pIni->GetInteger("Main", "Count", 0, &nCount);
		
		if (nCount)
		{
			int i, j;
			char szSection[64]={0}, szKeyName[64]={0};
			for (i = 0; i < nCount; i ++)
			{
				int nValue = 0;
				t_sprintf(szSection, "%d", i);
				pIni->GetInteger(szSection, "Type", 0, &nValue);
				if (nValue)
				{
					switch (nValue)
					{
					case BACKGROUND_IMAGE:
						if (m_nBGNum < MAX_BACKGROUND_IMAGE)
						{
							pIni->GetInteger(szSection, "AreaLeft", 0, &nValue);
							BGArea[m_nBGNum].left = nValue;
							pIni->GetInteger(szSection, "AreaTop", 0, &nValue);
							BGArea[m_nBGNum].top = nValue;
							pIni->GetInteger(szSection, "AreaRight", 0, &nValue);
							BGArea[m_nBGNum].right = nValue;
							pIni->GetInteger(szSection, "AreaBottom", 0, &nValue);
							BGArea[m_nBGNum].bottom = nValue;

							m_pBGImg[m_nBGNum].nType = ISI_T_BITMAP16; //ISI_T_SPR;//
							m_pBGImg[m_nBGNum].bRenderStyle = IMAGE_RENDER_STYLE_OPACITY;
							m_pBGImg[m_nBGNum].uImage = 0;
							m_pBGImg[m_nBGNum].nISPosition = IMAGE_IS_POSITION_INIT;
							m_pBGImg[m_nBGNum].bRenderFlag = 0;
							pIni->GetString(szSection, "Image", "", m_pBGImg[m_nBGNum].szImage, sizeof(m_pBGImg[m_nBGNum].szImage));
							pIni->GetInteger(szSection, "PicCenterPointX", 0, &m_pBGImg[m_nBGNum].oPosition.nX);
							pIni->GetInteger(szSection, "PicCenterPointY", 0, &m_pBGImg[m_nBGNum].oPosition.nY);
							m_pBGImg[m_nBGNum].oPosition.nZ = 0;
							m_pBGImg[m_nBGNum].nFrame = -1;
							//m_pBGImg[m_nBGNum].nFlipTime = IR_GetCurrentTime();
							m_pBGImg[m_nBGNum].nNumFrames = 0;
							//KImageParam	Param;
							//if (m_ImageStore.GetImageParam(m_pBGImg[m_nBGNum].szImage,ISI_T_BITMAP16, &Param))
							//SetSize(Param.nWidth, Param.nHeight);
							{
								m_pBGImg[m_nBGNum].nNumFrames = 0;//Param.nNumFrames;
								m_pBGImg[m_nBGNum].nInterval  = 0;//Param.nInterval;		//֡���
								m_pBGImg[m_nBGNum].nDirs      = 0; //Param.nNumFramesGroup; //�ܷ�����
							}
							m_nBGNum++;
						}
						break;
					case OVER_CLOUD_IMAGE:
					{
						pIni->GetInteger(szSection, "AreaLeft", 0, &nValue);
						OCArea.left = nValue;
						pIni->GetInteger(szSection, "AreaTop", 0, &nValue);
						OCArea.top = nValue;
						pIni->GetInteger(szSection, "AreaRight", 0, &nValue);
						OCArea.right = nValue;
						pIni->GetInteger(szSection, "AreaBottom", 0, &nValue);
						OCArea.bottom = nValue;
						for (j = 0; j < MAX_CLOUD_IMAGE; j++)
						{	
							m_pOCImg[m_nOCNum].nType = ISI_T_SPR;
							m_pOCImg[m_nOCNum].Color.Color_b.a = 255;
							m_pOCImg[m_nOCNum].bRenderStyle = IMAGE_RENDER_STYLE_ALPHA;
							m_pOCImg[m_nOCNum].uImage = 0;
							m_pOCImg[m_nOCNum].nISPosition = IMAGE_IS_POSITION_INIT;
							m_pOCImg[m_nOCNum].bRenderFlag = RUIMAGE_RENDER_FLAG_REF_SPOT;
							t_sprintf(szKeyName, "Image%d", m_nOCNum);
							pIni->GetString(szSection, szKeyName, "", m_pOCImg[m_nOCNum].szImage, sizeof(m_pOCImg[m_nOCNum].szImage));
							m_pOCImg[m_nOCNum].oPosition.nX = ::GetRandomNumber(0, visibleSize.width);
							m_pOCImg[m_nOCNum].oPosition.nY = ::GetRandomNumber(0, visibleSize.height);
							m_pOCImg[m_nOCNum].oPosition.nZ = 0;
							m_pOCImg[m_nOCNum].nFrame = 0;
							m_nOCNum++;
						}
					}
						
					break;
					case BACKGROUND_CLOUD_IMAGE:
					{
						pIni->GetInteger(szSection, "AreaLeft", 0, &nValue);
						BCArea.left = nValue;
						pIni->GetInteger(szSection, "AreaTop", 0, &nValue);
						BCArea.top = nValue;
						pIni->GetInteger(szSection, "AreaRight", 0, &nValue);
						BCArea.right = nValue;
						pIni->GetInteger(szSection, "AreaBottom", 0, &nValue);
						BCArea.bottom = nValue;
						for (j = 0; j < MAX_CLOUD_IMAGE; j++)
						{
							m_pBCImg[m_nBCNum].nType = ISI_T_SPR;
							m_pBCImg[m_nBCNum].Color.Color_b.a = 255;
							m_pBCImg[m_nBCNum].bRenderStyle = IMAGE_RENDER_STYLE_ALPHA;
							m_pBCImg[m_nBCNum].uImage = 0;
							m_pBCImg[m_nBCNum].nISPosition = IMAGE_IS_POSITION_INIT;
							m_pBCImg[m_nBCNum].bRenderFlag = RUIMAGE_RENDER_FLAG_REF_SPOT;
							t_sprintf(szKeyName, "Image%d", m_nBCNum);
							pIni->GetString(szSection, szKeyName, "", m_pBCImg[m_nBCNum].szImage, sizeof(m_pBCImg[m_nBCNum].szImage));
							m_pBCImg[m_nBCNum].oPosition.nX = ::GetRandomNumber(0, visibleSize.width);
							m_pBCImg[m_nBCNum].oPosition.nY = ::GetRandomNumber(0, visibleSize.height);
							m_pBCImg[m_nBCNum].oPosition.nZ = 0;
							m_pBCImg[m_nBCNum].nFrame = 0;
							m_nBCNum++;
						}
					}
						
					break;
					}
				}
			}
			m_bBGImg = m_nBGNum > 0;
			m_bOCImg = m_nOCNum > 0;
			m_bBCImg = m_nBCNum > 0;					
		}
	}
}


BOOL KScenePlaceC::PaintBackGround()//kiem tra toa do de ve background map
{
	BOOL bRet = TRUE;
	if (m_bBGImg)
	{
        CCLOG("m_nBGNum: %d-m_FocusRegion.x: %d- m_FocusRegion.y: %d", m_nBGNum, m_FocusRegion.x, m_FocusRegion.y);
		for (int i = 0; i < m_nBGNum; i++)
		{
            CCLOG("BGArea[i].left: %d-BGArea[i].right: %d", BGArea[i].left, BGArea[i].right);
            CCLOG("BGArea[i].bottom: %d-BGArea[i].top: %d", BGArea[i].bottom, BGArea[i].top);
			if ((m_FocusRegion.x > BGArea[i].left || BGArea[i].left == 0) &&
				(m_FocusRegion.y < BGArea[i].bottom || BGArea[i].bottom == 0) && 
				(m_FocusRegion.x < BGArea[i].right || BGArea[i].right == 0) &&
				(m_FocusRegion.y > BGArea[i].top || BGArea[i].top == 0))
			{
				if (g_GameWorld)
					g_GameWorld->getIniDataForGame(1, &m_pBGImg[i], RU_T_IMAGE, true,0,0, TYPE_CONVER_ALL);
				bRet = FALSE;
                
			}
		}
	}
	//else
	//{
	//	
	//	if (g_pRepresent->GetRepMoDel()==3)
	//		return bRet;

	//	KUiImageRef nImgBg;	
	//	nImgBg.nType = ISI_T_BITMAP16;
	//	nImgBg.bRenderStyle = IMAGE_RENDER_STYLE_OPACITY;
	//	nImgBg.uImage = 0;
	//	nImgBg.nISPosition = IMAGE_IS_POSITION_INIT;
	//	nImgBg.bRenderFlag = 0;
	//	t_sprintf(nImgBg.szImage,"\\��Ϸ��Դ\\background\\����ͼ_��.jpg");
	//	KImageParam	Param;
	//	if (g_pRepresent)
	//	{
	//	  if (g_pRepresent->GetImageParam(nImgBg.szImage, &Param, ISI_T_BITMAP16))
	//	  {
	//		nImgBg.nNumFrames = Param.nNumFrames;
	//		nImgBg.nInterval  = Param.nInterval;		//֡���
	//		nImgBg.nDirs      = Param.nNumFramesGroup; //�ܷ�����
	//	  }
	//	}
	//	nImgBg.oPosition.nX=m_FocusRegion.x-Param.nWidth/2+150;
	//	nImgBg.oPosition.nY=m_FocusRegion.y-Param.nHeight/2;
	//	nImgBg.oPosition.nZ = 0;
	//	nImgBg.nFrame = -1;
	//	nImgBg.nNumFrames = 0;
	//	g_pRepresent->DrawPrimitives(1, &nImgBg, RU_T_IMAGE, true);
	//	bRet = FALSE;
	//}
	return bRet;
}

void KScenePlaceC::PaintOverCloud()
{
	if (m_bOCImg && 
		(m_FocusRegion.x > OCArea.left || OCArea.left == 0) && 
		(m_FocusRegion.y < OCArea.bottom || OCArea.bottom == 0) && 
		(m_FocusRegion.x < OCArea.right || OCArea.right == 0) && 
		(m_FocusRegion.y > OCArea.top || OCArea.top == 0))
	{
		for (int i = 0; i < m_nOCNum; i++)
		{
			KImageParam Param;
			if (m_ImageStore.GetImageParam(m_pOCImg[i].szImage,ISI_T_SPR,&Param, TYPE_CONVER_ALL) == true)
			{
				m_pOCImg[i].oPosition.nX--;		
				if (m_pOCImg[i].oPosition.nX < -Param.nWidth)
					m_pOCImg[i].oPosition.nX = visibleSize.width;
				if (m_pOCImg[i].oPosition.nX > visibleSize.width)
					m_pOCImg[i].oPosition.nX = -Param.nWidth;
			}

			if (g_GameWorld)
			   g_GameWorld->getIniDataForGame(1,&m_pOCImg[i],RU_T_IMAGE,true,0,0, TYPE_CONVER_ALL);
		}
	}
}

void KScenePlaceC::PaintBackGroundCloud()
{
	if (m_bBCImg && 
		(m_FocusRegion.x > BCArea.left || BCArea.left == 0) && 
		(m_FocusRegion.y < BCArea.bottom || BCArea.bottom == 0) && 
		(m_FocusRegion.x < BCArea.right || BCArea.right == 0) && 
		(m_FocusRegion.y > BCArea.top || BCArea.top == 0))
	{
		for (int i = 0; i < m_nBCNum; i++)
		{
			KImageParam Param;
			if (m_ImageStore.GetImageParam(m_pBCImg[i].szImage,ISI_T_SPR, &Param, TYPE_CONVER_ALL) == true)
			{
				m_pBCImg[i].oPosition.nX--;
				if (m_pBCImg[i].oPosition.nX < -Param.nWidth)
					m_pBCImg[i].oPosition.nX = visibleSize.width;
				if (m_pBCImg[i].oPosition.nX > visibleSize.width)
					m_pBCImg[i].oPosition.nX = -Param.nWidth;
			}
			if (g_GameWorld)
				g_GameWorld->getIniDataForGame(1, &m_pBCImg[i], RU_T_IMAGE, true,0,0, TYPE_CONVER_ALL);
		}
	}
}


void KScenePlaceC::EnableWeather(int nbEnable)
{
	if (!m_bEnableWeather != !nbEnable)
	{
		if (nbEnable == false)
			ChangeWeather(WEATHERID_NOTHING);
		m_bEnableWeather = (nbEnable != 0);
	}
}

void KScenePlaceC::SetLoadingStatus(bool bLoading)
{
	if ((!m_bLoading) != (!bLoading))
	{
		m_bLoading = bLoading;
		//CoreDataChanged(GDCNI_SWITCHING_SCENEPLACE, 0, m_bLoading);
#ifdef WIN32
		if (m_bLoading == false)
			SetEvent(m_hSwitchLoadFinishedEvent);
#else
		if (m_bLoading == false)
			SetEvent(m_hSwitchLoadFinishedEvent);
#endif
	}
}

void KScenePlaceC::PaintMap(int nX, int nY)
{
	m_Map.PaintMap(nX, nY);
	//�滭�ϰ�С��ͼ
	//m_LittleMap.Draw(nX,nY);			// ����

}

void KScenePlaceC::SetMapParam(unsigned int uShowElems, int nSize)
{
	m_Map.SetShowElemsFlag(uShowElems);
	if (uShowElems)
		m_Map.SetSize((nSize & 0xffff), (nSize >> 16));
}

//���ó����ĵ�ͼ�Ľ���(��λ:��������)
void KScenePlaceC::SetMapFocusPositionOffset(int nOffsetX, int nOffsetY)
{
	if (m_bFollowWithMap == false)
	{
		m_MapFocusOffset.x = nOffsetX;
		m_MapFocusOffset.y = nOffsetY;
		m_Map.SetFocusPosition(m_FocusPosition.x + m_MapFocusOffset.x,
			m_FocusPosition.y + m_MapFocusOffset.y, true);
	}
	else
	{
		m_bFollowWithMap = false;
		SetFocusPosition(m_OrigFocusPosition.x + nOffsetX, m_OrigFocusPosition.y + nOffsetY , 0);
		m_bFollowWithMap = true;
	}
}

//��ȡ������С��ͼ��Ϣ
int KScenePlaceC::GetMapInfo(KSceneMapInfo* pInfo)
{
	RECT	MapRc;
	int nRet = m_Map.GetMapRect(&MapRc);
	if (pInfo)
	{
		int nHalfShowWidth  = m_RepresentExactHalfSize.cx * 2; //- SPWP_REPRESENT_RECT_WINDAGE_X
		int nHalfShowHeight = m_RepresentExactHalfSize.cy * 2; //- SPWP_REPRESENT_RECT_WINDAGE_T
		pInfo->nFocusMinH = MapRc.left + nHalfShowWidth;
		pInfo->nFocusMinV = MapRc.top  + nHalfShowHeight;
		pInfo->nFocusMaxH = MapRc.right  - nHalfShowWidth;
		pInfo->nFocusMaxV = MapRc.bottom - nHalfShowHeight;
		if (pInfo->nFocusMaxH < pInfo->nFocusMinH)
			pInfo->nFocusMaxH = pInfo->nFocusMinH;
		if (pInfo->nFocusMaxV < pInfo->nFocusMinV)
			pInfo->nFocusMaxV = pInfo->nFocusMinV;

		if (m_bFollowWithMap == false)
		{
			pInfo->nOrigFocusH = m_FocusPosition.x;
			pInfo->nOrigFocusV = m_FocusPosition.y;
			pInfo->nFocusOffsetH = m_MapFocusOffset.x;
			pInfo->nFocusOffsetV = m_MapFocusOffset.y;
		}
		else
		{
			pInfo->nOrigFocusH = m_OrigFocusPosition.x;
			pInfo->nOrigFocusV = m_OrigFocusPosition.y;
			pInfo->nFocusOffsetH = m_FocusPosition.x - m_OrigFocusPosition.x;
			pInfo->nFocusOffsetV = m_FocusPosition.y - m_OrigFocusPosition.y;
		}
		pInfo->nScallH = KScenePlaceMapC::MAP_SCALE_H;
		pInfo->nScallV = KScenePlaceMapC::MAP_SCALE_V;
	}
	return nRet;
}

//�����Ƿ�����ͼ���ƶ����ƶ�
void  KScenePlaceC::FollowMapMove(int nbEnable)
{
	if ((!m_bFollowWithMap) != (!nbEnable))
	{
		if (m_bFollowWithMap = (nbEnable != 0))
		{
			m_OrigFocusPosition.x = m_FocusPosition.x;
			m_OrigFocusPosition.y = m_FocusPosition.y;
			int	x = m_MapFocusOffset.x;
			int y = m_MapFocusOffset.y;
			m_MapFocusOffset.x = 0;
			m_MapFocusOffset.y = 0;
			SetMapFocusPositionOffset(x, y);
		}
		else
		{
			m_MapFocusOffset.x = m_FocusPosition.x - m_OrigFocusPosition.x;
			m_MapFocusOffset.y = m_FocusPosition.y - m_OrigFocusPosition.y;
			SetFocusPosition(m_OrigFocusPosition.x, m_OrigFocusPosition.y, 0);
		}
	}
}
void KScenePlaceC::DrawGreenLine(int nX, int nY, BOOL bSearch) // ������
{ 
	m_Map.SetGreenLine(nX, nY, bSearch);
}

void KScenePlaceC::FindPos(int nX, int nY, BOOL bSearch)
{ 
	m_Map.SetGreenLine(nX, nY, bSearch);
}

//ɾ��������
void KScenePlaceC::DelGreenLine()
{ 
	m_Map.DelGreenLine();
}

void KScenePlaceC::GetMapSizePosInfo(int uParam)
{
    m_Map.GetMapSizePos((KSceneMapSizePos*)uParam);
}
