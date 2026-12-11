#pragma once

#include "Vector3.h"
#include "Scene.h"
#include "Mesh.h"
#include "MatrixStack.h"
#include "Camera.h"
#include "Vertex.h" //Color

class BaseScene : public Scene
{
public:
	enum GEOMETRY_TYPE
	{
		GEO_BALL,
		GEO_BOX,
		GEO_TRIANGLE,
		GEO_TEXT,
		NUM_GEOMETRY,
	};

	enum UNIFORM_TYPE
	{
		U_MVP = 0,
		U_COLOR_TEXTURE_ENABLED,
		U_COLOR_TEXTURE,
		U_COLOR_TINT,
		U_TOTAL,
	};

	BaseScene();
	virtual ~BaseScene();

	virtual void Enter();
	virtual void Update(float dt);
	virtual void Render();
	virtual void Exit();

	void RenderCircle(float x, float y, float radius, Color color = Color{});
	void RenderBox(float x, float y, float width, float height, float angleDeg, Color color = Color{}, Vector3 localOffset = Vector3{});
	void RenderTriangle(float x, float y, float xScale, float yScale, float angleDeg, Color color = Color{});
	void RenderLine(float x1, float y1, float x2, float y2, float thickness=0.5f, Color color = Color{});

	void RenderTexturedQuad(float x, float y, float width, float height, float angleDeg, int textureKey, Color color = Color{}, float depth = 0, Vector3 localOffset = Vector3{});

	void RenderMesh(Mesh* mesh, Color color);
	void RenderText(std::string text, Color color, float size, float x, float y);

	float GetWorldMouseX() const;
	float GetWorldMouseY() const;

	float GetWorldWidth() const;
	float GetWorldHeight() const;

	void SetCameraPosition(float posX, float posY);

protected:
	Color m_clearColor;
	unsigned m_vertexArrayID;
	Mesh* meshList[NUM_GEOMETRY]; //TODO: meshes for generic geometries should be persistently stored elsewhere

	unsigned m_programID;
	unsigned m_parameters[U_TOTAL];

	float m_worldWidth;
	float m_worldHeight;

	Camera camera;

	MS modelStack;
	MS viewStack;
	MS projectionStack;
};
