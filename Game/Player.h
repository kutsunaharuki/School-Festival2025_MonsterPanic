#pragma once
class Player:public IGameObject
{
public:
	Player();
	~Player();
	void Update();
	void Move();
	void Rotation();
	void PlayAnimation();
	void ManageState();
	void Render(RenderContext& rc);

	enum enAnimationClip{
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Num
	};

	AnimationClip animationClips[enAnimationClip_Num];
	ModelRender m_modelRender;
	Vector3 m_position = Vector3::Zero;//プレイヤーの座標。
	Vector3 moveSpeed = Vector3::Zero;//プレイヤーの移動速度。
	CharacterController characterController;
	Quaternion m_rot;
	Quaternion m_rot1;

	int playerState = 0;
	int jumpCount = 0;
	int maxjumpCount = 2;
	int ballCount = 0;//ボールを集めた数のカウント。

	bool jump = true;
};

