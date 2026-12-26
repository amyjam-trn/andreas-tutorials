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
	rocket.Update(t);
	// TODO: add the game update code here
	if (rocket.GetY() >580&&rocket.GetX()<780)
	{
		rocket.SetDirection(1,0);
	}
	else if (rocket.GetX()>780&&rocket.GetY()>20)
	{
		rocket.SetDirection(0,-1);
	}
	else if (rocket.GetY()<20)
	{
		rocket.SetDirection(-1,0);
	}
	rocket.SetRotation(rocket.GetDirection());


	
	
}

void CMyGame::OnDraw(CGraphics* g)
{
	// TODO: add drawing code here
	background.Draw(g);
	rocket.Draw(g);
	
	

	// draw mouse position
	*g << font(18) << color(CColor::Green()) << left << top << "(x: " << mxpos << ", y: " << mypos << ")";

}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	background.LoadImage("background.bmp");
	background.SetImage("background.bmp");
	rocket.LoadImage("rocket.bmp", CColor::Blue());
	rocket.SetImage("rocket.bmp");
	//todo: Loading and assigning the sprite image
	

	
	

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
	// todo: Set initial position, rotation, direction and speed of sprite
	background.SetPosition(400,300);
	rocket.SetPosition(400,300);
	rocket.SetSpeed(100);
	rocket.SetDirection(0);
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
