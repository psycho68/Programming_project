#include "Player.h"
#include "Output.h"
#include "CellPosition.h"
#include "NormalCard.h"
#include "ChessCard.h"

Player::Player(Cell* pCell, int playerNum) : playerNum(playerNum), lives(INITIAL_LIVES), health(INITIAL_HEALTH), justRolled(0)
{
	this->pCell = pCell;
	skipNextRoll = false;
	// initialized kol haga gdeeda in player.h
	// Make all the needed initialization or validations
}

// ====== Setters and Getters ======

void Player::SetCell(Cell* cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetLives(int lives)
{
	// Make any needed validations
	if (lives < 0) { lives = 0; }
	if (lives > INITIAL_LIVES) { lives = INITIAL_LIVES; }
	this->lives = lives;
}

int Player::GetLives() const
{
	return lives;
}
void Player::SetHealth(int health)
{
	if (health < 0)
	{
		health = 0;
	}
	if (health > INITIAL_HEALTH) { health = INITIAL_HEALTH; }
	this->health = health;
}

int Player::GetHealth() const
{
	return health;
}

int Player::GetPlayerNum() const
{
	return playerNum;
}
int Player::GetJustRolled() const
{
	return justRolled;
}
bool Player::IsDead() const
{
	return lives <= 0;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOutput) const
{

	color playerColor = UI.PlayerColors[playerNum];
	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
	///TODO: use the appropriate output function to draw the player with "playerColor"

}

void Player::ClearDrawing(Output* pOutput) const
{
	// To remove the player from cell, draw the player circle with the cell background color

	color cellColor = UI.CellColor_NoCard; //if the cell has no card

	Card* pCard = pCell->GetCard();
	if (pCard != NULL)
		cellColor = pCard->GetCellColor(); //if normal or chess card

	pOutput->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);

	///TODO: Use UI.CellColor_NoCard, UI.CellColor_HasNormCard, UI.CellColor_HasChessCard 
	//       appropriately to set the cellColor variable. 
	//       You will use pCell->GetCard() of class Cell and GetCellColor() of class Card
	//       (Note: NO need for the dynamic_cast here to know the color, 
	//              the virtual GetCellColor() performs the operation)


	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)

}

// ====== Game Functions ======

void Player::Move(Grid* pGrid, int diceNumber)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==
	justRolled = diceNumber;
	//set the new rolled number
	// 1- Set the justRolledDiceNum with the passed diceNumber, this data is used in some cards
	// 2- Get the player current cell position, say "position", and add to it the diceNumber to update it with the new position
	//    Using the appropriate function of CellPosition class
	CellPosition pos = pCell->GetCellPosition();
	int oldCellNum = pos.GetCellNum();
	pos.AddCellNum(diceNumber);

	if (pos.GetCellNum() == oldCellNum)
		return; // if dice goes past the end cell then nothing to update
	// 3- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed "position" (the updated one)
	// the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
	pGrid->UpdatePlayerCell(this, pos);
	// 4- If the destination cell of the move contains another existing player, kill the existing player (Collision Rule)
	Player* pO = pGrid->GetOtherPlayer(pos, this);
	if (pO != NULL)
		pO->Kill(pGrid);
	// 5- Apply() the card of the reached destination cell (if any)
	Card* pCard = pCell->GetCard();
	if (pCard != NULL)
		pCard->Apply(pGrid, this);
	// 6- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)

	if (pCell->GetCellPosition().GetCellNum() == NumVerticalCells * NumHorizontalCells)
		pGrid->SetEndGame(true);
	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).

}
void Player::Kill(Grid* pGrid)
{

	SetLives(lives - 1); //remove life
	SetHealth(INITIAL_HEALTH); //resets health
	if (IsDead())
	{
		ClearDrawing(pGrid->GetOutput()); // make him invisible if dead
		return;
	}
	pGrid->UpdatePlayerCell(this, CellPosition(1)); // returns to cell 1
}

void Player::Reset()
{
	lives = INITIAL_LIVES;
	health = INITIAL_HEALTH;
	justRolled = 0;
}

void Player::AppendPlayerInfo(string& playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(";
	playersInfo += to_string(health) + ", ";
	playersInfo += to_string(lives) + ")";
}
void Player::SetSkipNextRoll(bool s)
{
	skipNextRoll = s;
}

bool Player::GetSkipNextRoll() const
{
	return skipNextRoll;
}