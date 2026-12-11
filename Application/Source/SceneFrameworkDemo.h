#pragma once

#include "BaseScene.h"
#include "PhysicsObject.h"
#include "ObjectPool.h"

struct DemoBullet
{
	Vector3 pos;
	Vector3 vel;
};

struct DemoPlane
{
	Vector3 pos;
	Vector3 vel;
	float angleRad{};
};

class SceneFrameworkDemo : public BaseScene
{
public:
	SceneFrameworkDemo();
	~SceneFrameworkDemo();

	void Enter() override;
	void Update(float dt) override;
	void Render() override;
	void Exit() override;

private:
	ObjectPool<DemoBullet, 10> m_bulletPool;
	DemoPlane m_player;
};
