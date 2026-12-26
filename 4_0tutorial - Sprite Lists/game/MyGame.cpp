#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void)
	// to initialise more sprites here use a comma-separated list
{
	
	score = 0;
	

}

CMyGame::~CMyGame(void)
{
	
}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	if (IsMenuMode() | IsGameOverMode()) return;

	Uint32 t = GetTime();

	rocket.Update(t);	// this will update the sample rocket sprite
						// TODO: this will update the star sprite

	if (rand() % 60 == 0)
	{
		CSprite* astar = new CSprite(rand()%800, rand()%600, "star.bmp", CColor::White(), GetTime());

		starList.push_back(astar);
	}
		
	for (CSprite* pStar : starList)
	{
		pStar->Update(t);
		// hit test every star in the starList against the rocket 
		if (rocket.HitTest(pStar))
		{
			for (int i = 1; i < 11; i++)
			{
				CSprite* adot = new CSprite(pStar->GetX(), pStar->GetY(), "dot.bmp", CColor::White(), GetTime());
				dotList.push_back(adot);
				adot->SetDirection(rand()%360);
				adot->SetSpeed(500);
			}
			pStar->Delete(); // mark star for deletion
		}
	}
	starList.delete_if(deleted);
	for (CSprite* pDot : dotList)
	{
		pDot->Update(t);
		if (pDot->GetX() > 800 || pDot->GetX() < 0 || pDot->GetY() < 0 || pDot->GetY() > 600)
		{
			pDot->Delete();
		}
		for (CSprite* pStar : starList)
		{
			if (pDot->HitTest(pStar))
			{
				for (int i = 1; i < 11; i++)
				{
					CSprite* adot = new CSprite(pStar->GetX(), pStar->GetY(), "dot.bmp", CColor::White(), GetTime());
					dotList.push_back(adot);
					adot->SetDirection(rand() % 360);
					adot->SetSpeed(500);
				}
				pStar->Delete(); // mark star for deletion
				pDot->Delete();
			}
		}
		starList.delete_if(deleted);
	}

	// delete sprites from star list 

	dotList.delete_if(deleted);
	
	
	// ----------- GAME LOGIC goes here ---------------

	// TODO: hit test between rocket and stars

	


	// create new stars at a random position approx. every 2 seconds
	

	// TODO: iterate through all the stars in the star list
	



	// ----------- rocket control ----------------
	if (IsKeyDown(SDLK_RIGHT))
	{
		rocket.SetDirection(rocket.GetDirection() + 2);
		// turn rocket right by 2 degrees
		rocket.SetRotation(rocket.GetRotation() + 2);

	}

	if (IsKeyDown(SDLK_LEFT))
	{
		rocket.SetDirection(rocket.GetDirection() - 2);
		rocket.SetRotation(rocket.GetRotation() - 2);
		// turn rocket left by 2 degrees
		
	}
}

void CMyGame::OnDraw(CGraphics* g)
{

	rocket.Draw(g);	// this will draw the sample rocket sprite

	
	// TODO: drawing sprites in sprite list

	for (CSprite* pStar : starList) pStar->Draw(g);
	for (CSprite* pDot : dotList) pDot->Draw(g);


	*g << top << left << font(24) << color(CColor::Green()) << dotList.size();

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
	score = 0;

	rocket.SetPosition(0, 400);
	rocket.SetDirection(90);
	rocket.SetSpeed(100);
	rocket.SetRotation(90);
	starList.delete_all();

	// TODO: Delete remaining stars in starList
	
 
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
