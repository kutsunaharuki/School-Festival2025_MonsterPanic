#include "stdafx.h"
#include "Title.h"
#include "Game.h"
#include "sound/SoundEngine.h"

Title::Title()
{
	
}

Title::~Title()
{

}

bool Title::Start()
{
	AFontRender.SetText(L"Aボタンでスタート");
	AFontRender.SetPosition({ -350.0f,-220.0f,0.0f });
	AFontRender.SetScale(2.4f);

	spriteRender.Init("Assets/modelData/TitleA.dds", 1920.0f, 1080.0f);
	return true;
}

void Title::Update()
{
	switch (m_state) {
	case enState_FadeIn:
		m_currentAlpha -= 0.5f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha <= 0.0f) {
			m_currentAlpha = 0.0f;
			m_state = enState_FadeOut;                 //フェードアウト状態に遷移。
		}
		break;
	case enState_FadeOut:
		m_currentAlpha += 0.5f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha >= 1.0f) {
			m_currentAlpha = 1.0f;
			m_state = enState_FadeIn;                  //フェードイン状態に遷移。
		}
		break;
	}

	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Game>(0, "game");
		DeleteGO(this);
	}
}

void Title::Render(RenderContext& rc)
{
	spriteRender.Draw(rc);
	if (m_currentAlpha > 0.0f) {
		AFontRender.SetColor({ m_currentAlpha,m_currentAlpha,m_currentAlpha,1.0f });
		AFontRender.Draw(rc);
	}
}
