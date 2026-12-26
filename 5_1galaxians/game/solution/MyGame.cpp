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

	long t = GetTime();

	// update sprites
	player.Update(t);

	// update sprite lists
	for (CSprite* pShot : shotList) pShot->Update(t);
	for (CSprite* pEnemy : enemyList) pEnemy->Update(t); //  update bombs
	
	for (CSprite* pExplosion : explosions) pExplosion->Update(t); //  update explosions
	for (CSprite* bomb : bombs) bomb->Update(t); // update bombs


	// ---- game rules -----
    // delete shot if reached the top of the screen
	for (CSprite* shot : shotList)
	{
		
		if (shot->GetY() > 600) shot->Delete();
	}
	// remove deleted shotList from list
	shotList.delete_if(deleted);


	// remove an enemy once it has left the game world 
	for (CSprite* pEnemy : enemyList)
	{
		if (pEnemy->GetY() < 0)
		{
			score = score - 2;
			pEnemy->Delete();
	    }
	}
	enemyList.delete_if(deleted);

	// creating bombs dynamically at random enemy position 
	for (CSprite* pEnemy : enemyList)
	{
		if (rand() % 5000 == 0)
		{
			CSprite* bomb = new CSprite(pEnemy->GetX(), pEnemy->GetY(), "shot2.bmp",CColor::White(), GetTime());
			bomb->SetMotion(0, -200);

			bombs.push_back(bomb);
		}
	}

	//  collision detection between player and bombs
	for (CSprite* bomb : bombs)
	{
		if (player.HitTest(bomb))
		{
			lives--;
			bomb->Delete();
			if (lives == 0) GameOver();
		}

	}
	bombs.delete_if(deleted);

	// game over rule
	if (score < 0) GameOver();


	// --- player control ----------

	// if left key pressed move left, if right key pressed move right, otherwise don't move
	if (IsKeyDown(SDLK_LEFT)) player.SetMotion(-400, 0);
	else if (IsKeyDown(SDLK_RIGHT)) player.SetMotion(400, 0);
	else player.SetMotion(0, 0);

	// ---- enemy control ----------
	
	EnemyControl();

	// test every shot against every enemy
	for (CSprite* pShot : shotList)
	{
		for (CSprite* pEnemy : enemyList)
		{
			if (pShot->HitTest(pEnemy, 1))
			{
				// dynamically create explosion sprite
				CSprite* pExplosion = new CSprite(pEnemy->GetX(), pEnemy->GetY(), 0, 0, GetTime());
				// setup explosion animation sequence
				pExplosion->AddImage("explosion3A.bmp", "explode", 3,1,0,0,2,0, CColor::Black());
				// play explosion animation
				pExplosion->SetAnimation("explode", 5);
				// set explosion animation to die in 500ms
				pExplosion->Die(500); // remove in 500ms
				// add explosion animation sprite to explosions sprite list
				explosions.push_back(pExplosion);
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
	explosions.delete_if(deleted);
}

// task 9 - swarm movement of enemy sprites
void CMyGame::EnemyControl()
{
	// this code controls the movement of the enemy swarm
	for (CSprite* pEnemy : enemyList)
	{
		if (pEnemy->GetX() < 0)
		{
			for (CSprite* pS : enemyList)
			{
				pS->SetMotion(50, 0);
				pS->SetY(pS->GetY() - 50);
			}
			break;
		}

		if (pEnemy->GetX() > 800)
		{
			for (CSprite* pS : enemyList)
			{
				pS->SetMotion(-50, 0);
				pS->SetY(pS->GetY() - 50);
			}
			break;
		}
	}
}

void CMyGame::OnDraw(CGraphics* g)
{
	if (IsMenuMode())
	{
		startScreen.Draw(g);
		return;
	}

	// draw sprites
	player.Draw(g);	// this will draw the sample rocket sprite
    // draw number of lives
	CVector pos = player.GetPosition();
	for (int n = 50; n <= lives * 50; n += 50)
	{
		player.SetX(float(n));
		player.Draw(g);
	}
	player.SetPosition(pos);


	// draw sprite lists
	for (CSprite* pSprite : shotList) pSprite->Draw(g);
	for (CSprite* pSprite : enemyList) pSprite->Draw(g); // draw enemyList
	for (CSprite* pExplosion : explosions) pExplosion->Draw(g); //  draw explosions
	for (CSprite* bomb : bombs) bomb->Draw(g); // draw bombs

	// print score at position xy(50,570)
	*g << font(28) << color(CColor::Red()) << xy(10, 570) << score;

	*g << font(28) << color(CColor::Green()) << xy(10, 20) << lives;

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
	startScreen.LoadImage("startScreen.bmp");
	startScreen.SetImage("startScreen.bmp");

}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	startScreen.SetPosition(400, 300);
	score = 0;
	lives = 3;
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{

	// clear sprite lists
	shotList.delete_all();
	enemyList.delete_all();
	explosions.delete_all();
	bombs.delete_all();

	// set initial player position and size
	player.SetPosition(300, 20); player.SetSize(32, 40);

	// creating the enemy swarm
	int x, y;
	for (x = 100; x <= 500; x = x + 50)
	{
		for (y = 400; y <= 550; y = y + 50)
		{
			// dynamically create a new enemy sprite 
			CSprite* pEnemy = new CSprite(float(x), float(y), 0, 0, GetTime());
			//  add fly animation frames from enemy3A.bmp sheet to sprite
			pEnemy->AddImage("enemy3A.bmp", "fly", 3,1,0,0,2,0, CColor::Black());
			// play fly animation with 10 fps
			pEnemy->SetAnimation("fly", 10);
			// set enemy sprite into motion
			pEnemy->SetMotion(-50, 0);
			// add enemy sprite to enemyList list
			enemyList.push_back(pEnemy);

		}
	}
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
	if (IsMenuMode()) StartGame();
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
