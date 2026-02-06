#include "pch.h"
#include "CWeapon.h"

CWeapon::CWeapon()
{
	m_itType = WEAPON;
}

CWeapon::CWeapon(int iSpecType, int iAttribute, int iPrice)
{
	m_itType = WEAPON;

	const char* pName(nullptr);
	if (iSpecType == COMMON) pName = "초급 검";
	else if (iSpecType == RARE) pName = "중급 검";
	else if (iSpecType == EPIC) pName = "고급 검";
	else pName = "";

	strcpy_s(m_info.szName, sizeof(m_info.szName), pName);
	m_info.iSpecType = iSpecType;
	m_info.iAttribute = iAttribute;
	m_info.iPrice = iPrice;
	m_info.iNum = 1;
}

CWeapon::~CWeapon() = default;

void CWeapon::Render() const
{
	cout << m_info.szName << "(" << m_info.iPrice << " G)" << endl;
	cout << "이 장비를 장착 시 공격력이 " << m_info.iAttribute << " 만큼 상승합니다." << endl;
}
