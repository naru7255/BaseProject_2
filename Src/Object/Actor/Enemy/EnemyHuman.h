#pragma once
#include "EnemyBase.h"
class Player;

class EnemyHuman : public EnemyBase
{

public:

	// アニメーション種別
	enum class ANIM_TYPE
	{
		IDLE,
		WALK,
		MAX,
	};

	EnemyHuman(const Player* player);
	~EnemyHuman(void);

protected:

	void InitLoad(void) override;
	void InitTransform(void) override;
	void InitAnimation(void) override;
	void InitPost(void) override;

};