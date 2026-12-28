#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiDialog.h"
#include "../engine/Text.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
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
#include "../gamecore/KSubWorldSet.h"
#include <vn/gamecore/KCoreVN.h>
#include "KuiShowSprite.h"
extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

KuiDialog::KuiDialog()
{
	nDownTime = 0;
	isOpen = false;
	colorLayer = NULL;
	m_AnswerCount = 0;
	m_StartPos.x = 0;
	m_StartPos.y = 0;
    m_callbackListener=NULL;
	m_callfun = NULL;
	_pImage = NULL;
	_timeClose = 0;
	timeLabel = NULL;
}

KuiDialog::~KuiDialog()
{
	isOpen = false;
	colorLayer = NULL;
}

//创建确定弹出框
KuiDialog * KuiDialog::create(KUiQuestionAndAnswer* pContent, KUiNpcSpr* pImage, int nIsTimeClose, CCObject * callbackListener, SEL_CallFuncN callfun)
{
	KuiDialog * popLayer = KuiDialog::create();

	if (popLayer == nullptr)
		return nullptr;
	popLayer->_pImage = pImage;
	popLayer->_timeClose = nIsTimeClose*18;
	popLayer->addDialogData(pContent, nIsTimeClose);
	//设置按钮
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiDialog::init()
{
	if (!CCLayer::init()) {
		return false;
	}
	//添加模态背景
	CCSize winSize = CCDirector::sharedDirector()->getWinSize();
	char nSprName[128] = { 0 };
	ZeroMemory(nSprName, sizeof(nSprName));

#ifdef WIN32
//	t_sprintf(nSprName,"%s","\\spr\\ui3\\npc对话条\\npc描述.spr");
	t_sprintf(nSprName,"\\update10\\spr\\Ui3\\UiDialog\\main_msgsel.spr");
#else
//	t_sprintf(nSprName,"%s","\\spr\\ui3\\npc对话条\\npc描述.spr");
	t_sprintf(nSprName,"\\update10\\spr\\Ui3\\UiDialog\\main_msgsel.spr");
#endif

	g_StrLower(nSprName);
	int m_nWidth, m_nHeight, nFrams;
	CCTexture2D *bgCur = NULL;
	SPRFRAMSINFO nSprInfo;
	ZeroMemory(&nSprInfo, sizeof(nSprInfo));
	bgCur = _getinidata.findinidata_one(nSprName, 0, &m_nWidth, &m_nHeight, &nFrams, &nSprInfo);

	if (bgCur == NULL)
	{
		MessageBox(translate(nSprName).c_str(), nSprName);
		return false;
	}


	CCSprite * spriteBox = CCSprite::createWithTexture(bgCur);
	ParentNode_ItemEx = spriteBox;
	spriteBox->setPosition(ccp(origin.x + visibleSize.width / 2, origin.y + visibleSize.height / 2));
	this->addChild(spriteBox);

	//获得背景图片的大小
	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();
	//colorLayer->setContentSize(contentSize);//设置和窗口的大小
	//开启触摸响应
	this->setTouchEnabled(true);
	this->scheduleUpdate();                   //调用函数
	this->setTouchMode(kCCTouchesOneByOne); //禁止多点触摸
	return true;
}

void KuiDialog::addDialogData(KUiQuestionAndAnswer* pContent, /*KUiNpcSpr* pImage, */int nIsTimeClose)
{
	if (!g_pCoreShell) return;
	CCSize nSize;
//	nSize.width = 350;
//	nSize.height = 136;
//	m_StartPos.x = 10;             
//	m_StartPos.y = 140 - 24;   
	nSize.width =540;
	nSize.height=0;
	m_StartPos.x =40;
	m_StartPos.y =205;

	if (pContent && pContent->AnswerCount >= 0)
	{
		m_AnswerCount = pContent->AnswerCount;
		
		std::string translated = translate(pContent->Question);
		size_t pos = 0;
		while ((pos = translated.find("\t", pos)) != std::string::npos) {
			translated.replace(pos, 1, "    "); // 4 d?u cách
			pos += 4;
		}
		
		//-------------颜色 转换开始-----------------------------------------------------------------------------------------
		int m_nWidth, m_nHeight, nFrams;
		CCTexture2D *bgCur = NULL;
		SPRFRAMSINFO nSprInfo;
		ZeroMemory(&nSprInfo, sizeof(nSprInfo));

		ccColor3B ccContColor = Color3B::WHITE;

		// B??c 1: Chu?n b? dòng
		std::vector<std::string> lines;
		std::istringstream iss(translated);
		std::string line;
		while (std::getline(iss, line)) {
			lines.push_back(line);
		}

		// B??c 2: Tính t?ng chi?u cao toàn b? các dòng
		float totalHeight = 0;
		std::vector<RichText*> labelLines;

		for (size_t i = 0; i < lines.size(); ++i) {
			std::string& oneLine = lines[i];
			RichText* oneLineLabel = CustomRichLabel(oneLine.c_str(), _language_FontPath, 14, nSize, Color3B::WHITE);
			oneLineLabel->setAnchorPoint(ccp(0, 0));
			totalHeight += oneLineLabel->getContentSize().height + 2;
			labelLines.push_back(oneLineLabel);
		}

		// B??c 3: Hi?n th? t? trên xu?ng 
		float currentY = m_size.height-20-nSize.height; // b?t ??u g?n sát top (n?u b?n c?n ch?nh l?i theo m_StartPos)
		for (size_t i = 0; i < labelLines.size(); ++i) {
			RichText* lbl = labelLines[i];
			currentY -= lbl->getContentSize().height;
			lbl->setPosition(ccp(140, currentY));
			ParentNode_ItemEx->addChild(lbl, 1);
			currentY -= 2; // padding gi?a dòng
		}
		//-------------颜色 转换结束-----------------------------------------------------------------

		int i = 0;
		if (pContent->AnswerCount <= 0)
		{
			//m_MsgScrollList.GetMessageListBox()->AddOneMessage("返回退出", -1,10); //选项信息
		}
		else            
		{                
			float m_PosX = 0, m_PosY = 0;
			for (i = 0; i < pContent->AnswerCount; ++i)
			{//动态创建选项节点
				CCSprite  *nAnswerspr = NULL;
				char mKey[32];
				t_sprintf(mKey, "answer_%d", i);
				std::string nKeyName = mKey;
				nAnswerspr = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nKeyName);
				if (!nAnswerspr)
				{
					//nAnswerspr = CCSprite::create("ui/textbg.png");
					nAnswerspr = CCSprite::create("ui/textbg3_2.png");
					nAnswerspr->setAnchorPoint(ccp(0, 0));
					nAnswerspr->setTagbyKey(nKeyName);

					RichText* nTextLabel = RichText::create();
					nTextLabel->setSize(nAnswerspr->getContentSize());
					nTextLabel->ignoreContentAdaptWithSize(false);//是否忽略内容适应高宽度  就一行
					nTextLabel->setAnchorPoint(ccp(0, 0));
					ui::RichElementText* nCure1 = NULL;
					int nfontsize = 14;
//#ifndef WIN32
//					nCure1 = ui::RichElementText::create(1, Color3B::YELLOW, 255, UTEXT(pContent->Answer[i].AnswerText, 1).c_str(), _language_FontPath, nfontsize);
//#else
					char szAnser[512];
					t_sprintf(szAnser, "%s", translate(pContent->Answer[i].AnswerText).c_str());
					nCure1 = ui::RichElementText::create(1, Color3B::WHITE, 255, szAnser, _language_FontPath, nfontsize);
					nCure1->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);
//#endif

					nTextLabel->pushBackElement(nCure1);
					//相对父层的位置
					int nRows = nTextLabel->getRenderRows();
					int nOffsetX = strlen(szAnser)*nfontsize/2;//文字的长度字节
					int nPosX = nAnswerspr->getContentSize().width / 2 - nOffsetX / 2.8;
					
					if (nRows > 1)
					{
						nOffsetX = 0;
						nPosX = 0;
					}

					nTextLabel->setPosition(ccp(nPosX, nAnswerspr->getContentSize().height/2-nTextLabel->getRenderSize().height/2)); //(nAnswerspr->getContentSize().height-nTextLabel->getContentSize().height)/2
					nAnswerspr->addChild(nTextLabel, 0);

					if (i==0)
					{//m_size
						m_PosX = m_StartPos.x;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height);
					}
					else if (i>0 &&i<3)
					{//第一行
						m_PosX += nAnswerspr->getContentSize().width+10;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height);
					}
					else if (i==3) 
					{//第二行
						m_PosX = m_StartPos.x;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*2);
					}
					else if (i>3 &&i<6)
					{//第二行
						m_PosX += nAnswerspr->getContentSize().width+10;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*2);
					}
					else  if (i==6)
					{//第三行
						m_PosX = m_StartPos.x;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*3);
					}
					else  if (i>6 &&i<9)
					{//第三行
						m_PosX += nAnswerspr->getContentSize().width+10;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*3);
					}
					else  if (i==9)
					{//第四行
						m_PosX = m_StartPos.x;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*4);
					}
					else  if (i>9 &&i<12)
					{//第四行
						m_PosX += nAnswerspr->getContentSize().width+10;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*4);
					}
					else if (i==12)
					{//第四行
						m_PosX = m_StartPos.x;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*5);
					}
					else if (i>12 &&i<15)
					{//第四行
						m_PosX += nAnswerspr->getContentSize().width+10;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*5);
					}
					else if (i==15)
					{//第四行
						m_PosX = m_StartPos.x;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*6);
					}
					else  if (i>15)
					{//第四行
						m_PosX += nAnswerspr->getContentSize().width+10;
						m_PosY = m_size.height-(m_StartPos.y+nAnswerspr->getContentSize().height*6);
					}
					
					
					nAnswerspr->setPosition(ccp(m_PosX, m_PosY));
					ParentNode_ItemEx->addChild(nAnswerspr, 1);
				}
			}	//end for nAnswer		
		}
		
