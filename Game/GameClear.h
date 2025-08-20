#pragma once


class GameClear:public IGameObject
{
public:
	GameClear();
	~GameClear();
	bool Start();
	void Update();
	void Render(RenderContext& rc);

	SpriteRender gameclearRender;

	FontRender clearFontRender;
};

