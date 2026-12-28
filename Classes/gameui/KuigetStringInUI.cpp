#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuigetStringInUI.h"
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

KuigetStringInUI::KuigetStringInUI()
{
	isOpen = false;
	ptitleLabel       = NULL;
	pMoneyEditBox     = NULL;
	ZeroMemory(strCallBackfun,sizeof(strCallBackfun));
	ZeroMemory(strErrorfun,sizeof(strErrorfun));
	minMsgLen =1;
	maxMsgLen =256;
	m_StartPos.x=0;
	m_StartPos.y=0;
	inPutKind   =0;
}

KuigetStringInUI::~KuigetStringInUI()
{
	isOpen = false;
}

//创建确定弹出框
KuigetStringInUI * KuigetStringInUI::create(char* pszTitle,int nMinLen, int nMaxLen,const char* pszCallback,const char* pszError,int bNum,CCObject * callbackListener,SEL_CallFuncN callfun,int outKind)
{
	
	KuigetStringInUI * popLayer = KuigetStringInUI::create();
	//popLayer->setTitle(title);
	popLayer->inPutKind =bNum;
	popLayer->minMsgLen =nMinLen;
	popLayer->maxMsgLen =nMaxLen;
	popLayer->outPutKind=outKind;
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	if (!outKind)
	{
		t_sprintf(popLayer->strCallBackfun, "%s", pszCallback);
		t_sprintf(popLayer->strErrorfun, "%s", pszError);
	}
	popLayer->addDialogData(pszTitle);
	
	return popLayer;
}

//初始化
bool KuigetStringInUI::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName,"%s","\\spr\\Ui3\\特殊对话条\\输入文字条2.spr");
	t_sprintf(nSprName,"%s","\\spr\\ui3\\UiGetStrings\\UiGetStrings.spr");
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
	spriteBox->setPosition(ccp(winSize.width/2, winSize.height/2 + 100));
	this->addChild(spriteBox);
	
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne);    //禁止多点触摸
	return true;
}

void KuigetStringInUI::addDialogData(char* pszTitle)
{
	if  (!g_pCoreShell) return;

	//Left=24
	//Top=72
	m_StartPos.x =24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =72;//+ITEM_CELL_SIZE/2;

    ptitleLabel = Label::create(translate(pszTitle).c_str(), _language_FontPath, 14);//Arial
	ptitleLabel->setAnchorPoint(ccp(0.5, 0));
	ptitleLabel->setTextColor(Color4B::WHITE);
	ptitleLabel->enableOutline(Color4B::BLACK, 1);
	ptitleLabel->setPosition(ccp(m_size.width/2, m_size.height - 30));
	ParentNode_ItemEx->addChild(ptitleLabel,1);

	pMoneyEditBox = ui::EditBox::create(CCSize(ParentNode_ItemEx->getContentSize().width, 50), ui::Scale9Sprite::create()); //"ui/statelife.png"
	const ccColor3B nfcolor = { 255,255,255 };
	if (pMoneyEditBox)
	{
		pMoneyEditBox->setFontName(_language_FontPath.c_str());
		pMoneyEditBox->setFontColor(nfcolor);
		pMoneyEditBox->setFontSize(30);
		pMoneyEditBox->setMaxLength(maxMsgLen);
		pMoneyEditBox->setPosition(ccp(m_size.width/2, 120));
		if (inPutKind<=1)
		   pMoneyEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		else
		   pMoneyEditBox->setInputMode(ui::EditBox::InputMode::ANY);

		pMoneyEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);

		/*Layout *custom_item = Layout::create();
		custom_item->setSize(CCSize(112,24));
		custom_item->addChild(pMoneyEditBox);
		*/
		ParentNode_ItemEx->addChild(pMoneyEditBox);
	}

	////创建一个动作 改变精灵颜色
	//red = CCTintBy::create(0.2,0,-255,-255);//持续时间+颜色 
	//red->retain();

}


