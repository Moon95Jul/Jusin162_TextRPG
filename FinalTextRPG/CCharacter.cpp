#include "pch.h"
#include "Define.h"
#include "CCharacter.h"
#include "CSkill.h"
#include "CItem.h"

CCharacter::CCharacter() : m_pWeaponInfo(new ITEMINFO), m_pArmorInfo(new ITEMINFO)
{
    memset(&m_stat, 0, sizeof(STAT));
    //memset(&m_weapon, 0, sizeof(ITEMINFO));
    //memset(&m_armor, 0, sizeof(ITEMINFO));

    m_pAttack = nullptr;
    m_pDefense = nullptr;
    m_pSpecial = nullptr;

    iDamage = 0;
    iProtect = 0;
    iHeal = 0;
}

CCharacter::~CCharacter()
{
    SAFE_DELETE(m_pAttack);
    SAFE_DELETE(m_pDefense);
    SAFE_DELETE(m_pSpecial);
    SAFE_DELETE(m_pArmorInfo);
    SAFE_DELETE(m_pWeaponInfo);
}

void CCharacter::RenderStat()
{
    cout << "==============================================================" << endl;
    cout << "이름: " << m_stat.szName << endl;
    cout << "레벨: " << m_stat.iLevel << "(" << m_stat.iExp << "/100)" << endl;
    cout << "HP: " << m_stat.iCurHp << "/" << m_stat.iMaxHp << endl;
    cout << "공격력: " << m_stat.iAtk + m_pWeaponInfo->iAttribute << "\t방어력: " << m_stat.iDef + m_pArmorInfo->iAttribute << endl;
    cout << "소지금: " << m_stat.iMoney << endl;
    cout << "==============================================================" << endl;
}

void CCharacter::CalcTurn()
{
    iDamage -= iProtect;

    if (iDamage < 0) {
        iDamage = 0;
    }

    // 대미지 적용
    SetHp(-iDamage);
    // 체력 회복
    SetHp(iHeal);

    if (iDamage > 0) {
        cout << m_stat.szName << "은/는 " << iDamage << "의 대미지를 입었다." << endl;
    }
    if (iHeal > 0) {
        cout << m_stat.szName << "은/는 " << iHeal << "의 체력을 회복했다." << endl;
    }

    iDamage = 0;
    iHeal = 0;
    iProtect = 0;
}

STAT* CCharacter::GetStat()
{
    return &m_stat;
}

int CCharacter::GetAtk()
{
    return m_stat.iAtk + m_pWeaponInfo->iAttribute;
}

int CCharacter::GetDef()
{
    return m_stat.iDef + m_pArmorInfo->iAttribute;
}

int CCharacter::GetHp()
{
    return m_stat.iCurHp;
}

int CCharacter::GetMaxHp()
{
    return m_stat.iMaxHp;
}

int CCharacter::GetMoney()
{
    return m_stat.iMoney;
}

void CCharacter::SetDamage(int ivalue)
{
    iDamage += ivalue;
}

void CCharacter::SetProtect(int ivalue)
{
    iProtect += ivalue;
}

void CCharacter::SetHeal(int ivalue)
{
    iHeal += ivalue;
}

void CCharacter::SetMoney(int ivalue)
{
    m_stat.iMoney += ivalue;
}

void CCharacter::SetHp(int ivalue)
{
    m_stat.iCurHp += ivalue;

    if (m_stat.iCurHp > m_stat.iMaxHp) {
        m_stat.iCurHp = m_stat.iMaxHp;
    }
    else if (m_stat.iCurHp < 0) {
        m_stat.iCurHp = 0;
    }
}

void CCharacter::SetStatByPotion(int iPotionSpecType, int iAttribute)
{
    if (iPotionSpecType == HP_POTION)
    {
        if (m_stat.iCurHp + iAttribute > m_stat.iMaxHp) iAttribute = m_stat.iMaxHp - m_stat.iCurHp;
        m_stat.iCurHp += iAttribute;
        cout << "체력 포션을 사용했습니다. 체력이 " << iAttribute << " 만큼 상승했습니다." << endl;
    }
    else if (iPotionSpecType == AD_POTION)
    {
        m_stat.iAtk += iAttribute;
        cout << "공격력 포션을 사용했습니다. 공격력이 " << iAttribute << " 만큼 상승했습니다." << endl;
    }
    else if (iPotionSpecType == DEF_POTION)
    {
        m_stat.iDef += iAttribute;
        cout << "방어력 포션을 사용했습니다. 방어력이 " << iAttribute << " 만큼 상승했습니다." << endl;
    }
    else if (iPotionSpecType == EXP_POTION)
    {
        cout << "경험치 포션을 사용했습니다. 경험치가 " << iAttribute << " 만큼 상승했습니다." << endl;
        LevelUp(iAttribute);
    }
    system("pause");
}


void CCharacter::SetCurrEquipInfo(ITEM_TYPE itType, CItem item)
{
    // 나머지 정보는 필요 없어서 이름, attribute 만 설정
    if (itType == WEAPON)
    {
        strcpy_s(m_pWeaponInfo->szName, sizeof(m_pWeaponInfo->szName), item.GetItemInfo().szName);
        m_pWeaponInfo->iAttribute = item.GetItemInfo().iAttribute;
    }
    else
    {
        strcpy_s(m_pArmorInfo->szName, sizeof(m_pArmorInfo->szName), item.GetItemInfo().szName);
        m_pArmorInfo->iAttribute = item.GetItemInfo().iAttribute;
    }
}

void CCharacter::LevelUp(int ivalue)
{
    m_stat.iExp += ivalue;
    if (m_stat.iExp / 100 > 0) {
        cout << "레벨 업!" << endl;
        int iUp = m_stat.iExp / 100;
        m_stat.iLevel += iUp;
        m_stat.iAtk += iUp;
        m_stat.iDef += iUp;
        m_stat.iExp %= 100;
    }
}

void CCharacter::Respawn()
{
    m_stat.iCurHp = m_stat.iMaxHp;
    m_stat.iExp = 0;
    m_stat.iMoney /= 2;
}

void CCharacter::UseSkill(int iskill, CCharacter* target)
{
    switch (iskill) {
    case 1:
        m_pAttack->Use(this, target);
        break;
    case 2:
        m_pDefense->Use(this, target);
        break;
    case 3:
        m_pSpecial->Use(this, target);
        break;
    }
}