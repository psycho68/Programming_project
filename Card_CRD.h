#pragma once

#include "NormalCard.h"

// [ Card_CRD ] Summary:
// Its Apply() Function: moves the player to the next or previous existing card.
//                       If there is no card in that direction, nothing happens.
// Its Card Inputs: the direction ("next" or "previous")

class Card_CRD : public NormalCard
{
	
	string direction; 

public:
	Card_CRD(const CellPosition& pos); 

	virtual void ReadCardInputs(Grid* pGrid); 

	virtual void Apply(Grid* pGrid, Player* pPlayer); 

	virtual Card* Copy() const; 

	virtual void Save(ofstream& OutFile);  
	virtual void Load(ifstream& InFile);   

	virtual ~Card_CRD(); 
};

