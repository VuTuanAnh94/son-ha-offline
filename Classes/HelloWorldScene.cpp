/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "HelloWorldScene.h"
#include "SimpleAudioEngine.h"

#include <stdio.h>
#include <string.h>
#if (CC_TARGET_PLATFORM == CC_PLATFORM_ANDROID)
#include "jni/Java_org_cocos2dx_lib_Cocos2dxHelper.h"
#include <jni.h>
#include <memory.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#endif

USING_NS_CC;

void drawInRect_temp(Texture2D *Texture, const Rect rect);

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
    CCLOGERROR("Error while loading: %s\n", filename);
    CCLOGERROR("Depending on how you compiled you might have to add 'Resources/' in front of filenames in HelloWorldScene.cpp\n");
}

void drawInRect_temp(Texture2D *Texture, const Rect rect)
{
    /*要使用OpenGL的混合功能，只需要调用：glEnable(GL_BLEND); 即可。
     要关闭OpenGL的混合功能，只需要调用：glDisable(GL_BLEND); 即可。*/
    if (!Texture) return;
    //glDisable(GL_BLEND);
    //glEnable(GL_BLEND);
    float _maxT = Texture->getMaxT();
    float _maxS = Texture->getMaxS();
    GLuint _name = Texture->getName();
    
    GLfloat _top_1 = 0.0f, _right_1 = _maxT, _bottom_1 = _maxS, _left_1 = 0.0f;
    GLfloat _top_2 = _maxS, _right_2 = _maxT, _bottom_2 = 0.0f, _left_2 = 0.0f;
    
    /*if (_nFlipX)
     {
     _top_1 = 1.0 - _top_1;
     _bottom_1 = 1.0 - _bottom_1;
     _bottom_2 = 1.0 - _bottom_2;
     _top_2 = 1.0 - _top_2;
     }
     
     if (_nFlipY)
     {
     _right_1 = 1.0 - _right_1;
     _right_2 = 1.0 - _right_2;
     _left_1 = 1.0 - _left_1;
     _left_2 = 1.0 - _left_2;
     }*/
    
    GLfloat    coordinates[] = {
        _top_1,    _right_1,
        _bottom_1,_right_2,
        _bottom_2 ,_left_1,
        _top_2,_left_2 };
    
    GLfloat    vertices[] = { rect.origin.x,        rect.origin.y,                            /*0.0f,*/
        rect.origin.x + rect.size.width,        rect.origin.y,                            /*0.0f,*/
        rect.origin.x,                            rect.origin.y + rect.size.height,        /*0.0f,*/
        rect.origin.x + rect.size.width,        rect.origin.y + rect.size.height,        /*0.0f*/ };
    
    GLubyte vIds[] =
    {
        0,1,2,3
    };
    //GL::VERTEX_ATTRIB_FLAG_POS_COLOR_TEX
    GL::enableVertexAttribs(GL::VERTEX_ATTRIB_FLAG_POSITION | GL::VERTEX_ATTRIB_FLAG_TEX_COORD);
    Texture->getGLProgram()->use();
    Texture->getGLProgram()->setUniformsForBuiltins();
    GL::blendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBindTexture(GL_TEXTURE_2D, _name);
    glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_POSITION, 2, GL_FLOAT, GL_FALSE, 0, vertices);
    glVertexAttribPointer(GLProgram::VERTEX_ATTRIB_TEX_COORD, 2, GL_FLOAT, GL_FALSE, 0, coordinates);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    //glDrawElements(GL_TRIANGLE_STRIP, 4, GL_UNSIGNED_BYTE, (GLvoid*)sizeof(vIds));
}

