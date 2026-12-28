#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiChatList.h"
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
#include "gamecore/KPlayer.h"
#include "vn/gameui/KuiSelPlayerChatFunVN.h"
#include "../gameui/KuiShowSprite.h"
#include "../gameui/KuiFaceSelector.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;
#define MSG_MAX_COUNT	5
KuiChatList::KuiChatList()
{
	isOpen = false;
	//memset(Skills,0,sizeof(KUiSkillData) * 50);
	//pMoneyLabel       = NULL;
	//pXuLabel          = NULL;
	//colorLayer        = NULL;
	red               = NULL;
	picSelbtn    = NULL;
	//m_nMoney = 0;
	//m_nXu = 0;
	//m_nNumObjects = 0;
	//m_StartPos.x=0;
	//m_StartPos.y=0;
	m_pTatCa  = NULL;
	//m_array    = NULL;
	listView   = NULL;
	nPlayerFun = NULL;

	_colorTable[0]=Color3B::WHITE;
	_colorTable[1]=Color3B::YELLOW;
	_colorTable[2]=ccc3(128,128,255);//Color3B::BLUE;
	_colorTable[3]=Color3B::MAGENTA;
	_colorTable[4]=Color3B::RED;
	_colorTable[5]=Color3B::GREEN;
	_colorTable[6]=Color3B::BLACK;
	_colorTable[7]=Color3B::ORANGE;
	_colorTable[8]=ccc3(169,255,224);
	_listSize = Size(380,90);
	
    //add by khanh
    __nSelIndex          = -1;
    __playrSelIndex      = -1;
    __playerListCount    = 0;
    __CurSelPad = CH_ALL_LIST;
    elementRenderer_Bak = nullptr;
}

KuiChatList::~KuiChatList()
{
	isOpen = false;
	//pMoneyLabel  = NULL;
	//colorLayer   = NULL;
	//CC_SAFE_RELEASE(m_array);
	if (red)
	    red->release();
}

