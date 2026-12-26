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

	// updating stars
	for (CSprite* star : starList)
	{
		star->Update(t);
		if (star->GetX() > 800) star->Delete();
	}
	starList.delete_if(deleted);

	static int counter = 0;
	counter++;
	// launching stars once per second
	// the game runs at 60FPS
	// a new star is launched every 60 frames, i.e. once per second
	if (counter == 60)
	{
		CSprite* star = new CSprite(rocket.GetX(), rocket.GetY(), "star.bmp", CColor::White(), GetTime());
        star->SetMotion(100, 0);
		starList.push_back(star);
		counter = 0;
	}

	if (cooldown > 0) cooldown--;


}

void CMyGame::OnDraw(CGraphics* g)
{
	// TODO: add drawing code here
	rocket.Draw(g);

	for (CSprite* star : starList)
	{
		star->Draw(g);
	}

	*g << font(28) << color(CColor::Red()) << xy(20, 570) << "Time (s):";
	
	// GetTime() returns the time in milliseconds
	// divided by 1000 prints out the time in seconds
	*g << xy(160, 570) << int(GetTime() / 1000);

	*g << font(28) << color(CColor::Blue()) << xy(20, 500) << "cooldown: " << cooldown;

}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	rocket.LoadImage("rocket.bmp", CColor::Blue());
	rocket.SetImage("rocket.bmp");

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

	rocket.SetPosition(20, 300);
	rocket.SetRotation(90);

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
}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
	// only be able to create a new star
	// after the cooldown period
	if (cooldown == 0)
	{
		CSprite* star = new CSprite(x, y, "star.bmp", CColor::White(), GetTime());
		star->SetMotion(100, 0);
		starList.push_back(star);
		cooldown = 60;  // restart cooldown period (60=1sec)
	}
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
