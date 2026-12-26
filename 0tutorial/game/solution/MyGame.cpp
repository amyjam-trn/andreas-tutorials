#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void)
	// to initialise more sprites here use a comma-separated list
{
	// TODO: add initialisation here

}

CMyGame::~CMyGame(void)
{
	// TODO: add destruction code here
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	Uint32 t = GetTime();
	// TODO: add the game update code here
	rocket.Update(t);

	star.Update(t);

	if (IsKeyDown(SDLK_RIGHT))
	{
		rocket.Rotate(2);
		rocket.SetDirection(rocket.GetRotation());
	}

	if (IsKeyDown(SDLK_LEFT))
	{
		rocket.Rotate(-2);
		rocket.SetDirection(rocket.GetRotation());
	}

	if (rocket.HitTest(&star))
	{
		star.SetPosition(rand() % 800, rand() % 600);
	}




}


void CMyGame::OnDraw(CGraphics* g)
{
	// only draw the start screen if in menu mode
	rocket.Draw(g);

	star.Draw(g);
	
	// print score
	*g << font(28) << color(CColor::Red()) << xy(10, 570) << "score: " << score;

	// print game over at at the centre of the screen
	if (IsGameOverMode())
		*g << font(46) << color(CColor::Green()) << vcenter << center << " GAME OVER ";

	
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{

	rocket.LoadImage("rocket.bmp", CColor::Blue());
	rocket.SetImage("rocket.bmp");

	star.LoadImage("star.bmp", CColor::White());
	star.SetImage("star.bmp");

}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	StartGame();
	// exits the menu mode and starts the game mode
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{

	rocket.SetPosition(400, 300);
	rocket.SetDirection(270);

	rocket.SetRotation(270);
	rocket.SetSpeed(50);


	star.SetPosition(200, 200);
    
}

// called when a new level started - first call for nLevel = 1
void CMyGame::OnStartLevel(Sint16 nLevel)
{
	
}

// called when the game is over
void CMyGame::OnGameOver()
{
}

// one time termination code
void CMyGame::OnTerminate()
{
}

/////////////////////////////////////////////////////
// Keyboard Event Handlers

void CMyGame::OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode)
{
	if (sym == SDLK_F4 && (mod & (KMOD_LALT | KMOD_RALT)))
		StopGame();
	if (sym == SDLK_SPACE)
		PauseGame();
	if (sym == SDLK_F2)
		NewGame();

	if (sym == SDLK_RIGHT)
	{
		//rocket.Rotate(90);
		rocket.SetDirection(rocket.GetRotation());
	}

	if (sym == SDLK_LEFT)
	{
		//rocket.Rotate(-90);
		rocket.SetDirection(rocket.GetRotation());
	}


}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{

	rocket.SetRotation(x - rocket.GetX(), y - rocket.GetY());
	rocket.SetDirection(rocket.GetRotation());



}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{

	rocket.SetPosition(x, y);


}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnRButtonUp(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonDown(Uint16 x,Uint16 y)
{
}

void CMyGame::OnMButtonUp(Uint16 x,Uint16 y)
{
}
