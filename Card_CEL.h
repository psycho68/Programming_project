#pragma once

#include "NormalCard.h"

// [ Card_CEL ] Summary:
// Its Apply() Function: moves the player to a specific cell.
// Its Card Inputs: the destination cell (chosen by a click in design mode)

class Card_CEL : public NormalCard
{
	// Card_CEL Inputs:
	CellPosition destination; // the cell the player jumps to

public:
	Card_CEL(const CellPosition& pos); // A Constructor takes card position

	virtual void ReadCardInputs(Grid* pGrid); // Reads the destination cell in design mode

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Moves the player to the destination

	virtual Card* Copy() const; // Returns a new card with the same destination (for copy / paste)

	virtual void Save(ofstream& OutFile);  // Writes this card's line in the grid file
	virtual void Load(ifstream& InFile);   // Reads this card's inputs from the grid file

	virtual ~Card_CEL(); // A Virtual Destructor
};

