#include "KCore.h"
#include "KNpc.h"
#include "KNpcSet.h"
#include "KMissleSet.h"
#include "KObjSet.h"
#include "KPlayerSet.h"
#include "KPlayer.h"
#include "KMissle.h"
//#include "KObj.h"
//#include "KWorldMsg.h"
#include "KSubWorld.h"
#include "KItem.h"   //--后来添加的
#include "../gamescene/ObstacleDef.h"
#include "../engine/KTabFileCtrl.h"
//原来有的
#include "../gamescene/SceneDataDef.h"
#include "KRegion.h"
//#include "MyAssert.H"
//#pragma pack(1);

KRegion::KRegion()
{
	m_nIndex		= -1;
	m_RegionID		= -1;
	m_nActive		= 0;
	m_nNpcSyncCounter = 0;
	m_nObjSyncCounter = 0;
	//m_nLoopCounter    = 0;
	m_nWidth		= 0;
	m_nHeight		= 0;
	ZeroMemory(m_nConnectRegion, 8 * sizeof(int));
	memset(m_pConRegion, 0, sizeof(m_pConRegion));
	
	//m_cNpcRef.Clear();
	//m_cObjRef.Clear();

	m_pNpcRef = NULL;
	m_pObjRef = NULL;
	//m_pMslRef = NULL;

}

KRegion::~KRegion()
{

	m_cNpcRef.Clear();
	m_cObjRef.Clear();

	//if (m_pMslRef)
	//{
	//	delete[] m_pMslRef;
	//	m_pMslRef = NULL;
	//}

	if (m_pNpcRef)
	{
		delete[] m_pNpcRef;
		m_pNpcRef = NULL;
	}
	if (m_pObjRef)
	{
		delete[] m_pObjRef;
		m_pObjRef = NULL;
	}
 
}

BOOL KRegion::Init(int nWidth, int nHeight)
{
	m_nWidth	= nWidth;	//16
	m_nHeight	= nHeight;//32

	m_cNpcRef.Clear();
	m_cObjRef.Clear();

	if (!m_pNpcRef)
		m_pNpcRef = new int[nWidth * nHeight];
	if (!m_pNpcRef)
		return FALSE;
	ZeroMemory(m_pNpcRef, nWidth * nHeight);

	if (!m_pObjRef)
		m_pObjRef = new int[nWidth * nHeight];
	if (!m_pObjRef)
		return FALSE;
	ZeroMemory(m_pObjRef, nWidth * nHeight);

	/*if (!m_pMslRef)
		m_pMslRef = new int[nWidth * nHeight];
	if (!m_pMslRef)
		return FALSE;
	ZeroMemory(m_pMslRef, nWidth * nHeight);*/
	
	return TRUE;
}

