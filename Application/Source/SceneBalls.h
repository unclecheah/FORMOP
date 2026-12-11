#pragma once

#include <vector>
#include "BaseScene.h"
#include "PhysicsObject.h"

class SceneBalls : public BaseScene
{
public:
	SceneBalls();
	~SceneBalls();

	void Enter() override;
	void Update(float dt) override;
	void Render() override;
	void Exit() override;

private:
	std::vector<PhysicsObject> m_balls;
};