//创建确定弹出框
KuiChatList * KuiChatList::create(Size listSize,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiChatList * popLayer = KuiChatList::create();

	popLayer->_listSize = listSize;
    CCLOG("KuiChatList::addDialogData 36");
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiChatList::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiChatList::addDialogData() 
{
    CCLOG("KuiChatList::addDialogData 58");
	winSize = CCDirector::sharedDirector()->getWinSize();
	bgSize = _listSize;

    // Create the checkbox
/*	char nSprName[128] = { 0 };
    int m_nWidth, m_nHeight, nFrams;
    CCTexture2D* bgCur = NULL;
    SPRFRAMSINFO nSprInfo;
    ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    ZeroMemory(nSprName, sizeof(nSprName));
    

	t_sprintf(nSprName, "%s", "\\ui\\chatlist\\chatlistbox.spr"); //\\spr\\Ui3\\loginui\\startbtn\\log_2_start.spr"
	g_StrLower(nSprName);
	CCTexture2D* qiang = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (qiang)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);//???????????????? ????????????
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		CCSprite* _normal_sprite = CCSprite::createWithTexture(pNormalTexture);
		ParentNode_Team = _normal_sprite;

		CCSize contentSize = _normal_sprite->getContentSize();

		_normal_sprite->setPosition(ccp(0,0));
		this->addChild(_normal_sprite);

		m_size = contentSize;
		m_origin = _normal_sprite->getPosition(); 
	}
*/

	ParentNode_Team = Sprite::create("ui_vn/KuiChatList/khungchat.png");
	ParentNode_Team->setPosition(ccp(0,0));
	this->addChild(ParentNode_Team);
	
	ParentNode_Team->setPosition(ccp(0,0));
	CCSize contentSize = ParentNode_Team->getContentSize();
	m_size = contentSize;
	m_origin = ParentNode_Team->getPosition(); 
		
	if (!g_pCoreShell) return;

	btnSize.width = 70;
	btnSize.height = 14; 


    m_pTatCa = Layout::create();
    ParentNode_Team->addChild(m_pTatCa);
 /*   m_pHeThong = Layout::create();
    ParentNode_Team->addChild(m_pHeThong);

	pTatCa = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(KuiChatList::checkboxValueChanged), "KuiChatList/tatca.png", "KuiChatList/tatca2.png");
	pTheGioi = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(KuiChatList::checkboxValueChanged), "KuiChatList/thegioi.png", "KuiChatList/thegioi2.png");
	pMat = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(KuiChatList::checkboxValueChanged), "KuiChatList/mat.png", "KuiChatList/mat2.png");
	pToDoi = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(KuiChatList::checkboxValueChanged), "KuiChatList/todoi.png", "KuiChatList/todoi2.png");
	pBangHoi = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(KuiChatList::checkboxValueChanged), "KuiChatList/banghoi.png", "KuiChatList/banghoi2.png");
	pHeThong = CCMenuItemToggle::createCheckboxFrameName(this,menu_selector(KuiChatList::checkboxValueChanged), "KuiChatList/hethong.png", "KuiChatList/hethong2.png");
	pTatCa->CheckButton(true);
	
	
    pListMenu = MenuVN::create(pTatCa, pTheGioi, pMat, pToDoi, pBangHoi, pHeThong, NULL);
	//pListMenu->alignItemsVertically();
    pListMenu->alignItemsHorizontallyWithPadding(0);
    pListMenu->setTouchEnabled(true);
    //pListMenu->setVisible(true);
    pListMenu->setPosition(ccp(ParentNode_Team->getPositionX() + pHeThong->getPositionX() + pTatCa->getContentSize().width/2,
	ParentNode_Team->getPositionY() + ParentNode_Team->getContentSize().height + 11));
    ParentNode_Team->addChild(pListMenu, 1);
*/

	
	// Create the list view
	listView = ListView::create();
//	listView->setBackGroundImage("ui/btn_sel.png");
//	listView->setBackGroundImageScale9Enabled(true);
	// set list view direction
	listView->setDirection(SCROLLVIEW_DIR_VERTICAL); //
	listView->setSize(CCSizeMake(380,90));//
	listView->setPosition(ccp(10, 7));
//	listView->setBackGroundImageOpacity(0);
	listView->setTouchEnabled(true);
	listView->setBounceEnabled(true);
    listView->addEventListenerListView(this, listvieweventselector(KuiChatList::selectedItemEvent));
    m_pTatCa->addChild(listView);
	
	listView->setGravity(LISTVIEW_GRAVITY_LEFT);
	listView->refreshView();
	listView->jumpToBottom();
}

KuiChatList* KuiChatList::Chat_ListBoxMenu(CCObject * callbackListener,SEL_CallFuncN callfun)
{	
	KuiChatList * popLayer = KuiChatList::create();
	popLayer->AddChat_ListBoxMenu();
	return popLayer;
}

void KuiChatList::AddChat_ListBoxMenu()
{ 
	CCLOG("KuiChatList* KuiChatList::Chat_ListBoxMenu(float posX, float posY)");
	// Tạo lớp màu nền
	Chat_ListBox = CCLayerColor::create(ccc4(0, 0, 0, 150)); 
	Chat_ListBox->setContentSize(CCSize(860, 120));
	// Đặt vị trí theo tọa độ truyền vào
	Chat_ListBox->setPosition(ccp(0, 0));

	// Thêm vào ParentNode_Team hoặc Scene chính nếu cần
	this->addChild(Chat_ListBox, -1);  

	// Tạo tiêu đề hộp thoại
	LabelTTF* label_sapxep = LabelTTF::create("Thiết lập hộp thoại", _language_FontPath, __FontSize);
	label_sapxep->enableStroke(ccc3(0, 0, 0), 2); // Viền đen
	label_sapxep->setAnchorPoint(ccp(0.5, 0));
	label_sapxep->setPosition(ccp(Chat_ListBox->getContentSize().width / 2, Chat_ListBox->getContentSize().height / 2 + 30));
    Chat_ListBox->addChild(label_sapxep);
	
	// Load texture chỉ một lần
	CCTexture2D* shared_Texture1 = CCTextureCache::sharedTextureCache()->addImage("ui/textbg_1.png");
	CCTexture2D* shared_Texture2 = CCTextureCache::sharedTextureCache()->addImage("ui/textbg_2.png");

	// Tạo các menu item
	CCMenuItemSprite* m_TinVang = createMenuItem("Tin vắng", shared_Texture1, shared_Texture2, menu_selector(KuiChatList::TinVang), this);
	CCMenuItemSprite* m_GanDay  = createMenuItem("Tin nhắn gần đây", shared_Texture1, shared_Texture2, menu_selector(KuiChatList::GanDay), this);
	CCMenuItemSprite* m_BieuCam  = createMenuItem("Biểu cảm", shared_Texture1, shared_Texture2, menu_selector(KuiChatList::BieuCam), this);
	CCMenuItemSprite* m_AnHopThoai  = createMenuItem("Ẩn hộp thoại", shared_Texture1, shared_Texture2, menu_selector(KuiChatList::AnHopThoai), this);
	CCMenuItemSprite* m_Dong  = createMenuItem("Đóng", shared_Texture1, shared_Texture2, menu_selector(KuiChatList::Dong), this);
	
	// Tạo menu
	CCMenu* pListBoxMenu = CCMenu::create(m_TinVang, m_GanDay, m_BieuCam, m_AnHopThoai, m_Dong, NULL);
	pListBoxMenu->alignItemsHorizontallyWithPadding(5);
	pListBoxMenu->setTouchEnabled(true);
	pListBoxMenu->setPosition(ccp(Chat_ListBox->getContentSize().width / 2, Chat_ListBox->getContentSize().height / 2 - 30));
	Chat_ListBox->addChild(pListBoxMenu, 1);
}

void KuiChatList::TinVang(CCObject* pSender)
{
}
void KuiChatList::GanDay(CCObject* pSender)
{
}

void KuiChatList::BieuCam(CCObject* pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
	if  (picSelbtn)
	{
		Chat_ListBox->removeChild(picSelbtn,true);
		picSelbtn=NULL;
		return;
	}
	picSelbtn = KuiFaceSelector::create_(this,callfuncN_selector(KuiChatList::FaceCallBackPad));
	Chat_ListBox->addChild(picSelbtn);
}

void KuiChatList::FaceCallBackPad(CCNode *_node)
{
	if  (!g_GameWorld) return;
	if (_node)
	{
		char nTempSerInfo[256];
		ZeroMemory(nTempSerInfo,sizeof(nTempSerInfo));
		t_sprintf(nTempSerInfo,"%s(:%02d)", g_GameWorld->getchatInputText(),_node->getTag());
		if (g_GameWorld)
			g_GameWorld->setchatInputText(nTempSerInfo);
	}
} 

void KuiChatList::AnHopThoai(CCObject* pSender)
{
	g_GameWorld->hidechatCallback(NULL);
	g_GameWorld->hideListBoxMenu(NULL);
}

void KuiChatList::Dong(CCObject* pSender)
{
	g_GameWorld->hideListBoxMenu(NULL);
}


void KuiChatList::_removeDelegate(bool isThis)
{
	if (!listView) return;
    //ccMessageBox_new("KuiChatList::_removeDelegate 166");
	listView->setTouchEnabled(isThis);
	listView->setBounceEnabled(isThis);
	this->setTouchEnabled(isThis);

	if (!isThis)
		ParentNode_Team->setPosition(ccp(winSize.width / 2, -bgSize.height * 2));
	else
		ParentNode_Team->setPosition(ccp(winSize.width / 2 - 10, m_size.height / 2 + 36));

	printf("removeDelegate");

	//CCDirector::sharedDirector()->getTouchDispatcher()->removeDelegate(this);//删除委托
}

void KuiChatList::selectedPlayersListItemEvent(CCObject *pSender, ListViewEventType type, Touch*pTouch)
{
    CCLOG("KuiChatList::selectedItemEventTest 226");
}



void KuiChatList::addmsg(char * sendName,char * contentt, int nKind, int nColor, unsigned int nItemDwidx, char*scrSendName, int nPackage)
{
	if  (!listView) return;
    
	//CCArray *items = listView->getItems();
	//int items_count = items->count();
    CCLOG("sendName: %s, contentt: %s, nKind: %d, nColor: %d, nPackage: %d",sendName, contentt, nKind, nColor, nPackage);
    const char *expectedStr = "K_MESSAGE_SYSTEM_ANNOUCE_HEAD :";
    
    if (strcmp(sendName, expectedStr) == 0) {
        const std::string translatedSendName = translate(strCoreInfo["K_MESSAGE_SYSTEM_ANNOUCE_HEAD"].c_str());
        sendName = new char[translatedSendName.length() + 1];
        strcpy(sendName, translatedSendName.c_str());
        nKind = -1;
        nColor = 0;
        //ccMessageBox_new(sendName, "Thong Bao");
    }
   //thong bao nKind: -1, nColor: 0, nPackage: -1
/*	Vector<Widget*> items = listView->getItems();
	int items_count = items.size();
	if (items_count>=MSG_MAX_COUNT)
	{
		auto first = listView->getItem(0);
		if (first) {
			first->removeAllChildren();
			listView->removeItem(0);
		}
	}
*/ 
	if (listView->getItems().size() >= MSG_MAX_COUNT) 
	{
		listView->removeItem(0); // tự động hủy node con bên trong
	}

	CCSize nRenderSize;
	nRenderSize.width  = bgSize.width-5;
	nRenderSize.height = 16;
	RichText  * chatRickText = RichText::create();//WithParentSize(nParentSize);
	chatRickText->setTouchEnabled(true);
	//chatRickText->setParentSize(nRenderSize);
	//chatRickText->setSize(nRenderSize);
	chatRickText->setAnchorTextBold(true);
	chatRickText->setAnchorTextOutline(true,Color3B::BLACK,2);
	chatRickText->setVerticalSpace(2.0);
	chatRickText->setContentSize(nRenderSize);
	chatRickText->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
	chatRickText->setAnchorPoint(ccp(0,0));
	

	ccColor3B ccNameColor={255,255,255};
	ccColor3B ccContColor={255,255,255};
	ccColor3B Color3B_GREEN_ ={98,255,255};
	ccColor3B Color3B_BLUE_ ={100,100,255};
	ccColor3B ccZIse_ ={188,64,255};
	
    const char* iconPath = "ui/chat/system.png"; //

	ccColor3B ccBlue_ ={100,100,255};
	ccColor3B ccMauDaCam ={255,227,173};
	ccColor3B ccHongNhat ={255,150,255}; //mat
	ccColor3B ccXanhNhat ={148,255,140}; //thanh thi
	ccColor3B ccXanhLaMa ={173,255,231}; //the gioi
	ccColor3B ccXanhDuongNhat ={66,190,255}; //nhom
	
	switch(nKind)
	{
	case 0:
	case 1:
	case 2:
	case 3:
		{
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
		}
		break;
	case 4:
		{//世界
					ccNameColor=ccWHITE;
					ccContColor=ccXanhLaMa;
                    iconPath = "ui/chat/global.png"; 
		}
		break;
	case 5:
		{//城市
					ccNameColor=ccWHITE;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/bang.png"; 
		}
		break;
	case 6:
		{//帮会
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
                    const std::string translatedSendName = translate(strCoreInfo["K_MESSAGE_SYSTEM_ANNOUCE_HEAD"].c_str());//cong bo
                    sendName = new char[translatedSendName.length() + 1];
                    strcpy(sendName, translatedSendName.c_str());
					iconPath = "ui/chat/system.png"; 
            
		}
		break;
	case 7:
		{//队伍
					ccNameColor=ccWHITE;
					ccContColor=ccXanhDuongNhat;
                    iconPath = "ui/chat/team.png"; 
		}
		break;
	case 8:
		{//门派
					ccNameColor=ccWHITE;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/faction.png"; 
		}
		break;
	case 9:
		{//系统
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
		}
		break;
	case 10:
		{//附近聊天
 /*                   if (strcmp("CH_TEAM", g_GameWorld->mCurChannelName) == 0) 
					{
						ccNameColor=ccWHITE;
						ccContColor=ccXanhDuongNhat;
						iconPath = "ui/chat/team.png"; 
                    }
                    else if (strcmp("CH_JABBER", g_GameWorld->mCurChannelName) == 0) 
					{
						if (nColor)
						{//己方
							ccNameColor=ccWHITE;
							ccContColor=ccMauDaCam;
							iconPath = "ui/chat/private1.png"; 
						}
						else
						{//对方
							ccNameColor=ccWHITE;
							ccContColor=ccHongNhat;
							iconPath = "ui/chat/private.png"; 
						}
                    }
                    else if (strcmp("CH_NEARBY", g_GameWorld->mCurChannelName) == 0) 
					{
						ccContColor=Color3B::WHITE;
                        iconPath = "ui/chat/nearby.png"; 
                    }
                    else if (strcmp("CH_TONG", g_GameWorld->mCurChannelName) == 0) 
					{
						ccNameColor=ccWHITE;
						ccContColor=ccYELLOW;
						iconPath = "ui/chat/bang.png"; 
                    }
                    else
                    {
						ccContColor=Color3B::WHITE;*/
                        iconPath = "ui/chat/nearby.png"; 
                    //}
		}
			break;
			case 11:
				{//其他的信息 //muc thong bao
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
				}
				break;
			case 12:
				{//通知
						ccNameColor=ccRED;
						ccContColor=ccYELLOW;
						iconPath = "ui/chat/system.png"; 
				}
			break;
			case 13:
				{//私聊天
					if (nColor)
					{//己方
						ccNameColor=ccWHITE;
						ccContColor=ccMauDaCam;
						iconPath = "ui/chat/private1.png"; 
					}
					else
					{//对方
						ccNameColor=ccWHITE;
						ccContColor=ccHongNhat;
						iconPath = "ui/chat/private.png"; 
					}
				}
		break;
	default:
		{
					ccNameColor=ccRED;
					ccContColor=ccYELLOW;
					iconPath = "ui/chat/system.png"; 
		}
		break;
	}
    
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));

    CCTexture2D* texture = CCTextureCache::sharedTextureCache()->addImage(iconPath);
    if (texture) 
    {
        RichElementImage* Pic = RichElementImage::create(3, Color3B::WHITE, 255, texture);
        Pic->setWidth(23);
        Pic->setHeight(13);
		chatRickText->pushBackElement(Pic);
    }
	
	bgCur = NULL;
	RichElementText* senname = RichElementText::create(1,ccNameColor,255, sendName,_language_FontPath,__FontSize);
	senname->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
	chatRickText->pushBackElement(senname);

	/*RichElementText* content = RichElementText::create(3, ccContColor, 255, UTEXT(contentt, 1).c_str(), _language_FontPath, __FontSize);
	chatRickText->pushBackElement(content);*/



    std::string nTempContent = contentt;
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
											 RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
											 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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

											 size_t endpos_f_f = nFirstContent.find("<c>",n);
											 if  (endpos_f_f != std::string::npos)
											 {//找到了颜色结束符号 需要改变颜色的 字符串
												  _strColorContent = nFirstContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本

												  n = endpos_f_f+3; //下个循环重这个位置开始
												  if  (!_strColorContent.empty())
												  {
													  t_sprintf(nPath,"%s",_strColorContent.c_str());
													  if  (nItemDwidx>0)
													  {//如果有连接就增加按钮
														  CCMenuItemFont *ttsItem = CCMenuItemFont::create(nPath,this, menu_selector(KuiChatList::GoiChatItem));
														  CCSize _ITenSize = ttsItem->getTextSize();
														  ttsItem->setTextColor(ccStrtColor);
														  ttsItem->setFontSizeObj(__FontSize);
                                                          ttsItem->setFontName(_language_FontPath);

														  ttsItem->setCustomTag(nItemDwidx);
														  ttsItem->setTagbyKey(scrSendName);

														  RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2,Color3B::WHITE,255,ttsItem);
														  chatRickText->pushBackElement(_custTomNode);
													  }
													  else
													  {
														  t_sprintf(nPath,"%s",_strColorContent.c_str());
														  RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,__FontSize);
														  Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
														  if (Msg)
															  chatRickText->pushBackElement(Msg);
													  }
												  }
											 }
											 else
											 {//如果没有找到 '<c>'
												      _strColorContent = nFirstContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
													 t_sprintf(nPath,"%s",_strColorContent.c_str());
													 RichElementText* Msg = RichElementText::create(2,ccStrtColor,255,nPath,_language_FontPath,__FontSize);
													 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
												RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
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
										 if  (!nNxetContent_f.empty())
										 {
											// char nPath[128];
											 t_sprintf(nPath,"%s",nNxetContent_f.c_str());
											 RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
											 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
							 RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
							 Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
							 if (Msg)
								 chatRickText->pushBackElement(Msg);
						 }
				}
