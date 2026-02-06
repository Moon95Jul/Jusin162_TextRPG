#pragma once
#include "CPlayer.h"
#include "CMyRoom.h"
class CItem;

class CInventory
{
private:
	CItem* m_pMyEquipList[2][MAX_NUM];
	CItem* m_pMyStackList[2][MAX_NUM];
	int m_iTotalNum;
	int m_iEachNum[IT_END]; // 각각의 슬롯 번호라고 보면 됨. EX) weapon 중 몇 번째인지 
	int m_iSelectedIdx[IT_END]; // 굳이 필요한 이유는 inventory 의 renderequip 함수에서는 player 가 장착 중인 아이템을 가져올 방법이 없어서, 플레이어 외부에서 판단할 때 필요

private:
	friend class CPlayer;
	friend class CMyRoom;

public:
	CInventory();
	~CInventory();

public:
	void Initialize();
	void Release();

public:
	int		GetSelectedItemNum(ITEM_TYPE itType, int iSelectedIdx) const;
	void	SortInventory(ITEM_TYPE itType, int iSelectedNum);

private:
	// 수정 시작
	bool CheckItemExist(CItem* pItem);
	bool CheckBecomeEmpty(ITEM_TYPE itType, int iSelectedIdx);
	bool CheckFull();
	void AddItem(CItem* pItem);

	void PlusItem(CItem* pItem);
	void DeleteItem(ITEM_TYPE itType, int iSelectedIdx, CItem** ppCurrEquip);
	void DiminishItem(ITEM_TYPE itType, int iSelectedIdx);


// 출력 함수 -> 재활용 위해 나누어 작성
public:
	void RenderInventory() const;
	void RenderEquip(ITEM_TYPE itType) const;
	void RenderStack(ITEM_TYPE itType) const;
};

