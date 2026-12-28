//有按钮的　ｔａｌｋ　对话框
//
#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "Kuiduan.h"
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
#include "../gameui/KuiItemdesc.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

Kuiduan::Kuiduan()
{
	isOpen          = false;
	colorLayer      = NULL;
	m_descPadIsOpen = false;

	m_nItemType     = 0;
	nBakChickTime   = 0;
	nXing           = 0;
	nLevel          = 0;
	isUpData        = false;

	xingEditBox     = NULL;
	levEditBox      = NULL;
	itemCountLabel  = NULL;
	itemMoneyLabel  = NULL;
	okDoLabel       = NULL;
}

Kuiduan::~Kuiduan()
{
	isOpen = false;
	colorLayer = NULL;
	nduanzhao.Clear();
}

//创建确定弹出框
Kuiduan * Kuiduan::create(int nType,CCObject * callbackListener,SEL_CallFuncN callfun)
{
	Kuiduan * popLayer = Kuiduan::create();
	popLayer->m_nItemType = nType;  //是执行脚本类型 kind  还是不执行脚本
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(callbackListener,callfun);
	popLayer->isOpen = true;
	return popLayer;
}


//初始化
bool Kuiduan::init()
{
	if ( !CCLayer::init() ){
		return false;
	}
	//添加模态背景
	winSize = CCDirector::sharedDirector()->getWinSize();

	char nSprName[128]={0};
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\密码相关\\修改密码.spr");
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
	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size   = contentSize;
	m_origin_bak=m_origin = spriteBox->getPosition();
	spriteBox->setPosition(ccp(origin.x+visibleSize.width/2-m_size.width,origin.y+visibleSize.height/2+m_size.height/2));

	this->addChild(spriteBox);
	
	ZeroMemory(nSprName,sizeof(nSprName));
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\主界面\\锻造\\覆盖底板.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return false;
	CCSprite * spriteBgImg = CCSprite::createWithTexture(bgCur);
	spriteBgImg->setAnchorPoint(ccp(0,0));
	spriteBgImg->setPosition(ccp(4,40));
	spriteBox->addChild(spriteBgImg);

	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne);   //禁止多点触摸
	return true;
}


