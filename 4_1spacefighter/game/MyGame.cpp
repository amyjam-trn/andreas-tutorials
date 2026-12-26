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
	if (IsMenuMode() || IsGameOver()) return;

	Uint32 t = GetTime();

	// update sprites here
	player.Update(t);
	//enemy.Update(t);


	// update shots list
	for (CSprite* shot : shotList)
	{
		shot->Update(t);
	}
	for (CSprite* enemyp : enemies)
	{
		enemyp->Update(t);
		if (enemyp->HitTest(&player))
		{
			GameOver();
		}
		if (enemyp->GetY() < 0)
		{
			enemyp->Delete();
			score--;
		}
		enemyp->SetX(enemyp->GetX()+sin(enemyp->GetY()/30));
	}

	// ---- game rules -----
	

	if (score < 0) GameOver();

	// shot rules
	for (CSprite* shot : shotList)
	{
		// delete a shot if it has reached the top of the screen
		if (shot->GetY() > 600) shot->Delete();
		for (CSprite* enemyp : enemies)
		{
			if (enemyp->HitTest(shot))
			{
				explosionSound.Play("twang.wav");
				shot->Delete(); // set sprite to be deleted 
				enemyp->Delete();
				score++;
				score++;
			}
		}
		// delete shots if there is a collision with the enemy
		
	}
    // remove deleted sprites from list
	shotList.delete_if(deleted);
	enemies.delete_if(deleted);

	// TODO: create new enemy sprites dynamically here approx. every two seconds
	if (rand() % 60 == 0)
	{
		CSprite* enemy2 = new CSprite(float(rand()%800),600,"enemy.bmp",CColor::Black(),t);// TODO: dynamically create new enemy sprites
		enemy2->SetMotion(0,-150);// set enemy sprite into motion
		enemies.push_back(enemy2);// add enemy sprite to enemies sprite list
	}

	// --- player control ----------
	// if left key pressed move left, if right key pressed move right, otherwise don't move
	if (IsKeyDown(SDLK_LEFT)) player.SetMotion(-400, 0);
	else if (IsKeyDown(SDLK_RIGHT)) player.SetMotion(400, 0);
	else player.SetMotion(0, 0);

}

void CMyGame::OnDraw(CGraphics* g)
{
	// TODO: add drawing code here
	player.Draw(g);	
	// draw sprites in sprite list
	for (CSprite* shot : shotList)
	{
		shot->Draw(g);
	}

	for (CSprite* enemyp : enemies)
	{
		enemyp->Draw(g);
	}
	// print score at position xy(50,570)
	*g << font(28) << color(CColor::Red()) << xy(10, 570) << score;

	// print game over at at the centre of the screen
	if (IsGameOverMode())
		*g << font(46) << color(CColor::Green()) << vcenter << center << " GAME OVER ";
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	player.LoadImage("spaceship.bmp", CColor::Black());
	player.SetImage("spaceship.bmp");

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
    player.SetPosition(300, 20);
	shotList.delete_all();
	enemies.delete_all();
	score = 0;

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

	// create a shot instance when left control key is pressed
	if (sym == SDLK_LCTRL)
	{
		// dynamically creating a new shot sprite
		CSprite* newShot = new CSprite(player.GetX(), player.GetTop(), 
			"shot.bmp", CColor::White(), GetTime());
		// set the motion of the new shot sprite
		newShot->SetMotion(0, 400);
		// add the dynamically created shot sprite to the list
		shotList.push_back(newShot);
		// play shot sound
		shotSound.Play("shot.wav");
	}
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
