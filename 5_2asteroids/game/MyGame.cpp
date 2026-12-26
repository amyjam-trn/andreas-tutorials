#include "stdafx.h"
#include "MyGame.h"

CMyGame::CMyGame(void)
{
	score = 0;
	level = 0;

	gamewon=false;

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

	// update sprites here
	player.Update(t);
	if (level >1 )
	{
		ufo.Update(t);
	}

	// todo: update sprite lists
	for (CSprite* shot : shotList) shot->Update(t);
	for (CSprite* asteroid : asteroidList) asteroid->Update(t);
	for (CSprite* asteroid : smallList) asteroid->Update(t);
	for (CSprite* explode : explosionList) explode->Update(t);

	if (score < 0) GameOver();



	// delete a shot if outside of the screen area
	for (CSprite* shot : shotList)
	{
		if (shot->GetY() < 0 || shot->GetY() > 600 || shot->GetX() < 0 || shot->GetX() > 800) shot->Delete();
	}

	// sprite control function
	PlayerControl();
	AsteroidControl();
	if (level >1)
	{
		UFOControl(t);
	}

	// todo: collison detection between shots and asteroids
	// collision detection between asteroids and shots

	for (CSprite* asteroid : asteroidList)
	{
		// Check collision with shots
		for (CSprite* shot : shotList)
		{
			if (asteroid->HitTest(shot))
			{
				asteroid->Delete();
				shot->Delete();
				score += 20;
				for (int i = 0; i < splitNumber; i++)
				{
					CSprite* newSprite = new CSprite(asteroid->GetX(), asteroid->GetY(), "asteroid1.bmp", CColor::Black(), GetTime());
					newSprite->SetDirection(asteroid->GetDirection() - 90 + float(rand() % 180));
					newSprite->SetSpeed(50);
					newSprite->SetHealth(100);
					smallList.push_back(newSprite);
					CSprite* explosion = new CSprite(asteroid->GetX(), asteroid->GetY(), 0, 0, GetTime());
					explosion->AddImage("explosion.bmp", "explode", 5, 5, 0, 0, 4, 4, CColor::Black());
					explosion->SetAnimation("explode", 25);
					explosion->Die(1000);
					explosionList.push_back(explosion);
				}
			}
		}
		if (asteroid->HitTest(&player))
		{
			asteroid->Delete();
			currentHealth -= 3*damage;
		}
	}
	for (CSprite* asteroid : smallList)
	{
		// Check collision with shots
		for (CSprite* shot : shotList)
		{
			if (asteroid->HitTest(shot))
			{
				asteroid->Delete();
				shot->Delete();
				score += 10;
				CSprite* explosion = new CSprite(asteroid->GetX(), asteroid->GetY(), 0, 0, GetTime());
				explosion->AddImage("explosion.bmp", "explode", 5, 5, 0, 0, 4, 4, CColor::Black());
				explosion->SetAnimation("explode", 25);
				explosion->Die(1000);
				explosionList.push_back(explosion);
			}
		}
		if (asteroid->HitTest(&player))
		{
			asteroid->Delete();
			currentHealth -= damage;
		}
	}
	if (currentHealth < 0)
	{
		currentHealth = 0;
	}
	player.SetHealth(currentHealth);

	shotList.delete_if(deleted);
	asteroidList.delete_if(deleted);
	smallList.delete_if(deleted);
	explosionList.delete_if(deleted);
	if (player.GetHealth() < 1 || ufo.HitTest(&player)) GameOver();
	if (level<n_levels+1&&score > ((level*levelUp)-1))
	{
		level++;
		SetupLevel(level);
	}
	if (score>0 && asteroidList.size()==0 && smallList.size()==0)
	{
		gamewon = true;
		GameOver();
	}
}

void CMyGame::PlayerControl()
{

	// --- player control ----------

	// acceleration
	if (IsKeyDown(SDLK_w)&&player.GetSpeed()<maxSpeed) player.SetSpeed(player.GetSpeed() + acceleration);
	if (IsKeyDown(SDLK_s)&&player.GetSpeed()>0) player.SetSpeed(player.GetSpeed() - acceleration);
	
	// drag
	player.SetSpeed(player.GetSpeed() -drag);

	// min and max speed
	if (player.GetSpeed() > maxSpeed) player.SetSpeed(maxSpeed);
	if (player.GetSpeed() < 0) player.SetSpeed(0);
	
	// wrap-around effect - screen size 800x600
	if (player.GetX() < 0) player.SetX(800);
	if (player.GetX() > 800) player.SetX(0);
	if (player.GetY() < 0) player.SetY(600);
	if (player.GetY() > 600) player.SetY(0);


}

void CMyGame::AsteroidControl()
{
	
	if (score < endLimit)
	{
		int x[4] = { 0 ,0,800,800 };
		int y[4] = { 0,600,600,0 };
		// spawn from the bottom right hand corner 1
		for (int i = 0; i < 4; i++)
		{
			if (rand() % spawnRate == 0)
			{
				CSprite* newSprite = new CSprite(x[i], y[i], "asteroid2.bmp", CColor::Black(), GetTime());
				newSprite->SetDirection((90.0f * i) + float(rand() % 90));
				newSprite->SetSpeed(50);
				newSprite->SetHealth(100);
				asteroidList.push_back(newSprite);
			}
			if (rand() % spawnRate == 0)
			{
				CSprite* newSprite = new CSprite(x[i], y[i], "asteroid1.bmp", CColor::Black(), GetTime());
				newSprite->SetDirection((90.0f * i) + float(rand() % 90));
				newSprite->SetSpeed(50);
				newSprite->SetHealth(100);
				smallList.push_back(newSprite);
			}
		}
	}


	// todo: wrap-around effect for asteroids
	for (CSprite* asteroid : asteroidList)
	{
		if (asteroid->GetX() < 0) asteroid->SetX(800);
		if (asteroid->GetX() > 800) asteroid->SetX(0);
		if (asteroid->GetY() < 0) asteroid->SetY(600);
		if (asteroid->GetY() > 600) asteroid->SetY(0);
	}
	for (CSprite* asteroid : smallList)
	{
		if (asteroid->GetX() < 0) asteroid->SetX(800);
		if (asteroid->GetX() > 800) asteroid->SetX(0);
		if (asteroid->GetY() < 0) asteroid->SetY(600);
		if (asteroid->GetY() > 600) asteroid->SetY(0);
	}
}

