#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../gamecore/ImgRef.h"
#include "Uiglobaldata.h"
#include "../engine/CXmlStream.h"
#include "../engine/Text.h"
#include "KuiFlyDialog.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
//#include "../engine/KPalette.h"
#include "../engine/KCodec.h"
#include "../engine/KCodecLzo.h"
#include "../engine/KFile.h"
#include "../engine/KFilePath.h"
#include "../engine/KList.h"
#include "../engine/KMemBase.h"
#include "../engine/KMemClass.h"
#include "../engine/KMemStack.h"
#include "../engine/KNode.h"
#include "../engine/KPakFile.h"
#include "../engine/KStrBase.h"
#include "../engine/KPakList.h"
#include "../engine/XPackFile.h"
#include "../gamescene/KScenePlaceC.h"
#include "../gamecore/KSubWorld.h"
#include "../gamecore/KPlayer.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MAX_LOOP_TIME	180
KuiFlyDialog::KuiFlyDialog()
{
	isOpen = false;
	clipper           = NULL;
	__loopTime  = 0;
	nTouchBool=false;

//	Clear();
	m_pHead    = NULL;
	m_pHandling= NULL;
	isShowEnd  = false;
	msgRickText =NULL;
}

KuiFlyDialog::~KuiFlyDialog()
{
	isOpen = false;
	Clear();

}


//static KuiFlyDialog* create() 
//{ 
//	KuiFlyDialog *pRet = new KuiFlyDialog();
//	if (pRet && pRet->init()) 
//	{ 
//		pRet->autorelease(); 
//		return pRet; 
//	} 
//	else 
//	{ 
//		delete pRet; 
//		pRet = NULL; 
//		return NULL; 
//	} 
//}

