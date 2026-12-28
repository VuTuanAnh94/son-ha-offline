#include "engine/KbugInfo.h"
#include "gamecore/KCore.h"
#include "StrokeLabel.h"
#include "engine/CXmlStream.h"
#include "engine/KIniFile.h"
#include "gamecore/CoreShell.h"
//#include "engine/KPalette.h"
#include "engine/KCodec.h"
#include "engine/KCodecLzo.h"
#include "engine/KFile.h"
#include "engine/KFilePath.h"
#include "engine/KList.h"
#include "engine/KMemBase.h"
#include "engine/KMemClass.h"
#include "engine/KMemStack.h"
#include "engine/KNode.h"
#include "engine/KPakFile.h"
#include "engine/KStrBase.h"
#include "engine/KPakList.h"
#include "engine/XPackFile.h"

extern iCoreShell*	g_pCoreShell;
#include <list>
USING_NS_CC;

 
StrokeLabel::StrokeLabel()
: m_strokeSize(0)
, m_uniformEffectColor(0)
, isOpen(false){
    
}
 
StrokeLabel::~StrokeLabel() {
    
}
 
long long int getNowTime() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    long long int nowTime = ((long long int)tv.tv_sec) * 1000 + tv.tv_usec / 1000;
    return nowTime;
}
 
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
StrokeLabel* StrokeLabel::createWithAttribute(const std::string& content, const std::string& fontName, float fontSize, const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize,bool m_isOpen) {
    StrokeLabel *pRet = new StrokeLabel();

	if  (pRet)
		pRet ->isOpen = m_isOpen;

    if (pRet && pRet->initWithAttribute(content,fontName,fontSize,textColor,strokeColor,strokeSize,m_isOpen)) {
        pRet->autorelease();
        return pRet;
    }
    
    CC_SAFE_DELETE(pRet);
    return NULL;
}
 
StrokeLabel* StrokeLabel::create_(const std::string& content, const std::string& fontName, float fontSize,CCSize dimensions,  CCTextAlignment hAlignment,const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize,bool m_isOpen) {
	
	StrokeLabel *pRet = new StrokeLabel();
	if  (pRet)
		pRet ->isOpen = m_isOpen;

	if (pRet && pRet->init(content,fontName,fontSize,dimensions,hAlignment,textColor,strokeColor,strokeSize,m_isOpen)) {
		pRet->autorelease();
		return pRet;
	}

	CC_SAFE_DELETE(pRet);
	return NULL;
}


bool StrokeLabel::init(const std::string& content, const std::string& fontName, float fontSize,CCSize dimensions,  CCTextAlignment hAlignment, const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize,bool m_isOpen) {

	if (!LabelTTF::initWithString(content.c_str(), fontName.c_str(), fontSize,dimensions,hAlignment)) {
		return false;
	}

	m_textColor = ccc4(textColor.r, textColor.g, textColor.b, 255);
	m_textColorF.r = m_textColor.r / 255.0f;
	m_textColorF.g = m_textColor.g / 255.0f;
	m_textColorF.b = m_textColor.b / 255.0f;
	m_textColorF.a = m_textColor.a / 255.0f;

	m_effectColor = ccc4(strokeColor.r, strokeColor.g, strokeColor.b, 255);
	m_effectColorF.r = m_effectColor.r / 255.0f;
	m_effectColorF.g = m_effectColor.g / 255.0f;
	m_effectColorF.b = m_effectColor.b / 255.0f;
	m_effectColorF.a = m_effectColor.a / 255.0f;

	m_outlineColor = strokeColor;
	m_strokeSize   = strokeSize;

	this->setColor(textColor);

	this->updateShaderProgram(m_isOpen);

	return true;
}

/**  pdescLabel = CCLabelTTF::create(UTEXT(strSeries,1).c_str(),UI_GAME_FONT_DEFAULT, 12,CCSizeMake(0,0),kCCTextAlignmentCenter);//Arial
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
bool StrokeLabel::initWithAttribute(const std::string& content, const std::string& fontName, float fontSize, const ccColor3B& textColor, const ccColor3B& strokeColor, float strokeSize,bool m_isOpen) {
    
    if (!LabelTTF::initWithString(content.c_str(), fontName.c_str(), fontSize)) {
        return false;
    }
    
    m_textColor = ccc4(textColor.r, textColor.g, textColor.b, 255);
    m_textColorF.r = m_textColor.r / 255.0f;
    m_textColorF.g = m_textColor.g / 255.0f;
    m_textColorF.b = m_textColor.b / 255.0f;
    m_textColorF.a = m_textColor.a / 255.0f;
    
    m_effectColor = ccc4(strokeColor.r, strokeColor.g, strokeColor.b, 255);
    m_effectColorF.r = m_effectColor.r / 255.0f;
    m_effectColorF.g = m_effectColor.g / 255.0f;
    m_effectColorF.b = m_effectColor.b / 255.0f;
    m_effectColorF.a = m_effectColor.a / 255.0f;
    
	m_outlineColor = strokeColor;
	m_strokeSize   = strokeSize;

    this->setColor(textColor);
   
    this->updateShaderProgram(m_isOpen);
 
    return true;
}
 
/**
 *  更新Shader程序
 */
