#include "../Application.h"
#include "Stage.h"

Stage::Stage(void)
{
}

Stage::~Stage(void)
{
}

void Stage::Init(void)
{
	// モデルのロード
	modelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Stage/Stage.mv1").c_str());

	// モデルの大きさ
	scales_ = SCALES;
	MV1SetScale(modelId_, scales_);

	// モデルの座標
	pos_ = DEFAULT_POS;
	MV1SetPosition(modelId_, pos_);

	// 衝突判定(モデルの全て)の前準備を行う
	MV1SetupCollInfo(modelId_, -1);
}

void Stage::Update(void)
{
}

void Stage::Draw(void)
{
	// モデルの描画
	MV1DrawModel(modelId_);
}

void Stage::Release(void)
{
	// モデルの解放
	MV1DeleteModel(modelId_);
}
