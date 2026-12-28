//有按钮的　ｔａｌｋ　对话框
//
#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "Kuigive.h"
#include "../engine/Text.h"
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
#include "../gamecore/KSkillManager.h"
#include "../gamecore/KItem.h"
#include "../gameui/KuiItemdesc.h"
#include "../gameui/KuiWarnInfo.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

Kuigive::Kuigive()
{
	isOpen = false;
	colorLayer        = NULL;
	//red               = NULL;
	ParentNode_Item   = NULL;
	ParentNode_Give   = NULL;
	m_StartPos.x=0;
	m_StartPos.y=0;
	m_StartPos_g.x = 0;
	m_StartPos_g.y = 0;
	btnBackPic = NULL;
	m_nItemNumObjects = 0;
	m_ngiveItemNumObjects = 0;
	m_ItemData.clear();
	m_giveItemData.clear();
	m_nIstrue = false;
	nstrCurSelItemKey = "";
	inCurGiveItemKey  = "";
	m_descPadIsOpen = false;
	m_giveNum = 0;
	m_itemNum = 0;
	m_nNeed   = 0;
	nBakChickTime = 0;
	m_nMoney =0;
	m_nXu    =0;
	itemBox = NULL;
	giveBox = NULL;
}

Kuigive::~Kuigive()
{
	isOpen = false;
	colorLayer = NULL;
	//if (red)
	//	red->release();

	m_ItemData.clear();
	m_giveItemData.clear();
}

//创建确定弹出框
Kuigive * Kuigive::create(char * strTitel,char *pContent,int nNum,char* pszCallback,char* pszError,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	Kuigive * popLayer = Kuigive::create();
	popLayer->m_nNeed = nNum;  //是执行脚本类型 kind  还是不执行脚本
	t_sprintf(popLayer->m_Callback,"%s",pszCallback);
	t_sprintf(popLayer->m_Error,"%s",pszError);
	popLayer->addDialogData(strTitel,pContent);
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


//初始化
bool Kuigive::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName,"\\Spr\\Ui3\\给予界面\\给予.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size   = contentSize;
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2-m_size.width/2,origin.y+visibleSize.height/2));
	m_origin = spriteBox->getPosition();

	this->addChild(spriteBox);
	
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                     //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void Kuigive::addDialogData(char * strTitel,char *pContent)
{
	if  (!g_pCoreShell) return;

	g_pCoreShell->ClearClientRoom(room_give);

	CCSize nSize;
	nSize.width =150;
	nSize.height=100;

	m_StartPos.x =m_size.width+25;    //+ITEM_CELL_SIZE/2;
	m_StartPos.y =72+26;              //+ITEM_CELL_SIZE/2;

	m_StartPos_g.x =22;
	m_StartPos_g.y =192;
	
	char nTempStr[128];
	ParentNode_Give =CCNode::create();
	ParentNode_Item =CCNode::create();
	ParentNode_Item->setPosition(ccp(0,0));
	ParentNode_Give->setPosition(ccp(0,0));
	ParentNode_ItemEx->addChild(ParentNode_Item);
	ParentNode_ItemEx->addChild(ParentNode_Give);

	/*t_sprintf(nTempStr,strTitel);
	LabelTTF *ptextLabel = LabelTTF::create(UTEXT(nTempStr,1).c_str(),_language_FontPath,14,nSize,kCCTextAlignmentCenter);//Arial
	ptextLabel->setColor(Color3B::YELLOW);
	ptextLabel->setPosition(ccp(m_size.width/2,20));
	ParentNode_ItemEx->addChild(ptextLabel);*/

	//t_sprintf(nTempStr,pContent);
	ccColor3B ccContColor=Color3B::YELLOW;
	CCSize nRenderSize;
	nRenderSize.width  = m_size.width-40;
	nRenderSize.height = 12;
	RichText  * chatRickText = RichText::create(); //WithParentSize(nParentSize);
	chatRickText->setSize(nRenderSize);
	chatRickText->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
	chatRickText->setAnchorPoint(ccp(0,0));

	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	std::string nTempContent = pContent;
	int  nLength = nTempContent.length();
	std::string nFirstContent = "";
	std::string nNxetContent  = "";
	std::string nPicPsth  = "";
	
	int n=0;
	size_t startpos=std::string::npos;
	int k=0;
	//111<img=222.spr>333<img=444.spr>123456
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
					     char nPath[256];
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
											 RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,12); 
											 if (Msg)
												 chatRickText->pushBackElement(Msg);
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
													  RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,12);
													  if (Msg)
														  chatRickText->pushBackElement(Msg);
												  }
											 }
											 else
											 {//如果没有找到 '<c>'
												      _strColorContent = nFirstContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
													 t_sprintf(nPath,"%s",_strColorContent.c_str());
													 RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,12);
													 if (Msg)
														 chatRickText->pushBackElement(Msg);
													 break;
											 }
									   }
									   else
									   {//如果没有找到'>'  就 去掉<c=x
											_strColorContent = nFirstContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
											if(!_strColorContent.empty())
											{
												t_sprintf(nPath,"%s",_strColorContent.c_str());
												RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,12);
												if (Msg)
													chatRickText->pushBackElement(Msg);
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
											 RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,12);
											 if (Msg)
												 chatRickText->pushBackElement(Msg);
										 }
									 }
									 break;
								 }
						 } while (1);


						 if  (!n)
						 {//完全没有 颜色代码的 直接增加了
							 t_sprintf(nPath,"%s",nFirstContent.c_str());
							 RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,12);
							 if (Msg)
								 chatRickText->pushBackElement(Msg);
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
								chatRickText->pushBackElement(Pic);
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
					char nPath[256];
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
								RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,12);
								if (Msg)
									chatRickText->pushBackElement(Msg);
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

										RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,12);
										if (Msg)
											chatRickText->pushBackElement(Msg);
									
										
									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, translate(nPath).c_str(),_language_FontPath,12);
									if (Msg)
										chatRickText->pushBackElement(Msg);
									break;
								}
							}
							else
							{//如果没有找到'>'  就 去掉<c=x
								_strColorContent = nNxetContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
								if(!_strColorContent.empty())
								{
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(nPath).c_str(),_language_FontPath,12);
									if (Msg)
										chatRickText->pushBackElement(Msg);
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
									RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,12); 
									if (Msg)
										chatRickText->pushBackElement(Msg);
								}
							}
							break;
						}
					} while (1);


					if  (!n)
					{//完全没有 颜色代码的 直接增加了
						t_sprintf(nPath,"%s",nNxetContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,12); 
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
//-------------------------------------------------------------------------------------------后面部分判断结束	
					/*char nPath[256];
					t_sprintf(nPath,"%s",nNxetContent.c_str());
					RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,12); 
					if (Msg)
						chatRickText->pushBackElement(Msg);*/
				}
			}
			break;
		}

	} while (1);

	if  (!k)
	{//如果没有这个 就直接查找就可以了
//-------------------------------------------------------------------------------------------判断开始
		char nPath[256];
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
					RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,12); 
					if (Msg)
						chatRickText->pushBackElement(Msg);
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

							RichElementText* Msg = RichElementText::create(2,ccStrtColor,255,translate(nPath).c_str(),_language_FontPath,12); 
							if (Msg)
								chatRickText->pushBackElement(Msg);
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath,"%s",_strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccStrtColor,255,translate(nPath).c_str(),_language_FontPath,12); 
						if (Msg)
							chatRickText->pushBackElement(Msg);
						break;
					}
				}
				else
				{//如果没有找到'>'  就 去掉<c=x
					_strColorContent = nTempContent.substr(startpos_f+4, nLength_f); //提取出来的物品的名称
					if(!_strColorContent.empty())
					{
						t_sprintf(nPath,"%s",_strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,12); 
						if (Msg)
							chatRickText->pushBackElement(Msg);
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
						RichElementText* Msg = RichElementText::create(2,ccContColor,255,translate(nPath).c_str(),_language_FontPath,12); 
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
				}
				break;
			}
		} while (1);


		if  (!n)
		{//完全没有 颜色代码的 直接增加了
		    //t_sprintf(nPath,"%s",nNxetContent.c_str());
			RichElementText* Msg = RichElementText::create(2,ccContColor,255, translate(pContent).c_str(),_language_FontPath,12);
			if (Msg)
				chatRickText->pushBackElement(Msg);
		}