void Kuiduan::addDialogData()
{
	if  (!g_pCoreShell) return;

	char str[128] = { 0 };

	if (!nduanzhao.Load("\\settings\\duanzhao.txt"))
	{
		t_sprintf(str, "%s", translate(strCoreInfo["G_TEXT_WRONG_VERSION"].c_str()).c_str());
		ccMessageBox_new(str,"",true);
		return;
	}
	char nItemTitle[64];
	if (m_nItemType==0)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Weapon_Forging"].c_str()).c_str());
	else if (m_nItemType==1)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_AmKhi_Forging"].c_str()).c_str());
	else if (m_nItemType==2)
	   t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Clothes_Forging"].c_str()).c_str());
	else if (m_nItemType==3)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Ring_Forging"].c_str()).c_str());
	else if (m_nItemType==4)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Necklace_Forging"].c_str()).c_str());
	else if (m_nItemType==5)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Boots_Forging"].c_str()).c_str());
	else if (m_nItemType==6)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Belt_Forging"].c_str()).c_str());
	else if (m_nItemType==7)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Head_Forging"].c_str()).c_str());
	else if (m_nItemType==8)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Cuff_Forging"].c_str()).c_str());
	else if (m_nItemType==9)
	    t_sprintf(nItemTitle, "%s", translate(strCoreInfo["Label_Pendant_Forging"].c_str()).c_str());

	LabelTTF *titleLabel = LabelTTF::create(nItemTitle,_language_FontPath,14);//Arial	;
	titleLabel->setAnchorPoint(ccp(0,0));
	titleLabel->setColor(Color3B::YELLOW);
	titleLabel->setPosition(ccp(m_size.width/2-titleLabel->getTextTextureSize().width/2,m_size.height-20));
	ParentNode_ItemEx->addChild(titleLabel,1);

	LabelTTF *hingLabel = LabelTTF::create(translate(strCoreInfo["Label_5_Elements"].c_str()).c_str(),_language_FontPath,12);//Arial	;
	hingLabel->setAnchorPoint(ccp(0,0));
	hingLabel->setColor(Color3B::YELLOW);
	hingLabel->setPosition(ccp(10,m_size.height-45));
	ParentNode_ItemEx->addChild(hingLabel,1);

	ui::Scale9Sprite *pBg;
	pBg = ui::Scale9Sprite::create("ui/editbg.png");
	//pBg->setColor(Color3B::GREEN);
	xingEditBox = ui::EditBox::create(CCSize(30,24),pBg);
	const ccColor3B nfcolor ={255,255,255};
	if (xingEditBox)
	{
		xingEditBox->setFontName(_language_FontPath.c_str());
		xingEditBox->setPlaceHolder("1");
		xingEditBox->setFontColor(Color3B::YELLOW);
		xingEditBox->setFontSize(16);
		xingEditBox->setMaxLength(2);
		xingEditBox->setPosition(ccp(hingLabel->getPosition().x+hingLabel->getContentSize().width+10,m_size.height-40));
		xingEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		xingEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		xingEditBox->setDelegate(this);
		ParentNode_ItemEx->addChild(xingEditBox);
	}

	LabelTTF *lveLabel = LabelTTF::create(translate(strCoreInfo["Label_Level"].c_str()).c_str(),_language_FontPath,12);//Arial	;
	lveLabel->setAnchorPoint(ccp(0,0));
	lveLabel->setColor(Color3B::YELLOW);
	lveLabel->setPosition(ccp(10,m_size.height-75));
	ParentNode_ItemEx->addChild(lveLabel,1);

	pBg = ui::Scale9Sprite::create("ui/editbg.png");
	levEditBox = ui::EditBox::create(CCSize(30,24),pBg);
	if (levEditBox)
	{
		levEditBox->setFontName(_language_FontPath.c_str());
		levEditBox->setPlaceHolder(translate("10").c_str());
		levEditBox->setFontColor(Color3B::YELLOW);
		levEditBox->setFontSize(16);
		levEditBox->setMaxLength(2);
		levEditBox->setPosition(ccp(lveLabel->getPosition().x+lveLabel->getContentSize().width+10,m_size.height-70));
		levEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
		levEditBox->setReturnType(ui::EditBox::KeyboardReturnType::DONE);
		levEditBox->setDelegate(this);
		ParentNode_ItemEx->addChild(levEditBox);
	}
}

