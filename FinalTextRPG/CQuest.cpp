#include "pch.h"
#include "CQuest.h"
#include "Define.h"


extern const char* gSzName[];
extern const char* gSzQuestName[];
extern const char* gSzLore[];

CQuest::CQuest() : m_eIndex(QI_NONE)
{
}


CQuest::CQuest(QUESTINDEX eIndex, QUESTSTATUS eStatus, CReward tReward,int (*iArray)[QC_END], int iSize) 
	: m_tInfo(iSize,iArray,eStatus)
{
	m_eIndex = eIndex;
	m_tReward = tReward;
}

CQuest::~CQuest()
{
	SAFE_DELETE_ARRAY(m_tInfo.iArray);
}


void CQuest::Render() const
{
	cout << "이름 : " << gSzQuestName[m_eIndex] << endl;
	cout << "목표 : " << gSzLore[m_eIndex] << endl;	
	if (m_tInfo.m_eStatus != QI_SHOPPING)
	{
		cout << "진행도 : " << "[" << m_tInfo.iArray[0][QC_CNT] << "/" << m_tInfo.iArray[0][QC_MAX] << "]" << endl;
	}
	else if(m_tInfo.m_eStatus == QI_SHOPPING)
	{
		cout << "무기 : " << "[" << m_tInfo.iArray[0][QC_CNT] << "/" << m_tInfo.iArray[0][QC_MAX] << "]" << endl;
		cout << "방어구 : " << "[" << m_tInfo.iArray[1][QC_CNT] << "/" << m_tInfo.iArray[1][QC_MAX] << "]" << endl;
	}
	
}