BOOL KRegion::Load(int nX, int nY)
{

	Close();
	m_RegionID = MAKELONG(nX, nY);

	m_nRegionX = nX * 512;
	m_nRegionY = nY * 1024;

	// 下方
	m_nConRegionID[0] = MAKELONG(nX, nY + 1);
	// 左下方
	m_nConRegionID[1] = MAKELONG(nX - 1, nY + 1);
	// 左方
	m_nConRegionID[2] = MAKELONG(nX - 1, nY);
	// 左上方
	m_nConRegionID[3] = MAKELONG(nX - 1, nY - 1);
	// 上方
	m_nConRegionID[4] = MAKELONG(nX, nY - 1);
	// 右上方
	m_nConRegionID[5] = MAKELONG(nX + 1, nY - 1);
	// 右方
	m_nConRegionID[6] = MAKELONG(nX + 1, nY);
	// 右下方
	m_nConRegionID[7] = MAKELONG(nX + 1, nY + 1);

	return TRUE;
}
//----------------------------------------------------------------------
//	功能：载入客户端地图上本region 的 object数据（包括npc、box等）
//	如果 bLoadNpcFlag == TRUE 需要载入 clientonly npc else 不载入
//----------------------------------------------------------------------
BOOL KRegion::LoadObjectC(int nSubWorld, int nX, int nY, char *lpszPath)
{
	char szPath[FILE_NAME_LENGTH], szFile[FILE_NAME_LENGTH];

	if (!lpszPath || !lpszPath[0] || strlen(lpszPath) >= FILE_NAME_LENGTH)
		return FALSE;

	t_sprintf(szPath,"\\%s\\v_%03d", lpszPath, nY);
//	g_SetFilePath(szPath);
	// 载入npc数组中位于本地的 client npc
	NpcSet.InsertNpcToRegion(this->m_nIndex);

	KPakFile	cData;
	t_sprintf(szFile,"%s\\%03d_%s", szPath, nX, REGION_COMBIN_FILE_NAME_CLIENT);
	if (cData.Open(szFile, TYPE_CONVER_ALL))
	{//查找包中的 地图文件
        unsigned int	dwHeadSize;
        unsigned int	dwMaxElemFile = 0;
		KCombinFileSection	sElemFile[REGION_ELEM_FILE_COUNT];

		if (cData.Size() < sizeof(unsigned int) + sizeof(KCombinFileSection) * REGION_ELEM_FILE_COUNT)
			goto gotoCLOSE;
		cData.Read(&dwMaxElemFile, sizeof(unsigned int));
		if (dwMaxElemFile > REGION_ELEM_FILE_COUNT)
		{
			cData.Read(sElemFile, sizeof(sElemFile));
			cData.Seek(sizeof(KCombinFileSection) * (dwMaxElemFile - REGION_ELEM_FILE_COUNT), FILE_CURRENT);
		}
		else
		{
			cData.Read(sElemFile, sizeof(sElemFile));
		}
		dwHeadSize = sizeof(unsigned int) + sizeof(KCombinFileSection) * dwMaxElemFile;

		// 载入npc数据
		 cData.Seek(dwHeadSize + sElemFile[REGION_NPC_FILE_INDEX].uOffset, FILE_BEGIN);
		LoadClientNpc(&cData, sElemFile[REGION_NPC_FILE_INDEX].uLength);

		// 载入obj数据
		cData.Seek(dwHeadSize + sElemFile[REGION_OBJ_FILE_INDEX].uOffset, FILE_BEGIN);
		LoadClientObj(&cData, sElemFile[REGION_OBJ_FILE_INDEX].uLength);
		

gotoCLOSE:
		cData.Close();
	}
	else
	{
		// 载入 Client npc 数据
		/*KPakFile		cNpcData;
		KNpcFileHead	sNpcFileHead;
		KSPNpc			sNpcCell;
		DWORD			i;
		KClientNpcID	sTempID;
		int				nNpcNo;

		// 载入地图文件里的 client npc
//		g_SetFilePath(szPath);
		t_sprintf(szFile, "%s\\%03d_%s", szPath, nX, REGION_NPC_FILE_CLIENT);
		if (!cNpcData.Open(szFile))
			return false;//goto NPC_CLOSE;
		if (cNpcData.Size() < sizeof(KNpcFileHead))
			goto NPC_CLOSE;
		cNpcData.Read(&sNpcFileHead, sizeof(KNpcFileHead));
		for (i = 0; i < sNpcFileHead.uNumNpc; ++i)
		{
			cNpcData.Read(&sNpcCell, sizeof(KSPNpc) - sizeof(sNpcCell.szScript)-sizeof(sNpcCell.nNDropFile)-sizeof(sNpcCell.nGDropFile));
			//CCAssert(sNpcCell.nScriptNameLen < sizeof(sNpcCell.szScript),"");
			//if (sNpcCell.nScriptNameLen>=sizeof(sNpcCell.szScript))

			if (sNpcCell.nScriptNameLen > 0 && sNpcCell.nScriptNameLen < sizeof(sNpcCell.szScript))
			{
				cNpcData.Read(sNpcCell.szScript, sNpcCell.nScriptNameLen);
				sNpcCell.szScript[sNpcCell.nScriptNameLen] = 0;
			}
			else
			{
				sNpcCell.szScript[0] = 0;
			}
			sTempID.m_dwRegionID = MAKELONG(nX, nY);
			sTempID.m_nNo = i;
			nNpcNo = NpcSet.SearchClientID(sTempID);
			if (nNpcNo == 0)
			{
				int nIdx = NpcSet.AddClientNpc(sNpcCell.nTemplateID, nX, nY, sNpcCell.nPositionX, sNpcCell.nPositionY, i);
				if (nIdx > 0)
				{
					if (sNpcCell.shKind<0)
						sNpcCell.shKind = 3;

					Npc[nIdx].m_Kind = sNpcCell.shKind;
					Npc[nIdx].SendSerCommand(do_stand);
					Npc[nIdx].m_Dir = Npc[nIdx].GetNormalNpcStandDir(sNpcCell.nCurFrame);
				}
			} 
		}

NPC_CLOSE:
		cNpcData.Close(); 
		*/
		// 载入ClientObject数据
	    //ObjSet.ClientLoadRegionObj(szPath, nX, nY, nSubWorld, this->m_nIndex);
	}

	return TRUE;
}

//----------------------------------------------------------------------
//	功能：载入客户端地图上本 region 的 clientonlynpc 数据
//----------------------------------------------------------------------
BOOL	KRegion::LoadClientNpc(KPakFile *pFile, DWORD dwDataSize)
{
	return FALSE;

	if (!pFile || dwDataSize < sizeof(KNpcFileHead))
		return FALSE;

	KNpcFileHead	sNpcFileHead;
	KSPNpc			sNpcCell;
	DWORD			i;
	KClientNpcID	sTempID;
	int				nNpcNo;

	pFile->Read(&sNpcFileHead, sizeof(KNpcFileHead));

	for (i = 0; i < sNpcFileHead.uNumNpc; ++i)
	{
		pFile->Read(&sNpcCell, sizeof(KSPNpc) - sizeof(sNpcCell.szScript)-sizeof(sNpcCell.nNDropFile)-sizeof(sNpcCell.nGDropFile));
		if (sNpcCell.nScriptNameLen < sizeof(sNpcCell.szScript))
		{
			pFile->Read(sNpcCell.szScript, sNpcCell.nScriptNameLen);
			sNpcCell.szScript[sNpcCell.nScriptNameLen] = 0;
		}
		else
		{
			sNpcCell.szScript[0] = 0;
			pFile->Seek(sNpcCell.nScriptNameLen, FILE_CURRENT);
		}
		sTempID.m_dwRegionID = m_RegionID;
		sTempID.m_nNo = i;
		nNpcNo = NpcSet.SearchClientID(sTempID);
		if (nNpcNo == 0)
		{
			int nIdx = NpcSet.AddClientNpc(sNpcCell.nTemplateID, LOWORD(m_RegionID), HIWORD(m_RegionID), sNpcCell.nPositionX, sNpcCell.nPositionY, i);
			if (nIdx > 0)
			{
				if (sNpcCell.shKind<0)
					sNpcCell.shKind = 3;

				Npc[nIdx].m_Kind = sNpcCell.shKind;
				Npc[nIdx].SendSerCommand(do_stand);
				Npc[nIdx].m_Dir = Npc[nIdx].GetNormalNpcStandDir(sNpcCell.nCurFrame);
			}
		}
	}

	return TRUE;
}

