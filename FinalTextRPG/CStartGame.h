#pragma once

#include "pch.h"
#include "Define.h"
#include "CScene.h"
#include <Windows.h>
#include "CPlayer.h"

class CStartGame : public CScene
{
public:
	CStartGame();
	~CStartGame();

public:
	void Initialize();
	void Update();
	void Release();

public:
	void PrintTitle();
	CPlayer* GetPlayer() { return m_pPlayer; }

private:
	CPlayer* m_pPlayer;
};