/*		int i = 0;
		int numColumns = 3; // S? c?t
		float paddingX = 30; // Kho?ng cách gi?a các ? theo chi?u ngang
		float paddingY = 10; // Kho?ng cách gi?a các ? theo chi?u d?c

		if (pContent->AnswerCount <= 0)
		{
			// Kh?ng có cau tr? l?i
		}
		else
		{
			float m_PosX = 0, m_PosY = 0;
			for (i = 0; i < pContent->AnswerCount; ++i)
			{
				CCSprite *nAnswerspr = NULL;
				char mKey[32];
				t_sprintf(mKey, "answer_%d", i);
				std::string nKeyName = mKey;
				nAnswerspr = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nKeyName);
				if (!nAnswerspr)
				{
					nAnswerspr = CCSprite::create("ui/textbg3_1.png");
					nAnswerspr->setAnchorPoint(ccp(0, 0));
					nAnswerspr->setTagbyKey(nKeyName);

					// T?o label cho v?n b?n
					RichText *nTextLabel = RichText::create();
					nTextLabel->setSize(nAnswerspr->getContentSize());
					nTextLabel->ignoreContentAdaptWithSize(false);
					nTextLabel->setAnchorPoint(ccp(0, 0));
					char szAnser[64];
					t_sprintf(szAnser, "%s", translate(pContent->Answer[i].AnswerText).c_str());
					auto nCure1 = ui::RichElementText::create(
						1, Color3B::WHITE, 255, szAnser, _language_FontPath, 14);
					nCure1->setTextOutline(RichElementText::BOLD_FLAG, RichElementText::OUTLINE_FLAG, Color3B::BLACK, 1);

					nTextLabel->pushBackElement(nCure1);
					nTextLabel->setPosition(ccp(
						(nAnswerspr->getContentSize().width - nTextLabel->getContentSize().width) / 2,
						(nAnswerspr->getContentSize().height - nTextLabel->getContentSize().height) / 2));
					nAnswerspr->addChild(nTextLabel);

					// Tính toán v? trí t? ??ng
					int column = i % numColumns; // C?t hi?n t?i
					int row = i / numColumns;    // Hàng hi?n t?i
					m_PosX = m_StartPos.x + column * (nAnswerspr->getContentSize().width + paddingX);
					m_PosY = m_size.height - (m_StartPos.y + row * (nAnswerspr->getContentSize().height + paddingY));

					nAnswerspr->setPosition(ccp(m_PosX, m_PosY));
					ParentNode_ItemEx->addChild(nAnswerspr, 1);
				}
			}
		}
*/		
	}//end if

}

