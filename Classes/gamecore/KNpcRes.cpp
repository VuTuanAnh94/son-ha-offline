//---------------------------------------------------------------------------
// Sword3 Engine (c) 1999-2000 by Kingsoft
//
// File:	KNpcRes.cpp
// Date:	2002.01.06
// Code:	�߳�����
// Desc:	Obj Class
//---------------------------------------------------------------------------

#include "KCore.h"
//#include "KSprite.h"
#include "KNpc.h"
#include "KPlayer.h"
#include "KMath.h"
#include "KNpcResList.h"
#include "KNpcRes.h"
#include "ImgRef.h"
//#include "../../Represent/iRepresent/iRepresentshell.h"
#include "../gamescene/KScenePlaceC.h"
#include "KSubWorld.h"
#include "../manager/SoundManager.h"


extern KImageStore2 m_ImageStore;

//---------------------------------------------------------------------------
//	���ܣ�	���캯��
//---------------------------------------------------------------------------
KNpcRes::KNpcRes()
{
	m_nAction = 0;
	m_nNpcKind = 1;
	m_nHelmType = 0;
	m_nPifengType=0;
	m_nChiBangType=0;
	m_nArmorType = 0;
	m_nWeaponType = 0;
	m_nHorseType = 0;
	m_bRideHorse = FALSE;
	m_nBlurState = 0;
	memset(m_szSoundName, 0, sizeof(m_szSoundName));
	memset(m_nSortTable, 0, sizeof(m_nSortTable));
	//m_pSoundNode = NULL;
	//m_pWave = NULL;

	m_SceneID_NPCIdx = 0;
	m_SceneID = 0;

	m_nMenuState = 0;
	m_nBackMenuState = 0;
	m_nSleepState = 0;
	//memset(m_szSentence, 0, sizeof(m_szSentence));
	//memset(m_szBackSentence, 0, sizeof(m_szBackSentence));
	ZeroStruct(m_asPartInfo);
}

//---------------------------------------------------------------------------
//	���ܣ�	��ʼ��
//---------------------------------------------------------------------------
BOOL	KNpcRes::Init(char *lpszNpcName, KNpcResList *pNpcResList,unsigned int nNpcDwIdx)
{
	// ��ʼ�� NpcResNode
	//pNpcResList->ClearAllNpcRes();  ClearOneNpcRes(char *lpszNpcName);
	//ZeroMemory(uSprInfo,sizeof(uSprInfo));
	if (!lpszNpcName || !lpszNpcName[0])
		return FALSE;
	m_pcResNode = pNpcResList->AddNpcRes(lpszNpcName);  //������۹���?
	if ( m_pcResNode == NULL )
		return FALSE;

	m_nNpcKind = m_pcResNode->GetNpcKind();
	m_nAction = 0;
	m_nHelmType = 0;
	m_nPifengType=0; // ����
	m_nChiBangType=0; //���?
	m_nArmorType = 0;
	m_nWeaponType = 0;
	m_nHorseType = 0;
	m_bRideHorse = FALSE;
	memset(m_szSoundName, 0, sizeof(m_szSoundName));
	//memset(m_szBskSoundName, 0, sizeof(m_szBskSoundName));
	
	memset(m_nSortTable, 0, sizeof(m_nSortTable));
	//m_pSoundNode = NULL;
	//m_pWave = NULL;
	m_SceneID_NPCIdx = nNpcDwIdx;
	m_SceneID = 0;
	ZeroStruct(m_asPartInfo);
//	m_pSprNode = NULL;

	int		i;
	char	szBuffer[256]={0};
	/*for (i = 0; i < MAX_PART;i++)
	{
		if (m_pcResNode->CheckPartExist(i))
		{
			m_pcResNode->GetFileName(i, m_nAction, 0, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, 0, 16), m_pcResNode->GetTotalDirs(i, m_nAction, 0, 16), m_pcResNode->GetInterval(i, m_nAction, 0, 0));
		}
		// ����˲��������ڣ���Ӧ���ļ��������
		else
		{
			m_cNpcImage[i].Release();
		}
	}*/

	for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
	{
		for (i = 0; i < MAX_PART; i++)
		{
			if (m_pcResNode->CheckPartExist(i))
			{
				m_pcResNode->GetFileName(i, m_nAction, 0, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, 0, 16,nPartLayer), m_pcResNode->GetTotalDirs(i, m_nAction, 0, 16,nPartLayer), m_pcResNode->GetInterval(i, m_nAction, 0, 0,nPartLayer));
			}
			// ����˲��������ڣ���Ӧ���ļ��������
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
	}

	int	nShadowFrame, nShadowDir, nShadowInterval, nShadowCgX, nShadowCgY;
	if ( m_pcResNode->m_cShadowInfo.GetFile(
		m_nAction,
		&nShadowFrame,
		&nShadowDir,
		&nShadowInterval,
		&nShadowCgX,
		&nShadowCgY,
		szBuffer) )
	{
		this->m_cNpcShadow.SetSprFile(szBuffer, nShadowFrame, nShadowDir, nShadowInterval);
		this->m_cNpcShadow.SetCenterPos(nShadowCgX, nShadowCgY);
	}
	else
	{
		this->m_cNpcShadow.Release();
	}
	
	for (i = 0; i <MAX_SKILL_STATE;i++)  //MAX_PART
	{
		m_cStateSpr[i].Release();
		//m_cSprStateSpr[i].Release();
	}

	/*for (i = 0; i <3;++i)  //MAX_PART
	{
		m_cSprStateSpr[i].Release();
	}*/

	m_cSpecialSpr.Release();
	m_cFrameSpr.Release();
	m_cMenuStateSpr.Release();
	m_nMenuState = 0;
	m_nBackMenuState = 0;
	m_nSleepState = 0;
	//memset(m_szSentence, 0, sizeof(m_szSentence));
	//memset(m_szBackSentence, 0, sizeof(m_szBackSentence));

	for (i = 0; i < MAX_NPC_IMAGE_NUM;i++) //36
	{
		m_cDrawFile[i].nType = ISI_T_SPR;
		m_cDrawFile[i].Color.Color_b.a = 255;
		m_cDrawFile[i].Color.Color_dw = 0;
		m_cDrawFile[i].bRenderStyle = IMAGE_RENDER_STYLE_ALPHA;
		m_cDrawFile[i].uImage = 0;
		m_cDrawFile[i].nISPosition = IMAGE_IS_POSITION_INIT;
		m_cDrawFile[i].bRenderFlag = RUIMAGE_RENDER_FLAG_REF_SPOT;	
	}


	for (i=0;i<STATE_MAGIC_TYPE_NUM;++i)
	{
		m_cDrawSprFile[i].nType = ISI_T_SPR;
		m_cDrawSprFile[i].Color.Color_b.a = 255;
		m_cDrawSprFile[i].bRenderStyle = IMAGE_RENDER_STYLE_ALPHA;
		m_cDrawSprFile[i].uImage = 0;
		m_cDrawSprFile[i].nISPosition = IMAGE_IS_POSITION_INIT;
		m_cDrawSprFile[i].bRenderFlag = RUIMAGE_RENDER_FLAG_REF_SPOT;

	}

	return m_cNpcBlur.Init();

	//return true;

}

//---------------------------------------------------------------------------
//	���ܣ�	�趨 npc λ�� �������?
//---------------------------------------------------------------------------
void	KNpcRes::SetPos(int nNpcIdx, int x, int y, int z, BOOL bFocus, BOOL bMenu)
{

	m_nXpos = x;
	m_nYpos = y;
	m_nZpos = z;

	//if (g_GameWorld) //���濪ʼ���ӽڵ�
	//	g_GameWorld->MoveObject(OBJ_NODE_NPC,nNpcIdx,false,x,y,z);

	if (bFocus)
	{
		g_ScenePlace.SetFocusPosition(x, y, z);
		if (g_GameWorld)
			g_GameWorld->setUiplayerPos(nNpcIdx,x, y, z);
	}


	if (!bMenu)
    {
		m_SceneID_NPCIdx = nNpcIdx; 
        g_ScenePlace.MoveObject(CGOG_NPC, nNpcIdx, x, y, z, m_SceneID, IPOT_RL_OBJECT | IPOT_RL_INFRONTOF_ALL | IPOT_RL_LIGHT_PROP);

    }
}

