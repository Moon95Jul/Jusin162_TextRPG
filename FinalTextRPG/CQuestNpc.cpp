#include "pch.h"
#include "CQuestNpc.h"
#include "CQuest.h"
#include "CQuestUtil.h"


extern const char* gSzName[];
extern const char* gSzQuestName[];
extern const char* gSzLore[];

CQuestNpc::CQuestNpc()
{
	m_pCopyPlayer = nullptr;
}

CQuestNpc::CQuestNpc(const char* pName, NPCTYPE eType = N_QUEST) : CNpc(pName, eType)
{
	m_pCopyPlayer = nullptr;
}

CQuestNpc::~CQuestNpc()
{
	Release();
}

void CQuestNpc::Release()
{
	SAFE_DELETE(m_pQuestUtil);
}

void CQuestNpc::Update()
{
	int iInput(0);
	CQuestControl* pQuestControl = m_pCopyPlayer->GetQControl();
	while (true)
	{
		system("cls");
		RenderMenu();
		cin >> iInput;
		if (iInput > QI_MAX) return;

		QUESTINDEX eIndex = static_cast<QUESTINDEX>(iInput - 1);
		m_pQuestUtil->Conversation_About(pQuestControl->GetQuest(eIndex), m_pCopyPlayer);
		system("pause");
	}
}

void CQuestNpc::RenderMenu() const
{
	cout << "==================== 퀘스트 목록 ======================" << endl;
	for (int i = 0; i < QI_MAX; ++i)
	{
		if (i > 0 && i % 3 == 0) cout << endl;
		cout << i + 1 << ". " << gSzQuestName[i] << "   ";
	}
	cout << QI_MAX + 1 << ". 뒤로가기 : ";
}
