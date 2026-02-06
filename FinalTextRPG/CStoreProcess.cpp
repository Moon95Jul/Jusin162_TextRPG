#include "pch.h"
#include "CStoreProcess.h"
#include "CPlayer.h"
#include "CItem.h"

CStoreProcess::CStoreProcess() : m_pCopyPlayer(nullptr) {}

void CStoreProcess::SetPlayer(CPlayer* pPlayer)
{
	m_pCopyPlayer = pPlayer;
}

void CStoreProcess::PurchaseProcess(CItem* pNewItem)
{
	if (CheckPurchasable(pNewItem))
	{
		if (m_pCopyPlayer->CheckInventoryExistItem(pNewItem))	// 인벤토리에 이미 있는 아이템이면 개수만 plus
			m_pCopyPlayer->PlusInventoryItem(pNewItem);
		else
		{
			m_pCopyPlayer->AddInventoryItem(pNewItem);							// 없는 아이템이면 새로 Add
		}
		m_pCopyPlayer->SetCharacterMoney(-pNewItem->GetItemInfo().iPrice);

		cout << "구매 성공!" << endl;
		system("pause");
	}
}

void CStoreProcess::SellProcess(ITEM_TYPE itType, int iSelectedIdx)
{
	m_pCopyPlayer->SetCharacterMoney(m_pCopyPlayer->GetItemMoney(itType, iSelectedIdx));

	if (itType == WEAPON || itType == ARMOR) // 굳이 여기서 케이스를 나눈 이유는, equip 은 개수 판단이 필요 없는데, 개수 판단 함수에서 stack 의 개수 값만 반환하도록 설계되어 있음
	{
		m_pCopyPlayer->DeleteInventoryItem(itType, iSelectedIdx);
	}

	// 무기는 무조건 삭제니까 체크 안 해도 됨
	else
	{
		if (m_pCopyPlayer->CheckInventoryBecomeEmpty(itType, iSelectedIdx)) m_pCopyPlayer->DeleteInventoryItem(itType, iSelectedIdx);
		else m_pCopyPlayer->DiminishInventoryItem(itType, iSelectedIdx);
	}
}

bool CStoreProcess::CheckPurchasable(CItem* pNewItem)
{
	ITEM_TYPE itType = pNewItem->GetItemType();

	if (itType == WEAPON || itType == ARMOR)
	{
		if (CheckAlreadyExist(pNewItem))
		{
			cout << "이미 존재하는 아이템입니다..." << endl;
			system("pause");
			return false;
		}
		else if (CheckInventoryFull())
		{
			cout << "인벤토리가 가득 찼습니다..." << endl;
			system("pause");
			return false;
		}
		else if (CheckShortBudget(pNewItem))
		{
			cout << "잔액이 부족합니다..." << endl;
			system("pause");
			return false;
		}
		else return true;
	}
	else if (itType == POTION)
	{
		if (CheckAlreadyExist(pNewItem))
		{
			if (CheckShortBudget(pNewItem))
			{
				cout << "잔액이 부족합니다..." << endl;
				system("pause");
				return false;
			}
			else return true;
		}
		else
		{
			if (CheckInventoryFull())
			{
				cout << "인벤토리가 가득 찼습니다..." << endl;
				system("pause");
				return false;
			}
			else
			{
				if (CheckShortBudget(pNewItem))
				{
					cout << "잔액이 부족합니다..." << endl;
					system("pause");
					return false;
				}
				else return true;
			}
		}
	}
	else return false;
}

bool CStoreProcess::CheckInventoryFull()
{
	return m_pCopyPlayer->CheckMyInventoryFull();
}

bool CStoreProcess::CheckAlreadyExist(CItem* pNewItem)
{
	return m_pCopyPlayer->CheckInventoryExistItem(pNewItem);
}

bool CStoreProcess::CheckShortBudget(CItem* pNewItem)
{
	if (m_pCopyPlayer->GetCharacterMoney() < pNewItem->GetItemInfo().iPrice) return true;
	else return false;
}