#pragma once
#include "EnemyBase.h"

class EnemyHuman : public EnemyBase
{

public:

	EnemyHuman(void);
	~EnemyHuman(void);

protected:

	void Load(void) override;
	void SetParam(void) override;

};
