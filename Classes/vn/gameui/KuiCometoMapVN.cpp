#include "KuiCometoMapVN.h"
#include "gamecore/CoreShell.h"
#include "engine/Text.h"
#include "vn/gamecore/KCoreVN.h"

#define _ROW_MAP_COUNT 7

extern iCoreShell *g_pCoreShell;

KuiCometoMapVN* KuiCometoMapVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiCometoMapVN* popLayer = KuiCometoMapVN::create();
    CCLOG(" KuiCometoMapVN::create 13");
    //popLayer->setTempString("Rank");
    if(popLayer == nullptr)
    {
        CCLOG(" KuiCometoMapVN::create 16");
        return nullptr;
    }
        
    CCLOG(" KuiCometoMapVN::create");
	popLayer->addDialogData();
	//���ð�ť
    CCLOG(" KuiCometoMapVN::create 24");
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

bool KuiCometoMapVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}
	//����������Ӧ
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //���ú���
	this->setTouchMode(kCCTouchesOneByOne);   //��ֹ��㴥��

	winSize = CCDirector::sharedDirector()->getWinSize();
    
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\activityguideui.spr");
    //t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\activityguideui1.png");//fix by tuanln
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
    //bgCur = _getinidata.getpicPath(nSprName);//fix by tuanln viet hoa bang thong bao
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(origin.x + visibleSize.width / 2, origin.y + visibleSize.height / 2));
	this->addChild(spriteBox);
    
	//��ñ���ͼƬ�Ĵ�С
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin_bak = m_origin = spriteBox->getPosition();

	//colorLayer->setContentSize(contentSize);//���úʹ��ڵĴ�С
	return true;
}

