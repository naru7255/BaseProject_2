#include <cmath>
#include "../Application.h"
#include "../Manager/SceneManager.h"
#include "../Utility/AsoUtility.h"
#include "../Utility/MatrixUtility.h"
#include "Actor/Player.h"
#include "Wisp.h"

Wisp::Wisp(const Player* player)
	: player_(player)
	, elapsedTime_(0.0f)
{
}

Wisp::~Wisp(void)
{
}

void Wisp::Init(void)
{
	// モデル読み込み
	coreModelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Wisp/WispCore.mv1").c_str());
	innerModelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Wisp/WispInnerRing.mv1").c_str());
	outerModelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Wisp/WispOuterRing.mv1").c_str());
	satelliteModelId_ = MV1LoadModel(
		(Application::PATH_MODEL + "Wisp/WispSatellite.mv1").c_str());

	// 大きさ設定
	coreScales_ = CORE_SCALES;
	innerScales_ = INNER_SCALES;
	outerScales_ = OUTER_SCALES;
	satelliteScales_ = SATELLITE_SCALES;

	MV1SetScale(coreModelId_, coreScales_);
	MV1SetScale(innerModelId_, innerScales_);
	MV1SetScale(outerModelId_, outerScales_);
	MV1SetScale(satelliteModelId_, satelliteScales_);

	// 角度・ローカル角度初期化
	coreAngles_ = AsoUtility::VECTOR_ZERO;
	coreLocalAngles_ = { 0.0f, AsoUtility::Deg2RadF(180.0f), 0.0f };

	innerAngles_ = AsoUtility::VECTOR_ZERO;
	innerLocalAngles_ = AsoUtility::VECTOR_ZERO;

	outerAngles_ = AsoUtility::VECTOR_ZERO;
	outerLocalAngles_ = { 0.0f, OUTER_TILT_RAD, 0.0f };

	satelliteAngles_ = AsoUtility::VECTOR_ZERO;
	satelliteLocalAngles_ = AsoUtility::VECTOR_ZERO;
	satelliteOrbitAngles_ = AsoUtility::VECTOR_ZERO;

	// 初期位置設定
	VECTOR pPos = (player_ != nullptr) ? player_->GetPos() : AsoUtility::VECTOR_ZERO;
	VECTOR pAngles = (player_ != nullptr) ? player_->GetAngles() : AsoUtility::VECTOR_ZERO;
	MATRIX matPlayer = MatrixUtility::GetMatrixRotateXYZ(pAngles);

	corePos_ = VAdd(pPos, VTransform(CORE_LOCAL_POS, matPlayer));
	innerPos_ = corePos_;
	outerPos_ = corePos_;

	MATRIX matOrbit = MatrixUtility::Multiplication(
		MGetRotY(satelliteOrbitAngles_.y), matPlayer);
	satellitePos_ = VAdd(corePos_, VTransform(SATELLITE_LOCAL_POS, matOrbit));

	elapsedTime_ = 0.0f;
}

void Wisp::Update(void)
{
	if (player_ == nullptr) { return; }

	elapsedTime_ += SceneManager::GetInstance().GetDeltaTime();
	VECTOR pPos = player_->GetPos();
	MATRIX matPlayer = MatrixUtility::GetMatrixRotateXYZ(player_->GetAngles());

	// コア：Lerp追従 ＋ 上下浮遊
	VECTOR targetPos = VAdd(pPos, VTransform(CORE_LOCAL_POS, matPlayer));
	corePos_ = AsoUtility::Lerp(corePos_, targetPos, LERP_RATE);

	VECTOR floatPos = corePos_;
	floatPos.y += sinf(elapsedTime_ * FLOAT_SPEED) * FLOAT_AMP;

	MATRIX matCore = MatrixUtility::Multiplication(
		MatrixUtility::GetMatrixRotateXYZ(coreLocalAngles_), matPlayer);
	MV1SetPosition(coreModelId_, floatPos);
	MV1SetRotationMatrix(coreModelId_, matCore);

	// 内側リング：X軸回転
	innerPos_ = floatPos;
	innerAngles_.x += ROT_SPEED_RAD;
	MATRIX matInner = MatrixUtility::Multiplication(
		MGetRotX(innerAngles_.x), matPlayer);
	MV1SetPosition(innerModelId_, innerPos_);
	MV1SetRotationMatrix(innerModelId_, matInner);

	// 外側リング：45°傾き ＋ Z軸回転
	outerPos_ = floatPos;
	outerAngles_.z += ROT_SPEED_RAD;
	MATRIX matOuterLocal = MatrixUtility::Multiplication(
		MGetRotZ(outerAngles_.z), MGetRotY(outerLocalAngles_.y));
	MATRIX matOuter = MatrixUtility::Multiplication(matOuterLocal, matPlayer);
	MV1SetPosition(outerModelId_, outerPos_);
	MV1SetRotationMatrix(outerModelId_, matOuter);

	// 衛星：公転（位置）＋ 自転（向き）
	satelliteOrbitAngles_.y += ROT_SPEED_RAD;
	satelliteAngles_.y += ROT_SPEED_RAD * 2.0f;

	MATRIX matOrbit = MatrixUtility::Multiplication(
		MGetRotY(satelliteOrbitAngles_.y), matPlayer);
	satellitePos_ = VAdd(floatPos, VTransform(SATELLITE_LOCAL_POS, matOrbit));
	MATRIX matSat = MatrixUtility::Multiplication(
		MatrixUtility::GetMatrixRotateXYZ(satelliteAngles_), matOrbit);
	MV1SetPosition(satelliteModelId_, satellitePos_);
	MV1SetRotationMatrix(satelliteModelId_, matSat);
}

void Wisp::Draw(void)
{
	MV1DrawModel(coreModelId_);
	MV1DrawModel(innerModelId_);
	MV1DrawModel(outerModelId_);
	MV1DrawModel(satelliteModelId_);
}

void Wisp::Release(void)
{
	MV1DeleteModel(coreModelId_);
	MV1DeleteModel(innerModelId_);
	MV1DeleteModel(outerModelId_);
	MV1DeleteModel(satelliteModelId_);
}
