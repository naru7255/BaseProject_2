#include "../../../Utility/AsoUtility.h"
#include "../Player.h"
#include "EnemyBase.h"

EnemyBase::EnemyBase(const Player* player)
	: player_(player)
	, viewRange_(0.0f)
	, viewAngle_(0.0f)
	, hearRange_(0.0f)
	, isNoticeView_(false)
	, isNoticeHear_(false)
{
}

EnemyBase::~EnemyBase(void)
{
}

void EnemyBase::InitPost(void)
{
	isNoticeView_ = false;
	isNoticeHear_ = false;
}

void EnemyBase::Update(void)
{
	// 索敵処理
	Search();

	ActorBase::Update();
}

void EnemyBase::Draw(void)
{
	// 優先順：①視覚(赤) ＞ ②聴覚(黄) ＞ ③範囲外(灰)
	COLOR_F color = GetColorF(0.5f, 0.5f, 0.5f, 1.0f);
	if (isNoticeView_)
	{
		color = GetColorF(1.0f, 0.0f, 0.0f, 1.0f);
	}
	else if (isNoticeHear_)
	{
		color = GetColorF(1.0f, 1.0f, 0.0f, 1.0f);
	}

	int matNum = MV1GetMaterialNum(modelId_);
	for (int i = 0; i < matNum; i++)
	{
		MV1SetMaterialDifColor(modelId_, i, color);
	}

	ActorBase::Draw();

	// 視野・聴覚範囲の描画
	DrawView();
}

void EnemyBase::Search(void)
{
	isNoticeView_ = false;
	isNoticeHear_ = false;

	if (player_ == nullptr) { return; }

	VECTOR pPos = player_->GetPos();
	float dx = pPos.x - pos_.x;
	float dz = pPos.z - pos_.z;
	float distSq = dx * dx + dz * dz;

	// 聴覚判定（全方向・円形範囲）
	if (distSq <= hearRange_ * hearRange_)
	{
		isNoticeHear_ = true;
	}

	// 視覚判定（2段階：①距離2乗 → ②内積から角度）
	// 【ヒント】sqrtfを避けるため「距離の2乗 <= 範囲の2乗」で比較
	if (distSq <= viewRange_ * viewRange_)
	{
		if (distSq > 0.0f)
		{
			VECTOR dirFront = VTransform(AsoUtility::DIR_F, MGetRotY(angles_.y));
			VECTOR toPlayer = VNorm({ dx, 0.0f, dz });
			// 【ヒント】単位ベクトル同士の内積(VDot)からacosfで最短角度(0～π)を求める
			float dot = VDot(dirFront, toPlayer);
			if (dot > 1.0f) { dot = 1.0f; }
			if (dot < -1.0f) { dot = -1.0f; }
			float angle = acosf(dot);
			if (angle <= viewAngle_)
			{
				isNoticeView_ = true;
			}
		}
		else
		{
			isNoticeView_ = true;
		}
	}
}

void EnemyBase::DrawView(void)
{
	// 聴覚範囲の描画（高さ1.0fの円錐で円盤を表現）
	VECTOR coneBottom = pos_;
	coneBottom.y = 0.0f;
	VECTOR coneTop = coneBottom;
	coneTop.y += 1.0f;
	DrawCone3D(coneTop, coneBottom, hearRange_, 10, 0xFFFF7F, 0xFFFF7F, TRUE);

	const float VIEW_Y = 10.0f;

	// 敵の座標（起点）
	VECTOR pos0 = pos_;
	pos0.y = VIEW_Y;

	// 正面の頂点
	MATRIX matCenter = MGetRotY(angles_.y);
	VECTOR dirCenter = VTransform(AsoUtility::DIR_F, matCenter);
	VECTOR pos1 = VAdd(pos_, VScale(dirCenter, viewRange_));
	pos1.y = VIEW_Y;

	// 左端の頂点 (-viewAngle_)
	MATRIX matLeft = MGetRotY(angles_.y - viewAngle_);
	VECTOR dirLeft = VTransform(AsoUtility::DIR_F, matLeft);
	VECTOR pos2 = VAdd(pos_, VScale(dirLeft, viewRange_));
	pos2.y = VIEW_Y;

	// 右端の頂点 (+viewAngle_)
	MATRIX matRight = MGetRotY(angles_.y + viewAngle_);
	VECTOR dirRight = VTransform(AsoUtility::DIR_F, matRight);
	VECTOR pos3 = VAdd(pos_, VScale(dirRight, viewRange_));
	pos3.y = VIEW_Y;

	// 塗有3D三角形 2枚（上から見て時計回り：左 6時→10時→12時 / 右 6時→12時→2時）
	DrawTriangle3D(pos0, pos2, pos1, 0xF6AA00, TRUE);
	DrawTriangle3D(pos0, pos1, pos3, 0xF6AA00, TRUE);

	// 3D境界線 3本
	DrawLine3D(pos0, pos1, 0x000000);
	DrawLine3D(pos0, pos2, 0x000000);
	DrawLine3D(pos0, pos3, 0x000000);
}
