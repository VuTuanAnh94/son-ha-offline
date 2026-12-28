#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiTaskInfo.h"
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
#include "../engine/Text.h"

#include "Kuitasktrace.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
KuiTaskInfo::KuiTaskInfo()
{
	isOpen = false;
	__isCanMove=true;
	m_bScrolling=false;
	pmainListView = NULL;
	ptaskMsglistView = NULL;
	colorLayer    = NULL;
	m_pMainLayer = NULL;
	__nSelIndex    = -1;
	__nCount     = 0;
	//ZeroMemory(nFindPath,sizeof(nFindPath));
	nFindPath.clear();
	_curTaskIndex = 0;
}

KuiTaskInfo::~KuiTaskInfo()
{
	m_IndexIDIni.Clear();
	m_IndexData.Clear();
	nFindPath.clear();
	isOpen = false;
	colorLayer   = NULL;
}

//创建确定弹出框
KuiTaskInfo * KuiTaskInfo::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiTaskInfo * popLayer = KuiTaskInfo::create();
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTaskInfo::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//精灵帧缓存
	//CCSpriteFrameCache * sfCache = CCSpriteFrameCache::sharedSpriteFrameCache();
	//sfCache->addSpriteFramesWithFile("p_tips.plist");
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();
	/*ccColor4B color = ccc4(112, 128, 144, 150);
	CCLayerColor * colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setPosition(CCPointMake(0,0));
	//colorLayer->setContentSize(winSize);//设置和窗口的大小
	this->addChild(colorLayer);
	*/
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮助\\复杂帮助2.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_Task= spriteBox;
	spriteBox->setPosition(ccp((origin.x+visibleSize.width)/2, (origin.y + visibleSize.height)/2));
	this->addChild(spriteBox);
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak = m_origin = spriteBox->getPosition();

	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiTaskInfo::addDialogData()
{
	if  (!g_pCoreShell) return;

	/*pMoneyLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//统帅
	pMoneyLabel->setAnchorPoint(ccp(0,0));
	pMoneyLabel->setPosition(ccp(70,35));
	ParentNode_Task->addChild(pMoneyLabel,1);
*/
	m_pMainLayer = Layer::create();
	ParentNode_Task->addChild(m_pMainLayer);

	
	m_IndexIDIni.Load("\\Ui\\uitasklist.ini");
	AddTaskIndex();

	// Create the checkbox
	/*char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\组队\\组队开关.spr");
	g_StrLower(nSprName);*/
  

	pmainListView = ListView::create();
	// set list view direction
	pmainListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	pmainListView->setTouchEnabled(true);
	pmainListView->setBounceEnabled(true);
	pmainListView->setBackGroundImage("loadingStart.png");
	pmainListView->setBackGroundImageScale9Enabled(true);
	//listView->setBackGroundColorOpacity(0);
	pmainListView->setBackGroundImageColor(ccc3(0,30,19));
	pmainListView->setBackGroundImageOpacity(10);
	pmainListView->setSize(CCSizeMake(120, 250));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	pmainListView->setPosition(ccp(20,26));
	pmainListView->addEventListenerListView(this, listvieweventselector(KuiTaskInfo::selectedMainListItemEvent));
	//m_pMainLayer->addChild(pmainListView);
	ParentNode_Task->addChild(pmainListView);
	pmainListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

	btnMsgSize.width  =245;
    btnMsgSize.height =16;

	ptaskMsglistView = ListView::create();
	// set list view direction
	ptaskMsglistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	ptaskMsglistView->setTouchEnabled(true);
	ptaskMsglistView->setBounceEnabled(true);
	ptaskMsglistView->setBackGroundImage("loadingStart.png");
	ptaskMsglistView->setBackGroundImageScale9Enabled(true);
	//listView->setBackGroundColorOpacity(0);
	ptaskMsglistView->setBackGroundImageColor(ccc3(0,30,19));
	ptaskMsglistView->setBackGroundImageOpacity(10);
	ptaskMsglistView->setSize(CCSizeMake(265, 220)); //250
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	ptaskMsglistView->setPosition(ccp(150,56));
	ptaskMsglistView->addEventListenerListView(this, listvieweventselector(KuiTaskInfo::selectedMsgListItemEvent));
	//m_pMainLayer->addChild(ptaskMsglistView);
	ParentNode_Task->addChild(ptaskMsglistView);
	ptaskMsglistView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

	btnNewSize.width = 100; //120
	btnNewSize.height= 28;
	btnCurSize.width = 100;
	btnCurSize.height= 16;
	/*Button* custom_button = Button::create();
	custom_button->setName("TextButton");
	custom_button->setTouchEnabled(true);
	custom_button->loadTextures("ui/state/life_normal.png", "ui/state/life_pk.png", "");
	custom_button->setScale9Enabled(true);
	custom_button->setSize(btnNewSize);

	Layout *custom_item = Layout::create();
	custom_item->setSize(btnNewSize);
	custom_button->setPosition(ccp(btnNewSize.width/2,btnNewSize.height/2));
	custom_item->addChild(custom_button);
	pmainListView->pushBackCustomItem(custom_item);
	custom_button->setTitleText(UTEXT("测试测试测试",1));
	*/
	for (int i=0;i<__nCount;i++)
	{
		KTaskIndexNode *SelNode = m_IndexData.GetItem(i);
		if (!SelNode) continue;

		if (SelNode->nTaskId==-1)
		{//是父节点
			Button* custom_button = Button::create();
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(true);
			custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			custom_button->setSize(btnNewSize);

			Layout *custom_item = Layout::create();
			custom_item->setSize(btnNewSize);
			custom_button->setPosition(ccp(btnNewSize.width/2,btnNewSize.height/2));
			custom_item->addChild(custom_button);
			pmainListView->pushBackCustomItem(custom_item);
			custom_button->setTag(i+1);
			custom_button->setTagbyKey("-1");//是父节点
			custom_button->setUserData(SelNode);
			//pmainListView->insertCustomItem(custom_item,SelNode->nIndex+1);
			char nTempInfo[128];
			t_sprintf(nTempInfo,"%s",SelNode->szMsg);
			custom_button->setTitleText(translate(nTempInfo));//vh by tuanln huong dan nhiem vu button con
			custom_button->setTitleColor(Color3B::YELLOW);
		}
	}
	pmainListView->refreshView();
	pmainListView->jumpToBottom();

	/*ccColor4B color = ccc4(112, 128, 144, 150);
	colorLayer = CCLayerColor::create(color);//颜色层
	colorLayer->setPosition(CCPointMake(0,0));
	colorLayer->setContentSize(CCSizeMake(0,0));  //设置和窗口的大小
	ParentNode_Task->addChild(colorLayer,1000);
	*/
	//创建一个动作 改变精灵颜色
	//red = CCTintBy::create(0.2,0,-255,-255);//持续时间+颜色 
	//red->retain();
}

