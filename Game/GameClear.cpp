#include "stdafx.h"
#include "GameClear.h"
#include "Title.h"
#include "Game.h"


GameClear::GameClear()
{

}

GameClear::~GameClear()
{

}

bool GameClear::Start()
{
	//文字の設定。
	clearFontRender.SetText(L"ゲームクリア");
	
	//文字の座標。
	clearFontRender.SetPosition({ -500.0f,100.0f,0.0f });
	
	//文字の大きさ。
	clearFontRender.SetScale(3.2f);

	//文字の色。
	clearFontRender.SetColor(g_vec4Black);
	
	gameclearRender.Init("Assets/modelData/GameClear11.dds", 1920.0f, 1080.0f);
	gameclearRender.Update();
	return true;
}

void GameClear::Update()
{
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "title");
		DeleteGO(this);
	}
}

void GameClear::Render(RenderContext& rc)
{
	clearFontRender.Draw(rc);
	gameclearRender.Draw(rc);
}