//----------------------------------------------------------------------
//	功能：载入客户端地图上本 region 的 clientonlyobj 数据
//----------------------------------------------------------------------
BOOL	KRegion::LoadClientObj(KPakFile *pFile, DWORD dwDataSize)
{
	return ObjSet.ClientAddRegionObj(pFile, dwDataSize);
}


//----------------------------------------------------------------------
//	功能：载入障碍数据给小地图	(获取这个小区域的障碍物信息)
//----------------------------------------------------------------------
void	KRegion::LoadLittleMapData(int nX, int nY, char *lpszPath, int *lpbtObstacle)
{
	//g_LogFile.gTraceLogFile(SubWorld[0].m_szMapPath, strlen(SubWorld[0].m_szMapPath), "LoadLittleMapData:11111111111111");
	if (!lpbtObstacle)
		return;

	char  szPath[FILE_NAME_LENGTH], szFile[FILE_NAME_LENGTH];
	int	  i, j;

	if (!lpszPath || !lpszPath[0] || strlen(lpszPath) >= FILE_NAME_LENGTH)
		return ;
	t_sprintf(szPath, "%s\\v_%03d", lpszPath, nY);

	KPakFile	cData;
	int		    nTempTable[REGION_GRID_WIDTH][REGION_GRID_HEIGHT];	// 地图障碍信息表
	ZeroStruct(nTempTable);
    //g_SetFilePath(szPath);
	t_sprintf(szFile, "%s\\%03d_%s", szPath, nX, REGION_COMBIN_FILE_NAME_CLIENT);
	//g_LogFile.gTraceLogFile(szFile, strlen(szFile), "LoadLittleMapData:okok");
	if (cData.Open(szFile))
	{
		//g_LogFile.gTraceLogFile(szFile, strlen(szFile), "LoadLittleMapData:Open");
        unsigned int	dwHeadSize;
        unsigned int	dwMaxElemFile = 0;
		KCombinFileSection	sElemFile[REGION_ELEM_FILE_COUNT];

		if (cData.Size() < sizeof(unsigned int) + sizeof(KCombinFileSection) * REGION_ELEM_FILE_COUNT)
		{
			ZeroMemory(nTempTable, sizeof(nTempTable));
		}
		else
		{
			cData.Read(&dwMaxElemFile, sizeof(unsigned int));
			if (dwMaxElemFile > REGION_ELEM_FILE_COUNT)
			{
				cData.Read(sElemFile, sizeof(sElemFile));
				cData.Seek(sizeof(KCombinFileSection) * (dwMaxElemFile - REGION_ELEM_FILE_COUNT), FILE_CURRENT);
			}
			else
			{
				cData.Read(sElemFile, sizeof(sElemFile));
			}

			dwHeadSize = sizeof(unsigned int) + sizeof(KCombinFileSection) * dwMaxElemFile;

			if (sElemFile[REGION_OBSTACLE_FILE_INDEX].uLength >= sizeof(nTempTable))
			{//有完全障碍 或 部分障碍
				cData.Seek(dwHeadSize + sElemFile[REGION_OBSTACLE_FILE_INDEX].uOffset, FILE_BEGIN);
				cData.Read((LPVOID)nTempTable, sizeof(nTempTable));
					for (i = 0; i < REGION_GRID_HEIGHT; ++i)
					{    
		              for (j = 0; j < REGION_GRID_WIDTH; ++j)
					  {    
						  if (/*(BYTE)*/nTempTable[j][i])
						  {
							  lpbtObstacle[i * REGION_GRID_WIDTH + j] = nTempTable[j][i];
							  /*if (i==0 && j==0)
								g_LogFile.gTraceLogFile(szFile, strlen(szFile), "获取障碍成功");*/
						 }  
		                 else
			               lpbtObstacle[i * REGION_GRID_WIDTH + j] = 0;
					  }   
					}    
			}
			else
			{//为 整个区域都为 无障碍  -2；
				//ZeroMemory(nTempTable, sizeof(nTempTable));
				for (i = 0; i < REGION_GRID_HEIGHT; ++i)
				{   
		            for (j = 0; j < REGION_GRID_WIDTH; ++j)
			            lpbtObstacle[i * REGION_GRID_WIDTH + j] = 0; 
				}  
			}
		}
		cData.Close();
	}
	else
	{//地图边缘 没有区域的为 -1；
	  for (i = 0; i < REGION_GRID_HEIGHT; ++i)
	  {  
		for (j = 0; j < REGION_GRID_WIDTH; ++j)
			  lpbtObstacle[i * REGION_GRID_WIDTH + j] =1;
	  }  
	}	
}

