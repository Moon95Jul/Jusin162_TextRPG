#pragma once

#include "pch.h"
#include "Define.h"

class CStartGame;
class CPlayer;
class CMainGame;

class CScene
{
public:
	CScene();
	virtual ~CScene();

public:
	virtual void Initialize();
	virtual void Update();
	virtual void Release();

public:
	virtual class CPlayer* Get_Player() { return nullptr; }

protected:
	CPlayer* m_pTempPlayer;
	CScene* m_pCurrentScene;
};

