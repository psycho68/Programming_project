#include "NewGame.h"
#include "Grid.h"

NewGame::NewGame(ApplicationManager* pApp) : Action(pApp)
{
}

void NewGame::Execute()
{
	Grid* pGrid = pManager->GetGrid();

	pGrid->ResetGame(); // only the game state is reset not cards (whoever sees this pls check :))
	pGrid->GetOutput()->PrintMessage("New game started.");
}

NewGame::~NewGame()
{
}