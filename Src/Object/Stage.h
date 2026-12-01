#pragma once
#include <DxLib.h>

class Stage
{

public:

	// モデルの大きさ
	static constexpr VECTOR SCALES = { 100.0f, 100.0f, 100.0f };

	// 初期位置
	static constexpr VECTOR DEFAULT_POS = { 0.0f, 0.0f, 0.0f };

	// コンストラクタ
	Stage(void);

	// デストラクタ
	~Stage(void);

	// 初期処理
	void Init(void);

	// 更新処理
	void Update(void);

	// 描画処理
	void Draw(void);

	// 解放処理
	void Release(void);

	// モデルのハンドルID
	int GetModelId(void) const { return modelId_; }

private:

	// モデルのハンドルID
	int modelId_;

	// 大きさ
	VECTOR scales_;

	// 角度
	VECTOR angles_;

	// 座標
	VECTOR pos_;

};
