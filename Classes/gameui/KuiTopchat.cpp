#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiTopchat.h"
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
//#include "../gamecore/KSkillManager.h"
//#include "../gamecore/KItem.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiTopchat::KuiTopchat()
{
	isOpen = false;
	ParentNode_ItemEx       = NULL;

	m_StartPos.x=0;
	m_StartPos.y=0;
	chatRickText = NULL;
	chatKey = 0;
}

KuiTopchat::~KuiTopchat()
{
	isOpen     = false;
	//colorLayer = NULL;
}

//创建确定弹出框
KuiTopchat * KuiTopchat::create(char *msg,char *name, float posX, float posY, CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiTopchat * popLayer = KuiTopchat::create();

	popLayer->mianDialogSet(posX, posY);

	popLayer->addDialogData(msg,name);

	popLayer->setcoloseButton(callbackListener,callfun);

	popLayer->isOpen = true;
	return popLayer;
}


void  KuiTopchat::mianDialogSet(float posX, float posY)
{
	CCSprite * spriteBox = CCSprite::create("img_chat.png");
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(origin.x + posX, origin.y + posY));

	oldPosX = origin.x + posX;
	oldPosY = origin.y + posY;

	this->addChild(spriteBox);

	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
}

//初始化
bool KuiTopchat::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//开启触摸响应
	this->setTouchEnabled(true);
	//this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne);
	return true;
}

void KuiTopchat::addDialogData(char *msg, char *name)
{
	if  (!g_pCoreShell || !msg) return;

	CCSize nSize;
	nSize.width = m_size.width-2;
	nSize.height= m_size.height;

	m_StartPos.x =25;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =30;//+ITEM_CELL_SIZE/2;

	nRenderSize = nSize;
	chatRickText = ui::RichText::create(); //createWithParentSize(nSize);
	chatRickText->setSize(nSize);
	chatRickText->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
	chatRickText->setAnchorPoint(ccp(0, 0));
	chatRickText->setPosition(ccp(2, (m_size.height)/2 /*- nSize.height*/));
	ParentNode_ItemEx->addChild(chatRickText, 1);

    Show(msg, name);
}

void KuiTopchat::setChatPosition(Point _pos)
{
	if (ParentNode_ItemEx)
		ParentNode_ItemEx->setPosition(_pos);
}

