#pragma once
#include "Define.h"
class CPlayer;
class CInventory;
class CItem;

class CStoreProcess
{
private:
	CPlayer* m_pCopyPlayer;

public:
	CStoreProcess();

public:
	void SetPlayer(CPlayer* pPlayer);

public:
	void PurchaseProcess(CItem* pNewItem);
	void SellProcess(ITEM_TYPE itType, int iSelectedIdx);

private:
	bool	CheckPurchasable(CItem* pNewItem);
	bool	CheckInventoryFull();
	bool	CheckAlreadyExist(CItem* pNewItem);
	bool	CheckShortBudget(CItem* pNewItem);
};

