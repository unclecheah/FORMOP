#define _USE_MATH_DEFINES
#include <cmath>
#include "SceneBalls.h"
#include "Utils.h"
#include "Application.h"
#include "PhysicsObject.h"

static Vector3 cannonPos{0, -40.f, 0};
float ballVel = 300.f;
float ballRad = 3.f;

SceneBalls::SceneBalls()
{
	m_clearColor = HexToColor(0x1a1a1a);
}

SceneBalls::~SceneBalls()
{
}

void SceneBalls::Enter()
{
	BaseScene::Enter();
}

void SceneBalls::Update(float dt)
{
	if (Application::IsMousePressed(0))
	{
		PhysicsObject ball;
		Vector3 cannonDir(GetWorldMouseX() - cannonPos.x, GetWorldMouseY() - cannonPos.y);
		cannonDir.Normalize();
		ball.pos = cannonPos + cannonDir * 5;
		ball.vel = cannonDir * ballVel;
		ball.accel.Set(0.f, -300.f);
		m_balls.push_back(ball);
	}

	for (PhysicsObject& ball : m_balls) {
		ball.UpdatePhysics(dt);

		if (ball.pos.x < (-GetWorldWidth() / 2 + ballRad)) {
			ball.pos.x = -GetWorldWidth() / 2 + ballRad;
			ball.vel.x = -ball.vel.x * 0.9;
		}
		if (ball.pos.x > (GetWorldWidth() / 2 - ballRad)) {
			ball.pos.x = GetWorldWidth() / 2 - ballRad;
			ball.vel.x = -ball.vel.x * 0.9;
		}
		if (ball.pos.y < (-GetWorldHeight() / 2 + ballRad)) {
			ball.pos.y = -GetWorldHeight() / 2 + ballRad;
			ball.vel.y = -ball.vel.y * 0.9;
		}
		if (ball.pos.y > (GetWorldHeight() / 2 - ballRad)) {
			ball.pos.y = GetWorldHeight() / 2 - ballRad;
			ball.vel.y = -ball.vel.y * 0.9;
		}

		//ball.vel.x *= pow(M_E, -0.01 * dt);
		//ball.vel.y *= pow(M_E, -0.01 * dt);
	}
}

void SceneBalls::Render()
{
	BaseScene::Render();

	static Color textColor{ HexToColor(0xE3E3E3)};
	RenderText("BALLS PRACTICE", textColor, 4.f, -m_worldWidth*0.5f+2, m_worldHeight*0.5f-5);
	float offset{ -10.f }, spacing{5.f};
	RenderText("1.Implement velocity", textColor, 4.f, -m_worldWidth * 0.5f + 2, m_worldHeight * 0.5f + (offset -= spacing));
	RenderText("2.Implement gravity", textColor, 4.f, -m_worldWidth * 0.5f + 2, m_worldHeight * 0.5f + (offset -= spacing));
	RenderText("3.Boundary collision", textColor, 4.f, -m_worldWidth * 0.5f + 2, m_worldHeight * 0.5f + (offset -= spacing));

	//draw rest of scene
	//offset{0.5, 0, 0} at the end is done so cannon doesn't rotate about its center
	RenderBox(cannonPos.x, cannonPos.y, 10, 5, 
			  Math::RadianToDegree(atan2f(GetWorldMouseY()-cannonPos.y, GetWorldMouseX()-cannonPos.x)), 
			  HexToColor(0xE3E3E3), Vector3{0.5f, 0, 0});

	for (PhysicsObject& ball : m_balls) {
		RenderCircle(ball.pos.x, ball.pos.y, ballRad, HexToColor(0xEEEE00));
	}

}

void SceneBalls::Exit()
{
	BaseScene::Exit();
}
