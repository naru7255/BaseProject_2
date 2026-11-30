#include "../../Application.h"
#include "../../Utility/AsoUtility.h"
#include "../Player.h"
#include "../Common/AnimationController.h"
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
	MV1SetRotationXYZ(modelId_, angles_);

	// 座標
	MV1SetPosition(modelId_, pos_);

	// アニメーションの設定
	animationController_ = new AnimationController(modelId_);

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
}
