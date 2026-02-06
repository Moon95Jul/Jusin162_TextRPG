#include "pch.h"

#include "CVillage.h"


CVillage::CVillage() : CMap(MAP_SIZE)
{

	// 2. 상단/하단 벽 (가로줄)
	for (int j = 0; j < MAP_SIZE; ++j)
	{
		m_iArray[0][j] = 1;
		m_iArray[MAP_SIZE - 1][j] = 1;

	}

	// 3. 좌측/우측 벽 (세로줄)
	for (int i = 0; i < MAP_SIZE; ++i)
	{
		m_iArray[i][0] = 1;
		m_iArray[i][MAP_SIZE - 1] = 1;
	}

	for (int i = 1; i < MAP_SIZE - 1; ++i) {
		for (int j = 1; j < MAP_SIZE - 1; ++j) {
			int random = rand() % 100;
			if (random < 10) m_iArray[i][j] = 8;      // 10% 확률로 꽃(*)
			else if (random < 20) m_iArray[i][j] = 6; // 10% 확률로 자갈(o)
		}
	}

	m_iArray[5][8] = 3; // 사냥터
	m_iArray[5][1] = 2; // 상점
	m_iArray[7][4] = 21; // 퀘스트 NPC
}

void CVillage::SimbolScript()
{
	cout << "--------------------------" << endl;
	cout << "P : 플레이어" << endl;
	cout << "S : 상점" << endl;
	cout << "F : 사냥터" << endl;
	cout << "N : NPC" << endl;
	cout << "--------------------------" << endl;
	PlayerCommand();
}

