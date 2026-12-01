#pragma once
#include <DxLib.h>
class AnimationController;

class Player
{

public:

	// アニメーション種別
	enum class ANIM_TYPE
	{
		IDLE,
		WALK,
		MAX,
	};

	// モデルの大きさ
	static constexpr VECTOR SCALES = { 1.0f, 1.0f, 1.0f };

	// 初期位置
	static constexpr VECTOR DEFAULT_POS = { 0.0f, 10.0f, 0.0f };

	// 移動スピード
	static constexpr float SPEED_MOVE = 10.0f;

	// 地面衝突用線分の長さ
	static constexpr float COLLISION_LEN = 10.0f;

	// 重力加速度
	static constexpr float GRAVITY = 0.8f;

	// コンストラクタ
	Player(void);

	// デストラクタ
	~Player(void);

	// 初期化
	void Init(void);

	// 更新
	void Update(void);

	// 描画
	void Draw(void);

	// 解放
	void Release(void);

	// 座標の取得
	VECTOR GetPos(void);

	// 座標の設定
	void SetPos(VECTOR pos);

	// 衝突判定に指定座標に押し戻す
	void CollisionStage(VECTOR pos);

private:

	// アニメーション制御
	AnimationController* animationController_;

	// モデルのハンドルID
	int modelId_;

	// 大きさ
	VECTOR scales_;

	// 角度
	VECTOR angles_;

	// ローカル角度
	VECTOR localAngles_;

	// 座標
	VECTOR pos_;

	// ジャンプ力
	float jumpPow_;

	// 移動処理
	void ProcessMove(void);

	// 重力処理
	void ProcessGravity(void);

};