void KRegion::NewRegActivate()
{
	KIndexNode* pNode	 = NULL;
	KIndexNode* pTmpNode = NULL;
	unsigned int nCounter = 0;

	if (IsActiveAll())	// 只有在附近有玩家时，Npc才处于活动状态。
	{
		pNode = (KIndexNode*)m_NpcList.GetHead();
		while (pNode)
		{
			pTmpNode = (KIndexNode*)pNode->GetNext();
			int nNpcIdx = pNode->m_nIndex;
			if (nNpcIdx>0 || nNpcIdx<MAX_NPC)
			   Npc[nNpcIdx].Activate();

			pNode = pTmpNode;
		}

		/*m_nNpcSyncCounter++;
		if (m_nNpcSyncCounter > (m_NpcList.GetNodeCount() << 1))
			m_nNpcSyncCounter = 0;*/
	}
	/*nCounter = 0;
	INT nObjIdx = 0;
	// 由于计时删除的要求，obj必须Active，不能因为别的原因中断
	VEC_LIST::const_iterator it = m_ObjList.begin();
	for(; it != m_ObjList.end(); ++it)
	{
		nObjIdx = *it;
		Object[nObjIdx].Activate();

#ifdef _SERVER
		if ((nCounter >> 1) == m_nObjSyncCounter)
			Object[nObjIdx].SyncState();
		nCounter ++;
#endif // #ifdef _SERVER
	}

	m_nObjSyncCounter++;
	if (m_nObjSyncCounter > (INT)m_ObjList.size() <<1)
		m_nObjSyncCounter = 0;*/
	nCounter = 0;
	KIndexNode *pObjNode = NULL;
	KIndexNode *pObjTmpNode = NULL;
	pObjNode = (KIndexNode *)m_ObjList.GetHead();

	while(pObjNode)
	{
		pObjTmpNode = (KIndexNode *)pObjNode->GetNext();
		if (pObjNode->m_nIndex>0)
		{
			try
			{
				Object_[pObjNode->m_nIndex].Activate();  //物品处理的循环，如 地上等
			}
			catch (...)
			{
				//printf("--物品数据有误删除:索引:%u --\n",pObjNode->m_nIndex);
				if (Object_[pObjNode->m_nIndex].m_nSubWorldID>=0 && Object_[pObjNode->m_nIndex].m_nRegionIdx >= 0)
					SubWorld[Object_[pObjNode->m_nIndex].m_nSubWorldID].m_Region[Object_[pObjNode->m_nIndex].m_nRegionIdx].RemoveObj(pObjNode->m_nIndex);

				ObjSet.Remove(pObjNode->m_nIndex);
			}

		}
		pObjNode = pObjTmpNode;
	}

	/*++m_nObjSyncCounter;

	if (m_nObjSyncCounter > (m_ObjList.GetNodeCount()<<1))
		m_nObjSyncCounter = 0;*/

	//子弹的循环
	pNode = (KIndexNode *)m_MissleList.GetHead();
	while(pNode)
	{
		pTmpNode = (KIndexNode *)pNode->GetNext();
		Missle[pNode->m_nIndex].Activate();
		Missle[pNode->m_nIndex].drawSpecial();
		pNode = pTmpNode;
	}
	
	if (Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_RegionIndex == m_nIndex)	// 是Player所在的Region
		Player[CLIENT_PLAYER_INDEX].Active();
}


//地图区域增加NPC节点
void KRegion::AddNpc(int nIdx)
{
	if (nIdx > 0 && nIdx < MAX_NPC)
	{
		//CCAssert(Npc[nIdx].m_Node.m_Ref == 0,"");
		if (Npc[nIdx].m_Node.m_Ref <= 0)
		{
			//Npc[nIdx].m_Node.m_Ref = 0;
			m_NpcList.AddTail(&Npc[nIdx].m_Node);
			Npc[nIdx].m_Node.AddRef();
		}
	}
}

void KRegion::RemoveNpc(int nIdx)
{
	if (nIdx <= 0 || nIdx >= MAX_NPC)
		return;

	//CCAssert(Npc[nIdx].m_Node.m_Ref > 0,"");

	if (Npc[nIdx].m_Node.m_Ref > 0)
	{
		Npc[nIdx].m_Node.Remove();
		Npc[nIdx].m_Node.Release();
		//Npc[nIdx].m_Node.m_Ref = 0;
	}
	//删除外观
	Npc[nIdx].RemoveRes();
}

/*void KRegion::RemoveNpcwor(int nIdx)
{
	if (nIdx <= 0 || nIdx >= MAX_NPC)
		return;
	
	//_ASSERT(Npc[nIdx].m_Node.m_Ref > 0);
	
	if (Npc[nIdx].m_Node.m_Ref > 0)
	{
		Npc[nIdx].m_Node.Remove();
		Npc[nIdx].m_Node.Release();
	}
    else
      return;
}*/

void KRegion::AddMissle(int nId)
{
	if (nId > 0 && nId < MAX_MISSLE)  //子弹限制
	{
		//CCAssert(Missle[nId].m_Node.m_Ref == 0,"");

		if (Missle[nId].m_Node.m_Ref <= 0)
		{
			//Missle[nId].m_Node.m_Ref = 0;
			m_MissleList.AddTail(&Missle[nId].m_Node);
			Missle[nId].m_Node.AddRef();
		}
	}
}

void KRegion::RemoveMissle(int nId)
{
	if (nId > 0 && nId < MAX_MISSLE)
	{
//		_ASSERT(Missle[nId].m_Node.m_Ref > 0);
		if (Missle[nId].m_Node.m_Ref > 0)
		{
			Missle[nId].m_Node.Remove();
			Missle[nId].m_Node.Release();
			//Missle[nId].m_Node.m_Ref =0;
		}
	}
}

