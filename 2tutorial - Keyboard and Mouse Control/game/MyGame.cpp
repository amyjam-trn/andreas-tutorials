#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void) : spritepath(400,300, "spritepath.bmp", CColor::Black(),0)
	// to initialise more sprites here use a comma-separated list
{
	// TODO: add initialisation here
	xmouse = ymouse = 0;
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

	rocket.Update(t);	// this will update the sample rocket sprite
	// check if rocket centre position is on the red path
	if (spritepath.GetGraphics()->GetPixel((int)rocket.GetX(), (int)rocket.GetY()) != CColor::Red())
	{
		GameOver();
	}
	//normDir = rocket.GetDirection()/Length(rocket.GetDirection())*20;
	normX = test * sin(rocket.GetDirection());
	normY = test * cos(rocket.GetDirection());

	if (spritepath.GetGraphics()->GetPixel((int)rocket.GetX() + normX, (int)rocket.GetY()+normY) != CColor::Red())
	{
		normPlusX = test * sin(rocket.GetDirection()+90);
		normPlusY = test * cos(rocket.GetDirection()+90);
		if (rocket.GetX() < (800 - test))
		{
			if (spritepath.GetGraphics()->GetPixel((int)rocket.GetX() + normPlusX, (int)rocket.GetY() + normPlusY) == CColor::Red())
			{
				rocket.SetDirection(rocket.GetDirection() + 90);
			}
			else
			{
				rocket.SetDirection(rocket.GetDirection() - 90);
			}
		}
	}
	/*if (spritepath.GetGraphics()->GetPixel((int)rocket.GetX(), (int)rocket.GetY() + 20) != CColor::Red())
	{
		if (spritepath.GetGraphics()->GetPixel((int)rocket.GetX()+20, (int)rocket.GetY()) != CColor::Red())
		{
			rocket.SetDirection(270);
		}
		else
		{
			rocket.SetDirection(90);
		}
	}*/
	rocket.SetRotation(rocket.GetDirection());
	/*if (speedup == 1 && rocket.GetSpeed() < 150)
	{
		rocket.SetSpeed(rocket.GetSpeed() + 2);
	}
	else if (rocket.GetSpeed() > 50)
	{
		rocket.SetSpeed(rocket.GetSpeed() - 2);
	}*/
}

void CMyGame::OnDraw(CGraphics* g)
{
	spritepath.Draw(g);

	rocket.Draw(g);	

	*g << top << left << color(CColor::Green()) << "x=" << xmouse << ",y=" << ymouse;

	// evaluate whether you have won or lost
	if (IsGameOverMode())
	{
		if (rocket.GetX() >= 798) *g << font(40) << center << vcenter << "Well done!!";
		else *g << font(40) << center << vcenter <<  "You left the path. Try again!";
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

	OnStartGame();
	StartGame();	// exits the menu mode and starts the game mode
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	spritepath.SetPosition(400, 300);
	rocket.SetPosition(0, 400);
	rocket.SetDirection(90);
	rocket.SetSpeed(150);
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

	if (sym == SDLK_RIGHT)
	{
		rocket.SetDirection(rocket.GetDirection()+90);
	}
	if (sym == SDLK_LEFT)
	{
		rocket.SetDirection(rocket.GetDirection() - 90);
	}
	//rocket.SetRotation(rocket.GetDirection());
	
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
	// assign mouse coordinates
	xmouse = x; ymouse = y;
	//rocket.SetDirection(x-rocket.GetX(), y-rocket.GetY());
	// TODO: Add the function calls to align the rocket with the mouse pointer


}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
	speedup = 1;
	
	//rocket.SetRotation(rocket.GetDirection());
}

void CMyGame::OnLButtonUp(Uint16 x,Uint16 y)
{
	speedup = 0;
	
}

void CMyGame::OnRButtonDown(Uint16 x,Uint16 y)
{
	//rocket.SetDirection(rocket.GetDirection() + 90);
	//rocket.SetRotation(rocket.GetDirection());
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
