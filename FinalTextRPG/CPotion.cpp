#include "pch.h"
#include "CPotion.h"

CPotion::CPotion()
{
	m_itType = POTION;
}

CPotion::CPotion(int iSpecType, int iAttribute, int iPrice)
{
	m_itType = POTION;

	const char* pName(nullptr);
	if (iSpecType == HP_POTION) pName = "체력 포션";
	else if (iSpecType == AD_POTION) pName = "공격력 포션";
	else if (iSpecType == DEF_POTION) pName = "방어력 포션";
	else if (iSpecType == EXP_POTION) pName = "경험치 포션";
	else pName = "";

	strcpy_s(m_info.szName, sizeof(m_info.szName), pName);
	m_info.iSpecType = iSpecType;
	m_info.iAttribute = iAttribute;
	m_info.iPrice = iPrice;
	m_info.iNum = 1;
}

CPotion::~CPotion() = default;



void CPotion::Render() const
{
	const char* pName(nullptr);
	if (m_info.iSpecType == HP_POTION) pName = " 체력이 ";
	else if (m_info.iSpecType == AD_POTION) pName = " 공격력이 ";
	else if (m_info.iSpecType == DEF_POTION) pName = " 방어력이 ";
	else if (m_info.iSpecType == EXP_POTION) pName = " 경험치가 ";
	else pName = "";

	cout << m_info.szName << "(" << m_info.iPrice << " G)" << endl;
	cout << "이 포션을 사용 시" << pName << m_info.iAttribute << " 만큼 상승합니다." << endl;
}
