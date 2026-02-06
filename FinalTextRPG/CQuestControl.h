#pragma once

#include "Define.h"
#include "CMonster.h"
#include "CQuest.h"

class CStore;
class CStoreIn;
class CQuestControl
{

public:
	CQuestControl();
	~CQuestControl();

public:
	void Initialize();
	void Release();
public:
	bool ProgressingQuest();

	void TriggerCount(int iLevel);
	void TriggerCount(ITEM_TYPE eItemType);

	void Set_StoreIn(CStoreIn* pCStoreIn) { m_pStoreIn = pCStoreIn; }
	void Set_CurrentQuest(QUESTINDEX eIndex) { eCurrentIndex = eIndex; }
	void Set_Status(QUESTINDEX eIndex, QUESTSTATUS eStatus) { m_pQuest[eIndex]->Set_Status(eStatus); }
	void RenderProgress() const;

public:
	CQuest* GetQuest(int iQuestIdx) const { return m_pQuest[iQuestIdx]; }
	QUESTINDEX Get_CurrentQuest() const { return eCurrentIndex; }


private:
	int m_iSize;
	CQuest* m_pQuest[QI_MAX];
	QUESTINDEX eCurrentIndex;

private:
	CStoreIn* m_pStoreIn;
};
