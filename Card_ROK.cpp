#include "Card_ROK.h"
Card_ROK::Card_ROK(const CellPosition& pos) : ChessCard(pos)
{
	cardCode = "ROK";
}

bool Card_ROK::inrange(const CellPosition& cellPos) const
{
	int rowDiff = cellPos.VCell() - position.VCell();
	int colDiff = cellPos.HCell() - position.HCell();

	if (rowDiff == 0 && colDiff == 0)   
		return false;

	if (rowDiff == 0)                   
		return true;

	if (colDiff == 0)                   
		return true;

	return false;
}

void Card_ROK::Apply(Grid* pGrid, Player* pPlayer)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	
	pGrid->PrintErrorMessage("You have reached a card: <ROK>. Click to continue ...");

	
	pGrid->SetRangeHighlight(this, true);

	
	if (pGrid->CountPlayersInRange(this) == 0)
	{
		pGrid->PrintErrorMessage("Rook: no players in the highlighted cells. Click to continue ...");
		pGrid->SetRangeHighlight(this, false);
		return;
	}

	
	bool done = false;
	while (!done)
	{
		pOutput->PrintMessage("Rook: click on a player in the highlighted cells to send him to cell 1");
		CellPosition clicked = pInput->GetCellClicked();

		if (clicked.IsValidCell() && inrange(clicked))
		{
			Player* pTarget = pGrid->GetOtherPlayer(clicked, pPlayer); 

			if (pTarget != NULL && !pTarget->IsDead())
			{
				pGrid->UpdatePlayerCell(pTarget, CellPosition(1));      
				done = true;
			}
		}
		
	}

	
	pGrid->SetRangeHighlight(this, false);
	pOutput->ClearStatusBar();
}
Card* Card_ROK::Copy() const
{
	return new Card_ROK(position);
}
Card_ROK::~Card_ROK()
{
}