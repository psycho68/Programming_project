#include "Card_NYT.h"

Card_NYT::Card_NYT(const CellPosition& pos) : ChessCard(pos)
{
	cardCode = "NYT";
}

bool Card_NYT::inrange(const CellPosition& cellPos) const
{
	int rowDiff = cellPos.VCell() - position.VCell();
	int colDiff = cellPos.HCell() - position.HCell();

	if (rowDiff < 0)
		rowDiff = -rowDiff;
	if (colDiff < 0)
		colDiff = -colDiff;

	if (rowDiff == 2 && colDiff == 1)
		return true;

	if (rowDiff == 1 && colDiff == 2)
		return true;

	return false;
}

void Card_NYT::GiveBonus(Grid* pGrid, Player* pTarget)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	while (true)
	{
		pOutput->PrintMessage("Knight: player " + to_string(pTarget->GetPlayerNum()) +
			" - type 1 for an extra life or 2 for +25% health, then press Enter");
		string choice = pInput->GetString(pOutput);

		if (choice == "1")
		{
			pTarget->SetLives(pTarget->GetLives() + 1);
			return;
		}
		if (choice == "2")
		{
			int bonus = pTarget->GetHealth() * 25 / 100;
			pTarget->SetHealth(pTarget->GetHealth() + bonus);
			return;
		}
	}
}

void Card_NYT::Apply(Grid* pGrid, Player* pPlayer)
{
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();

	pGrid->PrintErrorMessage("You have reached a card: <NYT>. Click to continue ...");

	pGrid->SetRangeHighlight(this, true);

	bool rangeIsEmpty = (pGrid->CountPlayersInRange(this) == 0);

	int clicksDone = 0;
	while (clicksDone < 2)
	{
		pOutput->PrintMessage("Knight: click a highlighted cell (" + to_string(clicksDone + 1) + " of 2)");
		CellPosition clicked = pInput->GetCellClicked();

		if (clicked.IsValidCell() && inrange(clicked))
		{
			Player* pTarget = pGrid->GetOtherPlayer(clicked, pPlayer);

			if (pTarget != NULL && !pTarget->IsDead())
			{
				GiveBonus(pGrid, pTarget);
				clicksDone++;
			}
			else if (rangeIsEmpty)
			{
				clicksDone++;
			}
		}
	}

	pGrid->SetRangeHighlight(this, false);
	pOutput->ClearStatusBar();
}

Card* Card_NYT::Copy() const
{
	return new Card_NYT(position);
}

Card_NYT::~Card_NYT()
{
}
