#include "pch.h"
#include "CPlayer.h"
#include "CJob.h"
// #include "CQuestControl.h"
#include "CWeapon.h"
#include "CArmor.h"
#include "CMyRoom.h"
#include "CInventory.h"

CPlayer::CPlayer() : m_tQControl(nullptr), m_pMyInventory(nullptr), m_pMyRoom(nullptr)
{
	m_pCharacter = nullptr;
	memset(m_pCurrEquip, 0, sizeof(CItem*) * 2);
}

CPlayer::~CPlayer()
{
	SAFE_DELETE(m_tQControl); // 퀘스트 제어 클래스 메모리 반환
	SAFE_DELETE(m_pCharacter); // 전투 캐릭터 메모리 반환
	SAFE_DELETE(m_pMyRoom);
	SAFE_DELETE(m_pMyInventory);
	Safe_Delete_PArr(m_pCurrEquip, 2);
}

void CPlayer::Initialize()
{
	if(!m_tQControl) 
		m_tQControl = new CQuestControl;

	if (!m_pMyInventory) m_pMyInventory = new CInventory;
	m_pMyInventory->Initialize();
	m_pCurrEquip[WEAPON] = new CWeapon;
	m_pCurrEquip[ARMOR] = new CArmor;

	if (!m_pMyRoom) m_pMyRoom = new CMyRoom;
}

void CPlayer::Quest_Reward(QUESTINDEX eQuestName)
{
	CQuest* pQuest = m_tQControl->GetQuest(eQuestName);
	if (pQuest->Get_Reward().Get_Money() > 0)
	{
		// TODO - 수령할 아이템이 있다면 인벤토리에 아이템까지 받게 하고 문구까지 띄우기
		m_pCharacter->SetMoney((pQuest->Get_Reward().Get_Money())); // 아인:: 매커니즘 변경으로 수정
		cout << pQuest->Get_Reward().Get_Money() << "원을 수령하였습니다." << endl;
	}
	if (strcmp(pQuest->Get_Reward().Get_Item().GetItemInfo().szName, "")) cout << "~~ 아이템을 수령하였습니다!" << endl;

}

void CPlayer::Render()
{
	m_pCharacter->RenderStat();
}

bool CPlayer::Save_Data()
{
	FILE* pSave = NULL;

	errno_t err = fopen_s(&pSave, "../Data/Save.txt", "wb");

	if (0 == err)
	{
		fwrite(m_pCharacter->GetStat(), sizeof(STAT), 1, pSave);

		cout << "저장 성공" << endl;

		fclose(pSave);

		system("pause");

		return true;
	}

	else
	{
		cout << "저장 실패" << endl;
		system("pause");
		return false;
	}
}

bool CPlayer::Load_Data()
{
	FILE* pLoad = NULL;

	errno_t err = fopen_s(&pLoad, "../Data/Save.txt", "rb");

	if (0 == err)
	{
		STAT* sTemp = new STAT;
		fread(sTemp, sizeof(STAT), 1, pLoad);

		switch (sTemp->iJob) {
		case WARRIOR:
			m_pCharacter = new CWarrior();
			break;
		case MAGE:
			m_pCharacter = new CMage();
			break;
		case THIEF:
			m_pCharacter = new CThief();
			break;
		}

		memcpy_s(m_pCharacter->GetStat(), sizeof(STAT), sTemp, sizeof(STAT));
		SAFE_DELETE(sTemp);

		cout << "데이터를 성공적으로 불러왔습니다!" << endl;
		fclose(pLoad);
		system("pause");
		return true;
	}
	else
	{
		cout << "저장된 파일이 없습니다." << endl;
		system("pause");
		return false;
	}
}

void CPlayer::NewPlayer()
{
	int iInput(0);

	cout << "직업을 선택해주세요." << endl;
	cout << "1. 전사, 2. 마법사, 3. 도적 :: ";
	cin >> iInput;

	switch (iInput) {
	case 1:
		m_pCharacter = new CWarrior();
		break;
	case 2:
		m_pCharacter = new CMage();
		break;
	case 3:
		m_pCharacter = new CThief();
		break;
	}
}

CCharacter* CPlayer::GetCharacter()
{
	return m_pCharacter;
}

void CPlayer::ApplyMyItem(CItem* pItem)
{
	m_pMyRoom->SetMems(this, m_pCharacter, m_pMyInventory);
	m_pMyRoom->ApplyItem(pItem);
}

