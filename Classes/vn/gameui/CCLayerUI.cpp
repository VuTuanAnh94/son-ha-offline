#include "CCLayerUI.h"
#include <gamecore/KCore.h>
#include <vn/gamescence/KgameWorldVN.h>
CCLayerUI::CCLayerUI()
{
}

CCLayerUI::~CCLayerUI()
{
}
bool CCLayerUI::init()
{
    if (!CCLayer::init())
    {
        return false;
    }

    if (!g_GameWorld)
        return true;

    if (!((KgameWorldVN*)g_GameWorld)->CanOpenUI())
        return false;

    return true;
}