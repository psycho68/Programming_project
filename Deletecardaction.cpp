
#include "Deletecardaction.h"
#include "Grid.h"
#include "Card.h"
#include "Input.h"
#include "Output.h"
	Deletecardaction::Deletecardaction(ApplicationManager * pApp) : Action(pApp)
	{

		pdeletecard = NULL;
	}
	void Deletecardaction::ReadActionParameters()
	{
		pdeletecard = pManager->GetGrid()->Getselectedcard(); // byakhod elkart elselected
	}
	void Deletecardaction::Execute()
	{
		ReadActionParameters();
		Grid* pGrid = pManager->GetGrid();
		if (pdeletecard == NULL)
		{
			pGrid->PrintErrorMessage("no card selected");
			return;
		}
		CellPosition deletepos = pdeletecard->GetPosition(); //makan elkart elselected
		pGrid->RemoveCardFromCell(deletepos); //  bysheel elkart mn elcell
		delete pdeletecard; //delete the selected card
		pdeletecard = NULL;
		pGrid->Selectcardpos(CellPosition()); // unhighlight mn elcells kolaha 
		pGrid->GetOutput()->PrintMessage("card is deleted.");
	}
	Deletecardaction::~Deletecardaction() {}


	

