#include "Card_SNK.h"
Card_SNK::Card_SNK(const CellPosition& pos) :NormalCard(pos)
{
	cardCode = "SNK";
	rows = 1;
}
Card_SNK::~Card_SNK()
{

}
void Card_SNK::SetRows(int rows)
{
	if (rows > 0)
	{
		this->rows = rows;
	}
}
bool Card_SNK::CanBeAdded(Grid* pGrid)
{
	if (!NormalCard::CanBeAdded(pGrid))
	{
		return false;
	}
	if (position.VCell() == NumVerticalCells - 1)
	{
		return false;
	}
	return true;
}
void Card_SNK::ReadCardInputs(Grid* pGrid)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("new Card_SNK:Enter its number of rows");
	int r = pInput->GetInteger(pOutput);
	while (r <= 0)
	{
		pOutput->PrintMessage("Rows must be moree than 0.Enter the number of rows again");
		r = pInput->GetInteger(pOutput);
	}
	SetRows(r);
	pOutput->ClearStatusBar();

}
void Card_SNK::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached a card: <" + cardCode + ", Rows=" + to_string(rows) + ">. Click to continue ...");
	CellPosition newPos = pPlayer->GetCell()->GetCellPosition();
	int newRow = newPos.VCell() + rows;
	if (newRow > NumVerticalCells - 1)
	{
		newRow = NumVerticalCells - 1;
	}
	newPos.SetVCell(newRow);
	MovePlayer(pGrid, pPlayer, newPos, false);
}
Card* Card_SNK::Copy() const
{
	Card_SNK* pCopy = new Card_SNK(position);
	pCopy->rows = rows;
	return pCopy;
}
void Card_SNK::Save(ofstream& OutFile)
{
	OutFile << cardCode << " " << position.GetCellNum() << " " << rows << endl;
}
void Card_SNK::Load(ifstream& InFile)
{
	int r;
	InFile >> r;
	SetRows(r);
}