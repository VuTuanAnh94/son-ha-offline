//---------------------------------------------------------------------------
// Sword3 Engine (c) 1999-2000 by Kingsoft
//
// File:	KCodec.cpp
// Date:	2000.08.08
// Code:	WangWei(Daphnis)
// Desc:	Data Compress / Decompress Base Class
//---------------------------------------------------------------------------
#include "../gamecore/KCore.h"
#include "KMemBase.h"
#include "KEngine.h"
#include "Kgetinidata.h"
#include "dataChecksum.h"
KImageStore2 m_ImageStore;

#define GET_SPR_PALETTE(pHeader) ( ((char*)pHeader) + sizeof(SPRHEAD))

Kgetinidata::Kgetinidata(void)
{
	nFrameData = NULL;
	pHeader=NULL;
	m_Palette=NULL;
	m_pPal16=NULL;
	m_pOffset=NULL;
	m_pSprite=NULL;
	m_nWidth=0;
	m_nHeight=0;
	m_nCenterX=0;
	m_nCenterY=0;
	m_nOffsetX=0;
	m_nOffsetY=0;
	m_nFrames=0;
	m_nColors=0;
	m_nDirections=1;
	m_nInterval=10;
	data = NULL;
	m_size = 0;
	//memset(pPalette,0,sizeof(pPalette));
	//m_ImageStore.Init(); //????????????
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
	m_ReadModel = 1; //????
#else
	m_ReadModel = 1; //win32 ·?????
#endif
}

//---------------------------------------------------------------------------
// ????:	GetPackLen
// ????:	????????????????С????
// ????:	dwDataLen	????????????
// ????:	?????????????С????(in Bytes)
// ???:	?п????????????????????, ???????????????????????С????
//---------------------------------------------------------------------------
unsigned long Kgetinidata::GetLen(unsigned long dwDataLen)
{
	return (dwDataLen + dwDataLen / 10 + 1024);
}

CCTexture2D *Kgetinidata::getpicPath(char *picPath,int m_converType)
{
  if (picPath==NULL)
	  return NULL;

  XPackElemFileRef	m_PackRef;
  ZeroMemory(&m_PackRef,sizeof(XPackElemFileRef));
  CCTexture2D* nPicTexture =NULL;
  char nSprFileKey[64]={0},m_szEntireMapFile[128];
  t_sprintf(m_szEntireMapFile,"%s",picPath);
  g_StrLower(m_szEntireMapFile);
  DWORD nFielpahtdwid = g_FileName2Id(m_szEntireMapFile);
  t_sprintf(nSprFileKey,"%u-%d",nFielpahtdwid,0);
  nPicTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFileKey);
  int isHave = false;

  if  (nPicTexture)
	  return nPicTexture;

  if (nPicTexture==NULL)
  {
	if (g_pPakList)
		isHave  = g_pPakList->pGetFilePath(m_szEntireMapFile,m_PackRef,m_converType);
	if (isHave)
	{
		char * sBuf=NULL;
		sBuf = (char *)malloc(m_PackRef.nSize+1);
		if (g_pPakList)
			g_pPakList->ElemFileRead(m_PackRef,sBuf,m_PackRef.nSize);

		if (sBuf)
		{
			nPicTexture = CCTextureCache::sharedTextureCache()->addImageWihtData(nSprFileKey,sBuf,m_PackRef.nSize,0);
			free(sBuf);
			sBuf = NULL;
		}
	}
  }
  return nPicTexture;
}

