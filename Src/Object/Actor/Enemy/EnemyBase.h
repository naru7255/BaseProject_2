#pragma once
#include "../ActorBase.h"

class EnemyBase : public ActorBase
{

public:

	// コンストラクタ
	EnemyBase(void);

	// デストラクタ
	virtual ~EnemyBase(void);

protected:

	virtual void InitLoad(void) = 0;
	virtual void InitTransform(void) = 0;
	virtual void InitAnimation(void) = 0;
	virtual void InitPost(void) = 0;

};
