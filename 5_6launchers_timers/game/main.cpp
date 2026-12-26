#include "stdafx.h"
#include "MyGame.h"

CMyGame game;
CGameApp app;

int main(int argc, char* argv[])
{
	//app.DebugMemoryLeaks();
	app.OpenConsole();
	app.OpenWindow(800, 600, "Timers and launchers and cooldowns");
	//app.OpenFullScreen(800, 600, 32);
	
	app.SetClearColor(CColor::Black());
	cout << "FPS: " << app.GetFPS() << endl;
	app.Run(&game);
	return(0);
}
