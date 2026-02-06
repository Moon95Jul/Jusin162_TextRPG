#pragma once
#include "Define.h"

class CPlayer;
class CItem;

class CStoreIn
{
private:
	CPlayer* m_pCopyPlayer;
	CItem* m_pEquipList[2][GR_END];
	CItem* m_pPotionList[PT_END];

public:
	CStoreIn();
	~CStoreIn();

public:
	void Initialize();
	void Update();
	void Release();

public:
	void SetPlayer(CPlayer* pPlayer);
	void EnterShop(ITEM_TYPE itType);

public:
	// 연재 - 보상에서 쓸 아이템 추출 ( 포션 )
	CItem* GetPotion(POTION_TYPE eType) const { return m_pPotionList[eType]; }

private:
	void ShowShopMenu(ITEM_TYPE itType);
	void ShowMyList(ITEM_TYPE itType);
};

