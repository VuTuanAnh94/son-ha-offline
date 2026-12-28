
//有按钮的　ｔａｌｋ　对话框
//
#include "gamecore/KCore.h"
#include "gameui/Uiglobaldata.h"
#include "gamecore/KTongProtocol.h"
#include "KuiFriendListVN.h"
#ifndef WIN32
#include <sys/select.h>
#include <ctype.h>
#endif


extern iCoreShell* g_pCoreShell;

#include <list>
USING_NS_CC;

//class FriendInfo
//{
//public:
//	UINT			m_dwID;				// 好友 id
//	int				m_nPlayerIdx;		// 好友 player index
//	char			m_szName[64];		// 好友名字
//};
class RelationInfo
{
public:
	BYTE State;
	char			m_szName[64];		// 好友名字
};
//std::list<FriendInfo*> m_friends;
std::list<RelationInfo*> m_brothers;
std::list<RelationInfo*> m_blackList;
std::list<RelationInfo*> m_pks;

KuiFriendListVN* m_KuiFriendList;
void AddList(char* m_szGroup, char* m_szName, BYTE m_szState)
{
	RelationInfo* inf = new RelationInfo();
	strcpy(inf->m_szName, m_szName);
	inf->State = m_szState;

	if (strcmp(m_szGroup, FRIEND_UNITNAME) == 0)//"亲人"
	{
		bool checkTT = false;
		std::list<RelationInfo*>::iterator it = m_brothers.begin();//add by tuanln kiem tra ton tai duy nhat playername trong list
		for (; it != m_brothers.end(); it++)
		{
			if (strcmp(m_szName, (*it)->m_szName) == 0)
			{
				checkTT = true;
				break;
			}
		}

		if(checkTT == false)
		{
			m_brothers.push_back(inf);
		}

		if (m_KuiFriendList != NULL)
			m_KuiFriendList->InitPage(2);
	}
	else if (strcmp(m_szGroup, BLACKLIST_UNITNAME) == 0)
	{
		bool checkTT = false;
		std::list<RelationInfo*>::iterator it = m_blackList.begin();//add by tuanln kiem tra ton tai duy nhat playername trong list
		for (; it != m_blackList.end(); it++)
		{
			if (strcmp(m_szName, (*it)->m_szName) == 0)
			{
				checkTT = true;
				break;
			}
		}

		if(checkTT == false)
		{
			m_blackList.push_back(inf);
		}

		if (m_KuiFriendList != NULL)
			m_KuiFriendList->InitPage(5);
	}
	else if (strcmp(m_szGroup, ENEMY_UNITNAME) == 0)
	{
		bool checkTT = false;
		std::list<RelationInfo*>::iterator it = m_pks.begin();//add by tuanln kiem tra ton tai duy nhat playername trong list
		for (; it != m_pks.end(); it++)
		{
			if (strcmp(m_szName, (*it)->m_szName) == 0)
			{
				checkTT = true;
				break;
			}
		}

		if(checkTT == false)
		{
			m_pks.push_back(inf);
		}
		if (m_KuiFriendList != NULL)
			m_KuiFriendList->InitPage(3);
	}
}

void AddFriend(UINT m_dwID, int m_nPlayerIdx, char* m_szName)
{
	/*FriendInfo* inf = new FriendInfo();
	inf->m_dwID = m_dwID;
	inf->m_nPlayerIdx = m_nPlayerIdx;
	strcpy(inf->m_szName, m_szName);

	m_friends.push_back(inf);

	if (m_KuiFriendList != NULL)
	{
		m_KuiFriendList->InitPage(1);
	}*/

	RelationInfo* inf = new RelationInfo();
	strcpy(inf->m_szName, m_szName);
	inf->State = 1;

	bool checkTT = false;
	std::list<RelationInfo*>::iterator it = m_brothers.begin();//add by tuanln kiem tra ton tai duy nhat playername trong list
	for (; it != m_brothers.end(); it++)
	{
		if (strcmp(m_szName, (*it)->m_szName) == 0)
		{
			checkTT = true;
			break;
		}
	}

	if(checkTT == false)
	{
		m_brothers.push_back(inf);
	}

	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(2);
}

void AddBlackList(char* m_szName)
{
	RelationInfo* inf = new RelationInfo();
	strcpy(inf->m_szName, m_szName);
	inf->State = 1;

	m_blackList.push_back(inf);
	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(5);
}

