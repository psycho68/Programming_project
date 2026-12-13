#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

bool RollDiceAction::GameAlreadyEnded()
{
	Grid* pGrid = pManager->GetGrid();
	if (pGrid->GetEndGame())
	{
		pGrid->PrintErrorMessage("The game has ended. Start a New Game or go back to Designing . Click to continue ...");
		return true;
	}
	return false;
}

void RollDiceAction::PlayTurn(int diceNumber)
{
	Grid* pGrid = pManager->GetGrid();

	Player* pCurrPlayer = pGrid->GetCurrentPlayer();
	pGrid->GetOutput()->PrintMessage("Player " + to_string(pCurrPlayer->GetPlayerNum()) + " rolled " + to_string(diceNumber));
	// Get current player and display what rolled

	pCurrPlayer->Move(pGrid, diceNumber);
	// Move the current player and check all logic like collision

	if (pGrid->GetEndGame())
	{
		pGrid->PrintErrorMessage("Player " + to_string(pCurrPlayer->GetPlayerNum()) + "wins! Click to continue ...");
		return; // announce winner if the game ended
	}

	
	int aliveCount = 0;
	Player* pNext = NULL;  // the next player
	Player* pCurr= NULL;   // current
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		pGrid->AdvanceCurrentPlayer();
		Player* pPlayer = pGrid->GetCurrentPlayer();
		if (!pPlayer->IsDead())
		{
			aliveCount++;
			pCurr = pPlayer;
			if (pNext == NULL)
				pNext = pPlayer;
		}
	}

	// 5- If only one player remains alive, the game ends and he wins
	if (aliveCount <= 1)
	{
		pGrid->SetEndGame(true);
		if (pCurr != NULL)
		{
			while (pGrid->GetCurrentPlayer() != pCurr) // make the winner the current player
				pGrid->AdvanceCurrentPlayer();
			pGrid->PrintErrorMessage("Player " + to_string(pCurr->GetPlayerNum()) + " is the last player alive and wins! Click to continue ...");
		}
		return;
	}

	// 6- Otherwise hand the turn to the next alive player
	while (pGrid->GetCurrentPlayer() != pNext)
		pGrid->AdvanceCurrentPlayer();
}

void RollDiceAction::Execute()
{
		
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	if (GameAlreadyEnded())
		return;
	// -- If not ended, do the following --:

	// 2- Generate a random number from 1 to 6 --> This step is done for you
	srand((int)time(NULL)); // time is for different seed each run
	int diceNumber = 1 + rand() % 6; // from 1 to 6 --> should change seed

	// 3- Get the "current" player from pGrid
	PlayTurn(diceNumber); // has steps 3,4,5
	// 4- Move the currentPlayer using function Move of class player

	// 5- Advance the current player number of pGrid


	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).

}

RollDiceAction::~RollDiceAction()
{
}
