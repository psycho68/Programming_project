#include "Cell.h"

#include "Grid.h"
#include "Card.h"
#include "Player.h"

Cell::Cell(const CellPosition & pos) : position(pos)
{
	// initializes the data members (position & pCard)
	pCard = NULL;
	highlighted = false;
}

Cell::Cell(int v, int h) : position(v, h)
{
	// initializes the data members (position & pCard)
	highlighted = false;
	pCard = NULL;
}

Cell::~Cell()
{
	if (pCard != NULL)
	delete pCard; // deletes card or in other words makes cell have no card
}

// ======= Setters and Getters Functions ======= 


CellPosition Cell::GetCellPosition() const
{
	return position;
}

bool Cell::SetCard(Card * pGObj)
{
	if (pCard != NULL) // already contains one
		return false; // do NOT add it and return false

	pCard = pGObj;
	return true;
}

Card * Cell::GetCard() const
{
	return pCard;
}
void Cell::SetHighlighted(bool h)
{
	highlighted = h;
}
void Cell::RemoveCard()
{
	pCard = NULL;
}
bool Cell::selected() const
{
	return highlighted;
}
// ======= Drawing Functions ======= 

void Cell::Draw(Output* pOutput) const
{
	// Checks if there is a Card on the cell
	if (GetCard()) // Means if not NULL
		pCard->Draw(pOutput, highlighted); // Draw the cell with a card then

	else // If Card pointer is NULL (no card)
		pOutput->DrawCell(position, "", highlighted); // draw empty cell (no card -1)
}

