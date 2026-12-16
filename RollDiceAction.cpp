#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h> // used to in srand to generate random numbers with different seed

RollDiceAction::RollDiceAction(ApplicationManager* pApp) : Action(pApp)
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
	Player* pCurr = NULL;   // current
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

	//If only one player remains alive he wins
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
	while (pGrid->GetCurrentPlayer() != pNext)
		pGrid->AdvanceCurrentPlayer();
}
void RollDiceAction::Execute()
{
	// 1- Check if the Game is ended
	if (GameAlreadyEnded())
		return;

	// 2- Generate a random number from 1 to 6
	srand((int)time(NULL)); // time is for different seed each run
	int diceNumber = 1 + rand() % 6;

	// check if the current player must skip this turn (DIC card)
	Grid* pGrid = pManager->GetGrid();
	Player* pPlayer = pGrid->GetCurrentPlayer();

	if (pPlayer->GetSkipNextRoll())
	{
		pPlayer->SetSkipNextRoll(false);   // skip only once
		pGrid->PrintErrorMessage("You skip this turn. Click to continue ...");
		pGrid->AdvanceCurrentPlayer();     // next player's turn
		return;                            // no move
	}

	// 3, 4, 5- Get the current player, move him, advance to the next player
	PlayTurn(diceNumber);
}
RollDiceAction::~RollDiceAction()
{
}
