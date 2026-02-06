#pragma once

#include "Define.h"
#include "CItem.h"

class CReward
{

public:
	CReward();
	CReward(const int& iMoney,const CItem& pItem);
	~CReward();


public:
	void Release();
	int Get_Money() const { return m_iMoney; }
	const CItem& Get_Item() const { return m_tItem; }

private:
	int m_iMoney;	// 돈
	CItem m_tItem;	// 지금은 단일 아이템
};