void KuiTaskInfo::addmsgInfo(char *nMsgInfo,int nIsBtn,int nMsgIndex)
{
	if  (!ptaskMsglistView || !nMsgInfo) return;
	char contentt[1024];
	t_sprintf(contentt,"%s",nMsgInfo);

	/*ccFontDefinition strokeTextDef;
	strokeTextDef.m_fontSize = 12;
	strokeTextDef.m_fontName = std::string(UI_GAME_FONT_SONG);//_language_FontPath
	strokeTextDef.m_stroke.m_strokeEnabled = true;
	strokeTextDef.m_stroke.m_strokeColor   = Color3B::BLACK;
	strokeTextDef.m_stroke.m_strokeSize    = 1.5;
	strokeTextDef.m_fontFillColor          = Color3B::WHITE;
	strokeTextDef.m_alignment              = kCCTextAlignmentCenter;
	// stroke only label
	LabelTTF* custom_button = LabelTTF::createWithFontDefinition(UTEXT(nTempInfo,1).c_str(),strokeTextDef);
	*/
	//LabelTTF* custom_button = LabelTTF::create(UTEXT(nTempInfo,1).c_str(),_language_FontPath,12);
	//custom_button->setTagbyKey("TextLabel");
	//custom_button->setTouchEnabled(true);
	//custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
	//custom_button->setScale9Enabled(true);
	//custom_button->setSize(btnMsgSize);


	ccColor3B ccNameColor = { 255,255,255 };
	ccColor3B ccContColor = { 255,255,255 };
	ccColor3B Color3B_GREEN_ = { 146,255,143 }; //146,255,143
	ccColor3B Color3B_BLUE_ = { 100,100,255 };
	ccColor3B ccZIse_ = { 188,64,255 };

	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));


	CCSize nRenderSize;
	nRenderSize.width  = btnMsgSize.width-5;
	nRenderSize.height = 12;
	RichText  * chatRickText = RichText::create();//WithParentSize(nParentSize);
	chatRickText->setSize(nRenderSize);
	chatRickText->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
	chatRickText->setAnchorPoint(ccp(0,0));

	//RichElementText* nCurMsg = RichElementText::create(1,Color3B::YELLOW,255,translate(nTempInfo).c_str(),_language_FontPath,12); 
	//chatRickText->pushBackElement(nCurMsg);




	std::string nTempContent = contentt;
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
								if (nColorIndex>-1)
									colorIndex = nColorIndex;
								else
								{//没有的就是数字标示
									char nTenpChr[32];
									t_sprintf(nTenpChr, "%s", _strColor.c_str());
									colorIndex = g_Atoui(nTenpChr);
								}
							}

							if (colorIndex >= s_nColorCount) colorIndex = 7;
							if (colorIndex<0) colorIndex = 7;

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

									//if (nItemDwidx>0)
									//{//如果有连接　就增加按钮
									//	CCMenuItemFont *ttsItem = CCMenuItemFont::create(translate(nPath).c_str(), this, menu_selector(Kuiplayerfun::menuTtsCallback));
									//	CCSize _ITenSize = ttsItem->getTextSize();
									//	ttsItem->setTextColor(ccStrtColor);
									//	ttsItem->setFontSizeObj(_fontSize);
									//	/* ttsItem->setPositionX(_ITenSize.width/2);
									//	ttsItem->setPositionY(_fontSize/2);*/

									//	ttsItem->setCustomTag(nItemDwidx);
									//	ttsItem->setTagbyKey(scrSendName);

									//	if (typeName)
									//		ttsItem->setTempString(sendName);

									//	/* CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
									//	selectionMenu->setAnchorPoint(ccp(0,0));
									//	selectionMenu->setContentSize(_ITenSize);*/
									//	RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, Color3B::WHITE, 255, ttsItem);
									//	chatRickText->pushBackElement(_custTomNode);
									//}
									//else
									{//否则增加文字
										RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
										Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
										if (Msg)
											chatRickText->pushBackElement(Msg);
									}
								}
							}
							else
							{//如果没有找到 '<c>'
								_strColorContent = nFirstContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
								t_sprintf(nPath, "%s", _strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
					RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
								RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
									if (nColorIndex>-1)
										colorIndex = nColorIndex;
									else
									{//没有的就是数字标示
										char nTenpChr[32];
										t_sprintf(nTenpChr, "%s", _strColor.c_str());
										colorIndex = g_Atoui(nTenpChr);
									}
								}

								if (colorIndex >= s_nColorCount) colorIndex = 7;
								if (colorIndex<0) colorIndex = 7;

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

										//if (nItemDwidx>0)
										//{
										//	CCMenuItemFont *ttsItem = CCMenuItemFont::create(translate(nPath).c_str(), this, menu_selector(Kuiplayerfun::menuTtsCallback));
										//	CCSize _ITenSize = ttsItem->getTextSize();
										//	ttsItem->setTextColor(ccStrtColor);
										//	ttsItem->setFontSizeObj(_fontSize);
										//	/*ttsItem->setPositionX(_ITenSize.width/2);
										//	ttsItem->setPositionY(_fontSize/2);*/

										//	ttsItem->setCustomTag(nItemDwidx);
										//	ttsItem->setTagbyKey(scrSendName);

										//	if (typeName)
										//		ttsItem->setTempString(sendName);

										//	/*CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
										//	selectionMenu->setAnchorPoint(ccp(0,0));
										//	selectionMenu->setContentSize(_ITenSize);*/
										//	RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, Color3B::WHITE, 255, ttsItem);
										//	chatRickText->pushBackElement(_custTomNode);
										//}
										//else
										{
											RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
											Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											if (Msg)
												chatRickText->pushBackElement(Msg);
										}

									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath, "%s", _strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
									RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
						if (Msg)
							chatRickText->pushBackElement(Msg);
					}
					//-------------------------------------------------------------------------------------------后面部分判断结束	
					/*char nPath[256];
					t_sprintf(nPath,"%s",nNxetContent.c_str());
					RichElementText* Msg = RichElementText::create(2,ccContColor,255,nPath,_language_FontPath,__FontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
					if (Msg)
					chatRickText->pushBackElement(Msg);*/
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
					RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
						if (nColorIndex>-1)
							colorIndex = nColorIndex;
						else
						{//没有的就是数字标示
							char nTenpChr[32];
							t_sprintf(nTenpChr, "%s", _strColor.c_str());
							colorIndex = g_Atoui(nTenpChr);
						}
					}

					if (colorIndex >= s_nColorCount) colorIndex = 7;
					if (colorIndex<0) colorIndex = 7;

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

							//if (nItemDwidx>0)
							//{
							//	CCMenuItemFont *ttsItem = CCMenuItemFont::create(translate(nPath).c_str(), this, menu_selector(Kuiplayerfun::menuTtsCallback));
							//	CCSize _ITenSize = ttsItem->getTextSize();
							//	ttsItem->setTextColor(ccStrtColor);
							//	ttsItem->setFontSizeObj(_fontSize);
							//	/*ttsItem->setPositionX(_ITenSize.width/2);
							//	ttsItem->setPositionY(_fontSize/2);*/

							//	ttsItem->setCustomTag(nItemDwidx);
							//	ttsItem->setTagbyKey(scrSendName);

							//	if (typeName)
							//		ttsItem->setTempString(sendName);

							//	/*CCMenu *selectionMenu = CCMenu::create(ttsItem, NULL);
							//	selectionMenu->setAnchorPoint(ccp(0,0));
							//	selectionMenu->setContentSize(_ITenSize);*/
							//	RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2, Color3B::WHITE, 255, ttsItem);
							//	chatRickText->pushBackElement(_custTomNode);
							//}
							//else
							{
								RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
									chatRickText->pushBackElement(Msg);
							}
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f - n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath, "%s", _strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
						// char nPath[__FontSize8];
						t_sprintf(nPath, "%s", nNxetContent_f_f.c_str());
						RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(nPath).c_str(), _language_FontPath, __FontSize);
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
		 //t_sprintf(nPath,"%s",nNxetContent.c_str());
			RichElementText* Msg = RichElementText::create(2, ccContColor, 255, translate(contentt).c_str(), _language_FontPath, __FontSize);
			Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
			if (Msg)
				chatRickText->pushBackElement(Msg);
		}
		//-------------------------------------------------------------------------------------------判断结束
	}



	chatRickText->adaptRenderers();
	nRenderSize = chatRickText->getRenderSize();
	chatRickText->setSize(nRenderSize);

	Layout *custom_item = Layout::create();
	custom_item->setSize(nRenderSize);
	//custom_button->setPosition(ccp(btnMsgSize.width/2,btnMsgSize.height/2));
	chatRickText->setPosition(ccp(0,0/*nRenderSize.height/2*/));
	custom_item->addChild(chatRickText,2,2);

	if (nIsBtn)
	{//是按扭
		Button* custom_button = Button::create();
		custom_button->setName("TextButton");
		//custom_button->setItemDwidx(nItemDwidx);
		//custom_button->setItemName("");
		custom_button->loadTextures("ui/textbg.png", "ui/state/life_pk.png","");
		custom_button->setOpacity(0); //255为完全不透明 0为完全透明
		custom_button->setAnchorPoint(ccp(0,0));
		custom_button->setScale9Enabled(true);
		CCSize nBtnSize;
		nBtnSize.width = nRenderSize.width - 50;
		nBtnSize.height= nRenderSize.height;
		custom_button->setSize(nBtnSize);
		custom_button->setTitleFontSize(12);

		//一行的就对 多行出现问题 
		int nRowS = chatRickText->getRenderRows();
		if  (nRowS>1)
		{
			float nh = nRenderSize.height/nRowS; //每行的高度
			custom_button->setPosition(ccp(0,chatRickText->getPosition().y-3-(nRowS-1)*nh));
		}
		else
			custom_button->setPosition(ccp(0,chatRickText->getPosition().y-3));

		//开始绑定数据
		//nFindPath[nMsgIndex]
		if (nMsgIndex>=0 && nMsgIndex < MAX_TASK_MESSAGE_MUM)
		     custom_button->setUserData(&nFindPath[nMsgIndex]);
		
		custom_item->addChild(custom_button,1,1);
	}
	
	
	ptaskMsglistView->pushBackCustomItem(custom_item);
	ptaskMsglistView->refreshView();
	ptaskMsglistView->jumpToBottom();

}

