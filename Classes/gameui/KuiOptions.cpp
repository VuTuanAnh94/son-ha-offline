#include "../engine/KbugInfo.h"
#include "../gamecore/KCore.h"
#include "../engine/CXmlStream.h"
#include "KuiOptions.h"
#include "../engine/KIniFile.h"
#include "../gamecore/CoreShell.h"
#include "../gamecore/KPlayer.h"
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
#include "../gamecore/KSubWorldSet.h"
#include "../gameui/KuiWarnInfo.h"
#include <vn/gamescence/KgameWorldVN.h>
#include <gamescene/KScenePlaceC.h>
#include "vn/gameui/UiglobaldataVN.h"






extern iCoreShell* g_pCoreShell;
#include <list>
USING_NS_CC;
KuiOptions::KuiOptions()
{
	isOpen = false;
	__isCanMove = true;
	m_bScrolling = false;
	colorLayer = NULL;

	__nSelIndex = -1;
	isLoad = false;
	isInGame = false;
}

KuiOptions::~KuiOptions()
{
	isOpen = false;
	colorLayer = NULL;

}

//����ȷ��������
KuiOptions* KuiOptions::create(bool isInGame, CCObject* callbackListener, SEL_CallFuncN callfun)
{
	KuiOptions* popLayer = KuiOptions::create();

	if (!popLayer)
		return NULL;

	popLayer->addDialogData();
	popLayer->isInGame = isInGame;
	//���ð�ť
	popLayer->setcoloseButton(callbackListener, callfun);
	popLayer->isOpen = true;
	return popLayer;
}

//��ʼ��
bool KuiOptions::init()
{ 
	if (!CCLayerUI::init()) {
		return false;
	}

	winSize = CCDirector::sharedDirector()->getWinSize();
	float opacity = 120;
    // Tạo texture trắng 1x1 với alpha = opacity
    unsigned char whitePixel[4] = {255, 255, 255, static_cast<unsigned char>(opacity)};
    auto whiteTexture = new Texture2D();
    // Thêm tham số dataLen (sử dụng sizeof(whitePixel) để tự động xác định kích thước dữ liệu)
    whiteTexture->initWithData(whitePixel, sizeof(whitePixel), Texture2D::PixelFormat::RGBA8888, 1, 1, Size(1, 1));
    whiteTexture->autorelease();
	
    // Tao CCSprite voi texture trang va scale no bang kich thuoc cua man hinh
    CCSprite* spriteBox = CCSprite::createWithTexture(whiteTexture);
    spriteBox->setTextureRect(CCRectMake(0, 0, winSize.width, winSize.height));
    spriteBox->setPosition(ccp(winSize.width / 2, winSize.height / 2));

    // Gan cho ParentNode_Task
    ParentNode_Task = spriteBox;
	this->addChild(spriteBox);

	CCSize contentSize = spriteBox->getContentSize();
	m_size = contentSize;
	m_origin = spriteBox->getPosition();

	this->setTouchEnabled(true);
	this->scheduleUpdate();                  
	this->setTouchMode(kCCTouchesOneByOne);  
	return true;
}

