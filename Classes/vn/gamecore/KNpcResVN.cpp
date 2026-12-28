//
// Created by FongKieu on 1/4/2022.
//
#include "gamecore/KCore.h"
//#include "KSprite.h"
#include "gamecore/KNpc.h"
#include "gamecore/KPlayer.h"

#include "gamecore/KNpcResList.h"
#include "KNpcResVN.h"


void	KNpcResVN::Draw(int nNpcIdx, int nDir, int nAllFrame, int nCurFrame, BOOL bInMenu)
{

    int		i, nGetFrame = 1, nGetDir = 1, nFirst, nPos;
    int		nCurFrameNo = 0, nCurDirNo = 0;
    int		nScreenX = m_nXpos, nScreenY = m_nYpos, nScreenZ = m_nZpos;

    if (nDir < 0 || nAllFrame < 0 || nCurFrame < 0)
        return;

    if (!m_pcResNode || !g_GameWorld)
        return;

    // 锟解部锟斤拷锟狡伙拷帧
    //CCLOGERROR("FongKieu Test: nAllFrame = %d", nAllFrame);
    if (nAllFrame > 0)
    {
        // 锟斤拷锟斤拷锟斤拷影锟斤拷前帧
        nGetDir = this->m_cNpcShadow.m_nTotalDir;
        if (nGetDir <= 0)
            nGetDir = 1;
        nCurDirNo = (nDir + (32 / nGetDir)) / (64 / nGetDir);
        if (nCurDirNo >= nGetDir)
            nCurDirNo -= nGetDir;
        nGetFrame = this->m_cNpcShadow.m_nTotalFrame;
        nCurFrameNo = nCurDirNo * (nGetFrame / nGetDir) + (nGetFrame / nGetDir) * nCurFrame / nAllFrame;
        this->m_cNpcShadow.SetCurFrame(nCurFrameNo);

        // 锟斤拷锟斤拷锟斤拷锟斤拷
        nFirst = 0;
        // 锟揭碉拷锟斤拷锟斤拷锟侥碉拷前锟斤拷
        // 锟揭碉拷锟斤拷锟斤拷锟侥碉拷前锟斤拷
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
                    if (nFirst == 0)   //每一锟轿达拷循锟斤拷
                    {//某锟斤拷锟斤拷锟斤拷目锟绞贾★拷锟?
                        nGetDir = m_cNpcImage[nPartLayer][i].m_nTotalDir;	//锟杰凤拷锟斤拷

                        if (nGetDir <= 0)
                            nGetDir = 1;

                        nCurDirNo = (nDir + (32/nGetDir))/(64/nGetDir);

                        if (nCurDirNo >= nGetDir)
                            nCurDirNo -= nGetDir;

                        nGetFrame = m_cNpcImage[nPartLayer][i].m_nTotalFrame; //锟斤拷帧锟斤拷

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
                if (nFirst == 0)   //每一锟轿达拷循锟斤拷
                {//某锟斤拷锟斤拷锟斤拷目锟绞贾★拷锟?
                    nGetDir = m_cNpcImage[i].m_nTotalDir;	//锟杰凤拷锟斤拷

                    if (nGetDir <= 0)
                        nGetDir = 1;

                    nCurDirNo = (nDir + (32/nGetDir))/(64/nGetDir);

                    if (nCurDirNo >= nGetDir)
                        nCurDirNo -= nGetDir;

                    nGetFrame = m_cNpcImage[i].m_nTotalFrame; //锟斤拷帧锟斤拷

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
        // 锟斤拷锟斤拷锟斤拷影锟斤拷前帧
        if (m_cNpcShadow.SetCurDir64(nDir))
            m_cNpcShadow.GetNextFrame();
        // 锟斤拷锟斤拷锟斤拷锟斤拷
        for (i = 0; i < MAX_PART; i++)
        {//锟斤拷锟斤拷一帧锟斤拷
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
    // 状态锟斤拷效锟斤拷帧(同时锟斤拷示锟斤拷锟?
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
	int nCurFrame2 = 0;
	nCurFrame2 = nCurFrame;
    if (nCurFrame2 < nAllFrame / 4)
    {//Nhac game
        //this->GetSoundName();
        //this->PlaySound(this->m_nXpos, this->m_nYpos);
		//CCLOG("KNpcResVN: nCurFrame %d nAllFrame %d", nCurFrame, nAllFrame);
    }

    // 锟矫碉拷锟斤拷锟斤拷锟斤拷锟斤拷顺锟斤拷	锟斤拷前锟斤拷锟斤拷  锟斤拷前帧锟斤拷锟斤拷锟斤拷 锟斤拷
    if (!m_pcResNode->GetnSort(m_nAction,nCurDirNo,nCurFrameNo,m_nSortTable,MAX_PART))
        return;

// ---------------------------------- 锟斤拷锟斤拷锟斤拷锟斤拷斜锟?-------------------------------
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

                int nHeightOff = 70;  //默锟斤拷偏锟斤拷锟斤拷锟街的撅拷锟斤拷
                if (m_nDoing == cdo_sit)
                {
                    if (!Npc[nNpcIdx].m_MaskType)//锟斤拷锟斤拷锟斤拷吒叨锟?
                        nHeightOff -= 20;
                }
                if (m_bRideHorse && !Npc[nNpcIdx].m_MaskType)//锟斤拷锟斤拷没锟斤拷吒叨锟?
                    nHeightOff += 28;
                if (Npc[nNpcIdx].TongName[0])
                {
                    if  (!Npc[nNpcIdx].m_bIsHideTong)
                        nHeightOff += 28;
                }
                if (Npc[nNpcIdx].m_MaskType)                 //锟斤拷锟斤拷锟斤拷吒叨锟?
                    nHeightOff += 20;
                m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
                g_GameWorld->DrawPrimitives_State(nNpcIdx,m_cStateSpr[i].m_nID,nPos,m_cDrawFile,STATE_PART_HEAD,STATE_PART_HEAD,0,bInMenu);
                nPos++;
        }
    }
    */
    nPos = 0;
    //return;
    //头锟斤拷状态锟斤拷效
    //for ( i = 0; i < 12;i++)
    // 头顶特效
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
            int nHeightOff = 70;  //默锟斤拷偏锟斤拷锟斤拷锟街的撅拷锟斤拷
            if (m_nDoing == cdo_sit)
            {
                if (!Npc[nNpcIdx].m_MaskType && !nIsShowSamePlayer)//锟斤拷锟斤拷锟斤拷吒叨锟?
                    nHeightOff -= 20;
            }

            if (m_bRideHorse && !Npc[nNpcIdx].m_MaskType && !nIsShowSamePlayer)//锟斤拷锟斤拷没锟斤拷吒叨锟?
                nHeightOff += 28;

            if (Npc[nNpcIdx].TongName[0])
            {
                if  (!Npc[nNpcIdx].m_bIsHideTong)
                    nHeightOff += 28;
            }

            if (Npc[nNpcIdx].m_MaskType && nIsShowSamePlayer)
                nHeightOff += 20;
            if (Npc[nNpcIdx].m_isGm)
                nHeightOff += 20;

            m_cDrawFile[nPos].oPosition.nZ = nScreenZ + nHeightOff;
            nPos++;
        }
    }
    g_GameWorld->getIniDataForGame(nPos, m_cDrawFile, RU_T_IMAGE, bInMenu,0,0, TYPE_CONVER_ALL);
    nPos = 0;
    //锟斤拷锟斤拷状态锟斤拷效(npc锟斤拷锟斤拷)
    //for (i = 12; i < 24; i++)
    //锟斤拷锟斤拷状态锟斤拷效(npc锟斤拷锟斤拷)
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
    //锟脚碉拷状态锟斤拷效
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
        //{//位置矫正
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
    //npc部位--------------------------------------------------------
    for (i = 0; i <MAX_PART ; i++) //MAX_PART  0-24锟斤拷位锟斤拷   20为 锟斤拷锟?  16为锟斤拷锟斤拷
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
                //{//头部 部位矫正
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

    //for (i = 0; i <MAX_PART ; i++) //MAX_PART  0-24锟斤拷位锟斤拷   20为 锟斤拷锟?  16为锟斤拷锟斤拷
    //{
    //	if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
    //	{ //NPC锟芥画

    //		for (INT nPartLayer = 1; nPartLayer < emNPCRES_PART_LAYER_COUNT; nPartLayer++)
    //		{
    //			if (m_cNpcImage[nPartLayer][m_nSortTable[i]].m_szName[0])
    //				strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[nPartLayer][m_nSortTable[i]].m_szName);  //spr路锟斤拷 m_nSortTable[i]
    //			else
    //				ZeroMemory(m_cDrawFile[nPos].szImage,sizeof(m_cDrawFile[nPos].szImage));

    //			if  (!m_cDrawFile[nPos].szImage[0]) continue;

    //			m_cDrawFile[nPos].Color.Color_dw = Npc[nNpcIdx].m_AdjustColorKind;
    //
    //			//strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[m_nSortTable[i]].m_szName);  //spr路锟斤拷 m_nSortTable[i]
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
    //锟斤拷锟斤拷状态锟斤拷效(npc锟斤拷前)-------------------------------------------------------------
    //for (i = 12; i < 24; i++)
    // 锟斤拷锟斤拷状态锟斤拷效(npc锟斤拷前)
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
    //头顶特效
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
            int nHeightOff = 32;  //默锟斤拷偏锟斤拷锟斤拷锟街的撅拷锟斤拷
            if (m_nDoing == cdo_sit)  //锟斤拷锟斤拷
            {
                if (!Npc[nNpcIdx].m_MaskType)//锟斤拷锟斤拷锟斤拷吒叨锟?
                    nHeightOff -= 20;
            }
            if (m_bRideHorse && !Npc[nNpcIdx].m_MaskType)//锟斤拷锟斤拷没锟斤拷吒叨锟?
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

    //锟斤拷影锟侥硷拷锟斤拷锟斤拷0锟斤拷//锟斤拷一锟斤拷为锟斤拷影锟斤拷位锟斤拷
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

    if  (g_GameWorld)//锟芥画锟斤拷影
        g_GameWorld->DrawShadow(nNpcIdx,nPos, m_cDrawFile);

    nPos++;
    //npc锟斤拷锟斤拷--------------------------------------------------------
    for (i = 0; i <MAX_PART ; ++i)
    {////MAX_PART  0-24锟斤拷位锟斤拷   20为 锟斤拷锟?  16为锟斤拷锟斤拷
            if (m_nSortTable[i] >= 0 && m_nSortTable[i] < MAX_PART)
            { //锟斤拷锟斤拷锟斤拷锟斤拷锟?
                if (m_cNpcImage[m_nSortTable[i]].m_szName[0])
                  strcpy(m_cDrawFile[nPos].szImage, m_cNpcImage[m_nSortTable[i]].m_szName);  //spr路锟斤拷 m_nSortTable[i]
                else
                  ZeroMemory(m_cDrawFile[nPos].szImage,sizeof(m_cDrawFile[nPos].szImage));

               m_cDrawFile[nPos].uImage       = m_cNpcImage[m_nSortTable[i]].m_dwNameID;  //m_nSortTable[i]
               m_cDrawFile[nPos].nFrame       = m_cNpcImage[m_nSortTable[i]].m_nCurFrame;
               m_cDrawFile[nPos].oPosition.nX = nScreenX;
               m_cDrawFile[nPos].oPosition.nY = nScreenY;
               m_cDrawFile[nPos].oPosition.nZ = nScreenZ;
              if  (g_GameWorld)
              {
                  int k   = m_nSortTable[i];//k=锟斤拷位锟斤拷锟叫猴拷 i 锟斤拷锟斤拷锟斤拷 锟斤拷位锟饺猴拷婊拷锟剿筹拷锟?i=Order
                 //if  (k==8 && nNpcIdx==Player[CLIENT_PLAYER_INDEX].m_nIndex)
                 // {//锟斤拷锟斤拷强突锟斤拷吮锟斤拷锟?
                //	  Player[CLIENT_PLAYER_INDEX].m_ItemList.ClientShowMsg(m_cDrawFile[nPos].szImage);
                 // }

                  if  (k >= MAX_BODY_PART_SECT * 0 && k < MAX_BODY_PART_SECT * 0 + MAX_BODY_PART_SECT) //头锟斤拷 头锟斤拷  0-4
                       g_GameWorld->DrawPrimitives(nNpcIdx,nPos,m_cDrawFile,EQ_PART_HEAD,k,i,bInMenu);
                  else if  (k >= MAX_BODY_PART_SECT * 1 && k < MAX_BODY_PART_SECT * 1 + MAX_BODY_PART_SECT) //锟斤拷锟斤拷 锟斤拷锟斤拷锟斤拷4-8 锟斤拷通NPC为 锟斤拷6锟斤拷
                       g_GameWorld->DrawPrimitives(nNpcIdx,nPos, m_cDrawFile,EQ_PART_BODY,k,i,bInMenu);
                  else if  (k >= MAX_BODY_PART_SECT * 2 && k < MAX_BODY_PART_SECT * 2 + MAX_BODY_PART_SECT) //锟斤拷锟斤拷锟斤拷锟斤拷 8-12
                       g_GameWorld->DrawPrimitives(nNpcIdx,nPos, m_cDrawFile,EQ_PART_HAND_W,k,i,bInMenu);
                  else if  (k >= MAX_BODY_PART_SECT * 3 && k < MAX_BODY_PART_SECT * 3 + MAX_BODY_PART_SECT) //锟斤拷前 锟斤拷 锟斤拷 12-16
                  {
                       g_GameWorld->DrawPrimitives(nNpcIdx,nPos, m_cDrawFile,EQ_PART_HORSE,k,i,bInMenu);
                       g_GameWorld->SetHorseState(nNpcIdx);
                  }
                  else if  (k >= MAX_BODY_PART_SECT * 4 && k < MAX_BODY_PART_SECT * 4 + MAX_BODY_PART_SECT) //锟斤拷锟斤拷 16 -20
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
    // ----------------------------------- 残影的处理----------------------------------

    int j = 0;
    m_cNpcBlur.ChangeAlpha();

    if (_hideBlur) return;
    if (m_nBlurState == TRUE && m_cNpcBlur.NowGetBlur() /*&& Npc[nNpcIdx].m_Kind==kind_player*/)
    {
        m_cNpcBlur.ClearCurNo();
        //for (i = 0, j = 0; i < MAX_PART; ++i)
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