void	KNpcRes::Remove(int nNpcIdx)
{

	if (g_GameWorld)
	   g_GameWorld->ClearOtherNode(2, nNpcIdx);

	if (m_SceneID)
	{
		g_ScenePlace.RemoveObject(CGOG_NPC, nNpcIdx,m_SceneID);
		m_SceneID = 0;
	}
	
	//if (g_GameWorld) //���濪ʼ���ӽڵ�
		//g_GameWorld->RemoveObject(OBJ_NODE_NPC,nNpcIdx);
	//	g_GameWorld->MoveObject(OBJ_NODE_NPC,nNpcIdx,true);

     m_cNpcBlur.Remove();
}
//---------------------------------------------------------------------------
//	���ܣ�	�������?
//---------------------------------------------------------------------------
void	KNpcRes::Draw(int nNpcIdx, int nDir, int nAllFrame, int nCurFrame, BOOL bInMenu)
{

	int		i, nGetFrame = 1, nGetDir = 1, nFirst, nPos;
	int		nCurFrameNo = 0, nCurDirNo = 0;
	int		nScreenX = m_nXpos, nScreenY = m_nYpos, nScreenZ = m_nZpos;

	if (nDir < 0 || nAllFrame < 0 || nCurFrame < 0)
		return;

	if (!m_pcResNode || !g_GameWorld)
		return;

	// �ⲿ���ƻ�֡
	if (nAllFrame > 0)
	{
		// ������Ӱ��ǰ֡
		nGetDir = this->m_cNpcShadow.m_nTotalDir;
		if (nGetDir <= 0)
			nGetDir = 1;
		nCurDirNo = (nDir + (32 / nGetDir)) / (64 / nGetDir);
		if (nCurDirNo >= nGetDir)
			nCurDirNo -= nGetDir;
		nGetFrame = this->m_cNpcShadow.m_nTotalFrame;
		nCurFrameNo = nCurDirNo * (nGetFrame / nGetDir) + (nGetFrame / nGetDir) * nCurFrame / nAllFrame;
		this->m_cNpcShadow.SetCurFrame(nCurFrameNo);
		
		// ��������
		nFirst = 0;
		// �ҵ������ĵ�ǰ��
		// �ҵ������ĵ�ǰ��
		for (INT i = 0; i < MAX_PART; i++)
		{
			for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
			{
				if (!m_cNpcImage[nPartLayer][i].CheckExist())
					continue;

				nGetDir = m_cNpcImage[nPartLayer][i].m_nTotalDir;
				if (nGetDir <= 0)
					nGetDir = 1;
				nCurDirNo = (nDir + (32 / nGetDir)) / (64 / nGetDir);
				if (nCurDirNo >= nGetDir)
					nCurDirNo -= nGetDir;
				nGetFrame = m_cNpcImage[nPartLayer][i].m_nTotalFrame;
				nCurFrameNo = nCurDirNo * (nGetFrame / nGetDir) + (nGetFrame / nGetDir) * nCurFrame / nAllFrame;
				m_cNpcImage[nPartLayer][i].SetCurFrame(nCurFrameNo);
			}
		}

		/*for (INT i = 0; i < MAX_PART; i++)
		{
			for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
			{
				if (m_cNpcImage[nPartLayer][i].CheckExist())
				{
					if (nFirst == 0)   //ÿһ�δ�ѭ��
					{//ĳ������Ŀ�ʼ֡��?				
						nGetDir = m_cNpcImage[nPartLayer][i].m_nTotalDir;	//�ܷ���

						if (nGetDir <= 0)
							nGetDir = 1;

						nCurDirNo = (nDir + (32/nGetDir))/(64/nGetDir);

						if (nCurDirNo >= nGetDir)
							nCurDirNo -= nGetDir;

						nGetFrame = m_cNpcImage[nPartLayer][i].m_nTotalFrame; //��֡��

						nCurFrameNo = nCurDirNo*(nGetFrame/nGetDir)+(nGetFrame/nGetDir)*nCurFrame/nAllFrame;

						m_cNpcImage[nPartLayer][i].SetCurFrame(nCurFrameNo);

						nFirst = 1;
					}
					else
						m_cNpcImage[nPartLayer][i].SetCurFrame(nCurFrameNo);
				}
			}
		}*/

		/*for (i = 0; i < MAX_PART;i++)
		{
			if (m_cNpcImage[i].CheckExist())
			{
				if (nFirst == 0)   //ÿһ�δ�ѭ��
				{//ĳ������Ŀ�ʼ֡��?				
					nGetDir = m_cNpcImage[i].m_nTotalDir;	//�ܷ���

					if (nGetDir <= 0)
						nGetDir = 1;

					nCurDirNo = (nDir + (32/nGetDir))/(64/nGetDir);

					if (nCurDirNo >= nGetDir)
						nCurDirNo -= nGetDir;

					nGetFrame = m_cNpcImage[i].m_nTotalFrame; //��֡��

					nCurFrameNo = nCurDirNo*(nGetFrame/nGetDir)+(nGetFrame/nGetDir)*nCurFrame/nAllFrame;

					m_cNpcImage[i].SetCurFrame(nCurFrameNo);

					nFirst = 1;
				}
				else
					m_cNpcImage[i].SetCurFrame(nCurFrameNo);
			}
		}//end for
		*/
	}
	else
	{
		// ������Ӱ��ǰ֡
		if (m_cNpcShadow.SetCurDir64(nDir))
			m_cNpcShadow.GetNextFrame();
		// ��������
		for (i = 0; i < MAX_PART; i++)
		{//����һ֡��
			for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
			{
				if (!m_cNpcImage[nPartLayer][i].CheckExist())
					continue;

				if (m_cNpcImage[nPartLayer][i].SetCurDir64(nDir))
				{
					//m_cNpcImage[nPartLayer][i].ChangeCurFrame();
					m_cNpcImage[nPartLayer][i].GetNextFrame();
					nCurDirNo = m_cNpcImage[nPartLayer][i].m_nCurDir;
					nCurFrameNo = m_cNpcImage[nPartLayer][i].m_nCurFrame;
				}
				/*if (m_cNpcImage[nPartLayer][i].SetCurDir64(nDir))
				{
					m_cNpcImage[nPartLayer][i].GetNextFrame();
					nCurDirNo   = m_cNpcImage[nPartLayer][i].m_nCurDir;
					nCurFrameNo = m_cNpcImage[nPartLayer][i].m_nCurFrame; 
				}*/	
			}
			/*if (!m_cNpcImage[i].CheckExist())
				continue;
			if (m_cNpcImage[i].SetCurDir64(nDir))
			{
				m_cNpcImage[i].GetNextFrame();
				nCurDirNo   = m_cNpcImage[i].m_nCurDir;
				nCurFrameNo = m_cNpcImage[i].m_nCurFrame; 
			}	*/
		}
	}//end if
	// ״̬��Ч��֡(ͬʱ��ʾ���?
	for (i = 0; i < MAX_SKILL_STATE;i++)  //36
	{
		if (m_cStateSpr[i].m_nID>0)
		    m_cStateSpr[i].m_SprContrul.GetNextFrame();
	}

	for (i = 0; i < STATE_MAGIC_TYPE_NUM;i++)  //36
	{
		if (m_cSprStateSpr[i].m_nID>0)
			m_cSprStateSpr[i].m_SprContrul.GetNextFrame();
	}

	if ( m_cSpecialSpr.GetNextFrame(FALSE) )
	{
		if (m_cSpecialSpr.CheckEnd())
			m_cSpecialSpr.Release();
	}

	if ( m_cFrameSpr.GetNextFrame(FALSE) )
	{
		if (m_cFrameSpr.CheckEnd())
			m_cFrameSpr.Release();
	}

	if (nCurFrame < nAllFrame / 4)
	{
		this->GetSoundName();
		this->PlaySound(this->m_nXpos, this->m_nYpos);
	}

	// �õ���������˳��	��ǰ����  ��ǰ֡������ ��
	if (!m_pcResNode->GetnSort(m_nAction,nCurDirNo,nCurFrameNo,m_nSortTable,MAX_PART))
    	return;

// ---------------------------------- ��������б�?-------------------------------
	/*nPos = 0;
	for (i = 0; i < 12; i++)
	{
		if (m_cStateSpr[i].m_nID>0 && m_cStateSpr[i].m_SprContrul.m_szName[0])
		{
			strcpy(m_cDrawFile[nPos].szImage,m_cStateSpr[i].m_SprContrul.m_szName);
			m_cDrawFile[nPos].uImage       = m_cStateSpr[i].m_SprContrul.m_dwNameID;
			m_cDrawFile[nPos].nFrame       = m_cStateSpr[i].m_SprContrul.m_nCurFrame;
			m_cDrawFile[nPos].oPosition.nX = nScreenX;
			m_cDrawFile[nPos].oPosition.nY = nScreenY;

				int nHeightOff = 70;  //Ĭ��ƫ�����ֵľ���
				if (m_nDoing == cdo_sit)
				{
					if (!Npc[nNpcIdx].m_MaskType)//������߸߶�?
						nHeightOff -= 20;
				}
				if (m_bRideHorse && !Npc[nNpcIdx].m_MaskType)//����û��߸߶�?
					nHeightOff += 28;
				if (Npc[nNpcIdx].TongName[0])
				{
					if  (!Npc[nNpcIdx].m_bIsHideTong)
						nHeightOff += 28;
				}
				if (Npc[nNpcIdx].m_MaskType)                 //������߸߶�?
					nHeightOff += 20;
				m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
			    g_GameWorld->DrawPrimitives_State(nNpcIdx,m_cStateSpr[i].m_nID,nPos,m_cDrawFile,STATE_PART_HEAD,STATE_PART_HEAD,0,bInMenu);
			    nPos++;
		}
	}
	*/
	nPos = 0;	
	//ͷ��״̬��Ч
	//for ( i = 0; i < 12;i++)
	// ͷ����Ч
	for ( i = 0; i < (MAX_SKILL_STATE/3); i++)
	{
		if (m_cStateSpr[i].m_nID)
		{
			strcpy(m_cDrawFile[nPos].szImage, m_cStateSpr[i].m_SprContrul.m_szName);
			m_cDrawFile[nPos].uImage       = m_cStateSpr[i].m_SprContrul.m_dwNameID;
			m_cDrawFile[nPos].nFrame       = m_cStateSpr[i].m_SprContrul.m_nCurFrame;
			m_cDrawFile[nPos].oPosition.nX = nScreenX;
			m_cDrawFile[nPos].oPosition.nY = nScreenY;
			m_cDrawFile[nPos].Color.Color_dw =0;
			int nHeightOff = 70;  //Ĭ��ƫ�����ֵľ���
			if (m_nDoing == cdo_sit)
			{
				if (!Npc[nNpcIdx].m_MaskType)//������߸߶�?
					nHeightOff -= 20;
			}

			if (m_bRideHorse && !Npc[nNpcIdx].m_MaskType)//����û��߸߶�?
				nHeightOff += 28;

			if (Npc[nNpcIdx].TongName[0])
			{
				if  (!Npc[nNpcIdx].m_bIsHideTong)
					nHeightOff += 28;
			}

			if (Npc[nNpcIdx].m_MaskType)
				nHeightOff += 20;
			if (Npc[nNpcIdx].m_isGm)
				nHeightOff += 20;

			m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
			nPos++;
		}
	}
	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);
	nPos = 0;	
	//����״̬��Ч(npc����)
	//for (i = 12; i < 24; i++)
	//����״̬��Ч(npc����)
	for (i = (MAX_SKILL_STATE/3); i < MAX_SKILL_STATE - (MAX_SKILL_STATE/3); i++)
	{
		if (m_cStateSpr[i].m_nID)
		{
			if (m_cStateSpr[i].m_nBackStart <= m_cStateSpr[i].m_SprContrul.m_nCurFrame && 
				m_cStateSpr[i].m_SprContrul.m_nCurFrame < m_cStateSpr[i].m_nBackEnd)
			{
				strcpy(m_cDrawFile[nPos].szImage, m_cStateSpr[i].m_SprContrul.m_szName);
				m_cDrawFile[nPos].uImage = m_cStateSpr[i].m_SprContrul.m_dwNameID;
				m_cDrawFile[nPos].nFrame = m_cStateSpr[i].m_SprContrul.m_nCurFrame;
				m_cDrawFile[nPos].oPosition.nX = nScreenX;
				m_cDrawFile[nPos].oPosition.nY = nScreenY;
				m_cDrawFile[nPos].Color.Color_dw =0;
				int nHeightOff = 0;
				if (m_bRideHorse)
					nHeightOff += 38;
				m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
				nPos++;
			}
		}
	}
	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);
	
	nPos=0;
	for (i = 1; i < 2; i++)
	{
		if  (!nIsShowTitle)
			break;

		if (m_cSprStateSpr[i].m_nID)
		{
			if (m_cSprStateSpr[i].m_nBackStart <= m_cSprStateSpr[i].m_SprContrul.m_nCurFrame && 
				m_cSprStateSpr[i].m_SprContrul.m_nCurFrame < m_cSprStateSpr[i].m_nBackEnd)
			{
				strcpy(m_cDrawSprFile[nPos].szImage, m_cSprStateSpr[i].m_SprContrul.m_szName);
				m_cDrawSprFile[nPos].uImage = m_cSprStateSpr[i].m_SprContrul.m_dwNameID;
				m_cDrawSprFile[nPos].nFrame = m_cSprStateSpr[i].m_SprContrul.m_nCurFrame;
				m_cDrawSprFile[nPos].oPosition.nX = nScreenX;
				m_cDrawSprFile[nPos].oPosition.nY = nScreenY;
				int nHeightOff = 0;
				if (m_bRideHorse)
					nHeightOff += 38;
				m_cDrawSprFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
				nPos++;
			}	
		}
		
	}
	if  (nIsShowTitle)
	    g_GameWorld->getIniDataForGame(nPos,m_cDrawSprFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);
	//�ŵ�״̬��Ч
	//for ( i = 24; i < 36; i++)
	nPos=0;
	for ( i = MAX_SKILL_STATE - (MAX_SKILL_STATE/3); i < MAX_SKILL_STATE; i++)
	{
		if (m_cStateSpr[i].m_nID)
		{
			strcpy(m_cDrawFile[nPos].szImage, m_cStateSpr[i].m_SprContrul.m_szName);
			m_cDrawFile[nPos].uImage = m_cStateSpr[i].m_SprContrul.m_dwNameID;
			m_cDrawFile[nPos].nFrame = m_cStateSpr[i].m_SprContrul.m_nCurFrame;
			m_cDrawFile[nPos].oPosition.nX = nScreenX;
			m_cDrawFile[nPos].oPosition.nY = nScreenY;
			m_cDrawFile[nPos].oPosition.nZ = 0;
			m_cDrawFile[nPos].Color.Color_dw =0;
			nPos++;
		}
	}
	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE,bInMenu,0,0, TYPE_CONVER_ALL);

	nPos = 0;
	for ( i = 2; i < 3; i++)
	{
		if  (!nIsShowTitle)
			break;

		if (m_cSprStateSpr[i].m_nID)
		{
			strcpy(m_cDrawSprFile[nPos].szImage, m_cSprStateSpr[i].m_SprContrul.m_szName);
			m_cDrawSprFile[nPos].uImage = m_cSprStateSpr[i].m_SprContrul.m_dwNameID;
			m_cDrawSprFile[nPos].nFrame = m_cSprStateSpr[i].m_SprContrul.m_nCurFrame;
			m_cDrawSprFile[nPos].oPosition.nX = nScreenX;
			m_cDrawSprFile[nPos].oPosition.nY = nScreenY;
			m_cDrawSprFile[nPos].oPosition.nZ = 0;
			nPos++;
		}
	}
	if  (nIsShowTitle)
	    g_GameWorld->getIniDataForGame(nPos, m_cDrawSprFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);

	/*nPos = 0;
	for (i = 12; i < 24; ++i)
	{
		if (m_cStateSpr[i].m_nID>0 && m_cStateSpr[i].m_SprContrul.m_szName[0])
		{
			strcpy(m_cDrawFile[nPos].szImage,m_cStateSpr[i].m_SprContrul.m_szName);
			m_cDrawFile[nPos].uImage       = m_cStateSpr[i].m_SprContrul.m_dwNameID;
			m_cDrawFile[nPos].nFrame       = m_cStateSpr[i].m_SprContrul.m_nCurFrame;
			m_cDrawFile[nPos].oPosition.nX = nScreenX;
			m_cDrawFile[nPos].oPosition.nY = nScreenY;
			int nHeightOff = 0;
			if (m_bRideHorse)
				nHeightOff += 38;
			m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;

			if (m_cStateSpr[i].m_nBackStart <= m_cStateSpr[i].m_SprContrul.m_nCurFrame && 
				m_cStateSpr[i].m_SprContrul.m_nCurFrame < m_cStateSpr[i].m_nBackEnd)
			{
				g_GameWorld->DrawPrimitives_State(nNpcIdx,m_cStateSpr[i].m_nID,nPos,m_cDrawFile,STATE_PART_BODY_H,STATE_PART_BODY_H,0,bInMenu);
				nPos++;
			}
			else
			//if (m_cStateSpr[i].m_SprContrul.m_nCurFrame < m_cStateSpr[i].m_nBackStart || 
			//	m_cStateSpr[i].m_SprContrul.m_nCurFrame >= m_cStateSpr[i].m_nBackEnd)
			{
				g_GameWorld->DrawPrimitives_State(nNpcIdx,m_cStateSpr[i].m_nID,nPos,m_cDrawFile,STATE_PART_BODY_Q,STATE_PART_BODY_Q,0,bInMenu);
				nPos++;
			}
		}
	}
	*/

	nPos = 0;
	if (m_cSpecialSpr.m_szName[0])
	{
		strcpy(m_cDrawFile[nPos].szImage, m_cSpecialSpr.m_szName);
		m_cDrawFile[nPos].uImage = m_cSpecialSpr.m_dwNameID;
		m_cDrawFile[nPos].nFrame = m_cSpecialSpr.m_nCurFrame;
		m_cDrawFile[nPos].oPosition.nX = nScreenX;
		m_cDrawFile[nPos].oPosition.nY = nScreenY;
		int nHeightOff = 0;
		if (m_bRideHorse)
			nHeightOff += 38;
		m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
	 nPos++;
	}
	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);
	nPos = 0;

	if (nIsShowShadow)
	{
		strcpy(m_cDrawFile[nPos].szImage, this->m_cNpcShadow.m_szName);
		m_cDrawFile[nPos].uImage = m_cNpcShadow.m_dwNameID;
		m_cDrawFile[nPos].nFrame = this->m_cNpcShadow.m_nCurFrame;
		m_cDrawFile[nPos].oPosition.nX = nScreenX;
		m_cDrawFile[nPos].oPosition.nY = nScreenY;
		m_cDrawFile[nPos].oPosition.nZ = nScreenZ;

		//if (__scaleFactor && Npc[nNpcIdx].IsPlayer())
		//{//λ�ý���
		//	m_cDrawFile[nPos].oPosition.nY -= __scaleFactor*16;
		//}

		m_cDrawFile[nPos].Color.Color_dw =0;
	}
	else
	{
		if  (m_cDrawFile[nPos].szImage[0])
			ZeroMemory(m_cDrawFile[nPos].szImage,sizeof(m_cDrawFile[nPos].szImage));
	}
	nPos++;
	//npc��λ--------------------------------------------------------
	for (i = 0; i <MAX_PART ; i++) //MAX_PART  0-24��λ��   20Ϊ ���?  16Ϊ����
	{
		if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
		{
			for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
			{
				if (m_cNpcImage[nPartLayer][m_nSortTable[i]].m_szName[0])
					strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[nPartLayer][m_nSortTable[i]].m_szName);
				else
					ZeroMemory(m_cDrawFile[nPos].szImage,sizeof(m_cDrawFile[nPos].szImage));

				if  (!m_cDrawFile[nPos].szImage[0]) continue;

				m_cDrawFile[nPos].Color.Color_dw = 0;
				
				m_cDrawFile[nPos].uImage       = m_cNpcImage[nPartLayer][m_nSortTable[i]].m_dwNameID;
				m_cDrawFile[nPos].nFrame       = m_cNpcImage[nPartLayer][m_nSortTable[i]].m_nCurFrame;
				m_cDrawFile[nPos].oPosition.nX = nScreenX;
				m_cDrawFile[nPos].oPosition.nY = nScreenY;
				m_cDrawFile[nPos].oPosition.nZ = nScreenZ; 

				//if (__scaleFactor && Npc[nNpcIdx].IsPlayer() && m_nSortTable[i]==0)
				//{//ͷ�� ��λ����
				//	//ccMessageBox_new(m_cDrawFile[nPos].szImage, "", true);
				//	//ZeroMemory(m_cDrawFile[nPos].szImage, sizeof(m_cDrawFile[nPos].szImage));	
				//	m_cDrawFile[nPos].oPosition.nX +=( __scaleFactor-1)*15;
				//}

				nPos++;
			}
		}  
	}
	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL, Npc[nNpcIdx].m_AdjustColorKind);
	nPos = 0;

	//for (i = 0; i <MAX_PART ; i++) //MAX_PART  0-24��λ��   20Ϊ ���?  16Ϊ����
	//{
	//	if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
	//	{ //NPC�滭

	//		for (INT nPartLayer = 1; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
	//		{
	//			if (m_cNpcImage[nPartLayer][m_nSortTable[i]].m_szName[0])
	//				strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[nPartLayer][m_nSortTable[i]].m_szName);  //spr·�� m_nSortTable[i]
	//			else
	//				ZeroMemory(m_cDrawFile[nPos].szImage,sizeof(m_cDrawFile[nPos].szImage));

	//			if  (!m_cDrawFile[nPos].szImage[0]) continue;

	//			m_cDrawFile[nPos].Color.Color_dw = Npc[nNpcIdx].m_AdjustColorKind;
	//			
	//			//strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[m_nSortTable[i]].m_szName);  //spr·�� m_nSortTable[i]
	//			m_cDrawFile[nPos].uImage       = m_cNpcImage[nPartLayer][m_nSortTable[i]].m_dwNameID;  //m_nSortTable[i]
	//			m_cDrawFile[nPos].nFrame       = m_cNpcImage[nPartLayer][m_nSortTable[i]].m_nCurFrame;
	//			m_cDrawFile[nPos].oPosition.nX = nScreenX;
	//			m_cDrawFile[nPos].oPosition.nY = nScreenY;
	//			m_cDrawFile[nPos].oPosition.nZ = nScreenZ; 
	//			nPos++;
	//		}
	//	}  
	//}
	//g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu,0,0,TYPE_CONVER_COUNT); 
	//nPos = 0;
	//����״̬��Ч(npc��ǰ)-------------------------------------------------------------
	//for (i = 12; i < 24; i++)
	// ����״̬��Ч(npc��ǰ)
	for (i = (MAX_SKILL_STATE/3); i < MAX_SKILL_STATE - (MAX_SKILL_STATE/3); i++)
	{
		if (m_cStateSpr[i].m_nID)
		{
			if (m_cStateSpr[i].m_SprContrul.m_nCurFrame < m_cStateSpr[i].m_nBackStart || 
				m_cStateSpr[i].m_SprContrul.m_nCurFrame >= m_cStateSpr[i].m_nBackEnd)
			{
				strcpy(m_cDrawFile[nPos].szImage, m_cStateSpr[i].m_SprContrul.m_szName);
				m_cDrawFile[nPos].uImage       = m_cStateSpr[i].m_SprContrul.m_dwNameID;
				m_cDrawFile[nPos].nFrame       = m_cStateSpr[i].m_SprContrul.m_nCurFrame;
				m_cDrawFile[nPos].oPosition.nX = nScreenX;
				m_cDrawFile[nPos].oPosition.nY = nScreenY;
				m_cDrawFile[nPos].Color.Color_dw =0;
				int nHeightOff = 0;
				if (m_bRideHorse)
					nHeightOff += 38;
				m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
				nPos++;
			}
		}
	}
	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);
	/*nPos = 0;

	for (i = 1; i < 2; i++)
	{
	if  (!nIsShowTitle)
	break;

	if (m_cSprStateSpr[i].m_nID)
	{
	if (m_cSprStateSpr[i].m_SprContrul.m_nCurFrame < m_cSprStateSpr[i].m_nBackStart || 
	m_cSprStateSpr[i].m_SprContrul.m_nCurFrame >= m_cSprStateSpr[i].m_nBackEnd)
	{
	strcpy(m_cDrawSprFile[nPos].szImage, m_cSprStateSpr[i].m_SprContrul.m_szName);
	m_cDrawSprFile[nPos].uImage       = m_cSprStateSpr[i].m_SprContrul.m_dwNameID;
	m_cDrawSprFile[nPos].nFrame       = m_cSprStateSpr[i].m_SprContrul.m_nCurFrame;
	m_cDrawSprFile[nPos].oPosition.nX = nScreenX;
	m_cDrawSprFile[nPos].oPosition.nY = nScreenY;
	int nHeightOff = 0;
	if (m_bRideHorse)
	nHeightOff += 38;
	m_cDrawSprFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
	nPos++;
	}
	}
	} 

	if  (nIsShowTitle)
	g_GameWorld->getIniDataForGame(nPos,m_cDrawSprFile, RU_T_IMAGE, bInMenu,0,0,TYPE_CONVER_COUNT);*/
