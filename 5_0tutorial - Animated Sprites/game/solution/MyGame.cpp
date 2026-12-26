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
	if (IsMenuMode() || IsGameOverMode()) return;

	Uint32 t = GetTime();

	rocket.Update(t);	// this will update the sample rocket sprite
	

	// TODO: updates sprites in sprite list
	for (CSprite* pStar : starList) pStar->Update(t);
	
	// update explosion list
	for (CSprite* exp : explosionList) exp->Update(t);
	
	// ----------- GAME LOGIC goes here ---------------

	// hit test between rocket and stars
	for (CSprite* pStar : starList)
	{
		if (rocket.HitTest(pStar))
		{
			pStar->Delete(); // delete star
		    //TODO: create explosion animation
			CSprite* explosion = new CSprite(pStar->GetX(), pStar->GetY(), 0, 0, GetTime());
			explosion->AddImage("explosion.bmp", "explode", 5, 5, 0, 0, 4, 4, CColor::Black());
			explosion->SetAnimation("explode", 25);
			explosion->Die(1000);
			explosionList.push_back(explosion);
		}
	}
	// remove deleted sprites from star list
	starList.delete_if(deleted);
	explosionList.delete_if(deleted);


	// create new stars at a random position approx. every 2 seconds
	if (rand() % 60 == 0)
	{
		// Create a new star sprite dynamically at a random (x,y) position 
		// and add it to the starList sprite list
		CSprite* astar = new CSprite (float(rand() % 800), float(rand() % 600), "star.bmp", CColor::White(), GetTime());
			starList.push_back(astar);
	}

	// ----------- rocket control ----------------
	if (IsKeyDown(SDLK_RIGHT))
	{
		// TODO turn rocket right by 2 degrees
		rocket.SetDirection(rocket.GetDirection() + 2);
		rocket.SetRotation(rocket.GetDirection());
	}

	if (IsKeyDown(SDLK_LEFT))
	{
		// TODO turn rocket left by 2 degrees
		rocket.SetDirection(rocket.GetDirection() - 2);
		rocket.SetRotation(rocket.GetDirection());
	}
}

void CMyGame::OnDraw(CGraphics* g)
{
	 // TODO: drawing sprites in sprite list
	
		for (CSprite* pStar : starList) pStar->Draw(g);

		// draw explosion list
		for (CSprite* exp : explosionList) exp->Draw(g);
		
   rocket.Draw(g);	// this will draw the rocket sprite

	*g << top << left << color(CColor::Green()) << score;

	// if is game over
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
    
	// TODO: setup rocket animation
	rocket.AddImage("rocket3A.bmp", "fly", 3, 1, 0, 0, 2, 0, CColor::Blue());
	rocket.SetAnimation("fly", 5);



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

	CSprite* astar = new CSprite(x, y, "star.bmp", CColor::White(), GetTime());
	starList.push_back(astar);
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
