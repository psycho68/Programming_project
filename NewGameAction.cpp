#include "NewGameAction.h"

#include "Grid.h"

NewGameAction::NewGameAction(ApplicationManager* pApp) : Action(pApp)
{
}

void NewGameAction::ReadActionParameters()
{
	// no parameters to read
}

void NewGameAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	pGrid->ResetGame(); // only game restarts not cards
	pGrid->GetOutput()->PrintMessage("New game started. Player 0 plays first.");
}


NewGameAction::~NewGameAction()
{
}