void KRegion::AddObj(int nIdx)
{

	if (nIdx <= 0 || nIdx >= MAX_OBJECT)
		return;

	KIndexNode *pNode = NULL;
	
	pNode = new KIndexNode;
	pNode->m_nIndex = nIdx;

	m_ObjList.AddTail(pNode);
	//m_ObjList.push_back(nIdx);	
	if (Object_[nIdx].m_nMapX >= 0 && Object_[nIdx].m_nMapY >= 0)
		AddRef(Object_[nIdx].m_nMapX, Object_[nIdx].m_nMapY, obj_object);
	/*if (nIdx > 0 && nIdx < MAX_OBJECT)
	{
		if (Object[nIdx].m_Node.m_Ref <= 0)
		{
			m_ObjList.AddTail(&Object[nIdx].m_Node);
			Object[nIdx].m_Node.m_Ref =0;
			Object[nIdx].m_Node.AddRef();
		}

		if (Object[nIdx].m_nMapX >= 0 && Object[nIdx].m_nMapY >= 0)
		{
			AddObjRef(Object[nIdx].m_nMapX,Object[nIdx].m_nMapY);
		} 
	}*/
}

void KRegion::RemoveObj(int nIdx)
{

	if (nIdx <= 0 || nIdx >= MAX_OBJECT)
		return;

	KIndexNode *pNode = NULL;
	
	pNode = (KIndexNode *)m_ObjList.GetHead();
	
	while(pNode)
	{
		if (pNode->m_nIndex == nIdx)
		{
			pNode->Remove();
			delete pNode;
			pNode=NULL;
			break;
		}
		pNode = (KIndexNode *)pNode->GetNext();
	}

	if (Object_[nIdx].m_nMapX > 0 && Object_[nIdx].m_nMapY > 0)
		DecRef(Object_[nIdx].m_nMapX, Object_[nIdx].m_nMapY,obj_object);
	    //DecObjRef(Object_[nIdx].m_nMapX, Object_[nIdx].m_nMapY);

	/*if (nIdx > 0 && nIdx < MAX_OBJECT)
	{
		if (Object[nIdx].m_Node.m_Ref > 0)
		{
			Object[nIdx].m_Node.Remove();
			Object[nIdx].m_Node.m_Ref =0;
			Object[nIdx].m_Node.Release();
		}

		if (Object[nIdx].m_nMapX > 0 && Object[nIdx].m_nMapY > 0)
		{
			DecObjRef(Object[nIdx].m_nMapX, Object[nIdx].m_nMapY);
		}
	}*/
}


BOOL KRegion::SetTrap(int nMapX, int nMapY,int nCellNum,DWORD uTrapScriptId)
{
	    return FALSE;
}

DWORD KRegion::GetTrap(int nMapX, int nMapY)
{
	return 0;
}
//获取障碍的类型(格子坐标)
BYTE KRegion::GetBarrier(int nMapX, int nMapY, int nDx, int nDy)
{
	if (nMapX < 0  || nMapX >= REGION_GRID_WIDTH || nMapY< 0 ||  nMapY >= REGION_GRID_HEIGHT)
		return	Obstacle_NULL;

	/*if (m_pNpcRef)
	{
		if (m_pNpcRef[nMapY * m_nWidth + nMapX] > 0)
			return Obstacle_JumpFly;
	}*/
	return Obstacle_NULL;
}



//获取障碍的类型(格子坐标)
BYTE KRegion::GetNewBarrier(int nMapX, int nMapY, int nDx, int nDy,BOOL nIsCheckNpc)
{
    if ( nMapX<0 || nMapX >=REGION_GRID_WIDTH ||  nMapY<0 || nMapY >=REGION_GRID_HEIGHT)
	{
	   return Obstacle_NULL;
	}

	if (nIsCheckNpc)
	{
		/*if (_mapRefModel == GAME_MAP_REF_NOR && m_pNpcRef[nMapY * m_nWidth + nMapX] > 0)
			return Obstacle_JumpFly;
		else if (GetNpcRef(nMapX,nMapY))
			return Obstacle_JumpFly;*/

		if (GetRef(nMapX, nMapX, obj_npc))
			return Obstacle_JumpFly;
	}
	return Obstacle_NULL;
}



//----------------------------------------------------------------------------
//	功能：按 像素点坐标 * 1024 的精度判断某个位置是否障碍
//	参数：nGridX nGirdY ：本region格子坐标
//	参数：nOffX nOffY ：格子内的偏移量(像素点 * 1024 精度)
//	参数：bCheckNpc ：是否判断npc形成的障碍
//	返回值：障碍类型(if 类型 == Obstacle_NULL 无障碍)
//----------------------------------------------------------------------------
BYTE	KRegion::GetBarrierNewMin(int nGridX, int nGridY, int nOffX, int nOffY, BOOL bCheckNpc)
{
	//_ASSERT(0 <= nGridX && nGridX < REGION_GRID_WIDTH && 0 <= nGridY && nGridY < REGION_GRID_HEIGHT);
	if ( nGridX<0 || nGridX >=REGION_GRID_WIDTH ||  nGridY<0 || nGridY >=REGION_GRID_HEIGHT)
	   return Obstacle_NULL;

	if (bCheckNpc)
	{
	/*	if (_mapRefModel == GAME_MAP_REF_NOR && m_pNpcRef[nGridY * m_nWidth + nGridX] > 0)
			return Obstacle_JumpFly;
		else if (GetNpcRef(nGridX, nGridY))
			return Obstacle_JumpFly;*/

		if (GetRef(nGridX, nGridY, obj_npc))
			return Obstacle_JumpFly;
	}
	return Obstacle_NULL;
}






