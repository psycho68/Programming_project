#include "Card_CEL.h"

Card_CEL::Card_CEL(const CellPosition& pos) : NormalCard(pos)
{
	cardCode = "CEL";
	// destination starts as (-1, -1) from the CellPosition default constructor
}

Card_CEL::~Card_CEL()
{
}

void Card_CEL::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pOutput->PrintMessage("New Card_CEL: Click on the destination cell ...");
	destination = pInput->GetCellClicked();

	// the destination must be a real cell and not the card's own cell
	while (!destination.IsValidCell() || destination.GetCellNum() == position.GetCellNum())
	{
		pOutput->PrintMessage("Invalid destination (it can't be the card's own cell). Click on another cell ...");
		destination = pInput->GetCellClicked();
	}

	pOutput->ClearStatusBar();
}

void Card_CEL::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Destination=" + to_string(destination.GetCellNum()) + ">. Click to continue ...");

	// apply the card at the destination only when jumping forward (a backward jump could loop forever)
	bool jumpsForward = destination.GetCellNum() > position.GetCellNum();

	MovePlayer(pGrid, pPlayer, destination, jumpsForward);
}

Card* Card_CEL::Copy() const
{
	Card_CEL* pCopy = new Card_CEL(position);
	pCopy->destination = destination;
	return pCopy;
}

void Card_CEL::Save(ofstream& OutFile)
{
	// one line: card code, its cell number, then its inputs
	OutFile << cardCode << " " << position.GetCellNum() << " " << destination.GetCellNum() << endl;
}

void Card_CEL::Load(ifstream& InFile)
{
	// the open action already read the code and the cell number, so only the inputs are left
	int destNum;
	InFile >> destNum;
	destination = CellPosition(destNum); // the constructor that takes a cell number
}
