#include "Card_CRD.h"

Card_CRD::Card_CRD(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "CRD";
	direction = "next";
}

Card_CRD::~Card_CRD()
{
}

void Card_CRD::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_CRD: Enter the direction (next / previous) ...");
	direction = pInput->GetString(pOutput);

	while (direction != "next" && direction != "previous")
	{
		pOutput->PrintMessage("Wrong direction. Type next or previous ...");
		direction = pInput->GetString(pOutput);
	}

	pOutput->ClearStatusBar();
}

void Card_CRD::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Direction=" + direction + ">. Click to continue ...");

	Card* pTarget = NULL;

	if (direction == "next")
		pTarget = pGrid->GetNextCard(position);
	else
		pTarget = pGrid->GetPreviousCard(position);

	if (pTarget == NULL) // no card in that direction
	{
		pGrid->PrintErrorMessage("There is no " + direction + " card, so nothing happens. Click to continue ...");
		return;
	}

	// the next card is applied, the previous card is not (to avoid cycles)
	bool applyTarget = (direction == "next");

	MovePlayer(pGrid, pPlayer, pTarget->GetPosition(), applyTarget);
}

Card* Card_CRD::Copy() const
{
	Card_CRD* pCopy = new Card_CRD(position);
	pCopy->direction = direction;
	return pCopy;
}

void Card_CRD::Save(ofstream& OutFile)
{
	// one line: card code, its cell number, then its inputs
	OutFile << cardCode << " " << position.GetCellNum() << " " << direction << endl;
}

void Card_CRD::Load(ifstream& InFile)
{
	// the open action already read the code and the cell number, so only the inputs are left
	InFile >> direction;
}