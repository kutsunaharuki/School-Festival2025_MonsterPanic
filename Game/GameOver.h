#pragma once

class GameOver:public IGameObject
{
public:
	GameOver();
	~GameOver();
	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void StartFadeIn()
	{
		m_state = enState_FadeIn;
	}

	void StartFadeOut()
	{
		m_state = enState_FadeOut;
	}

	float GetCurrentAlpha() const
	{
		return m_currentAlpha;
	}

	SpriteRender gameoverRender;

	enum EnState {
		enState_FadeIn,
		enState_FadeOut
	};

	EnState m_state = enState_FadeIn;    //状態。
	FontRender overFontRender;           //フェードイン、フェードアウト用のフォントレンダー。
	float m_currentAlpha = 1.0f;         //現在のα値。ここを変更すると画像が透明になる。
};