void EraseFriend(char* m_szName)
{
	std::list<RelationInfo*>::iterator it = m_brothers.begin();
	for (; it != m_brothers.end(); it++)
	{
		if (strcmp(m_szName, (*it)->m_szName) == 0)
		{
			m_brothers.erase(it);
			break;
		}
	}

	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(2);

	it = m_pks.begin();
	for (; it != m_pks.end(); it++)
	{
		if (strcmp(m_szName, (*it)->m_szName) == 0)
		{
			m_pks.erase(it);
			break;
		}
	}

	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(3);

	it = m_blackList.begin();
	for (; it != m_blackList.end(); it++)
	{
		if (strcmp(m_szName, (*it)->m_szName) == 0)
		{
			m_pks.erase(it);
			break;
		}
	}

	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(5);
}
void SyncState(char* m_szName, BYTE m_szState)
{
	std::list<RelationInfo*>::iterator it = m_brothers.begin();
	for (; it != m_brothers.end(); it++)
	{
		if (strcmp(m_szName, (*it)->m_szName) == 0)
		{
			(*it)->State = m_szState;
			break;
		}
	}

	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(2);

	it = m_pks.begin();
	for (; it != m_pks.end(); it++)
	{
		if (strcmp(m_szName, (*it)->m_szName) == 0)
		{
			(*it)->State = m_szState;
			break;
		}
	}

	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(3);

	it = m_blackList.begin();
	for (; it != m_blackList.end(); it++)
	{
		if (strcmp(m_szName, (*it)->m_szName) == 0)
		{
			(*it)->State = m_szState;
			break;
		}
	}

	if (m_KuiFriendList != NULL)
		m_KuiFriendList->InitPage(5);
}

KuiFriendListVN::KuiFriendListVN()
{
	__isCanMove = false;
	m_bScrolling = false;
	isOpen = false;
	__nSelIndex = -1;
}

KuiFriendListVN::~KuiFriendListVN()
{
	isOpen = false;
}
//创建确定弹出框
KuiFriendListVN* KuiFriendListVN::create(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_KuiFriendList = KuiFriendListVN::create();

	if (!m_KuiFriendList)
		return NULL;

	//popLayer->setTitle(title);
	m_KuiFriendList->addDialogData();
	//设置按钮
	m_KuiFriendList->setcoloseButton(callbackListener, callfun);
	m_KuiFriendList->isOpen = true;

	size_t asksize = sizeof(ASK_SYNCFRIENDLIST);
	size_t pckgsize = sizeof(tagExtendProtoHeader) + asksize;

	tagExtendProtoHeader* pExHeader = (tagExtendProtoHeader*)new char[pckgsize];
	pExHeader->ProtocolType = c2s_extendfriend;
	pExHeader->wLength = pckgsize - 1;

	ASK_SYNCFRIENDLIST* pCccCmd = (ASK_SYNCFRIENDLIST*)(pExHeader + 1);
	pCccCmd->ProtocolFamily = pf_friend;
	pCccCmd->ProtocolID = friend_c2s_asksyncfriendlist;
	pCccCmd->pckgid = -1;
	pCccCmd->full = true;

	g_pCoreShell->SendNewDataToServer(pExHeader, pckgsize);

	m_brothers.clear();
	m_pks.clear();

	return m_KuiFriendList;
}

//初始化
bool KuiFriendListVN::init()
{
	if (!CCLayer::init())
	{
		return false;
	}
	this->setTouchEnabled(true);
	this->scheduleUpdate();
	this->setTouchMode(kCCTouchesOneByOne);


	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	CCLayerColor* colorLayer = CCLayerColor::create();
	colorLayer->setPosition(ccp(0, 0));
	this->addChild(colorLayer);

	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));
	t_sprintf(nSprName, "\\ui\\friend\\friendBg.spr");
	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);
	if (bgCur == NULL)
		return false;
	CCSprite* spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(winSize.width - 240, winSize.height / 2 + 20));
    spriteBox->setScale(1.3);
	this->addChild(spriteBox);

	
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	return true;
}

