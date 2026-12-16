#include "Card_DIC.h"

#include <cstdlib> 

Card_DIC::Card_DIC(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "DIC";
	action = "extra";
}

Card_DIC::~Card_DIC()
{
}

void Card_DIC::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_DIC: Enter the action (extra = one more roll / skip = skip next roll) ...");
	action = pInput->GetString(pOutput);

	while (action != "extra" && action != "skip")
	{
		pOutput->PrintMessage("Wrong action. Type extra or skip ...");
		action = pInput->GetString(pOutput);
	}

	pOutput->ClearStatusBar();
}

void Card_DIC::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Action=" + action + ">. Click to continue ...");

	if (action == "extra")
	{
		// the extra roll happens right now
		int diceNumber = 1 + rand() % 6;
		pGrid->PrintErrorMessage("Extra roll: you rolled " + to_string(diceNumber) + ". Click to move ...");
		pPlayer->Move(pGrid, diceNumber);
	}
	else
	{
		// RollDiceAction checks this on his next turn
		pPlayer->SetSkipNextRoll(true);
	}
}

Card* Card_DIC::Copy() const
{
	Card_DIC* pCopy = new Card_DIC(position);
	pCopy->action = action;
	return pCopy;
}

void Card_DIC::Save(ofstream& OutFile)
{
	// one line: card code, its cell number, then its inputs
	OutFile << cardCode << " " << position.GetCellNum() << " " << action << endl;
}

void Card_DIC::Load(ifstream& InFile)
{
	// the open action already read the code and the cell number, so only the inputs are left
	InFile >> action;
}