void KuiTaskInfo::addmsgBtnInfo(KTaskPathInfo* pMsg)
{
	if  (!ptaskMsglistView || !pMsg) return;

	int nCurMsgidex=pMsg->nMsgIndex;

	if (nCurMsgidex>-1 && nCurMsgidex < MAX_TASK_MESSAGE_MUM)
	{
		nFindPath[nCurMsgidex].nMsgidx=pMsg->nMsgIndex;
		nFindPath[nCurMsgidex].nTsakType=pMsg->nTaskType;
		nFindPath[nCurMsgidex].nMapIdx=pMsg->nMapIdx;
		nFindPath[nCurMsgidex].nXpos=pMsg->nMapXpos;
		nFindPath[nCurMsgidex].nYpos=pMsg->nMapYpos;
		nFindPath[nCurMsgidex].nFigthModel = pMsg->nFigthModel;
		
        // In ra giá tr? ?? ki?m tra
        char str[256] = { 0 };
        t_sprintf(str,
            "nMsgidx: %d, nTsakType: %d, nMapIdx: %d, nXpos: %d, nYpos: %d, nFigthModel: %d __nSelIndex: %d _curTaskIndex: %d",
            pMsg->nMsgIndex,
            pMsg->nTaskType,
            pMsg->nMapIdx,
            pMsg->nMapXpos,
            pMsg->nMapYpos,
            pMsg->nFigthModel,
			__nSelIndex,
			_curTaskIndex
        );
        CCLOG("KuiTaskInfo::addmsgBtnInfo: %s", str);
		
	}
	else
	{
		char str[128] = { 0 };
		t_sprintf(str, "%s", translate(strCoreInfo["Task_Data_Error"].c_str()).c_str());
		ccMessageBox_new(str);
	}
	
	Kuitasktrace* layer = dynamic_cast<Kuitasktrace*>(g_GameWorld->getChildByTag(OBJ_NODE_TASKTRACE));
	if (layer)
	{
		if (__nSelIndex == layer->getSelIndex())	
		{
			Kuitasktrace* layer = dynamic_cast<Kuitasktrace*>(g_GameWorld->getChildByTag(OBJ_NODE_TASKTRACE));
			if (layer)
			{
				layer->addmsgTraceBtnInfo(pMsg);
			}
		}
	}
	
	
	/*Button* custom_button = Button::create();
	custom_button->setName("TextButton");
	custom_button->setTouchEnabled(true);
	custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
	custom_button->setScale9Enabled(true);
	custom_button->setSize(btnMsgSize);

	Layout *custom_item = Layout::create();
	custom_item->setSize(btnMsgSize);
	custom_button->setPosition(ccp(btnMsgSize.width/2,btnMsgSize.height/2));
	custom_item->addChild(custom_button);
	pmainListView->pushBackCustomItem(custom_item);
	//custom_button->setTag(i+1);
	//custom_button->setTagbyKey("-1");//是父节点
	//custom_button->setUserData(SelNode);
	//pmainListView->insertCustomItem(custom_item,SelNode->nIndex+1);
	char nTempInfo[128];
	t_sprintf(nTempInfo,"%s",nMsgInfo);
	custom_button->setTitleText(UTEXT(nTempInfo,1));
	custom_button->setTitleColor(Color3B::YELLOW);
	*/

}

