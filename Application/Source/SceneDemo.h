#pragma once

#include "BaseScene.h"
#include "PhysicsObject.h"
#include "ObjectPool.h"

//just a class for fiddling with
class SceneDemo : public BaseScene
{
public:
	SceneDemo();
	~SceneDemo();

	void Enter() override;
	void Update(float dt) override;
	void Render() override;
	void Exit() override;

private:
};