CCTexture2D *Kgetinidata::findinidata_one(char *nFileName,int nFrameIndex,int *mCurwidth, int *mCurheight,int *mFrams,SPRFRAMSINFO *nSprInfo,int m_converType)
{

	if  (!nFileName || !nFileName[0])
		return NULL;

	if (!strstr(nFileName,".spr"))
		return NULL;

	SPROFFS*  pOffsTable = NULL;
	SPRHEAD*  pSprHeader = NULL;
	SPRFRAME* pFrameData = NULL;
	CCTexture2D* nTextureOld=NULL;
	unsigned int nfleddwid = 0;
	short nImagePosition   = -1; 
	int bSingleFrameLoad = false;
	unsigned int nSingFrameSize = 0;

	pSprHeader = (SPRHEAD*)m_ImageStore.GetImage(nFileName,nfleddwid,nImagePosition,nFrameIndex,ISI_T_SPR,(void*&)pFrameData,(void*&)pOffsTable,bSingleFrameLoad,nSingFrameSize,m_converType);
	
	if (pSprHeader == NULL || pFrameData==NULL)
		return NULL;

	if  (!bSingleFrameLoad && pOffsTable==NULL)
		return NULL;

	bool nIsClear = false;

	if (nSprInfo)
	{	//ve spr vien den ve spr kieu moi
		if (pSprHeader->Reserved[1]==1 || pSprHeader->Reserved[1]==2)
		{
			//if  (!strstr(nFileName,U2G("游戏资源").c_str()))
			if (!strstr(nFileName,"游戏资源"))
			{
				 nIsClear  = true;
			     nSprInfo->nIsClear = 0;
			}
			else
			     nSprInfo->nIsClear = 0;
		}

		nSprInfo->mFrams    = pSprHeader->Frames;
		nSprInfo->pHwidth   = pSprHeader->Width;
		nSprInfo->pHheight  = pSprHeader->Height;
		nSprInfo->pHCenterX = pSprHeader->CenterX;
		nSprInfo->pHCenterY = pSprHeader->CenterY;
		nSprInfo->nInterval = pSprHeader->nInterval;
		nSprInfo->pFwidth   = pFrameData->Width;
		nSprInfo->pFheight	= pFrameData->Height;
		nSprInfo->pFoffsetX	= pFrameData->OffsetX;
		nSprInfo->pFoffsetY = pFrameData->OffsetY;
	}
	*mFrams             = pSprHeader->Frames;
	char nSprFilePath[64]={0};
	nSprInfo->nIDwid = nfleddwid;
	unsigned int  nFielpahtdwid = nfleddwid;//g_FileName2Id(nFileName);
	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,nFrameIndex);
	if (nTextureOld = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))
	{
		if(mCurwidth)
			*mCurwidth =(int)pFrameData->Width;//pSprHeader->Width;
		if(mCurheight)
			*mCurheight=(int)pFrameData->Height;//pSprHeader->Height;
		nSprInfo->nIsClear = 0;
		return nTextureOld;
	}

	KPAL24* m_pPal24=NULL;
	KPAL24 pPalette[256];  //Palette_Colour
	memset(pPalette,0,sizeof(pPalette));
	if (m_ReadModel)
	{
		 m_pPal24      = (KPAL24*)GET_SPR_PALETTE(pSprHeader);//(&pSprHeader[1]);
		 //*for(int i=0;i<pSprHeader->Colors;i++)
		 //{
		//	 pPalette[i].Red   = m_pPal24->Red;
		//	 pPalette[i].Green = m_pPal24->Green;
		//	 pPalette[i].Blue  = m_pPal24->Blue;
		//	 m_pPal24++;
		// }*
		 memcpy(&pPalette, m_pPal24, sizeof(KPAL24)*pSprHeader->Colors);
	 }

	SPRFRAME* pFrame = NULL;
	unsigned char* decdata = NULL;

	if (!bSingleFrameLoad && !pOffsTable)
		return NULL;

	//char nRoleInfo[256]={0};
	if (!bSingleFrameLoad)
	    pFrame       = (SPRFRAME*)pFrameData;//(SPRFRAME*)((char*)pOffsTable + sizeof(SPROFFS)*pSprHeader->Frames + pOffsTable[nFrameIndex].Offset);
	else
        pFrame       = (SPRFRAME*)pFrameData;//(SPRFRAME*)m_ImageStore.GetSprFrameData(nFileName,nfleddwid,nImagePosition,nFrameIndex,nSingFrameSize);

	if  (pFrame==NULL)
		return NULL;

	//BYTE *pSrc	                 = pFrame->Sprite; 
	unsigned int  height      = pFrame->Height;
	unsigned int  width       = pFrame->Width;
	//WORD* mPalette  =(WORD*)m_Palette;//(WORD*)GetPalette();????? ???24?	
	unsigned int datalength = 0;

	if (bSingleFrameLoad)
		datalength = nSingFrameSize;
	else
	    datalength = pOffsTable[nFrameIndex].Length;

	unsigned int curdecposition = 0;
    unsigned int decdatalen  = width * height*4;
	 decdata = (unsigned char*)malloc((size_t)decdatalen);
	if (!decdata)
		return NULL;

	memset(decdata, 0, sizeof(decdata));
	/////for(long datidx = 0; datidx < decdatalen;)
	//{
	//	decdata[datidx++] = 0x00;
	//	decdata[datidx++] = 0x00;
	//	decdata[datidx++] = 0x00;
	//	decdata[datidx++] = 0x00;
	//}//

	int n=0,calpha;
	unsigned char alpha;
	unsigned int temppos = 0;
	// ??????????
	unsigned int  nByteCount = 0;							// ????????
	unsigned int nPixelCount = 0;							// ?????????
	unsigned int nWidth  =pFrame->Width;  //m_pFrameInfo[nFrame].nWidth;    // ???????
	unsigned int nHeight = pFrame->Height;// m_pFrameInfo[nFrame].nHeight;  // ???????
	unsigned int nTotlePixelNum = nWidth * nHeight;	    // ?????????
	unsigned int nFrameLen = datalength-8;//m_pFrameInfo[nFrame].nRawDataLen; //??????????
    BYTE *pData = pFrame->Sprite;//m_pFrameInfo[nFrame].pRawData;    //???????????
	BYTE pixelNum, pixelColor;
	BYTE *pTexData = decdata;//(BYTE*)LockedRect.pBits;		// ?????????????
	BYTE *pTexLine = pTexData;// ???????????????

	for(;;)
	{
	   pixelNum   = *pData++;
	   alpha      = *pData++;
	   nByteCount += 2;
	   nPixelCount += pixelNum;

	  if(alpha == 0)
	  {
	     for(int l=0; l<pixelNum; l++)
	     {
	        *((unsigned int*)pTexLine) = 0;
	        pTexLine += 4;
	    }
	  }
	  else
	  {
	     for(int l=0; l<pixelNum; l++)
	     {
			 pixelColor = *pData++;

			 int R = pPalette[pixelColor].Red;
			 int G = pPalette[pixelColor].Green;
			 int B = pPalette[pixelColor].Blue;
			 
			 if (nIsClear || nSprInfo->nIsClear)
			 {
				/* int maxVer = MAX(pPalette[pixelColor].Red, pPalette[pixelColor].Green);  
				 maxVer = MAX(maxVer, pPalette[pixelColor].Blue);*/	
/*				 int maxVer = R>G?(R>B?R:B):(G>B?G:B); 
				 int alphaVer = MIN(alpha, maxVer);
				 if (nSprInfo->nModel)
				 {
					 *pTexLine++ = R; 
					 *pTexLine++ = G;
					 *pTexLine++ = B;
					 *pTexLine++ = alphaVer; 
				 }
				 else
				 {
					int subVer   = (254 - maxVer)/8;
					 *pTexLine++ = R+subVer;
					 *pTexLine++ = G+subVer;
					 *pTexLine++ = B+subVer;
					 *pTexLine++ = alphaVer;*
				 }
 */			 
 

					int maxVer = R > G ? (R > B ? R : B) : (G > B ? G : B);
					int alphaVer = MIN(alpha, maxVer);

					int R_pre = (R * alphaVer + 127) / 255;
					int G_pre = (G * alphaVer + 127) / 255;
					int B_pre = (B * alphaVer + 127) / 255;

					*pTexLine++ = R_pre;
					*pTexLine++ = G_pre;
					*pTexLine++ = B_pre;
					*pTexLine++ = alphaVer; 
 
 /*
//ve spr vien moi	
					int maxVer = MAX(MAX(R, G), B);
					int minVer = MIN(MIN(R, G), B);

					// Alpha toi da theo do sang
					int alphaVer = MIN(alpha, maxVer);

					// Ham lam sang mau (boost brightness), khong vuot qua 255
					auto brighten = [](int c, int boost = 50) -> int {
						int v = c + boost;
						return (v > 255) ? 255 : v;
					};

					if (nSprInfo->nModel)
					{
						R = brighten(R);
						G = brighten(G);
						B = brighten(B);

						*pTexLine++ = R; 
						*pTexLine++ = G;
						*pTexLine++ = B;
						*pTexLine++ = alphaVer;
					}
					else
					{
						// Vung toi va alpha rat thap -> hoan toan trong suot, loai bo bong ?en
						if (maxVer < 40 && alpha < 80)
						{
							R = G = B = 0;
							alphaVer = 0;
						}
						// Vung toi nhung alpha con cao -> giam alpha de vien mo bot
						else if (maxVer < 60)
						{
							R = G = B = 100;       // mau xam nhe tranh den qua
							alphaVer = alphaVer / 8; // giam alpha manh, lam vien mo di
						}
						else
						{
							// Vung sang: tang sang binh thuong
							R = brighten(R);
							G = brighten(G);
							B = brighten(B);

							alphaVer = alphaVer > 180 ? 180 : alphaVer;
						}

						*pTexLine++ = R;
						*pTexLine++ = G;
						*pTexLine++ = B;
						*pTexLine++ = alphaVer;
					} 
*/					
//ve vien den 				
			 }
			 else
			 {
				 *pTexLine++ = R;
				 *pTexLine++ = G;
				 *pTexLine++ = B;
				 *pTexLine++ = alpha;
			 }
	     }
	       nByteCount += pixelNum;
	  }

	  if(nByteCount >= nFrameLen) //????????????????
		  break;
	}
	
	if (decdata)
		//nTextureOld = CCTextureCache::sharedTextureCache()->addImageWihtData(nSprFilePath, decdata, datalength, 0);
	    nTextureOld = CCTextureCache::sharedTextureCache()->addImageWihtData(nSprFilePath,decdata,datalength,width,height,CCSizeMake((float)(width), (float)(height)));
	
	if(mCurwidth)
		*mCurwidth = (int)width;
	if(mCurheight)
		*mCurheight = (int)height;

	if  (decdata)
	{
		free(decdata);
		decdata =NULL;
	}
	//t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,nFrameIndex);  
	_Return:
	nSprInfo->nIsClear = 0;
	return nTextureOld;//CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
}

