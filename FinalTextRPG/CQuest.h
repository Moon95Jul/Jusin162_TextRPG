#pragma once
#include "Define.h"
#include "CReward.h"

class CQuest
{

public:
	CQuest();
	//CQuest(const CQuest& rhs);
	CQuest(QUESTINDEX eIndex, QUESTSTATUS eStatus, CReward tReward, int (*iArray)[QC_END],int iSize);
	~CQuest();

public:
	void Add_Count(int iCnt) { m_tInfo.iArray[0][QC_CNT] += iCnt; }
	void Add_Count(int iCnt, int iCategory) { m_tInfo.iArray[iCategory][QC_CNT] += iCnt; }
	void Add_Clear_Count(int iCnt) { m_tInfo.iClear += iCnt; }

	void Set_CurrentQuest(QUESTINDEX eIndex) { m_eIndex = eIndex; }
	void Set_Status(QUESTSTATUS eStatus) { m_tInfo.m_eStatus = eStatus; }

	bool CheckClear() { return m_tInfo.iClear >= m_tInfo.iMax; }
	bool IsMax() const { return m_tInfo.iArray[0][QC_CNT] >= m_tInfo.iArray[0][QC_MAX]; } // 단일 조건일 때
	bool IsMax(int iCategory) const { return m_tInfo.iArray[iCategory][QC_CNT] >= m_tInfo.iArray[iCategory][QC_MAX]; } // 복수의 달성 조건이  있을 때
	bool IsEnd() const {return m_tInfo.m_eStatus == QS_END;}
	bool IsBefore() const {return m_tInfo.m_eStatus == QS_BEFORE;}
	bool IsProgressing() const { return m_tInfo.m_eStatus == QS_PROGRESSING; }
	bool IsRewarded() const { return m_tInfo.m_eStatus == QS_REWARDED; }
public:
	void Render() const;
	CReward Get_Reward() const { return m_tReward; }
	QUESTINFO GetInfo() const { return m_tInfo; }
	QUESTINDEX Get_Index() const { return m_eIndex; }
	QUESTSTATUS Get_Status() const { return m_tInfo.m_eStatus; }
private:
	QUESTINDEX m_eIndex;
	QUESTINFO m_tInfo;
	CReward m_tReward;
};
