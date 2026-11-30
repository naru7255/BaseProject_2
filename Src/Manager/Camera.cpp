#include "../Utility/AsoUtility.h"
#include "../Manager/InputManager.h"
#include "Camera.h"

Camera::Camera(void)
{
}

Camera::~Camera(void)
{
}

void Camera::Init(void)
{
	pos_ = DEFAULT_POS;
	angles_ = DEFAULT_ANGLES;

	// 初期カメラモードの設定
	ChangeMode(MODE::FIXED_POINT);
}

void Camera::Update(void)
{
	// モードごとに座標・角度の更新を行う
	switch (mode_)
	{
	case Camera::MODE::FIXED_POINT:
		UpdateFixedPoint();
		break;
	case Camera::MODE::FREE:
		UpdateFree();
		break;
	case Camera::MODE::FOLLOW:
		UpdateFollow();
		break;
	}
}

void Camera::SetBeforeDraw(void)
{

	// クリップ距離を設定する(SetDrawScreenでリセットされる)
	SetCameraNearFar(CAMERA_NEAR, CAMERA_FAR);

	// モードに応じて描画用カメラパラメータを反映する
	switch (mode_)
	{
	case Camera::MODE::FIXED_POINT:
	case Camera::MODE::FREE:
		SetCameraPositionAndAngle(
			pos_, angles_.x, angles_.y, angles_.z);
		break;
	case Camera::MODE::FOLLOW:
		break;
	}

}

void Camera::DrawDebug(void)
{
#ifdef _DEBUG
	DrawFormatString(
		0, 40, 0xffffff, 
		"カメラ座標：(%.2f, %.2f, %.2f)", pos_.x, pos_.y, pos_.z);
	DrawFormatString(
		0, 60, 0xffffff,
		"カメラ角度：(%.2f, %.2f, %.2f)", 
		AsoUtility::Rad2DegF(angles_.x), 
		AsoUtility::Rad2DegF(angles_.y),
		AsoUtility::Rad2DegF(angles_.z)
	);
#endif // _DEBUG
}

void Camera::Release(void)
{
}

void Camera::UpdateFixedPoint(void)
{
}

void Camera::UpdateFree(void)
{
	auto& ins = InputManager::GetInstance();

	// 矢印キーでカメラの角度を変える
	float rotPow = 1.0f * DX_PI_F / 180.0f;
	if (ins.IsNew(KEY_INPUT_DOWN))  { angles_.x += rotPow; }
	if (ins.IsNew(KEY_INPUT_UP))    { angles_.x -= rotPow; }
	if (ins.IsNew(KEY_INPUT_RIGHT)) { angles_.y += rotPow; }
	if (ins.IsNew(KEY_INPUT_LEFT))  { angles_.y -= rotPow; }

	// WASDでカメラを移動させる
	VECTOR dir = AsoUtility::VECTOR_ZERO;
	if (ins.IsNew(KEY_INPUT_W)) { dir = { 0.0f, 0.0f, 1.0f }; }
	if (ins.IsNew(KEY_INPUT_A)) { dir = { -1.0f, 0.0f, 0.0f }; }
	if (ins.IsNew(KEY_INPUT_S)) { dir = { 0.0f, 0.0f, -1.0f }; }
	if (ins.IsNew(KEY_INPUT_D)) { dir = { 1.0f, 0.0f, 0.0f }; }

	// 入力があった場合のみ、移動処理を行う
	if (!AsoUtility::EqualsVZero(dir))
	{
		// ①三角関数を使用した方向ベクトルの回転処理(Y軸のみ)
		//float sinY = sinf(angles_.y);
		//float cosY = cosf(angles_.y);
		//float x = dir.x * cosY + dir.z * sinY;
		//float z = -dir.x * sinY + dir.z * cosY;
		//VECTOR moveDir = { x, 0.0f, z };

		// ②三角関数を使用した方向ベクトルの回転処理(X軸とY軸)
		//float sinX = sinf(angles_.x);
		//float cosX = cosf(angles_.x);
		//float sinY = sinf(angles_.y);
		//float cosY = cosf(angles_.y);

		// 1. まずX軸回転を適用
		//float x1 = dir.x;
		//float y1 = dir.y * cosX - dir.z * sinX;
		//float z1 = dir.y * sinX + dir.z * cosX;

		// 2. 次にY軸回転を適用
		//float x2 = x1 * cosY + z1 * sinY;
		//float y2 = y1;
		//float z2 = -x1 * sinY + z1 * cosY;

		//VECTOR moveDir = { x2, y2, z2 };

		// ③回転行列を使用した方向ベクトルの回転処理
		// オイラーを回転行列に変換
		MATRIX matRotX = MGetRotX(angles_.x);
		MATRIX matRotY = MGetRotY(angles_.y);
		MATRIX matRotZ = MGetRotZ(angles_.z);

		// 回転行列を合成する
		MATRIX matRot = MGetIdent();
		matRot = MMult(matRot, matRotX);
		matRot = MMult(matRot, matRotY);
		matRot = MMult(matRot, matRotZ);

		// 方向ベクトルを回転行列で回転させる
		VECTOR moveDir = VTransform(dir, matRot);

		// 方向×スピードで移動量を作って、座標に足して移動
		pos_ = VAdd(pos_, VScale(moveDir, SPEED_MOVE));
	}
}

void Camera::UpdateFollow(void)
{
}
