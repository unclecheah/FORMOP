#include "BaseScene.h"
#include "GL\glew.h"
#include "shader.hpp"
#include "Application.h"
#include "MeshBuilder.h"
#include "Mtx44.h"
#include "LoadTGA.h"
#include "Utils.h"
#include "TextureManager.h"

BaseScene::BaseScene()
	: m_parameters{}, m_programID{}, m_vertexArrayID{}, m_worldWidth{}, m_worldHeight{}, meshList{}, m_clearColor{}
{
}

BaseScene::~BaseScene()
{
}

void BaseScene::Enter()
{
	//Set up dimensions of world - calculate based on a 4:3 aspect ratio
	m_worldHeight = 100.f;
	m_worldWidth = m_worldHeight * (Application::GetWindowWidth() / static_cast<float>(Application::GetWindowHeight()));

	// Clear screen to specified color
	glClearColor(m_clearColor.r, m_clearColor.g, m_clearColor.b, 1.0f);

	//Enable depth buffer and depth testing
	glEnable(GL_DEPTH_TEST);

	//Enable back face culling
	//glEnable(GL_CULL_FACE);

	//whatever gets rendered last gets rendered on top!
	glDepthFunc(GL_ALWAYS);

	//Default to fill mode
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	// Enable transparency
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Generate a default VAO for now
	glGenVertexArrays(1, &m_vertexArrayID);
	glBindVertexArray(m_vertexArrayID);

	// Load the shader programs
	m_programID = LoadShaders("..//Shader//simple.vertexshader",
							  "..//Shader//simple.fragmentshader");
	glUseProgram(m_programID);

	// Get a handle for our shader uniforms
	m_parameters[U_MVP] = glGetUniformLocation(m_programID, "MVP");
	m_parameters[U_COLOR_TEXTURE_ENABLED] = glGetUniformLocation(m_programID, "colorTextureEnabled");
	m_parameters[U_COLOR_TEXTURE] = glGetUniformLocation(m_programID, "colorTexture");
	m_parameters[U_COLOR_TINT] = glGetUniformLocation(m_programID, "colorTint");

	glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 0);

	camera.Init(Vector3(0, 0, 1), Vector3(0, 0, 0), Vector3(0, 1, 0));

	// Init VBO here
	for (int i = 0; i < NUM_GEOMETRY; ++i)
	{
		meshList[i] = nullptr;
	}

	// Generate meshes
	meshList[GEO_BALL] = MeshBuilder::GenerateSphere("Ball", Color{}, 16, 16, 1.f);
	meshList[GEO_BOX] = MeshBuilder::GenerateQuad("Box", Color{}, 1.f);
	meshList[GEO_TRIANGLE] = MeshBuilder::GenerateTriangle("Triangle", Color{}, 1.f);
	meshList[GEO_TEXT] = MeshBuilder::GenerateText("text", 16, 16);
	meshList[GEO_TEXT]->textureID = LoadTGA("..//Image//calibri.tga");
}

void BaseScene::Update(float dt)
{
}

void BaseScene::Render()
{
	// Clear color buffer every frame
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Projection matrix : Orthographic Projection
	//set up viewport: horizontal axis[-66, 66], vertical axis[-50, 50]
	Mtx44 projection;
	projection.SetToOrtho(-m_worldWidth*0.5, m_worldWidth * 0.5, -m_worldHeight * 0.5, m_worldHeight * 0.5, -10, 10);
	projectionStack.LoadMatrix(projection);

	// Camera matrix
	viewStack.LoadIdentity();
	viewStack.LookAt(
		camera.position.x, camera.position.y, camera.position.z,
		camera.target.x, camera.target.y, camera.target.z,
		camera.up.x, camera.up.y, camera.up.z
	);
	// Model matrix : an identity matrix (model will be at the origin)
	modelStack.LoadIdentity();
}

void BaseScene::RenderMesh(Mesh* mesh, Color color)
{
	Mtx44 MVP;

	glUniform3fv(m_parameters[U_COLOR_TINT], 1, &color.r);

	MVP = projectionStack.Top() * viewStack.Top() * modelStack.Top();
	glUniformMatrix4fv(m_parameters[U_MVP], 1, GL_FALSE, &MVP.a[0]);
	mesh->Render();
}

void BaseScene::RenderText(std::string text, Color color, float size, float x, float y)
{
	Mesh* mesh = meshList[GEO_TEXT];
	if (!mesh || mesh->textureID <= 0)
		return;

	glDisable(GL_DEPTH_TEST);

	viewStack.PushMatrix();
	viewStack.LoadIdentity();
	modelStack.PushMatrix();
	modelStack.LoadIdentity();
	modelStack.Translate(x, y, 0);
	modelStack.Scale(size, size, size);
	glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 1);
	glUniform3fv(m_parameters[U_COLOR_TINT], 1, &color.r);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mesh->textureID);
	glUniform1i(m_parameters[U_COLOR_TEXTURE], 0);
	for (unsigned i = 0; i < text.length(); ++i)
	{
		Mtx44 characterSpacing;
		characterSpacing.SetToTranslation(i * 1.0f + 0.5f, 0.5f, 0); //1.0f is the spacing of each character, you may change this value
		Mtx44 MVP = projectionStack.Top() * viewStack.Top() * modelStack.Top() * characterSpacing;
		glUniformMatrix4fv(m_parameters[U_MVP], 1, GL_FALSE, &MVP.a[0]);

		mesh->Render((unsigned)text[i] * 6, 6);
	}
	glBindTexture(GL_TEXTURE_2D, 0);
	glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 0);
	modelStack.PopMatrix();
	viewStack.PopMatrix();
	//projectionStack.PopMatrix();
	glEnable(GL_DEPTH_TEST);
}

