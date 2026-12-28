#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuigetMoney.h"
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
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuigetMoney::KuigetMoney()
{
	isOpen = false;
	pMoneyEditBox     = NULL;
	m_StartPos.x=0;
	m_StartPos.y=0;
	nKind = 0;
	seveMoney = 0;
}

KuigetMoney::~KuigetMoney()
{
	isOpen = false;
	nKind = 0;
}

//创建确定弹出框
KuigetMoney * KuigetMoney::create(int nMoney,int nMaxMoney,int nKind,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	KuigetMoney * popLayer = KuigetMoney::create();

	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	popLayer->nKind = nKind;
	return popLayer;
}

//初始化
bool KuigetMoney::init()
{
	if ( !CCLayer::init() ){
		return false;
	}

	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s","\\Spr\\Ui3\\特殊对话条\\输入文字条2.spr");//t_sprintf(nSprName, "%s","\\Spr\\Ui3\\特殊对话条\\取钱条.spr"); //fix by tuanln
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
	spriteBox->setPosition(ccp(winSize.width/2,winSize.height/2));
	this->addChild(spriteBox);
	
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	//this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuigetMoney::addDialogData()
{
	if  (!g_pCoreShell) return;

	m_StartPos.x =24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y =72;//+ITEM_CELL_SIZE/2;

	ui::Scale9Sprite *pBg = ui::Scale9Sprite::create(); 
	pMoneyEditBox = ui::EditBox::create(CCSize(112,24),pBg);
	const ccColor3B nfcolor ={255,255,255};
	if (pMoneyEditBox)
	{
		//pEditBox->setContentSize()
		//pMoneyEditBox->setText("your money");
		pMoneyEditBox->setFontName(_language_FontPath.c_str());
		pMoneyEditBox->setPlaceHolder(translate(strCoreInfo["InputMoney"].c_str()).c_str());//("input money");//fix by tuanln
		pMoneyEditBox->setFontColor(nfcolor);
		pMoneyEditBox->setFontSize(14);//fix by tuanln mac dinh 24
		pMoneyEditBox->setMaxLength(9);
		pMoneyEditBox->setPosition(ccp(57,50));
		pMoneyEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		pMoneyEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		//pMoneyEditBox->setDelegate(this);
		//pMoneyEditBox->setDefaultTouchPriority(-128);
		ParentNode_ItemEx->addChild(pMoneyEditBox,1,500);
	}

}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuigetMoney::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;
    CCLOG("GET MONEY 124");
	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\btn\\okay_btn.png");//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\特殊对话条\\输入文字条－确定.spr"); //fix by tuanln button rut tien
    t_sprintf(nSprName, "%s", "\\ui\\task\\btn_confirm_small.spr");
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	CCPoint nStartPos;
	nStartPos.x = m_size.width/2+20;
	nStartPos.y = m_size.height/2;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	//bgCur = _getinidata.getpicPath(nSprName);//
    //bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
    bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (bgCur==NULL)
    {
        CCLOG("GET MONEY 140");
        return;
    }
		
	CCSprite * sprite_ok_btn_confirm_normal =  CCSprite::createWithTexture(bgCur);//CCSprite::create("close.png");//CCSprite::createWithSpriteFrame(f_tips_btn_confirm_normal);
	bgCur = _getinidata.getpicPath(nSprName);//bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_ok_btn_confirm_select =  CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * okConfirm = CCMenuItemSprite::create(sprite_ok_btn_confirm_normal, sprite_ok_btn_confirm_select, this, menu_selector(KuigetMoney::getmoneyCallBackFunc));
	okConfirm->setPosition(ccp(-28,11));
    okConfirm->setScale(0.9, 0.9);
	//关闭
	ZeroMemory(nSprName,sizeof(nSprName));
	//t_sprintf(nSprName, "%s", "\\Spr\\Ui3\\btn\\close_btn.png");//fix by tuanln
    t_sprintf(nSprName, "%s", "\\ui\\task\\btn_cancel_small.spr");
	g_StrLower(nSprName);
	//bgCur = _getinidata.getpicPath(nSprName);//bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
    bgCur = _getinidata.findinidata_new(nSprName,0,&m_nWidth,&m_nHeight,&nFrams);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.getpicPath(nSprName);//bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(KuigetMoney::buttonCallBackFunc));
	//closeConfirm->setPosition(ccp(28,11));
    closeConfirm->setPosition(ccp(32,11));
    closeConfirm->setScale(0.9, 0.9);

	CCPoint bgSpritePoint = ParentNode_ItemEx->getPosition();
	CCMenu * menu = CCMenu::create(okConfirm,closeConfirm,NULL);
	//menu->setPosition(ccp(bgSpritePoint.x-m_size.width/2,bgSpritePoint.y-m_size.height/2));//菜单位置设置为弹出框左下
	menu->setPosition(ccp(m_size.width/2,3));//菜单位置设置为弹出框左下
	ParentNode_ItemEx->addChild(menu);         //加到父层里
}

void KuigetMoney::getmoneyCallBackFunc(CCObject * pSender)
{
	char str[128] = { 0 };

	std::string nCurMoney="";
	if (pMoneyEditBox)
	{
		nCurMoney = pMoneyEditBox->getText();
		if (nCurMoney.length()>10 || nCurMoney.length()<= 0)
		{
			t_sprintf(str, "%s", translate(strCoreInfo["G_GET_MONEY_INVALID_MIN"].c_str()).c_str());
			ccMessageBox_new(str);
			return;
		}
		//开始检测字符的合法性
		std::string strcheck ="1";
		strcheck +=nCurMoney;
		int count = 0,spaceNum=0,chineseNum=0,other=0,letter=0,xiaoxie=0;

		//std::string strcheck = G2U(strcheck_.c_str());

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

		if (spaceNum>0 || chineseNum>0 || xiaoxie >0 || other>0 || letter>0)
		{ 	//system("pause");
			t_sprintf(str, "%s", translate(strCoreInfo["Input_Invalid_Number"].c_str()).c_str());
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
    //开始存取钱数据
	unsigned int nMoney=0;
	char nstrInfo[64];
	ZeroMemory(nstrInfo,sizeof(nstrInfo));
	t_sprintf(nstrInfo,"%s",nCurMoney.c_str());
	nMoney = g_Atoui(nstrInfo);
	if (nMoney > 0)
	{
		if (nKind)
		{//0 为取钱 获取储存箱的钱
			g_pCoreShell->OperationRequest(GOI_MONEY_INOUT_STORE_BOX,true,nMoney);
		}
		else
		{// 1 存钱
			g_pCoreShell->OperationRequest(GOI_MONEY_INOUT_STORE_BOX,false,nMoney);
		}
		buttonCallBackFunc(NULL);
	}
}
//执行上层对象的回调函数，关闭弹出框
void KuigetMoney::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node =NULL;
	if (pSender)
	   node = dynamic_cast<CCNode *>(pSender);
	//node->setTag(3000);//设置tag，在调用层可以获取到
	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);
	this->removeFromParent();
	//this->removeFromParent();
}

//关闭弹出框
void KuigetMoney::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
	//this->removeFromParent();
}

CCRect KuigetMoney::getRect(CCNode* pNode,int i)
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
bool KuigetMoney::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	return true;
}

void KuigetMoney::update(float delta)
{
}

void KuigetMoney::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}