void KuiTaskInfo::AddTaskIndex()
{
	//KRankIndex  *pIncome;
	KTaskIndexNode Node;
	char szSec[32]={0};
	int i, nValue;
	//if(!m_IndexIDIni.IsSectionExist("Main"))
	__nCount =m_IndexIDIni.GetSectionCount();

	for(i = 0;i < __nCount;i++)
	{
		//memcpy(&Node, pIncome, sizeof(KRankIndex));
		Node.nIndex=i;
		t_sprintf(szSec, "%d", i);
		m_IndexIDIni.GetString(szSec, "Name","", Node.szMsg,MAX_TASK_MESSAGE_LENGTH);

		Node.nMsgLen = strlen(Node.szMsg);

		m_IndexIDIni.GetString(szSec, "Unit","", Node.szUnit, sizeof(Node.szUnit));
		m_IndexIDIni.GetInteger(szSec,"TaskId", -1, &nValue);
		Node.nTaskId = nValue;
		m_IndexIDIni.GetInteger(szSec,"Type", 0, &nValue);
		Node.nType = nValue;
		m_IndexIDIni.GetInteger(szSec,"Class", 0, &nValue);
		Node.nClass = nValue;
		m_IndexIDIni.GetInteger(szSec,"Trace", 0, &nValue);
		Node.nTrace = nValue;
		m_IndexIDIni.GetInteger(szSec,"Count", 0, &nValue);
		Node.nCount = nValue;
		m_IndexData.AddItem(Node);
	}
	//m_bIsIndexDataChange = TRUE;

}

