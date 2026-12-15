#include "Grid.h"

#include "Cell.h"
#include "Card.h"
#include "Player.h"
#include "ChessCard.h"
Grid::Grid(Input * pInput, Output * pOutput) : pInput(pInput), pOutput(pOutput) // Initializing pInput, pOutput
{
	// Allocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			cellList[i][j] = new Cell(i, j);
		}
	}
	
	// Allocate thePlayer Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		playerList[i] = new Player(cellList[NumVerticalCells-1][0], i); // first cell
		playerList[i]->Draw(pOutput); // initially draw players in the first cell
	}

	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize clipboard with NULL
	clipboard = NULL;

	// Initialize endGame with false
	endGame = false;
}


// ========= Adding or Removing Cards to Cells =========


bool Grid::AddCardToCell(Card * pNewCard)  ///TODO: think if any validation is needed
{
	// Get the cell position of pNewCard
	CellPosition pos = pNewCard->GetPosition();

	if (pos.IsValidCell()) // Check if valid position
	{
		// Get the previous Card of the Cell
		Card * pPrevCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if( pPrevCard)  // the cell already contains a card (if not null)
			return false; // do NOT add and return false

		// Set the card of the Cell with the new card
		cellList[pos.VCell()][pos.HCell()]->SetCard(pNewCard);
		return true; // indicating that addition is done
	}

	return false; // if not a valid position
}

void Grid::RemoveCardFromCell(const CellPosition & pos)
{
	if (pos.IsValidCell()) // Check if valid position
	{
		// Note: you can deallocate the object here before setting the pointer to null if it is needed

		cellList[pos.VCell()][pos.HCell()]->RemoveCard();
	}
}

void Grid::UpdatePlayerCell(Player * player, const CellPosition & newPosition)
{
	// Clear the player's circle from the old cell position
	player->ClearDrawing(pOutput);

	// Set the player's CELL with the new position
	Cell * newCell = cellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);	

	// Draw the player's circle on the new cell position
	player->Draw(pOutput);
}

void Grid::SetRangeHighlight(ChessCard* pCard, bool highlight)
{
	// 1- go through all cells, and change only the ones in the card's range
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			if (pCard->inrange(cellList[i][j]->GetCellPosition()))
			{
				cellList[i][j]->SetHighlighted(highlight);
				cellList[i][j]->Draw(pOutput);   // redraw it so the border change shows
			}
		}
	}

	// 2- redrawing a cell paints over the players on it, so draw all players again
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		playerList[i]->Draw(pOutput);
	}
}

void Grid::ApplyToPlayersInRange(ChessCard* pCard)
{
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		CellPosition playerPos = playerList[i]->GetCell()->GetCellPosition();

		if (pCard->inrange(playerPos))                  // the card decides if the player is in range
			pCard->ApplyOnPlayer(this, playerList[i]);  // the card decides what happens to him
	}
}
int Grid::CountPlayersInRange(ChessCard* pCard)
{
	int count = 0;
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		CellPosition playerPos = playerList[i]->GetCell()->GetCellPosition();

		if (!playerList[i]->IsDead() && pCard->inrange(playerPos)) // alive and in the card's range
			count++;
	}
	return count;
}
bool Grid::Selectedcardpos(const CellPosition& pos)
{
	if (!pos.IsValidCell())
	{
		return false;
	}
	return cellList[pos.VCell()][pos.HCell()]->GetCard() != NULL;
}
void Grid::Selectcardpos(const CellPosition& pos)
{
	for (int i = 0; i < NumVerticalCells; i++)
		for (int j = 0; j < NumHorizontalCells; j++)
			cellList[i][j]->SetHighlighted(i == pos.VCell() && j == pos.HCell());
}
Card* Grid::Getselectedcard()
{
	for (int i = 0; i < NumVerticalCells; i++)
		for (int j = 0; j < NumHorizontalCells; j++)
			if (cellList[i][j]->selected())
				return cellList[i][j]->GetCard();
	return NULL;
}
int Grid::CountCards() const
{
	int count = 0;

	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			if (cellList[i][j]->GetCard() != NULL)
			{
				count++;
			}
		}
	}
	return count;
}
void Grid::SaveAll(ofstream& OutFile) const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();

			if (pCard != NULL)
			{
				pCard->Save(OutFile);
			}
		}
	}
}
void Grid::cleargrid() //ka2eno bysearch bs beyemsah elmarady
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();
			if (pCard != NULL)
			{
				RemoveCardFromCell(cellList[i][j]->GetCellPosition());
				delete pCard;
			}
		}
	}
	SetClipboard(NULL);  // fady elclipboard
	Selectcardpos(CellPosition()); // un-highlights elcelss kolaha
}

