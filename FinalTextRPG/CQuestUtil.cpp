#include "pch.h"
#include "CQuestUtil.h"
#include "CQuestControl.h"

const char* gSzName[]{"초급", "중급", "고급", "장비 구매", "보스"};
const char* gSzQuestName[]{"초급 퀘스트","중급 퀘스트" ,"고급 퀘스트" ,"장비 구매 퀘스트" ,"보스 퀘스트"};
const char* gSzLore[]
{
	"초급 사냥터에서 몬스터 1마리 토벌",
	"중급 사냥터에서 몬스터 1마리 토벌",
	"고급 사냥터에서 몬스터 1마리 토벌",
	"마을의 상점 NPC 한테서 임의의 장비 1개 구매",
	"보스 사냥터에서 몬스터 1마리 토벌"
};
CQuestUtil::CQuestUtil() :
	vecThanksEnd
	{
		"===============================================================",
		"\t처리해주셔서 감사합니다! 다음 의뢰도 잘 부탁드립니다!",
		"===============================================================",
		"1.퀘스트 완료   2.뒤로가기 : "
	},
	vecThanksProgressing
	{
		"===============================================================",
		"\t감사합니다, 모험가님! 그러면 잘 부탁드립니다!",
		"==============================================================="
	},
	vecHelpShop
	{
		"===============================================================",
		"\t보스를 쓰러뜨리기 전에 마을 상점에 들르셔서",
		"\t장비 하나 이상은 구매하고 장착까지 하시는게 어떨까요?",
		"===============================================================",
		"1. 수락하기   2. 거절하기 : "
	},
	vecThanksBoss
	{
		"===============================================================",
		"\t오! 보스를 물리치신건가요? 대단하네요!",
		"\t모험가님 덕분에 당분간 이 마을은 평화가 유지될 것 같습니다.",
		"\t여러모로 고맙습니다!",
		"===============================================================",
		"1.퀘스트 완료   2.뒤로가기 : "
	},
	vecTryBoss
	{
		"===============================================================",
		"\t드디어 보스입니다 모험가님!",
		"\t보스 사냥터에 가서 신나게 패주세요!",
		"===============================================================",
		"1. 수락하기   2. 거절하기 : "
	},
	vecMore
	{
		"==============================================",
		"\t더 필요하신 것이라도 있으신가요?",
		"==============================================",
		"1.없습니다. : "
	},
	vecRespond
	{
		"====================================",
		"넵, 그러면 기다리고 있겠습니다!",
		"===================================="
	},
	vecDisappointed
	{
		"===============================================================",
		"\t아쉽군요...마을에 덮쳐올 수 있으니 고민해주세요!",
		"==============================================================="
	}{}

void CQuestUtil::Conversation_About(CQuest* pQuest, CPlayer* pPlayer)
{
	if (!pQuest) return;

	CQuestControl* pQuestControl = pPlayer->GetQControl();
	int iBefore = pQuest->Get_Index() - 1;
	if (iBefore >= QI_SENIOR && !pQuestControl->GetQuest(iBefore)->IsRewarded())
	{
		cout << "클리어하지 않은 퀘스트가 존재합니다!" << endl;
		return;
	}
	int iInput(0);	// 번호 선택 변수


	if (pQuest->IsProgressing())
	{
		OutputTalk(vecMore);
		cin >> iInput;
		if (iInput == 1)
		{
			OutputTalk(vecRespond);
			return;
		}
	}

	if (pQuest->Get_Index() <= QI_ADVANCED)
	{

		if (pQuest->IsEnd())
		{
			Thanks(QS_END);
			cin >> iInput;
			if (!Reward(iInput, pQuest, pPlayer)) return;
			else pQuestControl->Set_CurrentQuest(QI_NONE);
		}
		else if (pQuest->IsBefore())
		{
			QUESTINDEX eIndex = pQuest->Get_Index();
			cout << "===============================================================" << endl;
			cout << "큰일이에요 모험가님! " << gSzName[eIndex] << " 사냥터에 마물이 득실거리는 중이에요!" << endl;
			cout << gSzName[eIndex] << "사냥터에 가서 1마리만 토벌해드리면... 안될까요 ?" << endl;
			cout << "===============================================================" << endl;
			cout << "1. 수락하기\t2. 거절하기" << endl;
			cin >> iInput;
			Reply_Request(iInput, pQuest, pQuestControl);
		}
	}
	else if (pQuest->Get_Index() == QI_SHOPPING)
	{
		if (pQuest->IsEnd())
		{
			OutputTalk(vecEndShopping);
			cin >> iInput;
			Reward(iInput, pQuest, pPlayer);
			pQuestControl->Set_CurrentQuest(QI_NONE);
		}
		else if (pQuest && pQuest->GetInfo().m_eStatus == QS_BEFORE)
		{
			OutputTalk(vecHelpShop);
			cin >> iInput;
			Reply_Request(iInput, pQuest, pQuestControl);
		}
	}
	else if (pQuest->Get_Index() == BOSS)
	{
		if (pQuest->IsEnd())
		{
			OutputTalk(vecThanksBoss);
			cin >> iInput;
			if (Reward(iInput, pQuest, pPlayer)) 
				pQuestControl->Set_CurrentQuest(QI_NONE);
			else return;
		}
		else if (pQuest->IsBefore())
		{
			OutputTalk(vecTryBoss);
			cin >> iInput;
			Reply_Request(iInput, pQuest, pQuestControl);
		}
	}
}

bool CQuestUtil::Reply_Request(int iInput, CQuest* pQuest, CQuestControl* pQuestControl)
{
	if (1 == iInput)
	{
		pQuestControl->Set_CurrentQuest(pQuest->Get_Index());
		pQuest->Set_Status(QS_PROGRESSING);
		Thanks(QS_PROGRESSING);
		return true;
	}
	else if (2 == iInput)
	{
		OutputTalk(vecDisappointed);
		return false;
	}
	return false;
}

bool CQuestUtil::Reward(int iInput, CQuest* pQuest,CPlayer* pPlayer)
{
	if (iInput == 1)
	{
		// 보상 처리
		pPlayer->Quest_Reward(pQuest->Get_Index());
		pQuest->Set_Status(QS_REWARDED);
		return true;
	}
	else if (iInput == 2)
	{
		return false;
	}
}

void CQuestUtil::Reply(int iInput, CQuest* pQuest)
{
	if (1 == iInput)
	{
		pQuest->Set_Status(QS_PROGRESSING);
		Thanks(QS_PROGRESSING);
		return;
	}
	else if (2 == iInput)
	{
		OutputTalk(vecDisappointed);
		return;
	}
}



void CQuestUtil::Thanks(QUESTSTATUS eStatus)
{
	if (eStatus == QS_PROGRESSING)OutputTalk(vecThanksProgressing);
	else if(eStatus == QS_END)OutputTalk(vecThanksEnd);
}


void CQuestUtil::OutputTalk(vector<const char*> vecChar)
{
	if (!vecChar.empty())
	{
		vector<const char*>::iterator iter;
		for (auto iter = vecChar.begin(); iter != vecChar.end(); ++iter)
		{
			cout << *iter << endl;
		}
	}

}

