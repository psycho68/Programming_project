#pragma once

#include "NormalCard.h"
class Card_MOV : public NormalCard
{
	
	string direction; 

public:
	Card_MOV(const CellPosition& pos); 

	virtual void ReadCardInputs(Grid* pGrid); 

	virtual void Apply(Grid* pGrid, Player* pPlayer); 

	virtual Card* Copy() const; 

	virtual void Save(ofstream& OutFile);  
	virtual void Load(ifstream& InFile);   

	virtual ~Card_MOV(); 
};

