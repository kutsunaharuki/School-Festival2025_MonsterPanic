#pragma once
class Player;
class Game;

class Puropel:public IGameObject
{
public:
	Puropel();
	~Puropel();
	bool Start();
	void Update();
	void Move();
	void Rotation();
	void Render(RenderContext& rc);

	ModelRender m_puropelRender;
	Quaternion m_rot;
	PhysicsStaticObject physicsStaticObject;

	Vector3 m_position = Vector3(50.0f, 520.0f, 850.0f);   //プロペラの座標。
	Vector3 m_scale = Vector3(2.0f, 2.0f, 2.0f);           //プロペラの大きさ。

	Player          *       m_player      = nullptr;
	Game            *       game          = nullptr;
};