//---------------------------------------------------------------------------------
	nPos = 0;	
	//ͷ����Ч
	for ( i = 0; i < 1;i++)
	{
		if  (!nIsShowTitle)
			break;

		if (m_cSprStateSpr[i].m_nID)
		{
			strcpy(m_cDrawSprFile[nPos].szImage, m_cSprStateSpr[i].m_SprContrul.m_szName);
			m_cDrawSprFile[nPos].uImage       = m_cSprStateSpr[i].m_SprContrul.m_dwNameID;
			m_cDrawSprFile[nPos].nFrame       = m_cSprStateSpr[i].m_SprContrul.m_nCurFrame;
			m_cDrawSprFile[nPos].oPosition.nX = nScreenX;
			m_cDrawSprFile[nPos].oPosition.nY = nScreenY;
			int nHeightOff = 32;  //Ĭ��ƫ�����ֵľ���
			if (m_nDoing == cdo_sit)  //����
			{
			   if (!Npc[nNpcIdx].m_MaskType)//������߸߶�?
                  nHeightOff -= 20;
			}
			if (m_bRideHorse && !Npc[nNpcIdx].m_MaskType)//����û��߸߶�?
				nHeightOff += 28;

			if (Npc[nNpcIdx].TongName[0])
			{
			   if  (!Npc[nNpcIdx].m_bIsHideTong)
				   nHeightOff += 20;
			}

			if (Npc[nNpcIdx].m_MaskType)
				nHeightOff += 24;
			if (Npc[nNpcIdx].m_isGm)
				nHeightOff += 20;

			m_cDrawSprFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
			nPos++;
		}
	}
	if  (nIsShowTitle)
	    g_GameWorld->getIniDataForGame(nPos, m_cDrawSprFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);

    nPos = 0;
	if (m_cFrameSpr.m_szName[0])
	{
		strcpy(m_cDrawFile[nPos].szImage, m_cFrameSpr.m_szName);
		m_cDrawFile[nPos].uImage = m_cFrameSpr.m_dwNameID;
		m_cDrawFile[nPos].nFrame = m_cFrameSpr.m_nCurFrame;

		SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex, Npc[nNpcIdx].m_MapX, Npc[nNpcIdx].m_MapY, Npc[nNpcIdx].m_OffX, Npc[nNpcIdx].m_OffY, &m_cDrawFile[nPos].oPosition.nX, &m_cDrawFile[nPos].oPosition.nY);
		//m_RUImage.oPosition.nX = m_nPX = nSrcX;
		//m_RUImage.oPosition.nY = m_nPY = nSrcY + 1;
		//m_RUImage.oPosition.nZ = Npc[nNpcIdx].m_MapZ;
		//m_cDrawFile[nPos].oPosition.nX = m_cFrameSpr.m_nXpos;
		//m_cDrawFile[nPos].oPosition.nY = m_cFrameSpr.m_nYpos;
		int nHeightOff = 0;
		if (m_bRideHorse)
			nHeightOff += 38;
		m_cDrawFile[nPos].oPosition.nZ = Npc[nNpcIdx].m_MapZ + nHeightOff;
		nPos++;
	}
	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu, 0, 0, TYPE_CONVER_ALL);

	nPos = 0;	
	//g_pRepresent->DrawPrimitives(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu); //nPos

	//��Ӱ�ļ�����0��//��һ��Ϊ��Ӱ��λ��
	/*strcpy(m_cDrawFile[nPos].szImage, this->m_cNpcShadow.m_szName);
	m_cDrawFile[nPos].uImage = m_cNpcShadow.m_dwNameID;
	m_cDrawFile[nPos].nFrame = this->m_cNpcShadow.m_nCurFrame;
	m_cDrawFile[nPos].oPosition.nX = nScreenX;
	m_cDrawFile[nPos].oPosition.nY = nScreenY;
	m_cDrawFile[nPos].oPosition.nZ = 0;//nScreenZ;

    strcpy(Npc[nNpcIdx]._NpcShadow.szImage, this->m_cNpcShadow.m_szName);
	Npc[nNpcIdx]._NpcShadow.uImage = m_cNpcShadow.m_dwNameID;
	Npc[nNpcIdx]._NpcShadow.nFrame = this->m_cNpcShadow.m_nCurFrame;
	Npc[nNpcIdx]._NpcShadow.nX = nScreenX;
	Npc[nNpcIdx]._NpcShadow.nY = nScreenY;
	Npc[nNpcIdx]._NpcShadow.nZ = 0;

	Npc[nNpcIdx]._NpcShadow.bInMenu =bInMenu;

	if  (g_GameWorld)//�滭��Ӱ
	    g_GameWorld->DrawShadow(nNpcIdx,nPos, m_cDrawFile);

	nPos++;
	//npc����--------------------------------------------------------
	for (i = 0; i <MAX_PART ; ++i) 
	{////MAX_PART  0-24��λ��   20Ϊ ���?  16Ϊ����
		    if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
			{ //���������?
				if (m_cNpcImage[m_nSortTable[i]].m_szName[0])
			      strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[m_nSortTable[i]].m_szName);  //spr·�� m_nSortTable[i]
				else
				  ZeroMemory(m_cDrawFile[nPos].szImage,sizeof(m_cDrawFile[nPos].szImage));

			   m_cDrawFile[nPos].uImage       = m_cNpcImage[m_nSortTable[i]].m_dwNameID;  //m_nSortTable[i]
			   m_cDrawFile[nPos].nFrame       = m_cNpcImage[m_nSortTable[i]].m_nCurFrame;
			   m_cDrawFile[nPos].oPosition.nX = nScreenX;
			   m_cDrawFile[nPos].oPosition.nY = nScreenY;
			   m_cDrawFile[nPos].oPosition.nZ = nScreenZ;
			  if  (g_GameWorld)
			  {
				  int k   = m_nSortTable[i];//k=��λ���к� i ������ ��λ�Ⱥ�滭��˳��?i=Order
				 //if  (k==8 && nNpcIdx==Player[CLIENT_PLAYER_INDEX].m_nIndex)
				 // {//����ǿͻ��˱���?
				//	  Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(m_cDrawFile[nPos].szImage);
				 // }

				  if  (k >= MAX_BODY_PART_SECT * 0 && k < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT) //ͷ�� ͷ��  0-4
				       g_GameWorld->DrawPrimitives(nNpcIdx,nPos,m_cDrawFile,EQ_PART_HEAD,k,i,bInMenu);
				  else if  (k >= MAX_BODY_PART_SECT * 1 && k < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT) //���� ������4-8 ��ͨNPCΪ ��6��
					   g_GameWorld->DrawPrimitives(nNpcIdx,nPos, m_cDrawFile,EQ_PART_BODY,k,i,bInMenu);
				  else if  (k >= MAX_BODY_PART_SECT * 2 && k < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT) //�������� 8-12
					   g_GameWorld->DrawPrimitives(nNpcIdx,nPos, m_cDrawFile,EQ_PART_HAND_W,k,i,bInMenu);
				  else if  (k >= MAX_BODY_PART_SECT * 3 && k < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT) //��ǰ �� �� 12-16
				  {
					   g_GameWorld->DrawPrimitives(nNpcIdx,nPos, m_cDrawFile,EQ_PART_HORSE,k,i,bInMenu);
					   g_GameWorld->SetHorseState(nNpcIdx);
				  }
				  else if  (k >= MAX_BODY_PART_SECT * 4 && k < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT) //���� 16 -20
				  {
					   g_GameWorld->DrawPrimitives(nNpcIdx,nPos, m_cDrawFile,EQ_PART_PIFENG,k,i,bInMenu);
					   g_GameWorld->SetPiFengState(nNpcIdx);
				  }

			  }
			   nPos++;
			}
	}*/
	
	/*nPos = 0;
	for (i = 24; i < 36; ++i)
	{
		if (m_cStateSpr[i].m_nID>0 && m_cStateSpr[i].m_SprContrul.m_szName[0])
		{
			strcpy(m_cDrawFile[nPos].szImage,m_cStateSpr[i].m_SprContrul.m_szName);
			m_cDrawFile[nPos].uImage       = m_cStateSpr[i].m_SprContrul.m_dwNameID;
			m_cDrawFile[nPos].nFrame       = m_cStateSpr[i].m_SprContrul.m_nCurFrame;
			m_cDrawFile[nPos].oPosition.nX = nScreenX;
			m_cDrawFile[nPos].oPosition.nY = nScreenY;
			m_cDrawFile[nPos].oPosition.nZ = 0;
			g_GameWorld->DrawPrimitives_State(nNpcIdx,m_cStateSpr[i].m_nID,nPos,m_cDrawFile,STATE_PART_FOOT,STATE_PART_FOOT,0,bInMenu);
			nPos++;
		}
	}*/
	// ----------------------------------- ��Ӱ�Ĵ���----------------------------------

	int j = 0;
	m_cNpcBlur.ChangeAlpha();

	if (_hideBlur) return;

	if (m_nBlurState == TRUE && m_cNpcBlur.NowGetBlur() /*&& Npc[nNpcIdx].m_Kind==kind_player*/)
	{
		m_cNpcBlur.ClearCurNo();

		for (i = 0, j = 0; i < MAX_PART; ++i)
		{
			if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
			{
				m_cNpcBlur.SetFile(j, m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_szName, m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_dwNameID, m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_nCurFrame, nScreenX, nScreenY, nScreenZ);
				j++;
			}
		}
		m_cNpcBlur.SetMapPos(m_nXpos, m_nYpos, m_nZpos, nNpcIdx);

		m_cNpcBlur.SetNextNo();
	}

}

