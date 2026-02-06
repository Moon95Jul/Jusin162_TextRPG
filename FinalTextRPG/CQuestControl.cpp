#include "pch.h"
#include "CQuestControl.h"
//#include "CQuest.h"
#include "CStoreIn.h"
#include "CMonster.h"
#include "CQuestUtil.h"

extern const char* gSzName[];
extern const char* gSzQuestName[];
extern const char* gSzLore[];

CQuestControl::CQuestControl() : m_iSize(5), eCurrentIndex(QI_NONE)
{
	memset(m_pQuest, 0, sizeof(CQuest*) * m_iSize);
}


CQuestControl::~CQuestControl()
{
	Release();
}

void CQuestControl::Initialize()
{
	CReward tReward1(10000, *m_pStoreIn->GetPotion(HP_POTION)); // 임의로 보상 설정을 했음
	CReward tReward2(10000, *m_pStoreIn->GetPotion(AD_POTION)); // 임의로 보상 설정을 했음
	CReward tReward3(10000, *m_pStoreIn->GetPotion(DEF_POTION)); // 임의로 보상 설정을 했음
	CReward tReward4(10000, *m_pStoreIn->GetPotion(EXP_POTION)); // 임의로 보상 설정을 했음

	// 퀘스트 조건 구현
	int (*m_iOneArray)[QC_END] = new int[1][QC_END]{ {0,1} };	// 단일 조건
	int (*m_iSecondArray)[QC_END] = new int[2][QC_END]{ {0,1}, { 0,1 } };	// 복수개의 조건

	if (!m_pQuest) memset(m_pQuest, 0, sizeof(CQuest*)*m_iSize);
	m_pQuest[QI_SENIOR] = new CQuest(QI_SENIOR, QS_BEFORE,tReward1, m_iOneArray, 1);
	m_pQuest[QI_MEDIUM] = new CQuest(QI_MEDIUM, QS_BEFORE, tReward2, m_iOneArray, 1);
	m_pQuest[QI_ADVANCED] = new CQuest(QI_ADVANCED, QS_BEFORE, tReward3, m_iOneArray, 1);
	m_pQuest[QI_SHOPPING] = new CQuest(QI_SHOPPING, QS_BEFORE, tReward4, m_iSecondArray, 2);
	m_pQuest[QI_BOSS] = new CQuest(QI_BOSS, QS_BEFORE, tReward4, m_iOneArray, 1);

	SAFE_DELETE_ARRAY(m_iOneArray);
	SAFE_DELETE_ARRAY(m_iSecondArray);
}

void CQuestControl::Release()
{
	for (int i = 0; i < 5; ++i)
	{
		SAFE_DELETE(m_pQuest[i]);
	}
}


void CQuestControl::TriggerCount(int iLevel)
{
	if (eCurrentIndex != QI_SHOPPING
		&& eCurrentIndex == iLevel)
	{
		m_pQuest[eCurrentIndex]->Add_Count(1);
		if (m_pQuest[eCurrentIndex]->IsMax())
		{
			m_pQuest[eCurrentIndex]->Set_Status(QS_END);
			cout << gSzQuestName[eCurrentIndex] << " 를 완료하였습니다!" << endl;
		}
	}
}

void CQuestControl::TriggerCount(ITEM_TYPE eItemType)	// 매개변수는 임시 => 상점, 인벤, 아이템 보고나서 매개변수 타입 결정할듯
{
	if (eCurrentIndex == QI_SHOPPING)
	{
		m_pQuest[eCurrentIndex]->Add_Count(1, eItemType);
		if (m_pQuest[eCurrentIndex]->IsMax(eItemType))
		{
			m_pQuest[eCurrentIndex]->Add_Clear_Count(1);
		}
		else if (m_pQuest[eCurrentIndex]->CheckClear())
		{
			m_pQuest[eCurrentIndex]->Set_Status(QS_END);
			cout << gSzQuestName[eCurrentIndex] << " 를 완료하였습니다!" << endl;
		}
	}
}

bool CQuestControl::ProgressingQuest()
{
	if (eCurrentIndex != QI_NONE) return true;
	else return false;
}


void CQuestControl::RenderProgress() const
{

	if (m_pQuest[eCurrentIndex] && eCurrentIndex != QI_NONE)
	{
		cout << "============== 현재 진행 중인 퀘스트 ===============" << endl;
					m_pQuest[eCurrentIndex]->Render();
		cout << "===================================================" << endl;
	}
	else
	{
		cout << "현재 진행 중인 퀘스트가 존재하지 않습니다!" << endl;
	}
	system("pause");
}