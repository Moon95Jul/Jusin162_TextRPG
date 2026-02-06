#pragma once
#include "CItem.h"
class CPotion : public CItem
{
public:
	CPotion();
	CPotion(int iSpecType, int iAttribute, int iPrice);
	~CPotion();

public:
	void Render() const override;
};

