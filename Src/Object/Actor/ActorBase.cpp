#include "../../Utility/MatrixUtility.h"
#include "../Common/AnimationController.h"
#include "ActorBase.h"

ActorBase::ActorBase(void)
{
}

ActorBase::~ActorBase(void)
{
}

void ActorBase::Init(void)
{
	InitLoad();				// リソースロード
	InitTransform();		// Transform初期化
	InitTransformPost();	// 大きさ・回転・座標のモデル設定
	InitAnimation();		// アニメーションの初期化
	InitPost();				// 初期化後の個別処理
}

void ActorBase::Update(void)
{
	MATRIX mat = MatrixUtility::Multiplication(localAngles_, angles_);
	MV1SetRotationMatrix(modelId_, mat);
	animationController_->Update();
}

void ActorBase::Draw(void) { MV1DrawModel(modelId_); }

void ActorBase::Release(void)
{
	MV1DeleteModel(modelId_);
	delete animationController_;
}

const VECTOR& ActorBase::GetPos(void) const { return pos_; }

void ActorBase::SetPos(const VECTOR& pos) { pos_ = pos; }

const VECTOR& ActorBase::GetAngles(void) const { return angles_; }

void ActorBase::InitTransformPost(void)
{
	MV1SetScale(modelId_, scales_);
	MATRIX mat = MatrixUtility::Multiplication(localAngles_, angles_);
	MV1SetRotationMatrix(modelId_, mat);
	MV1SetPosition(modelId_, pos_);
}
