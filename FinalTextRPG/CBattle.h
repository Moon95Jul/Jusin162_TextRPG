#pragma once

class CPlayer;
class CCharacter;
class CMonster;

class CBattle
{
public:
	CBattle();
	~CBattle();

	bool Initialize(int _iLevel);
	void Update();
	void Release();
	void SetPlayer(CPlayer* _pPlayer);

private:
	int iLevel;

	CPlayer* m_pPlayer;
	CCharacter* m_pCharacter;
	CCharacter* m_pMonster;
};


