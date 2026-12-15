#include "Pastecardaction.h"
#include "Grid.h"
#include "Card.h"
#include "Input.h"
#include "Output.h"
Pastecardaction::Pastecardaction(ApplicationManager* pApp) : Action(pApp) {}
void Pastecardaction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetClipboard() == NULL)
	{
		pGrid->PrintErrorMessage("copy a card first");
		return;
	}
	pGrid->GetOutput()->PrintMessage("click where to paste");
	pastepos = pGrid->GetInput()->GetCellClicked(); // position elkart hayrohlo
}
void Pastecardaction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetClipboard() == NULL) { pGrid->PrintErrorMessage("clipboard empty"); return; }
	ReadActionParameters();
	Card* pnewcard = pGrid->GetClipboard()->Copy(); // copyaction byraga3 copy mn elcard fa hanakhod elcopy 
	pnewcard->Setposition(pastepos); // makan elhayethat feeh
	if (!pGrid->AddCardToCell(pnewcard)) // law msh false  hayraga3o aady
	{
		delete pnewcard; //emsaho aashan maye3melsh moshkela
		pGrid->PrintErrorMessage("this card cannot be pasted");
		return;
	}
	pGrid->GetOutput()->PrintMessage("crad pasted");
}
Pastecardaction::~Pastecardaction()
{
}