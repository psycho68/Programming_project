#include "ChessCard.h"


ChessCard::ChessCard(const CellPosition & pos) : Card(pos)
{
}


ChessCard::~ChessCard()
{
}
void ChessCard::ApplyOnPlayer(Grid* pGrid, Player* pPlayer)
{
	
}
color ChessCard::GetCellColor()
{
	return UI.CellColor_HasChessCard;
}
void ChessCard::Save(ofstream& OutFile)
{
	OutFile << cardCode << " " << position.GetCellNum() << endl;
}

void ChessCard::Load(ifstream& InFile)
{
}