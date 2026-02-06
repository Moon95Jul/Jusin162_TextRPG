#pragma once

#include "Define.h"
class CNpc 
{

public:
	CNpc();
	CNpc(const char* szName,NPCTYPE eType);
	virtual ~CNpc();


public:
	virtual void Initialize() {};
	virtual void Update() {};
	virtual void RenderMenu() {};
	void Release();

};

