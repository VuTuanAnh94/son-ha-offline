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
#include "CCMenu.h"
#include "2d/CCCamera.h"
#include "base/CCDirector.h"
#include "base/CCTouch.h"
#include "base/CCEventListenerTouch.h"
#include "base/CCEventDispatcher.h"
#include "base/ccUTF8.h"
#include "platform/CCStdC.h"

#include <vector>

using namespace std;



enum 
{
    kDefaultPadding =  5,
};



MenuVN* MenuVN::create()
{
    return MenuVN::create(nullptr, nullptr);
}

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

#if (CC_TARGET_PLATFORM == CC_PLATFORM_WINRT)
    MenuVN * MenuVN::variadicCreate(MenuItem* item, ...)
{
    va_list args;
    va_start(args,item);

    MenuVN *ret = MenuVN::createWithItems(item, args);

    va_end(args);

    return ret;
}
#else


    MenuVN * MenuVN::create(MenuItem* item, ...)
    {
        va_list args;
        va_start(args,item);

        MenuVN *ret = MenuVN::createWithItems(item, args);

        va_end(args);

        return ret;
    }
#endif

    MenuVN* MenuVN::createWithArray(const Vector<MenuItem*>& arrayOfItems)
    {
        auto ret = new (std::nothrow) MenuVN();
        if (ret && ret->initWithArray(arrayOfItems))
        {
            ret->autorelease();
        }
        else
        {
            CC_SAFE_DELETE(ret);
        }

        return ret;
    }

    MenuVN* MenuVN::createWithItems(MenuItem* item, va_list args)
    {
        Vector<MenuItem*> items;
        if( item )
        {
            items.pushBack(item);
            MenuItem *i = va_arg(args, MenuItem*);
            while(i)
            {
                items.pushBack(i);
                i = va_arg(args, MenuItem*);
            }
        }

        return MenuVN::createWithArray(items);
    }

    MenuVN* MenuVN::createWithItem(MenuItem* item)
    {
        return MenuVN::create(item, nullptr);
    }

//Menu - Events

bool MenuVN::onTouchBegan(Touch* touch, Event* /*event*/)
{
    auto camera = Camera::getVisitingCamera();
    if (_state != Menu::State::WAITING || ! _visible || !_enabled || !camera)
    {
        return false;
    }
    
    for (Node *c = this->_parent; c != nullptr; c = c->getParent())
    {
        if (c->isVisible() == false)
        {
            return false;
        }
    }
    _selectedItem = this->getItemForTouch(touch, camera);

    if (_selectedItem)
    {
        _state = Menu::State::TRACKING_TOUCH;
        _selectedWithCamera = camera;
        
        return true;
    }
    
    return false;
}

void MenuVN::onTouchEnded(Touch* /*touch*/, Event* /*event*/)
{
    CCASSERT(_state == Menu::State::TRACKING_TOUCH, "[Menu ccTouchEnded] -- invalid state");
    this->retain();
    if (_selectedItem)
    {
        if (isCheckBox && _selectedItem->GetTagbyKey() == "box")//
        {
            if (_selectedItem->isSelected())
                _selectedItem->unselected();
            else
                _selectedItem->selected();
        }
        else
            _selectedItem->activate();

    }
    _state = Menu::State::WAITING;
    _selectedWithCamera = nullptr;
    this->release();
}


