#include "stdafx.h"
#include "MyGame.h"

/*
* The web is game about avoiding obstacles, such as walls and spiders.
* You steer the fly with the mouse towards the blue gate.
* The gate is the gateway to the next level. There are only two levels implemented so far.
* The player and the spiders are animated bitmap sprites consisting of two frames.
* Each level has its own setup function.
* You can use and extend this game for your assignment.
*/

// For an example of pixel-level hit test - check OnUpdate function

CMyGame::CMyGame(void) 
	:  obstacle(400, 300, "obstacle.bmp", CColor::Blue(), 0),
	   background(400,300,"background.bmp",CColor::Black(),0),
	   door(700,500,"door.bmp",CColor::Black(),0),
	   startScreen(400,300,"StartScreen.bmp",CColor::Black(),0)
{
	// TODO: add initialisation here
	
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

	// countdown to start a new level
	if (countdown > 0)
	{
		countdown-=2;
		player.SetSpeed(0);
	}
	else player.SetSpeed(50);

	long t = GetTime();

	obstacle.Update(t);
	player.Update(t);
	// the update of the spiders has been moved into the SpiderControl function

	PlayerControl();
	if (level == 2) SpiderControl();

}

void CMyGame::PlayerControl()
{
	// has the player (fly) hit an obstacle
	if (player.HitTest(&obstacle))
	{
		gamewon = false;
		GameOver();
	}

	// has the player reached the door?
	if (player.HitTest(door.GetPosition()))
	{
		// change to a new level
		if (level == 1)
		{
			level = 2;
			SetupLevel2();
		}
		else
		{
			gamewon = true;
			GameOver();
		}
	}

}
void CMyGame::SpiderControl()
{
    long t = GetTime();

	// collision detection between player and spiders
	for (CSprite* spider : spiderList)
	{
		if (player.HitTest(spider->GetPosition()))
		{
			gamewon = false;
			GameOver();
		}
	}

	// spider movement control
	for (CSprite* spider : spiderList)
	{
		// just in case one escapes
		if (spider->GetX() > 800 || spider->GetY() > 800 || spider->GetX() < 0 || spider->GetY() < 0)
			spider->Delete();

		// probing of a spider has hit an obstacle
		CVector pos = spider->GetPos();
		spider->Update(t);

		if (spider->HitTest(&obstacle))
		{
			// additional test - probe 0.2 second in the future
			spider->Update(t + 200);
			bool bHit = spider->HitTest(&obstacle);
			spider->Update(t);	// back from the future

				
			// we change direction when hitting an obstacle 
			// very simple random movement
			if (bHit) {
				spider->SetPosition(pos);	// if still an obstacle - don't move!
				spider->SetDirection(float(rand() % 360));
				spider->SetRotation(spider->GetDirection() - 90);
			}
		}
	}
	spiderList.remove_if(deleted);
}


void CMyGame::OnDraw(CGraphics* g)
{
	// draw start screen and the selected level when in menu mode
	if (IsMenuMode()) {
		startScreen.Draw(g);
		*g << font(150) << color(CColor::Blue()) << xy(600,300) << level;
		return;
	}

	background.Draw(g);
	obstacle.Draw(g);
	door.Draw(g);
	for (CSprite* spider : spiderList) spider->Draw(g);
    player.Draw(g);

		// print game over at at the centre of the screen
	    // or game won if game has been won
		if (IsGameOverMode())
			if (gamewon)
			{
				*g << font(46) << color(CColor::Green()) << vcenter << center << " GAME WON ";
			}
			else
			*g << font(46) << color(CColor::Red()) << vcenter << center << " GAME OVER ";


	if (countdown > 0)
	{
		*g << font(150) << color(CColor::Blue(2*countdown)) << vcenter << center << level;
	}
	
}

/////////////////////////////////////////////////////
// Game Life Cycle

// one time initialisation
void CMyGame::OnInitialize()
{
	// add animated sequences 

	player.LoadAnimation("fly.bmp", "fly", CSprite::Sheet(2, 1).Row(0).From(0).To(2), CColor::Black());
	// set the static image as stored in "stand" property
	player.SetAnimation("fly",7);

}

// called at the start of a new game - display menu here
void CMyGame::OnDisplayMenu()
{
	// default level
	level = 1;

}

// called when Game Mode entered
void CMyGame::OnStartGame()
{
    score = 0;
	countdown = 0;
	gamewon = false;
	spiderList.delete_all();

	if (level == 1) SetupLevel1();
	if (level == 2) SetupLevel2();
}

// called at the beginning of level 1
void CMyGame::SetupLevel1()
{
	player.SetPosition(100, 100);
	player.SetSpeed(50);
	door.SetPosition(700, 500);
	countdown = 120;
}

// called at the beginning of level 2
void CMyGame::SetupLevel2()
{
	player.SetPosition(700, 500);
	player.SetSpeed(50);
	door.SetPosition(100, 100);
	countdown = 120;

	// create and add first spider
	CSprite* newSpider = new CSprite(200, 100, 0, 0, GetTime());
	newSpider->LoadAnimation("spider.bmp", "run", CSprite::Sheet(2, 1).Row(0).From(0).To(2), CColor::Black());
	newSpider->SetAnimation("run", 7);
	newSpider->SetDirection(float(rand() % 360));
	newSpider->SetRotation(newSpider->GetDirection() - 90);
	newSpider->SetSpeed(50);
	spiderList.push_back(newSpider);

	// create and add second spider
	newSpider = new CSprite(200, 500, 0, 0, GetTime());
	newSpider->LoadAnimation("spider.bmp", "run", CSprite::Sheet(2, 1).Row(0).From(0).To(2), CColor::Black());
	newSpider->SetAnimation("run", 7);
	newSpider->SetDirection(float(rand() % 360));
	newSpider->SetRotation(newSpider->GetDirection() - 90);
	newSpider->SetSpeed(50);
	spiderList.push_back(newSpider);

	// create and add third spider
	newSpider = new CSprite(400, 300, 0, 0, GetTime());
	newSpider->LoadAnimation("spider.bmp", "run", CSprite::Sheet(2, 1).Row(0).From(0).To(2), CColor::Black());
	newSpider->SetAnimation("run", 7);
	newSpider->SetDirection(float(rand() % 360));
	newSpider->SetRotation(newSpider->GetDirection() - 90);
	newSpider->SetSpeed(50);
	spiderList.push_back(newSpider);
}

void CMyGame::SetupLevel3()
{


}

// called when Game is Over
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
		NewGame();

	// --- dealing with menu selections when in Menu Mode
	if (IsMenuMode())
	{
		if (sym == SDLK_F1) 
		{
			level = 1; 
		}

		if (sym == SDLK_F2)
		{
			level = 2; 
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
	player.SetRotation(player.GetDirection()-90);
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
