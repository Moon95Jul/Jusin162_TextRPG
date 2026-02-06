#pragma once
#include "Define.h"
//
#include "CMyRoom.h"

class CSkill;
class CItem;

class CCharacter
{
private:
	friend class CMyRoom;

public:
	CCharacter();
	virtual ~CCharacter();

	virtual void RenderStat();
	virtual void RenderPrev(int _iskill) {};

	void CalcTurn();

	STAT* GetStat();
	int GetAtk();
	int GetDef();
	int GetHp();
	int GetMaxHp(); // 사랑::포션 사용 가능 판단위해 추가
	int GetMoney();

	void SetDamage(int ivalue);
	void SetProtect(int ivalue);
	void SetHeal(int ivalue);
	void SetMoney(int ivalue);
	void SetHp(int ivalue);

	// 사랑::전투 시 일시적 값 말고, 영구 값 설정하기 위한 Setter(포션 사용)
	void SetStatByPotion(int iPotionSpecType, int iAttribute);
	// 사랑::장착중인 아이템 정보 복사
	void SetCurrEquipInfo(ITEM_TYPE itType, CItem item);

	void LevelUp(int ivalue);
	void Respawn();

	void UseSkill(int iskill, CCharacter* target);
	//void UseItem(ITEM item);

protected:
	STAT m_stat;

	CSkill* m_pAttack;
	CSkill* m_pDefense;
	CSkill* m_pSpecial;

	ITEMINFO* m_pWeaponInfo;
	ITEMINFO* m_pArmorInfo;


	int iDamage;
	int iProtect;
	int iHeal;

};