#include "CMyRoom.h"
#include "CItem.h"
#include "CPlayer.h"
#include "CInventory.h"
#include "CCharacter.h"

CMyRoom::CMyRoom() : m_pCopyPlayer(nullptr), m_pCopyCharacter(nullptr), m_pCopyInventory(nullptr) {}

void CMyRoom::Initialize()
{
	int iInput(0);
	CItem* pItem(0);

	while (true)
	{
		system("cls");
		m_pCopyPlayer->Render();
		m_pCopyPlayer->RenderMyInventory();
		cout << "1. 무기 장착하기  2. 갑옷 장착하기  3. 포션 사용하기  4. 나가기 : ";
		cin >> iInput;

		switch (iInput)
		{
		case 1:
			pItem = ChooseEquip(WEAPON);
			if (pItem)
			{
				m_pCopyPlayer->PutOnEquip(pItem);
				ApplyItem(pItem);
			}
			break;
		case 2:
			pItem = ChooseEquip(ARMOR);
			if (pItem)
			{
				m_pCopyPlayer->PutOnEquip(pItem);
				ApplyItem(pItem);
			}
			break;
		case 3:
			UsePotion();
			break;
		case 4:
			return;
		default:
			WRONGINPUT();
			break;
		}
	}
}

void CMyRoom::SetMems(CPlayer* pPlayer, CCharacter* pCharacter, CInventory* pInventory)
{
	if(!m_pCopyPlayer) m_pCopyPlayer = pPlayer;
	if(!m_pCopyCharacter) m_pCopyCharacter = pCharacter;
	if(!m_pCopyInventory) m_pCopyInventory = pInventory;
}

CItem* CMyRoom::ChooseEquip(ITEM_TYPE itType)
{
	CItem* pItem(0);
	int iInput(0);
	while (true)
	{
		system("cls");
		int iEquipNum = m_pCopyInventory->m_iEachNum[itType];
		if (iEquipNum == 0)
		{
			cout << "보유 중인 장비가 더이상 없습니다." << endl;
			system("pause");
			return nullptr;
		}
		cout << "보유 중인 장비 목록입니다. 장착할 아이템을 선택하세요." << endl;
		m_pCopyInventory->RenderEquip(itType);
		cout << "\t" << iEquipNum + 1 << ". 전 단계 : ";
		cin >> iInput;

		pItem = m_pCopyInventory->m_pMyEquipList[itType][iInput - 1];
		if (iInput >= 1 && iInput <= iEquipNum)
		{
			m_pCopyInventory->m_iSelectedIdx[itType] = iInput - 1;
			return pItem;
		}
		else if (iInput == iEquipNum + 1) return nullptr;
		else WRONGINPUT();
	}
}

void CMyRoom::UsePotion()
{
	CItem* pItem(0);
	int iInput(0);
	while (true)
	{
		system("cls");
		int iPotionNum = m_pCopyInventory->m_iEachNum[POTION];
		if (iPotionNum == 0)
		{
			cout << "보유 중인 포션이 더이상 없습니다." << endl;
			system("pause");
			return;
		}
		cout << "보유 중인 포션 목록입니다. 사용할 포션을 선택하세요." << endl;
		m_pCopyInventory->RenderStack(POTION);
		cout << "\t" << iPotionNum + 1 << ". 전 단계 : ";
		cin >> iInput;

		pItem = m_pCopyInventory->m_pMyStackList[POTION - 2][iInput - 1];
		if (iInput >= 1 && iInput <= iPotionNum)
		{
			if (pItem)
			{
				if (pItem->GetItemInfo().iSpecType == HP_POTION && m_pCopyCharacter->GetHp() >= m_pCopyCharacter->GetMaxHp())
				{
					cout << "체력이 가득 차있습니다!" << endl;
					system("pause");
					return;
				}
				else
				{
					ApplyItem(pItem);
					if (m_pCopyInventory->m_pMyStackList[POTION - 2][iInput - 1]->GetItemInfo().iNum == 1) m_pCopyInventory->DeleteItem(POTION, iInput - 1, m_pCopyPlayer->m_pCurrEquip);
					else m_pCopyInventory->DiminishItem(POTION, iInput - 1);
				}
			}
		}
		else if (iInput == iPotionNum + 1) return;
		else WRONGINPUT();
	}
}

void CMyRoom::ApplyItem(CItem* pItem)
{
	int iAttribute = pItem->GetItemInfo().iAttribute;

	if (pItem->GetItemType() == WEAPON)
	{
		m_pCopyCharacter->SetCurrEquipInfo(WEAPON, *pItem);
	}
	else if (pItem->GetItemType() == ARMOR)
	{
		m_pCopyCharacter->SetCurrEquipInfo(ARMOR, *pItem);
	}
	else if (pItem->GetItemType() == POTION)
	{
		POTION_TYPE ptType = (POTION_TYPE)pItem->GetItemInfo().iSpecType;
		m_pCopyCharacter->SetStatByPotion(ptType, iAttribute);
	}
}
