#pragma once

class CMyGame : public CGame
{
public:
	// Game variables
	int score;
	int level;
	int damage = 10, splitNumber = 2, maxHealth = 100, currentHealth;
	int maxSpeed = 100, acceleration = 1, drag = 0, maxSpawnRate = 300;
	int	spawnRate=maxSpawnRate;
	int ufoSpeed = 150, levelUp=100, n_levels=5, endLimit=n_levels*levelUp;
	bool gamewon;

	// Define sprites and other instance variables here
	CSprite player,ufo;	// Player spaceship
	CSprite startScreen;

	CSpriteList shotList;  // sprite list of shots
	CSpriteList asteroidList,smallList;  // sprite list of asteroids
	CSpriteList explosionList; // sprite list of explosions

	
	// -----    your new member functions ------
	void SetupLevel1();
	void SetupLevel2();
	void SetupLevel(int level);
	void PlayerControl();
	void AsteroidControl();

	void UFOControl(long time);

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