//-------------------------------------------------------------------------------------------判断结束
	}
	nRenderSize = chatRickText->getRenderSize();
	chatRickText->setSize(nRenderSize);

	chatRickText->setRichTag(0);
	chatRickText->setRichString("");

	chatRickText->setPosition(ccp(20,m_size.height-105));
	ParentNode_ItemEx->addChild(chatRickText);


	//LabelTTF *pstrLabel = LabelTTF::create(UTEXT(nTempStr,1).c_str(),_language_FontPath,12,nSize,kCCTextAlignmentLeft);//Arial
	//pstrLabel->setColor(Color3B::YELLOW);
	//pstrLabel->setPosition(ccp(128/2+40,m_size.height-143));
	//ParentNode_ItemEx->addChild(pstrLabel);

	char ntitleStr[64];
	t_sprintf(ntitleStr, "%s", strTitel);
	LabelTTF *ptitLabel = LabelTTF::create(translate(ntitleStr).c_str(),_language_FontPath,12);//Arial
	ptitLabel->setPosition(ccp(m_size.width/2,m_size.height-80));
	ParentNode_ItemEx->addChild(ptitLabel);
	
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\道具\\道具面板3.spr");
	g_StrLower(nSprName);
//	int m_nWidth,m_nHeight,nFrams;
//	CCTexture2D *bgCur = NULL;
//	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	itemBox = CCSprite::createWithTexture(bgCur);
	//ParentNode_Item = spriteBox;
	m_size_item =itemBox->getContentSize();
	itemBox->setPosition(ccp(m_size.width+itemBox->getContentSize().width/2,origin.y+visibleSize.height/2-50));
	ParentNode_Item->addChild(itemBox);
	itemBoxSize = itemBox->getContentSize();

	pMoneyLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//Arial
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	pMoneyLabel->setPosition(ccp(m_size.width+60,100));
	ParentNode_ItemEx->addChild(pMoneyLabel,1);

	pXuLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//Arial
	pXuLabel->setAnchorPoint(ccp(0,0));
	pXuLabel->setPosition(ccp(m_size.width+60,78));
	ParentNode_ItemEx->addChild(pXuLabel,1);


	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\给予界面\\给予.spr");
	g_StrLower(nSprName);
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	giveBox = CCSprite::createWithTexture(bgCur);
	giveBox->setPosition(ccp(m_size.width/2,m_size.height/2));
	ParentNode_Give->addChild(giveBox);
	giveBoxSize = giveBox->getContentSize();
	/*btnBackPic = CCSprite::create("ui/btn_3.png");
	btnBackPic->setAnchorPoint(ccp(0,0));
	btnBackPic->setPosition(ccp(m_size.width,m_size.height/2-btnBackPic->getContentSize().height/2));
	ParentNode_ItemEx->addChild(btnBackPic);*/

	KUiObjAtRegion* pObjs = NULL;
	int nCount   = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

	m_nItemNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变
		for (int i = 0; i < nCount; ++i)
		{
			KUiDraggedObject no;
			no.uGenre = pObjs[i].Obj.uGenre;
			no.uId    = pObjs[i].Obj.uId;
			no.DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
			no.DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
			no.DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				/*m_ItemData[i].uGenre = pObjs[i].Obj.uGenre;
				m_ItemData[i].uId    = pObjs[i].Obj.uId;
				m_ItemData[i].nindex = i;
				m_ItemData[i].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
				m_ItemData[i].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
				m_ItemData[i].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
				m_ItemData[i].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
				m_ItemData[i].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带
				*/
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
				if  (Item[pObjs[i].Obj.uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if  (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,Item[pObjs[i].Obj.uId].GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth,m_nHeight,nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur==NULL)
						return;
					char nItemKey[64];
					t_sprintf(nItemKey,"item_%u",Item[pObjs[i].Obj.uId].GetID());
					std::string nKey =nItemKey;
					CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						//nItemSpr->setAnchorPoint(ccp(0,0));
						nItemSpr->setTagbyKey(nKey);
						ParentNode_Item->addChild(nItemSpr,1);

						if  (Item[pObjs[i].Obj.uId].GetGenre()!=item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack,"%d",Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0,0));
							stuckCountlabel->setPosition(ccp(0,0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel,1);
						}
					}
					//开始填充书库
					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_ItemData[nKey].uId    = pObjs[i].Obj.uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nKey].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
					m_ItemData[nKey].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
					m_ItemData[nKey].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

					ccColor4B color = ccc4(112, 128, 144, 150); //112, 128, 144
					//t_sprintf(nItemKey,"color_%d",i+1);
					strcat(nItemKey,"_color");
					std::string nColorKey = nItemKey;

					KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
					if  (!ncolorLayer)
					{
						CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
						ccColor4B _ccColor= ccc4(112, 128, 144, 150);
						CCSize _ccPointOffset= CCSizeMake(0,0);
						int nTempColor=0;
						if (Item[pObjs[i].Obj.uId].GetGenre()==item_equip)
						{
							if (Item[pObjs[i].Obj.uId].GetGoldId()>0)
							{
								if (Item[pObjs[i].Obj.uId].IsPlatina())
									nTempColor=3;//白金
								else
									nTempColor=2;//黄金
							}
							if (Item[pObjs[i].Obj.uId].IsPurple()) //紫装
								nTempColor=1;
						}

						ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(Kuigive::layerCallBakc));
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0,0));
						ParentNode_Item->addChild(ncolorLayer,0);
					}

					//CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nColorKey);
					//if (!bgcolorLayer)
					//{
					//	bgcolorLayer = CCLayerColor::create(color);//颜色层
					//    //bgcolorLayer->setPosition(CCPointMake(0,0));
					//	bgcolorLayer->setAnchorPoint(ccp(0,0));
					//	CCSize bgsize;
					//	bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
					//	bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
					//    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
					//	bgcolorLayer->setTagbyKey(nColorKey);
					//	ParentNode_Item->addChild(bgcolorLayer,0);
					//}

					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					
					nItemSpr->setPosition(ccp(nCurX,m_size_item.height-nCurY));
					//颜色层
					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					//bgcolorLayer->setPosition(ccp(nCurX,m_size_item.height-nCurY));
					ncolorLayer->setDialogPosition(ccp(nCurX,m_size_item.height-nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId    = no.uId;
					Obj.Region.h   = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_TAKE_WITH;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
					//if (eProp == IIEP_NORMAL) //可用
					//else 
					if (eProp == IIEP_NOT_USEABLE)  //不可用
					{
						/*ccColor3B color_ = ccc3(128, 0, 0);
						bgcolorLayer->setColor(color_);*/
						ccColor4B color_ = ccc4(128, 0, 0,125);
						ncolorLayer->setDialogColor(color_);
					}
					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
				}
			}
		}
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}

	//ccColor4B color = ccc4(112, 128, 144, 150);
	//colorLayer = CCLayerColor::create(color);//颜色层
	//colorLayer->setPosition(CCPointMake(0,0));
	//colorLayer->setContentSize(CCSizeMake(0,0));//设置和窗口的大小
	//ParentNode_Item->addChild(colorLayer,1000);
	//创建一个动作 改变精灵颜色
	//red = CCTintBy::create(0.2,0,-255,-255);//持续时间+颜色 
	//red->retain();
}

