#include "pch.h"
#include "CInventory.h"
#include "CWeapon.h"
#include "CArmor.h"
#include "CPotion.h"
#include "CSpoil.h"

CInventory::CInventory() : m_iTotalNum(0)
{
	memset(m_pMyEquipList, 0, sizeof(CItem*) * 2 * MAX_NUM);
	memset(m_pMyStackList, 0, sizeof(CItem*) * 2 * MAX_NUM);
	memset(m_iEachNum, 0, sizeof(int) * IT_END);
	for (int i = 0; i < IT_END; ++i)
		m_iSelectedIdx[i] = -1;
}

CInventory::~CInventory()
{
	Release();
}

void CInventory::Initialize()
{


	for (int i = 0; i < MAX_NUM; ++i)
	{
		m_pMyEquipList[WEAPON][i] = new CWeapon;
		m_pMyEquipList[ARMOR][i] = new CArmor;
		m_pMyStackList[POTION - 2][i] = new CPotion;
		m_pMyStackList[SPOIL - 2][i] = new CSpoil;
	}
}

void CInventory::Release()
{
	Safe_Delete_P2DArr(m_pMyEquipList, 2, MAX_NUM);
	Safe_Delete_P2DArr(m_pMyStackList, 2, MAX_NUM);
}

int CInventory::GetSelectedItemNum(ITEM_TYPE itType, int iSelectedIdx) const
{
	return m_pMyStackList[itType - 2][iSelectedIdx]->GetItemInfo().iNum;
}

void CInventory::SortInventory(ITEM_TYPE itType, int iSelectedNum)
{
	if (itType == WEAPON || itType == ARMOR)
	{
		for (int i = iSelectedNum; i < m_iEachNum[itType]; ++i)
		{
			if (i + 1 == m_iEachNum[itType]) break;
			if (m_pMyEquipList[itType][i + 1]->GetItemInfo().iSpecType != -1) swap(m_pMyEquipList[itType][i], m_pMyEquipList[itType][i + 1]);
			else break;
		}
	}
	else
	{
		for (int i = iSelectedNum; i < m_iEachNum[itType]; ++i)
		{
			if (i + 1 == m_iEachNum[itType]) break;
			if (m_pMyStackList[itType - 2][i + 1]->GetItemInfo().iSpecType != -1) swap(m_pMyStackList[itType - 2][i], m_pMyStackList[itType - 2][i + 1]);
			else break;
		}
	}
}

bool CInventory::CheckItemExist(CItem* pItem)
{
	ITEM_TYPE itType = pItem->GetItemType();
	int iLastIdx(0);

	if (itType == WEAPON || itType == ARMOR)
	{
		iLastIdx = GR_END;

		for (int i = 0; i < iLastIdx; ++i)
		{
			if (m_pMyEquipList[itType][i]->GetItemInfo().iSpecType == pItem->GetItemInfo().iSpecType)
			{
				return true;
			}
		}
	}

	else if (itType == POTION || itType == SPOIL)
	{
		if (itType == POTION) iLastIdx = PT_END;
		else iLastIdx = SP_END;

		for (int i = 0; i < iLastIdx; ++i)
		{
			if (m_pMyStackList[itType - 2][i]->GetItemInfo().iSpecType == pItem->GetItemInfo().iSpecType)
			{
				return true;
			}
		}
	}
	return false;
}

// 수정
bool CInventory::CheckBecomeEmpty(ITEM_TYPE itType, int iSelectedIdx)
{
	if (GetSelectedItemNum(itType, iSelectedIdx) == 1) return true;
	else return false;
}

bool CInventory::CheckFull()
{
	if (m_iTotalNum >= MAX_NUM) return true;
	else return false;
}

