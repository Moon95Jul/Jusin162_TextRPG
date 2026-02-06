// 플레이어 틀을 잡아두기 위한 임시 클래스 입니다.
#pragma once

#include "Define.h"
#include "CQuestControl.h"

class CCharacter;
class CInventory;
class CItem;
#include "CMyRoom.h"

class CPlayer
{
private:
	friend class CMyRoom;

public:
	CPlayer();
	~CPlayer();
public:
	// void SelectJob(); // 아인::관리 매커니즘 변경으로 삭제
	void Render();

	bool Save_Data();
	bool Load_Data();
	// bool Load() { return Load_Data(); } // 아인:: 삭제하기로 했던 걸로 기억해서 일단 빼뒀습니다

public:
	//퀘스트 기능 추가
	void    Initialize();

	// 아인::관리 매커니즘 변경으로 제외
	// void	Set_Hp(int iHp) { m_tInfo.iHp = iHp; } 
	// void	Add_Money(int iMoney) { m_tInfo.iMoney += iMoney; }

	void	Quest_Reward(QUESTINDEX eQuestName);
	CQuestControl* GetQControl() { return m_tQControl; }
	void	TriggerQuestCount(int iLevel) { m_tQControl->TriggerCount(iLevel); }
	void	TriggerQuestCount(ITEM_TYPE eCategory) { m_tQControl->TriggerCount(eCategory); }
	// 트리거 카운트 기능 추가


public:
	//아인:: 전투 기능 추가
	void NewPlayer();
	CCharacter* GetCharacter(); // 캐릭터를 가져옴


public:
	// 사랑::아이템 적용하는 함수(수정 필요!!!)
	void ApplyMyItem(CItem* pItem);


public:
	// 사랑::마이룸(인벤토리) 동작 함수
	void EnterMyRoom();
	//CItem* ChooseEquip(ITEM_TYPE itType);
	void PutOnEquip(CItem* pItem);

public:
	// 사랑::인벤토리 출력 함수
	void RenderMyInventory();
	void	RenderInventory(ITEM_TYPE itType);
	
	// 사랑::구매 관련 함수
	bool CheckPurchasable(CItem* pItem);
	void PurchaseItem(CItem* pNewItem);
	
	// 사랑::판매 관련 함수
	void SellItem(ITEM_TYPE itType, int iSelectedIdx);


	// Getter & Setter
	int		GetItemMoney(ITEM_TYPE itType, int iSelectedIdx) const;
	int		GetLastOptionNum(ITEM_TYPE itType);
	int		GetCharacterMoney() const;
	void	SetCharacterMoney(int iPrice);

private:
	CQuestControl* m_tQControl; // 퀘스트 부분 추가
	CCharacter* m_pCharacter; // 전투에 사용할 캐릭터 추가
	
	// 사랑::인벤토리와 현재 장착중인 장비
	CInventory* m_pMyInventory;
	CItem* m_pCurrEquip[2];
	CMyRoom* m_pMyRoom;
};

