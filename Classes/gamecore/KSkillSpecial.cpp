/*******************************************************************************
// FileName			:	KSkillSpecial.cpp
// FileAuthor		:	RomanDou
// FileCreateDate	:	2002-9-23 21:12:12
// FileDescription	:	
// Revision Count	:	
*******************************************************************************/
#include "KCore.h"
#include "../engine/KEngine.h"
#include "KNpc.h"
#include "KSkillSpecial.h"
#include "KSubWorld.h"
#include "ImgRef.h"

extern KImageStore2 m_ImageStore;

KList SpecialMovieList;

KSkillSpecial::KSkillSpecial()
{
	m_nPX = m_nPY = m_nPZ = 0;
	m_nNpcIndex = m_dwMatchID = 0;
	m_pSndNode = NULL;
	m_RUImage.szImage[0] = 0;
	m_RUImage.uImage = 0;
	m_RUImage.nType = ISI_T_SPR;
	m_RUImage.Color.Color_b.a = 255;
	m_RUImage.bRenderStyle = IMAGE_RENDER_STYLE_ALPHA;
	m_RUImage.nISPosition = IMAGE_IS_POSITION_INIT;
	m_RUImage.bRenderFlag = RUIMAGE_RENDER_FLAG_REF_SPOT;
	m_cFrameSpr.Release();
	
#ifdef TOOLVERSION
	m_pSprNode = NULL;
#endif
};

BOOL KSkillSpecial::Init()
{
	//m_RUImage.szImage[0] = 0;
	ZeroMemory(m_RUImage.szImage,sizeof(m_RUImage.szImage));
	m_RUImage.uImage = 0;
	m_cFrameSpr.Release();
	return TRUE;//Question Will Del
}


void	KSkillSpecial::SetFrameSpr(char *lpszSprName, int nX, int nY, int nHeight, int mInterval, int m_converType)
{
	KImageParam	sImage;
	m_ImageStore.GetImageParam(lpszSprName, ISI_T_SPR, &sImage, 0);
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
	m_cFrameSpr.m_nCgYpos = nHeight;

	m_cFrameSpr.SetSprFile(lpszSprName, sImage.nNumFrames, sImage.nNumFramesGroup, (sImage.nNumFrames / sImage.nNumFramesGroup) * sImage.nInterval / 50);

}