// on "init" you need to initialize your instance
bool HelloWorld::init()
{
    //////////////////////////////
    // 1. super init first
    if ( !Scene::init() )
    {
        return false;
    }
    ok = true;
    
    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();
    
    /////////////////////////////
    // 2. add a menu item with "X" image, which is clicked to quit the program
    //    you may modify it.
    
    // add a "close" icon to exit the progress. it's an autorelease object
    auto closeItem = MenuItemImage::create(
                                           "CloseNormal.png",
                                           "CloseSelected.png",
                                           CC_CALLBACK_1(HelloWorld::menuCloseCallback, this));
    
    if (closeItem == nullptr ||
        closeItem->getContentSize().width <= 0 ||
        closeItem->getContentSize().height <= 0)
    {
        problemLoading("'CloseNormal.png' and 'CloseSelected.png'");
    }
    else
    {
        float x = origin.x + visibleSize.width - closeItem->getContentSize().width/2;
        float y = origin.y + closeItem->getContentSize().height/2;
        closeItem->setPosition(Vec2(x,y));
    }
    
    // create menu, it's an autorelease object
    auto menu = Menu::create(closeItem, NULL);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 1);
    
    /////////////////////////////
    // 3. add your codes below...
    
    // add a label shows "Hello World"
    // create and initialize a label
    std::string m_downloadDir = FileUtils::getInstance()->getWritablePath();
    
    m_downloadDir +="data/"; //download
    
    //FileUtils::getInstance()->createDirectory(m_downloadDir);
    //ccMessageBox_new(m_TempDir.c_str(),"creatDownloadDir");
#if (CC_TARGET_PLATFORM != CC_PLATFORM_WIN32)
    //  DIR *pDir = NULL;
    // pDir = opendir(m_downloadDir.c_str());
    //  if (!pDir)
    // {
    //     mkdir(m_downloadDir.c_str(), S_IRWXU | S_IRWXG | S_IRWXO);
    // }
    //else
    //   closedir(pDir);
#else
    std::string m_TempDir;
    if ((GetFileAttributesA(m_TempDir.c_str())) == INVALID_FILE_ATTRIBUTES)
    {
        CreateDirectoryA(m_TempDir.c_str(), 0);
    }
#endif
    
    
    
    
    //write file
    //FileUtils*  ccFileUtils       = FileUtilsAndroid::getInstance();
    //std::string destPath = ccFileUtils->fullPathFromRelativeFile("package2.ini",m_downloadDir);
    //std::string wPath =ccFileUtils->getWritablePath();
    
    //std::string destPath = CCFileUtils::sharedFileUtils()->fullPathFromRelativeFile("package8.ini",wPath);
    //FILE *fp = fopen(destPath.c_str(), "wb+"); //????
    //if(fp){
    //	CCLOGERROR("testfile ok");
    //}else
    //	CCLOGERROR("testfile faile");
    //fclose(fp);
    
    
    
    auto label = Label::createWithTTF("Hello World COCOS 3.17.2", "fonts/roboto-light_new.ttf", 24);
    
    if (label == nullptr)
    {
        problemLoading("'fonts/roboto-light_new.ttf'");
    }
    else
    {
        // position the label on the center of the screen
        label->setPosition(Vec2(origin.x + visibleSize.width/2,
                                origin.y + visibleSize.height - label->getContentSize().height));
        
        // add the label as a child to this layer
        this->addChild(label, 1);
    }
    
    // add "HelloWorld" splash screen"
    //auto sprite = Sprite::create("HelloWorld.png");
    //if (sprite == nullptr)
    //{
    //    problemLoading("'HelloWorld.png'");
    //}
    //else
    //{
    //    // position the sprite on the center of the screen
    //    sprite->setPosition(Vec2(visibleSize.width/2 + origin.x, visibleSize.height/2 + origin.y));
    //    // add the sprite as a child to this layer
    //    this->addChild(sprite, 0);
    //}
    
    //auto sprite = Sprite::create("CloseNormal.png");
    //sprite->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 2));
    //sprite->setVisible(false);
    //this->addChild(sprite, 0);
    
    float AddLength = 50;
    
    //auto nodeTest_1 = Sprite::create("Test.png");
    //nodeTest_1->setAnchorPoint(ccp(0, 0));
    //addChild(nodeTest_1);
    ////nodeTest_1->setScaleX(1.2);
    
    //nodeTest_1->setPosition(Vec2(AddLength, visibleSize.height / 2));
    
    //auto nodeTest = Sprite::create("Test.png");
    //nodeTest->setAnchorPoint(ccp(0, 0));
    //addChild(nodeTest);
    //nodeTest->setPosition(Vec2(visibleSize.width / 2, visibleSize.height / 2));
    
    
    /*PolygonInfo poly = nodeTest->getPolygonInfo();
     poly.triangles.verts[0].vertices = Vec3(poly.triangles.verts[0].vertices.x - AddLength, poly.triangles.verts[0].vertices.y, poly.triangles.verts[0].vertices.z);
     poly.triangles.verts[2].vertices = Vec3(poly.triangles.verts[2].vertices.x + AddLength, poly.triangles.verts[2].vertices.y, poly.triangles.verts[2].vertices.z);
     nodeTest->setPolygonInfo(poly);*/
    
    /*PolygonInfo poly = nodeTest->getPolygonInfo();
     poly.triangles.verts[0].vertices = Vec3(poly.triangles.verts[0].vertices.x - AddLength, poly.triangles.verts[0].vertices.y, poly.triangles.verts[0].vertices.z);
     poly.triangles.verts[2].vertices = Vec3(poly.triangles.verts[2].vertices.x+ AddLength, poly.triangles.verts[2].vertices.y, poly.triangles.verts[2].vertices.z);
     */
    //poly.triangles.verts[1].vertices = Vec3(poly.triangles.verts[1].vertices.x + AddLength, poly.triangles.verts[1].vertices.y, poly.triangles.verts[1].vertices.z);
    /*poly.triangles.verts[3].vertices = Vec3(poly.triangles.verts[3].vertices.x + AddLength, poly.triangles.verts[3].vertices.y, poly.triangles.verts[3].vertices.z);*/
    
    //nodeTest->setPolygonInfo(poly);
    testNode_1 = Node::create();
    testNode_2 = Node::create();
    testNode_1->setAnchorPoint(Vec2(0,0));
    testNode_2->setAnchorPoint(Vec2(0, 0));
    testNode_1->setPosition(Vec2(0, 0));
    testNode_2->setPosition(Vec2(0, 0));
    this->addChild(testNode_1,1);
    this->addChild(testNode_2,2);
    return true;
}