void KuiFriendListVN::addDialogData()
{
	Layer* m_pMainUiLayer = Layer::create();
	ParentNode_ItemEx->addChild(m_pMainUiLayer);

	pmainListView = ListView::create();
	pmainListView->setDirection(SCROLLVIEW_DIR_VERTICAL);
	pmainListView->setTouchEnabled(true);
	pmainListView->setBounceEnabled(true);
	pmainListView->setBackGroundImage("ui/btn_sel.png");
	pmainListView->setBackGroundImageScale9Enabled(true);
	pmainListView->setBackGroundImageOpacity(0);
	pmainListView->setSize(CCSizeMake(124, 267));
	pmainListView->setPosition(ccp(3, 27));
	pmainListView->addEventListenerListView(this, listvieweventselector(KuiFriendListVN::selectedMainListItemEvent));
	m_pMainUiLayer->addChild(pmainListView);
	pmainListView->setGravity(LISTVIEW_GRAVITY_CENTER_HORIZONTAL);

	section = 2;
	LoadPage();
}
void KuiFriendListVN::LoadPage()
{
	m_IndexData.Clear();
	pmainListView->removeAllItems();
	int i = 0;
	switch (section)
	{
	/*case 1:
	{
		std::list<FriendInfo*>::iterator it = m_friends.begin();
		for (; it != m_friends.end(); it++)
		{
			AddCustomItem(i, (*it)->m_szName);
			i++;
		}
		break;
	}*/
	case 2:
	{
		std::list<RelationInfo*>::iterator it = m_brothers.begin();
		for (; it != m_brothers.end(); it++)
		{
			AddCustomItem(i, (*it)->m_szName, (*it)->State);
			i++;
		}
		break;
	}
	case 3:
	{
		std::list<RelationInfo*>::iterator it = m_pks.begin();
		for (; it != m_pks.end(); it++)
		{
			AddCustomItem(i, (*it)->m_szName, (*it)->State);
			i++;
		}
		break;
	}
	case 5:
	{
		std::list<RelationInfo*>::iterator it = m_blackList.begin();
		for (; it != m_blackList.end(); it++)
		{
			AddCustomItem(i, (*it)->m_szName, (*it)->State);
			i++;
		}
	}
	default:
		break;
	}

}
void KuiFriendListVN::AddCustomItem(int index, char* m_Name, BYTE state)
{
	CCSize anchorParent = CCSize(114, 16);

	ccColor3B textColor;

	if(state)
		textColor = Color3B::WHITE;
	else
		textColor = ccc3(150, 150, 150);

	KFriendIndexNode SelNode;
	t_sprintf(SelNode.name, translate(m_Name).c_str()); //fix by tuanln viet hoa hao huu cuu nhan blacklist

	m_IndexData.AddItem(SelNode);

	KFriendIndexNode* temp = m_IndexData.GetItem(index);

	Button* custom_button = Button::create();
	custom_button->setName("TextButton");
	custom_button->setTouchEnabled(true);
	custom_button->loadTextures("ui/textbg_1.png", "ui/state/life_pk.png", "ui/textbg_1.png");
	custom_button->setOpacity(20);
	custom_button->setScale9Enabled(true);
	custom_button->setSize(anchorParent);

	Layout* custom_item = Layout::create();
	custom_item->setSize(anchorParent);
	custom_button->setPosition(ccp(anchorParent.width / 2, anchorParent.height / 2));
	custom_item->addChild(custom_button);
	pmainListView->pushBackCustomItem(custom_item);
	custom_button->setTag(index + 1);
	custom_button->setTagbyKey("-1");//是父节点
	custom_button->setUserData(temp);
	//pmainListView->insertCustomItem(custom_item,SelNode->nIndex+1);
	custom_button->setTitleFontName(_language_FontPath);
	custom_button->setTitleFontSize(14);
	custom_button->setTitleText(SelNode.name);
	custom_button->setTitleColor(textColor);
}
void KuiFriendListVN::mianUpCallback(CCObject* pSender)
{
	if (page > 0)
	{
		page--;
		LoadPage();
	}
}

void KuiFriendListVN::mianDownCallback(CCObject* pSender)
{
	if (page + 1 < numbers)
	{
		page++;
		LoadPage();
	}
}

