#include "KScenePlaceCVN.h"
#include <gamecore/CoreShell.h>
#include <gamecore/ImgRef.h>



#include "../gamecore/KCoreVN.h"
#include "../gameui/UiglobaldataVN.h"
#include "gamecore/KPlayer.h"
#include "gameui/KuiAutoPlay.h"


#include <gamecore/KNpcFindPath.h>


//##ModelId=3DD17A770383
extern int m_nPreNode, m_nCurNode, m_nCurNodeStep, m_nMapPoints;
extern int m_nLastdZ, m_nLagCount, m_nTotalLagCount;

extern int m_nOrgX, m_nOrgY;
extern iCoreShell* g_pCoreShell;

KScenePlaceCVN g_ScenePlaceVN;

void ResetAuto();
int GetXYZ(char** str, long* x, long* y)
{
	char* pstr = strchr(*str, '\n');
	if (pstr != NULL)
	{
		*pstr = '\0';

		char* qstr = strchr(*str, ',');

		if (qstr != NULL)
		{
			*qstr = '\0';
			*x = atol(*str);
			*y = atol(qstr + 1);
		}
		else
		{

		}
		*str = pstr + 1;

		if (qstr == NULL)
			return 1;
		else
			return 2;
	}
	return 0;
}

KScenePlaceCVN::KScenePlaceCVN()
{
	memset(&NpcPoints, 0, sizeof(NpcPoints));
	memset(&m_Nodes, 0, sizeof(m_Nodes));
	memset(&MapPoints, 0, sizeof(MapPoints));
	memset(&MapSides, 0, sizeof(MapSides));
	memset(&TraceRoute, 0, sizeof(TraceRoute));
	memset(&m_nMoveMps, 0, sizeof(m_nMoveMps));
	m_nCurPoint = -1;
	m_nMapPoints = -1;
	m_nMaxSide = -1;
	m_nDriverIndex = -1;
}

KScenePlaceCVN::~KScenePlaceCVN()
{
	m_nCurPoint = -1;
	m_nMapPoints = -1;
	m_nMaxSide = -1;
	m_nDriverIndex = -1;
}

bool KScenePlaceCVN::LoadDataMap(int mapid)
{
	ResetAuto();
	m_nMapPoints = m_nMaxSide = 0;
	m_nSceneId = mapid;

	char FullPaths[MAX_PATH], szMapFile[MAX_PATH];
	std::string strPath;
	cocos2d::CCString* ccStr;
	unsigned char* pFile;
	ssize_t len;
	if (!m_FileDesc.IsSectionExist("Map_File"))
	{
		m_FileDesc.Load("maps/MapMenu.ini");
	}

	sprintf(szMapFile, "%d", m_nSceneId);
	m_FileDesc.GetString("Map_File", szMapFile, "", FullPaths, MAX_PATH);

	if (FullPaths[0] == 0) goto next;
	sprintf(szMapFile, "maps/%s", FullPaths);
again:
	strPath = CCFileUtils::sharedFileUtils()->fullPathForFilename(szMapFile);
	len = 0;
    if(strPath[0])//tuanln fix ios
    {
        pFile = CCFileUtils::sharedFileUtils()->getFileData(strPath.c_str(), "r", &len);
    }
	//	ccStr = cocos2d::CCString::createWithData( pFile, len );
	//	CCLOG("str: %s; size: %i", ccStr->getCString(), len);
	if (pFile == NULL)
	{
		if (strstr(szMapFile, "/CityMaps/")) return 0;
	next:
		sprintf(szMapFile, "maps/CityMaps/City%d.map", m_nSceneId);
        CCLOG("KScenePlaceCVN::LoadNode szMapFile 106: %s", szMapFile);
		goto again;
	}
	int nRet;
	char* data = (char*)pFile;
	//Read NPC Points
	int i = 0;
	if (strstr(szMapFile, "/CityMaps/"))
	{
		while (TRUE)
		{
			nRet = GetXYZ(&data, &NpcPoints[i].x, &NpcPoints[i].y);
			if (nRet < 2) break;
			i++;
		}
	}
	//Read Points
	i = 0;
	while (TRUE)
	{
		nRet = GetXYZ(&data, &MapPoints[i].x, &MapPoints[i].y);
		if (nRet < 2) break;
		i++;
	}
	m_nMapPoints = i;
	for (int i = 0; i < m_nMapPoints; i++)
		for (int j = 0; j < m_nMapPoints; j++)
			if (i == j)
				MapSides[i][j] = 0;
			else
				MapSides[i][j] = MAX_INTNUM;
	//Read Sides
	while (TRUE)
	{
		long si, sj;
		nRet = GetXYZ(&data, &si, &sj);
		if (nRet < 2) break;
		MapSides[si][sj] = MapSides[sj][si] = __distance(MapPoints[si], MapPoints[sj]);
		if (MapSides[si][sj] > m_nMaxSide) m_nMaxSide = MapSides[si][sj];
	}
	delete[]pFile;
	return TRUE;
}

