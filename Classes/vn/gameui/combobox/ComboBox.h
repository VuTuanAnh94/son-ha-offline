#ifndef __COMBOBOX_H__
#define __COMBOBOX_H__

#include "cocos2d.h"
#include "cocos-ext.h"
#include "MyTableView.h"
#include <extensions/GUI/CCScrollView/CCScrollView.h>
#include <vector>

USING_NS_CC;
USING_NS_CC_EXT;


typedef std::vector<std::string> ComboBoxDataList;

class ComboBoxTableViewLayer;

class ComboBox : public CCLayer
{
public:
	ComboBox();
	virtual ~ComboBox();
	bool init(const char* text, const char* bgImg, const char* btnImg, const char* hightLightBtnImg, const char* cellBackGround, int fontSize, float borderPix, const char* font);
	static ComboBox* create(const char* text, const char* bgImg, const char* btnImg, const char* hightLightBtnImg, const char* cellBackGround, int fontSize, float borderPix, const char* font="Marker Felt");

	bool onTouchBegan(Touch *pTouch, Event *pEvent); 
	void onTouchMoved(Touch *pTouch, Event *pEvent);
	void onTouchEnded(Touch *pTouch, Event *pEvent);
	void onTouchCancelled(Touch *pTouch, Event *pEvent);

	void touchUpInside(CCObject* pSender, Control::EventType event);

	void setComboBoxDataList(const ComboBoxDataList& dataList) ;
	void setComboBoxDataFromContinuousInt(int start, int end, int step=1);
	void setComboBoxDataFromContinuousFloat(float start, float end, float step=1.0);
	void clearDataList();

	const char* getLabel();
	void setLabel(const char* label);

protected:
	void setContentSize(const CCSize& s);

protected:
	LabelTTF* m_label;
	ControlButton* m_button;
	Scale9Sprite* m_backGround;
	ComboBoxTableViewLayer* m_tableViewLayer;
	ComboBoxDataList m_dataList;

	const char* m_cellBackGround;
	const char* m_font;
	float m_borderPix;
	float m_fontSize;
};


class ComboBoxTableViewLayer : public CCLayer, public TableViewDataSource, public TableViewDelegate
{
public:
	ComboBoxTableViewLayer();
	~ComboBoxTableViewLayer();

	virtual bool init(ComboBoxDataList* dataList, const char* cellBackGround, float borderPix, float fontSize, const char* font);  

	static ComboBoxTableViewLayer* create(ComboBox* frame, ComboBoxDataList* dataList, const char* cellBackGround, float borderPix, float fontSize, const char* font);

	void reloadDataList();
	MyTableView* getTableView() { return m_tableView; }

	virtual void scrollViewDidScroll(cocos2d::extension::ScrollView* view) {};
	virtual void scrollViewDidZoom(cocos2d::extension::ScrollView* view) {}
	virtual void tableCellTouched(TableView* table, TableViewCell* cell, Touch* pTouch);
	virtual CCSize cellSizeForTable(TableView *table);
	virtual TableViewCell* tableCellAtIndex(TableView *table, ssize_t idx);
	virtual ssize_t numberOfCellsInTableView(TableView *table);
	void setFrame(ComboBox* frame) { m_frame = frame;}

	bool onTouchBegan(Touch *pTouch, Event *pEvent);
	void onTouchMoved(Touch *pTouch, Event *pEvent);
	void onTouchEnded(Touch *pTouch, Event *pEvent);
	void onTouchCancelled(Touch *pTouch, Event *pEvent);



protected:
	const char* m_cellBackGround;
	float m_borderPix;
	float m_fontSize;
	const char* m_font;
	CCRect m_backGroundRect;
	CCRect m_backGroundRectInsets;
	ComboBoxDataList* m_dataList;
	MyTableView* m_tableView;
	ComboBox* m_frame;

};



#endif