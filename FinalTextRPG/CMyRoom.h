#pragma once
#include "Define.h"
class CPlayer;
class CInventory;
class CCharacter;
class CItem;

class CMyRoom
{
private:
	CPlayer* m_pCopyPlayer;
	CCharacter* m_pCopyCharacter;
	CInventory* m_pCopyInventory;

public:
	CMyRoom();

public:
	void Initialize();

	void SetMems(CPlayer* pPlayer, CCharacter* pCharacter, CInventory* pInventory);
	CItem* ChooseEquip(ITEM_TYPE itType);
	void UsePotion();
	void ApplyItem(CItem* pItem);
};

