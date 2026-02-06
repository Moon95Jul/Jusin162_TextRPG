#include "pch.h"
#include "CScene.h"
#include "CStartGame.h"
#include "CMainGame.h"

CScene::CScene() : m_pTempPlayer(nullptr), m_pCurrentScene(nullptr)
{
}

CScene::~CScene()
{
	Release();
}

void CScene::Initialize()
{
	m_pCurrentScene = new CStartGame;
	m_pCurrentScene->Initialize();
}

void CScene::Update()
{
	if (!m_pCurrentScene)
		return;

	m_pCurrentScene->Update();

	if (!m_pTempPlayer)
		m_pTempPlayer = m_pCurrentScene->Get_Player();


	SAFE_DELETE(m_pCurrentScene);

	m_pCurrentScene = new CMainGame;

	// Initialize 두번 호출중?
	// CurrentScene 갈아끼우는 방식은 혼동 위험. 둘이 분리.

	// CStartGame 과 CMainGame만 남기고 클래스는 메인함수 통해 전달.
	m_pCurrentScene->Initialize();

	static_cast<CMainGame*>(m_pCurrentScene)->Set_Player(m_pTempPlayer);

	m_pCurrentScene->Update();


}

void CScene::Release()
{
	SAFE_DELETE(m_pCurrentScene);
}
