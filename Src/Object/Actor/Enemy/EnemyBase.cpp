#include "../../../Application.h"
#include "../../../Utility/AsoUtility.h"
#include "../../../Utility/MatrixUtility.h"
#include "../Player.h"
#include "../../Common/AnimationController.h"
#include "EnemyBase.h"

EnemyBase::EnemyBase(void)
{
}

EnemyBase::~EnemyBase(void)
{
}

void EnemyBase::Init(void)
{

	// モデルのロード
	Load();

	// パラメータの設定
	SetParam();

	// 大きさ
	MV1SetScale(modelId_, scales_);

	// 角度
	MATRIX mat = MatrixUtility::Multiplication(localAngles_, angles_);
	MV1SetRotationMatrix(modelId_, mat);

	// 座標
	MV1SetPosition(modelId_, pos_);

	// アニメーションの設定
	animationController_ = new AnimationController(modelId_);
	animationController_->Add(
		static_cast<int>(ANIM_TYPE::IDLE), 30.0f,
		(Application::PATH_MODEL + "Player/Idle.mv1").c_str());
	animationController_->Add(
		static_cast<int>(ANIM_TYPE::WALK), 30.0f,
		(Application::PATH_MODEL + "Player/Walk.mv1").c_str());
	animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));

}

void EnemyBase::Update(void)
{

	// アニメーションの更新
	animationController_->Update();

}

void EnemyBase::Draw(void)
{
	// モデルの描画
	MV1DrawModel(modelId_);
}

void EnemyBase::Release(void)
{
	// モデルの解放
	MV1DeleteModel(modelId_);

	// アニメーションコントローラの解放
	animationController_->Release();
	delete animationController_;
}
