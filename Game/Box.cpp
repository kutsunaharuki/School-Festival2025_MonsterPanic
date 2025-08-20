#include "stdafx.h"
#include "Box.h"
#include "Game.h"
#include "Player.h"
#include "GameOver.h"

using namespace std;
namespace
{
	float GET_BOX_LENGTH = 120.0f;
}

Box::Box()
{

}

Box::~Box()
{

}

bool Box::Start()
{
	m_box.Init("Assets/modelData/Box02.tkm");
	m_box.SetPosition(m_position);
	m_box.SetScale(m_scale);
	m_box.Update();

	physicsStaticObject.CreateFromModel(m_box.GetModel(),
		m_box.GetModel().GetWorldMatrix());

	m_player = FindGO<Player>("player");

	game = FindGO<Game>("game");

	auto gameover = FindGO<GameOver>("gameover");
	return true;
}

void Box::Update()
{
	if (m_position.z >= 500.0f) {
		DeleteGO(this);
		return;
	}

	if (isDead) 
	{
		DeleteGO(this);
		return;
	}

	Vector3 diff = m_player->m_position - m_position;

	if (diff.Length() <= GET_BOX_LENGTH)
	{
		auto gameover = NewGO<GameOver>(0, "gameover");
		DeleteGO(game);
	}

	Move();

	m_box.Update();
}

void Box::Move()
{
	//ボックスの速さ。
	m_position.z += 2.0f;
	m_box.SetPosition(m_position);

	//移動速度の設定。
	moveSpeed.z += 2.5f;
}

void Box::Render(RenderContext& rc)
{
	m_box.Draw(rc);
}