void KuiTopchat::Show(char* pInformation, const char* pName)
{//开始创建内容
	if (pInformation && chatRickText/*pInformationLabel*/)
	{
		unsigned int nTempKey = _ccHash(pInformation);

		if  (chatKey && chatKey == nTempKey)//是同一条信息 就不处理了 
				return;

		chatKey = nTempKey;

		/*int msgLen  = FilterTextColor(pInformation,strlen(pInformation));
		pInformation[msgLen]='\0';*/

		char nNewInformation[256];
		t_sprintf(nNewInformation,"%s",pInformation);

		chatRickText->removeAllElement();
		//-------------颜色 转换开始-----------------------------------------------------------------------------------------
		int m_nWidth, m_nHeight, nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo, sizeof(nSprInfo));

		ccColor3B ccContColor = Color3B::WHITE;
		std::string nTempContent = nNewInformation;
		int  nLength = nTempContent.length();
		std::string nFirstContent = "";
		std::string nNxetContent = "";
		std::string nPicPsth = "";
/*
		char nPath_[128];
		if (pName)
		{
			t_sprintf(nPath_, "%s:", translate(pName).c_str()); //vh ten nhan vat by tuanln chat lan can tren dau nhan vat
			RichElementText* Msg = RichElementText::create(2, Color3B::YELLOW, 255, nPath_, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK, 1);
			if (Msg)
				chatRickText->pushBackElement(Msg);
		}
*/		
		int n = 0;
		size_t startpos = std::string::npos;
		int k = 0;
		//111<img=222.spr>333<img=444.spr>123456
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
					char nPath[256];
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
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
								if (Msg)
									chatRickText->pushBackElement(Msg);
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
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
										if (Msg)
											chatRickText->pushBackElement(Msg);
									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
									if (Msg)
										chatRickText->pushBackElement(Msg);
									break;
								}
							}
							else
							{//如果没有找到'>'  就 去掉<c=x
								_strColorContent = nFirstContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
								if (!_strColorContent.empty())
								{
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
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
								if (!nNxetContent_f.empty())
								{
									// char nPath[128];
									t_sprintf(nPath, "%s", nNxetContent_f.c_str());
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
									if (Msg)
										chatRickText->pushBackElement(Msg);
								}
							}
							break;
						}
					} while (1);


					if (!n)
					{//完全没有 颜色代码的 直接增加了
						t_sprintf(nPath, "%s", nFirstContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
				}
				//-------------------------------------------------------------------------------------------前面部分判断结束				
				size_t endpos = nTempContent.find(")", startpos);         //继续向前寻找 
				if (endpos != std::string::npos)
				{
					k = endpos + 1; //下个循环重这个位置开始
					nPicPsth = nTempContent.substr(startpos + 2, endpos - startpos - 2); //提取出来的pic路径
					char nPath[128];
					t_sprintf(nPath, "%s%s%s", "\\spr\\ui3\\表情\\",nPicPsth.c_str(),".spr");
					if (strstr(nPath, ".spr"))
					{
						//bgCur = _getinidata.findinidata_one(nPath,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
						bgCur = _getinidata.findinidata_new(nPath, 0, &m_nWidth, &m_nHeight, &nFrams);
						if (bgCur)
						{
							RichElementImage* Pic = RichElementImage::create(2, Color3B::WHITE, 255, bgCur);
							if (Pic)
							{
								char nySprFilePath[64] = { 0 };
								DWORD nFielpahtdwid = g_FileName2Id(nPath);

								Animation*animation = Animation::create();
								for (int i = 0; i < nFrams; i++)
								{//加入动画帧
									t_sprintf(nySprFilePath, "%u-%d", nFielpahtdwid, i);
									animation->addSpriteFrameWithSprName(nySprFilePath);
								}
								animation->setDelayPerUnit(0.20f);
								animation->setLoops(-1);
								animation->setRestoreOriginalFrame(TRUE);
								Animate* animate = Animate::create(animation);
								Pic->setAnimate(animate);

								Pic->setTextureType(1);
								chatRickText->pushBackElement(Pic);
							}
						}
					}
					//if (strstr(nPath, ".spr"))
					//{
					//	//g_StrLower(nPath);
					//	bgCur = _getinidata.findinidata_one(nPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
					//	if (bgCur)
					//	{
					//		/*int nFrams = nSprInfo.mFrams - 1;
					//		bgCur = _getinidata.findinidata_one(nPath, nFrams, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);*/
					//		RichElementImage* Pic = RichElementImage::create(2, Color3B::WHITE, 255, bgCur);
					//		if (Pic)
					//		{
					//			Pic->setTextureType(1);
					//			chatRickText->pushBackElement(Pic);
					//		}
					//	}
					//}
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
						char nPath[256];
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
									if (Msg)
										chatRickText->pushBackElement(Msg);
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

											RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG,"",Color3B::BLACK,1);
										   
											if (Msg)
												chatRickText->pushBackElement(Msg);
										}
									}
									else
									{//如果没有找到 '<c>'
										_strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
										t_sprintf(nPath, "%s", _strColorContent.c_str());
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
										if (Msg)
											chatRickText->pushBackElement(Msg);
										break;
									}
								}
								else
								{//如果没有找到'>'  就 去掉<c=x
									_strColorContent = nNxetContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
									if (!_strColorContent.empty())
									{
										t_sprintf(nPath, "%s", _strColorContent.c_str());
										RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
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
									if (!nNxetContent_f_f.empty())
									{
										// char nPath[128];
										t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
										RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
										if (Msg)
											chatRickText->pushBackElement(Msg);
									}
								}
								break;
							}
						} while (1);


						if (!n)
						{//完全没有 颜色代码的 直接增加了
							t_sprintf(nPath, "%s", nNxetContent.c_str());
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
							if (Msg)
								chatRickText->pushBackElement(Msg);
						}
						//-------------------------------------------------------------------------------------------后面部分判断结束	
					}
				}
				break;
			}

		} while (1);

		if (!k)
		{//如果没有这个 就直接查找就可以了
		 //-------------------------------------------------------------------------------------------判断开始
			char nPath[256];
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
						if (Msg)
							chatRickText->pushBackElement(Msg);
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

								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
						}
						else
						{//如果没有找到 '<c>'
							_strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
							t_sprintf(nPath, "%s", _strColorContent.c_str());
							RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
							if (Msg)
								chatRickText->pushBackElement(Msg);
							break;
						}
					}
					else
					{//如果没有找到'>'  就 去掉<c=x
						_strColorContent = nTempContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
						if (!_strColorContent.empty())
						{
							t_sprintf(nPath, "%s", _strColorContent.c_str());
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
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
						if (!nNxetContent_f_f.empty())
						{
							// char nPath[128];
							t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
							if (Msg)
								chatRickText->pushBackElement(Msg);
						}
					}
					break;
				}
			} while (1);


			if (!n)
			{//完全没有 颜色代码的 直接增加了
				RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nNewInformation, _language_FontPath, __FontSize, RichElementText::OUTLINE_FLAG, "", Color3B::BLACK,1);
				if (Msg)
					chatRickText->pushBackElement(Msg);
			}
			//-------------------------------------------------------------------------------------------判断结束
		}
		nRenderSize = chatRickText->getRenderSize();
		chatRickText->setSize(nRenderSize);
		int row = chatRickText->getRenderRows();

		float nTempH = nRenderSize.height;

		nTempH = nRenderSize.height + row*8;
			
		ParentNode_ItemEx->setContentSize(Size(m_size.width, nTempH));
		chatRickText->setPosition(ccp(5,nTempH - nRenderSize.height));

		if (row > 2)
			ParentNode_ItemEx->setPosition(Vec2(oldPosX, oldPosY + (row-2) * 15));
		else
			ParentNode_ItemEx->setPosition(Vec2(oldPosX, oldPosY));
		/*char nTemp[64];
		t_sprintf(nTemp, "%d", row);
		ccMessageBox_new(nTemp,"",true);*/
 //-------------颜色 转换结束-----------------------------------------------------------------
	}
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiTopchat::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	return;
}
//执行上层对象的回调函数，关闭弹出框
void KuiTopchat::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = dynamic_cast<CCNode *>(pSender);
	
	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}
	this->removeFromParent();
	//this->runAction(Sequence::create(DelayTime::create(0.2f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
}

//关闭弹出框
void KuiTopchat::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->runAction(Sequence::create(DelayTime::create(0.2f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
}

CCRect KuiTopchat::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

//触摸函数onTouchBegan，返回true
bool KuiTopchat::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	return false;
}

//void KuiTopchat::update(float delta)
//{
//
//}
//
//void KuiTopchat::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//
//}