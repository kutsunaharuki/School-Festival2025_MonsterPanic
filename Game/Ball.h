#pragma once

class Player;
class Game;
class GameClear;

class Ball:public IGameObject
{
public:
	Ball();
	~Ball();
	bool Start();
	void Update();
	void Move();
	void Render(RenderContext& rc);

	ModelRender m_ball;
	PhysicsStaticObject physicsStaticObject;
	Vector3 m_position = Vector3(320.0f, 350.0f, -500.0f);    //ボールの座標。
	Vector3 m_pos1     = Vector3::Zero;                       //ボール1の座標。
	Vector3 moveSpeed = Vector3::Zero;                        //ボールの速さ。
	Vector3 m_scale    = Vector3(3.5f, 3.5f, 3.5f);           //ボールの大きさ。
	
	Player          *    m_player  = nullptr;
	Game            *    game      = nullptr;
	GameClear       *    gameclear = nullptr;

	bool isDead = false;
};

