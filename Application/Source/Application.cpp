#include "Application.h"
#include "SceneManager.h"
#include <iostream>
//Include GLEW
#include <GL/glew.h>

//Include GLFW
#include <GLFW/glfw3.h>

//Include the standard C++ headers
#include <stdio.h>
#include <stdlib.h>
#include <vector>

static GLFWwindow* m_window{};
static int m_width{800}, m_height{600};
static int m_viewPortX{}, m_viewPortY{};

static std::vector<bool> keyStates{};
static std::vector<bool> keyPressedStates{};
static bool mouseStates[3] = { false, false, false };
static bool mousePressedStates[3] = { false, false, false };

//Define an error callback
static void error_callback(int error, const char* description)
{
	fputs(description, stderr);
	_fgetchar();
}

//Define the key input callback
static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS)
		glfwSetWindowShouldClose(window, GL_TRUE);
}

void resize_callback(GLFWwindow* window, int w, int h)
{
	if (w == 0 || h == 0)
		return; //window minimized. please ignore.

	float aspectRatio = static_cast<float>(m_width) / m_height;
	m_width = static_cast<int>(aspectRatio*h);
	m_height = h;
	m_viewPortX = (w - m_width) / 2;
	m_viewPortY = 0;

	glViewport(m_viewPortX, m_viewPortY, m_width, m_height); //update opengl the new window size
}

bool Application::IsKeyDown(unsigned short key)
{
    return ((GetAsyncKeyState(key) & 0x8001) != 0);
}

bool Application::IsKeyPressed(unsigned short key)
{
	if (static_cast<size_t>(key) >= keyPressedStates.size())
		return false; //key not available in container. should probably fix

	return keyPressedStates[key];
}

bool Application::IsMouseDown(unsigned short key) //0 - Left, 1 - Right, 2 - Middle
{
	return glfwGetMouseButton(m_window, key) != 0;
}

bool Application::IsMousePressed(unsigned short key)
{
	if (key >= 3) return false;

	return mousePressedStates[key];
}

void Application::GetCursorPos(double* xpos, double* ypos)
{
	glfwGetCursorPos(m_window, xpos, ypos);
}

int Application::GetWindowWidth()
{
	return m_width;
}

int Application::GetWindowHeight()
{
	return m_height;
}

int Application::GetViewportX()
{
	return m_viewPortX;
}

int Application::GetViewportY()
{
	return m_viewPortY;
}

Application::Application()
{
}

Application::~Application()
{
}

void Application::Init()
{
	//Set the error callback
	glfwSetErrorCallback(error_callback);

	//Initialize GLFW
	if (!glfwInit())
	{
		exit(EXIT_FAILURE);
	}

	//Set the GLFW window creation hints - these are optional
	glfwWindowHint(GLFW_SAMPLES, 4); //Request 4x antialiasing
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //Request a specific OpenGL version
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); //Request a specific OpenGL version
	//glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // To make MacOS happy; should not be needed
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE); //We don't want the old OpenGL

	//Create a window and create its OpenGL context
	m_window = glfwCreateWindow(m_width, m_height, "DX1120 OPENGL FRAMEWORK", NULL, NULL);

	//If the window couldn't be created
	if (!m_window)
	{
		fprintf( stderr, "Failed to open GLFW window.\n" );
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	//This function makes the context of the specified window current on the calling thread. 
	glfwMakeContextCurrent(m_window);
	glfwSwapInterval(0); //turn off vsync

	//Sets the key callback
	//glfwSetKeyCallback(m_window, key_callback);

	//Sets the resize callback to handle window resizing
	glfwSetWindowSizeCallback(m_window, resize_callback);

	glewExperimental = true; // Needed for core profile
	//Initialize GLEW
	GLenum err = glewInit();

	//If GLEW hasn't initialized
	if (err != GLEW_OK) 
	{
		fprintf(stderr, "Error: %s\n", glewGetErrorString(err));
		//return -1;
	}

	//assuming 1 byte is enough to cover the range of keys
	keyStates.resize(0xFF);
	keyPressedStates.resize(0xFF);
	std::fill(keyStates.begin(), keyStates.end(), false);
	std::fill(keyPressedStates.begin(), keyPressedStates.end(), false);
}

void Application::Run()
{
	//Main Loop
	m_timer.startTimer();    // Start timer to calculate how long it takes to render this frame
	while (!glfwWindowShouldClose(m_window) && !IsKeyDown(VK_ESCAPE))
	{
		UpdateKeyStates();

		float dt = static_cast<float>(m_timer.getElapsedTime());
		SceneManager::GetInstance().Update(min(dt, 1.f / 30.f)); //ensure dt doesn't get too big
		SceneManager::GetInstance().Render();
		//Swap buffers
		glfwSwapBuffers(m_window);
		//Get and organize events, like keyboard and mouse input, window resizing, etc...
		glfwPollEvents();
        //m_timer.waitUntil(1000/60);       // Frame rate limiter. Limits each frame to a specified time in ms.   
	} //Check if the ESC key had been pressed or if the window had been closed
}

void Application::UpdateKeyStates()
{
	bool state{};

	//handle mouse states
	std::fill(std::begin(mousePressedStates), std::end(mousePressedStates), false);
	for (int i = 0; i < 3; ++i)
	{
		state = glfwGetMouseButton(m_window, i) != 0;
		if (!mouseStates[i] && state)
			mousePressedStates[i] = !mouseStates[i] && state; //button was pressed this frame
		mouseStates[i] = state; //store button state
	}
	//handle key states
	std::fill(keyPressedStates.begin(), keyPressedStates.end(), false); //clear key states for key press detection
	int size = static_cast<int>(keyPressedStates.size());
	for (int i = 0; i < size; ++i)
	{
		state = (GetAsyncKeyState(i) & 0x8001) != 0;
		if (!keyStates[i] && state)
			keyPressedStates[i] = !keyStates[i] && state; //key was pressed this frame
		keyStates[i] = state; //store key state
	}
}

void Application::Exit()
{
	//Close OpenGL window and terminate GLFW
	glfwDestroyWindow(m_window);
	//Finalize and clean up GLFW
	glfwTerminate();
}
