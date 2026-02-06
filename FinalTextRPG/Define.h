#pragma once

#include "pch.h"
#include <string>


// 메모리 해제 매크로 및 함수 템플릿
#define		SAFE_DELETE(p) if(p) { delete p; p = nullptr; }
#define		SAFE_DELETE_ARRAY(p) if(p) {delete[] p; p = nullptr; }

// 사랑::포인터 배열 해제 템플릿
template <typename T, typename U>
void Safe_Delete_PArr(T p, U size)
{
	if (p)
	{
		for (int i = 0; i < size; ++i)
		{
			delete p[i];
			p[i] = nullptr;
		}
	}
}

template <typename T, typename U>
void Safe_Delete_P2DArr(T p, U row, U col)
{
	if (p)
	{
		for (int i = 0; i < row; ++i)
		{
			for (int j = 0; j < col; j++)
			{
				delete p[i][j];
				p[i][j] = nullptr;
			}
		}
	}
}

enum Map_Selection { Stay_here, Go_Village, Go_Hunt, Go_Store, Exit_game = 99 };
enum Field_Level { Field_Easy, Field_Normal, Field_Hard, Field_End };
enum TILE_TYPE {
	TILE_FLOOR = 0, TILE_WALL = 1, TILE_STORE = 2, TILE_FIELD = 3, TILE_EXIT = 4, TILE_GRASS = 5, TILE_PABBLE = 6, TILE_FOUNTAIN = 7, TILE_FLOWER = 8,
	TILE_NPC_QUEST = 21, TILE_NPC_WEAPON = 22, TILE_NPC_ARMOUR = 23, TILE_NPC_POTION = 24, TILE_NPC_JUNKSHOP = 25,
	TILE_GRASS_EASY = 51, TILE_GRASS_NORMAL = 52, TILE_GRASS_HARD = 53,
	TILE_BOSS = 54
};

#ifdef _DEBUG
// 메모리 누수 체크를 위한 헤더 및 매크로
#define _CRTDBG_MAP_ALLOC
#include <stdlib.h>
#include <crtdbg.h>

// new 키워드를 재정의하여 파일명과 줄 번호를 기록합니다.
#ifndef DEBUG_NEW
#define DEBUG_NEW new(_NORMAL_BLOCK, __FILE__, __LINE__)
#define new DEBUG_NEW
#endif
#endif

// 사랑::잘못 입력 시 출력문 매크로
#define WRONGINPUT() { cout << "잘못 입력하셨습니다. 다시 시도하세요." << endl; system("pause"); }

typedef struct tagInfo
{
	char szName[32];
	int  iHp;
	int  iAttack;

	int iMoney; // 박연재 - 돈 멤버 변수 추가
	// 연재 - 생성자 추가
	tagInfo()
	{
		memset(this, 0, sizeof(tagInfo));
	}

	tagInfo(const char* pName, int _iHp, int _iAttack, int _iMoney)
	{
		strcpy_s(szName, sizeof(szName), pName);
		iHp = _iHp;
		iAttack = _iAttack;
		iMoney = _iMoney;
	}

}INFO;

// 아인:: 캐릭터 정보
typedef struct tagStat
{
	char szName[32];
	int iJob;
	int iLevel;
	int iExp;
	int iMaxHp;
	int iCurHp;
	int iAtk;
	int iDef;
	int iMoney;

	tagStat()
	{
		memset(this, 0, sizeof(tagStat));
	}

}STAT;

enum JOB{WARRIOR = 1, MAGE, THIEF};

// 사랑::아이템 정보
typedef struct tagItemInfo {
	char szName[32];
	int iAttribute, iPrice, iNum, iSpecType;

	tagItemInfo()
	{
		strcpy_s(szName, sizeof(szName), "");
		iAttribute = iPrice = iNum = iSpecType = 0;
	}

}ITEMINFO;

// 사랑::아이템 종류 열거체
enum ITEM_TYPE { WEAPON, ARMOR, POTION, SPOIL, IT_END };

// 사랑::아이템 specificType 열거체
enum EQ_CLASS { COMMON, RARE, EPIC, GR_END };
enum POTION_TYPE { HP_POTION, AD_POTION, DEF_POTION, EXP_POTION, PT_END };
enum SPOIL_TYPE { COPPER, SILVER, GOLD, PLATINUM, DIAMOND, SP_END };

// 사랑::인벤토리 총 maxinum num
static const int MAX_NUM = 10;	


// 퀘스트 역할 추가
//enum ITEMTYPE { IT_WEAPON, IT_ARMOR, IT_END };
//enum ITEMCLASS { NORMAL, RARE, EPIC, IC_END };
enum QUESTINDEX // NAME을 INDEX로 변경 
{
	QI_NONE = -1,
	QI_SENIOR,
	QI_MEDIUM,
	QI_ADVANCED,
	QI_SHOPPING,
	QI_BOSS,
	QI_MAX
};
enum QUESTSTATUS
{
	QS_BEFORE,
	QS_PROGRESSING,
	QS_END,
	QS_REWARDED
};
enum NPCTYPE
{
	N_QUEST
};
enum MONSTERTYPE
{
	NONE,
	SENIOR,
	MEDIUM,
	ADVANCED,
	BOSS
};
enum QUESTCOUNT
{
	QC_CNT,
	QC_MAX,
	QC_END
};
typedef struct tagQuestInfo
{
	int iMax;
	int iClear;
	int (*iArray)[2];	// 현재 목표의 수치 및 최대값
	QUESTSTATUS m_eStatus;	// 현재 퀘스트 상태

	tagQuestInfo()	// 초기화
	{
		memset(this, 0, sizeof(tagQuestInfo));
		iArray = nullptr;
	}

	tagQuestInfo(int _iMax, int (*iArray)[QC_END], QUESTSTATUS eStatus)
	{
		memset(this, 0, sizeof(tagQuestInfo));
		this->iClear = 0;
		this->iMax = _iMax;
		this->iArray = new int[iMax][QC_END];
		for (int i = 0; i < iMax; ++i)
		{
			this->iArray[i][QC_CNT] = 0;
			this->iArray[i][QC_MAX] = iArray[i][QC_MAX];
		}

		m_eStatus = eStatus;
	}
}QUESTINFO;
