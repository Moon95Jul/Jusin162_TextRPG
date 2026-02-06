#include "pch.h"
#include "CSpoil.h"

CSpoil::CSpoil()
{
	m_itType = SPOIL;
}

CSpoil::CSpoil(int iSpecType, int iAttribute, int iPrice)
{
	m_itType = SPOIL;

	const char* pName(nullptr);
	if (iSpecType == COPPER) pName = "동";
	else if (iSpecType == SILVER) pName = "은";
	else if (iSpecType == GOLD) pName = "금";
	else if (iSpecType == PLATINUM) pName = "플래티넘";
	else if (iSpecType == DIAMOND) pName = "다이아몬드";
	else pName = "";

	strcpy_s(m_info.szName, sizeof(m_info.szName), pName);
	m_info.iSpecType = iSpecType;
	m_info.iAttribute = iAttribute;
	m_info.iPrice = iPrice;
	m_info.iNum = 1;
}

CSpoil::~CSpoil() = default;

void CSpoil::Render() const
{
	cout << m_info.szName << "(" << m_info.iPrice << " G)" << endl;
}
