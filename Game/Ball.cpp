#include "stdafx.h"
#include "Ball.h"
#include "Game.h"
#include "Player.h"
#include "GameClear.h"

using namespace std;
namespace
{
	float GET_BALL_LENGTH = 100.0f;
}

Ball::Ball()
{

}

Ball::~Ball()
{

}

bool Ball::Start()
{

	m_ball.Init("Assets/modelData/StoneMonster.tkm");
	m_ball.SetPosition(m_position);
	m_ball.SetScale(m_scale);
	m_ball.Update();

	physicsStaticObject.CreateFromModel(m_ball.GetModel(),
		m_ball.GetModel().GetWorldMatrix());

	m_player = FindGO<Player>("player");

	game = FindGO<Game>("game");

	auto gameclear = FindGO<GameClear>("gameclear");
	return true;
}

void Ball::Update()
{
	if (m_position.z >= 500.0f)
	{
		DeleteGO(this);
		return;
	}

	if (isDead)
	{
		DeleteGO(this);
		return;
	}

	//Ballの距離を出す式。
	Vector3 diff = m_player->m_position - m_position;

	if (diff.Length() <= GET_BALL_LENGTH)
	{
		m_player->ballCount += 1;
		DeleteGO(this);
	}

	//移動処理。
	Move();

	//更新処理。
	m_ball.Update();
}

void Ball::Move()
{
	//ボールの座標。
	m_position.z += 3.5f;
	m_ball.SetPosition(m_position);

	//移動速度の設定。
	moveSpeed.z += 3.0f;
}

void Ball::Render(RenderContext& rc)
{
	//ボールの描画処理。
	m_ball.Draw(rc);
}
