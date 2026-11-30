#pragma once
#include <DxLib.h>

class Stage
{

public:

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
