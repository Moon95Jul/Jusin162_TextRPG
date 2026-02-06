#include "pch.h"
#include "CSkill.h"

void CAttack::Use(CCharacter* _user, CCharacter* _target)
{
	_target->SetDamage(_user->GetAtk());
}

void CDefense::Use(CCharacter* _user, CCharacter* _target)
{
	_user->SetProtect(_user->GetDef());
}

void CCounter::Use(CCharacter* _user, CCharacter* _target)
{
	_user->SetProtect(_user->GetDef());
	_target->SetDamage(_user->GetAtk());
}

void CHeal::Use(CCharacter* _user, CCharacter* _target)
{
	_user->SetHeal(_user->GetAtk());
}

void CCritical::Use(CCharacter* _user, CCharacter* _target)
{
	_target->SetDamage((_user->GetAtk()) * 2);
}

void CDemon::Use(CCharacter* _user, CCharacter* _target)
{
	_user->SetHeal(_user->GetAtk());
	_target->SetDamage(_user->GetAtk());
}