void  Kuigive::layerCallBakc(CCNode *pNode)
{

}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void Kuigive::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\特殊对话条\\输入文字条－确定.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	CCPoint nStartPos;
	nStartPos.x = m_size.width/2+20;
	nStartPos.y = m_size.height/2;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_ok_btn_confirm_normal =  CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_ok_btn_confirm_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(Kuigive::okCallBackFunc));
	okConfirm->setPosition(ccp(-38,0));
	//关闭
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\特殊对话条\\输入文字条－取消.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(Kuigive::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(38,0));

	//开始增加操作按钮
	CCSprite * sprite_fanzhi_normal =  CCSprite::create("ui/btn/fz01.png");
	CCSprite * sprite_fanzhi_select = CCSprite::create("ui/btn/fz02.png");
	CCMenuItemSprite * fanzhiConfirm = CCMenuItemSprite::create(sprite_fanzhi_normal, sprite_fanzhi_select, this, menu_selector(Kuigive::btnCallBackFunc_fangzhi));
	fanzhiConfirm->setPosition(ccp(m_size.width/2+38,0));

	CCSprite * sprite_quxia_normal =  CCSprite::create("ui/btn/qx01.png");
	CCSprite * sprite_quxia_select = CCSprite::create("ui/btn/qx02.png");
	CCMenuItemSprite * quxiaConfirm = CCMenuItemSprite::create(sprite_quxia_normal, sprite_quxia_select, this, menu_selector(Kuigive::btnCallBackFunc_quxia));
	quxiaConfirm->setPosition(ccp(m_size.width/2+38+sprite_quxia_normal->getContentSize().width,0));
	//CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\图标\\zenglibtn.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_zhengli_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * zhengliConfirm = CCMenuItemSprite::create(sprite_zhengli_normal, sprite_zhengli_select, this, menu_selector(Kuigive::zhengCallBackFunc));
	zhengliConfirm->setPosition(ccp(m_size.width/2+35+sprite_quxia_normal->getContentSize().width*2,0));
	
	
	CCMenu * menu = CCMenu::create(okConfirm,closeConfirm,fanzhiConfirm,quxiaConfirm,zhengliConfirm,NULL);

	menu->setPosition(ccp(m_size.width/2,45)); //菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里
}


