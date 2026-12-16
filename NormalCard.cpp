#include <fstream>
#include "NormalCard.h"


NormalCard::NormalCard(const CellPosition & pos) : Card(pos)
{
}


NormalCard::~NormalCard()
{
}


color NormalCard::GetCellColor()
{
	return UI.CellColor_HasNormCard;
}
bool NormalCard::CanBeAdded(Grid* pGrid)
{
	if (!position.IsValidCell())
	{
		return false;
	}
	int cellNum = position.GetCellNum();
	int lastCell = NumVerticalCells * NumHorizontalCells;
	if (cellNum == 1 || cellNum == lastCell)
	{
		return false;
	}
	return true;
}
void NormalCard::MovePlayer(Grid* pGrid, Player* pPlayer, const CellPosition& newPos, bool applyCard)
{
	pGrid->UpdatePlayerCell(pPlayer, newPos);
	if (newPos.GetCellNum()!= 1)
	{
		Player* pOther = pGrid->GetOtherPlayer(newPos, pPlayer);
		if (pOther != NULL && !pOther->IsDead())
		{
			pOther->Kill(pGrid);

		}
	}
	if (newPos.GetCellNum() == NumVerticalCells * NumHorizontalCells)
	{
		pGrid->SetEndGame(true);
		return;
	}
	if (applyCard)
	{
		Card* pCard = pPlayer->GetCell()->GetCard();
		if (pCard != NULL)
		{
			pCard->Apply(pGrid, pPlayer);
		}
	}


}
//hi