void Kuiduan::setcoloseButton(CCObject * callbackListener,SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	char nSprName[128]={0};
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	ZeroMemory(nSprName,sizeof(nSprName));
	
	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\common\\关闭.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_close_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * closeConfirm = CCMenuItemSprite::create(sprite_close_normal, sprite_close_select, this, menu_selector(Kuiduan::buttonCallBackFunc));
	closeConfirm->setPosition(ccp(m_size.width-15,m_size.height-15));

	
	t_sprintf(nSprName, "%s", "\\spr\\Ui3\\签到\\物品框.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite *ItemBoxGg = CCSprite::createWithTexture(bgCur);
	ItemBoxGg->setAnchorPoint(ccp(0,0));
    ItemBoxGg->setPosition(ccp(m_size.width/2-bgCur->getContentSize().width/2,m_size.height/2+bgCur->getContentSize().height/2));
	ParentNode_ItemEx->addChild(ItemBoxGg);

	t_sprintf(nSprName, "%s", "\\spr\\item\\equip\\brokenequip.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite *ItemBox = CCSprite::createWithTexture(bgCur);
	//ItemBox->setAnchorPoint(ccp(0,0));
	ItemBox->setPosition(ccp(ItemBoxGg->getContentSize().width/2,ItemBoxGg->getContentSize().height/2));
	ItemBoxGg->addChild(ItemBox);

	itemCountLabel = LabelTTF::create("0",_language_FontPath,14);//Arial	;
	itemCountLabel->setAnchorPoint(ccp(0,0));
	//itemCountLabel->setColor(Color3B::YELLOW);
	itemCountLabel->setPosition(ccp(ItemBoxGg->getPosition().x+ItemBoxGg->getContentSize().width-itemCountLabel->getContentSize().width/2,ItemBoxGg->getPosition().y));
	ParentNode_ItemEx->addChild(itemCountLabel);


	LabelTTF *itemNameLabel = LabelTTF::create(translate(strCoreInfo["Label_Item_Broken"].c_str()).c_str(),_language_FontPath,12);//Arial	;
	itemNameLabel->setAnchorPoint(ccp(0,0));
	itemNameLabel->setColor(Color3B::YELLOW);
	itemNameLabel->setPosition(ccp(ItemBoxGg->getPosition().x+ItemBoxGg->getContentSize().width/2-itemNameLabel->getContentSize().width/2,ItemBoxGg->getPosition().y-20));
	ParentNode_ItemEx->addChild(itemNameLabel);

	t_sprintf(nSprName, "%s %d", translate(strCoreInfo["Label_Need_Money"].c_str()).c_str(), 0);

	itemMoneyLabel = LabelTTF::create(nSprName,_language_FontPath,12);//Arial	;
	itemMoneyLabel->setAnchorPoint(ccp(0,0));
	itemMoneyLabel->setColor(Color3B::YELLOW);
	itemMoneyLabel->setPosition(ccp(ItemBoxGg->getPosition().x+ItemBoxGg->getContentSize().width/2-itemMoneyLabel->getContentSize().width/2,ItemBoxGg->getPosition().y-40));
	ParentNode_ItemEx->addChild(itemMoneyLabel);

	t_sprintf(nSprName, "%s", "\\spr\\Ui4\\common\\大按钮二字.spr");
	g_StrLower(nSprName);
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_OK_normal =  CCSprite::createWithTexture(bgCur);
	bgCur = _getinidata.findinidata_one(nSprName,1,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur==NULL)
		return;
	CCSprite * sprite_OK_select = CCSprite::createWithTexture(bgCur);
	CCMenuItemSprite * OkConfirm = CCMenuItemSprite::create(sprite_OK_normal, sprite_OK_select, this, menu_selector(Kuiduan::okCallBackFunc));
	OkConfirm->setPosition(ccp(m_size.width/2,20));

	okDoLabel = LabelTTF::create(translate(strCoreInfo["Label_Forging"].c_str()).c_str(),_language_FontPath,16);//Arial	;
	//okDoLabel->setAnchorPoint(ccp(0,0));
	okDoLabel->setColor(Color3B::BLACK);
	okDoLabel->setPosition(ccp(sprite_OK_select->getContentSize().width/2,sprite_OK_select->getContentSize().height/2));
	OkConfirm->addChild(okDoLabel);

	CCMenu * menu = CCMenu::create(closeConfirm,OkConfirm,NULL);
	menu->setPosition(ccp(0,0));  //菜单位置设置为弹出框左下	
	ParentNode_ItemEx->addChild(menu);         //加到父层里
}

void Kuiduan::okCallBackFunc(CCObject * pSender)
{
	UiSoundPlay_Ui(UI_SI_OVER_OUTGAME_WND_BTN);

	KUiPlyerDuanZao nDz;
	ZeroMemory(&nDz,sizeof(nDz));
	nDz.inCurTimea= m_nItemType;
	nDz.inCurTimeb= nXing;
	nDz.inCurTimec= nLevel;	
	if (g_pCoreShell->OperationRequest(GOI_ITEM_FENJIE, (unsigned long)&nDz,-2))
		buttonCallBackFunc(NULL);
}
//执行上层对象的回调函数，关闭弹出框
void Kuiduan::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);

	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

//关闭弹出框
void Kuiduan::closePopLayer(CCObject * pSender)
{
	this->removeFromParent();
}

void Kuiduan::closeItemPadCallback(CCNode *pNode)
{//在这个层中标记号，以确定是哪个按钮
	m_descPadIsOpen = false;
}

CCRect Kuiduan::getRectItem(CCNode* pNode,int i)
{
	CCRect  rc;
	rc.origin     = pNode->getPosition(); //这个因该是图内偏移
	rc.size       = pNode->getContentSize();
	rc.origin.x   = m_origin.x+ m_size.width-30+ rc.origin.x; //起点最左边
	rc.origin.y   = m_origin.y+ rc.origin.y + 60; //最上边    //- rc.origin.y
	return rc;
}

void Kuiduan::onTouchEnded(CCTouch *pTouch, CCEvent *pEvent)
{

	//开始检测拖动的范围 如果超出可见屏幕 就复原
	Point curPos = ParentNode_ItemEx->getPosition();
	CCRect rect = CCRectMake(0, 0, visibleSize.width, visibleSize.height);
	bool _bScrolling = rect.containsPoint(curPos); //如果在范围内 就可以拖动
	if (!_bScrolling)
	{//已经超出范围
		ParentNode_ItemEx->setPosition(m_origin_bak);
		m_origin = m_origin_bak;
	}

	if (!m_bScrolling) return;
	m_bScrolling = false;
}

//移动中
void Kuiduan::onTouchMoved(CCTouch *pTouch, CCEvent *pEvent)
{
	if (!m_bScrolling) return;
	CCPoint point   = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCPoint diff    = ccpSub(point,m_lastPoint);                  //设置图片的位置
	ParentNode_ItemEx->setPosition(ccpAdd(ParentNode_ItemEx->getPosition(),diff));
	m_origin      = ParentNode_ItemEx->getPosition();
	m_lastPoint = point;
}
//触摸函数onTouchBegan，返回true
bool Kuiduan::onTouchBegan(CCTouch *pTouch, CCEvent *pEvent)
{
	CCPoint point = ParentNode_ItemEx->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width,m_size.height);
	m_bScrolling = rect.containsPoint(point); //如果在范围内 就可以拖动
	m_lastPoint = point;
	return true;
}

