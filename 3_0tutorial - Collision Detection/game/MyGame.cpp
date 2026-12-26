#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void) 
	
	// to initialise more sprites here use a comma-separated list
{
	// TODO: add initialisation here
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
	Uint32 time = GetTime();
	rocket.Update(t);
	star.Update(t); // this will update the star sprite
	star2.Update(t);

	// ----------- rocket control ----------------
	displacement = star.GetPosition() - rocket.GetPosition();
	dirX = sin(3.14*rocket.GetDirection()/180);
	dirY = cos(3.14*rocket.GetDirection()/180);
	disX = star.GetX() - rocket.GetX();
	disY = star.GetY() - rocket.GetY();
	dis = sqrt((disY*disY)+(disX*disX));
	sinAng = (dirX * disY) - (dirY * disX);
	cosAng = ((dirX * disX) + (dirY * disY))/dis;
	
	if (sinAng<-0.1)
	{
		rocket.SetDirection(rocket.GetDirection() + 2);
	}
	else if (sinAng >0.1)
	{
		rocket.SetDirection(rocket.GetDirection() - 2);
	}
	/*if (IsKeyDown(SDLK_RIGHT))
	{
		rocket.SetDirection(rocket.GetDirection() + 2);
		// TODO turn rocket right by 2 degrees

	}

	if (IsKeyDown(SDLK_LEFT))
	{
		rocket.SetDirection(rocket.GetDirection() - 2);
		// TODO turn rocket left by 2 degrees


	}
	if (IsKeyDown(SDLK_UP) && rocket.GetSpeed() < 300)
	{
		rocket.SetSpeed(rocket.GetSpeed() + 5);
	}
	if (IsKeyDown(SDLK_DOWN) && rocket.GetSpeed() > 4)
	{
		rocket.SetSpeed(rocket.GetSpeed() - 5);
	}
	*/
	if (cosAng > 0.7 && rocket.GetSpeed() < 300)
	{
		rocket.SetSpeed(rocket.GetSpeed() + 5);
	}
	else if (cosAng <0 && rocket.GetSpeed() > 4)
	{
		rocket.SetSpeed(rocket.GetSpeed() - 5);
	}
	rocket.SetRotation(rocket.GetDirection());
	if (rocket.HitTest(&star))
	{
		score++;
		star2.SetPosition(star.GetX(), star.GetY());
		star2.SetDirection(displacement);
		star2.SetSpeed(500);
		newX = rand() % 800;
		newY = rand() % 600;
		newDis = sqrt((newX - rocket.GetX()) * (newX - rocket.GetX()) + (newY - rocket.GetY()) * (newY - rocket.GetY()));
		while (newDis < 300)
		{
			newX = rand() % 800;
			newY = rand() % 600;
			newDis = sqrt((newX - rocket.GetX()) * (newX - rocket.GetX()) + (newY - rocket.GetY()) * (newY - rocket.GetY()));
		}
		star.SetPosition(newX,newY);
	}
	if (star2.GetX() > 850 || star2.GetX() < -50 || star2.GetY() > 650 || star2.GetY() < -50)
	{
		star2.SetSpeed(0);
	}
	if (rocket.GetX() > 830)
	{
		rocket.SetX(-30);
	}
	else if (rocket.GetX() < -30)
	{
		rocket.SetX(830);
	}
	if (rocket.GetY() > 630)
	{
		rocket.SetY(-30);
	}
	else if (rocket.GetY() < -30)
	{
		rocket.SetY(630);
	}
}

void CMyGame::OnDraw(CGraphics* g)
{
	star.Draw(g);
	rocket.Draw(g);	// this will draw the sample rocket sprite
	star2.Draw(g);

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
	star2.LoadImage("star2.bmp",CColor::White());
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
	rocket.SetRotation(90);
	rocket.SetSpeed(100);
	star2.SetSpeed(0);

 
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
