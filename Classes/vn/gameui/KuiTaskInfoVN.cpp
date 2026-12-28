#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuiTaskInfoVN.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;


//创建确定弹出框 //VH by tuanln huong dan nhiem vu
KuiTaskInfoVN * KuiTaskInfoVN::create(char * title,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuiTaskInfoVN* popLayer = KuiTaskInfoVN::create();
	if (!popLayer)
		return NULL;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiTaskInfoVN::init()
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
	t_sprintf(nSprName, "%s", "\\ui\\task\\tasklistbox.spr");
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
    spriteBox->setScale(1.5);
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

void KuiTaskInfoVN::addDialogData()
{
	if (!g_pCoreShell) return;

		m_pMainLayer = Layer::create();
		ParentNode_Task->addChild(m_pMainLayer);

		m_IndexIDIni.Load("\\Ui\\uitasklist_vn.ini"); //vh by tuanln huong dan nhiem vu
		AddTaskIndex();

		pmainListView = ListView::create();
		// set list view direction
		pmainListView->setDirection(SCROLLVIEW_DIR_VERTICAL); 
		pmainListView->setTouchEnabled(true);
		pmainListView->setBounceEnabled(true);
		pmainListView->setBackGroundImage("loadingStart.png");
		pmainListView->setBackGroundImageScale9Enabled(true);
		pmainListView->setBackGroundImageColor(ccc3(0, 30, 19));
		pmainListView->setBackGroundImageOpacity(0);
		pmainListView->setSize(CCSizeMake(120, 232));
		pmainListView->setPosition(ccp(20, 26));
		pmainListView->addEventListenerListView(this, listvieweventselector(KuiTaskInfoVN::selectedMainListItemEvent));
		//m_pMainLayer->addChild(pmainListView);
		ParentNode_Task->addChild(pmainListView);
		pmainListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

		btnMsgSize.width = 370;
		btnMsgSize.height = 16;

		ptaskMsglistView = ListView::create();
		// set list view direction
		ptaskMsglistView->setDirection(SCROLLVIEW_DIR_VERTICAL);
		ptaskMsglistView->setTouchEnabled(true);
		ptaskMsglistView->setBounceEnabled(true);
		ptaskMsglistView->setBackGroundImage("loadingStart.png");
		ptaskMsglistView->setBackGroundImageScale9Enabled(true);
		ptaskMsglistView->setBackGroundImageColor(ccc3(0, 30, 19));
		ptaskMsglistView->setBackGroundImageOpacity(0);
		ptaskMsglistView->setSize(CCSizeMake(370, 204));
		ptaskMsglistView->setPosition(ccp(153, 56));
		ptaskMsglistView->addEventListenerListView(this, listvieweventselector(KuiTaskInfoVN::selectedMsgListItemEvent));
		//m_pMainLayer->addChild(ptaskMsglistView);
		ParentNode_Task->addChild(ptaskMsglistView);
		ptaskMsglistView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

		btnNewSize.width = 100; //120
		btnNewSize.height = 28;
		btnCurSize.width = 100;
		btnCurSize.height = 16;

		for (int i = 0; i < __nCount; i++)
		{
			KTaskIndexNode* SelNode = m_IndexData.GetItem(i);
			if (!SelNode) continue;

			if (SelNode->nTaskId == -1)
			{//是父节点

				CCTexture2D* check_btn_normal = _getinidata.getpicPath("\\ui\\common\\bg_btn_1.png", TYPE_CONVER_ALL);  //把纹理加载到内存
				if (!check_btn_normal)
					return;
				CCTexture2D* check_btn_active = _getinidata.getpicPath("\\ui\\common\\bg_btn_2.png", TYPE_CONVER_ALL);  //把纹理加载到内存
				if (!check_btn_active)
					return;

				Button* custom_button = Button::create();
				custom_button->setName("TextButton");
				custom_button->setTouchEnabled(true);
				custom_button->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
				custom_button->setScale9Enabled(true);
				custom_button->setSize(btnNewSize);

				Layout* custom_item = Layout::create();
				custom_item->setSize(btnNewSize);
				custom_button->setPosition(ccp(btnNewSize.width / 2, btnNewSize.height / 2));
				custom_item->addChild(custom_button);
				pmainListView->pushBackCustomItem(custom_item);
				custom_button->setTag(i + 1);
				custom_button->setTagbyKey("-1");//是父节点
				custom_button->setUserData(SelNode);
				//pmainListView->insertCustomItem(custom_item,SelNode->nIndex+1);
				char nTempInfo[128];
				t_sprintf(nTempInfo, "%s", SelNode->szMsg);
				//custom_button->setTitleText(UTEXT(nTempInfo, 1)); //fix by tuanln viet hoa huong dan nhiem vu root button
				custom_button->setTitleText(translate(nTempInfo).c_str());
				custom_button->setTitleColor(Color3B::YELLOW);
			}
		}
		pmainListView->refreshView();
		pmainListView->jumpToBottom();
}

void KuiTaskInfoVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));

		ZeroMemory(nSprName, sizeof(nSprName));
		t_sprintf(nSprName, "%s", "\\ui\\common\\btn_close_1.spr");
		g_StrLower(nSprName);
		bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_Leave_normal = CCSprite::createWithTexture(bgCur);
		sprite_Leave_normal->setAnchorPoint(ccp(0, 0));
		bgCur = _getinidata.findinidata_one(nSprName, 1, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
		if (bgCur == NULL)
			return;
		CCSprite* sprite_Leave_select = CCSprite::createWithTexture(bgCur);
		sprite_Leave_select->setAnchorPoint(ccp(0, 0));

		CCMenuItemSprite* LeaveConfirm = CCMenuItemSprite::create(sprite_Leave_normal, sprite_Leave_select, this, menu_selector(KuiTaskInfoVN::btnCallBackFunc));
		LeaveConfirm->setPosition(ccp(m_size.width / 2 - 9, 13));
		LeaveConfirm->setTag(1);

		//加入菜单
		CCMenu* menu = CCMenu::create(LeaveConfirm, NULL);
		menu->setAnchorPoint(ccp(0, 0));
		menu->setPosition(ccp(0, 0));             //菜单位置设置为弹出框左下
		ParentNode_Task->addChild(menu);         //加到父层里

		CCTexture2D* check_btn_normal = _getinidata.getpicPath("\\ui\\common\\bg_btn_1.png", TYPE_CONVER_ALL);  //把纹理加载到内存
		if (!check_btn_normal)
			return;
		CCTexture2D* check_btn_active = _getinidata.getpicPath("\\ui\\common\\bg_btn_2.png", TYPE_CONVER_ALL);  //把纹理加载到内存
		if (!check_btn_active)
			return;

		Button* custom_button = Button::create();
		custom_button->setTouchEnabled(true);
		custom_button->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
		custom_button->setScale9Enabled(true);
		custom_button->setSize(btnNewSize);
		custom_button->setTitleFontSize(14);
		custom_button->setTitleText(translate(strCoreInfo["Btn_Task_Tracking"].c_str()).c_str());
		custom_button->setTag(1);
		custom_button->addTouchEventListener(this, toucheventselector(KuiTaskInfoVN::touchPageBtnEvent));
		custom_button->setPosition(ccp(m_size.width / 2, 38));
		ParentNode_Task->addChild(custom_button);

		Button* custom_button_1 = Button::create();
		custom_button_1->setTouchEnabled(true);
		custom_button_1->loadTexturesByData(check_btn_normal, check_btn_active, check_btn_normal);
		custom_button_1->setScale9Enabled(true);
		custom_button_1->setSize(btnNewSize);
		custom_button_1->setTitleFontSize(14);
		custom_button_1->setTitleText(translate(strCoreInfo["Btn_Task_Un_Tracking"].c_str()).c_str());
		custom_button_1->setTag(2);
		custom_button_1->addTouchEventListener(this, toucheventselector(KuiTaskInfoVN::touchPageBtnEvent));
		custom_button_1->setPosition(ccp(m_size.width / 2 + 30 + btnNewSize.width, 38));
		ParentNode_Task->addChild(custom_button_1);
}

