#pragma once
#include "CItem.h"
class CWeapon : public CItem
{
public:
	CWeapon();
	CWeapon(int iSpecType, int iAttribute, int iPrice);
	~CWeapon();

public:
	void Render() const override;
};

