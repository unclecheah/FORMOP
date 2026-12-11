#include "Application.h"
#include "SceneManager.h"

#include "SceneFrameworkDemo.h"

int main( void )
{
	Application app;
	app.Init();

	SceneManager::GetInstance().ChangeState(new SceneFrameworkDemo());
	app.Run();

	app.Exit();
}