void Kuigive::zhengCallBackFunc(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
	}

	char str[128] = { 0 };

	if  (m_ItemData.count(nstrCurSelItemKey)<=0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}
	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

	if (nBakChickTime>0 && nCurChicktime-nBakChickTime<=2)
	{//间隔２秒
		//nBakChickTime = nCurChicktime;
		t_sprintf(str, "%s", translate(strCoreInfo["Item_To_Many_Interact_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}

	nBakChickTime = nCurChicktime;

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_equipment); 
}


void Kuigive::okCallBackFunc(CCObject * pSender)
{
	if (g_pCoreShell)
	{
		//		m_nNum = m_ItemBox.GetObjectNum();
		KUiDraggedObject pObj;
		PLAYER_GIVEUI pUI;
		//char ngiveKey[32];
		ZeroMemory(&pUI,sizeof(pUI));
		int i=0;
		_giveItemData::iterator it_g;
		for(it_g = m_giveItemData.begin(); it_g != m_giveItemData.end(); ++it_g)
		{
			if (it_g->second.uId>0 && it_g->second.uId<MAX_ITEM)
			{
                pUI.uId[i] = it_g->second.uId;
				i++;
			}
			//m_giveItemData.erase(it_g); //itit->second.nindex
		}
		/*for (int i = 0;i <MAX_GIVE_COUNT;i++)
		{
			t_sprintf(ngiveKey,"key_%d",i+1);
			std::string _giveKey =ngiveKey;
			if (i < m_giveNum && m_giveItemData[_giveKey].uId>0 && m_giveItemData[_giveKey].uId<MAX_ITEM)
			{
				//m_ItemBox.GetObjectById(pObj,i);
				pUI.uId[i] = m_giveItemData[_giveKey].uId;
			}
			else
			{
				pUI.uId[i] = 0;
			}

		}*/
#ifdef WIN32
		snprintf(pUI.m_Callback,sizeof(pUI.m_Callback)-1,"%s",m_Callback);
		//sprintf(pUI.m_Callback,"%s",m_Callback);  //回调函数
		snprintf(pUI.m_Error,sizeof(pUI.m_Error)-1,"%s",m_Error);
		//sprintf(pUI.m_Error,"%s",m_Error);        //错误信息
#else
		snprintf(pUI.m_Callback,sizeof(pUI.m_Callback),"%s",m_Callback);
		snprintf(pUI.m_Error,sizeof(pUI.m_Error),"%s",m_Error);
#endif
		if (m_nNeed)
		{//有数量
			//if (strcmp(m_Callback, "sysqianghua") == 0)     //系统强化回调函数
			if (g_StrCmp(m_Callback, "sysqianghua"))
				g_pCoreShell->OperationRequest(GOI_GIVE_ITEM_QIANG,(unsigned long)&pUI,m_giveNum);
			else
				g_pCoreShell->OperationRequest(GOI_GIVE_ITEM_BACK,(unsigned long)&pUI,m_giveNum);
		}
		else
		{
			g_pCoreShell->OperationRequest(GOI_GIVE_ITEM_NOBACK,(unsigned long)&pUI,m_giveNum);
		}
	}
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

void Kuigive::btnCallBackFunc_fangzhi(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  
		m_descPadIsOpen = false;
		this->removeChildByTag(1001,true);
	}

	if  (m_ItemData.count(nstrCurSelItemKey)<=0)
	{

		this->addChild(KuiWarnInfo::ccMessageBox_new("请选择一个物品","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}
	if  (m_ItemData[nstrCurSelItemKey].uId<=0 || m_ItemData[nstrCurSelItemKey].uId>=MAX_ITEM)
	{

		this->addChild(KuiWarnInfo::ccMessageBox_new("该物品不能放置","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);
	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数
	if (nBakChickTime>0 && nCurChicktime-nBakChickTime<=2)
	{//间隔２秒

		this->addChild(KuiWarnInfo::ccMessageBox_new("放置的太频繁了","提示"),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}
	nBakChickTime = nCurChicktime;

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_ItemData[nstrCurSelItemKey].uGenre;
	Obj.Obj.uId       = m_ItemData[nstrCurSelItemKey].uId;
	Obj.Region.h      = m_ItemData[nstrCurSelItemKey].DataX;
	Obj.Region.v      = m_ItemData[nstrCurSelItemKey].DataY;
	Obj.Region.Width  = m_ItemData[nstrCurSelItemKey].DataW;
	Obj.Region.Height = m_ItemData[nstrCurSelItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_TAKE_WITH;
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_give); 
	//g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(long)(&Obj),room_immediacy); 
}

void Kuigive::btnCallBackFunc_quxia(CCObject * pSender)
{
	if (m_descPadIsOpen)
	{  

	}

	char str[128] = { 0 };

	if  (inCurGiveItemKey=="" || m_giveItemData.count(inCurGiveItemKey)<=0)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Miss_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}
	if  (m_giveItemData[inCurGiveItemKey].uId<=0 || m_giveItemData[inCurGiveItemKey].uId>=MAX_ITEM)
	{
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}

	KUiPlayerGameTime	pInfo;
	memset(&pInfo, 0, sizeof(KUiPlayerGameTime));
	ZeroMemory(&pInfo,sizeof(pInfo));
	if (g_pCoreShell)
		g_pCoreShell->GetGameData(GDI_PLAYER_TIMEINFO, (long)&pInfo, 0);

	unsigned int nCurChicktime = pInfo.npTime;  //记录打开窗口的秒数

	if (nBakChickTime>0 && nCurChicktime-nBakChickTime<=2)
	{//间隔２秒
		//nBakChickTime = nCurChicktime;
		t_sprintf(str, "%s", translate(strCoreInfo["Item_To_Many_Interact_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
		return;
	}

	nBakChickTime = nCurChicktime;

	KUiObjAtContRegion	Obj;
	Obj.Obj.uGenre    = m_giveItemData[inCurGiveItemKey].uGenre;
	Obj.Obj.uId       = m_giveItemData[inCurGiveItemKey].uId;
	Obj.Region.h      = m_giveItemData[inCurGiveItemKey].DataX;
	Obj.Region.v      = m_giveItemData[inCurGiveItemKey].DataY;
	Obj.Region.Width  = m_giveItemData[inCurGiveItemKey].DataW;
	Obj.Region.Height = m_giveItemData[inCurGiveItemKey].DataH;
	Obj.eContainer    = UOC_ITEM_GIVE;

	/*char msg[64];
	t_sprintf(msg,"取下:x=%d,y=%d",Obj.Region.h,Obj.Region.v);
	ccMessageBox_new(msg,"取下");*/
	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_ADDITEM_CLIENT,(unsigned long)(&Obj),room_equipment);
}

//执行上层对象的回调函数，关闭弹出框
void Kuigive::buttonCallBackFunc(CCObject * pSender)
{

	if (g_pCoreShell)
	{
		KUiDraggedObject pObj;
		PLAYER_GIVEUI pUI;
		ZeroMemory(&pUI,sizeof(pUI));
		int i=0;
		_giveItemData::iterator it_q;
		for(it_q = m_giveItemData.begin(); it_q != m_giveItemData.end(); ++it_q)
		{
			if (it_q->second.uId>0 && it_q->second.uId<MAX_ITEM)
			{
				pUI.uId[i] = it_q->second.uId;
				i++;
			}
			//m_giveItemData.erase(it_g); //itit->second.nindex
		}
		//unsigned int uId[32];
		/*char ngiveKey[32];
		ZeroMemory(&ngiveKey,sizeof(ngiveKey));
		for (int i = 0;i < MAX_GIVE_COUNT;i++)
		{
			t_sprintf(ngiveKey,"key_%d",i+1);
			std::string _giveKey =ngiveKey;
			if (i < m_giveNum && m_giveItemData[_giveKey].uId>0 && m_giveItemData[_giveKey].uId<MAX_ITEM)
			{
				//m_ItemBox.GetObjectById(pObj,i);
				pUI.uId[i] = m_giveItemData[_giveKey].uId;
				//uId[i] = pObj.uId;
			}
			else
			{
				//uId[i] = 0;
				pUI.uId[i] = 0;
			}
		}*/

		t_sprintf(pUI.m_Callback,"%s",m_Callback);  //回调函数
		t_sprintf(pUI.m_Error,"%s",m_Error);        //错误信息

		if  (g_pCoreShell)
			g_pCoreShell->OperationRequest(GOI_GIVE_ITEM_FAIL,(unsigned long)(&pUI),m_giveNum);
	}

	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void Kuigive::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

void Kuigive::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
}

CCRect Kuigive::getGiveItem(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition();                      //这个因该是图内偏移
	rc.size       = pNode->getContentSize();                   //这个物品的宽度和高度
	rc.origin.x   = m_origin.x+ m_size.width+rc.origin.x+m_StartPos_g.x;      //起点最左边 + m_size.width-30
	rc.origin.y   = m_origin.y+ rc.origin.y+28*3+4;                            //最上边
	/*rc.origin.x   = giveBox->getPosition().x-giveBoxSize.width/2+rc.origin.x;
	rc.origin.y   = giveBox->getPosition().y-giveBoxSize.height/2+rc.origin.y;*/
	
	return rc;
}


CCRect Kuigive::getRectItem(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = ((KuiEffect *)pNode)->getDialogPosition(); //这个因该是图内偏移
	rc.size       = ((KuiEffect *)pNode)->getDialogSize();
	rc.origin.x   = m_origin.x+  m_size.width + rc.origin.x+22; //+22
	rc.origin.y   = m_origin.y+ + rc.origin.y+m_StartPos.y-14;    //-14

	/*rc.origin.x   = itemBox->getPosition().x-m_size_item.width/2+rc.origin.x;
	rc.origin.y   = itemBox->getPosition().y-m_size_item.height/2+rc.origin.y;*/
	return rc;rc;
}
//触摸函数onTouchBegan，返回true
bool Kuigive::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处 gl坐标系

	CCSprite * SkillNode =NULL;
	CCLayerColor *nCurColorlayer = NULL;
	KuiEffect *nCurColorlayer_i = NULL;
	bool isthis = false;
	//---屏幕坐标--->gl坐标----节点
	//CCPoint _touchPoint = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));

	_ItemData::iterator it;
	for( it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
	{
		if (it->second.uId>0 && it->second.uId<MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer_i = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
			t_sprintf(nKey,"item_%u",Item[it->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
			if  (nCurColorlayer_i)
			{//getDialogPosition  m_size.width+itemBox->getContentSize().width/2
				if (getRectItem(nCurColorlayer_i,0).containsPoint(location))
				//CCPoint _itemBoxPoint = ccp(itemBox->getPosition().x,itemBox->getPosition().y);//ParentNode_Item->convertToNodeSpace(nCurColorlayer_i->getDialogPosition());
				//CCPoint _itemPoint    = nCurColorlayer_i->getDialogPosition();
				//CCRect rect_i = CCRectMake(m_origin.x+m_size.width/2/*+_itemBoxPoint.x*/+_itemPoint.x,m_origin.y-m_size.height/2+/*_itemBoxPoint.y+*/_itemPoint.y,nCurColorlayer_i->getDialogSize().width,nCurColorlayer_i->getDialogSize().height);
				//if (rect_i.containsPoint(location))//如果在范围内 就可以拖动 location
				{//点中了
					if (SkillNode)
					{
						inCurGiveItemKey  ="";
						//SkillNode->runAction(red);
						SkillNode->setColor(Color3B::RED);
						m_ItemData[nItemKey].nRect  = getRectItem(nCurColorlayer_i,0);
						m_ItemData[nItemKey].nindex = -1;
						CCLayer * sDescLayer = KuiItemdesc::create(it->second,this,callfuncN_selector(Kuigive::closeItemPadCallback),ITEM_DESC_TPEY_SHOWMONEY);
						m_descPadIsOpen = true;
						//m_CurSelItemIndex = -1;//m_ItemData[i].uId;
						nstrCurSelItemKey =nItemKey;

						isthis = true;
						this->addChild(sDescLayer,2,1001);
					}
				}
				else
				{
					if (!isthis) //点中了,就不归零
					{
						nstrCurSelItemKey ="";
						inCurGiveItemKey  ="";
						//m_CurSelItemIndex = -1;
					}
					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //默认颜色
				}
			}
		}
	}
	//give点击
	isthis = false;
	_giveItemData::iterator its;
	for( its = m_giveItemData.begin(); its != m_giveItemData.end(); ++its)
	{
		if (its->second.uId>0 && its->second.uId<MAX_ITEM)
		{////重置某技能的加成
			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[its->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (CCLayerColor *)ParentNode_Give->getChildByTagKey(nColorKey);
			t_sprintf(nKey,"item_%u",Item[its->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite *)ParentNode_Give->getChildByTagKey(nItemKey);
			if  (nCurColorlayer)
			{
				//ccMessageBox_new("开始点击","开始点击");
				if (getGiveItem(nCurColorlayer,0).containsPoint(location))
				{//点中了
					//ccMessageBox_new("点中了","点中了");
					if (SkillNode)
					{
						//SkillNode->runAction(red);
						SkillNode->setColor(Color3B::RED);
						its->second.nRect  = getGiveItem(nCurColorlayer,0);
						/*char ngiveKey[32];
						ZeroMemory(&ngiveKey,sizeof(ngiveKey));
						t_sprintf(ngiveKey,"key_%d",its->second.nindex);
						std::string _giveKey =ngiveKey;*/
						inCurGiveItemKey     =nItemKey;

						CCLayer * sDescLayer = KuiItemdesc::create(its->second,this,callfuncN_selector(Kuigive::closeItemPadCallback),ITEM_DESC_TPEY_SHOWMONEY);
						m_descPadIsOpen = true;
						/*char msg[64];
						t_sprintf(msg,"位置:x=%d,y=%d",its->second.DataX,its->second.DataY);
						ccMessageBox_new(msg,"test");*/
						//m_CurSelItemIndex = -1;//m_ItemData[i].uId;
						//nstrCurSelItemKey =nItemKey;

						isthis = true;
						this->addChild(sDescLayer,2,1001);
					}
				}
				else
				{
					if (!isthis) //点中了,就不归零
					{
						inCurGiveItemKey ="";
					}
					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);           //默认颜色
				}
			}
		}
	}
	return true;
}

void Kuigive::UpdateGiveItem(KUiObjAtRegion* pItem, int bAdd)
{
	char str[128] = { 0 };

	if (pItem)
	{
		KUiDraggedObject Obj;
		Obj.uGenre = pItem->Obj.uGenre;
		Obj.uId    = pItem->Obj.uId;
		Obj.DataX  = pItem->Region.h;
		Obj.DataY  = pItem->Region.v;
		Obj.DataW  = pItem->Region.Width;
		Obj.DataH  = pItem->Region.Height;

		if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
		{
			//ccMessageBox_new("itemdata is error","itemgive");
			t_sprintf(str, "%s", translate(strCoreInfo["Item_Data_Error"].c_str()).c_str());
			this->addChild(KuiWarnInfo::ccMessageBox_new(str),ORDER_UI_DIALOD,OBJ_NODE_WARNING);
			return;
		}

		if (bAdd) //增加
		{
			//m_ItemBox.AddObject(&Obj,1);
			if (pItem->Obj.uId)
				m_giveNum++;

			AddGiveObject(&Obj,m_giveNum);

		}
		else      //减少
		{
			//ccMessageBox_new("itemdata is del","itemgive_u");
			if (pItem->Obj.uId)
				m_giveNum--;
			if  (m_giveNum<0)
				m_giveNum=0;

			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[Obj.uId].GetID());
			std::string nColorKey = nKey;
			ParentNode_Give->removeChildByTagKey(nColorKey,true);
			t_sprintf(nKey,"item_%u",Item[Obj.uId].GetID());
			std::string nItemKey = nKey;
			ParentNode_Give->removeChildByTagKey(nItemKey,true);
			m_giveItemData.erase(nItemKey); 
			/*_giveItemData::iterator it_g;
			for(it_g = m_giveItemData.begin(); it_g != m_giveItemData.end(); ++it_g)
			{
				if (it_g->second.uId>0 && it_g->second.uId<MAX_ITEM && it_g->second.uId ==Obj.uId)
				{
					it_g->second.uId = 0;
					it_g->second.nindex=0;
				}
					//m_giveItemData.erase(it_g); //itit->second.nindex
			}*/
		}
	}
	else
	{
		// ccMessageBox_new("itemdata is error","itemgive_u");
		t_sprintf(str, "%s", translate(strCoreInfo["Item_Data_Error"].c_str()).c_str());
		this->addChild(KuiWarnInfo::ccMessageBox_new(str), ORDER_UI_DIALOD, OBJ_NODE_WARNING);
		//	UpdateGiveItemData();
	}
}


void Kuigive::UpdateGiveItemData()
{
	inCurGiveItemKey ="";
	// memset(m_ItemData,0,sizeof(KuiSellItemdObject) * 60);
	_giveItemData::iterator it;
	for( it = m_giveItemData.begin(); it != m_giveItemData.end(); it++)
	{
		if (it->second.uId>0 && it->second.uId<MAX_ITEM)
		{
			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID());
			std::string nColorKey = nKey;
			ParentNode_Give->removeChildByTagKey(nColorKey,true);
			//nCurColorlayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nItemKey);
			t_sprintf(nKey,"item_%u",Item[it->second.uId].GetID());
			std::string nItemKey = nKey;
			//SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
			ParentNode_Give->removeChildByTagKey(nItemKey,true);
		}
	}
	m_giveItemData.clear();

	KUiObjAtRegion* pObjs = NULL;
	int nCount    = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

	m_ngiveItemNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变
		for (int i = 0; i < nCount; i++)
		{
			KUiDraggedObject no;
			no.uGenre = pObjs[i].Obj.uGenre;
			no.uId    = pObjs[i].Obj.uId;
			no.DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
			no.DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
			no.DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
				if  (Item[pObjs[i].Obj.uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if  (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,Item[pObjs[i].Obj.uId].GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth,m_nHeight,nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur==NULL)
						return;
					char nItemKey[64];
					ZeroMemory(&nItemKey,sizeof(nItemKey));
					t_sprintf(nItemKey,"item_%u",Item[pObjs[i].Obj.uId].GetID());
					std::string nKey =nItemKey;
					CCSprite *nItemSpr = (CCSprite *)ParentNode_Give->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						//nItemSpr->setAnchorPoint(ccp(0,0));
						nItemSpr->setTagbyKey(nKey);
						ParentNode_Give->addChild(nItemSpr,1);

						if  (Item[pObjs[i].Obj.uId].GetGenre()!=item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack,"%d",Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0,0));
							stuckCountlabel->setPosition(ccp(0,0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel,1);
						}
					}
					//开始填充书库
					/*char ngiveKey[32];
					ZeroMemory(&ngiveKey,sizeof(ngiveKey));
					t_sprintf(ngiveKey,"key_%d",i+1);
					std::string _giveKey =ngiveKey;*/
					m_giveItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_giveItemData[nKey].uId    = pObjs[i].Obj.uId;
					m_giveItemData[nKey].nindex = i+1;
					m_giveItemData[nKey].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
					m_giveItemData[nKey].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
					m_giveItemData[nKey].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
					m_giveItemData[nKey].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
					m_giveItemData[nKey].nGenkind = UOC_ITEM_GIVE;  

					ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
					//t_sprintf(nItemKey,"color_%d",i+1);
					strcat(nItemKey,"_color");
					std::string nColorKey =nItemKey;
					CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Give->getChildByTagKey(nColorKey);
					if (!bgcolorLayer)
					{
						bgcolorLayer = CCLayerColor::create(color);//颜色层
						//bgcolorLayer->setPosition(CCPointMake(0,0));
						bgcolorLayer->setAnchorPoint(ccp(0,0));
						CCSize bgsize;
						bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
						bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
						bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
						bgcolorLayer->setTagbyKey(nColorKey);
						ParentNode_Give->addChild(bgcolorLayer,0);
					}

					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;

					nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
					//颜色层
					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId    = no.uId;
					Obj.Region.h   = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_GIVE;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
						GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
					//if (eProp == IIEP_NORMAL) //可用
					//else 
					if (eProp == IIEP_NOT_USEABLE)  //不可用
					{
						ccColor3B color_ = ccc3(128, 0, 0);
						bgcolorLayer->setColor(color_);
					}
					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
				}
			}
		}
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}
}

void Kuigive::UpdateItem(KUiObjAtRegion* pItem, int bAdd)
{
	if (pItem)
	{
		KUiDraggedObject Obj;
		Obj.uGenre = pItem->Obj.uGenre;
		Obj.uId    = pItem->Obj.uId;
		Obj.DataX  = pItem->Region.h;
		Obj.DataY  = pItem->Region.v;
		Obj.DataW  = pItem->Region.Width;
		Obj.DataH  = pItem->Region.Height;

		if  (Obj.uId<=0 || Obj.uId>=MAX_ITEM)
		{
			//ccMessageBox_new("数据有误","物品");
			return;
		}

		if (bAdd) //增加
		{
			//m_ItemBox.AddObject(&Obj,1);
			if (pItem->Obj.uId)
				m_itemNum ++;

			AddObject(&Obj,1);

		}
		else      //减少
		{
			if (pItem->Obj.uId)
				m_itemNum--;

			if  (m_itemNum<0)
				m_itemNum=0;

			char nKey[64];
			t_sprintf(nKey,"item_%u_color",Item[Obj.uId].GetID());
			std::string nColorKey = nKey;
			ParentNode_Item->removeChildByTagKey(nColorKey,true);
			t_sprintf(nKey,"item_%u",Item[Obj.uId].GetID());
			std::string nItemKey = nKey;
			ParentNode_Item->removeChildByTagKey(nItemKey,true);
			m_ItemData.erase(nItemKey);
		}
		//m_ItemBox.RemoveObject(&Obj);
		//UiSoundPlay(UI_SI_PICKPUT_ITEM);
		//UpdateData();
	}
	else //更新全部的物品
		UpdateItemData();
}

void Kuigive::UpdateItemData()
{
// m_CurSelItemIndex = -1;
   nstrCurSelItemKey ="";
  // memset(m_ItemData,0,sizeof(KuiSellItemdObject) * 60);
   _ItemData::iterator it;
   for( it = m_ItemData.begin(); it != m_ItemData.end(); it++)
   {
	   if (it->second.uId>0 && it->second.uId<MAX_ITEM)
	   {////重置某技能的加成
		   char nKey[64];
		   t_sprintf(nKey,"item_%u_color",Item[it->second.uId].GetID());
		   std::string nColorKey = nKey;
		   ParentNode_Item->removeChildByTagKey(nColorKey,true);
		   //nCurColorlayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nItemKey);
		   t_sprintf(nKey,"item_%u",Item[it->second.uId].GetID());
		   std::string nItemKey = nKey;
		   //SkillNode = (CCSprite *)ParentNode_Item->getChildByTagKey(nItemKey);
		   ParentNode_Item->removeChildByTagKey(nItemKey,true);
	   }
   }
   m_ItemData.clear();

	KUiObjAtRegion* pObjs = NULL;
	int nCount    = g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, 0, 0); //得到随身带物品的数量

	m_nItemNumObjects = nCount;

	if (nCount == 0)
		return;

	if (pObjs = (KUiObjAtRegion*)malloc(sizeof(KUiObjAtRegion) * nCount))
	{
		g_pCoreShell->GetGameData(GDI_ITEM_TAKEN_WITH, (unsigned long)pObjs, nCount);//单线程执行，nCount值不变
		for (int i = 0; i < nCount; ++i)
		{
			KUiDraggedObject no;
			no.uGenre = pObjs[i].Obj.uGenre;
			no.uId    = pObjs[i].Obj.uId;
			no.DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
			no.DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
			no.DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
			if (Item && pObjs[i].Obj.uId>0 && pObjs[i].Obj.uId<MAX_ITEM)
			{
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
				if  (Item[pObjs[i].Obj.uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObjs[i].Obj.uId].GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if  (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,Item[pObjs[i].Obj.uId].GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth,m_nHeight,nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur==NULL)
						return;
					char nItemKey[64];
					ZeroMemory(&nItemKey,sizeof(nItemKey));
					t_sprintf(nItemKey,"item_%u",Item[pObjs[i].Obj.uId].GetID());
					std::string nKey =nItemKey;
					CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						//nItemSpr->setAnchorPoint(ccp(0,0));
						nItemSpr->setTagbyKey(nKey);
						ParentNode_Item->addChild(nItemSpr,1);

						if  (Item[pObjs[i].Obj.uId].GetGenre()!=item_equip && Item[pObjs[i].Obj.uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack,"%d",Item[pObjs[i].Obj.uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0,0));
							stuckCountlabel->setPosition(ccp(0,0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel,1);
						}
					}
					//开始填充书库
					m_ItemData[nKey].uGenre = pObjs[i].Obj.uGenre;
					m_ItemData[nKey].uId    = pObjs[i].Obj.uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX  = pObjs[i].Region.h;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nKey].DataY  = pObjs[i].Region.v;     //包袱中的起点Y位置
					m_ItemData[nKey].DataW  = pObjs[i].Region.Width; //物品的高度(占用了多少个格子)
					m_ItemData[nKey].DataH  = pObjs[i].Region.Height;//物品的宽度(占用了多少个格子)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

					ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
					//t_sprintf(nItemKey,"color_%d",i+1);
					strcat(nItemKey,"_color");
					std::string nColorKey =nItemKey;
					CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nColorKey);
					if (!bgcolorLayer)
					{
						bgcolorLayer = CCLayerColor::create(color);//颜色层
					    //bgcolorLayer->setPosition(CCPointMake(0,0));
						bgcolorLayer->setAnchorPoint(ccp(0,0));
						CCSize bgsize;
						bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
						bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
					    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
						bgcolorLayer->setTagbyKey(nColorKey);
						ParentNode_Item->addChild(bgcolorLayer,0);
					}

					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					
					nItemSpr->setPosition(ccp(nCurX,m_size_item.height-nCurY));
					//颜色层
					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					bgcolorLayer->setPosition(ccp(nCurX,m_size_item.height-nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId    = no.uId;
					Obj.Region.h   = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_TAKE_WITH;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
					//if (eProp == IIEP_NORMAL) //可用
					//else 
					if (eProp == IIEP_NOT_USEABLE)  //不可用
					{
						ccColor3B color_ = ccc3(128, 0, 0);
						bgcolorLayer->setColor(color_);
					}
					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
				}
			}
		}
		free(pObjs); //释放内存
		pObjs = NULL; //清空
	}
}

void Kuigive::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
		char nPointCount[32];
		m_nMoney = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_MONEY, 0, 0);
		m_nXu    = g_pCoreShell->GetGameData(GDI_PLAYER_HOLD_XU, 0, 0);
		if (pMoneyLabel)
		{
			t_sprintf(nPointCount,"%d",m_nMoney);
			pMoneyLabel->setString(nPointCount);
		}
		if  (pXuLabel)
		{
			t_sprintf(nPointCount,"%d",m_nXu);
			pXuLabel->setString(nPointCount);
		}
		//扩展箱开关检测
	   if (g_pCoreShell->OperationRequest(GOI_PLAYER_ACTION, GET_BOXEX_OPEN, 0))
		       m_nIstrue = true;
		   //	m_ItemEX.SetOpenClose(TRUE);
		   else
			   m_nIstrue = false;

	  //更新叠加数量
		   _ItemData::iterator it;
		   for( it = m_ItemData.begin(); it != m_ItemData.end(); ++it)
		   {
			   if (it->second.uId>0 && it->second.uId<MAX_ITEM)
			   {
				   if  (Item[it->second.uId].GetGenre()==0)
					   continue;

				   char nItemKey[64];
				   t_sprintf(nItemKey,"item_%u",Item[it->second.uId].GetID());
				   std::string nKey =nItemKey;
				   CCSprite *nTempSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
				   if  (nTempSpr)
				   {
					   LabelTTF *stuckCountlabel = (LabelTTF *)nTempSpr->getChildByTagKey("stack");
					   if  (stuckCountlabel)
					   {
						   char nCount[32];
						   t_sprintf(nCount,"%d",Item[it->second.uId].GetStackNum());
						   stuckCountlabel->setString(nCount);
					   }
				   }
			   }
		   }
	}
}

void Kuigive::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}

int Kuigive::AddGiveObject(KUiDraggedObject* pObject, int nindex)
{
	if (!pObject) return false;
	for (int i = 0; i < 1; ++i)
	{
		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId    = pObject->uId;
		no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
		no.DataY  = pObject->DataY;     //包袱中的起点Y位置
		no.DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
		no.DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
		if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
			if  (Item[pObject->uId].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if  (nItemSprPath[0])
			{
				//t_sprintf(nItemSprPath,Item[pObject->uId].GetImagePath());
				g_StrLower(nItemSprPath);
				int m_nWidth,m_nHeight,nFrams;
				CCTexture2D *bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo,sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
				if (bgCur==NULL)
					return false;
				char nItemKey[64];
				ZeroMemory(&nItemKey,sizeof(nItemKey));
				t_sprintf(nItemKey,"item_%u",Item[pObject->uId].GetID());
				std::string nKey =nItemKey;
				CCSprite *nItemSpr = (CCSprite *)ParentNode_Give->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					//nItemSpr->setAnchorPoint(ccp(0,0));
					nItemSpr->setTagbyKey(nKey);
					ParentNode_Give->addChild(nItemSpr,1);

					if  (Item[pObject->uId].GetGenre()!=item_equip && Item[pObject->uId].IsStack())
					{//不是装备 可叠加物品
						char stack[32];
						t_sprintf(stack,"%d",Item[pObject->uId].GetStackNum());
						LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
						stuckCountlabel->setColor(Color3B::YELLOW);
						stuckCountlabel->setAnchorPoint(ccp(0,0));
						stuckCountlabel->setPosition(ccp(0,0));
						stuckCountlabel->setTagbyKey("stack");
						nItemSpr->addChild(stuckCountlabel,1);
					}
				}
				//开始填充书库
				/*char ngiveKey[32];
				ZeroMemory(&ngiveKey,sizeof(ngiveKey));
				t_sprintf(ngiveKey,"key_%d",nindex);
				std::string _giveKey =ngiveKey;*/
				m_giveItemData[nKey].uGenre = pObject->uGenre;
				m_giveItemData[nKey].uId    = pObject->uId;
				m_giveItemData[nKey].nindex = nindex;
				m_giveItemData[nKey].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
				m_giveItemData[nKey].DataY  = pObject->DataY;     //包袱中的起点Y位置
				m_giveItemData[nKey].DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
				m_giveItemData[nKey].DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
				m_giveItemData[nKey].nGenkind = UOC_ITEM_GIVE;  //随身携带

				ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
				//t_sprintf(nItemKey,"color_%d",i+1);
				strcat(nItemKey,"_color");
				std::string nColorKey =nItemKey;
				CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Give->getChildByTagKey(nColorKey);
				if (!bgcolorLayer)
				{
					bgcolorLayer = CCLayerColor::create(color);//颜色层
					//bgcolorLayer->setPosition(CCPointMake(0,0));
					bgcolorLayer->setAnchorPoint(ccp(0,0));
					CCSize bgsize;
					bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
					bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
					bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
					bgcolorLayer->setTagbyKey(nColorKey);
					ParentNode_Give->addChild(bgcolorLayer,0);
				}

				int nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
				int nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;

				nItemSpr->setPosition(ccp(nCurX,m_size.height-nCurY));
				//颜色层
				nCurX = m_StartPos_g.x+no.DataX*ITEM_CELL_SIZE+1;
				nCurY = m_StartPos_g.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
				bgcolorLayer->setPosition(ccp(nCurX,m_size.height-nCurY));

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId    = no.uId;
				Obj.Region.h   = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_GIVE;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					ccColor3B color_ = ccc3(128, 0, 0);
					bgcolorLayer->setColor(color_);
				}
				//else if (eProp == IIEP_SPECIAL) //其他特殊物品
			}
		}
	}
	return true;
}
//增加物品
int Kuigive::AddObject(KUiDraggedObject* pObject, int nCount)
{
	if (!pObject) return false;

	for (int i = 0; i < nCount; ++i)
	{
			KUiDraggedObject no;
			no.uGenre = pObject->uGenre;
			no.uId    = pObject->uId;
			no.DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
			no.DataY  = pObject->DataY;     //包袱中的起点Y位置
			no.DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
			no.DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
			if (Item && pObject->uId>0 && pObject->uId<MAX_ITEM)
			{
				char nItemSprPath[256];
				ZeroMemory(nItemSprPath,sizeof(nItemSprPath));
				if  (Item[pObject->uId].GetImagePath())
					t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
				else
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

				if  (nItemSprPath[0])
				{
					//t_sprintf(nItemSprPath,Item[pObject->uId].GetImagePath());
					g_StrLower(nItemSprPath);
					int m_nWidth,m_nHeight,nFrams;
					CCTexture2D *bgCur = NULL;
					SPRFRAMSINFO nSprInfo;
					ZeroMemory(&nSprInfo,sizeof(nSprInfo));
					bgCur = _getinidata.findinidata_one(nItemSprPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
					if (bgCur==NULL)
						return false;
					char nItemKey[64];
					ZeroMemory(&nItemKey,sizeof(nItemKey));
					t_sprintf(nItemKey,"item_%u",Item[pObject->uId].GetID());
					std::string nKey =nItemKey;
					CCSprite *nItemSpr = (CCSprite *)ParentNode_Item->getChildByTagKey(nKey);
					if (!nItemSpr)
					{
						nItemSpr = CCSprite::createWithTexture(bgCur);
						//nItemSpr->setAnchorPoint(ccp(0,0));
						nItemSpr->setTagbyKey(nKey);
						ParentNode_Item->addChild(nItemSpr,1);

						if  (Item[pObject->uId].GetGenre()!=item_equip && Item[pObject->uId].IsStack())
						{//不是装备 可叠加物品
							char stack[32];
							t_sprintf(stack,"%d",Item[pObject->uId].GetStackNum());
							LabelTTF *stuckCountlabel = LabelTTF::create(stack,_language_FontPath,14);
							stuckCountlabel->setColor(Color3B::YELLOW);
							stuckCountlabel->setAnchorPoint(ccp(0,0));
							stuckCountlabel->setPosition(ccp(0,0));
							stuckCountlabel->setTagbyKey("stack");
							nItemSpr->addChild(stuckCountlabel,1);
						}
					}
					//开始填充书库
					m_ItemData[nKey].uGenre = pObject->uGenre;
					m_ItemData[nKey].uId    = pObject->uId;
					m_ItemData[nKey].nindex = i;
					m_ItemData[nKey].DataX  = pObject->DataX;     //包袱中的起点X位置 第几个格子 25x25
					m_ItemData[nKey].DataY  = pObject->DataY;     //包袱中的起点Y位置
					m_ItemData[nKey].DataW  = pObject->DataW; //物品的高度(占用了多少个格子)
					m_ItemData[nKey].DataH  = pObject->DataH;//物品的宽度(占用了多少个格子)
					m_ItemData[nKey].nGenkind = UOC_ITEM_TAKE_WITH;  //随身携带

					ccColor4B color = ccc4(112, 128, 144, 150);//112, 128, 144
					//t_sprintf(nItemKey,"color_%d",i+1);
					strcat(nItemKey,"_color");
					std::string nColorKey =nItemKey;
					
					KuiEffect *  ncolorLayer  = (KuiEffect *)ParentNode_Item->getChildByTagKey(nColorKey);
					if  (!ncolorLayer)
					{
						CCSize _ccSize=CCSizeMake(no.DataW*ITEM_CELL_SIZE-2, no.DataH*ITEM_CELL_SIZE-2);
						ccColor4B _ccColor= ccc4(112, 128, 144, 150);
						CCSize _ccPointOffset=CCSizeMake(0,0);
						int nTempColor=0;
						if (Item[pObject->uId].GetGenre()==item_equip)
						{
							if (Item[pObject->uId].GetGoldId()>0)
							{
								if (Item[pObject->uId].IsPlatina())
									nTempColor=3;//白金
								else
									nTempColor=2;//黄金
							}
							if (Item[pObject->uId].IsPurple()) //紫装
								nTempColor=1;
						}

						ncolorLayer  = KuiEffect::create(_ccPointOffset,_ccSize,_ccColor,nTempColor,this,callfuncN_selector(Kuigive::layerCallBakc));
						ncolorLayer->setTagbyKey(nColorKey);
						ncolorLayer->setAnchorPoint(ccp(0,0));
						ParentNode_Item->addChild(ncolorLayer,0);
					}

					//CCLayerColor *bgcolorLayer = (CCLayerColor *)ParentNode_Item->getChildByTagKey(nColorKey);
					//if (!bgcolorLayer)
					//{
					//	bgcolorLayer = CCLayerColor::create(color);//颜色层
					//    //bgcolorLayer->setPosition(CCPointMake(0,0));
					//	bgcolorLayer->setAnchorPoint(ccp(0,0));
					//	CCSize bgsize;
					//	bgsize.width  = no.DataW*ITEM_CELL_SIZE-2;
					//	bgsize.height = no.DataH*ITEM_CELL_SIZE-2;
					//    bgcolorLayer->setContentSize(bgsize);//设置和窗口的大小
					//	bgcolorLayer->setTagbyKey(nColorKey);
					//	ParentNode_Item->addChild(bgcolorLayer,0);
					//}

					int nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+no.DataW*ITEM_CELL_SIZE/2;
					int nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE/2;
					
					nItemSpr->setPosition(ccp(nCurX,m_size_item.height-nCurY));
					//颜色层
					nCurX = m_StartPos.x+no.DataX*ITEM_CELL_SIZE+1;
					nCurY = m_StartPos.y+no.DataY*ITEM_CELL_SIZE+no.DataH*ITEM_CELL_SIZE-1;
					//bgcolorLayer->setPosition(ccp(nCurX,m_size_item.height-nCurY));
					ncolorLayer->setDialogPosition(ccp(nCurX,m_size_item.height-nCurY));

					KUiObjAtContRegion	Obj;
					Obj.Obj.uGenre = no.uGenre;
					Obj.Obj.uId    = no.uId;
					Obj.Region.h   = Obj.Region.v = 0;
					Obj.Region.Width = Obj.Region.Height = 0;
					Obj.nContainer = UOC_ITEM_TAKE_WITH;

					ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					    GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
					//if (eProp == IIEP_NORMAL) //可用
					//else 
					if (eProp == IIEP_NOT_USEABLE)  //不可用
					{
						/*ccColor3B color_ = ccc3(128, 0, 0);
						bgcolorLayer->setColor(color_);*/
						ccColor4B color_ = ccc4(128, 0, 0,125);
						ncolorLayer->setDialogColor(color_);
					}
					//else if (eProp == IIEP_SPECIAL) //其他特殊物品
				}
			}
	}
	return true;
}

