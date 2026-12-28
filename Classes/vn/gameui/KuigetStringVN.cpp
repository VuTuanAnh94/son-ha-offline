#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "engine/CXmlStream.h"
#include "KuigetStringVN.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;



//创建确定弹出框
KuigetStringVN * KuigetStringVN::create(char* pszTitle,int nMinLen, int nMaxLen,const char* pszCallback,const char* pszError,int bNum,CCObject * callbackListener,SEL_CallFuncN callfun,int outKind)
{
	KuigetStringVN* popLayer = KuigetStringVN::create();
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
	
	if (outKind == 2)
	{
		t_sprintf(popLayer->strCallBackfun, "%s", pszCallback);
		t_sprintf(popLayer->strErrorfun, "%s", pszError);
	}
	
	popLayer->addDialogData(pszTitle);
	
	return popLayer;
}

void KuigetStringVN::addDialogData(char* pszTitle)
{
	if (!g_pCoreShell) return;

	char nSprName[128] = {0};
	if (inPutKind == 4)
		t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiGetStrings\\UiGetStringsType2.spr");
	else
		t_sprintf(nSprName, "%s", "\\spr\\ui3\\UiGetStrings\\UiGetStrings.spr");
	
	g_StrLower(nSprName);
	int m_nWidth,m_nHeight,nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo,sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName,0,&m_nWidth,&m_nHeight,&nFrams,&nSprInfo);
	if (bgCur)
	{
		ParentNode_ItemEx->setTexture(bgCur);
	}

	//Left=24
	//Top=72
	m_StartPos.x = 24;//+ITEM_CELL_SIZE/2;
	m_StartPos.y = 72;//+ITEM_CELL_SIZE/2;
    CCLOG("pszTitle: %s", pszTitle);
	ptitleLabel = Label::create(pszTitle, _language_FontPath, 16);//Arial
	ptitleLabel->setAnchorPoint(ccp(0.5, 0));
	ptitleLabel->setTextColor(Color4B::WHITE);
	ptitleLabel->enableOutline(Color4B::BLACK, 1);
	ptitleLabel->setPosition(ccp(m_size.width/2, m_size.height - 30));
	ParentNode_ItemEx->addChild(ptitleLabel, 1);
	/*
	pXuLabel = LabelTTF::create("","fonts/gb_song.ttf", 12);//Arial
	pXuLabel->setAnchorPoint(ccp(0,0));
	pXuLabel->setPosition(ccp(60,105));
	ParentNode_ItemEx->addChild(pXuLabel,1);*/
	pMoneyEditBox = ui::EditBox::create(CCSize(ParentNode_ItemEx->getContentSize().width, 50), ui::Scale9Sprite::create()); //"ui/statelife.png"
	const ccColor3B nfcolor = { 255,255,255 };
	if (pMoneyEditBox)
	{
		pMoneyEditBox->setFontName(_language_FontPath.c_str());
		pMoneyEditBox->setFontColor(nfcolor);
		pMoneyEditBox->setFontSize(30);
		pMoneyEditBox->setMaxLength(maxMsgLen);
		pMoneyEditBox->setPosition(ccp(m_size.width/2, 120));
		
		//CCLOG("KuigetStringVN: %d ",inPutKind);
		
		if (inPutKind <= 1)
		{
			pMoneyEditBox->setPlaceHolder(UTEXT("Nhap vao so luong",1).c_str());
			pMoneyEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
			pMoneyEditBox->setText("1");
		}
		else if (inPutKind == 2)
		{
			pMoneyEditBox->setPlaceHolder(UTEXT("Nhap vao so luong",1).c_str());
			pMoneyEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
			pMoneyEditBox->setText("1");
		}
		else if (inPutKind == 3)
		{
			pMoneyEditBox->setPlaceHolder(UTEXT("Nhap vao noi dung",1).c_str());
			pMoneyEditBox->setInputMode(ui::EditBox::InputMode::ANY);

			if (strCallBackfun && strCallBackfun[0] != '\0')
			{
				pMoneyEditBox->setText(strCallBackfun);
			}
		}
		else if (inPutKind == 4)
		{
			pMoneyEditBox->setPlaceHolder(UTEXT("Nhap vao so luong",1).c_str());
			pMoneyEditBox->setInputMode(ui::EditBox::InputMode::NUMERIC);
			
			if (strCallBackfun && strCallBackfun[0] != '\0')
			{
				pMoneyEditBox->setText(strCallBackfun);
			}
		}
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
//gioi han mua duoc pham
void KuigetStringVN::update(float delta)
{
    if (isOpen && g_pCoreShell)
    {
        if (inPutKind == 2)
        {

            int nItemCount = g_pCoreShell->GetGameData(GDI_ITEM_LIMIT_NUM, 1, 1); // 
            int MaxItemCount = 50; // 
			
            if (nItemCount >= MaxItemCount)
            {
                return;
            }
			
            int remainingItems = MaxItemCount - nItemCount; 

            if (remainingItems < 0)
                remainingItems = 50;

            std::string inputText = pMoneyEditBox->getText();
            int inputCount = std::atoi(inputText.c_str()); 


            if (remainingItems == 0)
            {
				pMoneyEditBox->setText("1"); 
			}
			
            if (inputCount > remainingItems)
            {
                char nTempStr[32] = {0};
                t_sprintf(nTempStr, "%d", remainingItems); 
                pMoneyEditBox->setText(nTempStr); 
                //CCLOG("KuigetStringVN::update: remainingItems: %d nItemCount: %d", remainingItems,nItemCount);
            }
        }
    }
}