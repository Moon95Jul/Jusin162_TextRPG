#include "CJob.h"
#include "pch.h"
#include "Define.h"
#include "CSkill.h"

CWarrior::CWarrior()
{
    strcpy_s(m_stat.szName, sizeof(m_stat.szName), "전사");

    m_stat.iJob = WARRIOR;
    m_stat.iLevel = 1;
    m_stat.iExp = 0;
    m_stat.iAtk = 5;
    m_stat.iDef = 15;
    m_stat.iCurHp = m_stat.iMaxHp = 150;
    m_stat.iMoney = 100000; // 시작 금액 임시 설정

    m_pAttack = new CAttack();
    m_pDefense = new CDefense();
    m_pSpecial = new CCounter();
}

CMage::CMage()
{
    strcpy_s(m_stat.szName, sizeof(m_stat.szName), "마법사");

    m_stat.iJob = MAGE;
    m_stat.iLevel = 1;
    m_stat.iExp = 0;
    m_stat.iAtk = 10;
    m_stat.iDef = 10;
    m_stat.iCurHp = m_stat.iMaxHp = 100;
    m_stat.iMoney = 0;

    m_pAttack = new CAttack();
    m_pDefense = new CDefense();
    m_pSpecial = new CHeal();
}

CThief::CThief()
{
    strcpy_s(m_stat.szName, sizeof(m_stat.szName), "도적");

    m_stat.iJob = THIEF;
    m_stat.iLevel = 1;
    m_stat.iExp = 0;
    m_stat.iAtk = 15;
    m_stat.iDef = 5;
    m_stat.iCurHp = m_stat.iMaxHp = 50;
    m_stat.iMoney = 0;

    m_pAttack = new CAttack();
    m_pDefense = new CDefense();
    m_pSpecial = new CCritical();
}
