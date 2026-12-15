#include "shufflecardaction.h"
#include "Grid.h"
#include "Card.h"
#include "Output.h"
#include <time.h>
#include <stdlib.h>
shufflecardaction::shufflecardaction(ApplicationManager* pApp) : Action(pApp)
{
}
void shufflecardaction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	srand(time(NULL)); // aashan kol run tebaa mokhtalefa aan eltanya
	int v = rand() % NumVerticalCells; // rand dy used in roll dice
	int h = rand() % NumHorizontalCells;
	newPosition = CellPosition(v, h);
}
void shufflecardaction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* pCard = pGrid->Getselectedcard();
	if (pCard == NULL)
	{
		pGrid->PrintErrorMessage("no card is selected");
		return;
	}
	ReadActionParameters();
	if (pGrid->Selectedcardpos(newPosition)) // check law elcell dy feha cart wla la
	{
		pGrid->PrintErrorMessage("cell unavailable");
		return;
	}
	CellPosition oldPosition = pCard->GetPosition();
	pGrid->Selectcardpos(CellPosition()); // unhighlight mn kolo
	pGrid->RemoveCardFromCell(oldPosition); // delete the card from the old cell
	pCard->Setposition(newPosition); // el position ely rand hadedo
	pGrid->AddCardToCell(pCard);
	pGrid->Selectcardpos(newPosition); // highlight the new position
}
shufflecardaction::~shufflecardaction()
{
}