//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuigetStringInUI::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\特殊对话条\\输入文字条－确定.spr"); //fix by tuanln
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\btn\\okay_btn.png");
    //t_sprintf(nSprName, "%s", "\\ui\\task\\btn_confirm_small.spr");

	
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	CCPoint nStartPos;
	nStartPos.x = m_size.width/2+20;
	nStartPos.y = m_size.height/2;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	
	CCMenuItemImage * okConfirm =NULL;
	CCMenuItemImage * okConfirm1 =NULL;
	CCMenuItemImage * closeConfirm =NULL;
	
 
	t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiGetStrings\\xacnhan.spr");
	g_StrLower(nSprName);
	CCTexture2D* pItemsOk = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pItemsOk)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		pNormalTexture = pItemsOk;
		pSelectedTexture = pItemsOk;
		pDisabledTexture = pItemsOk;

		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				
				
			if (outPutKind ==1)
			  okConfirm = CCMenuItemImage::createWithTexture(pNormalTexture, pSelectedTexture, pDisabledTexture, this, menu_selector(KuigetStringInUI::_getstringgCallBackFunc));
			else if (outPutKind ==2)
			  okConfirm = CCMenuItemImage::createWithTexture(pNormalTexture, pSelectedTexture, pDisabledTexture, this, menu_selector(KuigetStringInUI::getStringNew));
			else
			  okConfirm = CCMenuItemImage::createWithTexture(pNormalTexture, pSelectedTexture, pDisabledTexture, this, menu_selector(KuigetStringInUI::getstringgCallBackFunc));
				
			okConfirm->setPosition(ccp(-70,18));  
				
	}  
	
	//关闭
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\特殊对话条\\输入文字条－取消.spr");
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\btn\\close_btn.png");
	t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\UiGetStrings\\huybo.spr"); 
	g_StrLower(nSprName);
	CCTexture2D* pItemsClose = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
	if (pItemsClose)
	{
		CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
		char nSprFilePath[64] = { 0 };

		pNormalTexture = pItemsClose;
		pSelectedTexture = pItemsClose;
		pDisabledTexture = pItemsClose; 

		DWORD nFielpahtdwid = g_FileName2Id(nSprName);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
		pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
		t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
		pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				
		closeConfirm = CCMenuItemImage::createWithTexture(pNormalTexture, pDisabledTexture, pSelectedTexture, this, menu_selector(KuigetStringInUI::buttonCallBackFunc));
		closeConfirm->setPosition(ccp(70,18)); 
	}




	if (inPutKind == 4)
	{	

		t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiGetStrings\\tienxu.spr"); 
		g_StrLower(nSprName);
		CCTexture2D* pItemsOk2 = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pItemsOk2)
		{
			CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
			char nSprFilePath[64] = { 0 };

				pNormalTexture = pItemsOk2;
				pSelectedTexture = pItemsOk2;
				pDisabledTexture = pItemsOk2;

				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				
				
				okConfirm1 = CCMenuItemImage::createWithTexture(pNormalTexture, pDisabledTexture, pSelectedTexture, this, menu_selector(KuigetStringInUI::getStringNew));
				okConfirm1->setPosition(ccp(-100,18));
				okConfirm1->setTag(1);
		}

		t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiGetStrings\\tienvan.spr"); 
		g_StrLower(nSprName);
		CCTexture2D* pItemsOk1 = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pItemsOk1)
		{
			CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
			char nSprFilePath[64] = { 0 };

				pNormalTexture = pItemsOk1;
				pSelectedTexture = pItemsOk1;
				pDisabledTexture = pItemsOk1;

				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				
				CCSprite* newNormalSprite = CCSprite::createWithTexture(pNormalTexture);
				CCSprite* newSelectedSprite = CCSprite::createWithTexture(pSelectedTexture);
				CCSprite* newDisabledSprite = CCSprite::createWithTexture(pDisabledTexture);

				// Đặt lại hình ảnh
				okConfirm->setNormalImage(newNormalSprite);
				okConfirm->setSelectedImage(newSelectedSprite);
				okConfirm->setDisabledImage(newDisabledSprite);
				
				okConfirm->setTag(0);
				okConfirm->setPosition(ccp(0,18));
		}
		
		t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiGetStrings\\huybotype2.spr"); 
		g_StrLower(nSprName);
		CCTexture2D* pItemsClose1 = _getinidata.findinidata_new(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams);
		if (pItemsClose1)
		{
			CCTexture2D* pNormalTexture, * pSelectedTexture, * pDisabledTexture;
			char nSprFilePath[64] = { 0 };

				pNormalTexture = pItemsClose1;
				pSelectedTexture = pItemsClose1;
				pDisabledTexture = pItemsClose1;

				DWORD nFielpahtdwid = g_FileName2Id(nSprName);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 0);
				pNormalTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				pSelectedTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				t_sprintf(nSprFilePath, "%u-%d", nFielpahtdwid, 1);
				pDisabledTexture = CCTextureCache::sharedTextureCache()->isFileExist(nSprFilePath);
				
				CCSprite* newNormalSprite = CCSprite::createWithTexture(pNormalTexture);
				CCSprite* newSelectedSprite = CCSprite::createWithTexture(pSelectedTexture);
				CCSprite* newDisabledSprite = CCSprite::createWithTexture(pDisabledTexture);

				// Đặt lại hình ảnh
				closeConfirm->setNormalImage(newNormalSprite);
				closeConfirm->setSelectedImage(newSelectedSprite);
				closeConfirm->setDisabledImage(newDisabledSprite);
				closeConfirm->setPosition(ccp(100,18));
		}
		
		
	}
	

	if (inPutKind == 4)
	{
		CCMenu * menu = CCMenu::create(okConfirm,okConfirm1,closeConfirm,NULL);
		menu->setPosition(ccp(m_size.width/2,3));  //菜单位置设置为弹出框左下	
		ParentNode_ItemEx->addChild(menu,1);         //加到父层里
	}
	else
	{
		CCMenu * menu = CCMenu::create(okConfirm,closeConfirm,NULL);
		menu->setPosition(ccp(m_size.width/2,3));  //菜单位置设置为弹出框左下	
		ParentNode_ItemEx->addChild(menu,1);         //加到父层里
	}
}