void HelloWorld::menuCloseCallback(Ref* pSender)
{
    //Close the cocos2d-x game scene and quit the application
    Director::getInstance()->end();
    
    /*To navigate back to native iOS screen(if present) without quitting the application  ,do not use Director::getInstance()->end() as given above,instead trigger a custom event created in RootViewController.mm as below*/
    
    //EventCustom customEndEvent("game_scene_close_event");
    //_eventDispatcher->dispatchEvent(&customEndEvent);
    
    
}

void HelloWorld::draw(cocos2d::Renderer *renderer, const Mat4 &transform, uint32_t flags)
{
    if (ok) return;
    ok = true;
    
    auto visibleSize = Director::getInstance()->getVisibleSize();
    
    Texture2D *curText2d_0 = CCTextureCache::sharedTextureCache()->addImage("Icon-Small-50.png");
    Texture2D *curText2d_1 = CCTextureCache::sharedTextureCache()->addImage("Icon-Small.png");
    Size nTempSize = curText2d_0->getContentSize();
    Rect posRc = Rect(0, 0, 200, 200);
    
    for (int i = 0; i <5000; i++)
    {
        if (i>0)
            posRc.origin.x += nTempSize.width+5;
        
        if (posRc.origin.x > visibleSize.width)
        {//换行
            posRc.origin.x = 0;
            posRc.origin.y += nTempSize.height + 5;
        }
        
        if (posRc.origin.y > visibleSize.height)
        {
            //posRc.origin.x = 0;
            posRc.origin.y = 0;
        }
        
        Sprite* curSpr_0 = Sprite::createWithTexture(curText2d_0);
        curSpr_0->setAnchorPoint(Vec2(0, 0));
        curSpr_0->setPosition(Vec2(posRc.origin.x, posRc.origin.y));
        testNode_1->addChild(curSpr_0);
        //curText2d->getInRect(posRc);
        
        Sprite* curSpr_1 = Sprite::createWithTexture(curText2d_0);
        curSpr_1->setAnchorPoint(Vec2(0, 0));
        curSpr_1->setPosition(Vec2(posRc.origin.x, posRc.origin.y));
        testNode_2->addChild(curSpr_1);
        
    }
    
}

void HelloWorld::onTouchesBegan(const std::vector<cocos2d::Touch*>& touches, cocos2d::Event  *event)
{
    
    
}
