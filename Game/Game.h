#pragma once

#include "Level3DRender/LevelRender.h"


class Player;
class BackGround;
class GameCamera;
class Title;
class GameClear;
class GameOver;
class Ball;
class Box;
class Puropel;

class Game : public IGameObject
{
public:
	Game();
	~Game();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	float m_timer = 60.0f;
	//ボックスを時間経過で出す設定。
	//ボックスうを時間経過で出す設定。
	float m_spawnTimer = 0.0f;
	const float m_spawnInterval = 5.0f;
	std::vector<Vector3>m_ballSpawnPositions;
	std::vector<Vector3>m_boxSpawnPositions;
	std::vector<Ball*> m_balls;
	std::vector<Box*> m_boxs;


	FontRender timeFontRender;
	FontRender fontRender;
	FontRender ballFontRender;

	Player         *      m_player   = nullptr;
	Title          *      title      = nullptr;
	BackGround     *      backGround = nullptr;
	GameCamera     *      gameCamera = nullptr;
	SkyCube        *      m_skyCube  = nullptr;
	GameClear      *      gameclear  = nullptr;
	GameOver       *      gameover   = nullptr;
	Ball           *      ball       = nullptr;
	Box            *      box        = nullptr;
	Puropel        *      puropel    = nullptr;
};