void	KNpcRes::GetShadowName(char *lpszShadow, char *lpszSprName)
{
	KNpcResNode::GetShadowName(lpszShadow, lpszSprName);
}

KNpcRes::~KNpcRes()
{
    // ��ΪNPC�л��Զ�����Remove
    //if (m_SceneID)
    //{
	//    //Remove(m_SceneID_NPCIdx);
    //    m_SceneID_NPCIdx = 0;
    //}
}
//---------------------------------------------------------------------------
//	���ܣ�	�趨��������
//---------------------------------------------------------------------------
BOOL KNpcRes::SetPifeng(int nPifengType)
{
	int		i;

	//if (nPifengType <=0)
	//	return FALSE;

	if ( !m_pcResNode )
		return FALSE;

	if (nPifengType>0 && m_nPifengType == nPifengType)
		return TRUE;

	m_nPifengType = nPifengType;

	char szBuffer[256]={0};
	int  nFrams=0,nFramwidth=0,nFramheight=0;
	for (i = MAX_BODY_PART_SECT * 4; i < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT; ++i) //16--19
	{

		for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
		{
			if ( m_pcResNode->CheckPartExist(i) && nPifengType>0 )
			{
				m_pcResNode->GetFileName(i, m_nAction, nPifengType, "", szBuffer, sizeof(szBuffer),nPartLayer); //��λ����Ϊ������SPR����
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, nPifengType, 0));

			}
			// ����˲��������ڣ���Ӧ���ļ��������
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		/*if ( m_pcResNode->CheckPartExist(i) && nPifengType>0 )
		{
			m_pcResNode->GetFileName(i, m_nAction, nPifengType, "", szBuffer, sizeof(szBuffer)); //��λ����Ϊ������SPR����
			m_cNpcImage[emNPCRES_PART_LAYER_BASE][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, nPifengType, 0));
			
		}
		// ����˲��������ڣ���Ӧ���ļ��������
		else
		{
			m_cNpcImage[emNPCRES_PART_LAYER_BASE][i].Release();
		}*/


	}
	return TRUE;
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨�������?
//---------------------------------------------------------------------------
BOOL KNpcRes::SetChiBang(int nChiBangType)
{
	int		i;
	//if (nChiBangType <=0)
	//	return FALSE;
	if ( !m_pcResNode )
		return FALSE;
	if (nChiBangType >0 && m_nChiBangType == nChiBangType)
		return TRUE;

	m_nChiBangType = nChiBangType;
	char szBuffer[256]={0};
	int  nFrams=0,nFramwidth=0,nFramheight=0;
	for (i = MAX_BODY_PART_SECT * 5; i < MAX_BODY_PART_SECT * 5 + MAX_BODY_PART_SECT; i++) //20--23
	{
		for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
		{
			if (m_pcResNode->CheckPartExist(i) && nChiBangType>0)
			{//����������ڵĻ��������ø�λ�õ����?
				m_pcResNode->GetFileName(i, m_nAction, nChiBangType, "", szBuffer, sizeof(szBuffer),nPartLayer); //��λ����Ϊ������SPR����
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, nChiBangType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, nChiBangType, 16), m_pcResNode->GetInterval(i, m_nAction, nChiBangType, 0));
			}
			// ����˲��������ڣ���Ӧ���ļ��������
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		/*if (m_pcResNode->CheckPartExist(i) && nChiBangType>0)
		{//����������ڵĻ��������ø�λ�õ����?
			m_pcResNode->GetFileName(i, m_nAction, nChiBangType, "", szBuffer, sizeof(szBuffer),nPartLayer); //��λ����Ϊ������SPR����
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, nChiBangType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, nChiBangType, 16), m_pcResNode->GetInterval(i, m_nAction, nChiBangType, 0));
		}
		// ����˲��������ڣ���Ӧ���ļ��������
		else
		{
			m_cNpcImage[i].Release();
		}*/
	}
	return TRUE;
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨ͷ������
//---------------------------------------------------------------------------
BOOL	KNpcRes::SetHelm(int nHelmType)
{
	int		i;
	

	if (nHelmType < 0)
		return FALSE;
	if ( !m_pcResNode )
		return FALSE;
	if (m_nHelmType == nHelmType)
		return TRUE;
	m_nHelmType = nHelmType;
	char szBuffer[256]={0};
	int  nFrams=0,nFramwidth=0,nFramheight=0;
	for (i = MAX_BODY_PART_SECT * 0; i < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT; i++) //0--4
	{//ͷ��+����
		for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
		{
			if (m_pcResNode->CheckPartExist(i))
			{//����������ڵĻ��������ø�λ�õ����?
				m_pcResNode->GetFileName(i, m_nAction, nHelmType, "", szBuffer, sizeof(szBuffer),nPartLayer); //��λ����Ϊ������SPR����
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, nHelmType, 0));
			}
			// ����˲��������ڣ���Ӧ���ļ��������
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}

		/*if (m_pcResNode->CheckPartExist(i))
		{
			m_pcResNode->GetFileName(i, m_nAction, nHelmType,"", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, nHelmType, 0));
		}
		// ����˲��������ڣ���Ӧ���ļ��������
		else
		{
			m_cNpcImage[i].Release();
		}*/
	}
	return TRUE;
}


