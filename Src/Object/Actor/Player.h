#pragma once
#include "ActorBase.h"
class Wisp;

class Player : public ActorBase
{

public:

	enum class ANIM_TYPE
	{
		DEATH = 0,
		DUCK = 1,
		HIT_REACT = 2,
		IDLE = 3,
		IDLE_ATTACK = 4,
		IDLE_HOLD = 5,
		JUMP = 6,
		JUMP_IDLE = 7,
		JUMP_LAND = 8,
		NO = 9,
		PUNCH = 10,
		RUN = 11,
		RUN_ATTACK = 12,
		RUN_HOLD = 13,
		WALK = 14,
		WALK_HOLD = 15,
		WAVE = 16,
		YES = 17,
		// 黒剣士専用ゲームアクション（18?23）
		COMBO_1 = 18,     // 三連撃 1段目（横薙ぎ）
		COMBO_2 = 19,     // 三連撃 2段目（逆袈裟斬り上げ）
		COMBO_3 = 20,     // 三連撃 3段目（360度回転叩きつけフィニッシュ）
		DASH_ATTACK = 21, // 誇張ダッシュ攻撃（低姿勢突進なぎ払い）
		AIR_ATTACK = 22,  // 空中攻撃（急降下・兜割り）
		GUARD = 23,       // 大剣ガード
		BK_PROVOKE = 24,
		BK_HEAVY_CLEAVER = 25,
		BK_MANTLE_SWEEP = 26,
		BK_VICTORY = 27,
		BK_SHADOW_STEP = 28,
		BK_PARRY_COUNTER = 29,
		BK_DARK_NOVA = 30,
		BK_PHANTOM_RUSH = 31,
		BK_KNIGHT_AURA = 32,
		MAX,
	};

	// プレイヤー（黒剣士）の行動ステート
	enum class STATE
	{
		NONE,
		STANDBY,   // 通常待機・移動・ジャンプ・ガード
		KNOCKBACK, // 被弾ノックバック中（無敵）
		ATTACK,    // 地上コンボ / ダッシュ攻撃中
		AIR_ATTACK,
		DODGE,// 空中攻撃（急降下兜割り）中
		DEAD,      // 死亡モーション再生中
		END,       // 死亡確定（ゲームオーバー）
		VICTORY,   // クリア勝利演出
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

	// 更新
	void Update(void) override;

	// 描画
	void Draw(void) override;

	// 解放
	void Release(void) override;

	// 衝突判定に指定座標に押し戻す
	void CollisionStage(VECTOR pos);

protected:

	void InitLoad(void) override;
	void InitTransform(void) override;
	void InitAnimation(void) override;
	void InitPost(void) override;

private:

	// 追従ウィスプ
	Wisp* wisp_;

	// ジャンプ力
	float jumpPow_;

	// 移動処理
	void ProcessMove(void);

	// 重力処理
	void ProcessGravity(void);

};
