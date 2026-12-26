#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void) 
	
	// to initialise more sprites here use a comma-separated list
{
	score = 0;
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

	if (!IsGameMode()) return;

	rocket.Update(t);	// this will update the sample rocket sprite
	star.Update(t);     // this will update the star sprite

	star2.Update(t);	// this will update the star sprite

	
	// ----------- GAME LOGIC goes here ---------------

	//if (rocket.HitTest(star.GetX(),star.GetY()))
	if (rocket.HitTest(&star))
	{
		// move green star2
		star2.SetPosition(star.GetPosition());
		star2.SetDirection(star.GetX() - rocket.GetX(), star.GetY() - rocket.GetY());
		star2.SetSpeed(500);

		// TODO reposition the star at a random (x,y) position within the 800x600 game screen
		star.SetPosition(rand() % 800, rand() % 600);

		score++; // TODO increment the score
	}

	if (star2.GetX() < 0 || star2.GetX() > 800 || star2.GetY() < 0 || star2.GetY() > 600)
	{
		star2.SetSpeed(0);
	}

	// ----------- rocket control ----------------
	if (IsKeyDown(SDLK_RIGHT))
	{
		// turn rocket by 2 degrees clockwise
		rocket.SetDirection(rocket.GetDirection() + 2);
		// align rotation with direction
		rocket.SetRotation(rocket.GetDirection());
	}

	if (IsKeyDown(SDLK_LEFT))
	{
		// turn rocket by 2 degrees anti-clockwise
		rocket.SetDirection(rocket.GetDirection() - 2);
		// align rotation with direction
		rocket.SetRotation(rocket.GetDirection());
	}

	if (IsKeyDown(SDLK_UP))
	{
		// increment speed by 1 pixel per second
		rocket.SetSpeed(rocket.GetSpeed() + 1);

	}

	// Wrap around effect
	if (rocket.GetX() < 0) rocket.SetX(800);
	if (rocket.GetX() > 800) rocket.SetX(0);

	if (rocket.GetY() < 0) rocket.SetY(600);
	if (rocket.GetY() > 600) rocket.SetY(0);



}

void CMyGame::OnDraw(CGraphics* g)
{

	rocket.Draw(g);	// this will draw the sample rocket sprite
	star.Draw(g);  // this will draw the star sprite

	star2.Draw(g); // draw star2

	*g << top << left << font(24) << color(CColor::Green()) << score;

	// 
	if (IsGameOverMode())
	{
		*g << center << vcenter << font(50) << "Game Over";
	}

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

	// load and assign star2 bitmap image
	star2.LoadImage("star2.bmp", CColor::White());
	star2.SetImage("star2.bmp");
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
	
	star.SetPosition(400, 300);
	rocket.SetPosition(0, 400);
	rocket.SetDirection(90);
	rocket.SetSpeed(100);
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