void KuiOptions::addDialogData()
{
	if (!g_pCoreShell) return;

	int nisOpen = 0;
	n_SettingFile.Load("jx50ai/Setting.ini", 0, TRUE);
	
	if (!n_SettingFile.Load("jx50ai/Setting.ini"))
	{
		copyFileResource("jx50ai/Setting.ini", "jx50ai/Setting.ini");
		n_SettingFile.Load("jx50ai/Setting.ini"); // Thử load lại sau khi sao chép
	}
	
	//nhạc nền
	ControlSlider* musicslider = ControlSlider::create("slider/slider_bg.png", "slider/slider_bar.png", "slider/slider_ball.png", "slider/slider_ball.png");
	musicslider->setAnchorPoint(ccp(0.5f, 1.0f));
	musicslider->setMinimumValue(0.0f); // Sets the min value of range
	musicslider->setMaximumValue(1.0f); // Sets the max value of range
	musicslider->setScale(0.7f); 
	n_SettingFile.GetFloat("AAAA", "MusicSound", 0.5f, &_musicVolume);
	musicslider->setValue(_musicVolume);
	musicslider->setPosition(ccp(330, 400));
	musicslider->setTag(2);
	musicslider->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiOptions::valueChanged), Control::EventType::VALUE_CHANGED);
	ParentNode_Task->addChild(musicslider);
	
	m_bgMusicLabel = Label::createWithTTF("Nhạc nền(0)", _language_FontPath, 20);
	m_bgMusicLabel->setAnchorPoint(ccp(1.0f, 0));
	m_bgMusicLabel->enableOutline(Color4B::BLACK,1);
	m_bgMusicLabel->setPosition(ccp(-20, 15)); // Điều chỉnh vị trí sao cho phù hợp (ở đây đặt ngay phía trên slider)
	m_bgMusicLabel->setString(CCString::createWithFormat("Nhạc nền(%.0f%)", _musicVolume * 100)->getCString());  
	musicslider->addChild(m_bgMusicLabel);
	
	//Hiệu ứng
	ControlSlider* bgSoundslider = ControlSlider::create("slider/slider_bg.png", "slider/slider_bar.png", "slider/slider_ball.png", "slider/slider_ball.png");
	bgSoundslider->setAnchorPoint(ccp(0.5f, 1.0f));
	bgSoundslider->setMinimumValue(0.0f); // Sets the min value of range
	bgSoundslider->setMaximumValue(1.0f); // Sets the max value of range
	bgSoundslider->setScale(0.7f); 
	n_SettingFile.GetFloat("AAAA", "SoundEffect", 0.5f, &_soundVolume);
	bgSoundslider->setValue(_soundVolume);
	bgSoundslider->setPosition(ccp(330, 400 - 50 * 1));
	bgSoundslider->setTag(1); 
	bgSoundslider->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiOptions::valueChanged), Control::EventType::VALUE_CHANGED);
	ParentNode_Task->addChild(bgSoundslider);
	
	// Thêm ghi chú "Nhạc nền" (ví dụ: đặt nhãn phía trên slider)
	m_bgSoundLabel = Label::createWithTTF("Âm thanh(0)", _language_FontPath, 20);
	m_bgSoundLabel->setAnchorPoint(ccp(1.0f, 0));
	m_bgSoundLabel->enableOutline(Color4B::BLACK,1);
	m_bgSoundLabel->setPosition(ccp(-20, 15)); // Điều chỉnh vị trí sao cho phù hợp (ở đây đặt ngay phía trên slider)
	m_bgSoundLabel->setString(CCString::createWithFormat("Âm thanh(%.0f%)", _soundVolume * 100)->getCString());  
	bgSoundslider->addChild(m_bgSoundLabel);
	
	//zoom camera
	ControlSlider* ScaleZoomslider = ControlSlider::create("slider/slider_bg.png", "slider/slider_bar.png", "slider/slider_ball.png", "slider/slider_ball.png");
	ScaleZoomslider->setAnchorPoint(ccp(0.5f, 1.0f));
	ScaleZoomslider->setMinimumValue(0.75f); // Sets the min value of range
	ScaleZoomslider->setMaximumValue(1.5f); // Sets the max value of range
	ScaleZoomslider->setScale(0.7f); 
	n_SettingFile.GetFloat("AAAA", "ScaleZoom", 1.0, &_ScaleZoom);
	ScaleZoomslider->setValue(_ScaleZoom);
	ScaleZoomslider->setPosition(ccp(330, 400 - 50 * 2));
	ScaleZoomslider->setTag(3);
	ScaleZoomslider->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiOptions::valueChanged), Control::EventType::VALUE_CHANGED);
	ParentNode_Task->addChild(ScaleZoomslider);
	//ScaleZoomslider->setEnabled(false);
	
	m_bgScaleLabel = Label::createWithTTF("Thu phóng(0)", _language_FontPath, 20);
	m_bgScaleLabel->setAnchorPoint(ccp(1.0f, 0));
	m_bgScaleLabel->enableOutline(Color4B::BLACK,1);
	m_bgScaleLabel->setPosition(ccp(-20, 15)); // Điều chỉnh vị trí sao cho phù hợp (ở đây đặt ngay phía trên slider)
	m_bgScaleLabel->setString(CCString::createWithFormat("Thu phóng(%.0f%)", _ScaleZoom * 100)->getCString());  
	ScaleZoomslider->addChild(m_bgScaleLabel);
	ScaleZoomslider->setVisible(false);
 
 	//Limit_FPS_GAME
	ControlSlider* Limit_FPSslider = ControlSlider::create("slider/slider_bg.png", "slider/slider_bar.png", "slider/slider_ball.png", "slider/slider_ball.png");
	Limit_FPSslider->setAnchorPoint(ccp(0.5f, 1.0f));
	Limit_FPSslider->setMinimumValue(30.0f); // Sets the min value of range
	Limit_FPSslider->setMaximumValue(90.0f); // Sets the max value of range
	Limit_FPSslider->setScale(0.7f); 
	n_SettingFile.GetFloat("AAAA", "LimitFPS", 60.0f, &_LimitFPS);
	Limit_FPSslider->setValue(_LimitFPS);
	Limit_FPSslider->setPosition(ccp(330, 400 - 50 * 3));
	Limit_FPSslider->setTag(4); 
	Limit_FPSslider->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiOptions::valueChanged), Control::EventType::VALUE_CHANGED);
	ParentNode_Task->addChild(Limit_FPSslider);
	
	m_bgLimit_FPS_Label = Label::createWithTTF("FPS GAME(0)", _language_FontPath, 20);
	m_bgLimit_FPS_Label->setAnchorPoint(ccp(1.0f, 0));
	m_bgLimit_FPS_Label->enableOutline(Color4B::BLACK,1);
	m_bgLimit_FPS_Label->setPosition(ccp(-20, 15)); // Điều chỉnh vị trí sao cho phù hợp (ở đây đặt ngay phía trên slider)
	//m_bgLimit_FPS_Label->setString(CCString::createWithFormat("FPS GAME(%d)", _LimitFPS * 100)->getCString());  
	m_bgLimit_FPS_Label->setString(StringUtils::format("FPS GAME(%d)", static_cast<int>(_LimitFPS)));
	Limit_FPSslider->addChild(m_bgLimit_FPS_Label);
 
	//do sang
	/*ControlSlider* Brightnessslider = ControlSlider::create("slider/slider_bg.png", "slider/slider_bar.png", "slider/slider_ball.png", "slider/slider_ball.png");
	Brightnessslider->setAnchorPoint(ccp(0.5f, 1.0f));
	Brightnessslider->setMinimumValue(0.00f); // Sets the min value of range
	Brightnessslider->setMaximumValue(2.00f); // Sets the max value of range
	n_SettingFile.GetFloat("AAAA", "Brightness", 1.25f, &nBrightness);
	Brightnessslider->setValue(nBrightness);
	Brightnessslider->setPosition(ccp(325, 187 + 83 * 2));
	Brightnessslider->setTag(4);
	Brightnessslider->addTargetWithActionForControlEvents(this, cccontrol_selector(KuiOptions::valueChanged), Control::EventType::VALUE_CHANGED);
	ParentNode_Task->addChild(Brightnessslider);*/




	// Tải texture từ file (hoặc có thể texture đã có sẵn)
	CCTexture2D* normalItem = NULL;
	CCTexture2D* selectedItem = NULL;
	normalItem = CCTextureCache::sharedTextureCache()->addImage("ui/checkbox/001.png");
	selectedItem = CCTextureCache::sharedTextureCache()->addImage("ui/checkbox/002.png");

	CCMenuItemToggle* checkboxToggle_Hide_NPC = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Hide_NPC->setPosition(ccp(550,380));
	checkboxToggle_Hide_NPC->setTag(BOX_TAG_HIDE_NPC);
	// Lấy giá trị cài đặt ban đầu (0: chưa chọn, 1: đã chọn)
	n_SettingFile.GetInteger("BBBB", "IsHideNPC", 0, &nisOpen);
	nIsHideNpc = nisOpen;
	checkboxToggle_Hide_NPC->CheckButton(nisOpen);  // Index 0: chưa chọn, index 1: đã chọn
	Label* checkbox_Hide_NPC_Label = Label::createWithTTF("ẩn npc", _language_FontPath, 14);
	checkbox_Hide_NPC_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Hide_NPC_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Hide_NPC_Label->setPosition(ccp(40, 7));
	checkboxToggle_Hide_NPC->addChild(checkbox_Hide_NPC_Label);
	
	//ẩn người chơi
	CCMenuItemToggle* checkboxToggle_Hide_Player = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Hide_Player->setPosition(ccp(550,380 - 40));
	checkboxToggle_Hide_Player->setTag(BOX_TAG_HIDE_PLAYER);
	n_SettingFile.GetInteger("BBBB", "IsHidePlayer", 0, &nisOpen);
	nIsHidePlayer = nisOpen;
	checkboxToggle_Hide_Player->CheckButton(nisOpen);
	Label* checkbox_Hide_Player_Label = Label::createWithTTF("ẩn người chơi", _language_FontPath, 14);
	checkbox_Hide_Player_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Hide_Player_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Hide_Player_Label->setPosition(ccp(40, 7));
	checkboxToggle_Hide_Player->addChild(checkbox_Hide_Player_Label);
	
	//ẩn tên nhân vật
	CCMenuItemToggle* checkboxToggle_Hide_Name = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Hide_Name->setPosition(ccp(550,380 - 40 * 2));
	checkboxToggle_Hide_Name->setTag(BOX_TAG_HIDE_NAME);
	n_SettingFile.GetInteger("BBBB", "IsHideName", 0, &nisOpen);
	nIsHideName = nisOpen;
	checkboxToggle_Hide_Name->CheckButton(nisOpen);
	Label* checkbox_Hide_Name_Label = Label::createWithTTF("ẩn tên nhân vật", _language_FontPath, 14);
	checkbox_Hide_Name_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Hide_Name_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Hide_Name_Label->setPosition(ccp(40, 7));
	checkboxToggle_Hide_Name->addChild(checkbox_Hide_Name_Label);
	
	//kỹ năng ẩn
	CCMenuItemToggle* checkboxToggle_Hide_Skill = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Hide_Skill->setPosition(ccp(550,380 - 40 * 3));
	checkboxToggle_Hide_Skill->setTag(BOX_TAG_HIDE_MISSLE);
	n_SettingFile.GetInteger("BBBB", "IsHideMis", 0, &nisOpen);
	nIsHideMis = nisOpen;
	checkboxToggle_Hide_Skill->CheckButton(nisOpen);
	Label* checkbox_Hide_Skill_Label = Label::createWithTTF("ẩn kỹ năng", _language_FontPath, 14);
	checkbox_Hide_Skill_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Hide_Skill_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Hide_Skill_Label->setPosition(ccp(40, 7));
	checkboxToggle_Hide_Skill->addChild(checkbox_Hide_Skill_Label);
	
	//ẩn cây cối và nhà
	CCMenuItemToggle* checkboxToggle_Hide_HouseAndTree = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Hide_HouseAndTree->setPosition(ccp(550,380 - 40 * 4));
	checkboxToggle_Hide_HouseAndTree->setTag(BOX_TAG_HIDE_HOME_TREE);
	n_SettingFile.GetInteger("BBBB", "IsHideHouseAndTree", 0, &nisOpen);
	nIsHideTreeAndBuilding = nisOpen;
	checkboxToggle_Hide_HouseAndTree->CheckButton(nisOpen);
	Label* checkbox_Hide_HouseAndTree_Label = Label::createWithTTF("ẩn nhà và cây", _language_FontPath, 14);
	checkbox_Hide_HouseAndTree_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Hide_HouseAndTree_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Hide_HouseAndTree_Label->setPosition(ccp(40, 7));
	checkboxToggle_Hide_HouseAndTree->addChild(checkbox_Hide_HouseAndTree_Label);
	



	//người chơi giống nhau
	CCMenuItemToggle* checkboxToggle_Hide_SamePlayer = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Hide_SamePlayer->setPosition(ccp(750,380));
	checkboxToggle_Hide_SamePlayer->setTag(BOX_TAG_SAME_PLAYER);
	n_SettingFile.GetInteger("BBBB", "IsShowSamePlayer", 0, &nisOpen);
	nIsShowSamePlayer = nisOpen;
	checkboxToggle_Hide_SamePlayer->CheckButton(nisOpen);
	Label* checkbox_Hide_SamePlayer_Label = Label::createWithTTF("Người chơi giống nhau", _language_FontPath, 14);
	checkbox_Hide_SamePlayer_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Hide_SamePlayer_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Hide_SamePlayer_Label->setPosition(ccp(40, 7));
	checkboxToggle_Hide_SamePlayer->addChild(checkbox_Hide_SamePlayer_Label);

	//kỹ năng giống nhau
	CCMenuItemToggle* checkboxToggle_Same_Skill = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Same_Skill->setPosition(ccp(750,380 - 40));
	checkboxToggle_Same_Skill->setTag(BOX_TAG_SAME_SKILL);
	n_SettingFile.GetInteger("BBBB", "IsShowSameSkill", 0, &nisOpen);
	nIsShowSameMissle = nisOpen;
	checkboxToggle_Same_Skill->CheckButton(nisOpen);
	Label* checkbox_Same_Skill_Label = Label::createWithTTF("Kỹ năng giống nhau", _language_FontPath, 14);
	checkbox_Same_Skill_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Same_Skill_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Same_Skill_Label->setPosition(ccp(40, 7));
	checkboxToggle_Same_Skill->addChild(checkbox_Same_Skill_Label);
	
	//Tự khởi động auto play
	CCMenuItemToggle* checkboxToggle_Open_Auto_Play = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Open_Auto_Play->setPosition(ccp(750,380 - 40 * 2));
	checkboxToggle_Open_Auto_Play->setTag(BOX_TAG_AUTO_PLAY);
	n_SettingFile.GetInteger("BBBB", "IsOpenAutoPlay", 0, &nisOpen);
	nIsOpenAutoPlay = nisOpen;
	checkboxToggle_Open_Auto_Play->CheckButton(nisOpen);
	Label* checkbox_Open_Auto_Play_Label = Label::createWithTTF("Tự khởi động Auto Play", _language_FontPath, 14);
	checkbox_Open_Auto_Play_Label->setAnchorPoint(ccp(0, 0));
	checkbox_Open_Auto_Play_Label->enableOutline(Color4B::BLACK,1);
	checkbox_Open_Auto_Play_Label->setPosition(ccp(40, 7));
	checkboxToggle_Open_Auto_Play->addChild(checkbox_Open_Auto_Play_Label);
	

	

	CCMenuItemToggle* checkboxToggle_Test = CCMenuItemToggle::createCheckboxToggle(this,menu_selector(KuiOptions::checkboxValueChanged), normalItem, selectedItem);
	checkboxToggle_Test->setPosition(ccp(550,380 - 40 * 5));
	checkboxToggle_Test->setTag(15);
	Label* checkboxToggle_Test_Label = Label::createWithTTF("Test GM", _language_FontPath, 14);
	checkboxToggle_Test_Label->setAnchorPoint(ccp(0, 0));
	checkboxToggle_Test_Label->enableOutline(Color4B::BLACK,1);
	checkboxToggle_Test_Label->setPosition(ccp(40, 7));
	checkboxToggle_Test->addChild(checkboxToggle_Test_Label);
	checkboxToggle_Test->setVisible(false);
  
	// Tạo CCMenu chứa checkbox và thêm vào ParentNode_Task
	CCMenu* menu = CCMenu::create(checkboxToggle_Hide_NPC, checkboxToggle_Hide_Name, checkboxToggle_Hide_HouseAndTree, checkboxToggle_Hide_Player,
	checkboxToggle_Hide_SamePlayer, checkboxToggle_Same_Skill, checkboxToggle_Hide_Skill, checkboxToggle_Test, checkboxToggle_Open_Auto_Play, NULL);
	menu->setPosition(CCPointZero);  // Vị trí của menu được đặt là (0,0) để vị trí của các item được tính chính xác
	ParentNode_Task->addChild(menu, 1);

	n_SettingFile.Clear();
}