//-------------------------------------------------------------------------------------------前面部分判断结束				
				size_t endpos    = nTempContent.find(")",startpos);         //继续向前寻找 
				if  (endpos != std::string::npos) 
				{
					k = endpos + 1; //下个循环重这个位置开始
					nPicPsth = nTempContent.substr(startpos+2, endpos-startpos-2); //提取出来的pic路径
					char nPath[128];
					t_sprintf(nPath,"%s%s%s","\\spr\\ui3\\表情\\",nPicPsth.c_str(),".spr");
					if (strstr(nPath,".spr"))
					{						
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
								//CCLOG("DEBUG ICON: fame: %d",nFrams);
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
								RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
										if  (nItemDwidx>0)
										{//如果有连接　就增加按钮
										CCMenuItemFont *ttsItem = CCMenuItemFont::create(nPath,this, menu_selector(KuiChatList::GoiChatItem));
										CCSize _ITenSize = ttsItem->getTextSize();
										ttsItem->setTextColor(ccStrtColor);
										ttsItem->setFontSizeObj(__FontSize);
                                        ttsItem->setFontName(_language_FontPath);
										
										ttsItem->setCustomTag(nItemDwidx);
										ttsItem->setTagbyKey(scrSendName);

										RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2,Color3B::WHITE,255,ttsItem);
										chatRickText->pushBackElement(_custTomNode);
										}
										else
										{
											t_sprintf(nPath,"%s",_strColorContent.c_str());
											RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,__FontSize);
											Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
											if (Msg)
											chatRickText->pushBackElement(Msg);
										}
									}
								}
								else
								{//如果没有找到 '<c>'
									_strColorContent = nNxetContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
									t_sprintf(nPath,"%s",_strColorContent.c_str());
									RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,__FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
									RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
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
								if  (!nNxetContent_f_f.empty())
								{
									// char nPath[128];
									t_sprintf(nPath,"%s",nNxetContent_f_f.c_str());
									RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
									Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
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
					RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
					Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
						_strColorContent = nTempContent.substr(n, endpos_f_f-n); //提取出来的需要改变颜色的文本

						n = endpos_f_f+3; //下个循环重这个位置开始
						if  (!_strColorContent.empty())
						{
							t_sprintf(nPath,"%s",_strColorContent.c_str());					
							if  (nItemDwidx>0)
							{//如果有连接　就增加按钮
								CCMenuItemFont *ttsItem = CCMenuItemFont::create(nPath,this, menu_selector(KuiChatList::GoiChatItem));
								CCSize _ITenSize = ttsItem->getTextSize();
								ttsItem->setTextColor(ccStrtColor);
								ttsItem->setFontSizeObj(__FontSize);
                                ttsItem->setFontName(_language_FontPath);
								
								ttsItem->setCustomTag(nItemDwidx);
								ttsItem->setTagbyKey(scrSendName);

								RichElementCustomNode *_custTomNode = RichElementCustomNode::create(2,Color3B::WHITE,255,ttsItem);
								chatRickText->pushBackElement(_custTomNode);
							}
							else
							{
								t_sprintf(nPath,"%s",_strColorContent.c_str());
								RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,__FontSize);
								Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
								if (Msg)
								chatRickText->pushBackElement(Msg);
							}
						}
					}
					else
					{//如果没有找到 '<c>'
						_strColorContent = nTempContent.substr(n, nLength_f-n); //提取出来的需要改变颜色的文本 后面剩下的文本
						t_sprintf(nPath,"%s",_strColorContent.c_str());
						RichElementText* Msg = RichElementText::create(2,ccStrtColor,255, nPath,_language_FontPath,__FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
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
					if  (!nNxetContent_f_f.empty())
					{
						// char nPath[128];
						t_sprintf(nPath,"%s",nNxetContent_f_f.c_str());
						RichElementText* Msg = RichElementText::create(2,ccContColor,255, nPath,_language_FontPath,__FontSize);
						Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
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
			RichElementText* Msg = RichElementText::create(2,ccContColor,255, nTempContent,_language_FontPath,__FontSize);
			Msg->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
			if (Msg)
				chatRickText->pushBackElement(Msg);
		}
//-------------------------------------------------------------------------------------------判断结束
	}

	/*if  (!k)
	{
		RichElementText* Msg = RichElementText::create(2,ccContColor,255,UTEXT(contentt,1).c_str(),_language_FontPath,__FontSize);
		if (Msg)
			chatRickText->pushBackElement(Msg);
	}*/

	CCLOG("chatRickText da chay qua: ");

	chatRickText->adaptRenderers();

	nRenderSize = chatRickText->getRenderSize();
	//chatRickText->setContentSize(nRenderSize);
/*	int nRows = chatRickText->getRenderRows();

/*	Layout *custom_item = Layout::create();
	custom_item->setSize(Size(nRenderSize.width, nRenderSize.height));
	chatRickText->setPosition(ccp(0,0));//nRenderSize.height
	custom_item->addChild(chatRickText);
	listView->pushBackCustomItem(custom_item);*/
	
	listView->pushBackCustomItem(chatRickText);
	listView->refreshView();
	listView->jumpToBottom();
    
    //add by khanh
    //dang thieu cong bo
    //g_GameWorld->addmsgmain(sendName, contentt, nKind, nColor, nPackage, bgSize.width);
    //g_GameWorld->updateListViewMain(nRenderSize.width, nRenderSize.height, chatRickText);
    

	/*char nGSG[64];
	sprintf(nGSG, "w:%.2f H:%.2f R:%d", nRenderSize.width, nRenderSize.height, nRows);
	ccMessageBox_new(nGSG, "", true);*/

}

