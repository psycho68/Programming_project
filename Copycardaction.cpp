#include "Copycardaction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"
Copycardaction::Copycardaction(ApplicationManager* pApp) : Action(pApp) {}
void Copycardaction::ReadActionParameters() {}
void Copycardaction::Execute()
{
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	Card* pselected = pGrid->Getselectedcard(); // card gdeed maynfaash yebaa parameter aady
	if (pselected == NULL)
	{
		pGrid->PrintErrorMessage("Error No card is selected");
		return;
	}
	pGrid->SetClipboard(pselected->Copy()); // clipboard lazem takhod copy meno msh howa nafso
	pGrid->GetOutput()->PrintMessage("card copied to the clipboard.");
}
Copycardaction::~Copycardaction()
{
}