void KuiOptions::checkboxValueChanged(CCObject* sender)
{
    // Gọi lại valueChanged với Control::EventType mặc định VALUE_CHANGED
    valueChanged(sender, Control::EventType::VALUE_CHANGED);
}

//g_SubWorldSet.m_cMusic.
void KuiOptions::valueChanged(CCObject* sender, Control::EventType controlEvent)
{
	ControlSlider* pSlider = (ControlSlider*)sender;

	n_SettingFile.Load("jx50ai/Setting.ini", 0, TRUE);

	// Change value of label.
	if (pSlider->getTag() == 1)
	{
		m_bgSoundLabel->setString(CCString::createWithFormat("Âm thanh(%.0f%)", pSlider->getValue() * 100)->getCString());  
		if (__pSound)
			__pSound->setEffectsVolume(pSlider->getValue());
 
		//else
		//	SoundManager::GetInstance()->MyPlaySound(m_szSoundName);

		g_SubWorldSet.m_cMusic.SetGameVolume(pSlider->getValue());

		_soundVolume = pSlider->getValue();
		
		n_SettingFile.WriteFloat("AAAA", "SoundEffect", _soundVolume);
		n_SettingFile.Save("jx50ai/Setting.ini");
		n_SettingFile.Clear();
		return;
	}
	if (pSlider->getTag() == 2)
	{
		m_bgMusicLabel->setString(CCString::createWithFormat("Nhạc nền(%.0f%)", pSlider->getValue() * 100)->getCString());  
		if (__pSound)
			__pSound->setBackgroundMusicVolume(pSlider->getValue());

		if (__sound_model == SOUND_MODEL_NOR)
		{

		}

		_musicVolume = pSlider->getValue();

		n_SettingFile.WriteFloat("AAAA", "MusicSound", _musicVolume);
		n_SettingFile.Save("jx50ai/Setting.ini");
		n_SettingFile.Clear();
		return;
	}
	if (pSlider->getTag() == 3)
	{
		//GLProgramState::getOrCreateWithGLProgramName(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_brightness", pSlider->getValue());//����
		
		
		//float zoomValue = pSlider->getValue();
		//Director::getInstance()->setContentScaleFactor(zoomValue);
		
		
		// Lưu kích thước gốc
		/*static cocos2d::Size originalSize = cocos2d::Size(1040, (1040 * 0.58));

		float zoomValue = pSlider->getValue(); // Giá trị từ thanh trượt (ví dụ: 0.5 - 2.0)
	
		// Nếu muốn reset về kích thước ban đầu khi giá trị là 1.0
		cocos2d::Size newSize;
		if (zoomValue == 1.0f)
		{
			newSize = originalSize; // Quay về kích thước gốc
		}
		else
		{
			newSize = cocos2d::Size(originalSize.width * zoomValue, originalSize.height * zoomValue);
		}

		// Cập nhật thiết lập độ phân giải
		Director::getInstance()->getOpenGLView()->setDesignResolutionSize(
			newSize.width, 
			newSize.height, 
			ResolutionPolicy::EXACT_FIT
		);*/

		float zoomValue = pSlider->getValue();

		g_GameWorld->scaleKgameWorld(zoomValue);

		m_bgScaleLabel->setString(CCString::createWithFormat("Thu phóng(%.0f%)", pSlider->getValue() * 100)->getCString());  
		n_SettingFile.WriteFloat("AAAA", "ScaleZoom", pSlider->getValue());
		n_SettingFile.Save("jx50ai/Setting.ini");
		n_SettingFile.Clear();
		return;
	}
	
	if (pSlider->getTag() == 4)
	{
		//GLProgramState::getOrCreateWithGLProgramName(GLProgram::SHADER_NAME_POSITION_TEXTURE_COLOR_NO_MVP)->setUniformFloat("u_brightness", pSlider->getValue());//����
		
        _LimitFPS = pSlider->getValue(); // Lấy giá trị từ slider

        // Giới hạn giá trị hợp lý
        if (_LimitFPS < 30.0f) _LimitFPS = 30.0f;
        if (_LimitFPS > 120.0f) _LimitFPS = 120.0f;

        // Cập nhật giới hạn FPS trong Director
        Director::getInstance()->setAnimationInterval(1.0f / _LimitFPS);
		
        // Cập nhật hiển thị nhãn FPS
        m_bgLimit_FPS_Label->setString(StringUtils::format("FPS GAME(%d)", static_cast<int>(_LimitFPS)));
		
		n_SettingFile.WriteFloat("AAAA", "LimitFPS", pSlider->getValue());
		n_SettingFile.Save("jx50ai/Setting.ini");
		n_SettingFile.Clear();
		return;
	}
	
	

	
	CCMenuItemToggle* pSwitchToggle = (CCMenuItemToggle*)sender;

		switch (pSwitchToggle->getTag())
		{
			case BOX_TAG_HIDE_NPC:
					n_SettingFile.WriteInteger("BBBB", "IsHideNPC", pSwitchToggle->IsButtonChecked());
					nIsHideNpc = pSwitchToggle->IsButtonChecked();
				break;
			case BOX_TAG_HIDE_PLAYER:// hide player
					n_SettingFile.WriteInteger("BBBB", "IsHidePlayer", pSwitchToggle->getSelectedIndex());
					nIsHidePlayer = pSwitchToggle->getSelectedIndex();
				break;
			case BOX_TAG_HIDE_NAME: // Same missle display
					n_SettingFile.WriteInteger("BBBB", "IsHideName", pSwitchToggle->getSelectedIndex());
					nIsHideName = pSwitchToggle->getSelectedIndex();
				break;
			case BOX_TAG_HIDE_MISSLE: // hide missle display
					n_SettingFile.WriteInteger("BBBB", "IsHideMis", pSwitchToggle->getSelectedIndex());
					nIsShowSameMissle = pSwitchToggle->getSelectedIndex();
				break;
			case BOX_TAG_HIDE_HOME_TREE:
				n_SettingFile.WriteInteger("BBBB", "IsHideHouseAndTree", pSwitchToggle->getSelectedIndex());
				nIsHideTreeAndBuilding = pSwitchToggle->getSelectedIndex();
				//_ScenePlace.SetClearMap(pSwitch->isOn());
				//	CCTextureCache::sharedTextureCache()->removeUnusedTextures();
				//	CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();
				break;
			case BOX_TAG_SAME_PLAYER: // Same player display
					n_SettingFile.WriteInteger("BBBB", "IsShowSamePlayer", pSwitchToggle->getSelectedIndex());
					nIsShowSamePlayer = pSwitchToggle->getSelectedIndex();
				break;
			case BOX_TAG_SAME_SKILL: // Same missle display
					n_SettingFile.WriteInteger("BBBB", "IsShowSameSkill", pSwitchToggle->getSelectedIndex());
					nIsShowSameMissle = pSwitchToggle->getSelectedIndex();
				break;
			case BOX_TAG_AUTO_PLAY:
					n_SettingFile.WriteInteger("BBBB", "IsOpenAutoPlay", pSwitchToggle->getSelectedIndex());
					nIsOpenAutoPlay = pSwitchToggle->getSelectedIndex();
				break;
			case 15:
					if (pSwitchToggle->IsButtonChecked())
					{
						CCTextureCache::sharedTextureCache()->removeUnusedTextures();
						ccMessageBox_new("Fix giai phong bo nho");
						//CCAnimationCache::sharedAnimationCache()->removeAllAnimation();
						//CCSpriteFrameCache::sharedSpriteFrameCache()->removeUnusedSpriteFrames();
						//CocosDenshion::SimpleAudioEngine::getInstance()->pauseBackgroundMusic();
					}
					else
					{
						//CocosDenshion::SimpleAudioEngine::getInstance()->resumeBackgroundMusic();
					} 
                break;
			default:
				break;
		}
	
	n_SettingFile.Save("jx50ai/Setting.ini");
	n_SettingFile.Clear();
}