void KuiChatList::touchBtnEventBtn(CCObject *pSender, TouchEventType type)
{
	switch (type)
	{
	case TOUCH_EVENT_BEGAN://Touch Down
		{
char str[128] = {0};
			t_sprintf(str, "%s", translate(strCoreInfo["SystemMessage_Check_Btn"].c_str()).c_str());
			ccMessageBox_new(str,"",true);
		//	ccMessageBox_new("测试按钮","",true);
		}
		break;
	case TOUCH_EVENT_MOVED://Touch Move
		break;
	case TOUCH_EVENT_ENDED://Touch Up
		{
			if (pSender)
			{
				Button* nTbtn = (Button*)pSender;
				nTbtn->setTitleColor(Color3B::WHITE);
			}
		}
		break;
	case TOUCH_EVENT_CANCELED:
		break;
	default:
		break;
	}
}

//信息到达 开始分类信息 thong tin den bat dau phan loai thong tin
int KuiChatList::NewChannelMessageArrival(DWORD nChannelID, char* szSendName,char* pMsgBuff, unsigned short nMsgLength,DWORD nItemDwidx,char *scrSendName,int nPackage)
{
	if  (!nPlayerFun) return false;
	int nChannelIndex =nPlayerFun->FindActivateChannelIndex(nChannelID);

	int nID = nPlayerFun->GetChannelResourceIndex(nChannelIndex);//m_pActivateChannel[nChannelIndex].ResourceIndex;
	//char nTempSendName[64];
	//ZeroMemory(nTempSendName,sizeof(nTempSendName));
    
    char nTempSendName[64];
    char nTempTypeName[64];
    ZeroMemory(nTempTypeName,sizeof(nTempTypeName));
    ZeroMemory(nTempSendName,sizeof(nTempSendName));
	if (nChannelIndex >= CH_NEARBY) //全部  加 附近频道
	{
		/*if  (strstr(szSendName,"公告"))
		    addmsg(szSendName,pMsgBuff,pListView_all,0);
		else */
        
        CCLOG("718 nChannelID: %d-szSendName: %s", nChannelID, szSendName);
		if(strstr(szSendName,translate(strCoreInfo["G_MESSAGE_SYSTEM_ADVICE_HEAD"].c_str()).c_str()))
		{
			//nMsgLength = FilterTextColor(pMsgBuff,nMsgLength);
			addmsg(szSendName,pMsgBuff,1,0,nItemDwidx,scrSendName,nPackage);
            
		}
//        else if (strstr(szSendName,translate(strCoreInfo["K_MESSAGE_SYSTEM_ANNOUCE_HEAD"].c_str()).c_str()))
//        {
//            //nMsgLength = FilterTextColor(pMsgBuff,nMsgLength);
//            addmsg(szSendName,pMsgBuff,1,0,nPackage);
//        }
	    else if (strstr(szSendName, translate(strCoreInfo["Chat_Channel_SongJin"].c_str()).c_str()))
		{
			//nMsgLength = FilterTextColor(pMsgBuff,nMsgLength);
		    addmsg(szSendName,pMsgBuff,2,0,nItemDwidx,scrSendName,nPackage);
            t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["CHAT_CHANNEL_NEAR"].c_str()).c_str());
            t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str());
            
		}
		else if (strstr(szSendName, translate(strCoreInfo["Chat_Channel_Declare_War"].c_str()).c_str()))
		{
			//nMsgLength = FilterTextColor(pMsgBuff,nMsgLength);
			addmsg(szSendName,pMsgBuff,3,0,nItemDwidx,scrSendName,nPackage);
		}
	    else
		{
			if (nID == CH_NEARBY)
			{//附近聊天
				t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str()); //[世界]	//fix by tuanln VH ten nv
				addmsg(nTempSendName,pMsgBuff,10,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_WORLD) //世界
			{
				t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str()); //[世界]	//fix by tuanln VH ten nv
			    addmsg(nTempSendName,pMsgBuff,4,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_CITY)//城市
			{
				t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str()); //[世界]	//fix by tuanln VH ten nv
				addmsg(nTempSendName,pMsgBuff,5,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_TONG) //帮派
			{
				t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str()); //[世界]	//fix by tuanln VH ten nv
				addmsg(nTempSendName,pMsgBuff,6,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_TEAM)
			{
				t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str()); //[世界]	//fix by tuanln VH ten nv
				addmsg(nTempSendName,pMsgBuff,7,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_FACTION)
			{
				t_sprintf(nTempSendName, "%s:", translate(szSendName).c_str()); //[世界]	//fix by tuanln VH ten nv
				addmsg(nTempSendName,pMsgBuff,8,0,nItemDwidx,scrSendName,nPackage);
			}
			else if (nID == CH_SYSTEM)
			{
				t_sprintf(nTempSendName,"%s:", translate(szSendName).c_str());//fix by tuanln VH player name
				addmsg(nTempSendName,pMsgBuff,9,0,nItemDwidx,scrSendName,nPackage);
				if (strstr(nTempSendName, translate(strCoreInfo["CHAT_CHANNEL_NOTIFY"].c_str()).c_str()))
                {
                    addmsg(nTempSendName,pMsgBuff,12,0,nItemDwidx,scrSendName,nPackage);
                }
				if (strstr(nTempSendName, translate(strCoreInfo["Chat_Channel_SongJin"].c_str()).c_str()))
                {
                    addmsg(nTempSendName,pMsgBuff,12,0,nItemDwidx,scrSendName,nPackage);
                }
				if (strstr(nTempSendName, translate(strCoreInfo["Chat_Channel_Declare_War"].c_str()).c_str()))
                {
                    addmsg(nTempSendName,pMsgBuff,12,0,nItemDwidx,scrSendName,nPackage);
                }
			}
			else 
			{
				t_sprintf(nTempTypeName, "%s", translate(strCoreInfo["Chat_Channel_Gazette"].c_str()).c_str());
				addmsg(nTempSendName,pMsgBuff,11,0,nItemDwidx,scrSendName,nPackage);
			}
	    }
	}

	return true;
}

