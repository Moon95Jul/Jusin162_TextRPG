#pragma once

#include "Define.h"
#include "CNpc.h"
#include "CPlayer.h"
#include "CQuestControl.h"
#include "CQuestUtil.h"

class CQuestNpc : public CNpc
{
public:
	CQuestNpc();
	CQuestNpc(const char* szName, NPCTYPE eType);
	virtual ~CQuestNpc();


public:
	virtual void RenderMenu() const;

public:
	virtual void Initialize() {};
	virtual void Update();
	virtual void Release();
	void Set_Player(CPlayer* pPlayer) { m_pCopyPlayer = pPlayer; }
	void Set_QuestUtil(CQuestUtil* pUtil) { m_pQuestUtil = pUtil; }
	bool Condition(QUESTINDEX eIndex)
	{	
		return m_pCopyPlayer->GetQControl()->GetQuest(eIndex)->IsRewarded();
	}


private:
	CPlayer* m_pCopyPlayer;
	CQuestUtil* m_pQuestUtil;
};