int KScenePlaceCVN::__distance(int X1, int Y1, int X2, int Y2)
{
	double dX = (double)(X2 - X1);
	double dY = (double)(Y2 - Y1);
	return (int)sqrt(dX * dX + dY * dY);
}
int KScenePlaceCVN::__distance(POINT p1, POINT p2)
{
	return __distance(p1.x, p1.y, p2.x, p2.y);
}

void KScenePlaceCVN::MoveTo(int x, int y)
{
	CCLOG("KScenePlaceCVN::MoveTo %d, %d", x, y);
	Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_run, x, y);
	SendClientCmdRun(x, y);
}

void KScenePlaceCVN::LoadNode(char* nodeData)
{
	if (!nodeData)
		return;
	memset(m_Nodes, 0, sizeof(m_Nodes));
	vector<string> item = split_str(nodeData, " ");
	vector<string>::iterator iter_name = item.begin();

	CCLOG("KScenePlaceCVN::LoadNode %s", iter_name);

	int i = 0;
	for (iter_name = item.begin(); iter_name != item.end(); iter_name++)
	{
        CCLOG("KScenePlaceCVN::LoadNode 180 %s", iter_name);
		char temp[64];
		t_sprintf(temp, iter_name->c_str());

		if (strcmp(temp, "") == 0)//iter_name->c_str() == "" -
			return;

		vector<string> item2 = split_str(temp, ",");

		m_Nodes[i].x = atoi(item2[0].c_str());
		m_Nodes[i].y = atoi(item2[1].c_str());

		i++;
	}
}
void KScenePlaceCVN::PharseNode(int x, int y)
{
	CCLOG("KScenePlaceCVN::PharseNode: x: %d y: %d",x,y);
	if (x && y)
	{
		int i = 0;
		while (m_Nodes[i].x && m_Nodes[i].y)
			++i;

		m_Nodes[i].x = x;
		m_Nodes[i].y = y;
	}
	else
	{
		memset(m_Nodes, 0, sizeof(m_Nodes));
	}
}

void KScenePlaceCVN::PharseNodeAI(int x, int y)
{
	CCLOG("KScenePlaceCVN::PharseNode: x: %d y: %d",x,y);
    if (x && y)
    {
        // Tim vi tri dau tien co gia tri x va y = 0 trong m_Nodes
        int i = 0;
        while (m_nMoveMps[i].x && m_nMoveMps[i].y)
            ++i;

        // luu gia tri vao m_Nodes
        m_nMoveMps[i].x = x;
        m_nMoveMps[i].y = y;
    }
    else
    {
        // Neu x hoac y = 0 thi reset m_Nodes
        memset(m_nMoveMps, 0, sizeof(m_nMoveMps));
    }
}