void KuiChatList::_setPosition(Vec2 pos)
{
	if (ParentNode_Team)
	{
		ParentNode_Team->setPosition(pos);
		m_origin = pos;
	}
}

Vec2 KuiChatList::_getPosition()
{
	if (ParentNode_Team)
	    return 	ParentNode_Team->getPosition();

	return Vec2(0,0);
}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiChatList::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	return;
}

//执行上层对象的回调函数，关闭弹出框
void KuiChatList::buttonCallBackFunc(CCObject * pSender)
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
void KuiChatList::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}


void KuiChatList::selectedItemEvent(Ref* pSender, ListViewEventType type, Touch* pTouch)
{
    //ccMessageBox_new("KuiChatList::selectedItemEvent 994");
    CCLOG("KuiChatList::selectedItemEventMain 1024");
    char msg[64];
    switch (type)
    {
        case LISTVIEW_ONSELECTEDITEM_START:
        {
            ListView* listViewEx = static_cast<ListView*>(pSender);
            if (listViewEx)
            {
                CCMenuItemFont* elementRenderer = nullptr;
                __playrSelIndex = listViewEx->getCurSelectedIndex();
                __CurSelPad = listViewEx->getTag();
                Widget* item = listViewEx->getItem(__playrSelIndex);
                CCLOG("1038 __playrSelIndex: %d", __playrSelIndex);
                CCLOG("1039 __CurSelPad: %d", __CurSelPad);
                if (item)
                {
                    RichText* textRich = static_cast<RichText*>(item);

                    if (textRich)
                    {
                        Vector<RichElement*> textRichElements = textRich->getAllElements();
                        CCLOG("1047 textRichElements.size: %d", textRichElements.size());
                        int k = 0;
                        if (k >= 0 && k < textRichElements.size() ) {
                            for (ssize_t i = 0, size = textRichElements.size(); i < size; ++i) {
                                CCLOG("1051 k: %d", k);
                                CCLOG("1052 i: %d", i);
                                RichElement *element = textRichElements.at(k);


                                switch (element->getType()) {
                                    case RichElement::Type::CUSTOM: {
                                        RichElementCustomNode *elmtCustom = static_cast<RichElementCustomNode *>(element);
                                        elementRenderer = (CCMenuItemFont *) elmtCustom->getNode();

                                        unsigned int _itemDwIdx = elementRenderer->getCustomTag();
                                        CCLOG("1062 _itemDwIdx: %d", _itemDwIdx);
                                        if (elementRenderer && _itemDwIdx > 0)
                                        {
                                            Color3B ccColor = {255, 127, 0};
                                            Vec2 nPos = elementRenderer->getPosition();
//                                            Vec2 nPos1 = textRich->getPosition();
//                                            Vec2 nPos2 = listViewEx->getPosition();
//                                            Vec2 nPos3 = ParentNode_Team->getPosition();
                                            Size nSizeInfo = elementRenderer->getTextSize();
                                            Vec2 nPos4 = textRich->convertToNodeSpace(
                                                    listViewEx->getTouchBeganPosition());

                                            cocos2d::Rect rect = cocos2d::Rect(nPos.x, 0, nSizeInfo.width / 2,
                                                                               nSizeInfo.height);
                                            if (rect.containsPoint(nPos4)) {
                                                CCLOG("1077 _itemDwIdx: %d", _itemDwIdx);
                                                elementRenderer_Bak = elementRenderer;
                                                elementRenderer_BakColor = elementRenderer->getTextColor();
                                                elementRenderer->setTextColor(ccColor);

                                                UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
                                                std::string nPlayerName = elementRenderer->GetTagbyKey();
                                                CCLOG("1084 nPlayerName: %s", nPlayerName.c_str());
                                                Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = _itemDwIdx;
                                                KUiItemLian nLian;
                                                memset(&nLian, 0, sizeof(KUiItemLian));
                                                t_sprintf(nLian.nPlayerName, "%s",
                                                          nPlayerName.c_str());
                                                nLian.nItemDWID = _itemDwIdx;
                                                g_pCoreShell->OperationRequest(GOI_ITEM_LIANJIE,
                                                                               (long) &nLian,
                                                                               false);
                                                Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = 0;
                                            }
                                            CCLOG("1093 _itemDwIdx: %d", _itemDwIdx);
                                        }
                                        break;
                                    }
                                    default:
                                        break;
                                }
                                CCLOG("1100 k: %d", k);
                                k++;
                            }
                        }
                    }
                }
            }
            break;
        }
        case LISTVIEW_ONSELECTEDITEM_END:
        {
            if (elementRenderer_Bak)
            {
                elementRenderer_Bak->setTextColor(elementRenderer_BakColor);
                elementRenderer_Bak = nullptr;
            }
            break;
        }
        default:
            break;
    }
}

