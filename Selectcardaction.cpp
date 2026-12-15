#include "Selectcardaction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Action.h"

Selectcardaction::Selectcardaction(ApplicationManager* pApp) : Action(pApp) { quit = false; }
void Selectcardaction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("select a card or click outside the grid to cancel"); // 
	while (true) // lazem tefdal tesaal msh mara wahda bs
	{
		cardposition = pInput->GetCellClicked();
		if (!cardposition.IsValidCell())
		{
			quit = true;
			return;
		}

		if (pGrid->Selectedcardpos(cardposition)) // aashan law elcell mafhash card 
		{
			return;
		}
		pOutput->PrintMessage("cell has no cards!!"); //law wesel lehad hena yebaa mafesh card
	}
}
void Selectcardaction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	Output* pOutput = pGrid->GetOutput(); // aashan te3mel print bs
	if (quit)
	{
		pGrid->PrintErrorMessage("no card selected!");
		return;
	}
	pManager->GetGrid()->Selectcardpos(cardposition);
	pOutput->PrintMessage("card selected successfully");// lazem grid el tcall getoutput msh output aala toul
}
Selectcardaction::~Selectcardaction()
{
}