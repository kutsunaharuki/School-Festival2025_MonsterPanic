#pragma once

class Game;
class Player;
class GameOver;

class Box:public IGameObject
{
public:
	Box();
	~Box();
	bool Start();
	void Update();
	void Move();
	void Render(RenderContext& rc);

	ModelRender m_box;
	PhysicsStaticObject physicsStaticObject;

	Vector3 m_position = Vector3(50.0f, 130.0f, -500.0f);    //ボックスの座標。
	Vector3 m_pos1     = Vector3::Zero;                      //ボックス1の座標。
	Vector3 m_scale    = Vector3(4.0f, 1.0f, 1.2f);          //ボックスの大きさ。
	Vector3 moveSpeed  = Vector3::Zero;                      //ボックスの速さ。

	Game          *     game       = nullptr;
	Player        *     m_player   = nullptr;
	GameOver      *     gameover   = nullptr;

	bool isDead = false;
};

