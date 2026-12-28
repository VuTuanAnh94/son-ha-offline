#include "KCoreVN.h"
#include "vn/Translate.h"
#include "engine/Text.h"
#include "gamecore/KCore.h"
#include <engine/CXmlStream.h>


RichText* CustomRichLabel(std::string str, std::string fontName, int fontSize, CCSize size, Color3B baseColor)
{
	RichText *m_announceLB = RichText::create();
	m_announceLB->ignoreContentAdaptWithSize(false);
	m_announceLB->setAnchorPoint(ccp(0, 0));
	m_announceLB->setSize(size);

	std::string nTempContent = str;
	int  nLength = nTempContent.length();
	std::string nFirstContent = "";
	std::string nNxetContent = "";
	std::string nPicPsth = "";
	Color3B ccContColor = baseColor;

	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	int n = 0;
	size_t startpos = std::string::npos;
	int k = 0;
	int nFontSize = fontSize;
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
					char nPath[1024];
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
							/*RichElementNewLine *__1 = RichElementNewLine::create(1, ccContColor, 125);
							if (__1)
								m_announceLB->pushBackElement(__1);*/

							nFirstContent_f = nFirstContent.substr(n, startpos_f - n);        //前面的内容
							if (!nFirstContent_f.empty())
							{
								t_sprintf(nPath, "%s", nFirstContent_f.c_str());
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									m_announceLB->pushBackElement(Msg);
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
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, nFontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										if (Msg)
											m_announceLB->pushBackElement(Msg);
									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, nFontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
									break;
								}
							}
							else
							{//如果没有找到'>'  就 去掉
								_strColorContent = nFirstContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
								if (!_strColorContent.empty())
								{
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
								}
							}
							break;
						}
					} while (1);


					if (!n)
					{//完全没有 颜色代码的 直接增加了
						t_sprintf(nPath, "%s", nFirstContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							m_announceLB->pushBackElement(Msg);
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
								m_announceLB->pushBackElement(Pic);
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
						char nPath[1024];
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
									if (Msg)
										m_announceLB->pushBackElement(Msg);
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

											RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, nFontSize);
											Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											if (Msg)
												m_announceLB->pushBackElement(Msg);


										}
									}
									else
									{//如果没有找到 '<c>'
										_strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
										t_sprintf(nPath, "%s", _strColorContent.c_str());
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, nFontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										if (Msg)
											m_announceLB->pushBackElement(Msg);
										break;
									}
								}
								else
								{//如果没有找到'>'  就 去掉
									_strColorContent = nNxetContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
									if (!_strColorContent.empty())
									{
										t_sprintf(nPath, "%s", _strColorContent.c_str());
										RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										if (Msg)
											m_announceLB->pushBackElement(Msg);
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
										RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										if (Msg)
											m_announceLB->pushBackElement(Msg);
									}
								}
								break;
							}
						} while (1);


						if (!n)
						{//完全没有 颜色代码的 直接增加了
							t_sprintf(nPath, "%s", nNxetContent.c_str());
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							if (Msg)
								m_announceLB->pushBackElement(Msg);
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
			char nPath[1024];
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							m_announceLB->pushBackElement(Msg);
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

								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, nFontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									m_announceLB->pushBackElement(Msg);
							}
						}
						else
						{//如果没有找到 '<c>'
							_strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
							t_sprintf(nPath, "%s", _strColorContent.c_str());
							RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, nPath, _language_FontPath, nFontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							if (Msg)
								m_announceLB->pushBackElement(Msg);
							break;
						}
					}
					else
					{//如果没有找到'>'  就 去掉
						_strColorContent = nTempContent.substr(startpos_f + 4, nLength_f); //提取出来的物品的名称
						if (!_strColorContent.empty())
						{
							t_sprintf(nPath, "%s", _strColorContent.c_str());
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							if (Msg)
								m_announceLB->pushBackElement(Msg);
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
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, nPath, _language_FontPath, nFontSize);
							Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							if (Msg)
								m_announceLB->pushBackElement(Msg);
						}
					}
					break;
				}
			} while (1);


			if (!n)
			{//完全没有 颜色代码的 直接增加了
				RichElementText* Msg = RichElementText::create(2, ccContColor, 255, str.c_str(), _language_FontPath, nFontSize);
				Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
				if (Msg)
					m_announceLB->pushBackElement(Msg);
			}
		//-------------------------------------------------------------------------------------------判断结束
	}
	return m_announceLB;
}

string MoneyDescType(int nSeries)
{
	switch (nSeries)
	{
	case moneyunit_money:
	case moneyunit_moneya:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_3);

	case moneyunit_xu:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_4);

	case moneyunit_fuyuan:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_9);

	case moneyunit_repute:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_10);

	case moneyunit_expoint:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_11);

	case moneyunit_jifen:
		return CXmlStream::GetStringByKeyFromFile(language_mobile.c_str(), CLIENT_UI_Unit_12);
		/*case moneyunit_battle:
			return "Tich luy:"*/

	}
	return "None";
}