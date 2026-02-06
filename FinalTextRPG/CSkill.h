#pragma once
#include "pch.h"
#include "CCharacter.h"

class CSkill
{
public:
	virtual void Use(CCharacter* _user, CCharacter* _target) {};

};

class CAttack : public CSkill {
public:
	virtual void Use(CCharacter* _user, CCharacter* _target);
};

class CDefense : public CSkill {

public:
	virtual void Use(CCharacter* _user, CCharacter* _target);
};

class CCounter : public CSkill {

public:
	virtual void Use(CCharacter* _user, CCharacter* _target);
};

class CHeal : public CSkill {

public:
	virtual void Use(CCharacter* _user, CCharacter* _target);
};

class CCritical : public CSkill {

public:
	virtual void Use(CCharacter* _user, CCharacter* _target);
};

class CDemon : public CSkill {

public:
	virtual void Use(CCharacter* _user, CCharacter* _target);
};

