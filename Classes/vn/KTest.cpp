
#include "KTest.h"
#include "../gamecore/KCore.h"
#include "../engine/Text.h"
#include <stdio.h>
#include <string.h>


USING_NS_CC;


Scene* KTest::createScene()
{
	return KTest::create();
}

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
	printf("Error while loading: %s\n", filename);
	printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in HelloWorldScene.cpp\n");
}



// on "init" you need to initialize your instance
bool KTest::init()
{
	//////////////////////////////
	// 1. super init first
	if (!Scene::init())
	{
		return false;
	}
    _language_FontPath = "fonts/VnAvant_Regular.TTF";
    __FontSize = 16;
	auto visibleSize = Director::getInstance()->getVisibleSize();
	Vec2 origin = Director::getInstance()->getVisibleOrigin();

	/////////////////////////////
	// 2. add a menu item with "X" image, which is clicked to quit the program
	//    you may modify it.

	// add a "close" icon to exit the progress. it's an autorelease object
	auto closeItem = MenuItemImage::create(
		"CloseNormal.png",
		"CloseSelected.png",
		CC_CALLBACK_1(KTest::menuCloseCallback, this));

	if (closeItem == nullptr ||
		closeItem->getContentSize().width <= 0 ||
		closeItem->getContentSize().height <= 0)
	{
		problemLoading("'CloseNormal.png' and 'CloseSelected.png'");
	}
	else
	{
		float x = origin.x + visibleSize.width - closeItem->getContentSize().width / 2;
		float y = origin.y + closeItem->getContentSize().height / 2;
		closeItem->setPosition(Vec2(x, y));
	}

	// create menu, it's an autorelease object
	auto menu = Menu::create(closeItem, NULL);
	menu->setPosition(Vec2::ZERO);
	this->addChild(menu, 1);

	/////////////////////////////
	// 3. add your codes below...

	

	auto label = Label::createWithTTF("Ch��o m?ng ??n v��i jxm vnavan", _language_FontPath, __FontSize);

	auto label1 = Label::createWithTTF("Ch��o m?ng ??n v��i jxm SanFranciscoText", "fonts/yahei_gb2312.ttf", 16);




	if (label == nullptr)
	{
		problemLoading("'fonts/Marker Felt.ttf'");
	}
	else
	{
		// position the label on the center of the screen
		label->setPosition(Vec2(origin.x + visibleSize.width / 2,
			origin.y + visibleSize.height - label->getContentSize().height));

		label1->setPosition(Vec2(origin.x + visibleSize.width / 2,
			origin.y + visibleSize.height - label->getContentSize().height * 2));

		// add the label as a child to this layer
		this->addChild(label, 1);

		this->addChild(label1, 1);


        CCSize nSize;
        nSize.width = 350;
        nSize.height = 136;
       // m_StartPos.x = 10;                 //+ITEM_CELL_SIZE/2;
       // m_StartPos.y = 140 - 24;        //+ITEM_CELL_SIZE/2;
        CCSize nRenderSize = nSize;
        ui::RichText* chatRickText = ui::RichText::create(); //createWithParentSize(m_size);
        chatRickText->setSize(nSize);
        chatRickText->ignoreContentAdaptWithSize(false);//�Ƿ����������Ӧ�߿��  ��һ��
        chatRickText->setAnchorPoint(ccp(0, 0));
        chatRickText->setPosition(ccp(136, 100));//m_size.height-146

        char nPath[1024];
        ccColor3B ccStrtColor = ccc3(255, 0, 0);
		string tt = "§Æng";
        t_sprintf(nPath, "%s", tt.c_str());
        RichElementText* Msg = RichElementText::create(2, ccStrtColor, 255,nPath, "fonts/arial.ttf", __FontSize);

		int nmsglen = FilterTextColor(nPath, strlen(nPath));


        if (Msg)
            chatRickText->pushBackElement(Msg);
        this->addChild(chatRickText, 1);
	}

	
	return true;
}


void KTest::menuCloseCallback(Ref* pSender)
{
	//Close the cocos2d-x game scene and quit the application
	Director::getInstance()->end();

	/*To navigate back to native iOS screen(if present) without quitting the application  ,do not use Director::getInstance()->end() as given above,instead trigger a custom event created in RootViewController.mm as below*/

	//EventCustom customEndEvent("game_scene_close_event");
	//_eventDispatcher->dispatchEvent(&customEndEvent);


}


void KTest::onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event* event)
{


}