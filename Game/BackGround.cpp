#include "stdafx.h"
#include "BackGround.h"

BackGround::BackGround()
{
	m_stageRender.Init("Assets/modelData/Stage.tkm");
	m_stageRender.Update();
	//“–‚½‚è”»’èB
	physicsStaticObject.CreateFromModel(m_stageRender.GetModel(),
		m_stageRender.GetModel().GetWorldMatrix());
	//“–‚½‚è”»’è‚Ì‰ÂŽ‹‰»B
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();
}

BackGround::~BackGround()
{

}

void BackGround::Update()
{

}

void BackGround::Render(RenderContext& rc)
{
	m_stageRender.Draw(rc);
}