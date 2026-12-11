#include "Application.h"
#include "SceneManager.h"

#include "SceneBalls.h"

int main( void )
{
	Application app;
	app.Init();

	SceneManager::GetInstance().ChangeState(new SceneBalls());
	app.Run();

	app.Exit();
}
