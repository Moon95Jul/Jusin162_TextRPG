#include "pch.h"
#include "Define.h"
#include "CStoreIn.h"
#include "CWeapon.h"
#include "CArmor.h"
#include "CPotion.h"
#include "CSpoil.h"
#include "CPlayer.h"

CStoreIn::CStoreIn() : m_pCopyPlayer(nullptr)
{
	memset(m_pEquipList, 0, sizeof(CItem*) * 2 * GR_END);
	memset(m_pPotionList, 0, sizeof(CItem*) * PT_END);
}

CStoreIn::~CStoreIn()
{
	Release();
}

void CStoreIn::Initialize()
{
	// 상점 기본 아이템 생성
	m_pEquipList[WEAPON][COMMON] = new CWeapon(COMMON, 1, 500);
	m_pEquipList[WEAPON][RARE] = new CWeapon(RARE, 2, 1000);
	m_pEquipList[WEAPON][EPIC] = new CWeapon(EPIC, 3, 1500);

	m_pEquipList[ARMOR][COMMON] = new CArmor(COMMON, 1, 500);
	m_pEquipList[ARMOR][RARE] = new CArmor(RARE, 2, 1000);
	m_pEquipList[ARMOR][EPIC] = new CArmor(EPIC, 3, 1500);

	m_pPotionList[HP_POTION] = new CPotion(HP_POTION, 10, 200);
	m_pPotionList[AD_POTION] = new CPotion(AD_POTION, 2, 300);
	m_pPotionList[DEF_POTION] = new CPotion(DEF_POTION, 2, 500);
	m_pPotionList[EXP_POTION] = new CPotion(EXP_POTION, 10, 700);
}

void CStoreIn::Update()
{
	int iInput(0);
	while (true)
	{
		system("cls");
		m_pCopyPlayer->Render();
		cout << "1. 무기 상점  2. 갑옷 상점  3. 포션 상점  4. 고물상  5. 전 단계 : ";
		cin >> iInput;

		switch (iInput)
		{
		case 1:
			EnterShop(WEAPON);
			break;
		case 2:
			EnterShop(ARMOR);
			break;
		case 3:
			EnterShop(POTION);
			break;
		case 4:
			EnterShop(SPOIL);
			break;
		case 5:
			return;
		default:
			WRONGINPUT();
			break;
		}
	}
}

void CStoreIn::Release()
{
	Safe_Delete_PArr(m_pPotionList, PT_END);
	Safe_Delete_P2DArr(m_pEquipList, 2, (int)GR_END);
}

void CStoreIn::SetPlayer(CPlayer* pPlayer)
{
	m_pCopyPlayer = pPlayer;
}

void CStoreIn::EnterShop(ITEM_TYPE itType)
{
	int iInput(0);
	while (true)
	{
		system("cls");
		if (itType == SPOIL)
		{
			cout << "1. 판매하기  2. 고물상 나가기 : ";
			cin >> iInput;

			switch (iInput)
			{
			case 1:
				ShowMyList(itType);
				break;
			case 2:
				return;
			default:
				WRONGINPUT();
				break;
			}
		}
		else
		{
			cout << "1. 구매하기  2. 판매하기  3. 상점 나가기 : ";
			cin >> iInput;

			switch (iInput)
			{
			case 1:
				ShowShopMenu(itType);
				break;
			case 2:
				ShowMyList(itType);
				break;
			case 3:
				return;
			default:
				WRONGINPUT();
				break;
			}
		}
	}
}

void CStoreIn::ShowShopMenu(ITEM_TYPE itType)
{
	int iInput(0);
	CItem* pNewItem(0);
	
	while (true)
	{
		system("cls");
		cout << "-------준비된 아이템입니다.-------" << endl;
		if (itType == POTION)
		{
			for (int i = 0; i < PT_END; ++i)
			{
				cout << i + 1 << ". ";
				m_pPotionList[i]->Render();
			}
			cout << PT_END + 1 << ". 전 단계 : ";
			cin >> iInput;

			if (iInput >= 1 && iInput <= PT_END)
			{
				// 함수로 전달할 아이템 객체
				pNewItem = m_pPotionList[iInput - 1];
			}
			else if (iInput == PT_END + 1) return;
			else WRONGINPUT();
		}

		else
		{
			for (int i = 0; i < GR_END; ++i)
			{
				cout << i + 1 << ". ";
				m_pEquipList[itType][i]->Render();
			}
			cout << GR_END + 1 << ". 전 단계 : ";
			cin >> iInput;

			if (iInput >= 1 && iInput <= GR_END)
			{
				pNewItem = m_pEquipList[itType][iInput - 1];
			}
			else if (iInput == GR_END + 1) return;
			else WRONGINPUT();
		}

		if (pNewItem)
		{
			m_pCopyPlayer->PurchaseItem(pNewItem);
			if (pNewItem->GetItemType() == WEAPON || pNewItem->GetItemType() == ARMOR) m_pCopyPlayer->ApplyMyItem(pNewItem);
		}
	}
}

void CStoreIn::ShowMyList(ITEM_TYPE itType)
{
	int iInput(0);
	int iLastOption(0);
	CItem* pItem(0);


	while (true)
	{
		iLastOption = m_pCopyPlayer->GetLastOptionNum(itType);

		if (iLastOption == 0)
		{
			cout << "판매할 아이템이 없습니다..." << endl;
			system("pause");
			return;
		}

		system("cls");
		cout << "판매 가능한 아이템 목록입니다." << endl;
		m_pCopyPlayer->RenderInventory(itType);
		cout << "\t" << iLastOption << ". 전 단계 : ";
		cin >> iInput;

		if (iInput >= 1 && iInput < iLastOption)
		{
			m_pCopyPlayer->SellItem(itType, iInput - 1);
		}
		else if (iInput == iLastOption) return;
		else WRONGINPUT();
	}
}