void KuiOptions::setcoloseButton(CCObject* callbackListener, SEL_CallFuncN callfun)
{
	m_callbackListener = callbackListener;
	m_callfun = callfun;

	CCMenuItemImage * delConfirm = CCMenuItemImage::create("ui/textbg_1.png", "ui/textbg_2.png", this, menu_selector(KuiOptions::delConfigCallBackFunc));
	Label *delConfirmLabel = Label::create("Xóa các thiết đặt", _language_FontPath, 14);
	delConfirmLabel->setAnchorPoint(ccp(0.5, 0.5));
	delConfirmLabel->enableOutline(Color4B::BLACK,1);
	delConfirmLabel->setPosition(ccp(delConfirm->getContentSize().width / 2,delConfirm->getContentSize().height / 2));
	delConfirm->addChild(delConfirmLabel,1); 

	CCMenuItemImage * closeConfirm = CCMenuItemImage::create("ui/textbg_1.png", "ui/textbg_2.png", this, menu_selector(KuiOptions::leaveCallBackFunc));
	Label *closeConfirmLabel = Label::create("Đóng lại", _language_FontPath, 14);
	closeConfirmLabel->setAnchorPoint(ccp(0.5, 0.5));
	closeConfirmLabel->enableOutline(Color4B::BLACK,1);
	closeConfirmLabel->setPosition(ccp(closeConfirm->getContentSize().width / 2,closeConfirm->getContentSize().height / 2));
	closeConfirm->addChild(closeConfirmLabel,1); 

	CCMenuItemImage * uythacConfirm = CCMenuItemImage::create("ui/textbg_1.png", "ui/textbg_2.png", this, menu_selector(KuiOptions::btnUyThacBackFunc));
	Label *uythacConfirmLabel = Label::create("Rời mạng ủy thác", _language_FontPath, 14);
	uythacConfirmLabel->setAnchorPoint(ccp(0.5, 0.5));
	uythacConfirmLabel->enableOutline(Color4B::BLACK,1);
	uythacConfirmLabel->setPosition(ccp(uythacConfirm->getContentSize().width / 2,uythacConfirm->getContentSize().height/ 2));
	uythacConfirm->addChild(uythacConfirmLabel,1);

	CCMenuItemImage * logoutConfirm = CCMenuItemImage::create("ui/textbg_1.png", "ui/textbg_2.png", this, menu_selector(KuiOptions::btnLogoutBackFunc));
	Label *logoutConfirmLabel = Label::create("Đăng xuất", _language_FontPath, 14);
	logoutConfirmLabel->setAnchorPoint(ccp(0.5, 0.5));
	logoutConfirmLabel->enableOutline(Color4B::BLACK,1);
	logoutConfirmLabel->setPosition(ccp(logoutConfirm->getContentSize().width / 2, logoutConfirm->getContentSize().height / 2));
	logoutConfirm->addChild(logoutConfirmLabel,1);

	if (isInGame)
	{
		CCMenu* menu = CCMenu::create(delConfirm,uythacConfirm,logoutConfirm,closeConfirm, NULL);
		menu->alignItemsHorizontally(); 
		menu->alignItemsHorizontallyWithPadding(11);
		menu->setAnchorPoint(ccp(0, 0));
		menu->setPosition(ccp(m_size.width / 2, 70));
		ParentNode_Task->addChild(menu);
	}
	else
	{
		CCMenu* menu = CCMenu::create(closeConfirm, NULL);
		menu->alignItemsHorizontally(); 
		menu->alignItemsHorizontallyWithPadding(11);
		menu->setAnchorPoint(ccp(0, 0));
		menu->setPosition(ccp(m_size.width / 2 + 350, 70));
		ParentNode_Task->addChild(menu);
	}
}

