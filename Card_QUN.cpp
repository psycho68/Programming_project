#include "Card_Qun.h"
Card_QUN::Card_QUN(const CellPosition& pos) :ChessCard(pos)
{
	cardCode = "QUN";
}


bool Card_QUN::inrange(const CellPosition& cellPos) const
{
	int rowDiff = cellPos.VCell() - position.VCell();
	int colDiff = cellPos.HCell() - position.HCell();

	if (rowDiff == 0 && colDiff == 0)   // the queen's own cell
		return false;

	if (rowDiff == 0)                   // same row
		return true;

	if (colDiff == 0)                   // same column
		return true;

	if (rowDiff == colDiff || rowDiff == -colDiff)   // on a diagonal
		return true;

	return false;
}

void Card_QUN::ApplyOnPlayer(Grid* pGrid, Player* pPlayer)
{
	if (pPlayer->IsDead())   
		return;//already mayet

	pPlayer->SetHealth(pPlayer->GetHealth() - 25);  //2al 25

	if (pPlayer->GetHealth() <= 0)   
		pPlayer->Kill(pGrid);//keda yebaa mat
}

void Card_QUN::Apply(Grid* pGrid, Player* pPlayer)
{

	pGrid->PrintErrorMessage("You have reached a card: <QUN>. Click to continue ...");


	pGrid->SetRangeHighlight(this, true);


	pGrid->PrintErrorMessage("Queen: all players in the highlighted cells will lose 25 health. Click to continue ...");


	pGrid->ApplyToPlayersInRange(this);


	pGrid->SetRangeHighlight(this, false);
}
Card* Card_QUN::Copy() const
{
	return new Card_QUN(position);
}
Card_QUN::~Card_QUN()
{
}
