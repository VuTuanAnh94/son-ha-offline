#include "KuiGiveVN.h"
#include "engine/Text.h"
#include "gamecore/CoreShell.h"
#include "gamecore/KSubWorldSet.h"
#include "gamecore/KItem.h"

#include "KuiItemdescVN.h"

#include <list>
extern iCoreShell* g_pCoreShell;

KuiGiveVN* KuiGiveVN::create(char* strTitel, char* pContent, int nNum, char* pszCallback, char* pszError, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiGiveVN* popLayer = KuiGiveVN::create();
	popLayer->m_nNeed = nNum;
	t_sprintf(popLayer->m_Callback, "%s", pszCallback);
	t_sprintf(popLayer->m_Error, "%s", pszError);
	popLayer->addDialogData(strTitel, pContent);

	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiGiveVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));

	t_sprintf(nSprName, "%s", "\\ui\\task\\taskbox.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	Texture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return false;
	Sprite* spriteBox = Sprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;

	Size contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	spriteBox->setPosition(ccp(origin.x + visibleSize.width / 2 - m_size.width / 2, origin.y + visibleSize.height / 2));
	m_origin_bak = m_origin = spriteBox->getPosition();

	this->addChild(spriteBox);

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne);
	return true;
}
void KuiGiveVN::addDialogData(char* strTitel, char* pContent)
{
	if (!g_pCoreShell) return;

	g_pCoreShell->ClearClientRoom(room_give);
    CCLOG("KuiGiveVN.cpp 64");
	Size nSize;
	nSize.width = 150;
	nSize.height = 100;

	m_StartPos_g.x = 11;
	m_StartPos_g.y = 175;

	m_ItemSize = Size(ITEM_CELL_SIZE, ITEM_CELL_SIZE);

	char nTempStr[128];

	Color3B ccContColor = Color3B::YELLOW;
	CCSize nRenderSize;
	nRenderSize.width = m_size.width - 40;
	nRenderSize.height = 12;
	RichText* chatRickText = RichText::create();
	chatRickText->setAnchorTextBold(true);
	chatRickText->setAnchorTextOutline(true, Color3B::BLACK, 2);
	chatRickText->setVerticalSpace(2.0);
	chatRickText->setContentSize(nRenderSize);


	chatRickText->ignoreContentAdaptWithSize(false);
	chatRickText->setAnchorPoint(ccp(0, 0));

	int m_nWidth, m_nHeight, nFrams;
	Texture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	std::string nTempContent = pContent;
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
							RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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

							Color3B ccStrtColor = Color3B(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

							//还要继续前行 查找<col>
							size_t endpos_f_f = nFirstContent.find("<c>", n);
							if (endpos_f_f != std::string::npos)
							{//找到了颜色结束符号 需要改变颜色的 字符串 
								_strColorContent = nFirstContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

								n = endpos_f_f + 3; //下个循环重这个位置开始

								if (!_strColorContent.empty())
								{
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
									if (Msg)
										chatRickText->pushBackElement(Msg);
								}
							}
							else
							{//如果没有找到 '<c>'
								_strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
								t_sprintf(nPath, "%s", _strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
					RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
				//t_sprintf(nPath,"\\spr\\ui3\\表情\\%s.spr",nPicPsth.c_str());
                CCLOG("KuiGiveVN.cpp 237");
				t_sprintf(nPath, "%s%s%s", "\\spr\\ui3\\表情\\", nPicPsth.c_str(), ".spr");
                CCLOG("KuiGiveVN.cpp 239");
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
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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

								ccColor3B ccStrtColor = Color3B(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);

								//还要继续前行 查找<col>
								size_t endpos_f_f = nNxetContent.find("<c>", n);
								if (endpos_f_f != std::string::npos)
								{//找到了颜色结束符号 需要改变颜色的 字符串 
									_strColorContent = nNxetContent.substr(n, endpos_f_f - n); //提取出来的需要改变颜色的文本

									n = endpos_f_f + 3; //下个循环重这个位置开始
									if (!_strColorContent.empty())
									{
										t_sprintf(nPath, "%s", _strColorContent.c_str());

										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
										if (Msg)
											chatRickText->pushBackElement(Msg);


									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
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
					RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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

					Color3B ccStrtColor = Color3B(s_ColorTable[colorIndex].Red, s_ColorTable[colorIndex].Green, s_ColorTable[colorIndex].Blue);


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

							RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
							if (Msg)
								chatRickText->pushBackElement(Msg);
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath, "%s", _strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, 12);
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
				}
				break;
			}
		} while (1);


		if (!n)
		{//完全没有 颜色代码的 直接增加了
			//t_sprintf(nPath,"%s",nNxetContent.c_str());
			RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(pContent).c_str(), _language_FontPath, 12);
			if (Msg)
				chatRickText->pushBackElement(Msg);
		}
		//-------------------------------------------------------------------------------------------判断结束
	}
	chatRickText->adaptRenderers();

	nRenderSize = chatRickText->getRenderSize();

	chatRickText->setRichTag(0);
	chatRickText->setRichString("");

	Layer* m_pMainUiLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pMainUiLayer, 1);
    CCLOG("KuiGiveVN.cpp 514");
	ListView* ptaskMsglistView = ListView::create();
	// set list view direction
    CCLOG("KuiGiveVN.cpp 517");
	ptaskMsglistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	ptaskMsglistView->setTouchEnabled(true);
	ptaskMsglistView->setBounceEnabled(true);
	ptaskMsglistView->setBackGroundImage("loadingStart.png");
    CCLOG("KuiGiveVN.cpp 522");
	ptaskMsglistView->setBackGroundImageScale9Enabled(true);
	ptaskMsglistView->setBackGroundImageOpacity(0);
	ptaskMsglistView->setSize(CCSizeMake(215, 100));
	ptaskMsglistView->setPosition(ccp(12, 185));
	m_pMainUiLayer->addChild(ptaskMsglistView);
	ptaskMsglistView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

    CCLOG("KuiGiveVN.cpp 530");
	Layout* custom_item = Layout::create();
	custom_item->setSize(nRenderSize);
	custom_item->addChild(chatRickText);
	ptaskMsglistView->pushBackCustomItem(custom_item);

	//ParentNode_ItemEx->addChild(m_pMainUiLayer);
    CCLOG("KuiGiveVN.cpp 537");
	char ntitleStr[64];
	t_sprintf(ntitleStr, "%s", strTitel);
    CCLOG("KuiGiveVN.cpp 540: %s", strTitel);
	LabelTTF* ptitLabel = LabelTTF::create(UTEXT(ntitleStr, 1).c_str(), _language_FontPath, 12);//Arial
	ptitLabel->setPosition(ccp(m_size.width / 2, m_size.height - 53));
	//ParentNode_ItemEx->addChild(ptitLabel);
    
}

void KuiGiveVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
    CCLOG("KuiGiveVN.cpp 552");
	t_sprintf(nSprName, "\\ui\\task\\btn_confirm_small.spr");
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_ok_btn_confirm_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_ok_btn_confirm_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuiGiveVN::okCallBackFunc));
	okConfirm->setPosition(ccp(-49, +2));
    CCLOG("KuiGiveVN.cpp 565");
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\task\\btn_cancel_small.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiGiveVN::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(49, 2));

    CCLOG("KuiGiveVN.cpp 582");
	CCMenu* menu = CCMenu::create(okConfirm, closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 19));
	ParentNode_ItemEx->addChild(menu);
    CCLOG("KuiGiveVN.cpp 586");
}

bool KuiGiveVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	if (!pTouch) return false;
	
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Task->getContentSize().width*/, m_size.height/* ParentNode_Task->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point);
	m_lastPoint = point;

	CCPoint location = pTouch->getLocation();

	CCSprite* SkillNode = NULL;
	KuiEffect* nCurColorlayer = NULL;
	bool isthis = false;

	_giveItemData::iterator its;
	for (its = m_giveItemData.begin(); its != m_giveItemData.end(); ++its)
	{
		if (its->second.uId > 0 && its->second.uId < MAX_ITEM)
		{
			char nKey[64];
			t_sprintf(nKey, "item_%u_color", Item[its->second.uId].GetID());
			std::string nColorKey = nKey;
			nCurColorlayer = (KuiEffect*)ParentNode_ItemEx->getChildByTagKey(nColorKey);
			t_sprintf(nKey, "item_%u", Item[its->second.uId].GetID());
			std::string nItemKey = nKey;
			SkillNode = (CCSprite*)ParentNode_ItemEx->getChildByTagKey(nItemKey);
			if (nCurColorlayer)
			{
				if (getGiveItem(nCurColorlayer).containsPoint(location))
				{//点中了
					if (SkillNode)
					{
						SkillNode->setColor(Color3B::RED);
						its->second.nRect = getGiveItem(nCurColorlayer);
						inCurGiveItemKey = nItemKey;
						isthis = true;

						unsigned int nDownTime = SkillNode->getCustomTag();
						if (nDownTime)
						{
							unsigned int nBackTime = nDownTime;
							nDownTime = g_SubWorldSet.GetGameTime();
							if ((nDownTime - nBackTime) < 36)
							{
								nDownTime = 0;
								SkillNode->setCustomTag(0);
								//btnCallBackFunc_quxia(NULL);   //fix item bam vao bi an di //取下				
								break;
							}
							else
								SkillNode->setCustomTag(g_SubWorldSet.GetGameTime());
						}
						else
							SkillNode->setCustomTag(g_SubWorldSet.GetGameTime());
						
						CCLayer* sDescLayer = KuiItemdescVN::create(its->second, this, callfuncN_selector(KuiGiveVN::closeItemPadCallback), ITEM_DESC_TPEY_SHOWMONEY);
						m_descPadIsOpen = true;
						this->addChild(sDescLayer, 2);
						
					}
				}
				else
				{
					if (!isthis)
					{
						inCurGiveItemKey = "";
					}
					if (SkillNode)
						SkillNode->setColor(Color3B::WHITE);
				}
			}
		}
	}
	return true;
}

void KuiGiveVN::UpdateItemImage(Sprite* nItemSpr, KuiEffect* ncolorLayer, KUiDraggedObject no) 
{
	//ccMessageBox_new("KuiGiveVN::UpdateItemImage");	
	
	Size n_TempS = nItemSpr->getContentSize();

	if (n_TempS.width > m_ItemSize.width || n_TempS.height > m_ItemSize.height)
	{
		if (n_TempS.height > 50)
			if (n_TempS.width < 30)
				nItemSpr->setContentSize(Size(m_ItemSize.width - 20, m_ItemSize.height));
			else if (n_TempS.width < 50)
				nItemSpr->setContentSize(Size(m_ItemSize.width - 10, m_ItemSize.height));
			else
				nItemSpr->setContentSize(Size(m_ItemSize.width - 5, m_ItemSize.height));
		else
			nItemSpr->setContentSize(m_ItemSize);
	}

	int nCurX = m_StartPos_g.x + no.DataX * ITEM_CELL_SIZE + (no.DataX * space) + no.DataW * ITEM_CELL_SIZE / 2;
	int nCurY = m_StartPos_g.y + no.DataY * ITEM_CELL_SIZE + (no.DataY * space) + no.DataH * ITEM_CELL_SIZE / 2;

	nItemSpr->setPosition(ccp(nCurX, m_size.height - nCurY));

	//颜色层
	nCurX = m_StartPos_g.x + no.DataX * ITEM_CELL_SIZE + 1 + (no.DataX * space);
	nCurY = m_StartPos_g.y + no.DataY * ITEM_CELL_SIZE + no.DataH * ITEM_CELL_SIZE - 1 + (no.DataY * space);
	ncolorLayer->setDialogPosition(ccp(nCurX, m_size.height - nCurY));
}

int KuiGiveVN::AddGiveObject(KUiDraggedObject* pObject, int nindex)
{
	if (!pObject) return false;
	for (int i = 0; i < 1; ++i)
	{
		KUiDraggedObject no;
		no.uGenre = pObject->uGenre;
		no.uId = pObject->uId;
		no.DataX = pObject->DataX;
		no.DataY = pObject->DataY;
		no.DataW = pObject->DataW;
		no.DataH = pObject->DataH;
		if (Item && pObject->uId > 0 && pObject->uId < MAX_ITEM)
		{
			char nItemSprPath[256];
			ZeroMemory(nItemSprPath, sizeof(nItemSprPath));
			if (Item[pObject->uId].GetImagePath())
				t_sprintf(nItemSprPath, "%s", Item[pObject->uId].GetImagePath());
			else
				t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");

			if (nItemSprPath[0])
			{
				g_StrLower(nItemSprPath);
				int m_nWidth, m_nHeight, nFrams;
				CCTexture2D* bgCur = NULL;
				SPRFRAMSINFO nSprInfo;
				ZeroMemory(&nSprInfo, sizeof(nSprInfo));
				bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);

				if (bgCur == NULL)
				{
					t_sprintf(nItemSprPath, "%s", "\\spr\\others\\问号.spr");
					g_StrLower(nItemSprPath);
					bgCur = _getinidata.findinidata_one(nItemSprPath, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
				}

				char nItemKey[64];
				ZeroMemory(&nItemKey, sizeof(nItemKey));
				t_sprintf(nItemKey, "item_%u", Item[pObject->uId].GetID());
				std::string nKey = nItemKey;
				CCSprite* nItemSpr = (CCSprite*)ParentNode_ItemEx->getChildByTagKey(nKey);
				if (!nItemSpr)
				{
					nItemSpr = CCSprite::createWithTexture(bgCur);
					nItemSpr->setTagbyKey(nKey);
					ParentNode_ItemEx->addChild(nItemSpr, 1);

					if (Item[pObject->uId].GetGenre() != item_equip && Item[pObject->uId].IsStack())
					{
						char stack[32];
						t_sprintf(stack, "%d", Item[pObject->uId].GetStackNum());
                        CCLOG("stack: %s", stack);
						LabelTTF* stuckCountlabel = LabelTTF::create(stack, _language_FontPath, 14);
						stuckCountlabel->setColor(Color3B::YELLOW);
						stuckCountlabel->setAnchorPoint(ccp(0, 0));
						stuckCountlabel->setPosition(ccp(0, 0));
						stuckCountlabel->setTagbyKey("stack");
						nItemSpr->addChild(stuckCountlabel, 1);
					}
				}
				m_giveItemData[nKey].uGenre = pObject->uGenre;
				m_giveItemData[nKey].uId = pObject->uId;
				m_giveItemData[nKey].nindex = nindex;
				m_giveItemData[nKey].DataX = pObject->DataX;
				m_giveItemData[nKey].DataY = pObject->DataY;
				m_giveItemData[nKey].DataW = pObject->DataW;
				m_giveItemData[nKey].DataH = pObject->DataH;
				m_giveItemData[nKey].nGenkind = UOC_ITEM_GIVE;

				strcat(nItemKey, "_color");
				std::string nColorKey = nItemKey;

				KuiEffect* ncolorLayer = (KuiEffect*)ParentNode_ItemEx->getChildByTagKey(nColorKey);
				if (!ncolorLayer)
				{
					Size _ccSize = Size(no.DataW * ITEM_CELL_SIZE - 2, no.DataH * ITEM_CELL_SIZE - 2);
					Color4B _ccColor = Color4B(0, 93, 57, 120);
					Size _ccPointOffset = Size(0, 0);
					int nTempColor = 0;
					if (Item[pObject->uId].GetGenre() == item_equip)
					{
						if (Item[pObject->uId].GetGoldId() > 0)
						{
							if (Item[pObject->uId].IsPlatina())
								nTempColor = 3;//白金
							else
								nTempColor = 2;//黄金
						}
						if (Item[pObject->uId].IsPurple()) //紫装
							nTempColor = 1;
					}

					ncolorLayer = KuiEffect::create(_ccPointOffset, _ccSize, _ccColor, nTempColor, this, callfuncN_selector(KuiGiveVN::layerCallBakc));
					ncolorLayer->setTagbyKey(nColorKey);
					ncolorLayer->setAnchorPoint(ccp(0, 0));
					ParentNode_ItemEx->addChild(ncolorLayer, 0);
				}

				UpdateItemImage(nItemSpr, ncolorLayer, no);

				KUiObjAtContRegion	Obj;
				Obj.Obj.uGenre = no.uGenre;
				Obj.Obj.uId = no.uId;
				Obj.Region.h = Obj.Region.v = 0;
				Obj.Region.Width = Obj.Region.Height = 0;
				Obj.nContainer = UOC_ITEM_GIVE;

				ITEM_IN_ENVIRO_PROP eProp = (ITEM_IN_ENVIRO_PROP)g_pCoreShell->
					GetGameData(GDI_ITEM_IN_ENVIRO_PROP, (unsigned long)&Obj, 0);
				//if (eProp == IIEP_NORMAL) //可用
				//else 
				if (eProp == IIEP_NOT_USEABLE)  //不可用
				{
					Color4B color_ = Color4B(97, 2, 0, 120);
					ncolorLayer->setDialogColor(color_);
				}
				//else if (eProp == IIEP_SPECIAL) //其他特殊物品
			}
		}
	}
	return true;
}
