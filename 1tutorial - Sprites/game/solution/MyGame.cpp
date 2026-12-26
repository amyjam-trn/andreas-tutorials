#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void)
	// to initialise more sprites here use a comma-separated list
{
	mxpos = 0; mypos = 0;
}

CMyGame::~CMyGame(void)
{
	
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	Uint32 t = GetTime();

	// TODO: add the game update code here
	rocket.Update(t);

	if (rocket.GetX() > 390 && rocket.GetX() < 410 && rocket.GetY() > 570 && rocket.GetY() < 590)
	{
		rocket.SetDirection(90);
		rocket.SetRotation(rocket.GetDirection());
	}

	if (rocket.GetX() > 770 && rocket.GetX() < 790 && rocket.GetY() > 570 && rocket.GetY() < 590)
	{
		rocket.SetDirection(180);
		rocket.SetRotation(180);
	}
	if (rocket.GetX() > 770 && rocket.GetX() < 790 && rocket.GetY() > 15 && rocket.GetY() < 35)
	{
		rocket.SetDirection(270);
		rocket.SetRotation(270);
	}
}

void CMyGame::OnDraw(CGraphics* g)
{
	// TODO: add drawing code here
	background.Draw(g);
	rocket.Draw(g);

	// draw mouse position
	*g << font(18) << color(CColor::Green()) << left << top << "(" << mxpos << "," << mypos << ")";

}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	//todo: Loading and assigning the sprite image
	rocket.LoadImage("rocket.bmp", CColor::Blue());
	rocket.SetImage("rocket.bmp");
	
	background.LoadImage("background.bmp");
	background.SetImage("background.bmp");

}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{   
	StartGame();	// exits the menu mode and starts the game mode
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	// todo: Set position, rotation, direction and speed of sprite
	rocket.SetPosition(400, 300);
	background.SetPosition(400, 300);
	rocket.SetSpeed(150);
	rocket.SetDirection(0);
	rocket.SetRotation(0);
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
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
	// assign mouse coordinates
   mxpos = x; mypos = y;
}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
	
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
