#pragma once

#include "pch.h"
#include "Define.h"
#include "CPlayer.h"

#include "CQuestNpc.h" // 퀘스트 npc 헤더 파일 추가
#include "CBattle.h" // 전투 헤더파일 추가
#include "CStoreIn.h" // 상점 헤더파일 추가

#define MAP_SIZE 10
class CMap
{
public:
	CMap(int size);
	virtual ~CMap() {};
public:
	virtual void DrawMap();
	virtual void SimbolScript() = 0;
	virtual int Update();
	virtual void Render();
	virtual void Set_Player(CPlayer* pPlayer) { m_pPlayer = pPlayer; }
	virtual void PlayerCommand();

	virtual void Set_QuestNpc(CNpc* pQuestNpc) { m_pQuestNpc = pQuestNpc; }

public:
	bool CanMove(int x, int y);
	void EngageMonster(int difficulty);
	int CheckTile();

protected:
	int m_iArray[MAP_SIZE][MAP_SIZE];
	int m_iWidth, m_iHeight;
	int m_playerX, m_playerY;
	int m_iFootSteps = 0;

	CPlayer* m_pPlayer;

	CBattle* m_pBattle; // 전투클래스 포인터 멤버변수 추가
	
	CStoreIn* m_pStoreIn; // 사랑::상점 클래스 포인터 멤버 변수 추가

private:
	CNpc* m_pQuestNpc;	// 퀘스트 npc 멤버변수 추가

};

