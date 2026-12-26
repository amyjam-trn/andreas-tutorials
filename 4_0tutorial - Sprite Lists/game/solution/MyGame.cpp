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
						

	// TODO: updates sprites in sprite list
	for (CSprite* star : starList)
	{
		star->Update(t);
	}

	for (CSprite* dot : dotList)
	{
		dot->Update(t);
	}
	
	
	// ----------- GAME LOGIC goes here ---------------

	// TODO: hit test between rocket and stars
	
	for (CSprite* star : starList)
	{
		if (rocket.HitTest(star))
		{
			// create particles
			for (int n = 0; n < 10; n++)
			{
				CSprite* adot = new CSprite(star->GetX(), star->GetY(), "dot.bmp", CColor::White(), GetTime());
				adot->SetDirection(rand() % 360);
				adot->SetSpeed(500);
				dotList.push_back(adot);
			}

			star->Delete();
		}
	}
	starList.delete_if(deleted);

	// hit test between dots and stars
	for (CSprite* star : starList)
	{
		for (CSprite* dot : dotList)
		{
			if (dot->HitTest(star))
			{
				// create particles
				for (int n = 0; n < 10; n++)
				{
					CSprite* adot = new CSprite(star->GetX(), star->GetY(), "dot.bmp", CColor::White(), GetTime());
					adot->SetDirection(rand() % 360);
					adot->SetSpeed(500);
					dotList.push_back(adot);
				}

				star->Delete();
				dot->Delete();
				break; // break out to avoid new dots being tested on hits
			}
		}
	}
	starList.delete_if(deleted);
	dotList.delete_if(deleted);

	

	// delete particle if outside of the screen area
	for (CSprite* dot : dotList)
	{
		if (dot->GetX() < 0 || dot->GetX() > 800 || dot->GetY() < 0 || dot->GetY() > 600)
		{
			dot->Delete();
		}
	}
	dotList.delete_if(deleted);
	

	// create new stars at a random position approx. every 1 seconds
	if (rand() % 60 == 0)
	{
		CSprite* astar = new CSprite(rand() % 800, rand() % 600, "star.bmp", CColor::White(), GetTime());
		starList.push_back(astar);
		
	}
	



	// ----------- rocket control ----------------
	if (IsKeyDown(SDLK_RIGHT))
	{
		// turn rocket right by 2 degrees
		rocket.SetDirection(rocket.GetDirection() + 2);
		rocket.SetRotation(rocket.GetDirection());
	}

	if (IsKeyDown(SDLK_LEFT))
	{
		// turn rocket left by 2 degrees
		rocket.SetDirection(rocket.GetDirection() - 2);
		rocket.SetRotation(rocket.GetDirection());
	}
}

void CMyGame::OnDraw(CGraphics* g)
{

	rocket.Draw(g);	// this will draw the sample rocket sprite
	

	// TODO: drawing sprites in sprite list
	for (CSprite* star : starList)
	{
		star->Draw(g);
	}

	for (CSprite* dot : dotList)
	{
		dot->Draw(g);
	}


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

	// TODO: Delete remaining stars in starList
	starList.delete_all();
 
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
    // create a star game object  when the left mouse button is pressed
	CSprite* astar = new CSprite(x,y,"star.bmp",CColor::White(),GetTime());

	// add star to the starList
	starList.push_back(astar);
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
	// check which star has been clicked on and delete that star
	for (CSprite* star : starList)
	{
		if (star->HitTest(x, y))
		{
			star->Delete();
		}
	}
	// remove deleted star from starList
	starList.delete_if(deleted);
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
