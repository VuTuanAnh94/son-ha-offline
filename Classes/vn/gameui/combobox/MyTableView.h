#ifndef __MYTABLEVIEW_H__
#define __MYTABLEVIEW_H__
#include "cocos2d.h"
#include "cocos-ext.h"
#include <stdio.h> 
//#include <sys/time.h> 
#include <time.h>


USING_NS_CC;
USING_NS_CC_EXT;

class MyTableView : public TableView
{
public:
	bool onTouchBegan(Touch *pTouch, Event *pEvent);
	void onTouchMoved(Touch *pTouch, Event *pEvent);
	void onTouchEnded(Touch *pTouch, Event *pEvent);

	static MyTableView* create(TableViewDataSource* dataSource, CCSize size);
	static MyTableView* create(TableViewDataSource* dataSource, CCSize size, CCNode *container);

protected:
	CCPoint m_beginPoint;
	CCPoint m_lastPoint;
	struct timeval m_beginTime;
	struct timeval m_endTime;
};


#endif