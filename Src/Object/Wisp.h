#pragma once
#include <DxLib.h>
#include "../Utility/AsoUtility.h"

class Player;

class Wisp
{

public:

	// 基準倍率
	static constexpr float BASE_SCALE = 40.0f;

	// 各パーツ倍率
	static constexpr VECTOR CORE_SCALES =
		{ BASE_SCALE * 1.0f, BASE_SCALE * 1.0f, BASE_SCALE * 1.0f };
	static constexpr VECTOR INNER_SCALES =
		{ BASE_SCALE * 0.8f, BASE_SCALE * 0.8f, BASE_SCALE * 0.8f };
	static constexpr VECTOR OUTER_SCALES =
		{ BASE_SCALE * 0.6f, BASE_SCALE * 0.6f, BASE_SCALE * 0.6f };
	static constexpr VECTOR SATELLITE_SCALES =
		{ BASE_SCALE * 0.4f, BASE_SCALE * 0.4f, BASE_SCALE * 0.4f };

	// コアの目標相対座標（左肩上方）
	static constexpr VECTOR CORE_LOCAL_POS = { -30.0f, 170.0f, 0.0f };

	// Lerp補間率
	static constexpr float LERP_RATE = 0.1f;

	// 浮遊正弦波パラメータ
	static constexpr float FLOAT_SPEED = 3.0f;
	static constexpr float FLOAT_AMP = 10.0f;

	// 衛星の公転半径オフセット
	static constexpr VECTOR SATELLITE_LOCAL_POS = { 100.0f, 0.0f, 0.0f };

	// 回転速度（+2°/f）
	static constexpr float ROT_SPEED_RAD = 2.0f * AsoUtility::DEG2RAD;

	// 外側リングの固定傾き角度（45°）
	static constexpr float OUTER_TILT_RAD = 45.0f * AsoUtility::DEG2RAD;

	// コンストラクタ・デストラクタ
	Wisp(const Player* player);
	~Wisp(void);

	// 初期化・更新・描画・解放
	void Init(void);
	void Update(void);
	void Draw(void);
	void Release(void);

private:

	// プレイヤー参照
	const Player* player_;

	// 経過時間（sin波の浮遊に使用）
	float elapsedTime_;

	// コア
	int coreModelId_;
	VECTOR coreScales_;
	VECTOR coreAngles_;
	VECTOR coreLocalAngles_;
	VECTOR corePos_;

	// 内側リング
	int innerModelId_;
	VECTOR innerScales_;
	VECTOR innerAngles_;
	VECTOR innerLocalAngles_;
	VECTOR innerPos_;

	// 外側リング
	int outerModelId_;
	VECTOR outerScales_;
	VECTOR outerAngles_;
	VECTOR outerLocalAngles_;
	VECTOR outerPos_;

	// 衛星
	int satelliteModelId_;
	VECTOR satelliteScales_;
	VECTOR satelliteAngles_;
	VECTOR satelliteLocalAngles_;
	VECTOR satellitePos_;
	VECTOR satelliteOrbitAngles_;

};