//设置确定取消按钮,参数：调用层对象，调用层回调函数
void KuiDialog::setcoloseButton(CCObject * callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	KuiShowSprite *nShowLayer=NULL;
	int xPos, yPos;
	if (_pImage&&_pImage->ImageFile[0])
	{
		if (_pImage->MaxFrame <= 1)
		{
			xPos = 12;
			yPos = 95;
		}
		else
		{
			xPos =80;
			yPos =370;
		}

		nShowLayer = KuiShowSprite::create(_pImage->ImageFile, xPos, yPos, this, callfuncN_selector(KuiDialog::closeShowPad), _pImage->MaxFrame,true);
		((KuiShowSprite *)nShowLayer)->setDrawKind(1);
		ParentNode_ItemEx->addChild(nShowLayer);
	}

	if (nShowLayer)
		((KuiShowSprite *)nShowLayer)->setShowVisible(true);

	if (_timeClose > 18)
	{
		char _tempInfo[64];
		t_sprintf(_tempInfo,"%s%d", translate(strCoreInfo["Label_Close"].c_str()).c_str(), _timeClose);
		timeLabel = Label::createWithTTF(translate(_tempInfo), _language_FontPath,16);
		timeLabel->enableOutline(ccColor4B::BLACK,1);
		timeLabel->setPosition(Vec2(50, m_size.height-20));
		ParentNode_ItemEx->addChild(timeLabel);
	}

}

