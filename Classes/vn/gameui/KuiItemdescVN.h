
#ifndef __KuiItemdescVN__
#define __KuiItemdescVN__

#include <gameui/KuiItemdesc.h>
USING_NS_CC;
USING_NS_CC_EXT;

class KuiItemdescVN:public KuiItemdesc {
public: 

	CREATE_FUNC(KuiItemdescVN);

	static KuiItemdescVN* create(KUiItemdObject nItemData,CCObject * callbackListener,SEL_CallFuncN callfun,int nShowKind,int nBtnKind=-1);
	static KuiItemdescVN* create(int nshopIndex,KUiItemdObject nItemData,CCObject * callbackListener,SEL_CallFuncN callfun,int nBtnKind=-1);

	void setLayerPosY(float y);
	void setLayerPosX(float x);
	void setLayerPos(Point _pos);

protected:
	bool needOff;
	CCPoint offsetBtn;
	bool m_buyPadIsOpen;
	bool m_BreakPadIsOpen;
	bool m_DinhGiaPadIsOpen;
	//���Ӽ���ͼ��
	void addDialogData();
	void addshopdesc(int nshopIndex);
	//��д����ע�ắ�������¸�����������
	//

	RichText* pdescRichText;

	void BuyCallBackFunc(CCObject* pSender);
	void ThaoDaTauCallBackFunc(CCObject* pSender);
	void ThemDaTauCallBackFunc(CCObject* pSender);
	void BuyPlayerCallBackFunc(CCObject* pSender);
	void maiCallBackFunc(CCObject* pSender);//ban
	void xiuCallBackFunc(CCObject* pSender); // sua
	void ThaoTradeCallBackFunc(CCObject* pSender);
	void ThemTradeCallBackFunc(CCObject* pSender);
	void GetCallBackFunc(CCObject* pSender);//hanh trang
	void kuoExCallBackFunc(CCObject* pSender);
	void ThaoCallBackFunc(CCObject* pSender);
    void BuyItemCallBackFunc(int p_dwNpcID, char p_playername[64], char p_shopname[64]); //add by khanh
	void chuanCallBackFunc(CCObject* pSender);//su dung
	void lianCallBackFunc(CCObject* pSender);//rao
	void diuCallBackFunc(CCObject* pSender);// nem
	void BreakItemBackFunc(CCObject* pSender); // tach
	void closeBreakItemBackFunc(CCNode* pNode); // tach 2
	void kuaiCallBackFunc(CCObject* pSender); // phim tat
	void GopCallBackFunc(CCObject* pSender);
	void closesavemonybiaoPadCallback(CCNode* pNode);
	void DinhGiaCallBackFunc(CCObject* pSender);//dinh gia 1
	void closeDinhGiaPadCallback(CCNode* pNode);//dinh gia 2
	void DinhItemCallBackFunc(CCObject* pSender);
	void DinhThaoItemCallBackFunc(CCObject* pSender);	
	
	void ReturnSupportSeries(int nSeries, LPSTR lpRString);
	void update(float delta);
	//END
};

#endif /* defined(__MyGame__PopLayer__) */