//    开始进入编辑
void Kuiduan::editBoxEditingDidBegin(cocos2d::ui::EditBox*editBox)
{
	//ccMessageBox_new("editBoxEditingDidBegin","111",true);
}
//结束编辑
void Kuiduan::editBoxEditingDidEnd(cocos2d::ui::EditBox* editBox)
{
	//ccMessageBox_new("editBoxEditingDidEnd","111",true);
}
//编辑框文本改变
void Kuiduan::editBoxTextChanged(cocos2d::ui::EditBox* editBox, const std::string& text)
{//设置更新一次
	 isUpData=false;
}

void Kuiduan::editBoxReturn(cocos2d::ui::EditBox* editBox)
{
	//ccMessageBox_new("editBoxReturn","111",true);
}
void Kuiduan::update(float delta)
{
	if (isOpen && g_pCoreShell && !isUpData)
	{//只更新一次
		isUpData = true; 
		char nTempStr[32];
		if (xingEditBox->getText())
		{
			t_sprintf(nTempStr, "%s", xingEditBox->getText());
			nXing=g_Atoui(nTempStr); 
		}
		if (levEditBox->getText())
		{
			t_sprintf(nTempStr, "%s", levEditBox->getText());
			nLevel=g_Atoui(nTempStr); 
		}

		if (nXing<=0 || nXing>5)
			nXing=GetRandomNumber(1,5);
		if (nLevel<=0 || nLevel>10)
			nLevel=1;

		char msg[32];
		int info[2];
		nduanzhao.GetInt2(m_nItemType+2,nLevel+4,info);
		t_sprintf(msg,"%d",info[0]);
		if (itemCountLabel)
		    itemCountLabel->setString(msg);
		t_sprintf(msg, "%s %d", translate(strCoreInfo["Label_Need_Money"].c_str()).c_str(),info[1]);
		if (itemMoneyLabel)
			itemMoneyLabel->setString(translate(msg).c_str());
	}
}

void Kuiduan::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
}