void KuiTaskInfo::removeitems()
{
	if  (!pmainListView) return;
	/*CCArray *items = pmainListView->getItems();
	if  (!items)  return;
	int items_count = items->count();*/
	Vector<Widget*> items = pmainListView->getItems();
	int items_count = items.size();

	for (int i=0;i<items_count;i++)
	{
		Widget *item = pmainListView->getItem(i);
		if  (item)
		{
			Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
			if  (button)
			{
				KTaskIndexNode *nCurData = (KTaskIndexNode *)button->getUserData();
				if (nCurData && nCurData->nTaskId!=-1)
				    pmainListView->removeItem(i);

				if (nCurData && nCurData->nTaskId==-1)
				{
                   if  (button->getCustomState())
				       button->setCustomState(false);
				}

				if (!nCurData)
					pmainListView->removeItem(i);
			}
			else
				pmainListView->removeItem(i);
		}
		pmainListView->refreshView();
	}
}

void KuiTaskInfo::selectedMsgListItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
		{
			ListView* listViewEx = static_cast<ListView*>(pSender);
			if (listViewEx)
			{
				int nSelIndex_ = listViewEx->getCurSelectedIndex();

				Widget *item = listViewEx->getItem(nSelIndex_);
				if  (item)
				{
					Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
					if  (button)
					{
						nNewTaskFindPath * nCurPtr =(nNewTaskFindPath *)button->getUserData();
						if (nCurPtr)
						{//开始传送
							if (nCurPtr->nMapIdx>0)
							{
								if (g_pCoreShell)
								{
									KUiTongYong nPos;
									ZeroMemory(&nPos,sizeof(nPos));
									nPos.inKind=1;
									nPos.inParma=nCurPtr->nMapIdx;
									nPos.inParmb=nCurPtr->nXpos;
									nPos.inParmc=nCurPtr->nYpos;
									nPos.inParmd= nCurPtr->nFigthModel;
									if (g_pCoreShell)
									   g_pCoreShell->OperationRequest(GOI_PLAYER_SYSSHOP,(unsigned long)&nPos,0);
								}
							}
						}
					}
				}
			}
		}
	    break;
	case LISTVIEW_ONSELECTEDITEM_END:
		break;
	default:
		break;
	}
}