void CPlayer::EnterMyRoom()
{
	m_pMyRoom->SetMems(this, m_pCharacter, m_pMyInventory);
	m_pMyRoom->Initialize();
}

void CPlayer::PutOnEquip(CItem* pItem)
{
	ITEM_TYPE itType = pItem->GetItemType();

	m_pCurrEquip[itType]->SetItem(pItem);
}

void CPlayer::RenderMyInventory()
{
	m_pMyInventory->RenderInventory();
}

void CPlayer::RenderInventory(ITEM_TYPE itType)
{
	if (itType == WEAPON || itType == ARMOR)
	{
		m_pMyInventory->RenderEquip(itType);
	}
	else
		m_pMyInventory->RenderStack(itType);
}

bool CPlayer::CheckPurchasable(CItem* pNewItem)
{
	ITEM_TYPE itType = pNewItem->GetItemType();

	if (itType == WEAPON || itType == ARMOR)
	{
		if (m_pMyInventory->CheckItemExist(pNewItem))
		{
			cout << "이미 존재하는 아이템입니다..." << endl;
			system("pause");
			return false;
		}
		else if (m_pMyInventory->CheckFull())
		{
			cout << "인벤토리가 가득 찼습니다..." << endl;
			system("pause");
			return false;
		}
		else if (GetCharacterMoney() < pNewItem->GetItemInfo().iPrice)
		{
			cout << "잔액이 부족합니다..." << endl;
			system("pause");
			return false;
		}
		else return true;
	}
	else if (itType == POTION)
	{
		if (m_pMyInventory->CheckItemExist(pNewItem))
		{
			if (GetCharacterMoney() < pNewItem->GetItemInfo().iPrice)
			{
				cout << "잔액이 부족합니다..." << endl;
				system("pause");
				return false;
			}
			else return true;
		}
		else
		{
			if (m_pMyInventory->CheckFull())
			{
				cout << "인벤토리가 가득 찼습니다..." << endl;
				system("pause");
				return false;
			}
			else
			{
				if (GetCharacterMoney() < pNewItem->GetItemInfo().iPrice)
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

void CPlayer::PurchaseItem(CItem* pNewItem)
{
	if (CheckPurchasable(pNewItem))
	{
		if (m_pMyInventory->CheckItemExist(pNewItem))	// 인벤토리에 이미 있는 아이템이면 개수만 plus
			m_pMyInventory->PlusItem(pNewItem);
		else
		{
			m_pMyInventory->AddItem(pNewItem);   // 없는 아이템이면 새로 Add
			if (pNewItem->GetItemType() == WEAPON || pNewItem->GetItemType() == ARMOR) PutOnEquip(pNewItem);
		}
		SetCharacterMoney(-pNewItem->GetItemInfo().iPrice);

		cout << "구매 성공!" << endl;
		system("pause");
	}
}

void CPlayer::SellItem(ITEM_TYPE itType, int iSelectedIdx)
{
	SetCharacterMoney(GetItemMoney(itType, iSelectedIdx));

	if (itType == WEAPON || itType == ARMOR) // 굳이 여기서 케이스를 나눈 이유는, equip 은 개수 판단이 필요 없는데, 개수 판단 함수에서 stack 의 개수 값만 반환하도록 설계되어 있음
	{
		m_pMyInventory->DeleteItem(itType, iSelectedIdx, m_pCurrEquip);
	}
	else
	{
		if (m_pMyInventory->CheckBecomeEmpty(itType, iSelectedIdx)) m_pMyInventory->DeleteItem(itType, iSelectedIdx, m_pCurrEquip);
		else m_pMyInventory->DiminishItem(itType, iSelectedIdx);
	}
}

int CPlayer::GetItemMoney(ITEM_TYPE itType, int iSelectedIdx) const
{
	if (itType == WEAPON || itType == ARMOR)
		return m_pMyInventory->m_pMyEquipList[itType][iSelectedIdx]->GetItemInfo().iPrice;

	else
		return m_pMyInventory->m_pMyStackList[itType - 2][iSelectedIdx]->GetItemInfo().iPrice;
}

int CPlayer::GetLastOptionNum(ITEM_TYPE itType)
{
	return m_pMyInventory->m_iEachNum[itType] + 1;
}

int CPlayer::GetCharacterMoney() const
{
	return m_pCharacter->GetMoney();
}

void CPlayer::SetCharacterMoney(int iPrice)
{
	m_pCharacter->SetMoney(iPrice);
}
