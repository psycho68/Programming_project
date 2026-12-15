#include "Card_KNG.h"
Card_KNG::Card_KNG(const CellPosition& pos) :ChessCard(pos)
{
	cardCode = "KNG";
}

bool Card_KNG::inrange(const CellPosition& cellPos) const
{
	int rowDiff = cellPos.VCell() - position.VCell();   
	int colDiff = cellPos.HCell() - position.HCell();  

	if (rowDiff == 0 && colDiff == 0) 
		return false;

	if ((rowDiff >= -1 && rowDiff <= 1) && (colDiff >= -1 && colDiff <= 1))   // touching cell (8 directions)
		return true;

	return false;   
}
void Card_KNG::ApplyOnPlayer(Grid* pGrid, Player* pPlayer)
{
	if (pPlayer->IsDead())   
		return;

	pPlayer->Kill(pGrid);    
}

void Card_KNG::Apply(Grid* pGrid, Player* pPlayer)
{
	
	pGrid->PrintErrorMessage("You have reached a card: <KNG>. Click to continue ...");

	
	pGrid->SetRangeHighlight(this, true);

	
	pGrid->PrintErrorMessage("King: all players in the highlighted cells will be killed. Click to continue ...");

	
	pGrid->ApplyToPlayersInRange(this);

	
	pGrid->SetRangeHighlight(this, false);
}
bool Card_KNG::CanBeAdded(Grid* pGrid)
{
	if (pGrid->CountCards("KNG") >= 2)
		return false;
	return true;
}
Card* Card_KNG::Copy() const
{
	return new Card_KNG(position);
}
Card_KNG::~Card_KNG()
{
}