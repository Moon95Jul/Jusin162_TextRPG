#pragma once
#include "CItem.h"
class CArmor : public CItem
{
public:
	CArmor();
	CArmor(int iSpecType, int iAttribute, int iPrice);
	~CArmor();

public:
	void Render() const override;
};