//---------------------------------------------------------------------------
//	����:�趨��������
//---------------------------------------------------------------------------
BOOL	KNpcRes::SetArmor(int nArmorType)
{
	int	i;
	if (nArmorType < 0)
		return FALSE;

	if (!m_pcResNode)
		return FALSE;

	if (m_nArmorType == nArmorType) //�����ͬ�ľͲ�������?
	{
		return TRUE;
	}
	m_nArmorType = nArmorType;

	char	szBuffer[256]={0};
	int     nFrams=0,nFramwidth=0,nFramheight=0;
	for (i = MAX_BODY_PART_SECT * 1; i < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT; ++i)  //4--8
	{//���?����+����+���� 4 5 6 7
		for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
		{
			if (m_pcResNode->CheckPartExist(i))
			{//����������ڵĻ��������ø�λ�õ����?
				m_pcResNode->GetFileName(i, m_nAction, nArmorType, "", szBuffer, sizeof(szBuffer),nPartLayer); //��λ����Ϊ������SPR����
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, nArmorType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, nArmorType, 16), m_pcResNode->GetInterval(i, m_nAction, nArmorType, 0));
			}
			// ����˲��������ڣ���Ӧ���ļ��������
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		/*if (m_pcResNode->CheckPartExist(i))
		{
			//ccMessageBox_new("�ҵ�ͷ��spr","SetArmor");
			char nInfo[64]={0};
			m_pcResNode->GetFileName(i,m_nAction,nArmorType,"",szBuffer,sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i,m_nAction,nArmorType,16),m_pcResNode->GetTotalDirs(i,m_nAction,nArmorType,16),m_pcResNode->GetInterval(i,m_nAction,nArmorType,0));
		}
		// ����˲��������ڣ���Ӧ���ļ��������
		else
		{
			m_cNpcImage[i].Release();
			//ccMessageBox_new("��λ������ͷ��spr","SetArmor");
		}*/
	}
	return TRUE;
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨�����������?
//---------------------------------------------------------------------------
BOOL	KNpcRes::SetWeapon(int nWeaponType)
{
	int	i;

	if (nWeaponType < 0)
		return FALSE;
	if (!m_pcResNode)
		return FALSE;
	if (m_nWeaponType == nWeaponType)
		return TRUE;
	m_nWeaponType = nWeaponType;
    //��ȡ��ĳ����Ϊ״̬�µ� ��������۱��
	m_nAction = m_pcResNode->GetActNo(m_nDoing, m_nWeaponType, m_bRideHorse);

	char szBuffer[256]={0};
	int  nFrams=0,nFramwidth=0,nFramheight=0;
	int	 nFrame, nDir, nInterval, nCgX, nCgY;
    //����������Ӱ
	if ( m_pcResNode->m_cShadowInfo.GetFile(m_nAction, &nFrame, &nDir, &nInterval, &nCgX, &nCgY, szBuffer) )
	{
		m_cNpcShadow.SetSprFile(szBuffer, nFrame, nDir, nInterval);
		m_cNpcShadow.SetCenterPos(nCgX, nCgY);
	}
	else
	{
		m_cNpcShadow.Release();
	}
	for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
	{
		for (i = MAX_BODY_PART_SECT * 0; i < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT; i++)  //0--4 ͷ��
		{//ͷ��+���� 0 1
			if ( m_pcResNode->CheckPartExist(i))
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nHelmType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHelmType, 0));
			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 1; i < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT; i++) //4--8 ����-�·�
		{//���?����+������ 4 5 6 7
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nArmorType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nArmorType, 0));
			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 2; i < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT; i++)  //8--12 ����
		{//���������� 8 9
			if (m_pcResNode->CheckPartExist(i))
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nWeaponType,"", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nWeaponType, 0));
			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}

		for (i = MAX_BODY_PART_SECT * 3; i < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT; i++)  //12--16  //  ��
		{//��ǰ �� �� 12 13 14
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));
			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		//m_nPifengType=0; // ����
		for (i = MAX_BODY_PART_SECT * 4; i < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT; i++)  //16--20  ����
		{//���� 16
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nPifengType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nPifengType, 0));
			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		//m_nChiBangType=0; // ���?
		for (i = MAX_BODY_PART_SECT * 5; i < MAX_BODY_PART_SECT * 5 + MAX_BODY_PART_SECT; i++)  //20--24  ����
		{//���?20
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i,m_nAction,m_nChiBangType,"",szBuffer,sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i,m_nAction,m_nChiBangType,16),m_pcResNode->GetTotalDirs(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nChiBangType, 0));
			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
	}
	/*for (i = MAX_BODY_PART_SECT * 0; i < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT; ++i)  //0--4 ͷ��
	{//ͷ��+���� 0 1
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nHelmType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHelmType, 0));
		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 1; i < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT; ++i) //4--8 ����-�·�
	{//���?����+������ 4 5 6 7
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nArmorType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nArmorType, 0));
		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 2; i < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT; ++i)  //8--12 ����
	{//���������� 8 9
		if (m_pcResNode->CheckPartExist(i))
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nWeaponType,"", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nWeaponType, 0));
		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	
	for (i = MAX_BODY_PART_SECT * 3; i < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT; ++i)  //12--16  //  ��
	{//��ǰ �� �� 12 13 14
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));
		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
//m_nPifengType=0; // ����
	for (i = MAX_BODY_PART_SECT * 4; i < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT; ++i)  //16--20  ����
	{//���� 16
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nPifengType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nPifengType, 0));
		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	//m_nChiBangType=0; // ���?
	for (i = MAX_BODY_PART_SECT * 5; i < MAX_BODY_PART_SECT * 5 + MAX_BODY_PART_SECT; ++i)  //20--24  ����
	{//���?20
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i,m_nAction,m_nChiBangType,"",szBuffer,sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i,m_nAction,m_nChiBangType,16),m_pcResNode->GetTotalDirs(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nChiBangType, 0));
		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}*/
	return TRUE;
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨��ƥ����
//---------------------------------------------------------------------------
BOOL	KNpcRes::SetHorse(int nHorseType)
{
	int	i;

	if (nHorseType < 0)
		return FALSE;
	if ( !m_pcResNode )
		return FALSE;
	if (m_nHorseType == nHorseType)
		return TRUE;
	m_nHorseType = nHorseType;

	char szBuffer[256]={0};
	int  nFrams=0,nFramwidth=0,nFramheight=0;
	for (i = MAX_BODY_PART_SECT * 3; i < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT; i++)
	{
		for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
		{
			if ( m_pcResNode->CheckPartExist(i) )// ����:	�ж�ĳ�������Ƿ����?
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));
			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		/*if ( m_pcResNode->CheckPartExist(i) )// ����:	�ж�ĳ�������Ƿ����?
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));
		}
		else
		{
			m_cNpcImage[i].Release();
		}*/
	}
	return TRUE;
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨��������
//---------------------------------------------------------------------------
BOOL	KNpcRes::SetAction(int nDoing)
{
	if (!m_pcResNode)
		return FALSE;
	if (nDoing < 0)
		return FALSE;
	if (m_nDoing == nDoing) //���������ͬ�Ͳ�������?
		return TRUE;
	m_nDoing = nDoing;

	//if (m_pcResNode)
	//	m_nAction = m_pcResNode->GetActNo(nDoing, m_nWeaponType, m_bRideHorse);
	UpdateAction();
	/*int	i;
	char szBuffer[256]={0};
	int  nFrams=0,nFramwidth=0,nFramheight=0;
	int	 nFrame, nDir, nInterval, nCgX, nCgY;
	if ( m_pcResNode->m_cShadowInfo.GetFile(m_nAction, &nFrame, &nDir, &nInterval, &nCgX, &nCgY, szBuffer) )
	{
		m_cNpcShadow.SetSprFile(szBuffer, nFrame, nDir, nInterval);
		m_cNpcShadow.SetCenterPos(nCgX, nCgY);
	}
	else
	{
		m_cNpcShadow.Release();
	}


	for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
	{
		for (i = MAX_BODY_PART_SECT * 0; i < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{//Ҳֻ����Ψһ�Ĳ�λ
				m_pcResNode->GetFileName(i, m_nAction, m_nHelmType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHelmType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 1; i < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nArmorType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nArmorType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 2; i < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nWeaponType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nWeaponType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 3; i < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		//m_nPifengType ����
		for (i = MAX_BODY_PART_SECT * 4; i < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT; i++)
		{
			if (m_pcResNode->CheckPartExist(i) && m_nPifengType>0)
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nPifengType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nPifengType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		//m_nChiBangType=0; // ���?
		for (i = MAX_BODY_PART_SECT * 5; i < MAX_BODY_PART_SECT * 5 + MAX_BODY_PART_SECT; i++)  //20--24  ����
		{
			if (m_pcResNode->CheckPartExist(i) && m_nChiBangType>0)
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nChiBangType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nChiBangType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
	
	}
	*/
	/*for (i = MAX_BODY_PART_SECT * 0; i < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{//Ҳֻ����Ψһ�Ĳ�λ
			m_pcResNode->GetFileName(i, m_nAction, m_nHelmType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHelmType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 1; i < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nArmorType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nArmorType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 2; i < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nWeaponType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nWeaponType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 3; i < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	//m_nPifengType ����
	for (i = MAX_BODY_PART_SECT * 4; i < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT; ++i)
	{
		if (m_pcResNode->CheckPartExist(i) && m_nPifengType>0)
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nPifengType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nPifengType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	//m_nChiBangType=0; // ���?
	for (i = MAX_BODY_PART_SECT * 5; i < MAX_BODY_PART_SECT * 5 + MAX_BODY_PART_SECT; ++i)  //20--24  ����
	{
		if (m_pcResNode->CheckPartExist(i) && m_nChiBangType>0)
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nChiBangType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nChiBangType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}*/
	return TRUE;
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨��������
//---------------------------------------------------------------------------
BOOL KNpcRes::SetDoing(INT nDoing)
{
	if (m_nDoing == nDoing)
		return TRUE;

	m_nDoing = nDoing;

	UpdateAction();

	return TRUE;
}


//---------------------------------------------------------------------------
//	���ܣ�	����Action
//---------------------------------------------------------------------------
BOOL KNpcRes::UpdateAction(BOOL bForce /* = FALSE */)
{
	if (!m_pcResNode)
		return FALSE;
	/*KScenePlaceC::KE_DISPLAY_CONFIG eConfig = KScenePlaceC::emDISPLAY_CONFIG_NPC;
	if (m_rcNpc.GetPlayerIdx() == CLIENT_PLAYER_INDEX)		// �Ƿ�����Լ�?
		eConfig = KScenePlaceC::emDISPLAY_CONFIG_ME;
	else if (m_rcNpc.m_Kind == kind_player)
		eConfig = KScenePlaceC::emDISPLAY_CONFIG_PLAYER;

	KScenePlaceC::KE_DISPLAY_MODE eMode = g_ScenePlace.m_aeDisplayMode[eConfig];
	*/
	INT nNewAction = m_pcResNode->GetActNo(
		m_nDoing,
		m_asPartInfo[emNPCRES_PART_LAYER_BASE][emNPCRES_PART_WEAPON].nType,
		m_bRideHorse//(eMode == KScenePlaceC::emDISPLAY_MODE_NORMAL) ? m_bRideHorse : FALSE
		);

	if (nNewAction < 0)
	{
		return FALSE;
	}

	if (!bForce && nNewAction == m_nAction)
		return FALSE;

	m_nAction = nNewAction;

	UpdateActionNormal();

	return TRUE;
}

VOID KNpcRes::UpdateActionNormal(VOID)
{
	CHAR szBuffer[256]={0};
	for (INT i = 0; i < emNPCRES_PART_COUNT; i++)
	{
		for (INT j = MAX_BODY_PART_SECT * i; j < MAX_BODY_PART_SECT * i + MAX_BODY_PART_SECT; j++)
		{
			for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
			{

				if  (i == emNPCRES_PART_MANTLE)
				{//����
					if (m_pcResNode->CheckPartExist(j) && m_asPartInfo[nPartLayer][i].nType>0)
					{
						m_pcResNode->GetFileName(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, "", szBuffer, sizeof(szBuffer),nPartLayer);
						m_cNpcImage[nPartLayer][j].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, 16,nPartLayer), m_pcResNode->GetTotalDirs(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, 16,nPartLayer), m_pcResNode->GetInterval(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, 0,nPartLayer));

					}
					else
					{
						m_cNpcImage[nPartLayer][j].Release();
					}
				}
				else
				{
					if ( m_pcResNode->CheckPartExist(j))
					{
						m_pcResNode->GetFileName(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, "", szBuffer, sizeof(szBuffer),nPartLayer);
						m_cNpcImage[nPartLayer][j].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, 16,nPartLayer), m_pcResNode->GetTotalDirs(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, 16,nPartLayer), m_pcResNode->GetInterval(j, m_nAction, m_asPartInfo[nPartLayer][i].nType, 0,nPartLayer));

					}
					else
					{
						m_cNpcImage[nPartLayer][j].Release();
					}
				}
				
			}
		}
	}

	INT nFrame, nDir, nInterval, nCgX, nCgY;
	if ( m_pcResNode->m_cShadowInfo.GetFile(m_nAction, &nFrame, &nDir, &nInterval, &nCgX, &nCgY, szBuffer) )
	{
		m_cNpcShadow.SetSprFile(szBuffer, nFrame, nDir, nInterval);
		m_cNpcShadow.SetCenterPos(nCgX, nCgY);
	}
	else
	{
		m_cNpcShadow.Release();
	}
}


//---------------------------------------------------------------------------
//	���ܣ�	�ı���Դ�����趨
//---------------------------------------------------------------------------
BOOL KNpcRes::ChangeFeature(char  *pszNpcName, INT nHelmType, INT nArmorType, INT nWeaponType, INT nHorseType, INT nMantleType)
{
	if (!pszNpcName || !pszNpcName[0])
		return FALSE;

	BOOL bChangeTypeName = FALSE;
	if  (!m_pcResNode) return false;

	if (!g_StrCmp(pszNpcName, "MainMan") && !g_StrCmp(pszNpcName, "MainLady"))
		m_bRideHorse = FALSE;

	//for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
	//{
	//	if (nPartLayer == emNPCRES_PART_LAYER_BASE)
	//	{//������
			SetPartInfo(emNPCRES_PART_LAYER_BASE, emNPCRES_PART_HELM, nHelmType, 0, bChangeTypeName);
			SetPartInfo(emNPCRES_PART_LAYER_BASE, emNPCRES_PART_ARMOR, nArmorType, 0, bChangeTypeName);
			SetPartInfo(emNPCRES_PART_LAYER_BASE, emNPCRES_PART_WEAPON, nWeaponType, 0, bChangeTypeName);
			SetPartInfo(emNPCRES_PART_LAYER_BASE, emNPCRES_PART_HORSE, nHorseType, 0, bChangeTypeName);
			SetPartInfo(emNPCRES_PART_LAYER_BASE, emNPCRES_PART_MANTLE, nMantleType, 0, bChangeTypeName);
	//	}		
	//}

	return TRUE;
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨������Ϣ
//---------------------------------------------------------------------------
BOOL KNpcRes::SetPartInfo(KE_NPCRES_PART_LAYER ePartLayer, KE_NPCRES_PART ePart, INT nType, INT nChangeColorScheme, BOOL bChangeTypeName /* = FALSE*/)
{
/*	KScenePlaceC::KE_DISPLAY_CONFIG eConfig = KScenePlaceC::emDISPLAY_CONFIG_NPC;
	if (m_rcNpc.GetPlayerIdx() == CLIENT_PLAYER_INDEX)		// �Ƿ�����Լ�?
		eConfig = KScenePlaceC::emDISPLAY_CONFIG_ME;
	else if (m_rcNpc.m_Kind == kind_player)					// �Ƿ��������?
		eConfig = KScenePlaceC::emDISPLAY_CONFIG_PLAYER;

	KScenePlaceC::KE_DISPLAY_MODE eDisplayMode = g_ScenePlace.m_aeDisplayMode[eConfig];
	if (eDisplayMode != KScenePlaceC::emDISPLAY_MODE_NORMAL)
		return TRUE;
*/
	if (ePartLayer < 0 || ePartLayer >= emNPCRES_PART_LAYER_COUNT ||
		ePart < 0 || ePart >= emNPCRES_PART_COUNT ||
		nType < 0)
	{
		return FALSE;
	}

	if (!m_pcResNode)
		return FALSE;

	// �����Դû�з����ı䣬�Ͳ����޸��ˣ�������������ݵ�����£�����ͻ�������
	// ��Ҫ�Ӹ��Ƿ������ݵ��жϣ�NPCģ����û�и�����
	//if (!bChangeTypeName && m_asPartInfo[ePartLayer][ePart].nType == nType &&
	//	m_asPartInfo[ePartLayer][ePart].nChangeColorScheme == nChangeColorScheme)
	//	return TRUE;

	if (m_asPartInfo[ePartLayer][ePart].nType == nType)
		return TRUE;

	m_asPartInfo[ePartLayer][ePart].nType = nType;
	m_asPartInfo[ePartLayer][ePart].nChangeColorScheme = nChangeColorScheme;

	// ������Ӱ��Action��UpdateAction���Զ����������������?
	if (ePartLayer == emNPCRES_PART_LAYER_BASE && ePart == emNPCRES_PART_WEAPON)
	{
		if (UpdateAction())
			return TRUE;
	}

	// ���µ�ǰ����Spr
	//INT	nUseDefSpr = UseDefSpr(m_nDoing);
	char szBuffer[256]={0};
	for (INT j = MAX_BODY_PART_SECT * ePart; j < MAX_BODY_PART_SECT * ePart + MAX_BODY_PART_SECT; j++)
	{
		if  (ePart == emNPCRES_PART_MANTLE)
		{//����
			if (m_pcResNode->CheckPartExist(j) && nType>0)
			{
				m_pcResNode->GetFileName(j, m_nAction, nType, "", szBuffer, sizeof(szBuffer),ePartLayer);
				m_cNpcImage[ePartLayer][j].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(j, m_nAction, nType, 16,ePartLayer), m_pcResNode->GetTotalDirs(j, m_nAction, nType, 16,ePartLayer), m_pcResNode->GetInterval(j, m_nAction, nType, 0,ePartLayer));
			}
			else
			{
				m_cNpcImage[ePartLayer][j].Release();
			}
		}
		else
		{
		   if ( m_pcResNode->CheckPartExist(j))
		   {
			  m_pcResNode->GetFileName(j, m_nAction, nType, "", szBuffer, sizeof(szBuffer),ePartLayer);
			  m_cNpcImage[ePartLayer][j].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(j, m_nAction, nType, 16,ePartLayer), m_pcResNode->GetTotalDirs(j, m_nAction, nType, 16,ePartLayer), m_pcResNode->GetInterval(j, m_nAction, nType, 0,ePartLayer));
		   }
		   else
		   {
			  m_cNpcImage[ePartLayer][j].Release();
		   }
		}
		//KResInfo::KSPR_INFO sSprInfo;
		/*if (m_pcResNode->GetSprInfo(ePartLayer, j, m_nAction, m_asPartInfo[ePartLayer][ePart].nType, sSprInfo, nUseDefSpr))
		{
			m_cNpcImage[ePartLayer][j].SetSprFile(
				sSprInfo.szFileName,
				sSprInfo.nTotalFrames,
				sSprInfo.nTotalDirs,
				sSprInfo.nInterval,
				sSprInfo.nBlendStyle
				);
		}
		else	// ����˲��������ڣ���Ӧ���ļ��������
		{
			m_cNpcImage[ePartLayer][j].Release();
		}*/
	}

	return TRUE;
}


