#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void)
	// to initialise more sprites here use a comma-separated list
{
	// TODO: add initialisation here
	score = 0;

	cooldown = 0;
}


CMyGame::~CMyGame(void)
{
	// TODO: add destruction code here
}


/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	player.LoadImage("spaceship.bmp",CColor::Black());
	player.SetImage("spaceship.bmp");

}

/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	if (IsMenuMode() || IsGameOver()) return;

	long t = GetTime();

	// update sprites
	player.Update(t);

	// update sprite lists
	for (CSprite* pShot : shotList) pShot->Update(t);
	for (CSprite* pEnemy : enemyList) pEnemy->Update(t); // task 2 - update
	


	// ---- game rules -----

	for (CSprite* shot : shotList)
	{
		// delete shot if reached the top of the screen
		if (shot->GetY() > 600) shot->Delete();
	}
	// remove deleted shotList from list
	shotList.delete_if(deleted);


	// task 3:  remove an enemy once it has left the game world 
	for (CSprite* pEnemy : enemyList)
	{
		if (pEnemy->GetY() < 0)
		{
			score = score - 2;
			pEnemy->Delete();
	    }
	}
	enemyList.delete_if(deleted);


	// task 5: game over rule
	for (CSprite* pEnemy : enemyList)
	{
		if (player.HitTest(pEnemy)) GameOver();
	}
	


	// --- player control ----------

	// if left key pressed move left, if right key pressed move right, otherwise don't move
	if (IsKeyDown(SDLK_LEFT)) player.SetMotion(-400, 0);
	else if (IsKeyDown(SDLK_RIGHT)) player.SetMotion(400, 0);
	else player.SetMotion(0, 0);

	if (IsKeyDown(SDLK_LCTRL) && cooldown==0)
	{
		// dynamically creating a new shot sprite
		CSprite* newShot = new CSprite(player.GetX(), player.GetTop(), "shot.bmp",
			CColor::White(), GetTime());
		// set the motion of the new shot sprite
		newShot->SetMotion(0, 400);
		// add the shot sprite to the list
		shotList.push_back(newShot);
		cooldown = 10;
	}

	if (cooldown > 0) cooldown--;

	// ---- enemy control ----------
	if (rand() % 60 == 0)
	{
		// dynamically create a new enemy sprite
		CSprite* pEnemy = new CSprite(float(rand()%800), 600, "enemy.bmp", CColor::Black(), GetTime());
		
		// set enemy sprite into motion
		pEnemy->SetMotion(0, -100);
		// add enemy sprite to enemyList list
		enemyList.push_back(pEnemy);
	}

	// task 4: test every shot against every enemy
	for (CSprite* pShot : shotList)
	{
		for (CSprite* pEnemy : enemyList)
		{
			if (pShot->HitTest(pEnemy, 1))
			{
			
				// mark shot and enemy for deletion
				pShot->Delete();
				pEnemy->Delete();
				score++;
				explosionSound.Play("explosion.wav");
		    }
	    }
	}
	// remove deleted sprites
	shotList.delete_if(deleted);
	enemyList.delete_if(deleted);
	
}


void CMyGame::EnemyControl()
{
	
}

void CMyGame::OnDraw(CGraphics* g)
{
	
	// draw sprites
	player.Draw(g);	// this will draw the sample rocket sprite

	// draw sprite lists
	for (CSprite* pSprite : shotList) pSprite->Draw(g);
	for (CSprite* pSprite : enemyList) pSprite->Draw(g); // task 2 - draw enemyList

	// print score at position xy(50,570)
	*g << font(28) << color(CColor::Red()) << xy(10, 570) << score;

	// print game over at at the centre of the screen
	if (IsGameOverMode())
		*g << font(46) << color(CColor::Green()) << vcenter << center << " GAME OVER ";
}



// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	score = 0;
	
	StartGame();	// exits the menu mode and starts the game mode
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	// clear sprite lists
	shotList.delete_all();
	enemyList.delete_all();

	// set initial player position and size
	player.SetPosition(300, 20); player.SetSize(32, 40);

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

	// create a shot
	if (sym == SDLK_LCTRL)
	{
		// dynamically creating a new shot sprite
		CSprite* newShot = new CSprite(player.GetX(), player.GetTop(), "shot.bmp", 
			CColor::White(), GetTime());
		// set the motion of the new shot sprite
		newShot->SetMotion(0,400);
		// add the shot sprite to the list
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
