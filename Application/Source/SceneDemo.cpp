#include "SceneDemo.h"
#include "Utils.h"

SceneDemo::SceneDemo()
{
	m_clearColor = HexToColor(0x1A1A1A);
}

SceneDemo::~SceneDemo()
{
}

void SceneDemo::Enter()
{
	BaseScene::Enter();
}

void SceneDemo::Update(float dt)
{
}

void SceneDemo::Render()
{
	BaseScene::Render();
}

void SceneDemo::Exit()
{
}
