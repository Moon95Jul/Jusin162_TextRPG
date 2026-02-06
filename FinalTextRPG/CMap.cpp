#include "pch.h"

#include "CMap.h"

extern bool stopGame;
extern bool isBossReady;

CMap::CMap(int size) : m_iWidth(size), m_iHeight(size), m_playerX(4), m_playerY(1), m_pPlayer(nullptr), m_pQuestNpc(nullptr), m_pBattle(nullptr), m_pStoreIn(nullptr)
{
	for (int i = 0; i < 10; ++i)
		for (int j = 0; j < 10; ++j)
			m_iArray[i][j] = 0;
}

void CMap::DrawMap()
{
	for (int i = 0; i < m_iWidth; ++i) {
		for (int j = 0; j < m_iHeight; ++j) {
			if (i == m_playerY && j == m_playerX) {
				cout << "P "; // 플레이어 출력
			}
			else {
				switch (m_iArray[i][j]) {
				case TILE_FLOOR: cout << ". "; break; // 평지
				case TILE_WALL: cout << "# "; break; // 벽
				case TILE_STORE: cout << "S "; break; // 상점
				case TILE_FIELD: cout << "F "; break; // 사냥터
				case TILE_EXIT: cout << "E "; break; // 출구
				case TILE_GRASS: cout << "w "; break; // 수풀
				case TILE_PABBLE: cout << ", "; break; // 자갈
				case TILE_FOUNTAIN: cout << "~ "; break; // 분수
				case TILE_FLOWER: cout << "* "; break; // 꽃
				case TILE_NPC_QUEST: cout << "Q "; break; // 퀘스트NPC - 연재
				case TILE_NPC_WEAPON: cout << "W "; break; // 무기상인
				case TILE_NPC_ARMOUR: cout << "A "; break; //방어구 상인
				case TILE_NPC_POTION: cout << "D "; break;  // 포션 상인
				case TILE_NPC_JUNKSHOP: cout << "J "; break; // 고물상 상인
				case TILE_GRASS_EASY: cout << "w "; break; // 초급사냥터 수풀(몬스터 등장)
				case TILE_GRASS_NORMAL: cout << "w "; break; // 중급사냥터 수풀(몬스터 등장)
				case TILE_GRASS_HARD: cout << "w "; break; // 상급 사냥터 수풀(몬스터 등장)
				case TILE_BOSS:cout << "B "; break; // 마왕전 입구
				default: cout << ". "; break;
				}
			}

		}
		cout << "\n";
	}
}


int CMap::Update()
{
	int iInt(0);
	cin >> iInt;

	switch (iInt)
	{
	case 1:
	{
		int nextMoveY = m_playerY - 1;
		if (CanMove(m_playerX, nextMoveY))
		{
			m_playerY = nextMoveY;
		}
		else
		{
			cout << "그쪽으로는 움직이실 수 없습니다!" << endl;
			system("pause");
		}
	}
	break;
	case 2:
	{
		int nextMoveY = m_playerY + 1;
		if (CanMove(m_playerX, nextMoveY))
		{
			m_playerY = nextMoveY;
		}
		else
		{
			cout << "그쪽으로는 움직이실 수 없습니다!" << endl;
			system("pause");
		}
	}
	break;
	case 3:
	{
		int nextMoveX = m_playerX - 1;
		if (CanMove(nextMoveX, m_playerY))
		{
			m_playerX = nextMoveX;
		}
		else
		{
			cout << "그쪽으로는 움직이실 수 없습니다!" << endl;
			system("pause");
		}
	}
	break;
	case 4:
	{
		int nextMoveX = m_playerX + 1;
		if (CanMove(nextMoveX, m_playerY))
		{
			m_playerX = nextMoveX;
		}
		else
		{
			cout << "그쪽으로는 움직이실 수 없습니다!" << endl;
			system("pause");
		}
	}
	break;
	case 5:
		// 인벤토리 호출
		m_pPlayer->EnterMyRoom(); // 특정 위치 위에서 인벤토리를 켰다가 끄면, 해당 위치의 메뉴 출력하게 됨
		break;
	case 6:
		m_pPlayer->Save_Data();
		break;
	case 7:
		m_pPlayer->GetQControl()->RenderProgress();
		break;
	case 8:
		return Exit_game;
		break;
	}

	return CheckTile();
}

void CMap::Render()
{
	if (isBossReady)
	{
		m_iArray[8][5] = TILE_BOSS; // 보스전
	}

	system("cls");
	if (m_pPlayer)
		m_pPlayer->Render();

	DrawMap();
	SimbolScript();
}

void CMap::PlayerCommand()
{
	cout << "1. 위로 이동, 2. 아래로 이동, 3. 왼쪽으로 이동, 4. 오른쪽으로 이동\n5. 인벤토리 불러오기, 6. 플레이어 저장, 7. 퀘스트 현황, 8. 종료" << endl;
}

bool CMap::CanMove(int x, int y)
{
	return (x >= 0 && x < m_iWidth && y >= 0 && y < m_iHeight && m_iArray[y][x] != 1);
}

void CMap::EngageMonster(int difficulty)
{
	m_iFootSteps++;
	if (m_iFootSteps >= 3)
	{
		if (rand() % 100 < 20)
		{
			m_iFootSteps = 0;
			// 몬스터 조우 로직
			if(difficulty == 1)
				cout << "초급 몬스터와 조우 했습니다!" << endl;
			else if(difficulty == 2)
				cout << "중급 몬스터와 조우 했습니다!" << endl;
			else
				cout << "상급 몬스터와 조우 했습니다!" << endl;
			system("pause");
			m_pBattle->SetPlayer(m_pPlayer);
			if (m_pBattle->Initialize(difficulty)) {
				m_pBattle->Update();
			}

		}
	}
}

int CMap::CheckTile()
{
	int currentTile = m_iArray[m_playerY][m_playerX];

	switch (currentTile)
	{
	case TILE_STORE:
		// 상점
		return Go_Store;
		break;
	case TILE_FIELD:
		//사냥터
		return Go_Hunt;
		break;
	case TILE_EXIT:
		//출구
		return Go_Village;
		break;
	case TILE_NPC_QUEST:
		// 퀘스트 NPC
		if (m_pQuestNpc) m_pQuestNpc->Update();
		break;
	case TILE_NPC_WEAPON:
		// 무기상인
		m_pStoreIn->SetPlayer(m_pPlayer);
		m_pStoreIn->EnterShop(WEAPON);
		break;
	case TILE_NPC_ARMOUR:
		// 방어구상인
		m_pStoreIn->SetPlayer(m_pPlayer);
		m_pStoreIn->EnterShop(ARMOR);
		break;
	case TILE_NPC_POTION:
		m_pStoreIn->SetPlayer(m_pPlayer);
		m_pStoreIn->EnterShop(POTION);
		break;
	case TILE_NPC_JUNKSHOP:
		m_pStoreIn->SetPlayer(m_pPlayer);
		m_pStoreIn->EnterShop(SPOIL);
		break;
	case TILE_GRASS_EASY:
		// 초급 사냥터
		EngageMonster(1);
		break;
	case TILE_GRASS_NORMAL:
		// 중급 사냥터
		EngageMonster(2);
		break;
	case TILE_GRASS_HARD:
		// 상급 사냥터
		EngageMonster(3);
	case TILE_BOSS:
		// 마왕
		cout << "마왕전에 진입합니다!" << endl;
		system("pause");
		m_pBattle->SetPlayer(m_pPlayer);
		if (m_pBattle->Initialize(4)) {
			m_pBattle->Update();
		}
		break;
	default:
		break;
	}

	return Stay_here;
}