void CMyGame::UFOControl(long time)
{
	if (ufo.GetX() < 1+ ufo.GetWidth() / 2)
	{
		ufo.SetX(ufo.GetWidth()/2);
		ufo.SetDirection(90);
	}
	if (ufo.GetX() > 799- ufo.GetWidth() / 2)
	{
		ufo.SetX(800- ufo.GetWidth() / 2);
		ufo.SetDirection(-90);
	}
	ufo.SetY(ufo.GetY() + sin(M_PI * time / 1000));
}


void CMyGame::OnDraw(CGraphics* g)
{
	// TODO: add drawing code here
	
	if (IsMenuMode())
	{
		startScreen.Draw(g);
		return;
	}
   

	// todo: draw sprite lists
    for (CSprite* shot : shotList) shot->Draw(g);
	for (CSprite* asteroid : asteroidList) asteroid->Draw(g);
	for (CSprite* asteroid : smallList) asteroid->Draw(g);
	for (CSprite* explode : explosionList) explode->Draw(g);
	
	
	// draw player sprite
	player.Draw(g);
	if (level >1)
	{
		ufo.Draw(g);
	}
	 // print score
	*g << font(28) << color(CColor::Red()) << xy(10, 570) <<"Score: " <<score;
	if (level < n_levels + 1)
	{
		*g << font(28) << color(CColor::Blue()) << xy(10, 510) << "Level: " << level;
	}
	else
	{
		*g << font(28) << color(CColor::Blue()) << xy(10, 510) << "Endgame";
	}
	//*g << font(28) << color(CColor::Yellow()) << xy(10, 480) << "Spawn Rate: " << spawnRate;
	*g << font(28) << color(CColor::Green()) << xy(10, 540) << "Health: " << currentHealth;
	// print game over at at the centre of the screen or game won
	if (IsGameOverMode())
	{
		if (gamewon)
		{
			*g << font(46) << color(CColor::Green()) << vcenter << center << " GAME WON ";
		}
		else
		{
			*g << font(46) << color(CColor::Red()) << vcenter << center << " GAME OVER ";
		}
	}
	
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	player.LoadImage("spaceship.bmp", CColor::Black());
	player.SetImage("spaceship.bmp");

	startScreen.LoadImage("StartScreen.bmp", CColor::Black());
	startScreen.SetImage("StartScreen.bmp");
	startScreen.SetPosition(400, 300);
	ufo.LoadImage("ufo.bmp", CColor::White());
	ufo.SetImage("ufo.bmp");
	

}

// called when a new game is requested (e.g. when F2 pressed)
// use this function to prepare a menu or a welcome screen
void CMyGame::OnDisplayMenu()
{
	// default level
	level = 1;
	
}


void CMyGame::SetupLevel1()
{
	//ufo.SetY(-50);
	//ufo.SetSpeed(0);
	ufo.Delete();
}


/*void CMyGame::SetupLevel2()
{
	// todo: Set UFO into position and motion
	
}*/

void CMyGame::SetupLevel(int level)
{
	// todo: Set UFO into position and motion
	if (level == 2)
	{
		ufo.UnDelete();
		ufo.SetY(floor(rand() % 600));
		ufo.SetX(ufo.GetWidth() / 2);
		ufo.SetVelocity(ufoSpeed, 0);
	}
	else
	{
		ufo.SetPos(ufo.GetPos());
		ufo.SetVelocity(ufo.GetVelocity());
	}
	spawnRate -= maxSpawnRate/n_levels;
}

// called when a new game is started
// as a second phase after a menu or a welcome screen
void CMyGame::OnStartGame()
{
	score = 0;
	gamewon = false;
	spawnRate = maxSpawnRate;
	// clear lists
	shotList.delete_all();
	asteroidList.delete_all();
	smallList.delete_all();
	explosionList.delete_all();

	player.SetPosition(400, 300);
	player.SetSpeed(0);
	player.SetDirection(0);
	player.SetRotation(0);

	currentHealth = maxHealth;

	if (level == 1)
	{
		SetupLevel1();
	}
	if (level == 2)
	{
		SetupLevel(2);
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
	if (!IsMenuMode() && sym == SDLK_F2)
	{
		//level = 1;
		NewGame();
	}

	// --- dealing with menu selections when in Menu Mode
	if (IsMenuMode())
	{
		if (sym == SDLK_1)
		{
			level = 1;
			StartGame();
		}
		else if (sym == SDLK_2)
		{
			level = 2;
			StartGame();
		}
	}
}

void CMyGame::OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode)
{
}


/////////////////////////////////////////////////////
// Mouse Events Handlers

void CMyGame::OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle)
{
	player.SetDirection(x - player.GetX(), y - player.GetY());
	player.SetRotation(player.GetDirection() - 0);
}

void CMyGame::OnLButtonDown(Uint16 x,Uint16 y)
{
	CSprite*newShot = new CSprite(player.GetX(), player.GetY(), "shot.bmp", CColor::White(), GetTime());
	newShot->SetDirection(player.GetRotation());
	newShot->SetSpeed(500 + player.GetSpeed());
	shotList.push_back(newShot);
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
