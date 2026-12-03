#pragma once
#include "../ActorBase.h"
class Player;

class EnemyBase : public ActorBase
{

public:

	// コンストラクタ
	EnemyBase(const Player* player);

	// デストラクタ
	virtual ~EnemyBase(void);

	// 更新
	void Update(void) override;

	// 描画
	void Draw(void) override;

protected:

	// プレイヤー参照
	const Player* player_;

	// 視野距離
	float viewRange_;

	// 視野角(rad)
	float viewAngle_;

	// 聴覚範囲（半径）
	float hearRange_;

	// 視覚検知フラグ
	bool isNoticeView_;

	// 聴覚検知フラグ
	bool isNoticeHear_;

	virtual void InitLoad(void) = 0;
	virtual void InitTransform(void) = 0;
	virtual void InitAnimation(void) = 0;
	void InitPost(void) override;

	// 索敵処理
	void Search(void);

	// 視野・聴覚範囲描画
	void DrawView(void);

};
