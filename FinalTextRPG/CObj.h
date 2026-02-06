#pragma once

#include "Define.h"

class CObj
{
public:
	CObj();
	CObj(const char* pName, int iHp, int iAttack, int iMoney = 10000);
	virtual ~CObj();

public:
	INFO		Get_Info() const { return m_tInfo; }
	void		Set_Damage(int iAttack) { m_tInfo.iHp -= iAttack; }

	//virtual void	SelectJob() {}
	//virtual void	Set_Hp(int iHp) = 0;

public:
	virtual void Render() const = 0;


protected:
	INFO	m_tInfo;

};
