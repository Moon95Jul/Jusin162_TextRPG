#include "pch.h"

#include "CStartGame.h"

CStartGame::CStartGame() : m_pPlayer(nullptr)
{
}

CStartGame::~CStartGame()
{
    Release();
}

void CStartGame::Initialize()
{
    if (!m_pPlayer)
    {
        m_pPlayer = new CPlayer;
        m_pPlayer->Initialize();
    }
}

void CStartGame::Update()
{
    PrintTitle();

    int iSelect(0);
    bool isSaveFileExist;
    cout << "1. 새 게임 2. 게임 불러오기 3. 종료" << endl;
    cin >> iSelect;

    switch (iSelect)
    {
    case 1:
        m_pPlayer->NewPlayer();
        break;
    case 2:
        isSaveFileExist = m_pPlayer->Load_Data();
        if (!isSaveFileExist)
        {
            SAFE_DELETE(m_pPlayer);
            return;
        }
        break;
    case 3:
        SAFE_DELETE(m_pPlayer);
        return;
        break;
    default:
        break;
    }


}

void CStartGame::Release()
{
    m_pPlayer = nullptr;
}

void CStartGame::PrintTitle()
{
    const char* title[] = {
        "  =======  =======  ==   ==  =======      ==      =======    =======  ",
        "    ===    ===       == ==     ===       ===     ==         ==     == ",
        "    ===    =======    ===      ===        ==     =======         ===  ",
        "    ===    ===       == ==     ===        ==     ==    ==      ===    ",
        "    ===    =======  ==   ==    ===      ======    =======    =======  ",
        "",
        "  -----------------------[ SYSTEM ONLINE ]--------------------------  "
    };

    for (int i = 0; i < 7; i++) {
        cout << "\t" << title[i] << endl;
        Sleep(150);
    }
}
