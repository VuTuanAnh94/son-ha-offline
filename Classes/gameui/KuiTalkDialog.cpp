#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiTalkDialog.h"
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
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiTalkDialog::KuiTalkDialog()
{
	isOpen = false;
	//pInformationLabel       = NULL;
	ParentNode_ItemEx       = NULL;
	//colorLayer        = NULL;
	m_AnswerCount = 0;
	m_StartPos.x=0;
	m_StartPos.y=0;
	m_pWordDataList = NULL;
	m_nNumWordData = 0;
	m_nCurrentWord = 0;
	chatRickText = NULL;
}

KuiTalkDialog::~KuiTalkDialog()
{
	isOpen     = false;
	//colorLayer = NULL;
}

//创建确定弹出框
KuiTalkDialog * KuiTalkDialog::create(KUiInformationParam* pWordDataList, int nCount,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiTalkDialog * popLayer = KuiTalkDialog::create();
	popLayer->addDialogData(pWordDataList,nCount);
	popLayer->setcoloseButton(callbackListener,callfun);
	//popLayer->setRegisterWithTouchDispatcher(128);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTalkDialog::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName,"%s","\\Spr\\Ui3\\NPC对话条\\对话条2.spr");
	t_sprintf(nSprName,"%s","\\update10\\spr\\Ui3\\UiTalkDialog\\main_talk.spr");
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
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2,origin.y+visibleSize.height/2));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}

void KuiTalkDialog::addDialogData(KUiInformationParam* pWordDataList, int nCount)
{
	if  (!g_pCoreShell) return;

	if (pWordDataList == NULL || nCount <= 0)
		return;

	CCSize nSize;
	nSize.width =650;
	nSize.height=120;
	m_StartPos.x =25;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =30;//+ITEM_CELL_SIZE/2;

	//pInformationLabel = LabelTTF::create("",_language_FontPath,14,nSize,kCCTextAlignmentLeft);//Arial
	//pInformationLabel->setAnchorPoint(ccp(0,0));
	//pInformationLabel->setPosition(ccp(m_StartPos.x,m_size.height-m_StartPos.y-nSize.height));
	//ParentNode_ItemEx->addChild(pInformationLabel,1);

	nRenderSize = nSize;
	chatRickText = ui::RichText::create(); //createWithParentSize(m_size);
	chatRickText->setSize(nSize);
	chatRickText->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
	chatRickText->setAnchorPoint(ccp(0, 0));
	chatRickText->setPosition(ccp(m_StartPos.x, (m_size.height - m_StartPos.y)/2 /*- nSize.height*/));
	ParentNode_ItemEx->addChild(chatRickText, 1);

	KUiInformationParam* pNewList = (KUiInformationParam*)malloc(sizeof(KUiInformationParam) *(nCount + m_nNumWordData - m_nCurrentWord));
	if (pNewList == NULL)
		return;
	if (m_nNumWordData > m_nCurrentWord)
	{
		memcpy(pNewList, m_pWordDataList, sizeof(KUiInformationParam) * (m_nNumWordData - m_nCurrentWord));
		m_nCurrentWord = m_nNumWordData - m_nCurrentWord;
	}
	else
		m_nCurrentWord = 0;
	memcpy(&pNewList[m_nCurrentWord], pWordDataList, sizeof(KUiInformationParam) * nCount);
	m_nNumWordData = m_nCurrentWord + nCount;

	if (m_pWordDataList)
		free(m_pWordDataList);

	m_pWordDataList = pNewList;

	if (isOpen == false)
	{//如果不是活动的,只显示一次
		//KWndWindow*	pCaller = m_pWordDataList->bNeedConfirmNotify ? ((KWndWindow*)WND_GAMESPACE) : 0;
		Show(m_pWordDataList->sInformation, m_pWordDataList->nInforLen, m_pWordDataList->sConfirmText,0);
		m_nCurrentWord ++;
	}
}

