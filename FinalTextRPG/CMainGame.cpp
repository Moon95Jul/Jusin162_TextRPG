#include "pch.h"
#include "CMainGame.h"

bool stopGame = false;
bool isBossReady = false;

CMainGame::CMainGame() : m_pCopyPlayer(nullptr), m_pCurrentMap(nullptr), m_pVillage(nullptr), m_pField(nullptr), m_pStore(nullptr)
{
	m_pQuestNpc = nullptr;	// 퀘스트 npc 초기화
}

CMainGame::~CMainGame()
{
	Release();
}

void CMainGame::Initialize()
{
	m_pVillage = new CVillage();
	for (int i = 0; i < Field_End; ++i)
	{
		CField* pField = new CField((Field_Level)i);
		m_vecFields.push_back(pField);
	}
	m_pStore = new CStore();
	//static_cast<CStore*>(m_pStore)->Initialize();
	m_pCurrentMap = m_pVillage;
}

void CMainGame::Update()
{
	int iFieldSelect;

	while (!stopGame)
	{
		system("cls");
		m_pCurrentMap->Render();
		int result = m_pCurrentMap->Update();

		switch (result)
		{
		case Go_Village:
			m_pCurrentMap = m_pVillage;
			break;
		case Go_Hunt:
			cout << " 어떤 사냥터로 가시겠습니까?" << endl;
			cout << "1. 초급사냥터, 2. 중급 사냥터, 3. 상급 사냥터" << endl;
			cin >> iFieldSelect;
			switch (iFieldSelect)
			{
			case Field_Easy + 1:
				m_pCurrentMap = m_vecFields[Field_Easy];
				break;
			case Field_Normal + 1:
				m_pCurrentMap = m_vecFields[Field_Normal];
				break;
			case Field_Hard + 1:
				m_pCurrentMap = m_vecFields[Field_Hard];
				break;
			default:
				cout << "1부터 3 사이의 숫자를 선택하셔야 합니다." << endl;
				system("pause");
				break;
			}
			break;
		case Go_Store:
			m_pCurrentMap = m_pStore;
			break;
		case Exit_game:
			stopGame = true;
			break;
		case Stay_here:
			break;
		default:
			break;
		}
	}
}

void CMainGame::Release()
{
	SAFE_DELETE(m_pVillage);
	SAFE_DELETE(m_pStore);
	SAFE_DELETE(m_pCopyPlayer);

	for (vector<CField*>::iterator iter = m_vecFields.begin();
		iter != m_vecFields.end();
		++iter)
	{
		delete(*iter);
	}

	m_vecFields.clear();
}


void CMainGame::Set_Player(CPlayer* pPlayer)
{
	if (!pPlayer)
		return;

	m_pCopyPlayer = pPlayer;

	if (m_pVillage) m_pVillage->Set_Player(pPlayer);
	if (m_pStore) m_pStore->Set_Player(pPlayer);
	static_cast<CStore*>(m_pStore)->Initialize();
	for (vector<CField*>::iterator iter = m_vecFields.begin();
		iter != m_vecFields.end();
		++iter)
	{
		(*iter)->Set_Player(pPlayer);
	}
}

void CMainGame::Set_Npc(CNpc* pNpc)
{
	if (!pNpc)
		return;
	m_pQuestNpc = pNpc;
	if (m_pVillage) m_pVillage->Set_QuestNpc(m_pQuestNpc);
}
