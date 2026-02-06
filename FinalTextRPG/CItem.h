#pragma once
#include "Define.h"
class CInventory;

class CItem
{
protected:
	ITEMINFO m_info;
	ITEM_TYPE m_itType;

public:
	CItem();
	// 사랑::사용할 일 없을텐데 퀘스트 임시 보상 오류로 인해 잠시 추가
	CItem(ITEM_TYPE itType, const char* pName, int iAttribute, int iMoney, int iSpecType);
	virtual ~CItem();

public:
	ITEM_TYPE		GetItemType() const { return m_itType; }
	ITEMINFO		GetItemInfo()	 const { return m_info; }
	void				SetItem(CItem* pItem);
	void				SetItemNum(int sign);
	void				SetItemZero();

public:
	virtual void		Render() const;
};