// ========= Setters and Getters Functions =========


Input * Grid::GetInput() const
{
	return pInput;
}

Output * Grid::GetOutput() const
{
	return pOutput;
}

void Grid::SetClipboard(Card * pCard) // to be used in copy/cut
{
	// you may update slightly in implementation if you want (but without breaking responsibilities)
	clipboard = pCard;
}

Card * Grid::GetClipboard() const // to be used in paste
{
	return clipboard;
}

void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}

void Grid::AdvanceCurrentPlayer()
{
	currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount; // this generates value from 0 to MaxPlayerCount - 1 (0 to 3)
}

void Grid::ResetGame()
{
	// Only resets the Grid
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		playerList[i]->Reset();
		UpdatePlayerCell(playerList[i], CellPosition(1)); // puts all players in first cell again
	}
	currPlayerNumber = 0;
	endGame = false;
}
// ========= Other Getters =========


Player * Grid::GetCurrentPlayer() const
{
	return playerList[currPlayerNumber];
}

Player* Grid::GetOtherPlayer(const CellPosition& pos, const Player* pExcluded) const
{
	Cell* pCell = cellList[pos.VCell()][pos.HCell()];
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		if (playerList[i] != pExcluded && playerList[i]->GetCell() == pCell)
			return playerList[i];
	}// checks every players cells 
	// basta3melo fel checking to kill players :)
	return NULL;
}
// ========= User Interface Functions =========


void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// 1- Draw cells with or without cards 
		for (int i = NumVerticalCells-1; i >= 0 ; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				cellList[i][j]->Draw(pOutput);
			}
		}

		// 2- Draw players
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->Draw(pOutput);
		}
	}
	else // In PLAY Mode
	{
		// 1- Print Player's Info
		string playersInfo = "";
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			playerList[i]->AppendPlayerInfo(playersInfo); // passed by reference
			if (i < MaxPlayerCount-1) // except the last player
				playersInfo += ", ";
		}
		playersInfo += " | Curr = " + to_string(currPlayerNumber);

		pOutput->PrintPlayersInfo(playersInfo);

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cards do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOutput->PrintMessage(msg);
	int x, y;
	pInput->GetPointClicked(x, y);
	pOutput->ClearStatusBar();
}


int Grid::CountCards(string code) const
{
	int count = 0;
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			Card* pCard = cellList[i][j]->GetCard();
			if (pCard != NULL && pCard->GetCardCode() == code)
				count++;
		}
	}
	return count;
}

Grid::~Grid()
{
	delete pInput;
	delete pOutput;

	// Deallocate the Cell Card of the cellList
	for (int i = NumVerticalCells-1; i >= 0 ; i--) 
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			delete cellList[i][j];
		}
	}

	// Deallocate the Player Objects of the playerList
	for (int i = 0; i < MaxPlayerCount; i++) 
	{
		delete playerList[i];
	}
}
Card* Grid::GetNextCard(const CellPosition& position) const
{
	for (int num = position.GetCellNum() + 1; num <= NumVerticalCells * NumHorizontalCells; num++)
	{
		CellPosition pos(num);
		Card* pCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if (pCard != NULL)
			return pCard;
	}
	return NULL;
}

Card* Grid::GetPreviousCard(const CellPosition& position) const
{
	for (int num = position.GetCellNum() - 1; num >= 1; num--)
	{
		CellPosition pos(num);
		Card* pCard = cellList[pos.VCell()][pos.HCell()]->GetCard();
		if (pCard != NULL)
			return pCard;
	}
	return NULL;
}