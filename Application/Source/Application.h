#pragma once

#include "timer.h"

class Application
{
public:
	Application();
	~Application();

	void Init();
	void Run();
	void Exit();

	static bool IsKeyDown(unsigned short key);
	static bool IsKeyPressed(unsigned short key);

	static bool IsMouseDown(unsigned short key);
	static bool IsMousePressed(unsigned short key);

	static void GetCursorPos(double* xpos, double* ypos);

	static int GetWindowWidth();
	static int GetWindowHeight();

	static int GetViewportX();
	static int GetViewportY();

private:
	void UpdateKeyStates();

	//Declare a window object
	StopWatch m_timer;
};