void KuiTaskInfo::selectedMainListItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
	char msg[64];
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
		{
			if (ptaskMsglistView)
				ptaskMsglistView->removeAllItems();

			ListView* listViewEx = static_cast<ListView*>(pSender);
			if (listViewEx)
			{
				__nSelIndex = listViewEx->getCurSelectedIndex();
				
				Widget *item = listViewEx->getItem(__nSelIndex);
				if  (item)
				{
					Button *button = static_cast<Button*>(item->getChildByName("TextButton"));
					if  (button)
					{
						KTaskIndexNode *nCurData = (KTaskIndexNode *)button->getUserData();
						if (nCurData)
						{
							if (nCurData->nTaskId==-1)
							{
								/*char mTemp[64];
								t_sprintf(mTemp,"%d",nCurData->nIndex);
								ccMessageBox_new(mTemp,"test");*/
								if (nCurData->nCount>0 && !button->getCustomState())
								{
									for (int i=0;i<nCurData->nCount;i++)
									{
										KTaskIndexNode *SelNode = m_IndexData.GetItem(nCurData->nIndex+1+i);
										if (!SelNode) continue;
										Button* custom_button = Button::create();
										custom_button->setName("TextButton");
										custom_button->setTouchEnabled(true);
										custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
										custom_button->setScale9Enabled(true);
										custom_button->setSize(btnCurSize);

										Layout *custom_item = Layout::create();
										custom_item->setSize(btnCurSize);
										custom_button->setPosition(ccp(btnCurSize.width/2,btnCurSize.height/2));
										custom_item->addChild(custom_button);
										//custom_item->setPositionX(btnNewSize.width/2);
										//pmainListView->pushBackCustomItem(custom_item);
										//custom_button->setTag(i+1);
										//custom_button->setTagbyKey("-1");//是父节点
										custom_button->setUserData(SelNode);
										pmainListView->insertCustomItem(custom_item,__nSelIndex+1+i);
										char nTempInfo[128];
										t_sprintf(nTempInfo,"%s",SelNode->szMsg);
										custom_button->setTitleText(translate(nTempInfo));
										custom_button->setTitleColor(Color3B::WHITE);
									}
									pmainListView->refreshView();
									button->setCustomState(true);
								}
								else
								{	//如果是打开的 第二次按下 就删除						
									removeitems();
									removeitems();
									removeitems();
									removeitems();
									button->setCustomState(false);
								}

								_curTaskIndex = 0;
							}
							else
							{//打开其他的
								/*char mTemp[64];
								t_sprintf(mTemp,"%d/%d",nCurData->nIndex,__nSelIndex);
								ccMessageBox_new(mTemp,"test");*/
								if (nCurData->nTaskId>0) 
								{
									_curTaskIndex = nCurData->nTaskId;

									KUiScrptinfo nVal;
									memset(&nVal, 0, sizeof(KUiScrptinfo));
									if (g_pCoreShell)
									   g_pCoreShell->GetGameData(GDI_SCRIPT_VAL_WITH, (long)&nVal,1,nCurData->nTaskId);  //执行脚本返回的内容
									//UIMessageBox2(SelNode->szMsg);
								}
							}
						}
						/*if (button->GetTagbyKey()=="-1")
						{//点击的是父项目
							char mTemp[64];
							t_sprintf(mTemp,"%d",button->getTag());
							ccMessageBox_new(mTemp,"test");
						}
						else
						{//点击的是子项目
						}*/
					}
				}

				/*Button* custom_button = Button::create();
				custom_button->setName("TextButton");
				custom_button->setTouchEnabled(true);
				custom_button->loadTextures("ui/state/life_normal.png", "ui/state/life_pk.png", "");
				custom_button->setScale9Enabled(true);
				custom_button->setSize(btnNewSize);

				Layout *custom_item = Layout::create();
				custom_item->setSize(btnNewSize);
				custom_button->setPosition(ccp(btnNewSize.width/2,btnNewSize.height/2));
				custom_item->addChild(custom_button);
				pmainListView->insertCustomItem(custom_item,__nSelIndex+1);
				char nTempInfo[64];
				t_sprintf(nTempInfo,"测试测试_%d",__nSelIndex+1);
				custom_button->setTitleText(UTEXT(nTempInfo,1));
				custom_button->setTitleColor(Color3B::YELLOW);*/
				//pmainListView->refreshView();
				//pmainListView->jumpToBottom();
			}	
			break;
		}
	case LISTVIEW_ONSELECTEDITEM_END:
		//removeitems();
		break;
	default:
		break;
	}
}
//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiTaskInfo::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\主界面\\任务\\任务指南.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
    ImageView *titleImg = ImageView::create();
	titleImg->loadTextureByData(bgCur);
	titleImg->setPosition(ccp(m_size.width/2-7,m_size.height-12));
	//m_pMainLayer->addChild(titleImg);
	ParentNode_Task->addChild(titleImg);
	//关闭
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\帮助\\复杂帮助2-关闭.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_Leave_normal = CCSprite::createWithTexture(bgCur);
	sprite_Leave_normal->setAnchorPoint(ccp(0,0));
	bgCur = _getinidata.findinidata_one(nSprName,2,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return ;
	CCSprite * sprite_Leave_select = CCSprite::createWithTexture(bgCur);
	sprite_Leave_select->setAnchorPoint(ccp(0,0));

	CCMenuItemSprite * LeaveConfirm = CCMenuItemSprite::create(sprite_Leave_normal, sprite_Leave_select, this, menu_selector(KuiTaskInfo::btnCallBackFunc));
	LeaveConfirm->setPosition(ccp(m_size.width/2-9,13));
	LeaveConfirm->setTag(1);

	//加入菜单
	CCMenu * menu = CCMenu::create(LeaveConfirm,NULL);
	menu->setAnchorPoint(ccp(0,0));
	menu->setPosition(ccp(0,0));             //菜单位置设置为弹出框左下
	ParentNode_Task->addChild(menu);         //加到父层里


	//btnPageBox_c = Button::create();
	//btnPageBox_c->setTouchEnabled(true);
	//btnPageBox_c->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	//btnPageBox_c->setTitleFontSize(nTempFontSize);
	//btnPageBox_c->setTitleText(UTEXT("城市", 1).c_str());
	//btnPageBox_c->setPosition(ccp(40 + (check_btn_normal->getContentSize().width + 2) * 2, m_size.height - 31));
	//btnPageBox_c->setTag(3);
	////btnPageBox[i]->setTagbyKey("1");
	//btnPageBox_c->addTouchEventListener(this, toucheventselector(Kuiplayerfun::touchPageBtnEvent));
	//m_pLayer->addChild(btnPageBox_c);


	Button* custom_button = Button::create();
	//custom_button->setName("TextButton");
	custom_button->setTouchEnabled(true);
	custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
	custom_button->setScale9Enabled(true);
	custom_button->setSize(btnNewSize);
	custom_button->setTitleFontSize(14);
	custom_button->setTitleText(translate(strCoreInfo["Btn_Task_Tracking"].c_str()).c_str());
	custom_button->setTag(1);
	custom_button->addTouchEventListener(this, toucheventselector(KuiTaskInfo::touchPageBtnEvent));
	custom_button->setPosition(ccp(m_size.width / 2, 38));
	ParentNode_Task->addChild(custom_button);

	Button* custom_button_1 = Button::create();
	custom_button_1->setTouchEnabled(true);
	custom_button_1->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
	custom_button_1->setScale9Enabled(true);
	custom_button_1->setSize(btnNewSize);
	custom_button_1->setTitleFontSize(14);
	custom_button_1->setTitleText(translate(strCoreInfo["Btn_Task_Un_Tracking"].c_str()).c_str());
	custom_button_1->setTag(2);
	custom_button_1->addTouchEventListener(this, toucheventselector(KuiTaskInfo::touchPageBtnEvent));
	custom_button_1->setPosition(ccp(m_size.width / 2+30+ btnNewSize.width, 38));
	ParentNode_Task->addChild(custom_button_1);
	
}

