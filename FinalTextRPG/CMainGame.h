#pragma once

#include "pch.h"
#include "Define.h"
#include <Windows.h>
#include "CPlayer.h"
#include "CMap.h"
#include "CVillage.h"
#include "CStore.h"
#include "CField.h"
#include <vector>
#include "CScene.h"

class CMainGame : public CScene
{
public:
	CMainGame();
	~CMainGame();

public:
	void Initialize();
	void Update();
	void Release();

public:
	void Set_Player(CPlayer* pPlayer);
	void Set_Npc(CNpc* pNpc);	// npc setter

private:
	CPlayer* m_pCopyPlayer;
	CMap* m_pVillage;
	CMap* m_pField;
	CMap* m_pStore;
	CMap* m_pCurrentMap;
	vector<CField*> m_vecFields;


	CNpc* m_pQuestNpc;	// Äù½ºÆ® npc ¸â¹öº¯¼ö Ãß°¡
};