void KuiDialog::closeShowPad(CCNode *pNode)
{

}

//执行上层对象的回调函数，关闭弹出框
void KuiDialog::buttonCallBackFunc(CCObject * pSender)
{
	CCNode * node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode *>(pSender);

	if (m_callfun &&  m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	if (this)
	    this->removeFromParentAndCleanup(true);
	//this->removeFromParent();
}

//关闭弹出框
void KuiDialog::closePopLayer(CCObject * pSender)
{
	this->removeFromParentAndCleanup(true);
	//this->removeFromParent();
}

CCRect KuiDialog::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition(); //这个因该是图内偏移
									  //visibleSize
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; //起点最左边
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y; //最上边    //- rc.origin.y

	return rc;
}
//触摸函数ccTouchBegan，返回true
bool KuiDialog::onTouchBegan(CCTouch * pTouch, CCEvent * pevent)
{
	CCPoint location = pTouch->getLocation();//目的的坐标?屏幕点击处
	CCSprite * sprNode = NULL;
	bool isHit = false;
	for (int i = 0; i < m_AnswerCount; ++i)
	{
		char mKey[32];
		t_sprintf(mKey, "answer_%d", i);
		std::string nKeyName = mKey;
		sprNode = (CCSprite *)ParentNode_ItemEx->getChildByTagKey(nKeyName);
		if (sprNode)
		{
			if (getRect(sprNode, i).containsPoint(location))
			{//点中了
			 /*sprNode->runAction(red);*/
				sprNode->setColor(Color3B::RED);
				CCNode * node = dynamic_cast<CCNode *>(sprNode);
				if (m_callfun &&  m_callbackListener)
					(m_callbackListener->*m_callfun)(node);
				//this->removeFromParent();
				closePopLayer(NULL);
				if (g_pCoreShell)
					g_pCoreShell->OperationRequest(GOI_QUESTION_CHOOSE, 0, i);  //执行脚本函数
				isHit = true;

				return true;
			}
			else
			{
				sprNode->setColor(Color3B::WHITE);           //默认颜色
			}
		}
	}

	if (!isHit)
	{
		if (nDownTime)
		{
			unsigned int nBackTime = nDownTime;
			nDownTime = g_SubWorldSet.GetGameTime();//pInfo.npTime;
			if ((nDownTime - nBackTime) < 6)
			{//是双击
				nDownTime = 0;
				buttonCallBackFunc(NULL);
				return true;
			}
			else
				nDownTime = g_SubWorldSet.GetGameTime();
		}
		else
			nDownTime = g_SubWorldSet.GetGameTime();
	}
	else
		nDownTime = 0;

	return true;
}

void KuiDialog::update(float delta)
{
	if (isOpen && g_pCoreShell)
	{
		if (timeLabel && _timeClose >0)
		{
			_timeClose--;
			char _tempInfo[64];
			t_sprintf(_tempInfo, "%s%d", translate(strCoreInfo["Label_Close"].c_str()).c_str(), _timeClose);
			timeLabel->setString(translate(_tempInfo));

			if (_timeClose <= 0)
				buttonCallBackFunc(NULL);
		}
	}
}

void KuiDialog::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{

}