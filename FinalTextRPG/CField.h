#pragma once

#include "CMap.h"
class CField : public CMap
{
public:
	CField();
	CField(Field_Level eLevel);
	~CField() { SAFE_DELETE(m_pBattle) };
	virtual void Set_Player(CPlayer* pPlayer) override;

public:
	void SimbolScript();

private:
	Field_Level m_eLevel;
};