void KuiFriendListVN::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128];
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D* bgCur = NULL;
	SPRFRAMSINFO nSprInfo;

	CCMenuItemSprite* itemBlackList = NULL;
	t_sprintf(nSprName, "%s", "\\ui\\friend\\btn_soden.spr");
	g_StrLower(nSprName);

	CCTexture2D* pBlackList = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pBlackList)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemBlackList = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiFriendListVN::buttonCallBackFunc));
		itemBlackList->setPosition(ccp(0, m_size.height - 91));
		itemBlackList->setTag(5);
	}

	CCMenuItemSprite* itemDelete = NULL;
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_del_1.spr");
	g_StrLower(nSprName);

	CCTexture2D* pDelete = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pDelete)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemDelete = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiFriendListVN::buttonCallBackFunc));
		itemDelete->setPosition(ccp(-35, 1));
		itemDelete->setTag(6);
	}

	CCMenuItemSprite* itemClose = NULL;
	t_sprintf(nSprName, "%s", "\\ui\\common\\btn_close_2.spr");
	g_StrLower(nSprName);

	CCTexture2D* pClose = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pClose)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		itemClose = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			pSelectedTexture, this, menu_selector(KuiFriendListVN::buttonCallBackFunc));
		itemClose->setPosition(ccp(+35, 1));
		itemClose->setTag(8);
	}

	CCMenuItemImage* pItemHH = NULL;
	t_sprintf(nSprName, "%s", "\\ui\\friend\\btn_haohuu.spr");
	g_StrLower(nSprName);
	CCTexture2D* pHHTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pHHTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pItemHH = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiFriendListVN::buttonCallBackFunc));
		pItemHH->setPosition(ccp(0, m_size.height - 49));
		pItemHH->setTag(2); //1
	}


	CCMenuItemImage* pItemCN = NULL;
	t_sprintf(nSprName, "%s", "\\ui\\friend\\btn_cuunhan.spr");
	g_StrLower(nSprName);
	CCTexture2D* pCNTexture = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pCNTexture)
	{
		char nSprFilePath[64] = { 0 };
		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		CCTexture2D* pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		CCTexture2D* pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);

		pItemCN = CCMenuItemImage::createWithTexture(
			pNormalTexture,
			pSelectedTexture,
			NULL, this, menu_selector(KuiFriendListVN::buttonCallBackFunc));
		pItemCN->setPosition(ccp(0, m_size.height - 70));
		pItemCN->setTag(3);
	}

	CCMenu* menu = CCMenu::create(pItemHH, pItemCN, itemBlackList, itemDelete, itemClose, NULL);
	menu->setPosition(ccp(m_size.width / 2, 12));
	ParentNode_ItemEx->addChild(menu);
}


void KuiFriendListVN::buttonCallBackFunc(CCObject* pSender)
{
	CCMenuItemImage* button = (CCMenuItemImage*)pSender;
	switch (button->getTag())
	{
	case 1://hh
		section = 1;
		LoadPage();
		break;

	case 2://tn
		section = 2;
		LoadPage();
		break;

	case 3://cn
		section = 3;
		LoadPage();
		break;

	case 4://kh
		break;

	case 5://blacklist
		section = 5;
		LoadPage();
		break;

	case 6://delete
	{
		g_pCoreShell->OperationRequest(GOI_CHAT_FRIEND_DELETE, (unsigned long)mName, 0);
	}
	break;

	case 7://search
		break;

	case 8://close
	{
		CCNode* node = NULL;
		if (pSender)
			node = dynamic_cast<CCNode*>(pSender);

		if (m_callfun && m_callbackListener)
			(m_callbackListener->*m_callfun)(node);
		this->removeFromParentAndCleanup(true);
	}
	break;
	}
}

void KuiFriendListVN::selectedMainListItemEvent(CCObject* pSender, ListViewEventType type, Touch* touch)
{
	char msg[64];
	switch (type)
	{
	case LISTVIEW_ONSELECTEDITEM_START:
	{
		ListView* listViewEx = static_cast<ListView*>(pSender);
		if (listViewEx)
		{
			__nSelIndex = listViewEx->getCurSelectedIndex();

			Widget* item = listViewEx->getItem(__nSelIndex);
			if (item)
			{
				Button* button = static_cast<Button*>(item->getChildByName("TextButton"));
				if (button)
				{
					KFriendIndexNode* nCurData = (KFriendIndexNode*)button->getUserData();
					if (nCurData)
					{
						char mSec[64];
						t_sprintf(mSec, "/%s: ", nCurData->name);//fix by tuanln ban vao ten nhan vat hao huu de dat
						g_GameWorld->setchatInputText(mSec);
						button->setCustomState(true);
						strcpy(mName, nCurData->name);
					}
				}
			}
		}
		break;
	}
	}
}

CCRect KuiFriendListVN::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition();
	//visibleSize
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2;
	rc.origin.y = m_origin.y - m_size.height / 2;

	return rc;
}

void KuiFriendListVN::onTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;
}

void KuiFriendListVN::onTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff = ccpSub(point, m_lastPoint);
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(), diff));
	m_origin = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}


//触摸函数ccTouchBegan，返回true
bool KuiFriendListVN::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, ParentNode_ItemEx->getContentSize().width, ParentNode_ItemEx->getContentSize().height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;

	CCPoint location = pTouch->getLocation();
	CCRect c = getRect(ParentNode_ItemEx, 0);
	if (c.containsPoint(location))
		return true;
	return false;
}

void KuiFriendListVN::update(float delta)
{

}

void KuiFriendListVN::InitPage(BYTE sec)
{
	if (sec != section)
		return;

	/*page = 0;
	switch (section)
	{
	case 1:
		numbers = (m_friends.size() + 9) / 10;
		break;

	case 2:
		numbers = (m_brothers.size() + 9) / 10;
		break;

	case 3:
		numbers = (m_pks.size() + 9) / 10;
		break;
	}*/

	LoadPage();
}