//创建确定弹出框
KuiFlyDialog * KuiFlyDialog::create(KNewsMessage* pMsg,CCObject * callbackListener,SEL_CallFuncN callfun,int nKind)
{
	//KuiFlyDialog * popLayer = KuiFlyDialog::create();

	KuiFlyDialog *popLayer = new KuiFlyDialog(); 
	if (popLayer && popLayer->init(nKind)) 
	{ 
		popLayer->autorelease();
		//return pRet;
	}
	else
	{
		if  (popLayer)
		{
			delete popLayer;
			popLayer = NULL;
			return NULL;
		}
	}



	popLayer->addDialogData(pMsg,nKind);
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiFlyDialog::init(int  nKind)
{
	if ( !CCLayer::init() ){
		return false;
	}
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0,0,0,100);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	m_size  = CCSizeMake(400,16);;// CCSizeMake(129,129);//winSize;//CCSizeMake(376,326); CCSizeMake(129,129);//
	colorLayer->setContentSize(m_size);      //setContentSize(CCSizeMake(129,129));//
	ParentNode_Team= colorLayer;//-1+45  +43

	if  (nKind==2)
	    colorLayer->setPosition(ccp((visibleSize.width+origin.x)/2-m_size.width/2,visibleSize.height+origin.y-m_size.height*5-5));
	else
		colorLayer->setPosition(ccp((visibleSize.width+origin.x)/2-m_size.width/2,visibleSize.height+origin.y-m_size.height*4));
	
	ParentNode_Team->setZOrder(-5);
	this->addChild(colorLayer);
	//获得背景图片的大小
	//CCSize contentSize = colorLayer->getContentSize();
	//m_size   = colorLayer->getContentSize();
	m_origin = colorLayer->getPosition();

	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                     //调用函数
	//this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiFlyDialog::addDialogData(KNewsMessage* pMsg,int nKind)
{
	if  (!g_pCoreShell) return;

	nMapSize.width =400;
	nMapSize.height=20;

	CCPoint nStartPonit;
	nStartPonit.x =visibleSize.width-nMapSize.width;
	nStartPonit.y =visibleSize.height-nMapSize.height;

	clipper = CCClippingNode::create();//创建一个可显示区域
	clipper->setTag(1);
	clipper->setContentSize(CCSizeMake(nMapSize.width,nMapSize.height)); 
	clipper->setAnchorPoint(ccp(0.5,0.5));
	clipper->setPosition(ccp((nMapSize.width+1)/2,(nMapSize.height+1)/2));
	ParentNode_Team->addChild(clipper);

	//绘画一个边框
	CCDrawNode *stencil = CCDrawNode::create();
	CCPoint rectangle[4];
	rectangle[0] = ccp(0,0);
	rectangle[1] = ccp(clipper->getContentSize().width, 0);
	rectangle[2] = ccp(clipper->getContentSize().width, clipper->getContentSize().height);
	rectangle[3] = ccp(0,clipper->getContentSize().height);
	ccColor4F white = {1, 1, 1, 1};
	stencil->drawPolygon(rectangle,4,white,1,white);
	clipper->setStencil(stencil);
	
	msgRickText = RichText::create();
	msgRickText->setAnchorTextBold(true);
	msgRickText->setAnchorTextOutline(true, Color3B::BLACK, 2);
	//msgRickText->setVerticalSpace(2.0);
	msgRickText->setContentSize(m_size);
	//msgRickText->setSize(m_size);
	msgRickText->ignoreContentAdaptWithSize(true);//是否忽略内容适应高宽度  就一行   ignoreContentAdaptWithSize
	msgRickText->setAnchorPoint(ccp(0,0));
	//ccColor3B ccContColor={255,255,255};

	//RichElementText* Msg;
	//Msg = RichElementText::create(1,ccContColor,255,UTEXT(pMsg->sMsg,1).c_str(),_language_FontPath,12); 
	//msgRickText->pushBackElement(Msg);
	
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	ccColor3B ccContColor=Color3B::WHITE;
	std::string nTempContent = pMsg->sMsg;
	int  nLength = nTempContent.length();
	std::string nFirstContent = "";
	std::string nNxetContent  = "";
	std::string nPicPsth  = "";

	int n=0;
	size_t startpos=std::string::npos;
	int k=0;
	do 
	{
		if (k>=nLength) break;
		startpos  = nTempContent.find("(:",k);
		if  (startpos != std::string::npos) 
		{
			nFirstContent = nTempContent.substr(k, startpos-k);        //前面的内容

			if (!nFirstContent.empty())
			{
				//-------------------------------------------------------------------------------------------前面部分判断开始	
				char nPath[512];
				int n=0,nLength_f = nFirstContent.length();
				std::string nFirstContent_f = "",nNxetContent_f  = "",_strColor="";
				//col
				size_t startpos_f=std::string::npos;
				do 
				{
					if (n>=nLength_f) break;
					startpos_f  = nFirstContent.find("<c=",n);//<col=1>xxxxx<col>
					if  (startpos_f != std::string::npos) 
					{
						nFirstContent_f = nFirstContent.substr(n, startpos_f-n);        //前面的内容
						if (!nFirstContent_f.empty())
						{
							t_sprintf(nPath,"%s",nFirstContent_f.c_str());
							RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,__FontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							if (Msg)
								msgRickText->pushBackElement(Msg);
						}
						size_t endpos_f    = nFirstContent.find(">",startpos_f);         //继续向前寻找 
						std::string  _strColorContent = "";
						if  (endpos_f != std::string::npos) 
						{//找到了'>' 这个 颜色编号 
							n = endpos_f+1; //下个循环重这个位置开始
							_strColor      = nFirstContent.substr(startpos_f+3, endpos_f-startpos_f-3); //提取出来的物品的名称

							unsigned int colorIndex = 7;

							if  (!_strColor.empty())
							{
								int nColorIndex = -1;
								nColorIndex  = getColorIndex(_strColor);
								if  (nColorIndex>-1)
									colorIndex = nColorIndex;
								else
								{//没有的就是数字标示
									char nTenpChr[32];
									t_sprintf(nTenpChr, "%s", _strColor.c_str());
									colorIndex = g_Atoui(nTenpChr);
								}	
							}

							if  (colorIndex>=s_nColorCount) colorIndex=7;
							if  (colorIndex<0) colorIndex=7;

							ccColor3B ccStrtColor =ccc3(s_ColorTable[colorIndex].Red,s_ColorTable[colorIndex].Green,s_ColorTable[colorIndex].Blue);

							//还要继续前行 查找<col>
							size_t endpos_f_f = nFirstContent.find("<c>",n);					 
							if  (endpos_f_f != std::string::npos) 
							{//找到了颜色结束符号 需要改变颜色的 字符串 
								_strColorContent = nFirstContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本

								n = endpos_f_f+3; //下个循环重这个位置开始

								if  (!_strColorContent.empty())
								{
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										msgRickText->pushBackElement(Msg);
								}
							}
							else
							{//如果没有找到 '<c>'
								_strColorContent = nFirstContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
								t_sprintf(nPath,"%s",_strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									msgRickText->pushBackElement(Msg);
								break;
							}
						}
						else
						{//如果没有找到'>'  就 去掉
							_strColorContent = nFirstContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
							if(!_strColorContent.empty())
							{
								t_sprintf(nPath,"%s",_strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									msgRickText->pushBackElement(Msg);
							}
							break;
						}
					}
					else
					{//没有找到
						if (n)
						{
							nNxetContent_f = nFirstContent.substr(n, nLength_f);  //剩下的文本
							if  (!nNxetContent_f.empty())
							{
								// char nPath[128];
								t_sprintf(nPath,"%s",nNxetContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									msgRickText->pushBackElement(Msg);
							}
						}
						break;
					}
				} while (1);


				if  (!n)
				{//完全没有 颜色代码的 直接增加了
					t_sprintf(nPath,"%s",nFirstContent.c_str());
					RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
					if (Msg)
						msgRickText->pushBackElement(Msg);
				}
			}
			//-------------------------------------------------------------------------------------------前面部分判断结束				
			size_t endpos    = nTempContent.find(")",startpos);         //继续向前寻找 
			if  (endpos != std::string::npos) 
			{
				k = endpos+1; //下个循环重这个位置开始
				nPicPsth      = nTempContent.substr(startpos+2, endpos-startpos-2); //提取出来的pic路径
				char nPath[128];
				t_sprintf(nPath, "%s", "\\spr\\ui3\\表情\\%s.spr",nPicPsth.c_str());
				if (strstr(nPath,".spr"))
				{
					//g_StrLower(nPath);
					bgCur = _getinidata.findinidata_one(nPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur)
					{
						int nFrams = nSprInfo.mFrams-1;
						bgCur = _getinidata.findinidata_one(nPath,nFrams,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);

						RichElementImage* Pic = RichElementImage::create(2,Color3B::WHITE,255,bgCur); 
						if (Pic)
						{
							Pic->setTextureType(1);
							msgRickText->pushBackElement(Pic);
						}
					}
				}
			}
			else
			break;
		}else
		{//到了最后一个 没有找到了就跳出了
			if (k)
			{
				nNxetContent = nTempContent.substr(k, nLength);  //剩下的文本
				if  (!nNxetContent.empty())
				{
					//-------------------------------------------------------------------------------------------后面部分判断开始
					char nPath[512];
					int n=0,nLength_f = nNxetContent.length();
					std::string nNxetContent_f = "",nNxetContent_f_f  = "",_strColor="";
					//col
					size_t startpos_f=std::string::npos;
					do 
					{
						if (n>=nLength_f) break;
						startpos_f  = nNxetContent.find("<c=",n);//<col=1>xxxxx<col>
						if  (startpos_f != std::string::npos) 
						{
							nNxetContent_f = nNxetContent.substr(n, startpos_f-n);        //前面的内容
							if (!nNxetContent_f.empty())
							{
								t_sprintf(nPath,"%s",nNxetContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									msgRickText->pushBackElement(Msg);
							}
							size_t endpos_f    = nNxetContent.find(">",startpos_f);         //继续向前寻找 
							std::string  _strColorContent = "";
							if  (endpos_f != std::string::npos) 
							{//找到了'>' 这个 颜色编号 
								n = endpos_f+1; //下个循环重这个位置开始
								_strColor      = nNxetContent.substr(startpos_f+3, endpos_f-startpos_f-3); //提取出来的物品的名称
								unsigned int colorIndex = 7;

								if  (!_strColor.empty())
								{
									int nColorIndex = -1;
									nColorIndex  = getColorIndex(_strColor);
									if  (nColorIndex>-1)
										colorIndex = nColorIndex;
									else
									{//没有的就是数字标示
										char nTenpChr[32];
										t_sprintf(nTenpChr, "%s", _strColor.c_str());
										colorIndex = g_Atoui(nTenpChr);
									}	
								}

								if  (colorIndex>=s_nColorCount) colorIndex=7;
								if  (colorIndex<0) colorIndex=7;

								ccColor3B ccStrtColor =ccc3(s_ColorTable[colorIndex].Red,s_ColorTable[colorIndex].Green,s_ColorTable[colorIndex].Blue);

								//还要继续前行 查找<col>
								size_t endpos_f_f = nNxetContent.find("<c>",n);					 
								if  (endpos_f_f != std::string::npos) 
								{//找到了颜色结束符号 需要改变颜色的 字符串 
									_strColorContent = nNxetContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本

									n = endpos_f_f+3; //下个循环重这个位置开始
									if  (!_strColorContent.empty())
									{
										t_sprintf(nPath,"%s",_strColorContent.c_str());

										RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										if (Msg)
											msgRickText->pushBackElement(Msg);
									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										msgRickText->pushBackElement(Msg);
									break;
								}
							}
							else
							{//如果没有找到'>'  就 去掉
								_strColorContent = nNxetContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
								if(!_strColorContent.empty())
								{
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										msgRickText->pushBackElement(Msg);
								}
								break;
							}
						}
						else
						{//没有找到
							if (n)
							{
								nNxetContent_f_f = nNxetContent.substr(n, nLength_f);  //剩下的文本
								if  (!nNxetContent_f_f.empty())
								{
									// char nPath[128];
									t_sprintf(nPath,"%s",nNxetContent_f_f.c_str());
									RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										msgRickText->pushBackElement(Msg);
								}
							}
							break;
						}
					} while (1);


					if  (!n)
					{//完全没有 颜色代码的 直接增加了
						t_sprintf(nPath,"%s",nNxetContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							msgRickText->pushBackElement(Msg);
					}
					//-------------------------------------------------------------------------------------------后面部分判断结束	
				}
			}
			break;
		}

	} while (1);

	if  (!k)
	{//如果没有这个 就直接查找就可以了
		//-------------------------------------------------------------------------------------------判断开始
		char nPath[512];
		int n=0,nLength_f = nLength;//nTempContent.length();
		std::string nNxetContent_f = "",nNxetContent_f_f  = "",_strColor="";
		//col
		size_t startpos_f=std::string::npos;
		do 
		{
			if (n>=nLength_f) break;
			startpos_f  = nTempContent.find("<c=",n);//<col=1>xxxxx<col>
			if  (startpos_f != std::string::npos) 
			{
				nNxetContent_f = nTempContent.substr(n, startpos_f-n);        //前面的内容
				if (!nNxetContent_f.empty())
				{
					t_sprintf(nPath,"%s",nNxetContent_f.c_str());
					RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
					if (Msg)
						msgRickText->pushBackElement(Msg);
				}
				size_t endpos_f    = nTempContent.find(">",startpos_f);         //继续向前寻找 
				std::string  _strColorContent = "";
				if  (endpos_f != std::string::npos) 
				{//找到了'>' 这个 颜色编号 
					n = endpos_f+1; //下个循环重这个位置开始
					_strColor      = nTempContent.substr(startpos_f+3, endpos_f-startpos_f-3); //提取出来的物品的名称
					unsigned int colorIndex = 7;

					if  (!_strColor.empty())
					{
						int nColorIndex = -1;
						nColorIndex  = getColorIndex(_strColor);
						if  (nColorIndex>-1)
							colorIndex = nColorIndex;
						else
						{//没有的就是数字标示
							char nTenpChr[32];
							t_sprintf(nTenpChr, "%s", _strColor.c_str());
							colorIndex = g_Atoui(nTenpChr);
						}	
					}

					if  (colorIndex>=s_nColorCount) colorIndex=7;
					if  (colorIndex<0) colorIndex=7;

					ccColor3B ccStrtColor =ccc3(s_ColorTable[colorIndex].Red,s_ColorTable[colorIndex].Green,s_ColorTable[colorIndex].Blue);


					//还要继续前行 查找<col>
					size_t endpos_f_f = nTempContent.find("<c>",n);					 
					if  (endpos_f_f != std::string::npos) 
					{//找到了颜色结束符号 需要改变颜色的 字符串 
						float nDis = endpos_f_f-n;
						_strColorContent = nTempContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本

						n = endpos_f_f+3; //下个循环重这个位置开始
						if  (!_strColorContent.empty())
						{
							t_sprintf(nPath,"%s",_strColorContent.c_str());

							RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							if (Msg)
								msgRickText->pushBackElement(Msg);
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath,"%s",_strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							msgRickText->pushBackElement(Msg);
						break;
					}
				}
				else
				{//如果没有找到'>'  就 去掉
					_strColorContent = nTempContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
					if(!_strColorContent.empty())
					{
						t_sprintf(nPath,"%s",_strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							msgRickText->pushBackElement(Msg);
					}
					break;
				}
			}
			else
			{//没有找到
				if (n)
				{
					nNxetContent_f_f = nTempContent.substr(n, nLength_f);  //剩下的文本
					if  (!nNxetContent_f_f.empty())
					{
						// char nPath[128];
						t_sprintf(nPath,"%s",nNxetContent_f_f.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,__FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							msgRickText->pushBackElement(Msg);
					}
				}
				break;
			}
		} while (1);


		if  (!n)
		{//完全没有 颜色代码的 直接增加了
			RichElementText* Msg = RichElementText::create(2,ccContColor,255, pMsg->sMsg,_language_FontPath,__FontSize);//translate(pMsg->sMsg).c_str()
			Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
			if (Msg)
				msgRickText->pushBackElement(Msg);
		}
		//-------------------------------------------------------------------------------------------判断结束
	}
	//-------------颜色 转换结束-----------------------------------------------------------------
	
	msgRickText->adaptRenderers();

	CCSize nRenderSize;
	nRenderSize = msgRickText->getRenderSize();
	//msgRickText->setSize(nRenderSize);
	//nMapSize.width+10 nMapSize.width+msgRickText->getContentSize().width/2+10,nMapSize.height-msgRickText->getContentSize().height/2-3)
	msgRickText->setPosition(ccp(nMapSize.width+10, nMapSize.height - nRenderSize.height - 2));//-(nMapSize.height-nRenderSize.height)/2
	pcurFlyMsgPoint =msgRickText->getPosition();
	msgRickText->setTag(2);
	clipper->addChild(msgRickText);

    CCLOG("KuiFlyDialog pMsg 596: %s", pMsg->sMsg);
    CCLOG("KuiFlyDialog pMsg 597: %s", translate(pMsg->sMsg).c_str());
	t_sprintf(pMsg->sMsg, "%s", pMsg->sMsg);
	AddMessage(pMsg,0,0,nKind);
	m_fAngle=0.0f;
	schedule(schedule_selector(KuiFlyDialog::onUpdatePosition),0.0f);
	m_bScrolling = false;
}


void KuiFlyDialog::onUpdatePosition(float dt)
{
	//角度增加1.0f  
	//if (isShowEnd) return;
	//return;

	m_fAngle += 2.0f;
	if (msgRickText)
	{  
		CCPoint ntempXpos;
			ntempXpos.x = pcurFlyMsgPoint.x-m_fAngle;
		  //  ntempXpos.y = pcurFlyMsgPoint.y;
		if  (ntempXpos.x<=(0-msgRickText->getContentSize().width+10))  // m_origin.x
		{//飞出剪裁器的范围 就消失了 。。。。当前信息已经显示完毕
			isShowEnd=true;
			m_fAngle=0.0f;
			ntempXpos.x=pcurFlyMsgPoint.x;  //恢复原来位置
		}
		msgRickText->setPositionX(ntempXpos.x);
	}
}



// 清除所有的消息
void KuiFlyDialog::Clear()
{
	//m_IniFile.Clear();
	while (m_pHandling = m_pHead)
	{
		m_pHead = m_pHead->pNext;
		free (m_pHandling);		
	};
}


/*********************************************************************************
*功能：在队列中，寻找是否有符合显示条件的消息，使指针m_pHandling指向找到的消息
**********************************************************************************/
bool KuiFlyDialog::PickAMessage()
{
	m_pHandling = NULL;
	unsigned int	uCurrentTime = IR_GetCurrentTime();

	if (m_pHead == NULL)
	{
		/*if (ms_bEnableIdleMsg && uCurrentTime > m_uLastShowTime + m_uMaxIdleTime)
		{	//如果过了时间了，还没有新消息到，就随机在ini中选一条消息，插入队列中
			PickFromIni();   //随机消息
			if (m_pHandling = m_pHead)
				m_pHandling->uShowTimes++;
			//ASSERT(m_pHandling->nType == NEWSMESSAGE_NORMAL);
			m_uLastShowTime = uCurrentTime;	//对付从ini中也不能取到消息的情况
		}*/
		//ccMessageBox_new("NULL","MSGMULL");
		return NULL;
	}
	else
	{
		KXinNewsMessageNode* pNode = m_pHead;
		while(pNode)
		{
			bool bTobeFree = false;
			if (pNode->nType == NEWSMESSAGE_NORMAL)
			{
				m_pHandling = pNode;
				if ((++pNode->uShowTimes) > MAX_NORMAL_SHOW_TIMES)
					bTobeFree = true;
			}
			else if (pNode->nType == NEWSMESSAGE_SHUIJI)
			{
				m_pHandling = pNode;
				if ((++pNode->uShowTimes) > MAX_NORMAL_SHOW_TIMES)  //显示的次数
					bTobeFree = true;
			}
			else if (pNode->nType == NEWSMESSAGE_COUNTING)
			{
				m_pHandling = pNode;
				if (uCurrentTime - pNode->uStartTime >= pNode->uTime)
					bTobeFree = true;
			}
			/*else if (uCurrentTime > pNode->uLastShowTime + m_uShowInterval)
			{
				m_pHandling = pNode;
				if ((unsigned int)time(NULL) >= pNode->uTime)
					bTobeFree =  true;	//限时消息到时了，消灭它
				else
					pNode->uLastShowTime = uCurrentTime;
			}*/
			else
			{
				pNode = pNode->pNext;
				free(SeparateMsg());
				continue;
			}

			if (bTobeFree == false)
			{
				isShowEnd=false;

				if(msgRickText)
				{
                   msgRickText->removeAllElement();
				   
				   //nMapSize.width =400;
				   //nMapSize.height=20;
				   ccColor3B ccContColor={255,255,255};
				   switch(m_pHandling->uColorModel)
				   {
				   case 1:
					   {
                           ccContColor = Color3B::YELLOW;
					   }
					   break;
				   case 2:
					   {
						   ccContColor = Color3B::GREEN;
					   }
					   break;
				   default:
					    ccContColor = Color3B::YELLOW;
					   break;
				   }
				  /* RichElementText* Msg;
				   Msg = RichElementText::create(1,ccContColor,255,m_pHandling->sMsg,_language_FontPath,__FontSize); 

				   msgRickText->pushBackElement(Msg);*/
				   int m_nWidth, m_nHeight, nFrams;
				   CCTexture2D *bgCur = NULL;
				   SPRFRAMSINFO nSprInfo;
				   ZeroMemory(&nSprInfo, sizeof(nSprInfo));

				  // ccColor3B ccContColor = Color3B::WHITE;
				   std::string nTempContent = m_pHandling->sMsg;
				   int  nLength = nTempContent.length();
				   std::string nFirstContent = "";
				   std::string nNxetContent = "";
				   std::string nPicPsth = "";

				   int n = 0;
				   size_t startpos = std::string::npos;
				   int k = 0;
				   do
				   {
					   if (k >= nLength) break;
					   startpos = nTempContent.find("(:", k);
					   if (startpos != std::string::npos)
					   {
						   nFirstContent = nTempContent.substr(k, startpos - k);        //前面的内容

						   if (!nFirstContent.empty())
						   {
							   //-------------------------------------------------------------------------------------------前面部分判断开始	
							   char nPath[512];
							   int n = 0, nLength_f = nFirstContent.length();
							   std::string nFirstContent_f = "", nNxetContent_f = "", _strColor = "";
							   //col
							   size_t startpos_f = std::string::npos;
							   do
							   {
								   if (n >= nLength_f) break;
								   startpos_f = nFirstContent.find("<c=", n);//<col=1>xxxxx<col>
								   if (startpos_f != std::string::npos)
								   {
									   nFirstContent_f = nFirstContent.substr(n, startpos_f - n);        //前面的内容
									   if (!nFirstContent_f.empty())
									   {
										   t_sprintf(nPath, "%s", nFirstContent_f.c_str());
										   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
										   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										   if (Msg)
											   msgRickText->pushBackElement(Msg);
									   }
									   size_t endpos_f = nFirstContent.find(">", startpos_f);         //继续向前寻找 
									   std::string  _strColorContent = "";
									   if (endpos_f != std::string::npos)
									   {//找到了'>' 这个 颜色编号 
										   n = endpos_f + 1; //下个循环重这个位置开始
										   _strColor = nFirstContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称

										   unsigned int colorIndex = 7;

										   if (!_strColor.empty())
										   {
											   int nColorIndex = -1;
											   nColorIndex = getColorIndex(_strColor);
											   if (nColorIndex > -1)
												   colorIndex = nColorIndex;
											   else
											   {//没有的就是数字标示
												   char nTenpChr[32];
												   t_sprintf(nTenpChr, "%s", _strColor.c_str());
												   colorIndex = g_Atoui(nTenpChr);
											   }
										   }

										   if (colorIndex >= s_nColorCount) colorIndex = 7;
										   if (colorIndex < 0) colorIndex = 7;

										   ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

										   //还要继续前行 查找<col>
										   size_t endpos_f_f = nFirstContent.find("<c>", n);
										   if (endpos_f_f != std::string::npos)
										   {//找到了颜色结束符号 需要改变颜色的 字符串 
											   _strColorContent = nFirstContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

											   n = endpos_f_f + 3; //下个循环重这个位置开始

											   if (!_strColorContent.empty())
											   {
												   t_sprintf(nPath, "%s", _strColorContent.c_str());
												   RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
												   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
												   if (Msg)
													   msgRickText->pushBackElement(Msg);
											   }
										   }
										   else
										   {//如果没有找到 '<c>'
											   _strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
											   t_sprintf(nPath, "%s", _strColorContent.c_str());
											   RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
											   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											   if (Msg)
												   msgRickText->pushBackElement(Msg);
											   break;
										   }
									   }
									   else
									   {//如果没有找到'>'  就 去掉
										   _strColorContent = nFirstContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
										   if (!_strColorContent.empty())
										   {
											   t_sprintf(nPath, "%s", _strColorContent.c_str());
											   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
											   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											   if (Msg)
												   msgRickText->pushBackElement(Msg);
										   }
										   break;
									   }
								   }
								   else
								   {//没有找到
									   if (n)
									   {
										   nNxetContent_f = nFirstContent.substr(n, nLength_f);  //剩下的文本
										   if (!nNxetContent_f.empty())
										   {
											   // char nPath[128];
											   t_sprintf(nPath, "%s", nNxetContent_f.c_str());
											   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
											   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											   if (Msg)
												   msgRickText->pushBackElement(Msg);
										   }
									   }
									   break;
								   }
							   } while (1);


							   if (!n)
							   {//完全没有 颜色代码的 直接增加了
								   t_sprintf(nPath, "%s", nFirstContent.c_str());
								   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								   if (Msg)
									   msgRickText->pushBackElement(Msg);
							   }
						   }
						   //-------------------------------------------------------------------------------------------前面部分判断结束				
						   size_t endpos = nTempContent.find(")", startpos);         //继续向前寻找 
						   if (endpos != std::string::npos)
						   {
							   k = endpos + 1; //下个循环重这个位置开始
							   nPicPsth = nTempContent.substr(startpos + 2, endpos - startpos - 2); //提取出来的pic路径
							   char nPath[128];
							   t_sprintf(nPath, "%s", "\\spr\\ui3\\表情\\%s.spr", nPicPsth.c_str());
							   if (strstr(nPath, ".spr"))
							   {
								   //g_StrLower(nPath);
								   bgCur = _getinidata.findinidata_one(nPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
								   if (bgCur)
								   {
									   int nFrams = nSprInfo.mFrams - 1;
									   bgCur = _getinidata.findinidata_one(nPath, nFrams, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);

									   RichElementImage* Pic = RichElementImage::create(2, Color3B::WHITE, 255, bgCur);
									   if (Pic)
									   {
										   Pic->setTextureType(1);
										   msgRickText->pushBackElement(Pic);
									   }
								   }
							   }
						   }
							else
								break;			   
					   }
					   else
					   {//到了最后一个 没有找到了就跳出了
						   if (k)
						   {
							   nNxetContent = nTempContent.substr(k, nLength);  //剩下的文本
							   if (!nNxetContent.empty())
							   {
								   //-------------------------------------------------------------------------------------------后面部分判断开始
								   char nPath[512];
								   int n = 0, nLength_f = nNxetContent.length();
								   std::string nNxetContent_f = "", nNxetContent_f_f = "", _strColor = "";
								   //col
								   size_t startpos_f = std::string::npos;
								   do
								   {
									   if (n >= nLength_f) break;
									   startpos_f = nNxetContent.find("<c=", n);//<col=1>xxxxx<col>
									   if (startpos_f != std::string::npos)
									   {
										   nNxetContent_f = nNxetContent.substr(n, startpos_f - n);        //前面的内容
										   if (!nNxetContent_f.empty())
										   {
											   t_sprintf(nPath, "%s", nNxetContent_f.c_str());
											   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
											   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											   if (Msg)
												   msgRickText->pushBackElement(Msg);
										   }
										   size_t endpos_f = nNxetContent.find(">", startpos_f);         //继续向前寻找 
										   std::string  _strColorContent = "";
										   if (endpos_f != std::string::npos)
										   {//找到了'>' 这个 颜色编号 
											   n = endpos_f + 1; //下个循环重这个位置开始
											   _strColor = nNxetContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称
											   unsigned int colorIndex = 7;

											   if (!_strColor.empty())
											   {
												   int nColorIndex = -1;
												   nColorIndex = getColorIndex(_strColor);
												   if (nColorIndex > -1)
													   colorIndex = nColorIndex;
												   else
												   {//没有的就是数字标示
													   char nTenpChr[32];
													   t_sprintf(nTenpChr, "%s", _strColor.c_str());
													   colorIndex = g_Atoui(nTenpChr);
												   }
											   }

											   if (colorIndex >= s_nColorCount) colorIndex = 7;
											   if (colorIndex < 0) colorIndex = 7;

											   ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

											   //还要继续前行 查找<col>
											   size_t endpos_f_f = nNxetContent.find("<c>", n);
											   if (endpos_f_f != std::string::npos)
											   {//找到了颜色结束符号 需要改变颜色的 字符串 
												   _strColorContent = nNxetContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

												   n = endpos_f_f + 3; //下个循环重这个位置开始
												   if (!_strColorContent.empty())
												   {
													   t_sprintf(nPath, "%s", _strColorContent.c_str());

													   RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
													   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
													   if (Msg)
														   msgRickText->pushBackElement(Msg);
												   }
											   }
											   else
											   {//如果没有找到 '<c>'
												   _strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
												   t_sprintf(nPath, "%s", _strColorContent.c_str());
												   RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
												   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
												   if (Msg)
													   msgRickText->pushBackElement(Msg);
												   break;
											   }
										   }
										   else
										   {//如果没有找到'>'  就 去掉
											   _strColorContent = nNxetContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
											   if (!_strColorContent.empty())
											   {
												   t_sprintf(nPath, "%s", _strColorContent.c_str());
												   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
												   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
												   if (Msg)
													   msgRickText->pushBackElement(Msg);
											   }
											   break;
										   }
									   }
									   else
									   {//没有找到
										   if (n)
										   {
											   nNxetContent_f_f = nNxetContent.substr(n, nLength_f);  //剩下的文本
											   if (!nNxetContent_f_f.empty())
											   {
												   // char nPath[128];
												   t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
												   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
												   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
												   if (Msg)
													   msgRickText->pushBackElement(Msg);
											   }
										   }
										   break;
									   }
								   } while (1);


								   if (!n)
								   {//完全没有 颜色代码的 直接增加了
									   t_sprintf(nPath, "%s", nNxetContent.c_str());
									   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
									   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									   if (Msg)
										   msgRickText->pushBackElement(Msg);
								   }
								   //-------------------------------------------------------------------------------------------后面部分判断结束	
							   }
						   }
						   break;
					   }

				   } while (1);  // end do

				   if (!k)
				   {//如果没有这个 就直接查找就可以了
					//-------------------------------------------------------------------------------------------判断开始
					   char nPath[512];
					   int n = 0, nLength_f = nLength;//nTempContent.length();
					   std::string nNxetContent_f = "", nNxetContent_f_f = "", _strColor = "";
					   //col
					   size_t startpos_f = std::string::npos;
					   do
					   {
						   if (n >= nLength_f) break;
						   startpos_f = nTempContent.find("<c=", n);//<col=1>xxxxx<col>
						   if (startpos_f != std::string::npos)
						   {
							   nNxetContent_f = nTempContent.substr(n, startpos_f - n);        //前面的内容
							   if (!nNxetContent_f.empty())
							   {
								   t_sprintf(nPath, "%s", nNxetContent_f.c_str());
								   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								   if (Msg)
									   msgRickText->pushBackElement(Msg);
							   }
							   size_t endpos_f = nTempContent.find(">", startpos_f);         //继续向前寻找 
							   std::string  _strColorContent = "";
							   if (endpos_f != std::string::npos)
							   {//找到了'>' 这个 颜色编号 
								   n = endpos_f + 1; //下个循环重这个位置开始
								   _strColor = nTempContent.substr(startpos_f + 3, endpos_f - startpos_f - 3); //提取出来的物品的名称
								   unsigned int colorIndex = 7;

								   if (!_strColor.empty())
								   {
									   int nColorIndex = -1;
									   nColorIndex = getColorIndex(_strColor);
									   if (nColorIndex > -1)
										   colorIndex = nColorIndex;
									   else
									   {//没有的就是数字标示
										   char nTenpChr[32];
										   t_sprintf(nTenpChr, "%s", _strColor.c_str());
										   colorIndex = g_Atoui(nTenpChr);
									   }
								   }

								   if (colorIndex >= s_nColorCount) colorIndex = 7;
								   if (colorIndex < 0) colorIndex = 7;

								   ccColor3B ccStrtColor = ccc3(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);


								   //还要继续前行 查找<col>
								   size_t endpos_f_f = nTempContent.find("<c>", n);
								   if (endpos_f_f != std::string::npos)
								   {//找到了颜色结束符号 需要改变颜色的 字符串 
									   float nDis = endpos_f_f - n;
									   _strColorContent = nTempContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

									   n = endpos_f_f + 3; //下个循环重这个位置开始
									   if (!_strColorContent.empty())
									   {
										   t_sprintf(nPath, "%s", _strColorContent.c_str());

										   RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
										   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										   if (Msg)
											   msgRickText->pushBackElement(Msg);
									   }
								   }
								   else
								   {//如果没有找到 '<c>'
									   _strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									   t_sprintf(nPath, "%s", _strColorContent.c_str());
									   RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
									   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									   if (Msg)
										   msgRickText->pushBackElement(Msg);
									   break;
								   }
							   }
							   else
							   {//如果没有找到'>'  就 去掉
								   _strColorContent = nTempContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
								   if (!_strColorContent.empty())
								   {
									   t_sprintf(nPath, "%s", _strColorContent.c_str());
									   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
									   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									   if (Msg)
										   msgRickText->pushBackElement(Msg);
								   }
								   break;
							   }
						   }
						   else
						   {//没有找到
							   if (n)
							   {
								   nNxetContent_f_f = nTempContent.substr(n, nLength_f);  //剩下的文本
								   if (!nNxetContent_f_f.empty())
								   {
									   // char nPath[128];
									   t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
									   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
									   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									   if (Msg)
										   msgRickText->pushBackElement(Msg);
								   }
							   }
							   break;
						   }
					   } while (1);


					   if (!n)
					   {//完全没有 颜色代码的 直接增加了
						   RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(m_pHandling->sMsg).c_str(), _language_FontPath, __FontSize);
						   Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						   if (Msg)
							   msgRickText->pushBackElement(Msg);
					   }
					   //-------------------------------------------------------------------------------------------判断结束
				   }  //end if (!k)

				   msgRickText->adaptRenderers();
				   CCSize nRenderSize;
				   nRenderSize = msgRickText->getRenderSize();
				   //msgRickText->setSize(nRenderSize);
				   msgRickText->setPosition(ccp(nMapSize.width+10,nMapSize.height-nRenderSize.height-2));
				   pcurFlyMsgPoint =msgRickText->getPosition();
				}
				break;
			}
			pNode = pNode->pNext;
			free(SeparateMsg());
		}
	}

	if (m_pHandling)
		isShowEnd=false;

	return (m_pHandling != NULL);
}


/*********************************************************************************
*功能：增加一条消息在队列中
**********************************************************************************/
bool KuiFlyDialog::AddMessage(KNewsMessage* pMsg, unsigned int uTime, unsigned int uTimeParam,int nColorModle)
{
	KXinNewsMessageNode *pNew = NULL;
	if (pMsg)
	{
		pNew = (KXinNewsMessageNode*)malloc(sizeof(KXinNewsMessageNode));
		if (pNew)
		{
			*(KNewsMessage*)pNew = *pMsg;
			pNew->uColorModel = nColorModle;
			pNew->uTime = uTime;
			pNew->uStartTime = uTimeParam;
			pNew->pNext = m_pHead; //原来的信息往后移
			m_pHead = pNew;        //
		}
	}
	return (pNew != NULL);
}
/*********************************************************************************
*功能：把m_pHandling指针所指的消息从链表中分离出来
**********************************************************************************/
KXinNewsMessageNode* KuiFlyDialog::SeparateMsg()
{
	KXinNewsMessageNode *pNode = m_pHandling;
	if(m_pHandling)
	{
		if (m_pHandling == m_pHead)
			m_pHead = m_pHead->pNext;
		else
		{
			pNode = m_pHead;
			while(pNode->pNext != m_pHandling)
			{
				pNode = pNode->pNext;
				//_ASSERT(pNode);
			}
			pNode->pNext = m_pHandling->pNext;
			pNode = m_pHandling;
		}
		m_pHandling = NULL;
		pNode->pNext = NULL;
	}
	return pNode;
}
// 把pNode所指的消息加到链表末端！
void KuiFlyDialog::AddToTail(KXinNewsMessageNode* pNode)
{
	if (pNode)
	{
		if (m_pHead)
		{
			KXinNewsMessageNode *pPrev = m_pHead;
			while(pPrev->pNext)
				pPrev = pPrev->pNext;
			pPrev->pNext = pNode;
		}
		else
			m_pHead = pNode;
	}
}


void     KuiFlyDialog::upListData(char *curMsg)
{
	/*msgObjSet	*pNode1 = NULL;
	pNode1 = (msgObjSet*)msgList.GetHead();
	while (pNode1)
	{
		pNode1 = (msgObjSet*)pNode1->GetNext();
	};

	if (pNode1 == NULL)
	{
		if ((pNode1 = new msgObjSet) == NULL)
		return;
		msgList.AddTail(pNode1);
	}*/
}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiFlyDialog::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiFlyDialog::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node= dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void KuiFlyDialog::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


CCRect KuiFlyDialog::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiFlyDialog::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	//CCTouch *touch = (CCTouch*)pTouches->anyObject();
	CCNode *clipper = ParentNode_Team->getChildByTag(1);
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, clipper->getContentSize().width, clipper->getContentSize().height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	//if (m_bScrolling)
	//   ccMessageBox_new("TEST","TEST");
	return nTouchBool; //如果返回false 就不传递给 当层的移动回调 需要手动从主层自定义移动改层 ....
}
//移动中
void KuiFlyDialog::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
    return;
	if (!m_bScrolling) return;
	__loopTime = MAX_LOOP_TIME;
	CCNode *clipper = ParentNode_Team->getChildByTag(1);
	CCPoint point = clipper->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff = ccpSub(point,m_lastPoint);
	CCNode *content = clipper->getChildByTag(2);//设置图片的位置
	content->setPosition(ccpAdd(content->getPosition(),diff));
	m_lastPoint = point;
}
//移动结束
void KuiFlyDialog::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{
	//if  (nPartNode)
	//	nPartNode->setVisible(true);

	if (!m_bScrolling) return;
	   m_bScrolling = false;

	__loopTime = MAX_LOOP_TIME;
}


void KuiFlyDialog::update(float delta)
{

	if (!g_GameWorld || !isOpen ||!g_pCoreShell)
	   return;

	if(m_pHandling)
	{	//有消息正在显示
		if (isShowEnd)
			AddToTail(SeparateMsg());	// 当前消息显示完毕,移到末尾去
	}

	if (m_pHandling == NULL)  //没有消息就显示随机消息
	{
		if (!PickAMessage())  //没有信息显示了 就关闭
			buttonCallBackFunc(NULL);
			//Reset();
	}

	return;
}

void KuiFlyDialog::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	return;
	if (g_GameWorld && isOpen && g_pCoreShell)
   {//层内绘画
   }
}