void KuiOptions::delConfigCallBackFunc(CCObject* pSender)
{
	if (!g_pCoreShell || !g_GameWorld) return;
	
	//ccMessageBox_new("Đã xóa các thiết lập!","Warning");
	
	n_SettingFile.Load("jx50ai/Setting.ini", 0, TRUE);
		if (__pSound)
			__pSound->setEffectsVolume(0.5f);
		g_SubWorldSet.m_cMusic.SetGameVolume(0.5f);
		n_SettingFile.WriteFloat("AAAA", "SoundEffect", 0.5f);

		if (__pSound)
			__pSound->setBackgroundMusicVolume(0.5f);

		if (__sound_model == SOUND_MODEL_NOR)
		{
		}
		n_SettingFile.WriteFloat("AAAA", "MusicSound", 0.5f);
		n_SettingFile.WriteFloat("AAAA", "ScaleZoom", 0.75f); 
		n_SettingFile.WriteFloat("AAAA", "LimitFPS", 60.0f); 
	
		
	n_SettingFile.WriteInteger("BBBB", "IsHideNPC", 0);
	n_SettingFile.WriteInteger("BBBB", "IsHidePlayer", 0);
	n_SettingFile.WriteInteger("BBBB", "IsHideName", 0); // an ten
	n_SettingFile.WriteInteger("BBBB", "IsHideMis", 0); // an ky nang
	n_SettingFile.WriteInteger("BBBB", "IsHideHouseAndTree", 0);
	n_SettingFile.WriteInteger("BBBB", "IsShowSamePlayer", 0);
	n_SettingFile.WriteInteger("BBBB", "IsShowSameSkill", 0);
	n_SettingFile.WriteInteger("BBBB", "IsOpenAutoPlay", 0);
	
	n_SettingFile.Save("jx50ai/Setting.ini");
	n_SettingFile.Clear();
	
	
	KIniFile accinfo;
	if (accinfo.Load(ACC_FILE_PATH, true)) {
		int nPlayerId = g_FileName2Id(Npc[Player[CLIENT_PLAYER_INDEX].m_nIndex].Name);

		// Reset skill chính
		char szKeyMain[64];
		t_sprintf(szKeyMain, "skill_%u", nPlayerId);
		accinfo.WriteInteger(szKeyMain, "left", 0);
		accinfo.WriteInteger(szKeyMain, "genre", 0);
		accinfo.WriteString(szKeyMain, "path", "");

		// Reset kỹ năng phụ
		for (int i = 0; i < MAX_FUZHUSKILL_COUNT; i++) {
			char szKeySub[64];
			t_sprintf(szKeySub, "skill_%u_%d", nPlayerId, i);
			accinfo.WriteInteger(szKeySub, "right", 0);
			accinfo.WriteInteger(szKeySub, "genre_p", 0);
			accinfo.WriteString(szKeySub, "path_p", "");
		}
		accinfo.Save(ACC_FILE_PATH);
		accinfo.Clear();
	}
	leaveCallBackFunc(NULL);	
	
	if (g_GameWorld)
		g_GameWorld->KickOutGame();

}