void BaseScene::RenderCircle(float x, float y, float radius, Color color)
{
	modelStack.PushMatrix();
	modelStack.Translate(x, y, 0.f);
	modelStack.Scale(radius, radius, 1);
	RenderMesh(meshList[GEO_BALL], color);
	modelStack.PopMatrix();
}

void BaseScene::RenderBox(float x, float y, float width, float height, float angleDeg, Color color, Vector3 localOffset)
{
	modelStack.PushMatrix();
	modelStack.Translate(x, y, 0.f);
	modelStack.Rotate(angleDeg, 0.f, 0.f, 1.f);
	modelStack.Scale(width, height, 1);
	modelStack.Translate(localOffset.x, localOffset.y, localOffset.z); //changes origin of box
	RenderMesh(meshList[GEO_BOX], color);
	modelStack.PopMatrix();
}

void BaseScene::RenderTriangle(float x, float y, float xScale, float yScale, float angleDeg, Color color)
{
	modelStack.PushMatrix();
	modelStack.Translate(x, y, 0.f);
	modelStack.Rotate(angleDeg, 0.f, 0.f, 1.f);
	modelStack.Scale(xScale, yScale, 1);
	RenderMesh(meshList[GEO_TRIANGLE], color);
	modelStack.PopMatrix();
}

void BaseScene::RenderLine(float x1, float y1, float x2, float y2, float thickness, Color color)
{
	float dx = x2 - x1;
	float dy = y2 - y1;
	float angleRad = atan2(dy, dx);
	float length = sqrtf(dx*dx + dy*dy);

	modelStack.PushMatrix();
	modelStack.Translate(x1, y1, 0.f);
	modelStack.Rotate(Math::RadianToDegree(angleRad), 0.f, 0.f, 1.f);
	modelStack.Scale(length, thickness, 1.f);
	modelStack.Translate(0.5f, 0.f, 0.f); //changes origin of box
	RenderMesh(meshList[GEO_BOX], color);
	modelStack.PopMatrix();
}

void BaseScene::RenderTexturedQuad(float x, float y, float width, float height, float angleDeg, int textureKey, Color color, float depth, Vector3 localOffset)
{
	modelStack.PushMatrix();
	modelStack.Translate(x, y, depth);
	modelStack.Rotate(angleDeg, 0.f, 0.f, 1.f);
	modelStack.Scale(width, height, 1);
	modelStack.Translate(localOffset.x, localOffset.y, localOffset.z); //changes origin of box

	Mesh* pMesh = meshList[GEO_BOX];
	
	glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 1);
	glUniform3fv(m_parameters[U_COLOR_TINT], 1, &color.r);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, TextureManager::GetInstance().GetTextureID(textureKey));
	glUniform1i(m_parameters[U_COLOR_TEXTURE], 0);

	Mtx44 MVP;
	MVP = projectionStack.Top() * viewStack.Top() * modelStack.Top();
	glUniformMatrix4fv(m_parameters[U_MVP], 1, GL_FALSE, &MVP.a[0]);
	pMesh->Render();

	glBindTexture(GL_TEXTURE_2D, 0);
	glUniform1i(m_parameters[U_COLOR_TEXTURE_ENABLED], 0);

	modelStack.PopMatrix();
}

void BaseScene::Exit()
{
	// Cleanup VBO here
	for (int i = 0; i < NUM_GEOMETRY; ++i)
	{
		if (meshList[i])
		{
			delete meshList[i];
		}
	}
	glDeleteVertexArrays(1, &m_vertexArrayID);
	glDeleteProgram(m_programID);
}

float BaseScene::GetWorldMouseX() const
{
	double x{}, y{};
	Application::GetCursorPos(&x, &y);
	x -= Application::GetViewportX();

	//convert from screen space to world space
	return static_cast<float>(m_worldWidth / Application::GetWindowWidth() * x - m_worldWidth * 0.5f) + camera.position.x;
}

float BaseScene::GetWorldMouseY() const
{
	double x{}, y{};
	Application::GetCursorPos(&x, &y);
	y -= Application::GetViewportY();

	//convert from screen space to world space
	return static_cast<float>(-m_worldHeight / Application::GetWindowHeight() * y + m_worldHeight * 0.5f) + camera.position.y;
}

float BaseScene::GetWorldWidth() const
{
	return m_worldWidth;
}

float BaseScene::GetWorldHeight() const
{
	return m_worldHeight;
}

void BaseScene::SetCameraPosition(float posX, float posY)
{
	camera.position.x = camera.target.x = posX;
	camera.position.y = camera.target.y = posY;
}
