#include "../../../Application.h"
#include "../../../Utility/AsoUtility.h"
#include "../../Common/AnimationController.h"
#include "EnemyHuman.h"

EnemyHuman::EnemyHuman(const Player* player)
	: EnemyBase(player)
{
}

EnemyHuman::~EnemyHuman(void)
{
}

void EnemyHuman::InitLoad(void)
{
	modelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Enemy/Boss_FrostLich.mv1").c_str());
}

void EnemyHuman::InitTransform(void)
{
	scales_ = { 1.0f, 1.0f, 1.0f };
	angles_ = { 0.0f, AsoUtility::Deg2RadF(45.0f), 0.0f };
	localAngles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };
	pos_ = { 0.0f, 0.0f, 500.0f };
}

void EnemyHuman::InitAnimation(void)
{
	animationController_ = new AnimationController(modelId_);

	// モデル内のアニメーションを読み込み（Boss_FrostLich.mv1: 3=IDLE, 6=WALK）
	animationController_->AddInFbx(
		static_cast<int>(ANIM_TYPE::IDLE), 30.0f, 3);
	animationController_->AddInFbx(
		static_cast<int>(ANIM_TYPE::WALK), 30.0f, 6);

	animationController_->Play(static_cast<int>(ANIM_TYPE::IDLE));
}

void EnemyHuman::InitPost(void)
{
	// 視覚範囲
	viewRange_ = 600.0f;
	// 視野角30度（ラジアンに変換）
	viewAngle_ = AsoUtility::Deg2RadF(30.0f);
	// 聴覚範囲
	hearRange_ = 400.0f;

	EnemyBase::InitPost();
}
