#pragma once
#include "CCharacter.h"

class CMonster : public CCharacter
{
public:
	CMonster();
	CMonster(const char* _szName, int _iLevel);

	virtual ~CMonster() {};

	virtual void RenderStat() override;
	virtual void RenderPrev(int _iskill) override;

private:
	char szPrev[64];
};

