#pragma once
#include "Card.h"

class ChessCard : public Card
{

public:

	ChessCard(const CellPosition & pos);



	// ============ Virtual Functions ============

	virtual	color GetCellColor(); // Returns the cell background color of the card type

	///TODO: decide the parent virtual functions to override here (if any)

	///TODO: Add the NEW VIRTUAL FUNCTIONS needed for Chess Cards 
	virtual bool inrange(const CellPosition& cellPos) const = 0;
	virtual void ApplyOnPlayer(Grid* pGrid, Player* pPlayer); // the effect on one player in range (King: kill, Queen: -25 health)
	virtual void Save(ofstream& OutFile);  // saves the card code and cell number
	virtual void Load(ifstream& InFile);   
	virtual ~ChessCard();
};

