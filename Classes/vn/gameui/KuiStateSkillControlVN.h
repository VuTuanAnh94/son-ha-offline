#pragma once
#include <gameui/KuiStateSkillControl.h>
class KuiStateSkillControlVN : public KuiStateSkillControl
{
public:

	KuiStateSkillControlVN();
	~KuiStateSkillControlVN();
	virtual bool init() override;
	CREATE_FUNC(KuiStateSkillControlVN);

	static KuiStateSkillControlVN* create_(int nCurIndex = 0);

	virtual void update(float delta) override;
	virtual void draw(cocos2d::Renderer* renderer, const Mat4& transform, uint32_t flags) override;
};

