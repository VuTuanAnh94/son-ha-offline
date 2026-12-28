#include "MyTableView.h"
#include <stdlib.h>


MyTableView* MyTableView::create(TableViewDataSource* dataSource, CCSize size)
{
	return MyTableView::create(dataSource, size, NULL);
}

MyTableView* MyTableView::create(TableViewDataSource* dataSource, CCSize size, CCNode *container)
{
	MyTableView *table = new MyTableView();
	table->initWithViewSize(size, container);
	table->autorelease();
	table->setDataSource(dataSource);
	table->_updateCellPositions();
	table->_updateContentSize();

	return table;
}

bool MyTableView::onTouchBegan(Touch *pTouch, Event *pEvent)
{
	m_beginPoint = pTouch->getLocation();
	::gettimeofday(&m_beginTime, NULL);
	//CCLog("touch begin");
	return TableView::onTouchBegan(pTouch, pEvent);

}

void MyTableView::onTouchMoved(Touch *pTouch, Event *pEvent)
{
	m_lastPoint = pTouch->getLocation();
	TableView::onTouchMoved(pTouch, pEvent);
}

void MyTableView::onTouchEnded(Touch *pTouch, Event *pEvent)
{
	//CCLog("touch end");
	::gettimeofday(&m_endTime, NULL);

	if (!this->isVisible()) {
		return;
	}

	/// 判断是否有移动
	bool isTouchMove = true;
	float moveRange = 1000; // 移动范围小于10个像素
	//CCLog("bt:%d,%d", m_beginTime.tv_sec, m_beginTime.tv_usec);
	//CCLog("et:%d,%d", m_endTime.tv_sec, m_endTime.tv_usec);
	long timediff = m_endTime.tv_sec - m_beginTime.tv_sec;
	timediff = timediff* 1000 + (m_endTime.tv_usec - m_beginTime.tv_usec)/1000;
	//CCLog("timediff:%ld", timediff);
	// 触屏时间少于150ms
	if (timediff < 150) {
		float dx = m_beginPoint.x - m_lastPoint.x;
		float dy = m_beginPoint.y - m_lastPoint.y;
		//CCLog("bp:%f,%f", m_beginPoint.x, m_beginPoint.y);
		//CCLog("ep:%f,%f, %f, %f", m_lastPoint.x, m_lastPoint.y, dx, dy);
		if ((-moveRange < dx &&  dx < moveRange) && (-moveRange < dy && dy < moveRange)) {
			isTouchMove = false;
		}
		if(m_lastPoint.x == 0 && m_lastPoint.y == 0)
		{
			isTouchMove = false;
		}
	}

	if (_touches.size() == 1 && !isTouchMove) {
		//CCLog("CCTableView::TouchEnded not move");
		unsigned int        index;
		TableViewCell   *cell = NULL;
		CCPoint           point;

		point = this->getContainer()->convertTouchToNodeSpace(pTouch);
		//if (m_eVordering == kCCTableViewFillTopDown) {
		if (_vordering == TableView::VerticalFillOrder::TOP_DOWN && point.y > 0) {
			CCSize cellSize = _dataSource->cellSizeForTable(this);
			//point.y -= cellSize.height;
			index = point.y / cellSize.height;
			cell  = this->cellAtIndex(_dataSource->numberOfCellsInTableView(this) - index - 1);
		}
		//index = this->_indexFromOffset(point);
		//cell  = this->_cellWithIndex(index-1);

		if (cell) {
			_tableViewDelegate->tableCellTouched(this, cell, pTouch);
		}
	}
	ScrollView::onTouchEnded(pTouch, pEvent);

}