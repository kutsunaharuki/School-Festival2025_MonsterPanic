#pragma once
class Title:public IGameObject
{
public:
	Title();
	~Title();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void StartFadIn()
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

	enum EnState {
		enState_FadeIn,//フェードイン中。
		enState_FadeOut//フェードアウト中。
	};

	EnState m_state = enState_FadeIn;//状態。
	float m_currentAlpha = 1.0f;//現在のα値。ここを変更すると画像が透明になる。

	SpriteRender spriteRender;
	FontRender AFontRender;
};

