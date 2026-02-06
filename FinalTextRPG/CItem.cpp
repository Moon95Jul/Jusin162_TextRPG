#include "pch.h"
#include "CItem.h"

CItem::CItem() : m_itType(IT_END)
{
	memset(&m_info, 0, sizeof(ITEMINFO));
	m_info.iSpecType = -1; // 잘못된 타입이 대입되었을 때 알기 쉽도록 -1 임시 대입
}

CItem::CItem(ITEM_TYPE itType, const char* pName, int iAttribute, int iPrice, int iSpecType)
{
	strcpy_s(m_info.szName, sizeof(m_info.szName), pName);
	m_info.iAttribute = iAttribute;
	m_info.iPrice = iPrice;
	m_info.iNum = 1;
	m_info.iSpecType = iSpecType;

	m_itType = itType;
}

CItem::~CItem() = default;

void CItem::SetItem(CItem* pItem)
{
	strcpy_s(m_info.szName, sizeof(m_info.szName), pItem->m_info.szName);
	m_info.iAttribute = pItem->m_info.iAttribute;
	m_info.iPrice = pItem->m_info.iPrice;
	m_info.iNum = pItem->m_info.iNum;
	m_info.iSpecType = pItem->m_info.iSpecType;

	m_itType = pItem->m_itType;
}

void CItem::SetItemNum(int sign)
{
	if (sign >= 0) m_info.iNum++;
	else m_info.iNum--;
}

void CItem::SetItemZero()
{
	strcpy_s(m_info.szName, sizeof(m_info.szName), "");
	m_info.iAttribute = 0;
	m_info.iPrice = 0;
	m_info.iNum = 0;
	m_info.iSpecType = -1;
}

void CItem::Render() const {}