void KuiCometoMapVN::addDialogData()
{
	if (!g_pCoreShell) return;
    CCLOG(" KuiCometoMapVN::addDialogData 66");
    CCSize nSize = CCSize(128, 24);
	nSize.width = 128;
	nSize.height = 24;
	m_StartPos.x = 10;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 140 - 24;//+ITEM_CELL_SIZE/2;

    CCLOG(" KuiCometoMapVN::addDialogData 71");
	m_pMainLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pMainLayer);


	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

	float nTempFontSize = 14;
	float nOffsetY = 45;
	//ͼ��
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\gameicon.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	CCSprite* iconSprite = NULL;
	if (bgCur)
	{
		//iconSprite = CCSprite::createWithTexture(bgCur);
        iconSprite = CCSprite::create("ui/logo.png");
		iconSprite->setAnchorPoint(ccp(0, 0));
		iconSprite->setPosition(ccp(30, m_size.height - 90));
		ParentNode_ItemEx->addChild(iconSprite, 1);
	}
	ccColor4B color = ccc4(112, 128, 144, 150);
	CCSize nPageSize = CCSizeMake(m_size.width - 35, m_size.height - 63);
	CCPoint CCPointPage = CCPointMake(0, 0);
	int nisOpen = 0, nsaveMonye = 0;
	_PageLayer_1 = Layer::create();
	_PageLayer_1->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_1);

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\calendarpage.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCSprite* pageSprite_a = CCSprite::createWithTexture(bgCur);
	pageSprite_a->setAnchorPoint(ccp(0, 0));
	pageSprite_a->setPosition(ccp(19, 23));
	_PageLayer_1->addChild(pageSprite_a, -1);

	t_sprintf(nSprName, strCoreInfo["Label_TimeInfo"].c_str(), 0, 0);
	m_TimeInfo = LabelTTF::create(translate(nSprName).c_str(), _language_FontPath, 14);//Arial
	m_TimeInfo->setColor(Color3B::YELLOW);
	m_TimeInfo->setAnchorPoint(ccp(0, 0));
	m_TimeInfo->setPosition(ccp(90, m_size.height - 80));
	_PageLayer_1->addChild(m_TimeInfo, 1);


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\progressbarback.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur)
	{
		ImageView* ProcessBg = ImageView::create();
		ProcessBg->loadTextureByData(bgCur);
		ProcessBg->setAnchorPoint(ccp(0, 0));
		ProcessBg->setPosition(ccp(300, m_size.height - 75));
		_PageLayer_1->addChild(ProcessBg, 1);
	}

	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\spr\\Ui3\\activityguide\\progressbar.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);

	if (bgCur)
	{
		m_timeProcessSprite = CCSprite::createWithTexture(bgCur);
		m_timeProcessSprite->setAnchorPoint(ccp(0, 0));
		m_timeProcessSprite->setPosition(ccp(270, m_size.height - 75));
		_PageLayer_1->addChild(m_timeProcessSprite, 2);
	}

	nShowLayer = KuiShowSprite::create("\\spr\\npcres\\passerby\\passerby239\\passerby239.spr", 19, 80, this, callfuncN_selector(KuiCometoMapVN::closeShowPad));
	((KuiShowSprite*)nShowLayer)->setShowVisible(true);
	_PageLayer_1->addChild(nShowLayer, 1);


	KIniFile	Ini;
    CCLOG("nTempInfo 164");
	if (Ini.Load("\\Ui\\Ui3\\uiactivityguide\\activitycalendar.ini"))//nhan thuong theo time
	{
        CCLOG("nTempInfo 167");
		char nTempInfo[128];
		ZeroMemory(nTempInfo, sizeof(nTempInfo));
		Ini.GetString("DescText", "decsText", translate(strCoreInfo["Label_DescInfo"].c_str()).c_str(), nTempInfo, sizeof(nTempInfo));
		LabelTTF* m_DescInfo = LabelTTF::create(translate(strCoreInfo["Label_DescInfo"].c_str()).c_str(), _language_FontPath, 14);//Arial
		m_DescInfo->setColor(Color3B::YELLOW);
		m_DescInfo->setAnchorPoint(ccp(0, 0));
		m_DescInfo->setPosition(ccp(425, m_size.height - 210));
		CCSize nDsize;
		nDsize.width = 200;
		nDsize.height = 80;
		m_DescInfo->setDimensions(nDsize);
		_PageLayer_1->addChild(m_DescInfo, 1);

		CCSize temp_size = CCSizeMake(150, 16);

		m_AwardButton_yl = Button::create();
		m_AwardButton_yl->setTouchEnabled(true);
		m_AwardButton_yl->loadTextures("ui/btn_sel.png", "ui/statelan.png", "ui/btn_sel.png");
		m_AwardButton_yl->setTitleFontSize(nTempFontSize);
		m_AwardButton_yl->setScale9Enabled(true);
        CCLOG("nTempInfo 186: %s", nTempInfo);
        Ini.GetString("AwardKind0", "Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(), nTempInfo, sizeof(nTempInfo));
        
        CCLOG("nTempInfo 188: %s", nTempInfo);
        
		m_AwardButton_yl->setSize(temp_size);
		m_AwardButton_yl->setTitleText(translate(strCoreInfo["AwardKind0"].c_str()).c_str());
		m_AwardButton_yl->setTitleColor(Color3B::YELLOW);
		m_AwardButton_yl->setPosition(ccp(520, m_size.height - 285));
		m_AwardButton_yl->setTag(1);
		m_AwardButton_yl->setTagbyKey("1");
		m_AwardButton_yl->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchAwardBtnEvent));
		_PageLayer_1->addChild(m_AwardButton_yl);

		m_AwardButton_fs = Button::create();
		m_AwardButton_fs->setTouchEnabled(true);
		m_AwardButton_fs->loadTextures("ui/btn_sel.png", "ui/statelan.png", "ui/btn_sel.png");
		m_AwardButton_fs->setTitleFontSize(nTempFontSize);
		m_AwardButton_fs->setScale9Enabled(true);
		Ini.GetString("AwardKind1", "Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(), nTempInfo, sizeof(nTempInfo));
        t_sprintf(nTempInfo, translate(strCoreInfo["AwardKind1"].c_str()).c_str());
		m_AwardButton_fs->setSize(temp_size);
		m_AwardButton_fs->setTitleText(nTempInfo);
		m_AwardButton_fs->setTitleColor(Color3B::YELLOW);
		//btnPageBox_1->setAnchorPoint(ccp(0,0));
		m_AwardButton_fs->setPosition(ccp(520, m_size.height - 310));
		m_AwardButton_fs->setTag(2);
		m_AwardButton_fs->setTagbyKey("2");
		//btnPageBox_1->ignoreContentAdaptWithSize(true);
		m_AwardButton_fs->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchAwardBtnEvent));
		_PageLayer_1->addChild(m_AwardButton_fs);

		m_AwardButton_jb = Button::create();
		m_AwardButton_jb->setTouchEnabled(true);
		m_AwardButton_jb->loadTextures("ui/btn_sel.png", "ui/statelan.png", "ui/btn_sel.png");
		m_AwardButton_jb->setTitleFontSize(nTempFontSize);
		m_AwardButton_jb->setScale9Enabled(true);
		Ini.GetString("AwardKind2", "Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(), nTempInfo, sizeof(nTempInfo));
        t_sprintf(nTempInfo, translate(strCoreInfo["AwardKind2"].c_str()).c_str());
		m_AwardButton_jb->setSize(temp_size);
		m_AwardButton_jb->setTitleText(nTempInfo);
		m_AwardButton_jb->setTitleColor(Color3B::YELLOW);
		//btnPageBox_1->setAnchorPoint(ccp(0,0));
		m_AwardButton_jb->setPosition(ccp(520, m_size.height - 340));
		m_AwardButton_jb->setTag(3);
		m_AwardButton_jb->setTagbyKey("3");
		//btnPageBox_1->ignoreContentAdaptWithSize(true);
		m_AwardButton_jb->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchAwardBtnEvent));
		_PageLayer_1->addChild(m_AwardButton_jb);

		m_AwardButton_jf = Button::create();
		m_AwardButton_jf->setTouchEnabled(true);
		m_AwardButton_jf->loadTextures("ui/btn_sel.png", "ui/statelan.png", "ui/btn_sel.png");
		m_AwardButton_jf->setTitleFontSize(nTempFontSize);
		m_AwardButton_jf->setScale9Enabled(true);
		Ini.GetString("AwardKind3", "Text", translate(strCoreInfo["Btn_Award"].c_str()).c_str(), nTempInfo, sizeof(nTempInfo));
        t_sprintf(nTempInfo, translate(strCoreInfo["AwardKind3"].c_str()).c_str());
		m_AwardButton_jf->setSize(temp_size);
		m_AwardButton_jf->setTitleText(nTempInfo);
		m_AwardButton_jf->setTitleColor(Color3B::YELLOW);
		//btnPageBox_1->setAnchorPoint(ccp(0,0));
		m_AwardButton_jf->setPosition(ccp(520, m_size.height - 365));
		m_AwardButton_jf->setTag(4);
		m_AwardButton_jf->setTagbyKey("4");
		//btnPageBox_1->ignoreContentAdaptWithSize(true);
		m_AwardButton_jf->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchAwardBtnEvent));
		_PageLayer_1->addChild(m_AwardButton_jf);

	}
	Ini.Clear();
	//�Ƽ��������----------------------------------------
	CCSprite* pageSprite;
	_PageLayer_2 = Layer::create();//��������
	_PageLayer_2->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_2);
	//�Ƽ����� ������һ���ҳ����
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0, 0));
	pageSprite->setPosition(ccp(19, 23));
	_PageLayer_2->addChild(pageSprite, -1);

	//��ʼ��������
	KIniFile mapData;
	char nTmepStr[256];
	ZeroMemory(nTmepStr, sizeof(nTmepStr));

	t_sprintf(nTmepStr, "%s", "\\update10\\Ui\\Ui3\\uiactivityguide\\recommendmap_vn.ini");
    g_StrLower(nTmepStr);
	if (mapData.Load(nTmepStr))
	{
		mapData.GetInteger("ValueConfig", "lvlCount", _ROW_MAP_COUNT + 1, &m_MaxCount);
		mapData.GetInteger("ValueConfig", "AllMapCount", _ROW_MAP_COUNT + 1, &m_MapCount);
		char nKeyName[32];
		ZeroMemory(nKeyName, sizeof(nKeyName[32]));
		int i, j;
		int inMapIdx[_ROW_MAP_COUNT];
		ZeroMemory(inMapIdx, sizeof(inMapIdx));
		//for (i = 0; i < _ROW_MAP_COUNT; ++i)
		//inMapIdx[i]=0;

		float offsetX = 19, offsetY = pageSprite->getContentSize().height + pageSprite->getPosition().y - iconSprite->getContentSize().height - 20;
		float startPosY = offsetY - 23;

		CCMenu* maplistMenu = CCMenu::create(NULL);
		maplistMenu->setAnchorPoint(ccp(0, 0));
		maplistMenu->setPosition(ccp(19, 23));
		_PageLayer_2->addChild(maplistMenu, 1);

		for (i = 0; i < m_MaxCount; ++i)
		{//8���ȼ��ֶ�  
			t_sprintf(nKeyName, "recommend_%d", i + 1);
			char nstrName[32];
			mapData.GetString(nKeyName, "Text", "", nstrName, sizeof(nstrName)); //kCCTextAlignmentLeft
			m_recommend[i] = LabelTTF::create(translate(nstrName).c_str(), _language_FontPath, 14);//Arial
			m_recommend[i]->setAnchorPoint(ccp(0, 0));
			m_recommend[i]->setPosition(ccp(offsetX, offsetY));
			offsetY -= 30;
			_PageLayer_2->addChild(m_recommend[i]);
			ZeroMemory(inMapIdx, sizeof(inMapIdx));
			mapData.GetInt8(nKeyName, "maps", inMapIdx); //ÿ�����ж��ٸ���ͼ

			float nLeft, nWidht;
			nLeft = m_recommend[i]->getPosition().x;
			//nTop   = m_recommend[i]->getPosition().y;
			nWidht = m_recommend[i]->getContentSize().width;
			//nHight = m_recommend[i]->getContentSize().height;
			float backBtnW = nLeft + nWidht + 20; //������һ����ť�ĳ���
			for (j = 0; j < _ROW_MAP_COUNT; ++j)
			{//ÿ���ȼ������¡��ж��ٸ���ͼ
				if (inMapIdx[j] > 0)
				{
					char nNameMame[32] = { 0 };
					ZeroMemory(nNameMame, sizeof(nNameMame));
					int _MapId = 0;
					t_sprintf(nKeyName, "map_%d", inMapIdx[j]);
					mapData.GetString(nKeyName, "MapName", translate(strCoreInfo["Label_NULL"].c_str()).c_str(), nNameMame, sizeof(nNameMame));
					mapData.GetInteger(nKeyName, "MapId", 0, &_MapId);
					int nFonSize = 12;
					CCSize tempSize;
					tempSize.width = 80;
					tempSize.height = 26;
                    CCLOG("nNameMame 329: %s", translate(nNameMame).c_str());
					LabelTTF* mapNameLabel = LabelTTF::create(translate(nNameMame).c_str(), _language_FontPath, nFonSize, tempSize, kCCTextAlignmentLeft);
					mapNameLabel->setColor(ccc3(0, 255, 0));
					mapNameLabel->setAnchorPoint(ccp(0, 0));
					//mapNameLabel->setHorizontalAlignment(kCCTextAlignmentLeft);        //����λ��
					//mapNameLabel->setVerticalAlignment(kCCVerticalTextAlignmentCenter);//���¾���
					CCMenuItemLabel* mserLabel1 = CCMenuItemLabel::create(mapNameLabel, this, menu_selector(KuiCometoMapVN::movemapCallBack));
					mserLabel1->setTag(_MapId);
					t_sprintf(nKeyName, "%d", inMapIdx[j] + 1);
					std::string mapKey = nKeyName;
					mserLabel1->setTagbyKey(mapKey);
					mserLabel1->setPosition(ccp(backBtnW + 2, startPosY));
					backBtnW += mapNameLabel->getContentSize().width;
					maplistMenu->addChild_(mserLabel1, _MapId);
				}
			}
			startPosY -= 30; //�����е�ƫ��
		}
		mapData.Clear();
	}
	//�����ʱ����ʾ------------------------------------
	_PageLayer_3 = Layer::create();
	_PageLayer_3->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_3);
	//������һ���ҳ����
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0, 0));
	pageSprite->setPosition(ccp(19, 23));
	_PageLayer_3->addChild(pageSprite, -1);


	m_IndexListView_HuoDong = ListView::create();
	// set list view direction
	m_IndexListView_HuoDong->setDirection(SCROLLVIEW_DIR_VERTICAL);
	m_IndexListView_HuoDong->setTouchEnabled(true);
	m_IndexListView_HuoDong->setBounceEnabled(true);
	m_IndexListView_HuoDong->setBackGroundImage("loadingStart.png");
	m_IndexListView_HuoDong->setBackGroundImageScale9Enabled(true);
	m_IndexListView_HuoDong->setBackGroundImageColor(ccc3(0, 30, 19));
	m_IndexListView_HuoDong->setBackGroundImageOpacity(0);
	m_IndexListView_HuoDong->setSize(CCSizeMake(620, 333));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	m_IndexListView_HuoDong->setPosition(ccp(10, 26));
	m_IndexListView_HuoDong->addEventListenerListView(this, listvieweventselector(KuiCometoMapVN::selectedListItemEvent_HuoDOng));
	_PageLayer_3->addChild(m_IndexListView_HuoDong);
	m_IndexListView_HuoDong->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);
	KIniFile taskList;
	if (taskList.Load("\\update10\\settings\\task\\tasklist.ini"))//hoat dong
	{

		int nCount = 0;

		taskList.GetInteger("List", "Count", 0, &nCount);

		for (int i = 0; i < nCount; i++)
		{
			char nSec[64], strTaskNmae[64];
			t_sprintf(nSec, "Task_%d", i);
			int nIsShow = 1;
			taskList.GetInteger(nSec, "IsShow", 1, &nIsShow);
			if (!nIsShow)
				continue;
			taskList.GetString(nSec, "TaskName", "", strTaskNmae, sizeof(strTaskNmae));
			//LabelTTF *nTaskNmae =  StrokeLabel::createWithAttribute(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
			/*LabelTTF *nTaskNmae=LabelTTF::create(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize);
			nTaskNmae->setColor(Color3B::YELLOW);
			nTaskNmae->setPosition(ccp(5,nTaskNmae->getContentSize().width));*/
			Button* custom_button_1 = Button::create();
			//custom_button_1->setAnchorPoint(ccp(0,0));
			custom_button_1->setName("TextButton_1");
			custom_button_1->setTouchEnabled(false);
			custom_button_1->loadTextures("ui/textbg_1.png", "", "");//ui/state/life_pk.png
			custom_button_1->setScale9Enabled(true);
			custom_button_1->setTitleFontSize(16);
			custom_button_1->setTitleText(translate(strTaskNmae));
			custom_button_1->setSize(CCSizeMake(custom_button_1->getTitleContentSize().width, 20));
			custom_button_1->setTitleAlignment(kCCTextAlignmentLeft);
			custom_button_1->setTitleColor(Color3B::YELLOW);
			custom_button_1->setPosition(ccp(0, 25 / 2));
			//custom_button_1->setEnabled(false);
			//custom_button_1->setTag(i+1);

			int nHour, nMin;
			taskList.GetInteger2(nSec, "TaskTime", &nHour, &nMin);
			t_sprintf(nSprName, "%02d:%02d", nHour, nMin); //fix by tuanln
			t_sprintf(strTaskNmae, "%s%s", strCoreInfo["Btn_Event_StartTime"].c_str(), nSprName);
			//LabelTTF *nTaskTime =  StrokeLabel::createWithAttribute(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize,Color3B::WHITE,Color3B::BLACK,0.2,true);
			/*LabelTTF *nTaskTime=LabelTTF::create(UTEXT(strTaskNmae,1).c_str(),UI_GAME_FONT_SONG,__FontSize);
			nTaskTime->setColor(Color3B::YELLOW);
			nTaskTime->setPosition(ccp(nTaskNmae->getContentSize().width+50,nTaskTime->getContentSize().width));*/
			Button* custom_button_2 = Button::create();
			//custom_button_2->setAnchorPoint(ccp(0,0));
			custom_button_2->setName("TextButton_2");
			custom_button_2->setTouchEnabled(false);
			custom_button_2->loadTextures("ui/textbg_1.png", "", "");//ui/state/life_pk.png
			custom_button_2->setScale9Enabled(true);
			custom_button_2->setTitleFontSize(16);
			custom_button_2->setTitleText(translate(strTaskNmae));
			custom_button_2->setSize(CCSizeMake(custom_button_2->getTitleContentSize().width, 20));
			custom_button_2->setTitleAlignment(kCCTextAlignmentLeft);
			custom_button_2->setTitleColor(Color3B::GREEN);
			custom_button_2->setPosition(ccp(225, 25 / 2));
			//custom_button_2->setEnabled(false);
			//custom_button_1->getPositionX()*2+custom_button_1->getTitleContentSize().width+30
			Button* custom_button = Button::create();
			//custom_button->setAnchorPoint(ccp(0,0));
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(true);
			custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			custom_button->setTitleFontSize(16);
			custom_button->setTitleText(translate(strCoreInfo["Btn_Event_Join"].c_str()));
			custom_button->setSize(CCSizeMake(custom_button->getTitleContentSize().width, 20));
			custom_button->setTitleAlignment(kCCTextAlignmentLeft);
			custom_button->setTitleColor(Color3B::YELLOW);
			custom_button->setPosition(ccp(450 - 30, 25 / 2));
			custom_button->setTag(i + 1);
			//custom_button->setTagbyKey("-1");//�Ǹ��ڵ�
			//custom_button->setUserData(pNode);
			Layout* custom_item = Layout::create();
			custom_item->setSize(CCSizeMake(400, 25));
			custom_item->addChild(custom_button_1);
			custom_item->addChild(custom_button_2);
			//custom_item->addChild(custom_button);
			m_IndexListView_HuoDong->pushBackCustomItem(custom_item);
		}

		taskList.Clear();
	}

	//��������--------------------------------------------
	CCSize btnMsgSize;
	_PageLayer_4 = Layer::create();
	_PageLayer_4->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_4);
	//������һ���ҳ����
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0, 0));
	pageSprite->setPosition(ccp(19, 23));
	_PageLayer_4->addChild(pageSprite, -1);

	m_IndexListView = ListView::create();
	// set list view direction
	m_IndexListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	m_IndexListView->setTouchEnabled(true);
	m_IndexListView->setBounceEnabled(true);
	m_IndexListView->setBackGroundImage("loadingStart.png");
	m_IndexListView->setBackGroundImageScale9Enabled(true);
	//m_IndexListView->setBackGroundColor(ccc3(0,30,19));
	m_IndexListView->setBackGroundImageColor(ccc3(0, 30, 19));
	m_IndexListView->setBackGroundImageOpacity(50);
	m_IndexListView->setSize(CCSizeMake(240, 333));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	m_IndexListView->setPosition(ccp(20, 26));
	m_IndexListView->addEventListenerListView(this, listvieweventselector(KuiCometoMapVN::selectedMainListItemEvent));
	_PageLayer_4->addChild(m_IndexListView);
	m_IndexListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

	btnMsgSize.width = 245;
	btnMsgSize.height = 22;
	m_nLineLen = 350 * 2 / 12 - 3;   //��ʾ�ַ� �еĳ���
	m_RankListView = ListView::create();
	// set list view direction
	m_RankListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	m_RankListView->setTouchEnabled(true);
	m_RankListView->setBounceEnabled(true);
	m_RankListView->setBackGroundImage("loadingStart.png");
	m_RankListView->setBackGroundImageColor(ccc3(0, 30, 19));
	//m_RankListView->setBackGroundColor(ccc3(0,30,19),ccc3(0,30,19));

	m_RankListView->setBackGroundImageScale9Enabled(true);
	//listView->setBackGroundColorOpacity(0);
	m_RankListView->setBackGroundImageOpacity(50);
	m_RankListView->setSize(CCSizeMake(350, 333));
	//listView->setInnerContainerSize(CCSizeMake(110, 110));
	m_RankListView->setPosition(ccp(270, 26));
	m_RankListView->addEventListenerListView(this, listvieweventselector(KuiCometoMapVN::selectedMsgListItemEvent));
	_PageLayer_4->addChild(m_RankListView);
	m_RankListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);


	ArrangeDefaultData();

	//�ս��---------------------------------------------
	_PageLayer_5 = Layer::create();
	_PageLayer_5->setPosition(CCPointPage);
	ParentNode_ItemEx->addChild(_PageLayer_5);
	//������һ���ҳ����
	pageSprite = CCSprite::create("ui/calendarpage.png");
	pageSprite->setAnchorPoint(ccp(0, 0));
	pageSprite->setPosition(ccp(19, 23));
	pageSprite->setColor(ccc3(0, 30, 19));
	pageSprite->setOpacity(200);
	_PageLayer_5->addChild(pageSprite, -1);
	if (Ini.Load("\\Ui\\Ui3\\��ʱս������.ini"))//tong kim
	{
		float mainOffsetY = 108;

		Ini.GetInteger("Main", "Left_Right", 0, &m_nLeft_Right);
		char Buff[128];
		/*Ini.GetString("FactionName","0","",Buff,sizeof(Buff));*/
		char szKey[6];
		int i;
		for (i = 0; i < 2; i++)
		{//��������
			//sprintf(szKey, "%d", i);
			//Ini.GetString("FactionName", szKey, "", m_szFaction[i], sizeof(m_szFaction[i]));
			if(i == 0) //fix by tuanln
				strcpy(m_szFaction[i], translate(strCoreInfo["Label_Time_fktong"].c_str()).c_str());
			if(i == 1)
				strcpy(m_szFaction[i], translate(strCoreInfo["Label_Time_fkkim"].c_str()).c_str());
		}
		//�����  ,m_origin.y+m_size.height/2-115  m_size.height-80  m_origin.y+m_size.height/2
		m_BattleWarTxt = LabelTTF::create(translate(strCoreInfo["Label_Event_BattleWar"].c_str()).c_str(), _language_FontPath, 14);
		m_BattleWarTxt->setColor(ccc3(235, 231, 148));
		m_BattleWarTxt->setAnchorPoint(ccp(0, 0));
		m_BattleWarTxt->setPosition(ccp(m_origin.x - m_size.width / 2 - 40, m_size.height - mainOffsetY + 30));//155
		_PageLayer_5->addChild(m_BattleWarTxt);

		//����1
		LabelTTF* m_WinCondition = LabelTTF::create(translate(strCoreInfo["Label_Event_TongSide"].c_str()).c_str(), _language_FontPath, 14);
		m_WinCondition->setColor(ccc3(235, 231, 148));
		m_WinCondition->setAnchorPoint(ccp(0, 0));
		m_WinCondition->setPosition(ccp(20, m_size.height - mainOffsetY));
		_PageLayer_5->addChild(m_WinCondition);

		t_sprintf(nSprName,"%s", "0");// %s translate(strCoreInfo["Label_Event_People"].c_str()).c_str() 

		m_WinConditionVal = LabelTTF::create(nSprName, _language_FontPath, 14);
		m_WinConditionVal->setColor(ccc3(235, 231, 148));
		m_WinConditionVal->setAnchorPoint(ccp(0, 0));
		m_WinConditionVal->setPosition(ccp(80, m_size.height - mainOffsetY));
		_PageLayer_5->addChild(m_WinConditionVal);


		//����2
		LabelTTF* m_Proportion = LabelTTF::create(translate(strCoreInfo["Label_Event_KimSide"].c_str()).c_str(), _language_FontPath, 14);
		m_Proportion->setColor(ccc3(235, 231, 148));
		m_Proportion->setAnchorPoint(ccp(0, 0));
		m_Proportion->setPosition(ccp(185, m_size.height - mainOffsetY));
		_PageLayer_5->addChild(m_Proportion);

		m_ProportionVal = LabelTTF::create(nSprName, _language_FontPath, 14);
		m_ProportionVal->setColor(ccc3(235, 231, 148));
		m_ProportionVal->setAnchorPoint(ccp(0, 0));
		m_ProportionVal->setPosition(ccp(240, m_size.height - mainOffsetY));
		_PageLayer_5->addChild(m_ProportionVal);


		//ʣ��ʱ�� 
		LabelTTF* m_LeftTime = LabelTTF::create(translate(strCoreInfo["Label_Event_TimeLeft"].c_str()).c_str(), _language_FontPath, 14);
		m_LeftTime->setColor(ccc3(235, 231, 148));
		m_LeftTime->setAnchorPoint(ccp(0, 0));
		m_LeftTime->setPosition(ccp(355, m_size.height - mainOffsetY));
		_PageLayer_5->addChild(m_LeftTime);

		t_sprintf(nSprName, "%s", translate(strCoreInfo["Label_Event_TimeLeft"].c_str()).c_str(), 0, 0);

		m_LeftTimeVal = LabelTTF::create(nSprName, _language_FontPath, 14);
		m_LeftTimeVal->setColor(ccc3(235, 231, 148));
		m_LeftTimeVal->setAnchorPoint(ccp(0, 0));
		m_LeftTimeVal->setPosition(ccp(500, m_size.height - mainOffsetY));
		_PageLayer_5->addChild(m_LeftTimeVal);

		//����ս��
		LabelTTF* m_ReportItem = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfReport"].c_str()).c_str(), _language_FontPath, 14);
		m_ReportItem->setColor(ccc3(235, 231, 148));
		m_ReportItem->setAnchorPoint(ccp(0, 0));
		m_ReportItem->setPosition(ccp(40, m_size.height - (mainOffsetY + 25))); //180-155
		_PageLayer_5->addChild(m_ReportItem);

		//����
		LabelTTF* m_ObjNum = LabelTTF::create(translate(strCoreInfo["Label_Event_ObjNum"].c_str()).c_str(), _language_FontPath, 14);
		m_ObjNum->setColor(ccc3(235, 231, 148));
		m_ObjNum->setAnchorPoint(ccp(0, 0));
		m_ObjNum->setPosition(ccp(270, m_size.height - (mainOffsetY + 25)));
		_PageLayer_5->addChild(m_ObjNum);

		//����
		LabelTTF* m_SelfGrade = LabelTTF::create(translate(strCoreInfo["Label_Event_Grade"].c_str()).c_str(), _language_FontPath, 14);
		m_SelfGrade->setColor(ccc3(235, 231, 148));
		m_SelfGrade->setAnchorPoint(ccp(0, 0));
		m_SelfGrade->setPosition(ccp(360, m_size.height - (mainOffsetY + 25)));
		_PageLayer_5->addChild(m_SelfGrade);

		LabelTTF* m_SelfInfoItemName[MAX_SELFINFO_ITEMNAME];
		int offsetY = 18;
		for (i = 0; i < MAX_SELFINFO_ITEMNAME; i++)
		{
			sprintf(szKey, "%d", i + 1);
			Ini.GetString("ItemName", szKey, "", Buff, sizeof(Buff));
			m_SelfInfoItemName[i] = LabelTTF::create(translate(Buff).c_str(), _language_FontPath, 14);
			//m_SelfInfoItemName[i] ->setColor(ccc3(235,231,148));
			m_SelfInfoItemName[i]->setAnchorPoint(ccp(0, 0));
			m_SelfInfoItemName[i]->setPosition(ccp(50, m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY));
			_PageLayer_5->addChild(m_SelfInfoItemName[i]);
		}

		Size temp = Size(150, 20);

		//����ֵ
		for (i = 0; i < MAX_SELFINFO_ITEMNAME; i++)
		{
			m_SelfInfoObj[i] = LabelTTF::create("0", _language_FontPath, 14, temp,TextHAlignment::CENTER);
			m_SelfInfoObj[i]->setPosition(ccp(m_ObjNum->getPositionX() + m_ObjNum->getContentSize().width / 2, m_size.height + 4 - (mainOffsetY + 25) - (i + 1) * offsetY));
			_PageLayer_5->addChild(m_SelfInfoObj[i]);
		}
		//����ֵ
		for (i = 0; i < MAX_SELFINFO_ITEMNAME; i++)
		{
			m_SelfInfoGrade[i] = LabelTTF::create("0", _language_FontPath, 14, temp, TextHAlignment::CENTER);
			m_SelfInfoGrade[i]->setPosition(ccp(m_SelfGrade->getPositionX() + m_SelfGrade->getContentSize().width / 2, m_size.height + 4 - (mainOffsetY + 25) - (i + 1) * offsetY));
			_PageLayer_5->addChild(m_SelfInfoGrade[i]);
		}

		//������������  m_SelfCurGradeVal
		LabelTTF* m_SelfCurGrade = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfCurGrade"].c_str()).c_str(), _language_FontPath, 14);
		m_SelfCurGrade->setAnchorPoint(ccp(0, 0));
		m_SelfCurGrade->setPosition(ccp(40, m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY));
		_PageLayer_5->addChild(m_SelfCurGrade);
		m_SelfCurGradeVal = LabelTTF::create("0", _language_FontPath, 14);
		m_SelfCurGradeVal->setAnchorPoint(ccp(0, 0));
		m_SelfCurGradeVal->setPosition(ccp(175, m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY));
		_PageLayer_5->addChild(m_SelfCurGradeVal);

		//��������
		LabelTTF* m_SelfCurDeath = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfCurDeath"].c_str()).c_str(), _language_FontPath, 14);
		m_SelfCurDeath->setAnchorPoint(ccp(0, 0));
		m_SelfCurDeath->setPosition(ccp(210, m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY));
		_PageLayer_5->addChild(m_SelfCurDeath);
		m_SelfCurDeathVal = LabelTTF::create("0", _language_FontPath, 14);
		m_SelfCurDeathVal->setAnchorPoint(ccp(0, 0));
		m_SelfCurDeathVal->setPosition(ccp(325, m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY));
		_PageLayer_5->addChild(m_SelfCurDeathVal);

		//��ն��
		LabelTTF* m_SelfCurMaxKill = LabelTTF::create(translate(strCoreInfo["Label_Event_SelfCurMaxKill"].c_str()).c_str(), _language_FontPath, 14);
		m_SelfCurMaxKill->setAnchorPoint(ccp(0, 0));
		m_SelfCurMaxKill->setPosition(ccp(360, m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY));
		_PageLayer_5->addChild(m_SelfCurMaxKill);
		m_SelfCurMaxKillVal = LabelTTF::create("0", _language_FontPath, 14);
		m_SelfCurMaxKillVal->setAnchorPoint(ccp(0, 0));
		m_SelfCurMaxKillVal->setPosition(ccp(485, m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY));
		_PageLayer_5->addChild(m_SelfCurMaxKillVal);

		int nTempY = m_size.height - (mainOffsetY + 25) - (i + 1) * offsetY - 7 - offsetY;

		LabelTTF* m_TopTenFaction = LabelTTF::create(translate(strCoreInfo["Label_Event_Faction"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenFaction->setColor(ccc3(235, 231, 148));
		m_TopTenFaction->setAnchorPoint(ccp(0, 0));
		m_TopTenFaction->setPosition(ccp(23, nTempY));
		_PageLayer_5->addChild(m_TopTenFaction);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//ʮ����Ӫ 
			m_TopTenPlayFaction[i] = LabelTTF::create(translate("Tong").c_str(), _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenPlayFaction[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenPlayFaction[i]->setColor(ccc3(235, 231, 148));

			m_TopTenPlayFaction[i]->setPosition(ccp(m_TopTenFaction->getPositionX() + m_TopTenFaction->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenPlayFaction[i]);
		}

		//ʮ�����
		LabelTTF* m_TopTenPlayName = LabelTTF::create(translate(strCoreInfo["Label_Event_TopTen"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenPlayName->setColor(ccc3(235, 231, 148));
		m_TopTenPlayName->setAnchorPoint(ccp(0, 0));
		m_TopTenPlayName->setPosition(ccp(70, nTempY));
		_PageLayer_5->addChild(m_TopTenPlayName);


		for (i = 0; i < MISSION_STATNUM; i++)
		{//ʮ���������
			m_TopTenPlayNameTxt[i] = LabelTTF::create(translate(strCoreInfo["Label_Event_TopTenName"].c_str()).c_str(), _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenPlayNameTxt[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenPlayNameTxt[i]->setColor(ccc3(235, 231, 148));

			m_TopTenPlayNameTxt[i]->setPosition(ccp(m_TopTenPlayName->getPositionX() + m_TopTenPlayName->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenPlayNameTxt[i]);
		}

		//ʮ�����
		LabelTTF* m_TopTenGrade = LabelTTF::create(translate(strCoreInfo["Label_Event_Grade"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenGrade->setColor(ccc3(235, 231, 148));
		m_TopTenGrade->setAnchorPoint(ccp(0, 0));
		m_TopTenGrade->setPosition(ccp(175, nTempY));
		_PageLayer_5->addChild(m_TopTenGrade);

		for (i = 0; i < MISSION_STATNUM; i++)
		{ //ʮ�����
			m_TopTenGradeVal[i] = LabelTTF::create("0", _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenGradeVal[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenGradeVal[i]->setColor(ccc3(235, 231, 148));

			m_TopTenGradeVal[i]->setPosition(ccp(m_TopTenGrade->getPositionX() + m_TopTenGrade->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenGradeVal[i]);
		}

		//��ɱNPC
		LabelTTF* m_TopTenKillNpc = LabelTTF::create(translate(strCoreInfo["Label_Event_KillNpc"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenKillNpc->setColor(ccc3(235, 231, 148));
		m_TopTenKillNpc->setAnchorPoint(ccp(0, 0));
		m_TopTenKillNpc->setPosition(ccp(240, nTempY));
		_PageLayer_5->addChild(m_TopTenKillNpc);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//ʮ���ɱNPC
			m_TopTenKillNpcVal[i] = LabelTTF::create("0", _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenKillNpcVal[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenKillNpcVal[i]->setColor(ccc3(235, 231, 148));

			m_TopTenKillNpcVal[i]->setPosition(ccp(m_TopTenKillNpc->getPositionX() + m_TopTenKillNpc->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenKillNpcVal[i]);
		}

		//PK���
		LabelTTF* m_TopTenPkPlayer = LabelTTF::create(translate(strCoreInfo["Label_Event_KillPlayer"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenPkPlayer->setColor(ccc3(235, 231, 148));
		m_TopTenPkPlayer->setAnchorPoint(ccp(0, 0));
		m_TopTenPkPlayer->setPosition(ccp(305, nTempY));
		_PageLayer_5->addChild(m_TopTenPkPlayer);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//ʮ��PK���
			m_TopTenPkPlayerVal[i] = LabelTTF::create("0", _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenPkPlayerVal[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenPkPlayerVal[i]->setColor(ccc3(235, 231, 148));

			m_TopTenPkPlayerVal[i]->setPosition(ccp(m_TopTenPkPlayer->getPositionX() + m_TopTenPkPlayer->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenPkPlayerVal[i]);
		}

		//��ն
		LabelTTF* m_TopTenMaxKill = LabelTTF::create(translate(strCoreInfo["Label_Event_MaxKill"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenMaxKill->setColor(ccc3(235, 231, 148));
		m_TopTenMaxKill->setAnchorPoint(ccp(0, 0));
		m_TopTenMaxKill->setPosition(ccp(400, nTempY));
		_PageLayer_5->addChild(m_TopTenMaxKill);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//ʮ��P��ն
			m_TopTenMaxKillVal[i] = LabelTTF::create("0", _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenMaxKillVal[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenMaxKillVal[i]->setColor(ccc3(235, 231, 148));

			m_TopTenMaxKillVal[i]->setPosition(ccp(m_TopTenMaxKill->getPositionX() + m_TopTenMaxKill->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenMaxKillVal[i]);
		}

		//�ᱦ
		LabelTTF* m_TopTenGetItem = LabelTTF::create(translate(strCoreInfo["Label_Event_GetItem"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenGetItem->setColor(ccc3(235, 231, 148));
		m_TopTenGetItem->setAnchorPoint(ccp(0, 0));
		m_TopTenGetItem->setPosition(ccp(470, nTempY));
		_PageLayer_5->addChild(m_TopTenGetItem);

		for (i = 0; i < MISSION_STATNUM; i++)
		{//�ᱦ
			m_TopTenGetItemVal[i] = LabelTTF::create("0", _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenGetItemVal[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenGetItemVal[i]->setColor(ccc3(235, 231, 148));

			m_TopTenGetItemVal[i]->setPosition(ccp(m_TopTenGetItem->getPositionX() + m_TopTenGetItem->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenGetItemVal[i]);
		}

		//����
		LabelTTF* m_TopTenGetFlag = LabelTTF::create(translate(strCoreInfo["Label_Event_GetFlag"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenGetFlag->setColor(ccc3(235, 231, 148));
		m_TopTenGetFlag->setAnchorPoint(ccp(0, 0));
		m_TopTenGetFlag->setPosition(ccp(530, nTempY));
		_PageLayer_5->addChild(m_TopTenGetFlag);
		for (i = 0; i < MISSION_STATNUM; i++)
		{
			m_TopTenGetFlagVal[i] = LabelTTF::create("0", _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenGetFlagVal[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenGetFlagVal[i]->setColor(ccc3(235, 231, 148));

			m_TopTenGetFlagVal[i]->setPosition(ccp(m_TopTenGetFlag->getPositionX() + m_TopTenGetFlag->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenGetFlagVal[i]);
		}

		//����
		LabelTTF* m_TopTenDeath = LabelTTF::create(translate(strCoreInfo["Label_Event_Death"].c_str()).c_str(), _language_FontPath, 14);
		m_TopTenDeath->setColor(ccc3(235, 231, 148));
		m_TopTenDeath->setAnchorPoint(ccp(0, 0));
		m_TopTenDeath->setPosition(ccp(580, nTempY));
		_PageLayer_5->addChild(m_TopTenDeath);

		for (i = 0; i < MISSION_STATNUM; i++)
		{
			m_TopTenDeathVal[i] = LabelTTF::create("0", _language_FontPath, 12, temp, TextHAlignment::CENTER);

			if (i % m_nLeft_Right)
				m_TopTenDeathVal[i]->setColor(ccc3(255, 255, 255));
			else
				m_TopTenDeathVal[i]->setColor(ccc3(235, 231, 148));

			m_TopTenDeathVal[i]->setPosition(ccp(m_TopTenDeath->getPositionX() + m_TopTenDeath->getContentSize().width / 2, nTempY + 4 - (i + 1) * 16));
			_PageLayer_5->addChild(m_TopTenDeathVal[i]);
		}

		Ini.Clear();
	}


	_PageLayer_1->setVisible(false);
	_PageLayer_2->setVisible(false);
	_PageLayer_3->setVisible(false);
	_PageLayer_4->setVisible(true);
	_PageLayer_5->setVisible(false);

	_curPage = COUNT_PAGE_PAIMING;
	setBtnTouchEnble(4, true);
	if (m_IndexListView)
		m_IndexListView->setVisible(true);
	if (m_RankListView)
		m_RankListView->setVisible(true);
	setBtnTouchEnabled(m_IndexListView, true);
	setBtnTouchEnabled(m_RankListView, true);

	if (m_IndexListView_HuoDong)
		m_IndexListView_HuoDong->setVisible(false);
	setBtnTouchEnabled(m_IndexListView_HuoDong, false);
}

void KuiCometoMapVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	//����һ���رհ�ť��\spr\Ui3\activityguide\closebutton.spr
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\closebutton.spr");
	//t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\closebutton.png");//fix by tuanln viet hoa button close
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
    t_sprintf(nSprName, "%s", "\\ui\\task\\btn_cancel_small.spr");
    g_StrLower(nSprName);
    bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	//bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	//bgCur = _getinidata.getpicPath(nSprName);//fix by tuanln viet hoa button close
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_normal = CCSprite::createWithTexture(bgCur);
	//bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	bgCur = _getinidata.getpicPath(nSprName);//fix by tuan ln viet hoa button close
	if (bgCur == NULL)
		return;
	CCSprite* sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite* closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuiCometoMapVN::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(0, 0));
    closeConfirm->setScale(1.3f);
    
	CCMenu* menu = CCMenu::create(closeConfirm, NULL);
	menu->setPosition(ccp(m_size.width / 2, 13));//�˵�λ������Ϊ����������
	ParentNode_ItemEx->addChild(menu);         //�ӵ�������


	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\activityguide\\pagebutton.spr");
	g_StrLower(nSprName);

	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCTexture2D* check_btn_normal = bgCur;
	bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return;
	CCTexture2D* check_btn_active = bgCur;

	float nTempFontSize = 14;
	float nOffsetY = 45;
	float curPosX = 20;

	btnPageBox_4 = Button::create();
	btnPageBox_4->setTouchEnabled(true);
	btnPageBox_4->setScale9Enabled(true);
	btnPageBox_4->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_4->setTitleFontSize(nTempFontSize);
	btnPageBox_4->setTitleText(translate(strCoreInfo["Btn_Event_TopServer"].c_str()).c_str());
	btnPageBox_4->setAnchorPoint(ccp(0, 0.5f));
	btnPageBox_4->setSize(CCSizeMake(btnPageBox_4->getTitleContentSize().width, 20));
	btnPageBox_4->setPosition(ccp(curPosX, m_size.height - nOffsetY));
	btnPageBox_4->setTag(AUTOBTN_PAGE_ITEM_2);
	btnPageBox_4->setTagbyKey("4");
	btnPageBox_4->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_4);

	curPosX += btnPageBox_4->getContentSize().width + 5;

	btnPageBox_1 = Button::create();
	btnPageBox_1->setTouchEnabled(true);
	btnPageBox_1->setScale9Enabled(true);
	btnPageBox_1->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_1->setTitleFontSize(nTempFontSize);
	btnPageBox_1->setTitleText(translate(strCoreInfo["Btn_Event_GetOnline"].c_str()).c_str());
	btnPageBox_1->setAnchorPoint(ccp(0,0.5f));
	btnPageBox_1->setSize(CCSizeMake(btnPageBox_1->getTitleContentSize().width, 20));
	btnPageBox_1->setPosition(ccp(curPosX, m_size.height - nOffsetY));
	btnPageBox_1->setTag(AUTOBTN_PAGE_BASE);
	btnPageBox_1->setTagbyKey("1");
	btnPageBox_1->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_1);

	curPosX += btnPageBox_1->getContentSize().width + 5;

	btnPageBox_2 = Button::create();
	btnPageBox_2->setTouchEnabled(true);
	btnPageBox_2->setScale9Enabled(true);
	btnPageBox_2->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_2->setTitleFontSize(nTempFontSize);
	btnPageBox_2->setTitleText(translate(strCoreInfo["Btn_Event_Teleport"].c_str()).c_str());
	btnPageBox_2->setAnchorPoint(ccp(0,0.5f));
	btnPageBox_2->setSize(CCSizeMake(btnPageBox_2->getTitleContentSize().width, 20));
	btnPageBox_2->setPosition(ccp(curPosX, m_size.height - nOffsetY));
	btnPageBox_2->setTag(AUTOBTN_PAGE_ART);
	btnPageBox_2->setTagbyKey("2");
	btnPageBox_2->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_2);

	curPosX += btnPageBox_2->getContentSize().width + 5;

	btnPageBox_3 = Button::create();
	btnPageBox_3->setTouchEnabled(true);
	btnPageBox_3->setScale9Enabled(true);
	btnPageBox_3->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_3->setTitleFontSize(nTempFontSize);
	btnPageBox_3->setTitleText(translate(strCoreInfo["Btn_Event_EventAnnounce"].c_str()).c_str());
	btnPageBox_3->setAnchorPoint(ccp(0, 0.5f));
	btnPageBox_3->setSize(CCSizeMake(btnPageBox_3->getTitleContentSize().width, 20));
	btnPageBox_3->setPosition(ccp(curPosX, m_size.height - nOffsetY));
	btnPageBox_3->setTag(AUTOBTN_PAGE_ITEM_1);
	btnPageBox_3->setTagbyKey("3");
	btnPageBox_3->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_3);

	curPosX += btnPageBox_4->getContentSize().width + 5;

	btnPageBox_5 = Button::create();
	btnPageBox_5->setTouchEnabled(true);
	btnPageBox_5->setScale9Enabled(true);
	btnPageBox_5->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
	btnPageBox_5->setTitleFontSize(nTempFontSize);
	btnPageBox_5->setTitleText(translate(strCoreInfo["Btn_Event_WarReport"].c_str()).c_str());
	btnPageBox_5->setAnchorPoint(ccp(0, 0.5f));
	btnPageBox_5->setSize(CCSizeMake(btnPageBox_5->getTitleContentSize().width, 20));
	btnPageBox_5->setPosition(ccp(curPosX, m_size.height - nOffsetY));
	btnPageBox_5->setTag(AUTOBTN_PAGE_OTHER);
	btnPageBox_5->setTagbyKey("5");
	//btnPageBox_1->ignoreContentAdaptWithSize(true);
	btnPageBox_5->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchPageBtnEvent));
	m_pMainLayer->addChild(btnPageBox_5);

	curPosX += btnPageBox_5->getContentSize().width + 5;
    
    btnPageBox_6 = Button::create();
    btnPageBox_6->setTouchEnabled(false);
    btnPageBox_6->setScale9Enabled(true);
    btnPageBox_6->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
    btnPageBox_6->setTitleFontSize(20);
    btnPageBox_6->setTitleText(translate(strCoreInfo["Btn_Event_EventAnnounce"].c_str()).c_str());
    btnPageBox_6->setAnchorPoint(ccp(0, 0.5f));
    btnPageBox_6->setSize(CCSizeMake(btnPageBox_6->getTitleContentSize().width + 20, 30));
    btnPageBox_6->setPosition(ccp((m_size.width/2) -60, m_size.height - nOffsetY + 27));
    btnPageBox_6->setTag(AUTOBTN_PAGE_OTHER);
    btnPageBox_6->setTagbyKey("6");
    //btnPageBox_1->ignoreContentAdaptWithSize(true);
    //btnPageBox_6->addTouchEventListener(this, toucheventselector(KuiCometoMapVN::touchPageBtnEvent));
    m_pMainLayer->addChild(btnPageBox_6);
	
	//an menu 2
	btnPageBox_2->setVisible(false);
	btnPageBox_1->setVisible(false);
	btnPageBox_3->setVisible(false);
	btnPageBox_5->setVisible(false);
}

//enum RANKTYPE
//{
//	enum_Rank_ID_1 = 1,
//	enum_Rank_ID_2,
//	enum_Rank_ID_3,
//	enum_Rank_ID_4,
//	enum_Rank_ID_5,
//	enum_Rank_ID_6,
//	enum_Rank_ID_7,
//	enum_Rank_ID_8,
//	enum_Rank_ID_9,
//	enum_Rank_ID_10,
//	enum_Rank_ID_11,
//	enum_Rank_ID_12,
//	enum_Rank_ID_13,
//	enum_Rank_ID_14,
//	enum_Rank_ID_15,
//	enum_Rank_ID_16,
//	enum_Rank_ID_17,
//	enum_Rank_ID_18,
//	enum_Rank_ID_19,
//	enum_Rank_ID_20,
//	enum_Rank_ID_21,
//	enum_Rank_ID_22,
//	enum_Rank_ID_23,
//	enum_Rank_ID_24,
//	enum_Rank_ID_25,
//	enum_Rank_ID_26,
//	enum_Rank_ID_27,
//	enum_Rank_Level = enum_Rank_ID_1 | enum_Rank_ID_5 | enum_Rank_ID_6 | enum_Rank_ID_7 | enum_Rank_ID_8 | enum_Rank_ID_9 | enum_Rank_ID_10
//	| enum_Rank_ID_11 | enum_Rank_ID_12 | enum_Rank_ID_13 | enum_Rank_ID_14 | enum_Rank_ID_15,
//	enum_Rank_Money = enum_Rank_ID_2 | enum_Rank_ID_17 | enum_Rank_ID_18 | enum_Rank_ID_19 | enum_Rank_ID_20 | enum_Rank_ID_21 | 
//	enum_Rank_ID_22 | enum_Rank_ID_23 | enum_Rank_ID_24 | enum_Rank_ID_25 | enum_Rank_ID_26 | enum_Rank_ID_16,
//	enum_Rank_Gold = 4,
//	enum_Rank_Point = 27,
//};

char rank_money[8] = "��";
char rank_level[8] = "��";
char rank_gold[8] = "��";
char rank_point[8];
void KuiCometoMapVN::ConstructRankView()  // ��ʾ����
{
	int i, nCount;
	KRankNode* pNode;
	nCount = m_RankData.GetCount();
	pNode = m_RankData.Reset();   ////�ѽ����Ƶ���һ��Ԫ��

	if (m_RankListView)
		m_RankListView->removeAllItems();

	CCSize nTempSize = CCSizeMake(340, 50);
	
	CCLOG("KuiCometoMapVN::ConstructRankView: m_pCurrentIndexNode: %d  bValueAppened: %d bSortFlag: %d ",m_pCurrentIndexNode, m_pCurrentIndexNode->bValueAppened, m_pCurrentIndexNode->bSortFlag);

	if (m_pCurrentIndexNode && (m_pCurrentIndexNode->bValueAppened || m_pCurrentIndexNode->bSortFlag))
	{
		char szBuf[32] = { 0 };
		for (i = 0; i < nCount; ++i)
		{
			//��ʼ���������б�����
			Button* custom_button = Button::create();
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(false);
			custom_button->loadTextures("ui/btn_sel.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			//custom_button->setOpacity(95);
			custom_button->setSize(nTempSize);

			Layout* custom_item = Layout::create();
			custom_item->setSize(nTempSize);
			custom_button->setPosition(ccp(nTempSize.width / 2, nTempSize.height / 2));
			custom_item->addChild(custom_button);
			custom_button->setTagbyKey("0");//�Ǹ��ڵ�

			m_RankListView->pushBackCustomItem(custom_item);

			Color3B textColor = ccc3(254, 255, 255);
            if(i == 0)
            {
                textColor = ccc3(252, 185, 0);//vang
            }
            else if (i == 1)
            {
                textColor = ccc3(3, 169, 244);//xanh duong
            }
            else if (i == 2)
            {
                textColor = ccc3(76, 175, 80);//xanh la
            }
			CCSize lbSize = CCSize(134, 16);
            LabelTTF* lbl_Index = LabelTTF::create();//Arial
            lbl_Index->setFontName(_language_FontPath);
            lbl_Index->setFontSize(36);
            lbl_Index->setContentSize(lbSize);
            lbl_Index->setColor(textColor);
            lbl_Index->setHorizontalAlignment(TextHAlignment::CENTER);
            CCLOG("translate(U2V(pNode->szMsg) 1103: %s", pNode->szMsg);
            int stt = i + 1;
            lbl_Index->setString(std::to_string(stt).c_str());
            lbl_Index->setAnchorPoint(ccp(0, 0));
            lbl_Index->setPosition(ccp(10, 0));
            custom_button->addChild(lbl_Index);
            
            textColor = ccc3(252, 235, 59);//vang
			LabelTTF* lblName = LabelTTF::create();//Arial
			lblName->setFontName(_language_FontPath);
			lblName->setFontSize(20);
			lblName->setContentSize(lbSize);
			lblName->setColor(textColor);
			lblName->setHorizontalAlignment(TextHAlignment::CENTER);
            CCLOG("translate(U2V(pNode->szMsg) 1103: %s", pNode->szMsg);
			lblName->setString(translate(U2V(pNode->szMsg).c_str()));
            lblName->setPosition(ccp(50, 25));
			lblName->setAnchorPoint(ccp(0, 0));
			//lblName->setPosition(ccp(75, 5));
			custom_button->addChild(lblName);

            textColor = ccc3(255, 255, 255);
			LabelTTF* lbl2e = LabelTTF::create();//Arial
			lbl2e->setFontName(_language_FontPath);
			lbl2e->setFontSize(16);
			lbl2e->setContentSize(lbSize);
			lbl2e->setHorizontalAlignment(TextHAlignment::CENTER);
			lbl2e->setColor(textColor);

			char temp[64];
			int m_nMoney;

			if (strcmp(m_pCurrentIndexNode->szUnit, rank_level) == 0)
			{
                CCLOG("pNode-> 1121: %d", pNode->nValueAppend);
                CCLOG("pNode-> 1122: %s", pNode->szMsg);
                //CCLOG("pNode-> 1123: %s", pNode->cSortFlag);
                //CCLOG("pNode-> 1124: %s", pNode->usMsgLen);
				t_sprintf(temp, "%s %d", translate(strCoreInfo["Label_Level"].c_str()).c_str(), pNode->nValueAppend);//Cap
			}
			else if (strcmp(m_pCurrentIndexNode->szUnit, rank_money) == 0)
			{
				m_nMoney = pNode->nValueAppend;
				if (m_nMoney < 10000)
					t_sprintf(temp, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nMoney, MoneyDescType(moneyunit_money).c_str());
				else
				{
					int vPrice = m_nMoney / 10000;
					int lPrice = m_nMoney % 10000;
					if (lPrice == 0)
						t_sprintf(temp, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
					else
						t_sprintf(temp, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());
				}
			}
			else if (strcmp(m_pCurrentIndexNode->szUnit, rank_gold) == 0)
			{
				m_nMoney = pNode->nValueAppend;
				if (m_nMoney < 10000)
					t_sprintf(temp, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nMoney, translate(strCoreInfo["Label_Gold_0"].c_str()).c_str());
				else
				{
					int vPrice = m_nMoney / 10000;
					int lPrice = m_nMoney % 10000;
					if (lPrice == 0)
						t_sprintf(temp, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, translate(strCoreInfo["Label_Gold_0"].c_str()).c_str());
					else
						t_sprintf(temp, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, translate(strCoreInfo["Label_Gold_0"].c_str()).c_str());
				}
			}
			else if (strcmp(m_pCurrentIndexNode->szUnit, rank_point) == 0)
			{
				t_sprintf(temp, "%d %s", pNode->nValueAppend, translate(strCoreInfo["Label_Point_0"].c_str()).c_str());
			}
			else
			{
				t_sprintf(temp, "%d", pNode->nValueAppend);
			}
			/*switch (m_pCurrentIndexNode->usIndexId)
			{
			case enum_Rank_Level:
				t_sprintf(temp, "%d %s", pNode->nValueAppend, strCoreInfo["Label_Level"].c_str());
				break;
			case enum_Rank_Money:
				m_nMoney = pNode->nValueAppend;
				if (m_nMoney < 10000)
					t_sprintf(temp, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nMoney, MoneyDescType(moneyunit_money).c_str());
				else
				{
					int vPrice = m_nMoney / 10000;
					int lPrice = m_nMoney % 10000;
					if (lPrice == 0)
						t_sprintf(temp, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, MoneyDescType(moneyunit_money).c_str());
					else
						t_sprintf(temp, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, MoneyDescType(moneyunit_money).c_str());
				}
				break;
			case enum_Rank_Gold:
				m_nMoney = pNode->nValueAppend;
				if (m_nMoney < 10000)
					t_sprintf(temp, translate(strCoreInfo["Label_Money_1"].c_str()).c_str(), m_nMoney, translate(strCoreInfo["Label_Gold_0"].c_str()).c_str());
				else
				{
					int vPrice = m_nMoney / 10000;
					int lPrice = m_nMoney % 10000;
					if (lPrice == 0)
						t_sprintf(temp, translate(strCoreInfo["Label_Money_2"].c_str()).c_str(), vPrice, translate(strCoreInfo["Label_Gold_0"].c_str()).c_str());
					else
						t_sprintf(temp, translate(strCoreInfo["Label_Money_3"].c_str()).c_str(), vPrice, lPrice, translate(strCoreInfo["Label_Gold_0"].c_str()).c_str());
				}
				break;
			case enum_Rank_Point:
				t_sprintf(temp, "%d %s", pNode->nValueAppend, strCoreInfo["Label_Point_0"].c_str());
				break;
			default:
				break;
			}*/
			
            CCLOG("temp 1201: %s", temp);
			lbl2e->setString(temp);
			lbl2e->setAnchorPoint(ccp(0, 0));
			lbl2e->setPosition(ccp(50, 0));
			custom_button->addChild(lbl2e);

			custom_button->setTempTag(i);


			pNode = m_RankData.NextItem();
		}//end for
		m_RankListView->refreshView();
	}
	else
	{
		for (i = 0; i < nCount; ++i)
		{//�滭���Ʊ������ַ���'\t'
			pNode->usMsgLen = TDrawOutString(pNode->szMsg, pNode->usMsgLen, m_nLineLen, 12);
			pNode->szMsg[pNode->usMsgLen] = '\0';
			Button* custom_button = Button::create();
			custom_button->setName("TextButton");
			custom_button->setTouchEnabled(false);
			custom_button->loadTextures("ui/btn_sel.png", "ui/state/life_pk.png", "");
			custom_button->setScale9Enabled(true);
			custom_button->setOpacity(50);
			custom_button->setSize(nTempSize);

			Layout* custom_item = Layout::create();
			custom_item->setSize(nTempSize);
			custom_button->setPosition(ccp(nTempSize.width / 2, nTempSize.height / 2));
			custom_item->addChild(custom_button);
			custom_button->setTagbyKey("0");//�Ǹ��ڵ�
			m_RankListView->pushBackCustomItem(custom_item);

			custom_button->setTitleText(translate(pNode->szMsg).c_str());
			custom_button->setTitleFontSize(14);
			custom_button->setTempTag(i);

			pNode = m_RankData.NextItem();
		}

		m_RankListView->refreshView();
	}
}

void KuiCometoMapVN::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
		switch (_curPage)
		{
		case COUNT_PAGE_PAIMING:
		{
			if (m_bIsIndexDataChange)
			{
				CCLOG("KuiCometoMapVN::update m_bIsIndexDataChange: %d",m_bIsIndexDataChange);
				ConstructIndexView();
				m_bIsIndexDataChange = false;
			}
			if (m_bIsRankDataChange)
			{
				CCLOG("KuiCometoMapVN::update m_bIsRankDataChange: %d",m_bIsRankDataChange);
				ConstructRankView();
				m_bIsRankDataChange = false;
			}
		}
		break;
		case COUNT_PAGE_ZHANBAO:
		{
			TMissionLadderSelfInfo tmp;
			ZeroMemory(&tmp, sizeof(tmp));
			g_pCoreShell->GetGameData(GDI_MISSION_SELFDATA, (unsigned long)(&tmp), NULL);
			char nTimeInfo[64] = { 0 };
			if (m_BattleWarTxt)
				m_BattleWarTxt->setString(translate(tmp.szMissionName).c_str());		//ս����
			t_sprintf(nTimeInfo, " %d", tmp.nGlbParam[0]);	//ȫ�ֲ���
			if (m_WinConditionVal)
				m_WinConditionVal->setString(translate(nTimeInfo).c_str());	//����1������
			t_sprintf(nTimeInfo, " %d", tmp.nGlbParam[1]); //  %s , strCoreInfo["Label_Event_People"].c_str()
			if (m_ProportionVal)
				m_ProportionVal->setString(translate(nTimeInfo).c_str());	//����2������

			//t_sprintf(nTimeInfo, strCoreInfo["Label_Time_h_m"].c_str(), tmp.nGlbParam[2] / (1080 * 60), (tmp.nGlbParam[2] % (1080 * 60)));// / 18);
			if(tmp.nGlbParam[2]) //fix by tuanln
			{
				//int fkphut = tmp.nGlbParam[2] / 1080;
                //int fkgio = fkphut / 60;
				//t_sprintf(nTimeInfo, translate(strCoreInfo["Label_Time_h_m"].c_str()).c_str(), fkgio, fkphut%60);
				//CCLOG("COUNT_PAGE_ZHANBAO: %d ",tmp.nGlbParam[2]);
				//fix gio tong kim hien thi
				int fkphut = 0;
				if (tmp.nGlbParam[2] <= 0)
					fkphut = abs(tmp.nGlbParam[2]) / 1080;
				else
					fkphut = tmp.nGlbParam[2] / 1080;
				
				int fkgio = fkphut % 60;
				int phut = fkphut / 60;   
				t_sprintf(nTimeInfo, translate(strCoreInfo["Label_Time_h_m"].c_str()).c_str(), fkgio, phut);
				//CCLOG("COUNT_PAGE_ZHANBAO: %d, Calculated Time: %d hours %d minutes.\n", tmp.nGlbParam[2], fkgio, phut);    
			}
			else
				t_sprintf(nTimeInfo, translate(strCoreInfo["Label_Time_h_m"].c_str()).c_str(), 0, 0);

			if (m_LeftTimeVal)
				m_LeftTimeVal->setString(nTimeInfo);//ʣ��ʱ�� (����)

			char nTempChar[32];
			ZeroMemory(nTempChar, sizeof(nTempChar));
			t_sprintf(nTempChar, "%d", tmp.nParam[2]);
			if (m_SelfCurGradeVal)
				m_SelfCurGradeVal->setString(nTempChar);	    //���˻���
			t_sprintf(nTempChar, "%d", tmp.nParam[3]);
			if (m_SelfCurDeathVal)
				m_SelfCurDeathVal->setString(nTempChar);      	//������������
			t_sprintf(nTempChar, "%d", tmp.nParam[10]);
			if (m_SelfCurMaxKillVal)
				m_SelfCurMaxKillVal->setString(nTempChar);              //������ն����

			t_sprintf(nTempChar, "%d", tmp.nParam[4]);
			m_SelfInfoObj[PkPlayer]->setString(nTempChar);  	   //PK���
			t_sprintf(nTempChar, "%d", tmp.nParam[5]);
			m_SelfInfoGrade[PkPlayer]->setString(nTempChar);   //����

			t_sprintf(nTempChar, "%d", tmp.nParam[6]);
			m_SelfInfoObj[NpcKill]->setString(nTempChar);      //��ɱNPC
			t_sprintf(nTempChar, "%d", tmp.nParam[7]);
			m_SelfInfoGrade[NpcKill]->setString(nTempChar);	  //����

			t_sprintf(nTempChar, "%d", tmp.nParam[10]);
			m_SelfInfoObj[MaxKill]->setString(nTempChar);	  //�����ն��
			t_sprintf(nTempChar, "%d", tmp.nParam[11]);
			m_SelfInfoGrade[MaxKill]->setString(nTempChar);   //����	

			t_sprintf(nTempChar, "%d", tmp.nParam[12]);
			m_SelfInfoObj[GetItem]->setString(nTempChar);     //�ᱦ	
			t_sprintf(nTempChar, "%d", tmp.nParam[13]);
			m_SelfInfoGrade[GetItem]->setString(nTempChar);   //����

			t_sprintf(nTempChar, "%d", tmp.nParam[8]);
			m_SelfInfoObj[GetFlag]->setString(nTempChar);         //����
			t_sprintf(nTempChar, "%d", tmp.nParam[9]);
			m_SelfInfoGrade[GetFlag]->setString(nTempChar);       //����

			for (int i = 0; i < MISSION_STATNUM; i++)
			{
				TMissionLadderInfo		tmp;
				g_pCoreShell->GetGameData(GDI_MISSION_RANKDATA, (unsigned long)(&tmp), i);//MISSION_PARAM_AVAILABLE	
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenPlayFaction[i]->setString(m_szFaction[tmp.ucGroup - 1]) : m_TopTenPlayFaction[i]->setString("");//�ط��ҷ� //fix by tuanln khong dich phe tong phe kim nua nua
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenPlayNameTxt[i]->setString(translate(U2V(tmp.Name).c_str())) : m_TopTenPlayNameTxt[i]->setString("");	  //����
				t_sprintf(nTempChar, "%d", tmp.nParam[2]);
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenGradeVal[i]->setString(nTempChar) : m_TopTenGradeVal[i]->setString("");	  //����
				t_sprintf(nTempChar, "%d", tmp.nParam[3]);
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenDeathVal[i]->setString(nTempChar) : m_TopTenDeathVal[i]->setString("");	  //����
				t_sprintf(nTempChar, "%d", tmp.nParam[10]);
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenMaxKillVal[i]->setString(nTempChar) : m_TopTenMaxKillVal[i]->setString("");//��ն  SetIntText(tmp.nParam[4])
				t_sprintf(nTempChar, "%d", tmp.nParam[4]);
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenPkPlayerVal[i]->setString(nTempChar) : m_TopTenPkPlayerVal[i]->setString("");//PK���
				t_sprintf(nTempChar, "%d", tmp.nParam[5]);
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenKillNpcVal[i]->setString(nTempChar) : m_TopTenKillNpcVal[i]->setString(""); //��ɱNPC
				t_sprintf(nTempChar, "%d", tmp.nParam[12]);
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenGetItemVal[i]->setString(nTempChar) : m_TopTenGetItemVal[i]->setString("");//�ᱦ SetIntText(tmp.nParam[11])
				t_sprintf(nTempChar, "%d", tmp.nParam[8]);
				tmp.nParam[MISSION_PARAM_AVAILABLE] ? m_TopTenGetFlagVal[i]->setString(nTempChar) : m_TopTenGetFlagVal[i]->setString("");//����
			}
		}
		break;
		case COUNT_PAGE_SHOUYI: {
			KUiPlayerActivityInfo	Info;
			memset(&Info, 0, sizeof(KUiPlayerActivityInfo));
			ZeroMemory(&Info, sizeof(Info));
			g_pCoreShell->GetGameData(GDI_PLAYER_TIME_INFO, (long)&Info, 0);

			if (m_TimeInfo)
				m_TimeInfo->setString(translate(Info.nTimeInfo).c_str());

			float ver = (60.00 * Info.nHour + Info.nMin) / 1400;
			if (m_timeProcessSprite)
			{
				if (ver >= 0 && ver <= 1)
					m_timeProcessSprite->setScaleX(ver);
				else
					m_timeProcessSprite->setScaleX(1);
			}
			/*if (Info.nHour*60+Info.nMin<=1440)
				n_ProcessFg.Set2IntValue(Info.nHour*60+Info.nMin,1440);   //������	  24Сʱ
			else
				n_ProcessFg.Set2IntValue(1440,1440);*/
			_nCurTime = Info.nHour * 60 + Info.nMin; //(��λ������)
			_nMoneyExpTime = Info.nYinLiangTime; //��������� 0
			_nFuYuanTime = Info.nExpTime;   //��Ե������ 1
			_nJiFenTime = Info.nExpPiontTime;    //����       3
			_nJinBiTime = Info.nJinBiTime;       //���       2


			if (_nCurTime - Info.nExpTime >= 1)
			{//��Ե������ 1
				m_AwardButton_fs->setTitleColor(Color3B::YELLOW);
				m_AwardButton_fs->setEnabled(true);
				m_AwardButton_fs->setTouchEnabled(true);
			}
			else
			{
				m_AwardButton_fs->setTitleColor(Color3B::GRAY);
				m_AwardButton_fs->setEnabled(false);
				m_AwardButton_fs->setTouchEnabled(false);
			}


			if (_nCurTime - Info.nYinLiangTime >= 1)
			{//��������� 0
				m_AwardButton_yl->setTitleColor(Color3B::YELLOW);
				m_AwardButton_yl->setEnabled(true);
				m_AwardButton_yl->setTouchEnabled(true);
			}
			else
			{
				m_AwardButton_yl->setTitleColor(Color3B::GRAY);
				m_AwardButton_yl->setEnabled(false);
				m_AwardButton_yl->setTouchEnabled(false);
			}

			if (_nCurTime - Info.nExpPiontTime >= 60)
			{//����
				m_AwardButton_jf->setTitleColor(Color3B::YELLOW);
				m_AwardButton_jf->setEnabled(true);
				m_AwardButton_jf->setTouchEnabled(true);
			}
			else
			{
				m_AwardButton_jf->setTitleColor(Color3B::GRAY);
				m_AwardButton_jf->setEnabled(false);
				m_AwardButton_jf->setTouchEnabled(false);
			}

			if (_nCurTime - Info.nJinBiTime >= 60)
			{ //��� 
				m_AwardButton_jb->setTitleColor(Color3B::YELLOW);
				m_AwardButton_jb->setEnabled(true);
				m_AwardButton_jb->setTouchEnabled(true);
			}
			else
			{
				m_AwardButton_jb->setTitleColor(Color3B::GRAY);
				m_AwardButton_jb->setEnabled(false);
				m_AwardButton_jb->setTouchEnabled(false);
			}
		}
							  break;
		default:
			setBtnTouchEnble(COUNT_PAGE_SHOUYI, false);
			break;
		}

	}
}