void StrokeLabel::updateShaderProgram(bool m_isOpen) {

    CCGLProgram* pProgram = new CCGLProgram();
	const GLchar* fragmentSource;
	if  (m_isOpen)
	    fragmentSource = ccPositionTextureColorStroke_frag;//(GLchar*)CCString::createWithContentsOfFile(CCFileUtils::sharedFileUtils()->fullPathForFilename("Label_outline1.frag").c_str())->getCString();
	else
		fragmentSource = ccPositionTextureColor_frag;

    pProgram->initWithVertexShaderByteArray(ccPositionTextureColor_vert, fragmentSource);

    setShaderProgram(pProgram);
    pProgram->release();
    
    CHECK_GL_ERROR_DEBUG();
    
    getShaderProgram()->addAttribute(kCCAttributeNamePosition, kCCVertexAttrib_Position);
    getShaderProgram()->addAttribute(kCCAttributeNameColor, kCCVertexAttrib_Color);
    getShaderProgram()->addAttribute(kCCAttributeNameTexCoord, kCCVertexAttrib_TexCoords);
    
    CHECK_GL_ERROR_DEBUG();
    
    getShaderProgram()->link();
    
    CHECK_GL_ERROR_DEBUG();
    
    getShaderProgram()->updateUniforms();
    
    m_uniformEffectColor = glGetUniformLocation(getShaderProgram()->getProgram(), "u_effectColor");
	m_uniformTextureSize = glGetUniformLocation(getShaderProgram()->getProgram(), "textureSize");

	m_uniformOutlineColor = glGetUniformLocation(getShaderProgram()->getProgram(), "outlineColor");
	m_uniformOutlineSize = glGetUniformLocation(getShaderProgram()->getProgram(), "outlineSize");
}
 
void StrokeLabel::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags);
{
    
//    //long long int startTime = getNowTime();
//
//    CC_PROFILER_START_CATEGORY(kCCProfilerCategorySprite, "CCSprite - draw");
//    
//    //CCAssert(!m_pobBatchNode, "If CCSprite is being rendered by CCSpriteBatchNode, CCSprite#draw SHOULD NOT be called");
//    
//    CC_NODE_DRAW_SETUP();
//    
//    ccGLBlendFunc( m_sBlendFunc.src, m_sBlendFunc.dst );
//    
//    getShaderProgram()->use();
//    
//    //设置描边颜色
//	if  (isOpen)
//	{
//      getShaderProgram()->setUniformLocationWith4f(m_uniformEffectColor,
//                                            m_effectColorF.r, m_effectColorF.g, m_effectColorF.b,m_effectColorF.a);
//     //纹理的大小
//	  getShaderProgram()->setUniformLocationWith2f(m_uniformTextureSize,
//		  m_pobTexture->getContentSize().width, m_pobTexture->getContentSize().height);
//	  //描边的颜色
//	  getShaderProgram()->setUniformLocationWith3f(m_uniformOutlineColor,
//		  m_outlineColor.r, m_outlineColor.g,m_outlineColor.b);
//	  //苗边的宽度
//	  getShaderProgram()->setUniformLocationWith1f(m_uniformOutlineSize,
//		  m_strokeSize);
//	  
//	  getShaderProgram()->setUniformsForBuiltins();  
//	}
//
//    ccGLBindTexture2D( m_pobTexture->getName() );
//    ccGLEnableVertexAttribs( kCCVertexAttribFlag_PosColorTex );
//    
//#define kQuadSize sizeof(m_sQuad.bl)
//#ifdef EMSCRIPTEN
//    long offset = 0;
//    setGLBufferData(&m_sQuad, 4 * kQuadSize, 0);
//#else
//    long offset = (long)&m_sQuad;
//#endif // EMSCRIPTEN
//    
//    // vertex
//    int diff = offsetof( ccV3F_C4B_T2F, vertices);
//    glVertexAttribPointer(kCCVertexAttrib_Position, 3, GL_FLOAT, GL_FALSE, kQuadSize, (void*) (offset + diff));
//    
//    // texCoods
//    diff = offsetof( ccV3F_C4B_T2F, texCoords);
//    glVertexAttribPointer(kCCVertexAttrib_TexCoords, 2, GL_FLOAT, GL_FALSE, kQuadSize, (void*)(offset + diff));
//    
//    // color
//    diff = offsetof( ccV3F_C4B_T2F, colors);
//    glVertexAttribPointer(kCCVertexAttrib_Color, 4, GL_UNSIGNED_BYTE, GL_TRUE, kQuadSize, (void*)(offset + diff));
//    
//    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
//    
//    CHECK_GL_ERROR_DEBUG();
//    
//#if CC_SPRITE_DEBUG_DRAW == 1
//    // draw bounding box
//    CCPoint vertices[4]={
//        ccp(m_sQuad.tl.vertices.x,m_sQuad.tl.vertices.y),
//        ccp(m_sQuad.bl.vertices.x,m_sQuad.bl.vertices.y),
//        ccp(m_sQuad.br.vertices.x,m_sQuad.br.vertices.y),
//        ccp(m_sQuad.tr.vertices.x,m_sQuad.tr.vertices.y),
//    };
//    ccDrawPoly(vertices, 4, true);
//#elif CC_SPRITE_DEBUG_DRAW == 2
//    // draw texture box
//    CCSize s = this->getTextureRect().size;
//    CCPoint offsetPix = this->getOffsetPosition();
//    CCPoint vertices[4] = {
//        ccp(offsetPix.x,offsetPix.y), ccp(offsetPix.x+s.width,offsetPix.y),
//        ccp(offsetPix.x+s.width,offsetPix.y+s.height), ccp(offsetPix.x,offsetPix.y+s.height)
//    };
//    ccDrawPoly(vertices, 4, true);
//#endif // CC_SPRITE_DEBUG_DRAW
//    
//    CC_INCREMENT_GL_DRAWS(1);
//    
//    CC_PROFILER_STOP_CATEGORY(kCCProfilerCategorySprite, "CCSprite - draw");
//    
//	/*long long int endTime = getNowTime();
//	long long int druation = endTime - startTime;
//	CCLOG("drawTime %lld", druation);*/
    
}