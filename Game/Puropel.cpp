#include "stdafx.h"
#include "Puropel.h"
#include "BackGround.h"
#include "Player.h"

Puropel::Puropel()
{

}

Puropel::~Puropel()
{

}

bool Puropel::Start()
{
	m_puropelRender.Init("Assets/modelData/Spin00.tkm");
	m_puropelRender.SetPosition(m_position);
	m_puropelRender.SetScale(m_scale);
	m_puropelRender.Update();

	physicsStaticObject.CreateFromModel(m_puropelRender.GetModel(),
		m_puropelRender.GetModel().GetWorldMatrix());

	return true;
}

void Puropel::Update()
{
	Move();

	Rotation();

	m_puropelRender.Update();
}

void Puropel::Move()
{
	m_puropelRender.SetPosition(m_position);
	m_puropelRender.Update();
}

void Puropel::Rotation()
{
	m_rot.AddRotationDegZ(10.0f);
	m_puropelRender.SetRotation(m_rot);
	m_puropelRender.Update();
}

void Puropel::Render(RenderContext& rc)
{
	//ÉvÉçÉyÉâÇÃï`âÊÅB
	m_puropelRender.Draw(rc);
}