//----------------------------------------------------------------------------
//	功能：按 像素点坐标 * 1024 的精度判断某个位置是否障碍
//	参数：nGridX nGirdY ：本region格子坐标
//	参数：nOffX nOffY ：格子内的偏移量(像素点 * 1024 精度)
//	参数：bCheckNpc ：是否判断npc形成的障碍
//	返回值：障碍类型(if 类型 == Obstacle_NULL 无障碍)
//----------------------------------------------------------------------------
BYTE	KRegion::GetBarrierMin(int nGridX, int nGridY, int nOffX, int nOffY, BOOL bCheckNpc)
{
	//_ASSERT(0 <= nGridX && nGridX < REGION_GRID_WIDTH && 0 <= nGridY && nGridY < REGION_GRID_HEIGHT);
	if ( nGridX<0 || nGridX >=REGION_GRID_WIDTH ||  nGridY<0 || nGridY >=REGION_GRID_HEIGHT)
		return Obstacle_NULL;

	if (bCheckNpc)
	{
		/*	if (_mapRefModel == GAME_MAP_REF_NOR && m_pNpcRef[nGridY * m_nWidth + nGridX] > 0)
				return Obstacle_JumpFly;
			else if (GetNpcRef(nGridX, nGridY))
				return Obstacle_JumpFly;*/

		if (GetRef(nGridX, nGridY, obj_npc))
			return Obstacle_JumpFly;
	}

	return Obstacle_NULL;
}


int KRegion::GetRef(int nMapX, int nMapY, MOVE_OBJ_KIND nType)
{
	int nRet = 0;

	if (_mapRefModel == GAME_MAP_REF_CLASS)
	{
		switch (nType)
		{
		case obj_npc:
			nRet =GetNpcRef(nMapX, nMapY);
			break;
		case obj_object:
			nRet = GetObjRef(nMapX, nMapY);
			break;
		default:
			break;
		}
		return nRet;
	}

	if (nMapX >= m_nWidth || nMapY >= m_nHeight)
		return 0;

	switch(nType)
	{
	case obj_npc:	 //NPC
		nRet = m_pNpcRef[nMapY * m_nWidth + nMapX];
		break;
	case obj_object: //物品
		nRet = m_pObjRef[nMapY * m_nWidth + nMapX];
		break;
	//case obj_missle: //子弹
	//	nRet = m_pMslRef[nMapY * m_nWidth + nMapX];
	//	break;
	default:
		break;
	} 
	return nRet;
}

BOOL KRegion::AddRef(int nMapX, int nMapY, MOVE_OBJ_KIND nType)
{

	if (_mapRefModel == GAME_MAP_REF_CLASS)
	{
		switch (nType)
		{
		case obj_npc:
			AddNpcRef(nMapX, nMapY);
			break;
		case obj_object:
			AddObjRef(nMapX, nMapY);
			break;
		default:
			break;
		}
		return TRUE;
	}

	if (nMapX >= m_nWidth || nMapY >= m_nHeight)
		return FALSE;

	int* pBuffer = NULL;
	int nRef = 0;

	switch(nType)
	{
	case obj_npc:
		pBuffer = m_pNpcRef;
		break;
	case obj_object:
		pBuffer = m_pObjRef;
		break;
	/*case obj_missle:
		pBuffer = m_pMslRef;
		break;*/
	default:
		break;
	}

	if (pBuffer)
	{
		nRef = pBuffer[nMapY * m_nWidth + nMapX];
		if (nRef < 0)
			pBuffer[nMapY * m_nWidth + nMapX] = 0;

		pBuffer[nMapY * m_nWidth + nMapX]++;  //下一个物品
		return TRUE;
	}
	else
		return FALSE;
}

BOOL KRegion::DecRef(int nMapX, int nMapY, MOVE_OBJ_KIND nType)
{

	if (_mapRefModel == GAME_MAP_REF_CLASS)
	{
		switch (nType)
		{
		case obj_npc:
			DecNpcRef(nMapX, nMapY);
			break;
		case obj_object:
			DecObjRef(nMapX, nMapY);
			break;
		default:
			break;
		}
		return TRUE;
	}

	if (nMapX >= m_nWidth || nMapY >= m_nHeight)
		return FALSE;

	int* pBuffer = NULL;
	int nRef = 0;

	switch(nType)
	{
	case obj_npc:
		pBuffer = m_pNpcRef;
		break;
	case obj_object:
		pBuffer = m_pObjRef;
		break;
	/*case obj_missle:
		pBuffer = m_pMslRef;
		break;*/
	default:
		break;
	}

	if (pBuffer)
	{
		nRef = pBuffer[nMapY * m_nWidth + nMapX];
		if (nRef <= 0)
		{
			pBuffer[nMapY * m_nWidth + nMapX] = 0;
			return FALSE;
		}
		else
		{
			pBuffer[nMapY * m_nWidth + nMapX]--; //减少一个东西数据
			return TRUE;
		}
	}
	else
		return FALSE;

}

BOOL KRegion::AddPlayer(int nIdx)
{
	if (nIdx > 0 && nIdx < MAX_PLAYER)
	{
		//_ASSERT(Player[nIdx].m_Node.m_Ref == 0);
		if (Player[nIdx].m_Node.m_Ref <= 0)
		{
			m_PlayerList.AddTail(&Player[nIdx].m_Node);  //玩家列表增加一个玩家节点位置
			Player[nIdx].m_Node.AddRef();                // 增加数量
			
			return TRUE;
		}
	}
	return FALSE;
}

