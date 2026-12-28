#ifndef __StrokeLabel__
#define __StrokeLabel__

#include "cocos2d.h"
#include "cocos-ext.h"

//USING_NS_CC;
using namespace cocos2d;
using namespace cocos2d::extension;
using namespace std;

//#include "CCLabelTTFLoader.h"
 
class StrokeLabel : public virtual LabelTTF, public virtual cocos2d::Sprite
{
    
private:
    
	/**
     *  更新Shader程序
     */
    void updateShaderProgram(bool m_isOpen);

	bool init(const std::string& content, const std::string& fontName, float fontSize,CCSize dimensions,  CCTextAlignment hAlignment, const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize,bool m_isOpen);
	/**
     *  初始化描边字
     *
     *  @param content     文本内容
     *  @param fontName    字体
     *  @param fontSize    字号
     *  @param textColor   文本颜色
     *  @param strokeColor 描边颜色
     *  @param strokeSize  描边宽度
     *
     *  @return true: 初始化成功 false: 初始化失败
     */
    bool initWithAttribute(const std::string& content, const std::string& fontName, float fontSize, const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize,bool m_isOpen=false);
    

    //描边宽度
    float m_strokeSize;
    
    //描边效果颜色
	ccColor3B m_outlineColor;
    ccColor4B m_effectColor;
    ccColor4F m_effectColorF;
    
    //文本颜色
    ccColor4F m_textColorF;
    ccColor4B m_textColor;
    
    //描边颜色值，传入shader的全局变量
    GLuint m_uniformEffectColor;
    GLuint m_uniformOutlineSize;
	GLuint m_uniformOutlineColor;
	GLuint m_uniformTextureSize;

    bool isOpen;
public:
    
#pragma mark <构造 && 析构>
    
    StrokeLabel();
    ~StrokeLabel();
    
#pragma mark <创建 && 初始化>
   
    /**
     *  创建描边字
     *
     *  @param content     文本内容
     *  @param fontName    字体
     *  @param fontSize    字号
     *  @param textColor   文本颜色
     *  @param strokeColor 描边颜色
     *  @param strokeSize  描边宽度
     *
     *  @return 描边字
     */
    static StrokeLabel* createWithAttribute(const std::string& content, const std::string& fontName, float fontSize, const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize=0.1,bool m_isOpen=true);
    
    static  StrokeLabel* create_(const std::string& content, const std::string& fontName, float fontSize,CCSize dimensions,  CCTextAlignment hAlignment,const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize=0.1,bool m_isOpen=true);

    /**
     *  绘制
     */
    virtual void draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
};
 
#endif /* defined(__StrokeLabel__) */
