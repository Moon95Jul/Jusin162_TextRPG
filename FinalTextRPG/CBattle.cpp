#include "pch.h"
#include "Define.h"
#include "CBattle.h"
#include "CPlayer.h"
#include "CJob.h"
#include "CMonster.h"
#include "CSkill.h"

CBattle::CBattle()
{
	iLevel = 0;

	m_pPlayer = nullptr;
	m_pMonster = nullptr;
	m_pCharacter = nullptr;
}

CBattle::~CBattle()
{
	Release();
}

bool CBattle::Initialize(int _iLevel)
{
	if (!m_pPlayer) {
		return false;
	}

	m_pCharacter = m_pPlayer->GetCharacter();

	if (!m_pCharacter) {
		return false;
	}

	SAFE_DELETE(m_pMonster);

	switch (_iLevel) {
	case 1:
		m_pMonster = new CMonster("초급 몬스터", 1);
		break;
	case 2:
		m_pMonster = new CMonster("중급 몬스터", 2);
		break;
	case 3:
		m_pMonster = new CMonster("고급 몬스터", 3);
		break;
	case 4:
		m_pMonster = new CMonster("마왕 몬스터", 5);
		break;
	case 5:
		return false;
	}

	return true;
}

void CBattle::Update()
{
	int iInput(0), iTurn(1), iRandom(0);

	while (true) {
		system("cls");
		iRandom = rand() % 3 + 1;

		cout << "============================= " << iTurn << "턴 ============================" << endl;
		m_pPlayer->Render();
		m_pMonster->RenderStat();


		if (m_pCharacter->GetHp() == 0) {
			cout << endl;
			cout << "==============================================================" << endl;
			cout << "===========■=======■■■■=■■■■=■■■■================" << endl;
			cout << "===========■=======■====■=■=======■======================" << endl;
			cout << "===========■=======■====■=■■■■=■■■■================" << endl;
			cout << "===========■=======■====■=======■=■======================" << endl;
			cout << "===========■■■■=■■■■=■■■■=■■■■================" << endl;
			cout << "==============================================================" << endl;
			cout << endl << "플레이어가 사망했습니다!" << endl;
			m_pCharacter->Respawn();
			system("pause");
			return;
		}
		else if (m_pMonster->GetHp() == 0) {
			cout << endl;
			cout << "==============================================================" << endl;
			cout << "==============■========■=■=■=====■=======================" << endl;
			cout << "===============■======■=====■■===■=======================" << endl;
			cout << "===============■==■==■==■=■=■==■=======================" << endl;
			cout << "===============■==■==■==■=■==■=■=======================" << endl;
			cout << "=================■==■====■=■===■■=======================" << endl;
			cout << "==============================================================" << endl;
			cout << "몬스터를 쓰러트렸습니다!" << endl;
			m_pCharacter->LevelUp(50);
			m_pCharacter->SetMoney(m_pMonster->GetMoney());
			system("pause");
			return;
		}

		m_pMonster->RenderPrev(iRandom);

		cout << "==============================================================" << endl;
		cout << "1. 공격\t2. 방어" << endl;
		cout << "3. 스킬\t4. 도주" << endl;
		cout << "==============================================================" << endl;
		cout << "무엇을 하시겠습니까? :: ";
		cin >> iInput;
		cout << "==============================================================" << endl;

		if (iInput == 4) {
			return;
		}

		m_pCharacter->UseSkill(iInput, m_pMonster);
		m_pMonster->UseSkill(iRandom, m_pCharacter);

		m_pCharacter->CalcTurn();
		m_pMonster->CalcTurn();


		iTurn++;

		system("pause");
	}
}

void CBattle::Release()
{
	SAFE_DELETE(m_pMonster);
}

void CBattle::SetPlayer(CPlayer* _pPlayer)
{
	m_pPlayer = _pPlayer;
}