/*
//Fix giai phong bo nho
cocos2d::Texture2D* Kgetinidata::findinidata_one(char *nFileName,
                                                int nFrameIndex,
                                                int *mCurwidth,
                                                int *mCurheight,
                                                int *mFrams,
                                                SPRFRAMSINFO *nSprInfo,
                                                int m_converType)
{
    // Validate file name and extension
    if (!nFileName || nFileName[0] == '\0')
        return nullptr;
    if (std::strstr(nFileName, ".spr") == nullptr)
        return nullptr;

    // Load the SPR image data
    SPROFFS* pOffsTable = nullptr;
    SPRHEAD* pSprHeader = nullptr;
    SPRFRAME* pFrameData = nullptr;
    unsigned int nfleddwid = 0;
    short nImagePosition = -1;
    int bSingleFrameLoad = false;
    unsigned int nSingFrameSize = 0;

    pSprHeader = (SPRHEAD*)m_ImageStore.GetImage(
        nFileName, nfleddwid, nImagePosition, nFrameIndex,
        ISI_T_SPR, (void*&)pFrameData, (void*&)pOffsTable,
        bSingleFrameLoad, nSingFrameSize, m_converType);
    if (!pSprHeader || !pFrameData)
        return nullptr;
    if (!bSingleFrameLoad && !pOffsTable)
        return nullptr;

    // Populate SPR info if provided
    bool nIsClear = false;
    if (nSprInfo) {
        if (pSprHeader->Reserved[1] == 1 || pSprHeader->Reserved[1] == 2) {
            // For certain reserved flags, mark clear-logic (transparent shading)
            nIsClear = true;
        }
        nSprInfo->nIsClear  = 0;
        nSprInfo->mFrams    = pSprHeader->Frames;
        nSprInfo->pHwidth   = pSprHeader->Width;
        nSprInfo->pHheight  = pSprHeader->Height;
        nSprInfo->pHCenterX = pSprHeader->CenterX;
        nSprInfo->pHCenterY = pSprHeader->CenterY;
        nSprInfo->nInterval = pSprHeader->nInterval;
        nSprInfo->pFwidth   = pFrameData->Width;
        nSprInfo->pFheight  = pFrameData->Height;
        nSprInfo->pFoffsetX = pFrameData->OffsetX;
        nSprInfo->pFoffsetY = pFrameData->OffsetY;
    }
    *mFrams = pSprHeader->Frames;

    // Create a unique key for this sprite frame (to use with TextureCache)
    char nSprFilePath[64] = {0};
    std::snprintf(nSprFilePath, sizeof(nSprFilePath), "%u-%d", nfleddwid, nFrameIndex);
    std::string key(nSprFilePath);

    // Check if texture is already cached
    auto textureCache = cocos2d::Director::getInstance()->getTextureCache();
    cocos2d::Texture2D* existingTexture = textureCache->getTextureForKey(key);
    if (existingTexture) {
        // Reuse existing texture
        if (mCurwidth)  *mCurwidth  = pFrameData->Width;
        if (mCurheight) *mCurheight = pFrameData->Height;
        if (nSprInfo)   nSprInfo->nIsClear = 0;
        return existingTexture;
    }

    // Prepare palette if needed
    KPAL24* m_pPal24 = nullptr;
    KPAL24 pPalette[256];
    std::memset(pPalette, 0, sizeof(pPalette));
    if (m_ReadModel) {
        m_pPal24 = (KPAL24*)GET_SPR_PALETTE(pSprHeader);
        std::memcpy(pPalette, m_pPal24, sizeof(KPAL24) * pSprHeader->Colors);
    }

    // Pointer to the frame data to decode
    SPRFRAME* pFrame = (SPRFRAME*)pFrameData;
    if (!pFrame)
        return nullptr;

    unsigned int width      = pFrame->Width;
    unsigned int height     = pFrame->Height;
    unsigned int datalength = bSingleFrameLoad ? nSingFrameSize : pOffsTable[nFrameIndex].Length;
    unsigned int nFrameLen  = datalength - 8;
    unsigned char *pData    = pFrame->Sprite;

    // Allocate buffer for decoded RGBA data
    unsigned int decDataLen = width * height * 4;
    std::unique_ptr<unsigned char[]> decdata(new (std::nothrow) unsigned char[decDataLen]);
    if (!decdata)
        return nullptr;
    std::memset(decdata.get(), 0, decDataLen);

    // Decode the SPR frame into RGBA format
    unsigned int nByteCount = 0;
    unsigned int nPixelCount = 0;
    unsigned char* pTexLine = decdata.get();

    while (true) {
        unsigned char pixelNum = *pData++;
        unsigned char alpha    = *pData++;
        nByteCount += 2;
        nPixelCount += pixelNum;

        if (alpha == 0) {
            // Entirely transparent run
            for (int l = 0; l < pixelNum; ++l) {
                pTexLine[0] = 0;
                pTexLine[1] = 0;
                pTexLine[2] = 0;
                pTexLine[3] = 0;
                pTexLine += 4;
            }
        } else {
            // Decode each pixel in run
            for (int l = 0; l < pixelNum; ++l) {
                unsigned char pixelColor = *pData++;
                int R = pPalette[pixelColor].Red;
                int G = pPalette[pixelColor].Green;
                int B = pPalette[pixelColor].Blue;

                if (nIsClear || (nSprInfo && nSprInfo->nIsClear)) {
                    // Apply special clear logic (shading)
                    int maxVer = R > G ? (R > B ? R : B) : (G > B ? G : B);
                    int alphaVer = std::min<int>(alpha, maxVer);
                    if (nSprInfo && nSprInfo->nModel) {
                        *pTexLine++ = (unsigned char)R;
                        *pTexLine++ = (unsigned char)G;
                        *pTexLine++ = (unsigned char)B;
                        *pTexLine++ = (unsigned char)alphaVer;
                    } else {
                        int subVer = (254 - maxVer) / 8;
                        *pTexLine++ = (unsigned char)(R + subVer);
                        *pTexLine++ = (unsigned char)(G + subVer);
                        *pTexLine++ = (unsigned char)(B + subVer);
                        *pTexLine++ = (unsigned char)alphaVer;
                    }
                } else {
                    // Normal RGBA
                    *pTexLine++ = (unsigned char)R;
                    *pTexLine++ = (unsigned char)G;
                    *pTexLine++ = (unsigned char)B;
                    *pTexLine++ = (unsigned char)alpha;
                }
            }
            nByteCount += pixelNum;
        }

        if (nByteCount >= nFrameLen)
            break;
    }

    // Create a Texture2D from the raw data and cache it
    cocos2d::Image* image = new (std::nothrow) cocos2d::Image();
    if (!image)
        return nullptr;
    if (!image->initWithRawData(decdata.get(), decDataLen, width, height, 8)) {
        delete image;
        return nullptr;
    }

    cocos2d::Texture2D* nTexture = textureCache->addImage(image, key);
    delete image;  // free Image now that texture is created

    // Set output dimensions and return texture
    if (mCurwidth)  *mCurwidth  = (int)width;
    if (mCurheight) *mCurheight = (int)height;
    if (nSprInfo)   nSprInfo->nIsClear = 0;
    return nTexture;
}
*/

