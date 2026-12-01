#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../../Utility/MatrixUtility.h"
#include "../../Manager/InputManager.h"
#include "../../Manager/SceneManager.h"
#include "../../Manager/Camera.h"
#include "../Common/AnimationController.h"
#include "Player.h"

Player::Player(void)
{
}

Player::~Player(void)
{
}

void Player::Init(void)
{

	// モデルのロード
	modelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Player/Player.mv1").c_str());

	// モデルの大きさ
	scales_ = SCALES;
	MV1SetScale(modelId_, scales_);

	// モデルの角度
	angles_ = { 0.0f, 0.0f, 0.0f };
	localAngles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };

	// 回転行列の合成(子, 親と指定すると親⇒子の順に適用される)
	MATRIX mat = MatrixUtility::Multiplication(localAngles_, angles_);
	MV1SetRotationMatrix(modelId_, mat);

	// モデルの座標
	pos_ = DEFAULT_POS;
	MV1SetPosition(modelId_, pos_);

	// ジャンプ力の初期化
	jumpPow_ = 0.0f;

	// モデルアニメーション制御の初期化
	animationController_ = new AnimationController(modelId_);

	// 別のFBXファイルからアニメーションファイルを読み込み
	animationController_->Add(
		static_cast<int>(ANIM_TYPE::IDLE), 30.0f,
		(Application::PATH_MODEL + "Player/Idle.mv1").c_str());

	animationController_->Add(
		static_cast<int>(ANIM_TYPE::WALK), 30.0f,
		(Application::PATH_MODEL + "Player/Walk.mv1").c_str());

	// 初期アニメーション再生
	animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));

}

void Player::Update(void)
{

	// 移動処理
	ProcessMove();

	// 重力処理
	ProcessGravity();

	// 回転行列の合成(子, 親と指定すると親⇒子の順に適用される)
	MATRIX mat = MatrixUtility::Multiplication(localAngles_, angles_);
	MV1SetRotationMatrix(modelId_, mat);

	// アニメーションの更新
	animationController_->Update();

}

void Player::Draw(void)
{
	// モデルの描画
	MV1DrawModel(modelId_);
}

void Player::Release(void)
{

	// モデルのメモリ解放
	MV1DeleteModel(modelId_);

	// アニメーションコントローラの解放
	animationController_->Release();
	delete animationController_;

}

VECTOR Player::GetPos(void)
{
	return pos_;
}

void Player::SetPos(VECTOR pos)
{
	pos_ = pos;
}

void Player::CollisionStage(VECTOR pos)
{
	// 衝突判定に指定座標に押し戻す
	pos_ = pos;
	jumpPow_ = 0.0f;
}

void Player::ProcessMove(void)
{

	InputManager& ins = InputManager::GetInstance();

	// 移動方向を決める
	VECTOR moveDir = AsoUtility::VECTOR_ZERO;

	// ゲームパッドの接続数で処理を分ける
	if (GetJoypadNum() == 0)
	{
		// キーボード
		if (ins.IsNew(KEY_INPUT_W)) { moveDir = AsoUtility::DIR_F; }
		if (ins.IsNew(KEY_INPUT_S)) { moveDir = AsoUtility::DIR_B; }
		if (ins.IsNew(KEY_INPUT_A)) { moveDir = AsoUtility::DIR_L; }
		if (ins.IsNew(KEY_INPUT_D)) { moveDir = AsoUtility::DIR_R; }
	}
	else
	{
		// 接続されているゲームパッド１の情報を取得
		InputManager::JOYPAD_IN_STATE padState =
			ins.GetJPadInputState(InputManager::JOYPAD_NO::PAD1);

		// アナログキーの入力値から方向を取得
		moveDir = ins.GetDirectionXZAKey(
			padState.AKeyLX, padState.AKeyLY);
	}

	if (AsoUtility::EqualsVZero(moveDir))
	{
		// 移動しないはIDLE
		animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));
	}
	else
	{

		// カメラの取得
		Camera* camera = SceneManager::GetInstance().GetCamera();

		// カメラ角度を取得
		const VECTOR& angles = camera->GetAngles();

		// カメラ角度のY軸のみ回転行列を作成
		MATRIX mat = MGetIdent();
		mat = MMult(mat, MGetRotY(angles.y));

		// 入力方向をカメラ方向へ回転させる
		moveDir = VTransform(moveDir, mat);

		// 移動量を計算する(方向×スピード)
		VECTOR movePow = VScale(moveDir, SPEED_MOVE);
		
		// 移動処理(座標＋移動量)
		pos_ = VAdd(pos_, movePow);
		
		// モデルに座標を設定する
		MV1SetPosition(modelId_, pos_);

		// モデルを移動方向にY軸回転させるため、
		// 方向から角度(ラジアン)に変換する
		angles_.y = atan2f(moveDir.x, moveDir.z);

		// モデルに回転を設定する
		//MV1SetRotationXYZ(modelId_, angles_);

		// 移動するはWALK
		animationController_->Play(static_cast<int>(ANIM_TYPE::WALK));

	}

}

void Player::ProcessGravity(void)
{
	// 速度に重力を蓄積
	jumpPow_ -= GRAVITY;

	// 速度をY座標へ加算
	pos_.y += jumpPow_;

	// モデルに座標を設定する
	MV1SetPosition(modelId_, pos_);
}
