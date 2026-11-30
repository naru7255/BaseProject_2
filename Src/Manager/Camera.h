#pragma once
#include <DxLib.h>

class Camera
{

public:

	// カメラモード
	enum class MODE
	{
		NONE,
		FIXED_POINT,	// 定点カメラ
		FREE,			// フリーモード
		FOLLOW,			// 追従モード
	};

	// カメラの初期位置
	static constexpr VECTOR DEFAULT_POS = 
		{ 0.0f, 600.0f, -800.0f };

	// カメラの初期角度
	static constexpr VECTOR DEFAULT_ANGLES = 
		{ 15.0f * DX_PI_F / 180.0f, 0.0f, 0.0f };

	// カメラクリップ：NEAR
	static constexpr float CAMERA_NEAR = 3.0f;

	// カメラクリップ：FAR
	static constexpr float CAMERA_FAR = 5000.0f;

	// カメラスピード(移動)
	static constexpr float SPEED_MOVE = 10.0f;

	// カメラスピード(度)
	static constexpr float SPEED_ANGLE_DEG = 1.0f;

	// コンストラクタ
	Camera(void);

	// デストラクタ
	~Camera(void);

	// 初期化
	void Init(void);

	// 更新
	void Update(void);

	// 描画前のカメラ設定
	void SetBeforeDraw(void);

	// デバッグ用描画
	void DrawDebug(void);

	// 解放
	void Release(void);

	// モードの変更
	void ChangeMode(MODE mode) { mode_ = mode; }

private:

	// カメラモード
	MODE mode_;

	// カメラの位置
	VECTOR pos_;

	// カメラ角度(rad)
	VECTOR angles_;

	// モードごとの更新
	void UpdateFixedPoint(void);
	void UpdateFree(void);
	void UpdateFollow(void);

};
