#include "Card_MOV.h"

Card_MOV::Card_MOV(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "MOV";
	direction = "forward";
}

Card_MOV::~Card_MOV()
{
}

void Card_MOV::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_MOV: Enter the direction (forward / backward) ...");
	direction = pInput->GetString(pOutput);

	while (direction != "forward" && direction != "backward")
	{
		pOutput->PrintMessage("Wrong direction. Type forward or backward ...");
		direction = pInput->GetString(pOutput);
	}

	pOutput->ClearStatusBar();
}

void Card_MOV::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + direction + ">. Click to continue ...");

	int diceNumber = pPlayer->GetJustRolled();

	if (direction == "forward")
	{
		
		pPlayer->Move(pGrid, diceNumber);
	}
	else
	{
		int newCellNum = pPlayer->GetCell()->GetCellPosition().GetCellNum() - diceNumber;

		if (newCellNum < 1) 
			newCellNum = 1;

		CellPosition newPos(newCellNum);

		
		MovePlayer(pGrid, pPlayer, newPos, false);
	}
}

Card* Card_MOV::Copy() const
{
	Card_MOV* pCopy = new Card_MOV(position);
	pCopy->direction = direction;
	return pCopy;
}

void Card_MOV::Save(ofstream& OutFile)
{
	
	OutFile << cardCode << " " << position.GetCellNum() << " " << direction << endl;
}

void Card_MOV::Load(ifstream& InFile)
{
	
	InFile >> direction;
}
