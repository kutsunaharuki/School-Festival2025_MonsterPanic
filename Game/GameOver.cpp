#include "stdafx.h"
#include "GameOver.h"
#include "Title.h"
#include "Player.h"
#include "Box.h"

GameOver::GameOver()
{

}

GameOver::~GameOver()
{

}

bool GameOver::Start()
{
	//文字の設定。
	overFontRender.SetText(L"ゲームオーバー");
	//文字の座標。
	overFontRender.SetPosition({-500.0f,100.0f,0.0f});
	//文字の大きさ。
	overFontRender.SetScale(3.2f);

	gameoverRender.Init("Assets/modelData/GameOver11.dds", 1920.0f, 1080.0f);
	gameoverRender.Update();
	return true;
}

void GameOver::Update()
{

	switch (m_state) {
	case enState_FadeIn:
		m_currentAlpha -= 1.0f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha <= 0.0f) {
			m_currentAlpha = 0.0f;
			m_state = enState_FadeOut;          //フェードアウト状態に遷移。
		}
		break;
	case enState_FadeOut:
		m_currentAlpha += 1.0f * g_gameTime->GetFrameDeltaTime();
		if (m_currentAlpha >= 1.0f) {
			m_currentAlpha = 1.0f;
			m_state = enState_FadeIn;           //フェードイン状態に遷移。
		}
		break;
	}


	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "title");
		DeleteGO(this);
	}
}

void GameOver::Render(RenderContext& rc)
{
	gameoverRender.Draw(rc);
	if (m_currentAlpha > 0.0f) {
		overFontRender.SetColor({ m_currentAlpha,m_currentAlpha,m_currentAlpha,0.0f });
		overFontRender.Draw(rc);
	}
}