#include "pch.h"
#include "CArmor.h"

CArmor::CArmor()
{
	m_itType = ARMOR;
}

CArmor::CArmor(int iSpecType, int iAttribute, int iPrice)
{
	m_itType = ARMOR;

	const char* pName(nullptr);
	if (iSpecType == COMMON) pName = "√ ±ﬁ ∞©ø ";
	else if (iSpecType == RARE) pName = "¡ﬂ±ﬁ ∞©ø ";
	else if (iSpecType == EPIC) pName = "∞Ì±ﬁ ∞©ø ";
	else pName = "";

	strcpy_s(m_info.szName, sizeof(m_info.szName), pName);
	m_info.iSpecType = iSpecType;
	m_info.iAttribute = iAttribute;
	m_info.iPrice = iPrice;
	m_info.iNum = 1;
}

CArmor::~CArmor() = default;

void CArmor::Render() const
{
	cout << m_info.szName << "(" << m_info.iPrice << " G)" << endl;
	cout << "¿Ã ¿Â∫Ò∏¶ ¿Â¬¯ Ω√ πÊæÓ∑¬¿Ã " << m_info.iAttribute << " ∏∏≈≠ ªÛΩ¬«’¥œ¥Ÿ." << endl;
}
