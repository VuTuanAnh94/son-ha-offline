/****************************************************************************
Copyright (c) 2008-2010 Ricardo Quesada
Copyright (c) 2010-2012 cocos2d-x.org
Copyright (c) 2013-2016 Chukong Technologies Inc.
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
#ifndef __CCMENU_VN_H_
#define __CCMENU_VN_H_

#include <2d/CCMenu.h>

using namespace cocos2d;
using namespace std;


class  MenuVN : public Menu
{
public:
    /**
     * Menu state, it's used internally.
     */
    static MenuVN* create();

#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT)
        // VS2013 does not support nullptr in variable args lists and variadic templates are also not supported.
    typedef MenuItem* M;
    static MenuVN* create(M m1, std::nullptr_t listEnd) { return variadicCreate(m1, NULL); }
    static MenuVN* create(M m1, M m2, std::nullptr_t listEnd) { return variadicCreate(m1, m2, NULL); }
    static MenuVN* create(M m1, M m2, M m3, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, NULL); }
    static MenuVN* create(M m1, M m2, M m3, M m4, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, m4, NULL); }
    static MenuVN* create(M m1, M m2, M m3, M m4, M m5, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, m4, m5, NULL); }
    static MenuVN* create(M m1, M m2, M m3, M m4, M m5, M m6, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, m4, m5, m6, NULL); }
    static MenuVN* create(M m1, M m2, M m3, M m4, M m5, M m6, M m7, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, m4, m5, m6, m7, NULL); }
    static MenuVN* create(M m1, M m2, M m3, M m4, M m5, M m6, M m7, M m8, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, m4, m5, m6, m7, m8, NULL); }
    static MenuVN* create(M m1, M m2, M m3, M m4, M m5, M m6, M m7, M m8, M m9, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, m4, m5, m6, m7, m8, m9, NULL); }
    static MenuVN* create(M m1, M m2, M m3, M m4, M m5, M m6, M m7, M m8, M m9, M m10, std::nullptr_t listEnd) { return variadicCreate(m1, m2, m3, m4, m5, m6, m7, m8, m9, m10,  NULL); }

    // On WP8 for lists longer than 10 items, use createWithArray or variadicCreate with NULL as the last argument.
    static MenuVN* variadicCreate(MenuItem* item, ...);
#else
        /** Creates a Menu with MenuItem objects. */
        static MenuVN* create(MenuItem* item, ...) CC_REQUIRES_NULL_TERMINATION;
#endif

        /**
         * Creates a Menu with a Array of MenuItem objects.
         * @js NA
         */
        static MenuVN* createWithArray(const Vector<MenuItem*>& arrayOfItems);

        /**
         * Creates a Menu with it's item, then use addChild() to add
         * other items. It is used for script, it can't be initialized with undetermined
         * number of variables.
         * @js NA
         */
        static MenuVN* createWithItem(MenuItem* item);

        /** Creates a Menu with MenuItem objects.
         * @js NA
         */
        static MenuVN* createWithItems(MenuItem *firstItem, va_list args);

    virtual bool onTouchBegan(Touch* touch, Event* event) override;
    virtual void onTouchEnded(Touch* touch, Event* event) override;

};

// end of _2d group
/// @}

#include "cocos2d.h"

// ---- RunScaleItem định nghĩa ở đây ---
class RunScaleItem : public MenuItemSprite {
public:
    float scaleGoc = 1.0f;
    float scaleUp = 1.2f;

    static RunScaleItem* create(Node* normal, Node* selected, Ref* target, SEL_MenuHandler selector, float scaleBase) {
        RunScaleItem* pRet = new RunScaleItem();
        if (pRet && pRet->initWithNormalSprite(normal, selected, nullptr, target, selector)) {
            pRet->autorelease();
            pRet->setScale(scaleBase);
            pRet->scaleGoc = scaleBase;
            pRet->scaleUp = scaleBase + 0.3f; // tùy chỉnh nếu cần
            return pRet;
        }
        CC_SAFE_DELETE(pRet);
        return nullptr;
    }

    virtual void selected() override {
        MenuItemSprite::selected();
        this->stopAllActions();

        // Nếu đang nhỏ hơn scaleUp mới scale lên, tránh chồng nhiều lần
        if (this->getScale() != scaleUp)
            this->runAction(ScaleTo::create(0.08f, scaleUp));
    }

    virtual void unselected() override {
        MenuItemSprite::unselected();
        this->stopAllActions();

        // Scale về gốc nếu đang lớn
        if (this->getScale() != scaleGoc)
            this->runAction(ScaleTo::create(0.08f, scaleGoc));
    }
};






#endif//__CCMENU_H_