BOOL KRegion::RemovePlayer(int nIdx)
{
	if (nIdx > 0 && nIdx < MAX_PLAYER)
	{
		if (Player[nIdx].m_Node.m_Ref > 0)
		{
			Player[nIdx].m_Node.Remove();
			Player[nIdx].m_Node.Release();


			return TRUE;
		}
	}
	return FALSE;
}

//-------------------------------------------------------------------------
//	功能：寻找本区域内是否有某个指定 id 的 npc
//-------------------------------------------------------------------------
int		KRegion::SearchNpc(DWORD dwNpcID)
{
	KIndexNode *pNode = NULL;

	pNode = (KIndexNode *)m_NpcList.GetHead();
	while(pNode)
	{
		if (Npc[pNode->m_nIndex].m_dwID == dwNpcID)
			return pNode->m_nIndex;
		pNode = (KIndexNode *)pNode->GetNext();
	}	

	return 0;
}

int		KRegion::SearchNpc(char *Name)
{
	KIndexNode *pNode = NULL;
	if (!Name) return 0;

	int nlen2 = strlen(Name);
	pNode = (KIndexNode *)m_NpcList.GetHead();
	while (pNode)
	{
		//if (g_StrCmp(Npc[pNode->m_nIndex].Name,Name))
		int nlen1 = strlen(Npc[pNode->m_nIndex].Name);
		if (nlen1 == nlen2 && strstr(Npc[pNode->m_nIndex].Name, Name))
			return pNode->m_nIndex;

		pNode = (KIndexNode *)pNode->GetNext();
	}

	return 0;
}


int KRegion::FindObject(int nObjID)
{
	KIndexNode *pNode = NULL;
	
	pNode = (KIndexNode *)m_ObjList.GetHead();
	
	while(pNode)
	{
		if (Object_[pNode->m_nIndex].m_nID == nObjID)
		{
			return pNode->m_nIndex;
		}
		pNode = (KIndexNode *)pNode->GetNext();
	}	
	/*VEC_LIST::iterator it = m_ObjList.begin();
	for(; it != m_ObjList.end(); ++it)
	{
		if (Object[*it].m_nID == nObjID)
		{
			return *it;
		}
	}*/
	return 0;
}


/*int KRegion::FindEquip(int nMapX, int nMapY)
{
	KIndexNode *pNode = NULL;
	
	pNode = (KIndexNode *)m_ObjList.GetHead();
	
	while(pNode)
	{
		if (Object[pNode->m_nIndex].m_nMapX == nMapX && Object[pNode->m_nIndex].m_nMapY == nMapY)
		{
			if (Object[pNode->m_nIndex].m_nKind == Obj_Kind_Item)
			{
				return pNode->m_nIndex;
			}
		}
		pNode = (KIndexNode *)pNode->GetNext();
	}	
	return 0;
}*/

//客户端绘制 NPC 子弹 物品
void   KRegion::GetFliePath(char* nName,char * nPath,int nMaxRows)
{
	KFile nFile;
	KTabFileCtrl nScirptFile;
	char nTongApplyPath[125]={0},szCol[128]={0};
	t_sprintf(nTongApplyPath,"%s","\\regjxpath.log");
	if (!g_FileExists(nTongApplyPath))	//是否存在
	{
		nFile.Create(nTongApplyPath);
		//t_sprintf(szCol,"地图\t名称\t源脚本\15\n");
		t_sprintf(szCol,"区域\15\n");
		nFile.Write(szCol, sizeof(szCol));
		//nFile.Save(nTongApplyPath);
		nFile.Close();
	}
	
	if (nScirptFile.Load(nTongApplyPath))
	{
		int nRows=nScirptFile.GetHeight();
		
		if  (nRows<=0)
			nRows=1;
		
		if (nRows>=nMaxRows)
		{
			
			//nScirptFile.Clear();
			//return;
			while(nScirptFile.GetHeight()>0)
			{ 
				nScirptFile.Remove(nScirptFile.GetHeight());
				nScirptFile.Save(nTongApplyPath);
			}
			
			nRows=nScirptFile.GetHeight();
			
			if  (nRows<=0)
				nRows=1;
			
		}
		
		t_sprintf(szCol,"--地图%s:(%s)--",nName,nPath);
		nScirptFile.InsertAfter(nRows);
		nScirptFile.WriteString(nRows,1, szCol);                                    //行号
		//nTong.WriteString(nRows,2,Npc[Player[m_nPlayerIndex].m_nIndex].Name);     //名字
		//nTong.WriteInteger(nRows,3,Npc[Player[m_nPlayerIndex].m_nIndex].m_Level); //等级
		nScirptFile.Save(nTongApplyPath);	
		//nFile.Write(szCol, sizeof(szCol));
	}
	nScirptFile.Clear();
}

void KRegion::Paint()
{
	KIndexNode *pNode = NULL;

	pNode = (KIndexNode *)m_NpcList.GetHead();
	while(pNode)
	{
		Npc[pNode->m_nIndex].Paint();     //绘画NPC 外观
		pNode = (KIndexNode *)pNode->GetNext();
	}
/*
	pNode = (KIndexNode *)m_MissleList.GetHead();
	while(pNode)
	{
		Missle[pNode->m_nIndex].Paint();  //绘画 子弹
		pNode = (KIndexNode *)pNode->GetNext();
	}

	pNode = (KIndexNode *)m_ObjList.GetHead();
	while(pNode)
	{
//		Object[pNode->m_nIndex].Paint();		need add -spe
		pNode = (KIndexNode *)pNode->GetNext();
	}*/
}