void KuiOptions::btnUyThacBackFunc(CCObject* pSender)
{
	if (!g_pCoreShell || !g_GameWorld) return;

	if (g_pCoreShell)
		g_pCoreShell->OperationRequest(GOI_LIXIAN, 0, 0);  //������������
	leaveCallBackFunc(NULL);
}

void KuiOptions::btnLogoutBackFunc(CCObject* pSender)
{
	if (!g_pCoreShell || !g_GameWorld) return;

	if (g_GameWorld)
		g_GameWorld->_quitGame();
	leaveCallBackFunc(NULL);
}

void KuiOptions::leaveCallBackFunc(CCObject* pSender)
{
	buttonCallBackFunc(pSender);
}

void KuiOptions::buttonCallBackFunc(CCObject* pSender)
{
	CCNode* node = NULL;
	if (pSender)
		node = dynamic_cast<CCNode*>(pSender);
	//node->setTag(3000);//
	if (m_callfun && m_callbackListener)
		(m_callbackListener->*m_callfun)(node);

	this->removeFromParent();
}

void KuiOptions::closePopLayer(CCObject* pSender)
{
	this->removeFromParent();
}

CCRect KuiOptions::getRect(CCNode* pNode, int i)
{
	CCRect  rc;
	rc.origin = pNode->getPosition(); 
	//visibleSize
	rc.size = pNode->getContentSize();

	rc.origin.x = m_origin.x - m_size.width / 2 + rc.origin.x; 
	rc.origin.y = m_origin.y - m_size.height / 2 + rc.origin.y;    //- rc.origin.y

	return rc;
}

