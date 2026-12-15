#pragma once
#include "Card.h"

class NormalCard :	public Card
{
protected:
	void MovePlayer(Grid* pGrid, Player* pPlayer, const CellPosition& newPos, bool applyCard);

public:

	NormalCard(const CellPosition & pos);

	///TODO: decide the virtual function to override here (if any)

	virtual	color GetCellColor(); 
	// Returns the cell background color of the card type
	virtual bool CanBeAdded(Grid* pGrid);
	virtual ~NormalCard();
};

