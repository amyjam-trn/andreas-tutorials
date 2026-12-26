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
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	player.LoadImage("spaceship.bmp", CColor::Black());
	player.SetImage("spaceship.bmp");
	life.LoadImage("spaceship.bmp", CColor::Black());
	life.SetImage("spaceship.bmp");

	startscreen.LoadImage("startscreen.bmp");
	startscreen.SetImage("startscreen.bmp");

}


/////////////////////////////////////////////////////
// Per-Frame Callback Funtions (must be implemented!)

void CMyGame::OnUpdate()
{
	if (IsMenuMode() || IsGameOver()) return;

	long t = GetTime();
	loselose = true;
	// update sprites
	player.Update(t);

	// update sprite lists
	for (CSprite* shot : shotList)
	{
		shot->Update(t);
		if (shot->GetY() > 600) shot->Delete();
	}
	for (CSprite* explosion : explosionList)
	{
		explosion->Update(t);
	}
	for (CSprite* enemy : enemyList)
	{
		enemy->Update(t);
		if (player.HitTest(enemy)||(enemy->GetBottom()<0 && loselose == true))
		{
			lives--;
			explosionSound.Play("explosion.wav");
			CSprite* explod = new CSprite(player.GetX(), player.GetY(), "explosion.bmp", CColor::Black(), GetTime());
			explosionList.push_back(explod);
			explod->AddImage("explosion3A.bmp", "explosion", 3, 1, 0, 0, 2, 0, CColor::Black());
			explod->SetAnimation("explosion", 3);
			explod->Die(1000);
			lose = true;
			loselose == false;
			
		}
	}
	if (lives < 1) GameOver();
	if (lose == true)
	{
		enemyList.delete_all();
		lose = false;
		player.SetPosition(300, 20);
		int x, y;
		enemyTotal = baseEnemyTotal;
		for (x = 100; x <= 500; x = x + 50)
		{
			for (y = 400; y <= 400+(50*(enemyTotal-1)); y = y + 50)
			{
				CSprite* pEnemy = new CSprite(x, y, "enemy.bmp", CColor::Black(), GetTime());
				enemyList.push_back(pEnemy);
				pEnemy->AddImage("enemy3A.bmp", "enemy", 3, 1, 0, 0, 2, 0, CColor::Black());
				pEnemy->SetAnimation("enemy", 3);
				pEnemy->SetMotion(speed, 0);
			}
		}
	}
	for (CSprite* enemy : enemyList)
	{
		if (enemy->GetLeft() < 1)
		{
			for (CSprite* enemy : enemyList)
			{
				enemy->SetMotion(speed,0);
				enemy->SetY(enemy->GetY()-20);
			}
			break;
		}
		else if (enemy->GetRight() > GetWidth()-1)
		{
			for (CSprite* enemy : enemyList)
			{
				enemy->SetMotion(-speed, 0);
				enemy->SetY(enemy->GetY() - 20);
			}
			break;
		}
	}
	
	
	


	// ---- game rules -----

	


	// remove an enemy once it has left the game world 
	


	//  game over rule
	if (score < 0) GameOver();


	// --- player control ----------

	// if left key pressed move left, if right key pressed move right, otherwise don't move
	if (IsKeyDown(SDLK_LEFT) && player.GetLeft() > 0) player.SetMotion(-playerSpeed, 0);
	else if (IsKeyDown(SDLK_RIGHT) && player.GetRight() < GetWidth()) player.SetMotion(playerSpeed, 0);
	else player.SetMotion(0, 0);

	// ---- enemy control ----------
	
	EnemyControl();

	// TODO: task 2: collision detection between every shot against every enemy
	for (CSprite* shot : shotList)
	{
		for (CSprite* enemy : enemyList)
		{
			if (enemy->HitTest(shot, 1))
			{
				enemy->Delete();
				shot->Delete();
				explosionSound.Play("explosion.wav");
				score++;
				CSprite* explod = new CSprite(enemy->GetX(), enemy->GetY(), "explosion.bmp", CColor::Black(), GetTime());
				explosionList.push_back(explod);
				explod->AddImage("explosion3A.bmp", "explosion", 3, 1, 0, 0, 2, 0, CColor::Black());
				explod->SetAnimation("explosion", 3);
				explod->Die(1000);
			}
		}
	}
	// TODO: remove deleted sprites from lists
	shotList.delete_if(deleted);
	enemyList.delete_if(deleted);
	explosionList.delete_if(deleted);
	if (enemyList.empty()) 
	{
		enemyTotal += 1;
		int x, y;
		for (x = 100; x <= 500; x = x + 50)
		{
			for (y = 550; y >= 550-(50*(enemyTotal-1)); y = y - 50)
			{
				CSprite* pEnemy = new CSprite(x, y, "enemy.bmp", CColor::Black(), GetTime());
				enemyList.push_back(pEnemy);
				pEnemy->AddImage("enemy3A.bmp", "enemy", 3, 1, 0, 0, 2, 0, CColor::Black());
				pEnemy->SetAnimation("enemy", 3);
				pEnemy->SetMotion(speed, 0);
			}
		}
	}
}

// TODO: Task 3 - swarm movement of enemy sprites
void CMyGame::EnemyControl()
{
	// this code controls the movement of the enemy swarm
	
	
}

void CMyGame::OnDraw(CGraphics* g)
{
	if (IsMenuMode())
	{
		startscreen.Draw(g);
		return;
	}

	// draw sprites
	player.Draw(g);	// this will draw the sample rocket sprite
	for (int n = 1; n <= lives; n++)
	{
		life.SetSize(16,20);
		life.SetPos(GetWidth()-(n * 20), GetHeight()-12);
		life.Draw(g);
	}

	// draw sprite lists
	for (CSprite* shot : shotList) shot->Draw(g);
	for (CSprite* enemy : enemyList) enemy->Draw(g);
	for (CSprite* explosion : explosionList) explosion->Draw(g);
	// print score at position xy(50,570)
	*g << font(28) << color(CColor::Red()) << xy(10, 570) << score;
	*g << font(20) << color(CColor::Red()) << xy(GetWidth() - ((20*livesMax)+65), 577) << "Lives: ";

	// print game over at at the centre of the screen
	if (IsGameOverMode())
		*g << font(46) << color(CColor::Green()) << vcenter << center << " GAME OVER ";
}



// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	// setup the menu or startscreen
	startscreen.SetPosition(400, 300);
	
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	score = 0;
	lives = livesMax;
	enemyTotal = baseEnemyTotal;
	// clear sprite lists
	shotList.delete_all();
	enemyList.delete_all();
	explosionList.delete_all();
	
	// set initial player position and size
	player.SetPosition(300, 20); player.SetSize(32, 40);
	// creating the enemy swarm
	int x, y;
	for (x = 100; x <= 500; x = x + 50)
	{
		for (y = 400; y <= 550; y = y + 50)
		{
			CSprite* pEnemy = new CSprite(x,y,"enemy.bmp",CColor::Black(),GetTime());
			enemyList.push_back(pEnemy);
			pEnemy->AddImage("enemy3A.bmp","enemy",3,1,0,0,2,0,CColor::Black());
			pEnemy->SetAnimation("enemy",3);
			pEnemy->SetMotion(speed,0);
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
	{
		NewGame();
	}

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
		shotSound.Play("cheer.wav");

		newShot->SetStatus(1);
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
	shotSound.Play("explosion.wav");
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