//KRegion::VEC_LIST::iterator KRegion::GetObjNode(int nIdx)
void* KRegion::GetObjNode(int nIdx)
{
	KIndexNode *pNode = NULL;

	pNode = (KIndexNode *)m_ObjList.GetHead();

	while(pNode)
	{
		if (pNode->m_nIndex == nIdx)
		{
			break;
		}
		pNode = (KIndexNode *)pNode->GetNext();
	}
	return pNode;

	/*VEC_LIST::iterator it = m_ObjList.begin();
	for(; it != m_ObjList.end(); ++it)
	{
		if (*it == nIdx)
			break;
	}
	return it;*/
}

/*void* KRegion::GetObjNode(int nIdx)
{
	KIndexNode *pNode = NULL;

	pNode = (KIndexNode *)m_ObjList.GetHead();

	while(pNode)
	{
		if (pNode->m_nIndex == nIdx)
		{
			break;
		}
		pNode = (KIndexNode *)pNode->GetNext();
	}
	return pNode;
}*/

void KRegion::Close()		// 清除Region中的几个链表（所指向的内容没有被清除）
{
	KIndexNode* pNode = NULL;
	KIndexNode* pTempNode = NULL;

	if (!m_nWidth || !m_nHeight)
		return;

	m_cNpcRef.Clear();
	m_cObjRef.Clear();

	if (m_pNpcRef)
		ZeroMemory(m_pNpcRef, m_nWidth * m_nHeight);
	if (m_pObjRef)
		ZeroMemory(m_pObjRef, m_nWidth * m_nHeight);
	/*if (m_pMslRef)
		ZeroMemory(m_pMslRef, m_nWidth * m_nHeight);*/

	pNode = (KIndexNode *)m_NpcList.GetHead();

	while(pNode)
	{
		pTempNode = pNode;
		pNode = (KIndexNode *)pNode->GetNext();
	    if  (pTempNode->m_nIndex>0)
		{
			RemoveNpc(pTempNode->m_nIndex);		
			Npc[pTempNode->m_nIndex].m_RegionIndex = -1;
		}
	}

	KIndexNode* pMissNode = NULL;
	KIndexNode* pMissTempNode = NULL;

	pMissNode = (KIndexNode *)m_MissleList.GetHead();
	while(pMissNode)
	{
		pMissTempNode = pMissNode;
		pMissNode = (KIndexNode *)pMissNode->GetNext();
		if (pMissTempNode->m_nIndex>0)
		{
			MissleSet.Remove(pMissTempNode->m_nIndex);
			Missle[pMissTempNode->m_nIndex].m_nRegionId = -1;
		}

		pMissTempNode->Remove();
		pMissTempNode->Release();
	}

	// 同时清除 clientonly 类型的 obj ---- zroc add
	/*VEC_LIST::iterator it = m_ObjList.begin();
	for(; it != m_ObjList.end(); ++it)
	{
#ifndef _SERVER
		//Object[*it].Remove(FALSE);
		Object[*it].Remove(FALSE,TRUE);
#endif
		ObjSet.Remove(*it); 
		//g_cObjMgr.Remove(*it);        // TODO:
		Object[*it].m_nRegionIdx = -1;
	}
	m_ObjList.clear();*/

	KIndexNode* pObjNode = NULL;
	KIndexNode* pObjTempNode = NULL;

	pObjNode = (KIndexNode *)m_ObjList.GetHead();
	while(pObjNode)
	{
		pObjTempNode = pObjNode;
		pObjNode     = (KIndexNode *)pObjNode->GetNext();
		
	  if (pObjTempNode->m_nIndex>0)
	  {
		  //ObjSet.RemoveIfClientOnly(pObjTempNode->m_nIndex);//原来是注销掉的
		  //ObjSet.Remove(pObjTempNode->m_nIndex);            //原来是注销掉的
		  //Object[pObjTempNode->m_nIndex].m_nRegionIdx = -1;
		  pObjTempNode->Remove();
		  pObjTempNode->Release();
		  Object_[pObjTempNode->m_nIndex].Remove(FALSE,false);  //客户端已经删除内存		  
		  //ObjSet.Remove(pObjTempNode->m_nIndex);             // TODO:
	  }
	  else
	  {
		pObjTempNode->Remove();
		pObjTempNode->Release();
		if (pObjTempNode)
		{
		  delete pObjTempNode;
		  pObjTempNode=NULL;
		}
	  }
	}
	
	KIndexNode* ppNode = NULL;
	KIndexNode* ppTempNode = NULL;

	ppNode = (KIndexNode *)m_PlayerList.GetHead();
	while(ppNode)
	{
		ppTempNode = ppNode;
		ppNode = (KIndexNode *)ppNode->GetNext();

		ppTempNode->Remove();
		ppTempNode->Release();
	}

	m_RegionID	= -1;
	m_nIndex	= -1;
	m_nActive	= 0;
	memset(m_nConnectRegion, -1, sizeof(m_nConnectRegion));
	memset(m_nConRegionID, -1, sizeof(m_nConRegionID));

}

