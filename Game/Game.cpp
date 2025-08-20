#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
//#include "Title.h"
#include "GameClear.h"
#include "GameOver.h"
#include "Ball.h"
#include "Box.h"
#include "Puropel.h"

using namespace std;
namespace
{
	Vector3 BALL_POS_1 = { 50.0f, 520.0f, -500.0f };
	Vector3 BALL_POS_2 = { 320.0f, 430.0f, -500.0f };
	Vector3 BALL_POS_3 = { -300.0f, 510.0f, -500.0f };
	Vector3 BALL_POS_4 = { -140.0f, 440.0f, -500.0f };
	Vector3 BALL_POS_5 = { -80.0f, 560.0f, -500.0f };
	Vector3 BALL_POS_6 = { -280.0f, 400.0f, -500.0f };
	Vector3 BALL_POS_7 = { 160.0f, 3200.0f, -500.0f };
	Vector3 BALL_POS_8 = { -220.0f, 290.0f, -500.0f };
	Vector3 BALL_POS_9 = { -100.0f, 190.0f, -500.0f };
	Vector3 BALL_POS_10 = { 50.0f, 390.0f, -500.0f };

	Vector3 BOX_POS_1 = { -200.0f, 200.0f, -500.0f };
	Vector3 BOX_POS_2 = { -100.0f, 500.0f, -500.0f };
	Vector3 BOX_POS_3 = { -300.0f, 420.0f, -500.0f };
	Vector3 BOX_POS_4 = { 50.0f, 130.0f, -500.0f };
	Vector3 BOX_POS_5 = { -50.0f, 410.0f, -500.0f };
	Vector3 BOX_POS_6 = { -120.0f, 300.0f, -500.0f };
	Vector3 BOX_POS_7 = { 90.0f, 290.0f, -500.0f };
	Vector3 BOX_POS_8 = { 200.0f, 370.0f, -500.0f };

}

Game::Game()
{

}

Game::~Game()
{
	DeleteGO(backGround);
	DeleteGO(gameCamera);
	DeleteGO(puropel);
	DeleteGO(ball);
	DeleteGO(box);
	DeleteGO(m_player);
}

bool Game::Start()
{
	//Playerのオブジェクトを作成する。
	m_player = NewGO<Player>(0, "player");
	
	//BackGroundのオブジェクトを作成する。
	backGround = NewGO<BackGround>(0, "backGround");

	//GameCameraのオブジェクトを作成する。
	gameCamera = NewGO<GameCamera>(0, "gamecamera");

	//Ballのオブジェクトを作成。
	ball = NewGO<Ball>(0);

	//Boxのオブジェクトを作成。
	box = NewGO<Box>(0);

	//SkyCubeのオブジェクトを作成する。
	m_skyCube = NewGO<SkyCube>(0, "skyCube");

	//Puropelのオブジェクトを作成する。
	puropel = NewGO<Puropel>(0);

	//値を変えると環境光（明かり）を変更出来るやつ。
	g_renderingEngine->SetAmbientByIBLTexture(m_skyCube->GetTextureFilePath(), 1.2f);
	//カスケードシャドウのエリア率の設定。
	g_renderingEngine->SetCascadeNearAreaRates(0.01f, 0.1f, 0.5f);
	
	return true;
}

void Game::Update()
{
	m_spawnTimer += g_gameTime->GetFrameDeltaTime();
	if (m_spawnTimer >= m_spawnInterval)
	{
		m_spawnTimer = 0.0f;
		//出現候補リスト。
		std::vector<Vector3> spawnPositions = {
			BOX_POS_1,
			BOX_POS_2,
			BOX_POS_3,
			BOX_POS_4,
			BOX_POS_5,
			BOX_POS_6,
			BOX_POS_7,
			BOX_POS_8
		};
		std::vector<Vector3> spawnPositions1 = {
			BALL_POS_1,
			BALL_POS_2,
			BALL_POS_3,
			BALL_POS_4,
			BALL_POS_5,
			BALL_POS_6,
			BALL_POS_7,
			BALL_POS_8,
			BALL_POS_9,
			BALL_POS_10
		};

		int ballindex1 = rand() % spawnPositions1.size();
		int ballindex2 = ballindex1;
		//index2がindex1と違う値になるまで再選出。
		while (ballindex2 == ballindex1)
		{
			//ランダムなインデックスを選ぶ。
			ballindex2 = rand() % spawnPositions1.size();
		}

		std::vector<int>selectedIndicse1 = { ballindex1,ballindex2 };
		for (int index : selectedIndicse1)
		{
			Ball* ball = NewGO<Ball>(0, "Ball");
			ball->m_position = spawnPositions1[index];
			ball->m_pos1 = spawnPositions1[index];
			m_balls.push_back(ball);
		}

		int boxindex3 = rand() % spawnPositions.size();
		int boxindex4 = boxindex3;
		//boxindex4がboxindex3と違う値になるまで再選出。
		while (boxindex4 == boxindex3)
		{
			//ランダムなインデックスを選ぶ。
			boxindex4 = rand() % spawnPositions.size();
		}

		std::vector<int>selectedIndices = { boxindex3,boxindex4 };
		for (int index : selectedIndices)
		{
			//ボックスを作成してその位置にセット。
			Box* box = NewGO<Box>(0, "Box");
			box->m_position = spawnPositions[index];
			box->m_pos1 = spawnPositions[index];
			m_boxs.push_back(box);
		}
	}

	//制限時間のテキスト。
	int minute = (int)m_timer / 60;
	int sec = (int)m_timer % 60;
	m_timer -= g_gameTime->GetFrameDeltaTime();

	//制限時間。
	wchar_t timertext[256];
	swprintf_s(timertext, 256, L"%02d:%02d", minute, sec);
	//文字の設定。
	timeFontRender.SetText(timertext);
	//文字の座標。
	timeFontRender.SetPosition({ 500.0f,520.0f,0.0f });
	//文字の大きさ。
	timeFontRender.SetScale(1.8f);
	//文字の色。
	timeFontRender.SetColor(g_vec4White);


	//文字の設定。
	fontRender.SetText(L"モンスターを10体倒せ!");
	//文字の座標。
	fontRender.SetPosition({ -480.0f,520.0f,0.0f });
	//文字の大きさ。
	fontRender.SetScale(2.0f);
	//文字の色。
	fontRender.SetColor(g_vec4White);

	wchar_t ballText[256];
	swprintf_s(ballText, 256, L"モンスター:%d 体", m_player->ballCount);
	//文字の設定。
	ballFontRender.SetText(ballText);
	//文字の座標。
	ballFontRender.SetPosition({ -460.0f,400.0f,0.0f });
	//文字の大きさ。
	ballFontRender.SetScale(1.6f);
	//文字の色。
	ballFontRender.SetColor(g_vec4White);
	 
	if (m_player->ballCount == 10)
	{
		auto gameclear = NewGO<GameClear>(0, "GameClear");
		DeleteGO(this);
	}

	if (m_timer < 0.0f)
	{
		auto gameover = NewGO<GameOver>(0, "GameOver");
		DeleteGO(this);
	}

	if (m_player->m_position.y <= -100.0f)
	{
		auto gameover = NewGO<GameOver>(0, "GameOver");
		DeleteGO(this);
	}
	
	// g_renderingEngine->DisableRaytracing();
}

void Game::Render(RenderContext& rc)
{
	ballFontRender.Draw(rc);
	timeFontRender.Draw(rc);
	fontRender.Draw(rc);
}