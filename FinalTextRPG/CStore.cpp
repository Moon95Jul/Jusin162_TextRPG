#include "pch.h"

#include "CStore.h"

CStore::CStore() : CMap(STORE_MAP_SIZE)
{
	m_playerX = STORE_MAP_SIZE / 2;
	m_playerY = STORE_MAP_SIZE - 2;

	// 2. 상단/하단 벽 (가로줄)
	for (int j = 0; j < STORE_MAP_SIZE; ++j)
	{
		m_iArray[0][j] = 1;
		m_iArray[STORE_MAP_SIZE - 1][j] = 1;

	}

	// 3. 좌측/우측 벽 (세로줄)
	for (int i = 0; i < STORE_MAP_SIZE; ++i)
	{
		m_iArray[i][0] = 1;
		m_iArray[i][STORE_MAP_SIZE - 1] = 1;
	}

	m_iArray[1][1] = 22; // 무기 상인
	m_iArray[1][2] = 23; // 방어구 상인
	m_iArray[1][3] = 24; // 포션 상인
	m_iArray[1][4] = 25; // 고물상
	m_iArray[STORE_MAP_SIZE - 2][STORE_MAP_SIZE / 2] = 4; // 출구
}

CStore::~CStore()
{
	SAFE_DELETE(m_pStoreIn);
}

void CStore::Initialize()
{
	m_pStoreIn = new CStoreIn;
	m_pStoreIn->Initialize();
	m_pPlayer->GetQControl()->Set_StoreIn(m_pStoreIn);	// 연재 - 보상용으로 아이템을 끌어올려고 구현해놓음
	m_pPlayer->GetQControl()->Initialize();
}

void CStore::SimbolScript()
{
	cout << "--------------------------" << endl;
	cout << "P : 플레이어" << endl;
	cout << "W : 무기 상점" << endl;
	cout << "A : 방어구 상점" << endl;
	cout << "D : 포션 상점" << endl;
	cout << "J : 고물상" << endl;
	cout << "E : 나가기" << endl;
	cout << "--------------------------" << endl;
	PlayerCommand();
}
