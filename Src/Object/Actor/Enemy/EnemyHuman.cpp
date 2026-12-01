#include "../../../Application.h"
#include "../../../Utility/AsoUtility.h"
#include "EnemyHuman.h"

EnemyHuman::EnemyHuman(void)
{
}

EnemyHuman::~EnemyHuman(void)
{
}

void EnemyHuman::Load(void)
{
	modelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Player/Player.mv1").c_str());
}

void EnemyHuman::SetParam(void)
{
	scales_ = { 1.0f, 1.0f, 1.0f };
	angles_ = { 0.0f, 0.0f, 0.0f };
	localAngles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };
	pos_ = { 0.0f, 0.0f, 500.0f };
}