void KuiTaskInfo::touchPageBtnEvent(CCObject *pSender, TouchEventType type)
{
	if (!g_pCoreShell || !g_GameWorld) return;

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
	{
		if (pSender)
		{
			Button* nTbtn = (Button*)pSender;
			switch (nTbtn->getTag())
			{
			case 1://追踪任务
			{
				Kuitasktrace* layer = dynamic_cast<Kuitasktrace*>(g_GameWorld->getChildByTag(OBJ_NODE_TASKTRACE));
				if (layer)
				{
					layer->setSelIndex(_curTaskIndex);
					layer->setCurVisible(true);
					//char str[128] = { 0 };
					//t_sprintf(str, "__nSelTraceIndex, __nSelIndex %d-%d", __nSelTraceIndex, __nSelIndex);
					//ccMessageBox_new(str);
				}
			}
				break;
			case 2://放弃追踪
			{
				Kuitasktrace* layer = dynamic_cast<Kuitasktrace*>(g_GameWorld->getChildByTag(OBJ_NODE_TASKTRACE));
				if (layer)
				{
					layer->setSelIndex(-1);
					layer->setCurVisible(false);
				}
			}
				break;
			default:
				break;
			}
		}
	}	
	break;
	case TOUCH_EVENT_MOVED://Touch Move
		break;
	case TOUCH_EVENT_ENDED://Touch Up
	{
	}
	break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}

}
//点击按钮回调函数
void KuiTaskInfo::oktouchEvent(CCObject *pSender, TouchEventType type)
{
	if  (!g_pCoreShell || !g_GameWorld) return;

	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
			buttonCallBackFunc(NULL);
		}
		break;
	case TOUCH_EVENT_MOVED://Touch Move
		break;
	case TOUCH_EVENT_ENDED://Touch Up
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				//nTbtn->setTitleColor(Color3B::WHITE);
				//if  (nTbtn->getTag()==1)
				//{

				//}
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}

