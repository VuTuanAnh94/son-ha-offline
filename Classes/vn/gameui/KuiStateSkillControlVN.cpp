#include "KuiStateSkillControlVN.h"
#include "gamecore/KCore.h"
#include "gamecore/KPlayer.h"

KuiStateSkillControlVN::KuiStateSkillControlVN()
{
	n_CurNpcIndex = 0;
	isOpen = false;
	nTouchBool = false;
	m_bScrolling = false;
	__isCanMove = true;

	nBakChickTime = 0;
	m_RoleStatePadIsOpen = false;

	skillBuffData.clear();
}

KuiStateSkillControlVN::~KuiStateSkillControlVN()
{
	isOpen = false;
	skillBuffData.clear();
}

//创建确定弹出框
KuiStateSkillControlVN* KuiStateSkillControlVN::create_(int nCurIndex)
{
	KuiStateSkillControlVN* popLayer = KuiStateSkillControlVN::create();
	popLayer->n_CurNpcIndex = nCurIndex;
	popLayer->addDialogData();
	//设置按钮
	popLayer->setcoloseButton(NULL, NULL);
	popLayer->isOpen = true;
	return popLayer;
}

//初始化
bool KuiStateSkillControlVN::init()
{
	if (!CCLayer::init()) {
		return false;
	}
	winSize = CCDirector::sharedDirector()->getWinSize();
	ccColor4B color = ccc4(0, 0, 0, 125);
	CCLayerColor* colorLayer = CCLayerColor::create(color);
	colorLayer->setContentSize(CCSizeMake(1, 1));
	colorLayer->setPosition(0, 0);

	ParentNode_ItemEx = colorLayer;

	m_size = ParentNode_ItemEx->getContentSize();
	m_origin = ParentNode_ItemEx->getPosition();

	this->addChild(colorLayer, -1);

	this->setTouchEnabled(true);
	this->scheduleUpdate();
	return true;
}

void KuiStateSkillControlVN::draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags)
{
	if (!isOpen || n_CurNpcIndex <= 0 || n_CurNpcIndex >= MAX_NPC) return;

	char nSprName[128] = { 0 };
	int m_nWidth, m_nHeight, nFrams;

	KStateNode* pNode;//fix chuyen gs loi hien thi thanh trang thai
	pNode = (KStateNode*)Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].m_StateSkillList.GetHead();
	int nMunTime = -1;
	int nCountX = 0;
	int nCountY = 0;
	float nStartX = origin.x + 13;
	float nStartY = visibleSize.height + origin.y - 87;//87;
	float nOffSetX = 26;
	float nOffSetY = -36;
	char nIconName[128], _nIconName[128] = {0};

	ParentNode_ItemEx->removeAllChildrenWithCleanup(true);

	while (pNode)
	{
		if (pNode->m_SkillID > 0 && pNode->m_LeftTime > 0)
		{
			/*ISkill *pSkill = g_SkillManager.GetSkill(pNode->m_SkillID,1);
			if (pSkill)
			{
				if (!pSkill->getIconPath().empty())
					t_sprintf(_nIconName, "%s", pSkill->getIconPath().c_str());
				else
					t_sprintf(_nIconName, "%s", "\\spr\\others\\问号.spr");
			}
			else
				t_sprintf(_nIconName, "%s", "\\spr\\others\\问号.spr");*/
			if (skillBuffData.count(pNode->m_SkillID))
				t_sprintf(_nIconName, "%s", skillBuffData[pNode->m_SkillID].buffPath);
			else
				t_sprintf(_nIconName, "%s", "\\spr\\others\\问号.spr");

			g_StrLower(_nIconName);

			CCTexture2D* pPic = _getinidata.findinidata_new(_nIconName, 0, &m_nWidth, &m_nHeight, &nFrams);
			if (pPic)
			{
				CCRect ccRectTexture2D = CCRectMake(0, 0, 0, 0);
				ccRectTexture2D = CCRectMake(nStartX + nOffSetX * nCountX, nStartY - pPic->getContentSize().height + nCountY * nOffSetY, pPic->getContentSize().width/**0.6*/, pPic->getContentSize().height/**0.6*/);
				pPic->getInRect(ccRectTexture2D);

				if (!ParentNode_ItemEx->isVisible())
					ParentNode_ItemEx->setVisible(true);

				if (pNode->m_LeftTime > 18)
				{
					float time = pNode->m_LeftTime / 18;
					if (time / (60 * 60) > 1)
						t_sprintf(nSprName, "%dh", (int)time / (60 * 60));
					else if (time / 60 > 1)
						t_sprintf(nSprName, "%dm", (int)time / 60);
					else
						t_sprintf(nSprName, "%ds", (int)time);
				}
				else
					t_sprintf(nSprName, "N/A");

				LabelTTF* ptimeLabel = LabelTTF::create(nSprName, _language_FontPath, 11, CCSize(100, 30), kCCTextAlignmentCenter);//Arial
				ptimeLabel->enableStroke(ccColor3B::BLACK, 2);
				ptimeLabel->setPosition(ccp(ccRectTexture2D.origin.x + 13, ccRectTexture2D.origin.y - 16));
				ptimeLabel->setColor(ccc3(0, 255, 54));
				ParentNode_ItemEx->addChild(ptimeLabel, 1);

				nCountX++;
				if (nCountX > 9)
				{
					nCountY++;
					nCountX = 0;
				}
			}
			//	}
		}
		pNode = (KStateNode*)pNode->GetNext();
	}

	if (nCountX == 0 && nCountY == 0 && ParentNode_ItemEx->isVisible())
		ParentNode_ItemEx->setVisible(false);
}
void KuiStateSkillControlVN::update(float delta)
{
	
}