void CInventory::AddItem(CItem* pItem)
{
	ITEM_TYPE itType = pItem->GetItemType();
	int iNewIdx = m_iEachNum[itType];

	if (itType == WEAPON || itType == ARMOR)
	{
		m_pMyEquipList[itType][iNewIdx]->SetItem(pItem);
		m_iSelectedIdx[itType] = m_iEachNum[itType];

	}
	else
		m_pMyStackList[itType - 2][iNewIdx]->SetItem(pItem);

	m_iTotalNum++;
	m_iEachNum[itType]++;
}

void CInventory::PlusItem(CItem* pItem)
{
	ITEM_TYPE itType = pItem->GetItemType();
	int iItemIdx(-1);
	int iSpecType = pItem->GetItemInfo().iSpecType;
	int iLastIdx = (iSpecType == POTION) ? PT_END : SP_END;

	// 현재 해당 포션/전리품 배열 위치 찾기
	for (int i = 0; i < iLastIdx; ++i)
	{
		if (m_pMyStackList[itType - 2][i]->GetItemInfo().iSpecType == iSpecType)
		{
			iItemIdx = i;
			break;
		}
	}

	if (iItemIdx != -1) // 안전장치
	{
		m_pMyStackList[itType - 2][iItemIdx]->SetItemNum(1);
	}

	//m_iTotalNum++;
}

void CInventory::DeleteItem(ITEM_TYPE itType, int iSelectedIdx, CItem** ppCurrEquip)
{
	if (itType == WEAPON || itType == ARMOR)
	{
		if (ppCurrEquip[itType]->GetItemInfo().iSpecType == m_pMyEquipList[itType][iSelectedIdx]->GetItemInfo().iSpecType)
		{
			ppCurrEquip[itType]->SetItemZero();
			m_iSelectedIdx[itType] = -1;
		}
		m_pMyEquipList[itType][iSelectedIdx]->SetItemZero();
	}
	else
		m_pMyEquipList[itType][iSelectedIdx]->SetItemZero();

	// 인벤토리 정렬
	SortInventory(itType, iSelectedIdx);
	// 선택 인덱스 재설정
	if (iSelectedIdx < m_iSelectedIdx[itType]) m_iSelectedIdx[itType]--;

	m_iTotalNum--;
	m_iEachNum[itType]--;
}

void CInventory::DiminishItem(ITEM_TYPE itType, int iSelectedIdx)
{
	m_pMyStackList[itType - 2][iSelectedIdx]->SetItemNum(-1);
}


void CInventory::RenderInventory() const
{
	cout << "--------------------------------------------" << endl;
	cout << ">> 보유 중인 무기" << endl;
	if (m_iEachNum[WEAPON] == 0) cout << "\t... 없음 ..." << endl;
	else
		RenderEquip(WEAPON);

	cout << "\n>> 보유 중인 갑옷" << endl;
	if (m_iEachNum[ARMOR] == 0) cout << "\t...없음..." << endl;
	else
		RenderEquip(ARMOR);

	cout << "\n>> 보유 중인 포션" << endl;
	if (m_iEachNum[POTION] == 0) cout << "\t...없음..." << endl;
	else
		RenderStack(POTION);

	cout << "\n>> 보유 중인 전리품" << endl;
	if (m_iEachNum[SPOIL] == 0) cout << "\t...없음..." << endl;
	else
		RenderStack(SPOIL);
}

void CInventory::RenderEquip(ITEM_TYPE itType) const
{
	for (int i = 0; i < m_iEachNum[itType]; ++i)
	{
		cout << "\t" << i + 1 << ". " << m_pMyEquipList[itType][i]->GetItemInfo().szName;
		if (i == m_iSelectedIdx[itType]) cout << " (장착 중)";
		cout << endl;
	}
}

void CInventory::RenderStack(ITEM_TYPE itType) const
{
	for (int i = 0; i < m_iEachNum[itType]; ++i)
		cout << "\t" << i + 1 << ". " << m_pMyStackList[itType - 2][i]->GetItemInfo().szName << "(" << m_pMyStackList[itType - 2][i]->GetItemInfo().iNum << "개 보유)" << endl;
}