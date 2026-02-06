#pragma once

#include "CPlayer.h"
#include "CQuest.h"
#include <vector>

class CQuestUtil
{

public:
	CQuestUtil();
	~CQuestUtil() {};
public:
	void Thanks(QUESTSTATUS eStatus);
	void Reply(int iInput, CQuest* pQuest);
	bool Reward(int iInput, CQuest* pQuest, CPlayer* pPlayer);
	void Conversation_About(CQuest* ppQuest, CPlayer* pPlayer);
	bool Reply_Request(int iInput, CQuest* pQuest, CQuestControl* pQuestControl);

public:
	void OutputTalk(vector<const char*> vecChar);

private:
	const vector<const char*> vecThanksEnd;
	const vector<const char*> vecThanksProgressing;
	const vector<const char*> vecEndShopping;
	//vector<const char*> vecHelp;
	const vector<const char*> vecHelpShop;
	const vector<const char*> vecThanksBoss;
	const vector<const char*> vecTryBoss;
	const vector<const char*> vecMore;
	const vector<const char*> vecRespond;
	const vector<const char*> vecDisappointed;
};