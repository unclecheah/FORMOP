#include "SceneFrameworkDemo.h"
#include "Utils.h"
#include "Application.h"

#include "TextureManager.h"

#include "SceneManager.h"

enum class DEMOTEXTURES
{
	SHIP=0,
	BULLET,
	BACKGROUND,
	TOTAL
};

SceneFrameworkDemo::SceneFrameworkDemo()
{
	m_clearColor = HexToColor(0x1A1A1A);
}

SceneFrameworkDemo::~SceneFrameworkDemo()
{
}

void SceneFrameworkDemo::Enter()
{
	BaseScene::Enter();

	TextureManager::GetInstance().LoadPNG(static_cast<int>(DEMOTEXTURES::SHIP), "..//Image//img_ship_0009.png");
	TextureManager::GetInstance().LoadPNG(static_cast<int>(DEMOTEXTURES::BULLET), "..//Image//img_bullet.png");
	TextureManager::GetInstance().LoadPNG(static_cast<int>(DEMOTEXTURES::BACKGROUND), "..//Image//img_background.png");
}

void SceneFrameworkDemo::Update(float dt)
{
	//camera movement demo
	SetCameraPosition(m_player.pos.x, m_player.pos.y);

	//set ship's angle
	m_player.angleRad = atan2(GetWorldMouseY()-m_player.pos.y, GetWorldMouseX() - m_player.pos.x);
	if ((m_player.pos-Vector3(GetWorldMouseX(), GetWorldMouseY())).LengthSquared() >= 50.f)
	{
		m_player.vel.Set(cos(m_player.angleRad), sin(m_player.angleRad));
		m_player.vel *= 20;
		m_player.pos += m_player.vel * dt;
	}

	//spawn bullet by retrieving it from pool
	if (Application::IsMousePressed(0))
	{
		DemoBullet* bullet = m_bulletPool.GetFromPool();
		bullet->pos = m_player.pos;
		bullet->vel = Vector3{ GetWorldMouseX(), GetWorldMouseY() } - m_player.pos;
		bullet->vel.Normalize() *= 100;
	}

	//update all *active* bullets
	std::list<DemoBullet*> bulletList = m_bulletPool.GetActiveList();
	for (DemoBullet* bullet : bulletList)
	{
		bullet->pos += bullet->vel * dt; //move bullet

		float hW = m_worldWidth * 0.5f;
		float hH = m_worldHeight * 0.5f;
		//remove bullet when out-of-view by returning it to pool
		if (bullet->pos.x > camera.position.x+hW || bullet->pos.x < camera.position.x - hW ||
			bullet->pos.y > camera.position.y + hH || bullet->pos.y < camera.position.y - hH)
			m_bulletPool.ReturnToPool(bullet);
	}
}

void SceneFrameworkDemo::Render()
{
	BaseScene::Render();

	//draw background
	RenderTexturedQuad(0, 0, 500, 500, 0, static_cast<int>(DEMOTEXTURES::BACKGROUND));

	static Color textColor{ HexToColor(0x1A1A1A) };
	RenderText("FRAMEWORK DEMO", textColor, 4.f, -m_worldWidth * 0.5f + 2, m_worldHeight * 0.5f - 5);
	float offset{ -10.f }, spacing{ 5.f };
	RenderText("DO NOT COPY MY CODE", textColor, 4.f, -m_worldWidth * 0.5f + 2, m_worldHeight * 0.5f + (offset -= spacing));

	RenderLine(m_player.pos.x, m_player.pos.y, GetWorldMouseX(), GetWorldMouseY(), 0.5f);
	RenderTexturedQuad(m_player.pos.x, m_player.pos.y, 10, 10, Math::RadianToDegree(m_player.angleRad), static_cast<int>(DEMOTEXTURES::SHIP));

	//draw all *active* bullets
	std::list<DemoBullet*> bulletList = m_bulletPool.GetActiveList();
	for (DemoBullet* bullet : bulletList)
	{
		RenderTexturedQuad(bullet->pos.x, bullet->pos.y, 10, 10, 0, static_cast<int>(DEMOTEXTURES::BULLET), Color{}, 1.f);
	}
}

void SceneFrameworkDemo::Exit()
{
	for (int i = 0; i < static_cast<int>(DEMOTEXTURES::TOTAL); ++i)
		TextureManager::GetInstance().Unload(i);
}
