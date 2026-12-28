#pragma once
#include "gamescene/KScenePlaceC.h"


enum NPC_IN_CITY
{
	npc_Repository,		// Ruong do
	npc_Driver1,		// Xa phu 1
	npc_Driver2,		// Xa phu 2
	npc_Driver3,		// Xa phu 3
	npc_Driver4,		// Xa phu 4
	npc_Groceries,		// Tap hoa
	npc_Pharmacy,		// Hieu thuoc
	npc_Reputation,		// Vo lam truyen nhan
	npc_Blackman,		// Tho ren
	npc_Postman,		// Dich quan
	npc_YeSou,			// Da Tau
	npc_Horseman,		// Ban ngua
	npc_Reseved1,
	npc_Reseved2,
	npc_Reseved3,
	npc_Nums,
};

#define MAX_NODES 64
#define MAX_POINTS 128
#define	MAX_AUTO_LIST				15

class KScenePlaceCVN
{
public:
	KScenePlaceCVN();
	~KScenePlaceCVN();
	POINT	NpcPoints[npc_Nums];
	POINT	m_Nodes[MAX_NODES];
	POINT	MapPoints[MAX_POINTS];
	
	struct MoveMp {
		int x;
		int y;
	};
	MoveMp m_nMoveMps[MAX_AUTO_LIST];  // Mang cac doi tuong MoveMp
	
	int		MapSides[MAX_POINTS][MAX_POINTS];
	int		TraceRoute[MAX_POINTS];
	int		m_nCurPoint;
	int		m_nMapPoints, m_nMaxSide;
	int		m_nDriverIndex;
	int __distance(int X1, int Y1, int X2, int Y2);
	int __distance(POINT p1, POINT p2);
	void MoveTo(int x, int y);
	int GetSceneID() { return m_nSceneId; };
	void LoadNode(char* nodeData);
	void PharseNode(int x, int y);
	void PharseNodeAI(int x, int y);
	bool IsCity();

	void GetCurNode(bool ispoints = true);
	void GetNextNode(bool ispoints = true);
	int __getheight(POINT p1, POINT p2, POINT p3);
	bool IsLagMoving(int nPlayerX, int nPlayerY, int dZ);

	bool UseTHP(bool enable);
	bool RunningToPos(int idx);
	bool RunningToDriver() { return RunningToPos(m_nDriverIndex); };
	void ClickToNpc(int idx);
	void ClickToDriver() { ClickToNpc(m_nDriverIndex); };
	void NearestDriver();
	bool LoadDataMap(int mapid);
	int	CheckBarrier(int nChangeX, int nChangeY);
private:
	bool Dijkstra(int nStart, int nEnd);
	KIniFile	m_FileDesc;
	int m_nSceneId;
};

extern KScenePlaceCVN	g_ScenePlaceVN;