void KuiOptions::onTouchEnded(CCTouch* pTouch, CCEvent* pEvent)
{
	if (!m_bScrolling) return;
	m_bScrolling = false;

	//__loopTime = MAX_LOOP_TIME;
}

void KuiOptions::onTouchMoved(CCTouch* pTouch, CCEvent* pEvent)
{
	if (!m_bScrolling || !__isCanMove) return;
	//CCPoint point = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	//CCPoint diff = ccpSub(point, m_lastPoint);                  //����ͼƬ��λ��
	//ParentNode_Task->setPosition(ccpAdd(ParentNode_Task->getPosition(), diff));
	//m_origin = ParentNode_Task->getPosition();
	//m_lastPoint = point;
}
//��������onTouchBegan������true
bool KuiOptions::onTouchBegan(CCTouch* pTouch, CCEvent* pEvent)
{
	CCPoint point = ParentNode_Task->convertToNodeSpace(CCDirector::sharedDirector()->convertToGL(pTouch->getLocationInView()));
	CCRect rect = CCRectMake(0, 0, m_size.width/*ParentNode_Task->getContentSize().width*/, m_size.height/* ParentNode_Task->getContentSize().height*/);
	m_bScrolling = rect.containsPoint(point); 
	m_lastPoint = point;
	return true;
}

void KuiOptions::update(float delta)
{
	//ccMessageBox_new("����ѭ��","update");
	if (isOpen && g_pCoreShell)
	{
	}
}

void KuiOptions::draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags)
{
	//ccMessageBox_new("����ѭ��","draw");
}