void KuiTaskInfo::btnCallBackFunc(CCObject * pSender)
{
	if (!g_pCoreShell|| !g_GameWorld) return;

	CCNode * node = NULL;
	if (pSender)
	{
		node= dynamic_cast<CCNode *>(pSender);
		switch(node->getTag())
		{
		case 1:
			 buttonCallBackFunc(NULL);
			break;
		case 2:
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
			break;
		default:
			break;
		}
	}
}
//执行上层对象的回调函数，关闭弹出框
void KuiTaskInfo::buttonCallBackFunc(CCObject * pSender)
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
void KuiTaskInfo::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


CCRect KuiTaskInfo::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	//visibleSize
	rc.size       = pNode->getContentSize();

	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	
	return rc;
}

void KuiTaskInfo::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_Task->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_Task->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

//移动中
void KuiTaskInfo::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	CCPoint point   = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_Task->setPosition(ccpAdd(ParentNode_Task->getPosition(),diff));
	m_origin      = ParentNode_Task->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool KuiTaskInfo::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width, m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	if (m_bScrolling)
		return true;
	else
		return false;
}

//--------------------------------------------------------------------------
//	功能：更新队伍信息
//--------------------------------------------------------------------------
void KuiTaskInfo::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
		
	}
}

void KuiTaskInfo::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}