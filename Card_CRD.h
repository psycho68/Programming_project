#pragma once

#include "NormalCard.h"

// [ Card_CRD ] Summary:
// Its Apply() Function: moves the player to the next or previous existing card.
//                       If there is no card in that direction, nothing happens.
// Its Card Inputs: the direction ("next" or "previous")

class Card_CRD : public NormalCard
{
	// Card_CRD Inputs:
	string direction; // "next" or "previous"

public:
	Card_CRD(const CellPosition& pos); // A Constructor takes card position

	virtual void ReadCardInputs(Grid* pGrid); // Reads the direction in design mode

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Moves the player to the next / previous card

	virtual Card* Copy() const; // Returns a new card with the same direction (for copy / paste)

	virtual void Save(ofstream& OutFile);  // Writes this card's line in the grid file
	virtual void Load(ifstream& InFile);   // Reads this card's inputs from the grid file

	virtual ~Card_CRD(); // A Virtual Destructor
};

