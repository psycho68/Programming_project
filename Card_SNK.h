#pragma once
#include "NormalCard.h"
class Card_SNK: public NormalCard
{
	int rows;
public:
	Card_SNK(const CellPosition& pos);
	void SetRows(int rows);
	virtual bool CanBeAdded(Grid* pGrid);
	virtual void ReadCardInputs(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);
	virtual Card* Copy() const;
	virtual void Save(ofstream& OutFile);
	virtual void Load(ifstream& InFile);
	virtual ~Card_SNK();

};