bool KScenePlaceCVN::IsCity()
{
	switch (m_nSceneId)
	{
	case 1://Phuong Tuong
	case 11://Thanh Do
	case 37://Bien Kinh
	case 78://Tuong Duong
	case 80://Duong Chau
	case 162://Dai Ly
	case 180://Lam An
		return true;
	}
	return false;
}
void KScenePlaceCVN::GetCurNode(bool ispoints)
{
	m_nCurNode = m_nCurNodeStep = -1;

	int nPlayerX, nPlayerY, nPlayerZ;
	
	g_ScenePlace.GetFocusPosition(nPlayerX, nPlayerY, nPlayerZ);

	int dZ, dMin = MAX_INTNUM;

	if (ispoints)
	{
		for (int i = 0; i < m_nMapPoints; i++)
		{
			dZ = __distance(nPlayerX, nPlayerY, MapPoints[i].x, MapPoints[i].y);
			if (dZ < dMin)
			{
				dMin = dZ;
				m_nCurNode = i;
			}
		}
	}
	else
	{
		for (int i = 0; m_Nodes[i].x && m_Nodes[i].y; i++)
		{
			dZ = __distance(nPlayerX, nPlayerY, m_Nodes[i].x, m_Nodes[i].y);
			if (dZ < dMin)
			{
				dMin = dZ;
				m_nCurNode = i;
			}
		}
	}
}
void KScenePlaceCVN::GetNextNode(bool ispoints)
{
	m_nCurNodeStep = -1;

	if (ispoints)
	{
		int nNextNode[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
		int nCount = 0;
		for (int i = 0; i < m_nMapPoints; i++)
		{
			if (i == m_nCurNode) continue;
			if (MapSides[i][m_nCurNode] == MAX_INTNUM) continue;
			if (i == m_nPreNode) continue;
			nNextNode[nCount++] = i;
		}
		if (nCount == 0 && m_nPreNode >= 0)
		{
			nNextNode[0] = m_nPreNode;
			m_nPreNode = m_nCurNode;
			m_nCurNode = nNextNode[0];
		}
		else
		{
			int i = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_SyncSignal % nCount; //random
			m_nPreNode = m_nCurNode;
			m_nCurNode = nNextNode[i];
		}
		return;
	}
	m_nPreNode = m_nCurNode;
	if (m_nCurNode < MAX_NODES - 1)
	{
		if (m_Nodes[m_nCurNode + 1].x && m_Nodes[m_nCurNode + 1].y)
			m_nCurNode = m_nCurNode + 1;
		else if (m_Nodes[0].x && m_Nodes[0].y)
			m_nCurNode = 0;
	}
	else if (m_Nodes[0].x && m_Nodes[0].y)
		m_nCurNode = 0;
}

int KScenePlaceCVN::__getheight(POINT p1, POINT p2, POINT p3)
{
	double dZ = (double)(p1.x - p2.x) * (p1.x - p2.x) + (double)(p1.y - p2.y) * (p1.y - p2.y);
	if (dZ == 0) return 0;
	double dX = (double)(p1.x - p2.x) * (p1.y - p2.y) / dZ * (p3.y - p2.y) + (double)(p1.y - p2.y) * (p1.y - p2.y) / dZ * (p2.x - p3.x);
	double dY = (double)(p1.x - p2.x) * (p1.y - p2.y) / dZ * (p3.x - p2.x) + (double)(p1.x - p2.x) * (p1.x - p2.x) / dZ * (p2.y - p3.y);
	return (int)sqrt(dX * dX + dY * dY);
}

bool KScenePlaceCVN::IsLagMoving(int nPlayerX, int nPlayerY, int dZ)
{
	if (dZ > m_nLastdZ - 32)
		m_nLagCount++;

	m_nLastdZ = dZ;
	if (m_nLagCount > 3)
	{
		unsigned int number = rand();
		int nDestX = nPlayerX + (int)(((double)number / (double)UINT_MAX * 512) - 256);
		number = rand();
		int nDestY = nPlayerY + (int)(((double)number / (double)UINT_MAX * 1024) - 512);
		m_nLagCount = 0; m_nCurNode = m_nCurNodeStep = m_nCurPoint = -1;
		
		
		if (GetSceneID() != city_visondao)
		{
			m_nTotalLagCount++;
			if (m_nTotalLagCount > 5)
			{
				m_nTotalLagCount = 0;
				//theMap.m_bNoDriverRecent = TRUE;
				//theRecover.OnUseAM();
				return TRUE;
			}
		}
		MoveTo(nDestX, nDestY);
		return TRUE;
	}
	return FALSE;
}


void KScenePlaceCVN::NearestDriver()
{
	int dMin = MAX_INTNUM;

	int nPlayerX, nPlayerY, nPlayerZ;

	g_ScenePlace.GetFocusPosition(nPlayerX, nPlayerY, nPlayerZ);

	for (int i = npc_Driver1; i <= npc_Driver4; i++)
		if (NpcPoints[i].x && NpcPoints[i].y)
		{
			int dZ = __distance(nPlayerX, nPlayerY, NpcPoints[i].x, NpcPoints[i].y);
			if (dZ < dMin)
			{
				dMin = dZ;
				m_nDriverIndex = i;
			}
		}
}

bool KScenePlaceCVN::Dijkstra(int nStart, int nEnd)
{
	int Dist[MAX_POINTS];
	BOOL Free[MAX_POINTS];
	BOOL bStop = 0;
	int i, u, v, min;
	if (nEnd < 0 || nStart < 0) return 0;
	for (i = 0; i < m_nMapPoints; i++)
	{
		Dist[i] = MapSides[nStart][i];
		TraceRoute[i] = nStart;
	}
	memset(Free, TRUE, sizeof(Free));
	do {
		u = -1; min = MAX_INTNUM;
		for (i = 0; i < m_nMapPoints; i++)
			if (Free[i] && Dist[i] < min)
			{
				min = Dist[i];
				u = i;
			}
		if (u == -1 || u == nEnd) bStop = TRUE;
		if (!bStop)
		{
			Free[u] = FALSE;
			for (v = 0; v < m_nMapPoints; v++)
				if (Free[v] && Dist[v] > (Dist[u] + MapSides[u][v]))
				{
					Dist[v] = Dist[u] + MapSides[u][v];
					TraceRoute[v] = u;
				}
		}

	} while (!bStop);

	return (Dist[nEnd] < MAX_INTNUM);
}

/*
bool KScenePlaceCVN::RunningToPos(int idx)
{
	if (m_nMapPoints <= 0)
		return 0;

	POINT ptDest = NpcPoints[idx];

	int dZ, dMin;
	static int nStart = -1;
	static int nEnd = -1;

	int nPlayerX, nPlayerY, nPlayerZ;

	g_ScenePlace.GetFocusPosition(nPlayerX, nPlayerY, nPlayerZ);

	POINT ptPlayer = { nPlayerX, nPlayerY};

	if (m_nCurPoint < 0)
	{
		//Finding Start Point (near Destination)
		dMin = MAX_INTNUM;
		for (int i = 0; i < m_nMapPoints; i++)
		{
			dZ = __distance(MapPoints[i], ptDest);
			if (dZ < dMin)
			{
				dMin = dZ;
				nStart = i;
			}
		}
		//Finding End Point (near Player)
		dMin = MAX_INTNUM;
		for (int j = 0; j < m_nMapPoints; j++)
		{
			dZ = __distance(MapPoints[j], ptPlayer);
			if (dZ < dMin)
			{
				dMin = dZ;
				nEnd = j;
			}
		}
		if (!Dijkstra(nStart, nEnd))
			return FALSE;

		m_nCurPoint = nEnd;
	}

	//Tracing the Path
	if (m_nCurPoint >= 0)
	{
		dZ = __distance(MapPoints[m_nCurPoint], ptPlayer);
		if (dZ <= 100)
		{
			if (m_nCurPoint != nStart)
			{
				m_nCurPoint = TraceRoute[m_nCurPoint];
				if (!Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_bRideHorse && Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_HorseType)
				{
					if (g_pCoreShell)
						g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, PA_RIDE, 0);
				}
			}
			else
			{
				m_nCurPoint = -1;
				return FALSE;
			}
		}
		if (IsLagMoving(ptPlayer.x, ptPlayer.y, dZ))
			return TRUE;


		MoveTo(MapPoints[m_nCurPoint].x, MapPoints[m_nCurPoint].y);
		return TRUE;
	}

	// CACH CHE' DUNG GETFACEBOOK CUA TIM DUONG DI
	/*if (g_fp.getFaceBookState() && g_fp.getFaceModel() == P_MODEL_NONE)
		return true;

	POINT rolePosIndex = { 0,0 };
	POINT destPosIndex = { -1,-1 };

	rolePosIndex = g_ScenePlace.checkPos(ptPlayer.x, ptPlayer.y);
	destPosIndex = g_ScenePlace.checkPos(ptDest.x, ptDest.y);
	
	if (destPosIndex.x == -1 && destPosIndex.y == -1)
		return TRUE;

	g_fp.reSet();

	vector<pair<int, int>> path;

	path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));

	if (path.size() > 5)
	{
		g_fp.setFaceBookState(true, true);
		g_fp.setFaceBookStep(0);
		g_fp.setFaceBooktime(0);
		return TRUE;
	}	
	else if (path.size() > 2)
	{
		MoveTo(ptDest.x, ptDest.y);
	}*/
/*	return FALSE;
}
*/

bool KScenePlaceCVN::RunningToPos(int idx)
{
    if (m_nMapPoints <= 0)
        return false;

    POINT ptDest = NpcPoints[idx];

    int nPlayerX, nPlayerY, nPlayerZ;
    g_ScenePlace.GetFocusPosition(nPlayerX, nPlayerY, nPlayerZ);

    POINT ptPlayer = { nPlayerX, nPlayerY };

    // ---- Thay thế cơ chế Dijkstra bằng FaceBook ----
    if (g_fp.getFaceBookState() && g_fp.getFaceModel() == P_MODEL_NONE)
        return true;

    POINT rolePosIndex = g_ScenePlace.checkPos(ptPlayer.x, ptPlayer.y);
    POINT destPosIndex = g_ScenePlace.checkPos(ptDest.x, ptDest.y);

    if (destPosIndex.x == -1 && destPosIndex.y == -1)
        return true;

    g_fp.reSet();

    vector<pair<int,int>> path = g_fp.getFaceBook(make_pair(rolePosIndex.x, rolePosIndex.y), make_pair(destPosIndex.x, destPosIndex.y));

    if (path.size() > 5)
    {
        g_fp.setFaceBookState(true, true);
        g_fp.setFaceBookStep(0);
        g_fp.setFaceBooktime(0);
        return true;
    }
    else if (path.size() > 2)
    {
        MoveTo(ptDest.x, ptDest.y);
        return true;
    }

    return false;
}

/*
bool KScenePlaceCVN::RunningToPos(int idx)
{
    // Lấy tọa độ player hiện tại
    if (m_nMapPoints <= 0)
        return false;

    POINT ptDest = NpcPoints[idx];

    int nPlayerX, nPlayerY, nPlayerZ;
    g_ScenePlace.GetFocusPosition(nPlayerX, nPlayerY, nPlayerZ);

    POINT ptPlayer = { nPlayerX, nPlayerY };

	if (UseTHP(true))
	{
		// Kiểm tra bảng dialog của NPC đã mở chưa
		if (((KgameWorldVN*)g_GameWorld)->CheckOpenUI(OBJ_NODE_NPCDIALOG))
		{
			((KgameWorldVN*)g_GameWorld)->CloseOpenUI(OBJ_NODE_NPCDIALOG);

			switch(idx)
			{
				case npc_Pharmacy:    // Hieu Thuoc
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 3);
					break;
				case npc_Repository://ruong chua do
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 2);
					break;
				case npc_Groceries:   // Tap Hoa
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 4);
					break;
				case npc_Driver1:     // Xa Phu
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 5);//quay lai noi cu			
				case npc_Driver2:
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 0);				
				case npc_Driver3:
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 0);				
				case npc_Driver4:
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 0);
					break;
				default:
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, 2);//ruong chua do
					break;
			}

			return true;
		}
		else
		{
			// Chưa mở dialog → click đến NPC gần nhất
			ClickToNpc(idx);
			return true;
		}
	}
}
*/
bool KScenePlaceCVN::UseTHP(bool enable)
{
	
	if (!enable)
	{
		Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
		return false;
	}

	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_FightMode == 1)
		return false;

	ItemPos    Pos;
	PlayerItem* pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetFirstItem();

	while (pItem)
	{
		if (pItem && (pItem->nPlace == pos_equiproom || pItem->nPlace == pos_immediacy) && (Item[pItem->nIdx].GetGenre() == item_mine && Item[pItem->nIdx].GetParticular() == 165))
		{
			Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = enable;
			Pos.nPlace = pItem->nPlace;
			Pos.nX = pItem->nX;
			Pos.nY = pItem->nY;
			Player[CLIENT_PLAYER_INDEX].ApplyUseItem(pItem->nIdx, Pos);
			//m_PortalTime = MAX_WAIT_COUNT;
			return true;
		}
		pItem = Player[CLIENT_PLAYER_INDEX].m_ItemList.GetNextItem();

	}
	Player[CLIENT_PLAYER_INDEX].m_Autoplay.nIsReTurn = FALSE;
	return false;
}