void KuiTalkDialog::Show(char* pInformation, int nInforLen, const char* pBtnLabel, unsigned int uParam)
{//开始创建内容
	if (pInformation && chatRickText/*pInformationLabel*/)
	{
		int msgLen  = FilterTextColor(pInformation,strlen(pInformation));
		pInformation[msgLen]='\0';
		char nNewInformation[512];
		t_sprintf(nNewInformation,"%s",translate(pInformation).c_str());
       /* pInformationLabel->setString(UTEXT(nNewInformation,1).c_str());*/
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
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										if (Msg)
											chatRickText->pushBackElement(Msg);
									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
					t_sprintf(nPath, "%s%s%s", "\\spr\\ui3\\表情\\", nPicPsth.c_str(), ".spr");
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
								chatRickText->pushBackElement(Pic);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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

											RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize);
											Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											if (Msg)
												chatRickText->pushBackElement(Msg);


										}
									}
									else
									{//如果没有找到 '<c>'
										_strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
										t_sprintf(nPath, "%s", _strColorContent.c_str());
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
										RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
										RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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

								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
						}
						else
						{//如果没有找到 '<c>'
							_strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
							t_sprintf(nPath, "%s", _strColorContent.c_str());
							RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, __FontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, __FontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							if (Msg)
								chatRickText->pushBackElement(Msg);
						}
					}
					break;
				}
			} while (1);


			if (!n)
			{//完全没有 颜色代码的 直接增加了
				RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nTempContent, _language_FontPath, __FontSize);
				Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
				if (Msg)
					chatRickText->pushBackElement(Msg);
			}
			//-------------------------------------------------------------------------------------------判断结束
		}
		nRenderSize = chatRickText->getRenderSize();
		chatRickText->setSize(nRenderSize);
		chatRickText->setPosition(ccp(m_StartPos.x,( m_size.height - nRenderSize.height)/2/* - nRenderSize.height*/));
 //-------------颜色 转换结束-----------------------------------------------------------------
	}
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiTalkDialog::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	return;
}
//执行上层对象的回调函数，关闭弹出框
void KuiTalkDialog::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = dynamic_cast<CCNode *>(pSender);
	
	node->setTag(3000);//设置tag，在调用层可以获取到

	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}
	this->removeFromParent();
	//this->runAction(Sequence::create(DelayTime::create(0.2f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
}

//关闭弹出框
void KuiTalkDialog::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->runAction(Sequence::create(DelayTime::create(0.2f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
}

//void KuiTalkDialog::setRegisterWithTouchDispatcher(int nVer)
//{
//	CCDirector::sharedDirector()->getTouchDispatcher()->addTargetedDelegate(this,nVer,true);
//}

CCRect KuiTalkDialog::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void KuiTalkDialog::changeMsg()
{//开始改变信息内容
	if (m_nCurrentWord < m_nNumWordData)
	{
		Show(m_pWordDataList[m_nCurrentWord].sInformation,
			m_pWordDataList[m_nCurrentWord].nInforLen,
			m_pWordDataList[m_nCurrentWord].sConfirmText, 0);
		m_nCurrentWord ++;
		return;
	}

	if (m_pWordDataList && m_nCurrentWord >=m_nNumWordData)
	{//开始关闭窗口
		m_nCurrentWord--;
		if (m_pWordDataList[m_nCurrentWord].bNeedConfirmNotify) //有回调函数
			g_pCoreShell->OperationRequest(GOI_INFORMATION_CONFIRM_NOTIFY, 0, 0);

		m_nNumWordData = 0;
		m_nCurrentWord = 0;
		free(m_pWordDataList);
		m_pWordDataList = NULL;
		//CCNode * node = dynamic_cast<CCNode *>(pInformationLabel);
		if (m_callfun &&  m_callbackListener)
		{
			//执行调用层回调函数，传递参数CCNode
			(m_callbackListener->*m_callfun)(NULL);
		}
		isOpen = false;

		this->removeFromParent();
		//this->runAction(Sequence::create(DelayTime::create(0.2f), CallFuncN::create([&](Node* pNode) {pNode->removeFromParent(); }), NULL));
	}
}
//触摸函数onTouchBegan，返回true
bool KuiTalkDialog::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	changeMsg();
	return true;
}

//void KuiTalkDialog::update(float delta)
//{
//	if (isOpen && g_pCoreShell)
//	{
//	}
//}
//
//void KuiTalkDialog::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
//{
//
//}