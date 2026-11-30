#pragma once
#include <DxLib.h>
class AnimationController;

class EnemyBase
{

public:

	// コンストラクタ
	EnemyBase(void);

	// デストラクタ
	virtual ~EnemyBase(void);

	// 初期処理
	void Init(void);

	// 更新処理
	void Update(void);

	// 描画処理
	void Draw(void);

	// 解放処理
	void Release(void);

protected:

	// アニメーションコントローラ
	AnimationController* animationController_;

	// モデルのハンドルID
	int modelId_;

	// 大きさ
	VECTOR scales_;

	// 角度
	VECTOR angles_;

	// 座標
	VECTOR pos_;

	// ロード(純粋仮想関数)
	virtual void Load(void) = 0;

	// パラメータ設定(純粋仮想関数)
	virtual void SetParam(void) = 0;

};
