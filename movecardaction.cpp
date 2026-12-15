#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"
#include"movecardaction.h"
movecardaction::movecardaction(ApplicationManager* pApp) : Action(pApp) {}
void movecardaction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("click on  the new pos");
	movepos = pGrid->GetInput()->GetCellClicked(); // store position elmoved
}
void movecardaction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Card* pmovedcard = pGrid->Getselectedcard(); // card gdeed hot feeh elselected
	if (pmovedcard == NULL)
	{
		pGrid->PrintErrorMessage("no card is selected");
		return;
	}
	ReadActionParameters(); // lazem tdous aal makan elhayrohlo baad ma tekhtar elkart aala toul
	if (!movepos.IsValidCell() || pGrid->Selectedcardpos(movepos))
	{
		pGrid->PrintErrorMessage("invalid destination"); return;
	} //  law das bara elgrid aw law das aala cell feha card
	CellPosition oldcardpos = pmovedcard->GetPosition(); // position elhayetharak
	pGrid->RemoveCardFromCell(oldcardpos);
	pmovedcard->Setposition(movepos); // ghayar makan elselected 
	pGrid->AddCardToCell(pmovedcard);
	pGrid->Selectcardpos(movepos); // ghayar elhighlight baad ma teharako
}
movecardaction::~movecardaction() {}