//---------------------------------------------------------------------------
//	���ܣ�	�趨�Ƿ�����  ��װ��
//---------------------------------------------------------------------------
BOOL KNpcRes::SetRideHorse(BOOL bRideHorse)
{

	if (m_bRideHorse == bRideHorse)
		return TRUE;

	m_bRideHorse = bRideHorse;

	UpdateAction();

	return TRUE;

	if (!m_pcResNode)
		return FALSE;
	if (m_bRideHorse == bRideHorse)
		return TRUE;

	m_bRideHorse = bRideHorse;
	if (m_pcResNode)
		m_nAction = m_pcResNode->GetActNo(m_nDoing, m_nWeaponType, m_bRideHorse);

	int		i;
	char szBuffer[256]={0};
	int  nFrams=0,nFramwidth=0,nFramheight=0;
	int		nFrame, nDir, nInterval, nCgX, nCgY;
	if ( m_pcResNode->m_cShadowInfo.GetFile(m_nAction, &nFrame, &nDir, &nInterval, &nCgX, &nCgY, szBuffer) )
	{
		m_cNpcShadow.SetSprFile(szBuffer, nFrame, nDir, nInterval);
		m_cNpcShadow.SetCenterPos(nCgX, nCgY);
	}
	else
	{
		m_cNpcShadow.Release();
	}
	
	for (INT nPartLayer = 0; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
	{
		for (i = MAX_BODY_PART_SECT * 0; i < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nHelmType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHelmType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 1; i < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nArmorType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nArmorType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 2; i < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nWeaponType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nWeaponType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		for (i = MAX_BODY_PART_SECT * 3; i < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		//m_nPifengType����
		for (i = MAX_BODY_PART_SECT * 4; i < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT; i++)
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nPifengType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nPifengType, 0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
		//m_nChiBangType=0; // ���?
		for (i = MAX_BODY_PART_SECT * 5; i < MAX_BODY_PART_SECT * 5 + MAX_BODY_PART_SECT; i++)  //20--24  ���?
		{
			if ( m_pcResNode->CheckPartExist(i) )
			{
				m_pcResNode->GetFileName(i, m_nAction, m_nChiBangType, "", szBuffer, sizeof(szBuffer),nPartLayer);
				m_cNpcImage[nPartLayer][i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetInterval(i,m_nAction,m_nChiBangType,0));

			}
			else
			{
				m_cNpcImage[nPartLayer][i].Release();
			}
		}
	}
	/*
	for (i = MAX_BODY_PART_SECT * 0; i < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nHelmType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHelmType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHelmType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 1; i < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nArmorType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nArmorType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nArmorType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 2; i < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nWeaponType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nWeaponType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nWeaponType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	for (i = MAX_BODY_PART_SECT * 3; i < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nHorseType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nHorseType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nHorseType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
    //m_nPifengType����
	for (i = MAX_BODY_PART_SECT * 4; i < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT; ++i)
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nPifengType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nPifengType, 16), m_pcResNode->GetInterval(i, m_nAction, m_nPifengType, 0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	//m_nChiBangType=0; // ���?
	for (i = MAX_BODY_PART_SECT * 5; i < MAX_BODY_PART_SECT * 5 + MAX_BODY_PART_SECT; ++i)  //20--24  ���?
	{
		if ( m_pcResNode->CheckPartExist(i) )
		{
			m_pcResNode->GetFileName(i, m_nAction, m_nChiBangType, "", szBuffer, sizeof(szBuffer));
			m_cNpcImage[i].SetSprFile(szBuffer, m_pcResNode->GetTotalFrames(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetTotalDirs(i, m_nAction, m_nChiBangType, 16), m_pcResNode->GetInterval(i,m_nAction,m_nChiBangType,0));

		}
		else
		{
			m_cNpcImage[i].Release();
		}
	}
	*/
	return TRUE;
}


void	KNpcRes::SetSprState(int nSprIdx,KNpcResList *pNpcResList)
{
		int nStateID;

	    if  (nSprIdx<=0)
		{
		   for (int i=0;i<STATE_MAGIC_TYPE_NUM;i++)
		   {   
			 m_cSprStateSpr[i].Release(); 
		   } 
			return;
		}

		g_PlayerTitle.GetInteger(nSprIdx+1,"SpeicalGraphic",0,&nStateID);
		//char nVal[128];
		//sprintf(nVal,"״̬ID(%d)",nStateID);
		//Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(nVal);

		if (nStateID<=0)
		{
			for (int i=0;i<STATE_MAGIC_TYPE_NUM;++i)
			{   
				m_cSprStateSpr[i].Release(); 
			} 
			return;
		}

	 	int	nType, nPlayType, nBackStart, nBackEnd, nTotalFrame, nTotalDir, nInterVal,nMapXpos,nMapYpos;
		
		char szBuffer[128]={0};
			//��ȡ���SPRID������
			g_NpcResList.m_cStateTable.GetInfo(nStateID, szBuffer, &nType, &nPlayType, &nBackStart, &nBackEnd, &nTotalFrame, &nTotalDir, &nInterVal,&nMapXpos,&nMapYpos);
	
		if (!szBuffer[0])
		    return;

		if (nType >= 0 || nType < STATE_MAGIC_TYPE_NUM)  //��λ ͷ�� �ŵ� ���� //nType=STATE_MAGIC_HEAD;
		{
		   for (int i=0;i<STATE_MAGIC_TYPE_NUM;i++)
		   {   
			   if (i==nType)
			   {
				  if (m_cSprStateSpr[nType].m_nID!=nStateID)
				  {
			        m_cSprStateSpr[nType].Release();
					m_cSprStateSpr[nType].m_nID        = nStateID;   //״̬��ID
					m_cSprStateSpr[nType].m_nType      = nType;
					m_cSprStateSpr[nType].m_nPlayType  = nPlayType;
					m_cSprStateSpr[nType].m_nBackStart = nBackStart;
					m_cSprStateSpr[nType].m_nBackEnd   = nBackEnd;
					m_cSprStateSpr[nType].m_SprContrul.SetSprFile(szBuffer, nTotalFrame, nTotalDir, nInterVal);
				  }
			   }
			   else
			   {
				    m_cSprStateSpr[i].Release();
			   }   
		   }  
		}
}


//---------------------------------------------------------------------------
//	���ܣ�	�趨״̬��Ч
//---------------------------------------------------------------------------
void	KNpcRes::SetState(BYTE *pNpcStateList, KNpcResList *pNpcResList)
{
	if ( !pNpcStateList || !pNpcResList)
		return;

	int		i,j, nFind, nFindFlag[MAX_SKILL_STATE];
	//KStateNode	*pNode;
	int		nType, nPlayType, nBackStart, nBackEnd, nTotalFrame, nTotalDir, nInterVal,nMapXpos,nMapYpos;;
	char	szBuffer[80];

	// ������е��Ƿ�Ҫͣ�?
	memset(nFindFlag, 0, sizeof(nFindFlag));

	for (i = 0; i < MAX_SKILL_STATE; i++)
	{
		if(*(pNpcStateList + i))
		{
			for(j = 0; j < MAX_SKILL_STATE; j++)
			{
				if (*(pNpcStateList + i) == m_cStateSpr[j].m_nID)
					nFindFlag[j] = 1;
			}
		}
	}
	for (i = 0; i < MAX_SKILL_STATE; i++)
	{
		if ( !nFindFlag[i] && m_cStateSpr[i].m_nID)
			m_cStateSpr[i].Release();
	}

	for (i = 0; i < MAX_SKILL_STATE; i++)
	{
		if (*(pNpcStateList + i) <= 0)
			continue;
		// ����Ƿ��Ѿ�����?
		nFind = 0;
		for (j = 0; j < MAX_SKILL_STATE; j++)
		{
			if (*(pNpcStateList + i) == m_cStateSpr[j].m_nID)
			{
				nFind = 1;
				break;
			}
		}
		if (nFind > 0)	
			continue;

		szBuffer[0] = 0;
		pNpcResList->m_cStateTable.GetInfo(*(pNpcStateList + i), szBuffer, &nType, &nPlayType, &nBackStart, &nBackEnd, &nTotalFrame, &nTotalDir, &nInterVal,&nTotalDir, &nInterVal);
		if ( !szBuffer[0] )
			continue;

		if (nType < 0 || nType >= STATE_MAGIC_TYPE_NUM)
			continue;

		for (j = nType * (MAX_SKILL_STATE/3); j < nType * (MAX_SKILL_STATE/3) + (MAX_SKILL_STATE/3); j++)
		{
			if (m_cStateSpr[j].m_nID == 0)
			{
				// ����µ�?
				m_cStateSpr[j].Release();
				m_cStateSpr[j].m_nID = *(pNpcStateList + i);
				m_cStateSpr[j].m_nType = nType;
				m_cStateSpr[j].m_nPlayType = nPlayType;
				m_cStateSpr[j].m_nBackStart = nBackStart;
				m_cStateSpr[j].m_nBackEnd = nBackEnd;
				m_cStateSpr[j].m_SprContrul.SetSprFile(szBuffer, nTotalFrame, nTotalDir, nInterVal);
				break;
			}
		}
	}
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨�ͻ���״̬��Ч
//---------------------------------------------------------------------------
void	KNpcRes::SetState(KList *pNpcStateList, KNpcResList *pNpcResList)
{
	if ( !pNpcStateList || !pNpcResList)
		return;

	int	 i, nFind, nFindFlag[36];
	KStateNode	*pNode;
	int	 nType, nPlayType, nBackStart, nBackEnd, nTotalFrame, nTotalDir, nInterVal,nMapXpos,nMapYpos;
	char szBuffer[128];
	ZeroMemory(szBuffer,sizeof(szBuffer));
	// ������е��Ƿ�Ҫͣ�?
	memset(nFindFlag, 0, sizeof(nFindFlag));

	pNode = (KStateNode*)pNpcStateList->GetHead();

	while (pNode)
	{
		if (pNode->m_StateGraphics > 0)
		{
			for (i = 0; i < 36; ++i)
			{//������״̬�Ѿ�����
				if (pNode->m_StateGraphics == m_cStateSpr[i].m_nID)
					nFindFlag[i] = 1;
			}
		}
		pNode = (KStateNode*)pNode->GetNext();
	}

	for (i = 0; i < 36; i++)
	{//ɾ���� ״̬ID����ͬ�� ��Ϣ
		if (!nFindFlag[i] && m_cStateSpr[i].m_nID)
		{
			/*if (g_GameWorld)
				g_GameWorld->removespriteByIdx(m_SceneID_NPCIdx,m_cStateSpr[i].m_nID);*/
			
			m_cStateSpr[i].Release();
		}
	}

	pNode = (KStateNode*)pNpcStateList->GetHead();
	while (pNode)
	{
		if (pNode->m_StateGraphics <= 0)
			goto WHILE_END;               //����ڵ�Ϊ��?����һ�¸��Ա�
		// ����Ƿ��Ѿ�����?
		{
		  nFind = 0;
		  for (i = 0; i < 36; i++)
		  { 
			if (pNode->m_StateGraphics == m_cStateSpr[i].m_nID)   //ԭ���е�
			{//���ԭ�����ڵ�?�ͽ�����һ���Ա�
				nFind = 1;
				break;
			}
		  } 
		
		}

		if (nFind > 0)  //���ԭ���ģ��ͽ��в�����һ����?
			goto WHILE_END;
		{
	      szBuffer[0] = 0;
		  //��ȡ���SPRID������
		  pNpcResList->m_cStateTable.GetInfo(pNode->m_StateGraphics, szBuffer, &nType, &nPlayType, &nBackStart, &nBackEnd, &nTotalFrame, &nTotalDir, &nInterVal,&nMapXpos,&nMapYpos);
		} 
		if (!szBuffer[0])
			goto WHILE_END;
		if (nType < 0 || nType >= STATE_MAGIC_TYPE_NUM)  //��λ ͷ�� �ŵ� ����
			goto WHILE_END;                              //nType=STATE_MAGIC_HEAD;
		 {
		  for (i = nType * 12; i < nType * 12+12; i++)   //0 1 2
		  { 
			if (m_cStateSpr[i].m_nID == 0)
			{
				// ����µ�?
				m_cStateSpr[i].Release();
				m_cStateSpr[i].m_nID        = pNode->m_StateGraphics;   //״̬��ID
				m_cStateSpr[i].m_nType      = nType;
				m_cStateSpr[i].m_nPlayType  = nPlayType;
				m_cStateSpr[i].m_nBackStart = nBackStart;
				m_cStateSpr[i].m_nBackEnd   = nBackEnd;
				m_cStateSpr[i].m_SprContrul.SetSprFile(szBuffer, nTotalFrame, nTotalDir, nInterVal);
				break;
			}
		  } 
		}
WHILE_END:
		pNode = (KStateNode*)pNode->GetNext();
	}
}
//---------------------------------------------------------------------------
//	���ܣ�	�趨�Լ������˿ͻ���״̬��Ч
/*/---------------------------------------------------------------------------
void	KNpcRes::SetClientState(KList *pNpcStateList, KNpcResList *pNpcResList)
{
	if ( !pNpcStateList || !pNpcResList)
		return;
	
	int		i, nFind, nFindFlag[36];
	KStateNode	*pNode;
	int		nType, nPlayType, nBackStart, nBackEnd, nTotalFrame, nTotalDir, nInterVal,nMapXpos,nMapYpos;
	char	szBuffer[128];
	
	// ������е��Ƿ�Ҫͣ�?
	memset(nFindFlag, 0, sizeof(nFindFlag));
	
	pNode = (KStateNode*)pNpcStateList->GetHead();
	
	while (pNode)
	{
		if (pNode->m_StateGraphics > 0)
		{
			for (i = 0; i < 20; ++i)
			{//������״̬�Ѿ�����
				if (pNode->m_StateGraphics == m_ClientStateSpr[i].m_nID)
					nFindFlag[i] = 1;
			}
		}
		pNode = (KStateNode*)pNode->GetNext();
	}
	
	for (i = 0; i < 20; ++i)
	{//ɾ���� ״̬ID����ͬ�� ��Ϣ
		if (!nFindFlag[i] && m_ClientStateSpr[i].m_nID)  
			m_ClientStateSpr[i].Release();
	}
	
	pNode = (KStateNode*)pNpcStateList->GetHead();
	while (pNode)
	{
		if (pNode->m_StateGraphics <= 0)
			goto WHILE_END;               //����ڵ�Ϊ��?����һ�¸��Ա�
		// ����Ƿ��Ѿ�����?
		{
			nFind = 0;
			for (i = 0; i < 20; ++i)
			{ 
				if (pNode->m_StateGraphics == m_ClientStateSpr[i].m_nID)   //ԭ���е�
				{//���ԭ�����ڵ�?�ͽ�����һ���Ա�
					nFind = 1;
					break;
				}
			} 
		}
		if (nFind > 0)  //���ԭ���ģ��ͽ��в�����һ����?
			goto WHILE_END;
		{
			szBuffer[0] = 0;
			//��ȡ���SPRID������
			pNpcResList->m_cStateTable.GetInfo(pNode->m_StateGraphics, szBuffer, &nType, &nPlayType, &nBackStart, &nBackEnd, &nTotalFrame, &nTotalDir, &nInterVal,&nMapXpos,&nMapYpos);
		} 
		if (!szBuffer[0])
			goto WHILE_END;
		if (nType < 0 || nType >= STATE_MAGIC_TYPE_NUM)  //��λ ͷ�� �ŵ� ����
			goto WHILE_END;                              //nType=STATE_MAGIC_HEAD;
		{
			for (i = nType * 6; i < nType * 6+6; ++i)   //0 1 2
			{ 
				if (m_cStateSpr[i].m_nID == 0)
				{
					// ����µ�?
					m_ClientStateSpr[i].Release();
					m_ClientStateSpr[i].m_nID        = pNode->m_StateGraphics;   //״̬��ID
					m_ClientStateSpr[i].m_nType      = nType;
					m_ClientStateSpr[i].m_nPlayType  = nPlayType;
					m_ClientStateSpr[i].m_nBackStart = nBackStart;
					m_ClientStateSpr[i].m_nBackEnd   = nBackEnd;
					m_ClientStateSpr[i].m_SprContrul.SetSprFile(szBuffer, nTotalFrame, nTotalDir, nInterVal);
					break;
				}
			} 
		}
WHILE_END:
		pNode = (KStateNode*)pNode->GetNext();
	}
}
*/
//�趨�Զ�SPR (���������?
void KNpcRes::SetClientSpr(char *nSprPath,int nxLeft,int nyTop,int nzPos,int i,char *ncPart,int nSprIdx)
{
	   /*sprintf(uSprInfo[i].nSprPath,nSprPath);
	   sprintf(uSprInfo[i].ncPart,ncPart);
	   uSprInfo[i].nXops  = nxLeft;
	   uSprInfo[i].nYops  = nyTop;
	   uSprInfo[i].nZops  = nzPos;
	   uSprInfo[i].nStateidx =nSprIdx; */

}

//---------------------------------------------------------------------------
//	���ܣ�	�趨�����ֻ����һ�������spr�ļ�
//---------------------------------------------------------------------------
void	KNpcRes::SetSpecialSpr(char *lpszSprName,int m_converType)
{
	if  (!g_GameWorld || !lpszSprName) return;
	KImageParam	sImage;
	m_ImageStore.GetImageParam(lpszSprName,ISI_T_SPR,&sImage,m_converType);

	if (sImage.nInterval <= 0)
		sImage.nInterval = 100;
	if (sImage.nInterval > 1000)
		sImage.nInterval = 1000;
	if (sImage.nNumFramesGroup <= 0)
		sImage.nNumFramesGroup = 1;
	if (sImage.nNumFrames < sImage.nNumFramesGroup)
		sImage.nNumFrames = sImage.nNumFramesGroup;
	m_cSpecialSpr.SetSprFile(lpszSprName, sImage.nNumFrames, sImage.nNumFramesGroup, (sImage.nNumFrames / sImage.nNumFramesGroup) * sImage.nInterval / 50);
	
}


void	KNpcRes::SetFrameSpr(char *lpszSprName, int nX, int nY, int nHeight,int mInterval, int m_converType)
{
	KImageParam	sImage;
	m_ImageStore.GetImageParam(lpszSprName, ISI_T_SPR, &sImage,0);
	if (sImage.nInterval <= 0)
		sImage.nInterval = mInterval;

	if (sImage.nInterval > 1000)
		sImage.nInterval = mInterval;

	if (sImage.nNumFramesGroup <= 0)
		sImage.nNumFramesGroup = 1;
	if (sImage.nNumFrames < sImage.nNumFramesGroup)
		sImage.nNumFrames = sImage.nNumFramesGroup;

	m_cFrameSpr.m_nXpos = nX;
	m_cFrameSpr.m_nYpos = nY;
	m_cFrameSpr.m_nCgYpos=nHeight;

	m_cFrameSpr.SetSprFile(lpszSprName, sImage.nNumFrames, sImage.nNumFramesGroup, (sImage.nNumFrames / sImage.nNumFramesGroup) * sImage.nInterval / 50);
	
}
//---------------------------------------------------------------------------
//	���ܣ�set menu state spr //���?��״̬ ���� ˯�� ���?��
//---------------------------------------------------------------------------
void	KNpcRes::SetMenuStateSpr(int nMenuState,int m_converType)
{
	if (nMenuState < PLAYER_MENU_STATE_NORMAL || nMenuState >= PLAYER_MENU_STATE_NUM)
	{
		this->m_cMenuStateSpr.Release();
		return;
	}
	char	szName[80];
	g_NpcResList.m_cMenuState.GetStateSpr(nMenuState, szName);
	if (szName[0])
	{
		KImageParam	sImage;
	    m_ImageStore.GetImageParam(szName,ISI_T_SPR,&sImage, TYPE_CONVER_ALL);
		if (sImage.nInterval <= 0)
			sImage.nInterval = 100;
		if (sImage.nInterval > 1000)
			sImage.nInterval = 1000;
		if (sImage.nNumFramesGroup <= 0)
			sImage.nNumFramesGroup = 1;
		if (sImage.nNumFrames < sImage.nNumFramesGroup)
			sImage.nNumFrames = sImage.nNumFramesGroup;
		m_cMenuStateSpr.SetSprFile(szName, sImage.nNumFrames, sImage.nNumFramesGroup, (sImage.nNumFrames / sImage.nNumFramesGroup) * sImage.nInterval / 50);
	}
	else
	{
		this->m_cMenuStateSpr.Release();
	}
}

void	KNpcRes::clearBlur()
{
	m_cNpcBlur.clearBlur();
}
//---------------------------------------------------------------------------
//	���ܣ�	��Ӱ�򿪹ر�
//	������	bBlur	if == TRUE  ��  if == FLASE  �ر�
//---------------------------------------------------------------------------
void	KNpcRes::SetBlur(BOOL bBlur)
{
	if (m_nBlurState == bBlur) 
		return;

	m_nBlurState = bBlur;

	if (bBlur)
		m_cNpcBlur.AddObj();
	else
	{
	//	m_cNpcBlur.clearBlur();
		m_cNpcBlur.RemoveObj();
	}
}
//12x luot duong mon
void KNpcRes::CreateBlur(int nNpcIdx, int nRange, int nDir)
{
	if(nNpcIdx <= 0 || nRange <= 0)
		return;
	
//	m_cNpcBlur.ChangeAlpha();
//	m_cNpcBlur.ClearCurNo();
	
	int	nSin = g_DirSin(nDir, 64);
	int	nCos = g_DirCos(nDir, 64);

	int nNo, i, j, nBlurRange = 50, nBlurNum = nRange / nBlurRange;
	if(nBlurNum > MAX_BLUR_FRAME)
	{
		nBlurRange += (nBlurNum - MAX_BLUR_FRAME) * nBlurRange / MAX_BLUR_FRAME;
		nBlurNum = MAX_BLUR_FRAME;
	}
	for (nNo = 0; nNo < nBlurNum +1; nNo++)
	{
		int		nScreenX = m_nXpos + ((nCos * nNo * nBlurRange) >> 10);
		int		nScreenY = m_nYpos + ((nSin * nNo * nBlurRange) >> 10);
		int		nScreenZ = m_nZpos;
	
		for (i = 0, j = 0; i < MAX_PART; ++i)
		{
			if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
			{
				m_cNpcBlur.SetFile(j, m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_szName, m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_dwNameID, m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_nCurFrame, nScreenX, nScreenY, nScreenZ, START_BLUR_ALPHA + nNo * BLUR_ALPHA_CHANGE);
				j++;
			}
		}
		m_cNpcBlur.SetMapPos(m_nXpos, m_nYpos, m_nZpos, nNpcIdx);
		m_cNpcBlur.SetNextNo();
	}
}





//---------------------------------------------------------------------------
//	���ܣ�	��õ�ǰ��������Ч�ļ���?
//---------------------------------------------------------------------------
void	KNpcRes::GetSoundName()
{
	if (m_pcResNode)
		m_pcResNode->GetActionSoundName(this->m_nAction, this->m_szSoundName);
}

//---------------------------------------------------------------------------
//	���ܣ�	���ŵ�ǰ��������Ч
//---------------------------------------------------------------------------
void	KNpcRes::PlaySound(int nX, int nY)
{
	if (!m_szSoundName[0])
		return;

	//int		nCenterX = 0, nCenterY = 0, nCenterZ = 0;

    if (_openSound && __pSound && !m_SDcardDirPath.empty())
	{
//		std::string tempPath =m_SDcardDirPath;
//		size_t pos =0;// tempPath.find_last_of("\\");
//#ifdef WIN32
//		pos = tempPath.find_last_of("\\");	
//#else
//		pos = tempPath.find_last_of("/");  
//#endif
//		tempPath = tempPath.substr(0, pos);
		g_StrCopy(m_SDcardDirPathNoLine,m_szSoundName, TYPE_CONVER_ALL);
		//ccMessageBox_new(tempPath.c_str(),m_szSoundName);
		char nTemp[256];
		ZeroMemory(nTemp,sizeof(nTemp));
#ifdef WIN32
		t_sprintf(nTemp,"%s%s",m_SDcardDirPathNoLine.c_str(),m_szSoundName);
#else
		char nTempNama[80];
		t_sprintf(nTempNama, "%s", m_szSoundName);
		__replaceNmae(nTempNama);
		t_sprintf(nTemp,"%s%s",m_SDcardDirPathNoLine.c_str(),nTempNama);
#endif
		if (__sound_model==SOUND_MODEL_NOR)
		{
	       __pSound->playEffect(nTemp,false);
		   	CCLOG("KNpcRes: playEffect %s", nTemp);
		}
		else
		{
		   CCLOG("KNpcRes: MyPlaySound %s", nTemp);
		   SoundManager::GetInstance()->MyPlaySound(m_szSoundName);
		}
	}
}

int	KNpcRes::GetSndVolume(int nVol)
{
//	return (10000 + nVol) * Option.GetSndVolume() / 100 - 10000;
	if ( __pSound)
	 __pSound->getBackgroundMusicVolume();
	else
	   return 0;
}

void	KNpcRes::StopSound()
{
	/*m_pSoundNode = (KCacheNode*)g_SoundCache.GetNode(m_szSoundName, (KCacheNode*)m_pSoundNode);
	m_pWave = (KWavSound*)m_pSoundNode->m_lpData;
	if (m_pWave)
	{
		m_pWave->Stop();
	}*/
	if (!m_szSoundName[0])
		return;

	if (__pSound && !m_SDcardDirPath.empty())
	{
		char nTemp[256];
		ZeroMemory(nTemp,sizeof(nTemp));
//		std::string tempPath =m_SDcardDirPath;
//		size_t pos;// = tempPath.find_last_of("\\");
//#ifdef WIN32
//		pos = tempPath.find_last_of("\\");	
//#else
//		pos = tempPath.find_last_of("/");
//#endif
//		tempPath = tempPath.substr(0, pos);
#ifdef WIN32
		t_sprintf(nTemp,"%s%s",m_SDcardDirPathNoLine.c_str(),m_szSoundName);
#else
		char nTempNama[80];
		t_sprintf(nTempNama, "%s", m_szSoundName);
		__replaceNmae(nTempNama);
		t_sprintf(nTemp,"%s%s",m_SDcardDirPathNoLine.c_str(),nTempNama);
#endif
		unsigned int nRet = _ccHash(nTemp);
		__pSound->stopEffect(nRet);
		__pSound->unloadEffect(nTemp);
	}

}
//---------------------------------------------------------------------------
//	���ܣ��趨ͷ��״̬
//---------------------------------------------------------------------------
void	KNpcRes::SetMenuState(int nState, char *lpszSentence, int nSentenceLength)
{
	if (nState < PLAYER_MENU_STATE_NORMAL || nState >= PLAYER_MENU_STATE_NUM)
	{ 
		return;
	}

	if (nState != m_nMenuState)
	{
		m_nBackMenuState = m_nMenuState;
		//strcpy(m_szBackSentence, m_szSentence);
		m_nMenuState = nState;
	}

	if (nSentenceLength > 0 && lpszSentence)
	{
		if (nSentenceLength >= MAX_SENTENCE_LENGTH)
			nSentenceLength = MAX_SENTENCE_LENGTH - 1;
		//memcpy(m_szSentence, lpszSentence, nSentenceLength);
		//m_szSentence[nSentenceLength] = 0;
	}
	else
	{
		//m_szSentence[0] = 0;
	}

	if (!m_nSleepState)
		SetMenuStateSpr(m_nMenuState);
}

//---------------------------------------------------------------------------
//	���ܣ����ͷ��״�?
//---------------------------------------------------------------------------
int		KNpcRes::GetMenuState()
{
	if (m_nSleepState)
		return m_nSleepState; 
	return this->m_nMenuState;
}

//---------------------------------------------------------------------------
//	���ܣ��趨˯��״̬
//---------------------------------------------------------------------------
void	KNpcRes::SetSleepState(BOOL bFlag)
{
	if (bFlag)
	{
		m_nSleepState = PLAYER_MENU_STATE_IDLE;
		SetMenuStateSpr(m_nSleepState);
	}
	else
	{
		m_nSleepState = 0;
		if (m_nMenuState)
		{
			SetMenuStateSpr(m_nMenuState);
		}
		else
		{
			SetMenuStateSpr(PLAYER_MENU_STATE_NORMAL);
		}
	}
}

//---------------------------------------------------------------------------
//	���ܣ����˯��״�?
//---------------------------------------------------------------------------
BOOL	KNpcRes::GetSleepState()
{
	return (m_nSleepState ? 1 : 0);
}

//---------------------------------------------------------------------------
//	���ܣ�����npc�ı߿�(3Dģʽ�и�Ϊ����)
//---------------------------------------------------------------------------
void	KNpcRes::DrawBorder()
{
	if (!m_pcResNode)
		return;

	int		i, nPos = 0;

	for (i = 0; i < MAX_PART; ++i)
	{
		if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
		{
			strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_szName);
			m_cDrawFile[nPos].uImage = m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_dwNameID;
			m_cDrawFile[nPos].nFrame = m_cNpcImage[emNPCRES_PART_LAYER_BASE][m_nSortTable[i]].m_nCurFrame;
			m_cDrawFile[nPos].oPosition.nX = m_nXpos;
			m_cDrawFile[nPos].oPosition.nY = m_nYpos;
			m_cDrawFile[nPos].oPosition.nZ = m_nZpos;
			m_cDrawFile[nPos].bRenderStyle = IMAGE_RENDER_STYLE_BORDER;//IMAGE_RENDER_STYLE_ALPHA;//IMAGE_RENDER_STYLE_ALPHA_COLOR_ADJUST;//IMAGE_RENDER_STYLE_BORDER;  //��߻�?
			nPos++;
		}
	}

	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, FALSE, 0, 0, TYPE_CONVER_ALL);
//	g_pRepresent->DrawPrimitives(nPos, m_cDrawFile, RU_T_IMAGE, FALSE);

	for (i = 0; i < nPos; ++i)
		m_cDrawFile[i].bRenderStyle = IMAGE_RENDER_STYLE_ALPHA;//
	nPos = 0;
}

//��ָ���߶Ȼ���ͷ��״̬
int	KNpcRes::DrawMenuState(int nHeightOffset,int nNpcIndex)
{
	int	nScreenX = m_nXpos, nScreenY = m_nYpos, nScreenZ = 0;

	/*if (!m_pcResNode)
	{
		if (g_GameWorld)
			g_GameWorld->removeMenuByIdx(nNpcIndex,0);
		return nHeightOffset;
	}*/
	
	// ͷ��״̬��Ч
	/*int i;
	for ( i = 0; i <12; ++i)
	{
		if (m_cStateSpr[i].m_nID)
		{
			return nHeightOffset;	//��ͷ����Чʱ�����ƽ��׵�״̬
		}	
	}*/
	int nPos = 0, h=0;
	if (Npc[nNpcIndex].m_AutoplayId)
		h = nHeightOffset+65;
	else
		h = nHeightOffset+45;

	if (Npc[nNpcIndex].m_isGm)
		h += 20;

	if (m_cMenuStateSpr.m_szName[0])
	{
		m_cMenuStateSpr.GetNextFrame();
		strcpy(m_cDrawFile[nPos].szImage, m_cMenuStateSpr.m_szName);
		m_cDrawFile[nPos].uImage = m_cMenuStateSpr.m_dwNameID;
		m_cDrawFile[nPos].nFrame = m_cMenuStateSpr.m_nCurFrame;
		m_cDrawFile[nPos].oPosition.nX = nScreenX;
		m_cDrawFile[nPos].oPosition.nY = nScreenY;
		m_cDrawFile[nPos].oPosition.nZ = nScreenZ + h;
		nPos++;
		//ccMessageBox_new(m_cMenuStateSpr.m_szName,"TEST");
		//if (g_GameWorld)
		//	g_GameWorld->DrawPrimitives_MenuState(nNpcIndex,0,0,m_cDrawFile,RU_T_IMAGE,0,0,false);
	}
	if (g_GameWorld)
    	g_GameWorld->getIniDataForGame(nPos, m_cDrawFile,RU_T_IMAGE, false,0,0, TYPE_CONVER_ALL);
	
	return nHeightOffset;
}

//---------------------------------------------------------------------------
//	���ܣ�����֡��ת�����߼�����(0 - 63)   //m_nPifengType
//---------------------------------------------------------------------------
int		KNpcRes::GetNormalNpcStandDir(int nFrame)
{
	if (!m_pcResNode)
		return 0;

	int nTotalFrames = m_pcResNode->GetTotalFrames(NORMAL_NPC_PART_NO, cdo_stand, m_nHelmType,16);
	if (nTotalFrames <= 0)
		return 0;

	nFrame %= nTotalFrames;

	return (MAX_NPC_DIR * nFrame) / nTotalFrames;
}


//---------------------------------------------------------------------------
//	���ܣ�	���캯��
//---------------------------------------------------------------------------
KStateSpr::KStateSpr()
{
	Release();
}

//---------------------------------------------------------------------------
//	���ܣ�	��գ���ʼ��?
//---------------------------------------------------------------------------
void	KStateSpr::Release()
{
	m_nID = 0;
	m_nType = 0;
	m_nPlayType = 0;
	m_nBackStart = 0;
	m_nBackEnd = 0;
	m_SprContrul.Release();
}

//---------------------------------------------------------------------------
//	���ܣ�	���캯��		 ---��Ӱ����
//---------------------------------------------------------------------------
KNpcBlur::KNpcBlur()
{
	m_nActive = 0;
	m_nCurNo = 0;
	m_dwInterval = 3;
	m_dwTimer = 0;
}

//---------------------------------------------------------------------------
//	���ܣ�	��������
//---------------------------------------------------------------------------
KNpcBlur::~KNpcBlur()
{
    //Remove();
}


//---------------------------------------------------------------------------
//	���ܣ�	��ǰ���ָ��ָ����һ��?�ܹ�7����ָ��ѭ��)
//---------------------------------------------------------------------------
void	KNpcBlur::SetNextNo()
{
	m_nCurNo++;
	if (m_nCurNo >= MAX_BLUR_FRAME)
		m_nCurNo = 0;
}

void	KNpcBlur::clearBlur()
{
	int i, j;
	for (i = 0; i < MAX_BLUR_FRAME; ++i)
	{
		for (j = 0; j < MAX_PART; ++j)
		{
			m_Blur[i][j].Color.Color_b.a = 0;		
		}
	}

	Remove();
}
//---------------------------------------------------------------------------
//	���ܣ�	�ı�alpha��
//---------------------------------------------------------------------------
void	KNpcBlur::ChangeAlpha()
{

	if (m_nActive == 0)
		return;

	int		i, j;
	int		nScreenX, nScreenY, nScreenZ;
	for (i = 0; i < MAX_BLUR_FRAME; ++i)
	{
		nScreenX = m_nMapXpos[i];
		nScreenY = m_nMapYpos[i];
		nScreenZ = m_nMapZpos[i];

		for (j = 0; j < MAX_PART; ++j)
		{
			if (m_Blur[i][j].Color.Color_b.a)
			{
				m_Blur[i][j].oPosition.nX = nScreenX;
				m_Blur[i][j].oPosition.nY = nScreenY;
				m_Blur[i][j].oPosition.nZ = nScreenZ;
			}
		}
	}
	m_dwTimer++;
	if (m_dwTimer < m_dwInterval)
		return;
	m_dwTimer = 0;

	m_nActive = 0;
	for (i = 0; i < MAX_BLUR_FRAME; ++i)
	{
		//for (j = 0; j < MAX_PART; ++j)
		for (j = 0; j < MAX_PART; ++j)
		{
			if (m_Blur[i][j].Color.Color_b.a)
			{
				if (m_Blur[i][j].Color.Color_b.a > BLUR_ALPHA_CHANGE)
					m_Blur[i][j].Color.Color_b.a -= BLUR_ALPHA_CHANGE;
				else
					m_Blur[i][j].Color.Color_b.a = 0;

				m_nActive = 1;
			}
		}
	}

	if (m_nActive == 0)
		Remove();
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void	KNpcBlur::ClearCurNo()
{
	for (int i = 0; i < MAX_PART; ++i)
	{
		m_Blur[m_nCurNo][i].Color.Color_b.a = 0;
	}
}

//---------------------------------------------------------------------------
//	���ܣ�	�趨��ǰĳһ�������?
//---------------------------------------------------------------------------
void	KNpcBlur::SetFile(int nNo, char *lpszFileName, int nSprID, int nFrameNo, int nXpos, int nYpos, int nZpos, int nBlurAlpha)
{
	CCLOG("SetFile(int nNo, char *lpszFileName, int nSprID, int");
	if (nNo < 0 || nNo >= MAX_PART)
		return;
	if (!lpszFileName)
		return;
	strcpy(m_Blur[m_nCurNo][nNo].szImage,lpszFileName);
	m_Blur[m_nCurNo][nNo].uImage = nSprID;
	m_Blur[m_nCurNo][nNo].nFrame = nFrameNo;
	m_Blur[m_nCurNo][nNo].oPosition.nX = nXpos;
	m_Blur[m_nCurNo][nNo].oPosition.nY = nYpos;
	m_Blur[m_nCurNo][nNo].oPosition.nZ = nZpos;
	m_Blur[m_nCurNo][nNo].Color.Color_b.a = nBlurAlpha;
	m_nActive = 1;
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
void	KNpcBlur::Draw(int nIdx)
{
	if (m_nActive == 0)
		return;

	if (g_GameWorld)
		g_GameWorld->getIniDataForGame(MAX_PART, m_Blur[nIdx], RU_T_IMAGE, FALSE,0,0,0,0,IMAGE_RENDER_STYLE_ALPHA_COLOR_3D);
}

//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
BOOL	KNpcBlur::NowGetBlur()
{
	if (m_dwTimer == 0)
		return TRUE;
	return FALSE;
}

BOOL	KNpcBlur::Init()
{
	for (int i = 0; i < MAX_BLUR_FRAME; ++i)
	{
		for (int j = 0; j < MAX_PART; ++j)
		{
			m_Blur[i][j].nType = ISI_T_SPR;
			m_Blur[i][j].uImage = 0;

			m_Blur[i][j].bRenderStyle = IMAGE_RENDER_STYLE_ALPHA_COLOR_3D;

			m_Blur[i][j].nISPosition = IMAGE_IS_POSITION_INIT;
			m_Blur[i][j].bRenderFlag = RUIMAGE_RENDER_FLAG_REF_SPOT;
		}
	}
	return TRUE;
}

//linux��,����Ⱦ�߳������ڲ����ã�����ȡ������ ���� ������������(ͬһ�߳���)
void	KNpcBlur::SetMapPos(int x, int y, int z, int nNpcIdx)
{
	m_nMapXpos[m_nCurNo] = x;
	m_nMapYpos[m_nCurNo] = y;
	m_nMapZpos[m_nCurNo] = z;
	m_SceneIDNpcIdx[m_nCurNo] = nNpcIdx;
	//��׿ �� ��������
	g_ScenePlace.MoveObject(CGOG_NPC_BLUR_DETAIL(m_nCurNo), nNpcIdx, x, y, z, m_SceneID[m_nCurNo], IPOT_RL_OBJECT,false);
}
//linux��,����Ⱦ�߳������ڲ����ã���Ҫȡ������ ���� ������������(ͬһ�߳���)
void	KNpcBlur::Remove()
{
	for (int i = 0; i < MAX_BLUR_FRAME; ++i)
	{
		if (m_SceneID[i])
		{
			g_ScenePlace.RemoveObject(CGOG_NPC_BLUR_DETAIL(i), m_SceneIDNpcIdx[i], m_SceneID[i],false);
			m_SceneIDNpcIdx[i] = 0;
			m_SceneID[i] = 0;
		}
	}
}

void	KNpcBlur::AddObj()
{
}

void	KNpcBlur::RemoveObj()
{

}