CCRect KuiChatList::getRect(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x - m_size.width/2 + rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y - m_size.height/2+ rc.origin.y; //最上边    //- rc.origin.y
	return rc;
}
//触摸函数onTouchBegan，返回true
bool KuiChatList::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	return true;
}

void KuiChatList::update(float delta)
{
	//ccMessageBox_new("无限循环","update");
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuiChatList::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
	//ccMessageBox_new("无限循环","draw");
}

std::string KuiChatList::replaceMessage(const std::string& inputString, const std::string& target, const std::string& replacement)//add by khanh
{
    std::string result = inputString;
        
    size_t startPos = result.find(target);
    if (startPos != std::string::npos) {
        result.replace(startPos, inputString.length() - startPos, replacement);
    }
        
    return result;
}


void KuiChatList::GoiChatItem(CCObject* pSender)
{
	if (!pSender) return;
	CCMenuItem * nCurMenu= (CCMenuItem *)pSender;
	int _itemDwIdx = nCurMenu->getCustomTag();
	std::string nPlayerName = nCurMenu->GetTagbyKey();

	if (_itemDwIdx>0)
	{
		UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);
		Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid = _itemDwIdx;
		KUiItemLian nLian;
		memset(&nLian, 0, sizeof(KUiItemLian)); 
		t_sprintf(nLian.nPlayerName,"%s",nPlayerName.c_str());
		nLian.nItemDWID=_itemDwIdx;
		g_pCoreShell->OperationRequest(GOI_ITEM_LIANJIE,(long)&nLian,false);
	}
	Player[CLIENT_PLAYER_INDEX].m_ItemLinkDwid =0;
}

