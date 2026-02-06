#include "pch.h"
#include "Define.h"
#include "CPlayer.h"
#include "CStartGame.h"
#include "CMainGame.h"
#include <ctime>
#include <cstdlib>

int main()
{
	 #ifdef _DEBUG
	 	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	 #endif

	srand((unsigned int)time(NULL));

	CPlayer* pPlayer = nullptr;

	CStartGame* pStart = new CStartGame();

	pStart->Initialize();
	pStart->Update();

	pPlayer = pStart->GetPlayer();

	SAFE_DELETE(pStart);

	if (!pPlayer)
		return 0;

	CMainGame* pMain = new CMainGame();

	pMain->Initialize();
	pMain->Set_Player(pPlayer);

	// 퀘스트 npc 추가
	// CQuestUtil 생성자 추가
	CNpc* pQuestNpc = new CQuestNpc;
	CQuestUtil* pQuestUtil = new CQuestUtil();


	// 연재 - 퀘스트 유틸, 플레이어 삽입
	static_cast<CQuestNpc*>(pQuestNpc)->Set_QuestUtil(pQuestUtil);
	static_cast<CQuestNpc*>(pQuestNpc)->Set_Player(pPlayer);
	pMain->Set_Npc(pQuestNpc);	// 퀘스트 npc 추가


	pMain->Update();
	SAFE_DELETE(pMain);
	SAFE_DELETE(pQuestNpc);


	return 0;
}
