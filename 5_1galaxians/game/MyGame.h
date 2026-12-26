#pragma once

class CMyGame : public CGame
{
public:
	// Game variables
	int score, lives, livesMax = 5,speed=250,playerSpeed=400,enemyTotal,baseEnemyTotal=4;
	bool lose = false, loselose;

	// Declare sprites
	CSprite player,life;	// player spaceship
	CSpriteList lifes;

	CSprite startscreen;

	CSpriteList shotList;  // list of shots
	CSpriteList enemyList; // list of enemies
	CSpriteList explosionList;


	// sounds
	CSoundPlayer shotSound;
	CSoundPlayer explosionSound;

	// -- my own member functions
	void EnemyControl();
	
public:
	CMyGame(void);
	~CMyGame(void);

	// Per-Frame Callback Funtions (must be implemented!)
	virtual void OnUpdate();
	virtual void OnDraw(CGraphics* g);

	// Game Life Cycle
	virtual void OnInitialize();
	virtual void OnDisplayMenu();
	virtual void OnStartGame();
	virtual void OnGameOver();
	virtual void OnTerminate();

	// Keyboard Event Handlers
	virtual void OnKeyDown(SDLKey sym, SDLMod mod, Uint16 unicode);
	virtual void OnKeyUp(SDLKey sym, SDLMod mod, Uint16 unicode);

	// Mouse Events Handlers
	virtual void OnMouseMove(Uint16 x,Uint16 y,Sint16 relx,Sint16 rely,bool bLeft,bool bRight,bool bMiddle);
	virtual void OnLButtonDown(Uint16 x,Uint16 y);
	virtual void OnLButtonUp(Uint16 x,Uint16 y);
	virtual void OnRButtonDown(Uint16 x,Uint16 y);
	virtual void OnRButtonUp(Uint16 x,Uint16 y);
	virtual void OnMButtonDown(Uint16 x,Uint16 y);
	virtual void OnMButtonUp(Uint16 x,Uint16 y);
};