void KuiChatList::checkboxValueChanged(CCObject* pSender)
{
}


CCMenuItemSprite* KuiChatList::createMenuItem(const std::string& text, CCTexture2D* shared_Texture1, CCTexture2D* shared_Texture2, SEL_MenuHandler callback, CCObject* target)
{
    Sprite* normal_Sprite = Sprite::createWithTexture(shared_Texture1);
    Sprite* selected_Sprite = Sprite::createWithTexture(shared_Texture2);
    Sprite* disable_Sprite = Sprite::createWithTexture(shared_Texture2);
    CCMenuItemSprite* menuItem = CCMenuItemSprite::create(normal_Sprite, selected_Sprite, disable_Sprite, target, callback);
    menuItem->setScale(0.7);
    // Thêm sự kiện chuyển đổi hình ảnh khi nhấn
/*    menuItem->setCallback([=](CCObject* sender) {
        auto item = static_cast<MenuItemSprite*>(sender);
        auto temp = item->getNormalImage();
        item->setNormalImage(item->getSelectedImage());
        item->setSelectedImage(temp);
    });
*/	
    LabelTTF* label = LabelTTF::create(text.c_str(), _language_FontPath, 18);
    label->setColor(Color3B::YELLOW);
    label->enableStroke(ccc3(0, 0, 0), 2);
    label->setAnchorPoint(ccp(0.5, 0.5));
    label->setPosition(ccp(normal_Sprite->getContentSize().width / 2, normal_Sprite->getContentSize().height / 2));

    menuItem->addChild(label,1);
    return menuItem;
}