//创建碰撞效果
void KSkillSpecial::DrawC(DWORD nCurLifeFrame)
{

	//if (nCurLifeFrame > m_nEndTime) return;
	
	//if (!m_RUImage.szImage[0])
	//{
	//	//strcpy(m_RUImage.szImage, m_pMissleRes->AnimFileName);
	//	t_sprintf(m_RUImage.szImage,"%s", m_pMissleRes->AnimFileName);
	//}

	if (m_cFrameSpr.GetNextFrame(FALSE))
	{
		if (m_cFrameSpr.CheckEnd())
			m_cFrameSpr.Release();
	}

	if (m_cFrameSpr.m_szName[0])
	{
	//	strcpy(m_cDrawFile[nPos].szImage, m_cFrameSpr.m_szName);
		t_sprintf(m_RUImage.szImage, "%s", m_cFrameSpr.m_szName);
		m_RUImage.uImage            = m_cFrameSpr.m_dwNameID;
		m_RUImage.nFrame            = m_cFrameSpr.m_nCurFrame;
		if (m_nNpcIndex > 0 && m_nNpcIndex < MAX_NPC && Npc[m_nNpcIndex].IsMatch(m_dwMatchID))
		{
			int nSrcX = 0;
			int nSrcY = 0;
			SubWorld[0].NewMap2Mps(Npc[m_nNpcIndex].m_RegionIndex, Npc[m_nNpcIndex].m_MapX, Npc[m_nNpcIndex].m_MapY, Npc[m_nNpcIndex].m_OffX, Npc[m_nNpcIndex].m_OffY, &nSrcX, &nSrcY);
			m_RUImage.oPosition.nX = m_nPX = nSrcX;
			m_RUImage.oPosition.nY = m_nPY = nSrcY + 1;
			m_RUImage.oPosition.nZ = Npc[m_nNpcIndex].m_MapZ;
		}
		else
		{
			m_RUImage.oPosition.nX = m_nPX;
			m_RUImage.oPosition.nY = m_nPY;
			m_RUImage.oPosition.nZ = m_nPZ;
		}
		if (g_GameWorld)
			g_GameWorld->getIniDataForGame(1, &m_RUImage, RU_T_IMAGE, 0, 0, 0, TYPE_CONVER_ALL,0);
		//SubWorld[0].NewMap2Mps(Npc[nNpcIdx].m_RegionIndex, Npc[nNpcIdx].m_MapX, Npc[nNpcIdx].m_MapY, Npc[nNpcIdx].m_OffX, Npc[nNpcIdx].m_OffY, &m_cDrawFile[nPos].oPosition.nX, &m_cDrawFile[nPos].oPosition.nY);
	}

	
	//g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu, 0, 0, TYPE_CONVER_ALL);

	//if (m_nNpcIndex > 0 && m_nNpcIndex<MAX_NPC && Npc[m_nNpcIndex].IsMatch(m_dwMatchID))
	//{
	//	int nSrcX = 0;
	//	int nSrcY = 0;
	//	SubWorld[0].NewMap2Mps(Npc[m_nNpcIndex].m_RegionIndex, Npc[m_nNpcIndex].m_MapX,  Npc[m_nNpcIndex].m_MapY,Npc[m_nNpcIndex].m_OffX, Npc[m_nNpcIndex].m_OffY, &nSrcX, &nSrcY);
	//	m_RUImage.oPosition.nX = m_nPX = nSrcX;
	//	m_RUImage.oPosition.nY = m_nPY = nSrcY + 1;
	//	m_RUImage.oPosition.nZ = Npc[m_nNpcIndex].m_MapZ;
	//}
	//else
	//{
	//	m_RUImage.oPosition.nX =	m_nPX;
	//	m_RUImage.oPosition.nY =	m_nPY;
	//	m_RUImage.oPosition.nZ =	m_nPZ;
	//}
	//
	//if (m_pMissleRes->nInterval > 0 && m_pMissleRes->nDir!=0)
	//{
	//	int	 nImageDir = (m_nCurDir / (64 / m_pMissleRes->nDir));
	//	int nImageDir1 = (m_nCurDir % (64 / m_pMissleRes->nDir));
	//	if (nImageDir1 >= 32 / m_pMissleRes->nDir) 	nImageDir++;
	//	if (nImageDir >= m_pMissleRes->nDir)		nImageDir = 0;

	//	m_RUImage.nFrame = (nCurLifeFrame - m_nBeginTime) / m_pMissleRes->nInterval + nImageDir * m_pMissleRes->nTotalFrame / m_pMissleRes->nDir;
	//	if (g_GameWorld)  //m_nNpcIndex 被碰撞的　ＮＰＣ索引
	//		g_GameWorld->getIniDataForGame(1, &m_RUImage, RU_T_IMAGE, 0,0,0, TYPE_CONVER_ALL);
	//	   // g_GameWorld->DrawSpecial_miss(m_nMissleId,m_eStatus,m_nNpcIndex,m_dwMatchID,1,&m_RUImage,false,0,0,0, TYPE_CONVER_COUNT);
	//}


	return;
	
}

void KSkillSpecial::SetAnimation(char * szFile, unsigned int uImage)
{
	if (szFile)	strcpy(m_RUImage.szImage, szFile);
	m_RUImage.uImage = uImage;
}

void KSkillSpecial::Remove()
{
	//m_pMissleRes->AnimFileName
	//if (g_GameWorld)  //m_nNpcIndex 被碰撞的　ＮＰＣ索引
 //    	g_GameWorld->DrawSpecial_miss(m_nMissleId,m_eStatus,m_nNpcIndex,m_dwMatchID,1,NULL,true,0,0,0, TYPE_CONVER_ALL);

/*	if (!g_pGraphics)
return;
if (m_pObj)
{
//	::RemoveMissle(g_pGraphics, m_pObj);
RELEASE(m_pObj);
}
	*/	
}