int m_nTimeWait = 0;
void KScenePlaceCVN::ClickToNpc(int idx)
{
	if (m_nTimeWait)
	{
		if (m_nTimeWait == 5)
		{
			// msg
		}
		--m_nTimeWait;
		return;
	}

	int nPlayerX, nPlayerY, nPlayerZ;

	g_ScenePlace.GetFocusPosition(nPlayerX, nPlayerY, nPlayerZ);

	int no = 0, nNpcIdx = 0;
	while (nNpcIdx = NpcSet.GetNextIdx(nNpcIdx))
	{
		if (Npc[nNpcIdx].m_RegionIndex == -1)
			continue;

		if (nNpcIdx == Player[CLIENT_PLAYER_INDEX].m_nIndex)
			continue;

		if (Npc[nNpcIdx].m_bClientOnly)
			continue;

		if (!(NpcSet.GetRelation(Player[CLIENT_PLAYER_INDEX].m_nIndex, nNpcIdx) & relation_dialog))
			continue;

		int x, y;
		SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex, Npc[nNpcIdx].m_MapX, Npc[nNpcIdx].m_MapY,
			Npc[nNpcIdx].m_OffX, Npc[nNpcIdx].m_OffY, &x, &y);

		int dZ = __distance(NpcPoints[idx].x, NpcPoints[idx].y, x, y);
		if (dZ > 64) continue;
		//Npc[nNpcIdx].SetSelected();
		dZ = __distance(nPlayerX, nPlayerY, x, y);
		if (dZ > 32)
		{
			Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].SendSerCommand(do_run, x, y);
			SendClientCmdRun(x, y);
			return;
		}

		no = nNpcIdx;
		break;
	}

	if (no)
	{
		Player[CLIENT_PLAYER_INDEX].SetTargetNpc(no);
		Player[CLIENT_PLAYER_INDEX].m_nImageNpcID = no;

		g_pCoreShell->LockSomeoneAction(no);
		m_nTimeWait = 5;
	}
}

int	KScenePlaceCVN::CheckBarrier(int nChangeX, int nChangeY)
{
	int m_NpcIdx = Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_Index;
	if (Npc[m_NpcIdx].m_RegionIndex >= 0)
  //return SubWorld[0].m_Region[Npc[m_NpcIdx].m_RegionIndex].GetBarrierMin(nChangeX, nChangeY, Npc[m_NpcIdx].m_OffX, Npc[m_NpcIdx].m_OffY, TRUE);  //有障碍时
	    return SubWorld[0].TestBarrierMin(Npc[m_NpcIdx].m_RegionIndex, Npc[m_NpcIdx].m_MapX, Npc[m_NpcIdx].m_MapY, Npc[m_NpcIdx].m_OffX, Npc[m_NpcIdx].m_OffY, nChangeX, nChangeY);
	else
		return 0xff;
}