#pragma once
#include "CItem.h"
class CSpoil : public CItem
{
public:
	CSpoil();
	CSpoil(int iSpecType, int iAttribute, int iPrice);
	~CSpoil();

public:
	void Render() const override;
};