void KuigetStringInUI::_getstringgCallBackFunc(CCObject * pSender)
{
	char str[128] = { 0 };
    CCLOG("KuigetStringInUI.cpp 237");
	std::string strText;
	if (pMoneyEditBox)
	{
		strText = pMoneyEditBox->getText();
		if (strText.length()>maxMsgLen || strText.length()< minMsgLen)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_GET_STRING_INVALID_MIN"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		}
	}
	else
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	//开始检测字符的合法性
	std::string strcheck ="1";
	strcheck += strText;
	//std::string strcheck = G2U(strcheck_.c_str());
	int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0;
	for (int i = 0; i < strcheck.length(); i++)
	{
		if (isdigit((unsigned char)strcheck[i]))           //是否为十进制数字
			count++;
		else if (isspace((unsigned char)strcheck[i]))//空格
			++spaceNum;
		else if (isupper((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper  
			++letter;
		else if (islower((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
			++xiaoxie;
		//else if ((unsigned char)strcheck[i] > 0x80) //中文
		else if(strcheck[i]&0x80)//if(strcheck[0]>=0x80)
			++chineseNum;    //中文
		else//其他得 特殊符号
			++other;
	}

	if (inPutKind==1)
	{//数字
		if (spaceNum>0 || xiaoxie>0|| chineseNum >0 || other>0 || letter>0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Input_Invalid_Number"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		} 
	}
	else if (inPutKind>=2)
	{//字符串
		if (spaceNum>0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_GET_STRING_INVALID_STRING"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		} 
	}
	//开始返回
	CCNode * node =	NULL;

	if (pSender)
	{
		node = dynamic_cast<CCNode *>(pSender);
		node->setTagbyKey(strText);//设置tag，在调用层可以获取到
	}

	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}
	//this->removeFromParent();
	this->removeFromParent();

}



void KuigetStringInUI::getStringNew(CCObject * pSender)
{
	char str[128] = { 0 };
	std::string strText;
	if (pMoneyEditBox)
	{
		strText = pMoneyEditBox->getText();
		if (strText.length()>maxMsgLen || strText.length()< minMsgLen)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_GET_STRING_INVALID_MIN"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		}
	}
	else
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	//开始检测字符的合法性
	std::string strcheck ="1";
	strcheck += strText;
	//std::string strcheck = G2U(strcheck_.c_str());
	int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0;
	for (int i = 0; i < strcheck.length(); i++)
	{
		if (isdigit((unsigned char)strcheck[i]))           		//so thap phan
			count++;
		//else if (isspace((unsigned char)strcheck[i]))			//dau cach
		//	++spaceNum;
		else if (isupper((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper  
			++letter;
		else if (islower((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
			++xiaoxie;
		//else if ((unsigned char)strcheck[i] > 0x80) //中文
		else if(strcheck[i]&0x80)//if(strcheck[0]>=0x80)
			++chineseNum;    //中文
		else//其他得 特殊符号
			++other;
	}

	if (inPutKind==1 || inPutKind==4)
	{//数字
		if (spaceNum>0 || xiaoxie>0|| chineseNum >0 || other>0 || letter>0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Input_Invalid_Number"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		} 
	}
/*	else if (inPutKind>=2)
	{//字符串
		if (spaceNum>0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_GET_STRING_INVALID_STRING"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		} 
	}*/
	//开始返回
	CCNode * node =	NULL;
	if (pSender)
	{

		node = dynamic_cast<CCNode *>(pSender);
		if (inPutKind==4)
		{
			auto tagStr = cocos2d::String::create(strText);
			node->setUserObject(tagStr);
		}
		else
			node->setTagbyKey(strText);//设置tag，在调用层可以获取到
	}

	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}
	//this->removeFromParent();
	this->removeFromParent();

}




void KuigetStringInUI::getstringgCallBackFunc(CCObject * pSender)
{
	char str[128] = { 0 };
    CCLOG("KuigetStringInUI.cpp 319");
	std::string strText;
	if (pMoneyEditBox)
	{
		strText = pMoneyEditBox->getText();
		if (strText.length()>maxMsgLen || strText.length()< minMsgLen)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_GET_STRING_INVALID_MIN"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		}
	}
	else
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_ERROR"].c_str()).c_str());
		ccMessageBox_new(str);
		return;
	}
	//开始检测字符的合法性
	std::string strcheck ="1";
	strcheck +=strText;
	//std::string strcheck = strcheck_;
	int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0;
	for (int i = 0; i < strcheck.length(); i++)
	{
		if (isdigit((unsigned char)strcheck[i]))           //是否为十进制数字
			count++;
		else if (isspace((unsigned char)strcheck[i]))//空格
			++spaceNum;
		else if (isupper((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 1)//大写 isupper  
			++letter;
		else if (islower((unsigned char)strcheck[i]))
			//else if (isalpha((unsigned char)strcheck[i]) == 2)//小写 islower
			++xiaoxie;
		//else if ((unsigned char)strcheck[i] > 0x80) //中文
		else if(strcheck[i]&0x80)//if(strcheck[0]>=0x80)
			++chineseNum;    //中文
		else//其他得 特殊符号
			++other;
	}

	PLAYER_STRINGUI pSRING;
	t_sprintf(pSRING.m_SCallback,"%s",strCallBackfun);
	t_sprintf(pSRING.m_SError,"%s",strErrorfun);
	pSRING.m_nNum=inPutKind;
	char nContent[125]={0};
	if (inPutKind==1)
	{//数字
		if (spaceNum>0 || xiaoxie>0|| chineseNum >0 || other>0 || letter>0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["Input_Invalid_Number"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		} 

		t_sprintf(pSRING.m_Content,"%s",strText.c_str());
	}
	else if (inPutKind>=2)
	{//字符串
		if (spaceNum>0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_GET_STRING_INVALID_STRING"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		} 
		t_sprintf(pSRING.m_Content,"%s",strText.c_str());
	}
	else
	{
		buttonCallBackFunc(NULL);
		return;
	}

	if (g_pCoreShell)
	   g_pCoreShell->OperationRequest(GOI_STRINGBOX,(unsigned long)&pSRING, pSRING.m_nNum);
	
	buttonCallBackFunc(NULL);
}
//执行上层对象的回调函数，关闭弹出框
void KuigetStringInUI::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node =	NULL;

	if (pSender)
	{
		CCNode * node = dynamic_cast<CCNode *>(pSender);
		node->setTag(3000);//设置tag，在调用层可以获取到
	}

	if (m_callfun &&  m_callbackListener)
	{
		//执行调用层回调函数，传递参数CCNode
		(m_callbackListener->*m_callfun)(node);
	}
	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void KuigetStringInUI::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}

CCRect KuigetStringInUI::getRect(CCNode* pNode,int i)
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
bool KuigetStringInUI::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	return true;
	//CCSetIterator it = pTouch->begin();
	//CCTouch* touch = (CCTouch*)(*it);
	//containsPoint(convertTouchToNodeSpaceAR(touch))
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	return true;
}

void KuigetStringInUI::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuigetStringInUI::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}


void KuigetStringInUI::editBoxEditingDidBegin(cocos2d::ui::EditBox* editBox)
{
	//CCLog("editBox %p DidBegin !", editBox);
}

void KuigetStringInUI::editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox)
{
	//CCLog("editBox %p DidEnd !", editBox);
}

void KuigetStringInUI::editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text)
{
	//CCLog("editBox %p TextChanged, text: %s ", editBox, text.c_str());
}

void KuigetStringInUI::editBoxReturn(ui::EditBox* editBox)
{
	//CCLog("editBox %p was returned !",editBox);

	/*if (m_pEditName == editBox)
	{
		m_pTTFShowEditReturn->setString("Name EditBox return !");
	}
	else if (m_pEditPassword == editBox)
	{
		m_pTTFShowEditReturn->setString("Password EditBox return !"); 
	}
	else if (m_pEditEmail == editBox)
	{
		m_pTTFShowEditReturn->setString("Email EditBox return !");
	}*/
}
