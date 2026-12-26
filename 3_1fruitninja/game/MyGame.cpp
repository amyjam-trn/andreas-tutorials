#include "stdafx.h"
#include "MyGame.h"
#include <sstream>

CMyGame::CMyGame(void)
{
	// TODO: add initialisation here

	// set score to zero
	score=0;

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

	// ----- updating sprites -----------

	player.Update(t);
	cherry.Update(t);
	apple.Update(t);
	pear.Update(t);
	pear.SetDirection(pear.GetDirection()+1);


	// --------- game rules ---------------
	if (cherry.HitTest(&player))
	{
		score++;
		cherry.SetPosition(rand() % 800, 600);
	}
	else if (cherry.GetY() < 1)
	{
		cherry.SetPosition(rand() % 800, 600);
	}
	if (apple.HitTest(&player))
	{
		GameOver();
	}
	else if (apple.GetY() < 1)
	{
		apple.SetPosition(rand() % 800, 600);
		apple.SetSpeed(rand() % 80 + 40);
	}
	if (pear.HitTest(&player))
	{
		score--;
		peardir = rand() % 360;
		pearspeed = (rand() % 160)+80;
		radius = 0.917 * pearspeed;
		sincosval = M_PI * ((peardir - 90) / 180);
		pear.SetDirection(peardir);
		pear.SetSpeed(pearspeed);
		pear.SetPosition(400 + (radius * sin(sincosval)), 300 + (radius * cos(sincosval)));
	}
}

void CMyGame::OnDraw(CGraphics* g)
{

	   // draw player
       
	    player.Draw( g);
		cherry.Draw(g);
		apple.Draw(g);
		pear.Draw(g);

		
		// draw all fruit here
		

		// print score at position xy(50,570)
		*g << font(28) << color(CColor::Red()) << xy(10,570) << score;

		// print game over at at the centre of the screen
		if ( IsGameOverMode())
			*g << font(46) << color(CColor::Green()) << vcenter << center << " GAME OVER ";
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	cherry.LoadImage("cherry.bmp", CColor::Black());
	cherry.SetImage("cherry.bmp");
	pear.LoadImage("pear.bmp", CColor::Black());
	pear.SetImage("pear.bmp"); 
	apple.LoadImage("apple.bmp", CColor::Black());
	apple.SetImage("apple.bmp"); 
	player.LoadImage("greenmonster.bmp", CColor::Black());
	player.SetImage("greenmonster.bmp");


}

// called at the start of a new game - display menu here
void CMyGame::OnDisplayMenu()
{
	
	// now start the game
	StartGame();
}



// called when Game Mode entered
void CMyGame::OnStartGame()
{
	pearspeed = rand()%160+80;
	radius = 0.917 * pearspeed;
	peardir = rand() % 360;
	sincosval = M_PI * ((peardir - 90) / 180);
	player.SetPosition(400, 20);
	player.SetOmega(200);
	cherry.SetPosition(rand()%800, 600);
	cherry.SetDirection(180);
	cherry.SetSpeed(100);
	apple.SetPosition(rand() % 800, 600);
	apple.SetDirection(180);
	apple.SetSpeed(rand()%80+40);
	pear.SetDirection(peardir);
	pear.SetSpeed(pearspeed);
	pear.SetPosition(400+(radius*sin(sincosval)), 300+(radius*cos(sincosval)));
	score = 0;
	HideMouse();
}

// called when Game is Over
void CMyGame::OnGameOver()
{
	ShowMouse();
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
	// synchronise horizontal paddle position with the mouse position 
	if (IsGameMode()) player.SetPosition(x,y);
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
