#include "pch.h"
#include "Define.h"
#include "CMonster.h"
#include "CSkill.h"

CMonster::CMonster()
{
	memset(&m_stat, 0, sizeof(STAT));
	memset(szPrev, 0, sizeof(szPrev));

	m_pAttack = nullptr;
	m_pDefense = nullptr;
	m_pSpecial = nullptr;

	m_pAttack = new CAttack();
	m_pDefense = new CDefense();
}

CMonster::CMonster(const char* _szName, int _iLevel)
{
	memset(szPrev, 0, sizeof(szPrev));
	strcpy_s(m_stat.szName, sizeof(m_stat.szName), _szName);
	m_stat.iLevel = _iLevel;
	m_stat.iAtk = m_stat.iDef = _iLevel * 3;
	m_stat.iCurHp = m_stat.iMaxHp = _iLevel * 30;
	m_stat.iMoney = _iLevel * 5;

	m_pAttack = nullptr;
	m_pDefense = nullptr;
	m_pSpecial = nullptr;

	m_pAttack = new CAttack();
	m_pDefense = new CDefense();

	switch (_iLevel) {
	case 1:
		m_pSpecial = new CCounter();
		strcpy_s(szPrev, sizeof(szPrev), "몬스터가 반격을 준비합니다.");
		break;
	case 2:
		m_pSpecial = new CHeal();
		strcpy_s(szPrev, sizeof(szPrev), "몬스터가 피해를 수복합니다.");
		break;
	case 3:
		m_pSpecial = new CCritical();
		strcpy_s(szPrev, sizeof(szPrev), "몬스터가 강한 일격을 준비합니다.");
		break;
	case 5:
		m_pSpecial = new CDemon();
		strcpy_s(szPrev, sizeof(szPrev), "몬스터가 생명력을 흡수합니다.");
		break;
	}
}

void CMonster::RenderStat()
{
	cout << "==============================================================" << endl;
	cout << "이름: " << m_stat.szName << endl;
	cout << "레벨: " << m_stat.iLevel << endl;
	cout << "HP: " << m_stat.iCurHp << "/" << m_stat.iMaxHp << endl;
	cout << "공격력: " << m_stat.iAtk << "\t방어력: " << m_stat.iDef << endl;
	cout << "==============================================================" << endl;
}

void CMonster::RenderPrev(int _iskill)
{
	switch (_iskill) {
	case 1:
		cout << "몬스터가 공격을 준비합니다." << endl;
		break;
	case 2:
		cout << "몬스터가 방어를 준비합니다." << endl;
		break;
	case 3:
		cout << szPrev << endl;
		break;
	}
}