CCTexture2D *Kgetinidata::findinidata_new(char *nFileName,int nFrameIndex,int *mCurwidth, int *mCurheight,int *mFrams,int m_converType)
//void Kgetinidata::RenderToSprDecode(WORD* m_pDest, BYTE* m_pSrc, int m_width, int m_height, BYTE* m_pPalette,unsigned long nPitch,int m_Mask32)
{
	if  (!nFileName || !nFileName[0])
		return NULL;

	if (strstr(nFileName,".png") || strstr(nFileName,".jpg"))
	{
		CCTexture2D* nTextureOld = NULL;
		nTextureOld = getpicPath(nFileName, m_converType);
		if (nTextureOld)
		{
			*mCurwidth = (int)nTextureOld->getContentSize().width;
			*mCurheight = (int)nTextureOld->getContentSize().height;
			*mFrams = 1;
		}
		return nTextureOld;
	}
		
	if (!strstr(nFileName,".spr"))
		return NULL;

	SPROFFS*  pOffsTable = NULL;
	SPRHEAD*  pSprHeader = NULL;
	SPRFRAME* pFrameData = NULL;
	CCTexture2D* nTextureOld=NULL;
	unsigned int nfleddwid = 0;
	short nImagePosition   = -1; 
	int bSingleFrameLoad = false;
	unsigned int nSingFrameSize = 0;
	int nFarmIndex = 0;

	pSprHeader = (SPRHEAD*)m_ImageStore.GetImage(nFileName,nfleddwid,nImagePosition,nFarmIndex,ISI_T_SPR,(void*&)pFrameData,(void*&)pOffsTable,bSingleFrameLoad,nSingFrameSize,m_converType);
	
	if (pSprHeader == NULL || pFrameData==NULL)
		return NULL;
	if  (!bSingleFrameLoad && pOffsTable==NULL)
		return NULL;
	
	*mFrams = pSprHeader->Frames;
	char nSprFilePath[64]={0};
	unsigned int nFielpahtdwid = (unsigned int)g_FileName2Id(nFileName);
	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0);
	//ccMessageBox_new(nSprFilePath,"TEST");
	if (nTextureOld = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))
	{
		if(mCurwidth)
			*mCurwidth =(int)pSprHeader->Width;
		if(mCurheight)
			*mCurheight=(int)pSprHeader->Height;

		return nTextureOld;
	}
	KPAL24* m_pPal24=NULL;
	KPAL24 pPalette[256];  //Palette_Colour
	memset(pPalette,0,sizeof(pPalette));
	if (m_ReadModel)
	{
		 m_pPal24      = (KPAL24*)GET_SPR_PALETTE(pSprHeader);//(&pSprHeader[1]);
		 memcpy(&pPalette, m_pPal24, sizeof(KPAL24)*pSprHeader->Colors);
	 }

	SPRFRAME* pFrame = NULL;
	unsigned char* decdata = NULL;
	
 for (int k=0;k<pSprHeader->Frames+1;k++)
 {//96

	if (k>=pSprHeader->Frames && decdata)
	{
	    free(decdata); 
	    decdata =NULL;
	    break;
     }

	if (decdata)
	{
		free (decdata);
		decdata =NULL;
	}

	if (!bSingleFrameLoad && !pOffsTable)
		break;

	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,k);
	if (CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath))
		continue;

	if (!bSingleFrameLoad)
		pFrame = (SPRFRAME*)((char*)pOffsTable + sizeof(SPROFFS)*pSprHeader->Frames + pOffsTable[k].Offset);
	else
		pFrame = (SPRFRAME*)m_ImageStore.GetSprFrameData(nFileName, nfleddwid, nImagePosition, k, nSingFrameSize);

	if  (pFrame==NULL)
		continue;

	//BYTE *pSrc	      = pFrame->Sprite;
	int height       = pFrame->Height;
	int width        = pFrame->Width;
	unsigned int datalength = 0;

	if (bSingleFrameLoad)
		datalength = nSingFrameSize;
	else
	    datalength = pOffsTable[k].Length;

	unsigned int curdecposition = 0;
	unsigned int decdatalen  = width * height*4;
	 decdata = (unsigned char*)malloc((size_t)decdatalen);
	if (!decdata)
		break;

	memset(decdata, 0, sizeof(decdata));

	unsigned char alpha;

	unsigned int  nByteCount = 0;							
	unsigned int nPixelCount = 0;						
	unsigned int nWidth  =pFrame->Width;  //m_pFrameInfo[nFrame].nWidth;   
	unsigned int nHeight = pFrame->Height;// m_pFrameInfo[nFrame].nHeight;  
	unsigned int nTotlePixelNum = nWidth * nHeight;
	unsigned int nFrameLen = datalength-8;//m_pFrameInfo[nFrame].nRawDataLen;
	BYTE *pData = pFrame->Sprite;//m_pFrameInfo[nFrame].pRawData;  
	BYTE pixelNum, pixelColor;
	BYTE *pTexData = decdata;//(BYTE*)LockedRect.pBits;
	BYTE *pTexLine = pTexData;
	for(;;)
	{
		pixelNum   = *pData++;  //n
		alpha      = *pData++;
		nByteCount += 2;  // i
		nPixelCount += pixelNum;

		if(alpha == 0)
		{
			for(int l=0; l<pixelNum; l++)
			{
				*((unsigned int*)pTexLine) = 0;
				pTexLine += 4;
			}
		}
		else
		{
			for(int l=0; l<pixelNum; l++)
			{
				pixelColor = *pData++;
				*pTexLine++ = pPalette[pixelColor].Red;
				*pTexLine++ = pPalette[pixelColor].Green;
				*pTexLine++ = pPalette[pixelColor].Blue;
				*pTexLine++ = alpha;
			}
			nByteCount += pixelNum;
		}

		if(nByteCount >= nFrameLen) 
			break;
	}
	
	if (decdata)
	  CCTextureCache::sharedTextureCache()->addImageWihtData(nSprFilePath,decdata,datalength,width,height,CCSizeMake((float)(width), (float)(height)));
	
	if(mCurwidth)
		*mCurwidth = (int)width;
	if(mCurheight)
		*mCurheight = (int)height;
  }//end for

	t_sprintf(nSprFilePath,"%u-%d",nFielpahtdwid,0);  
	return CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
}

