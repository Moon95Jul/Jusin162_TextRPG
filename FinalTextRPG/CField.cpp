#include "pch.h"

#include "CField.h"

CField::CField() : CMap(MAP_SIZE)
{

	// 2. 상단/하단 벽 (가로줄)
	for (int j = 0; j < MAP_SIZE; ++j)
	{
		m_iArray[0][j] = 1;
		m_iArray[MAP_SIZE - 1][j] = TILE_WALL;

	}

	// 3. 좌측/우측 벽 (세로줄)
	for (int i = 0; i < MAP_SIZE; ++i)
	{
		m_iArray[i][0] = 1;
		m_iArray[i][MAP_SIZE - 1] = TILE_WALL;
	}

	for (int i = 1; i < MAP_SIZE - 1; ++i) {
		for (int j = 1; j < MAP_SIZE - 1; ++j) {
			int random = rand() % 100;
			if (random < 25) m_iArray[i][j] = TILE_GRASS; // 풀숲
		}
	}

	m_iArray[1][4] = 4; // 출구
;
}

CField::CField(Field_Level eLevel) : CMap(MAP_SIZE), m_eLevel(eLevel)
{
	// 2. 상단/하단 벽 (가로줄)
	for (int j = 0; j < MAP_SIZE; ++j)
	{
		m_iArray[0][j] = TILE_WALL;
		m_iArray[MAP_SIZE - 1][j] = TILE_WALL;

	}

	// 3. 좌측/우측 벽 (세로줄)
	for (int i = 0; i < MAP_SIZE; ++i)
	{
		m_iArray[i][0] = TILE_WALL;
		m_iArray[i][MAP_SIZE - 1] = TILE_WALL;
	}

	switch (eLevel)
	{
	case Field_Easy:
		for (int i = 1; i < MAP_SIZE - 1; ++i) {
			for (int j = 1; j < MAP_SIZE - 1; ++j) {
				int random = rand() % 100;
				if (random < 25) m_iArray[i][j] = TILE_GRASS_EASY; // 풀숲
				else if (random < 15) m_iArray[i][j] = TILE_FLOWER; // 꽃
			}
		}
		break;
	case Field_Normal:
		for (int i = 1; i < MAP_SIZE - 1; ++i) {
			for (int j = 1; j < MAP_SIZE - 1; ++j) {
				int random = rand() % 100;
				if (random < 25) m_iArray[i][j] = TILE_GRASS_NORMAL; // 풀숲
			}
		}
		break;
	case Field_Hard:
		for (int i = 1; i < MAP_SIZE - 1; ++i) {
			for (int j = 1; j < MAP_SIZE - 1; ++j) {
				int random = rand() % 100;
				if (random < 25) m_iArray[i][j] = TILE_GRASS_HARD; // 풀숲
			}
		}
		break;
	default:
		break;
	}



	m_iArray[1][4] = TILE_EXIT; // 출구
}

void CField::Set_Player(CPlayer* pPlayer)
{
	m_pPlayer = pPlayer;

	m_pBattle = new CBattle();
	m_pBattle->SetPlayer(m_pPlayer);

}

void CField::SimbolScript()
{
	cout << "--------------------------" << endl;
	cout << "P : 플레이어" << endl;
	cout << "W : 수풀(몬스터 등장 가능)" << endl;
	cout << "E : 나가기" << endl;
	cout << "--------------------------" << endl;
	PlayerCommand();
}
