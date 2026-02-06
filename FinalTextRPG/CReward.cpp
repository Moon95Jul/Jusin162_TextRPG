#include "pch.h"
#include "CReward.h"

CReward::CReward()
{
}

CReward::CReward(const int& iMoney,const CItem& pItem) : m_iMoney(iMoney)
{
	memcpy(&m_tItem, &pItem, sizeof(CItem));
}

CReward::~CReward()
{
	Release();
}


void CReward::Release()
{
	//SAFE_DELETE(m_pItem);
}
