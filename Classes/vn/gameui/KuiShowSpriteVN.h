#pragma once
#include "gameui/KuiShowSprite.h"
class KuiShowSpriteVN : public KuiShowSprite
{
public:
	void SetFramePerSec(int fps) { _nInterval = fps; };
};

