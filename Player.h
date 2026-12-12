#pragma once

#include "Grid.h"
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	                       // player number does NOT change after construction (const.)

	int lives;	     	   // current number of player lives
	int health;		       // current value of player's health
	int justRolledDiceNum; // the current dice number which is just rolled by the player

	static const int INITIAL_LIVES = 3;    // lives at start
	static const int INITIAL_HEALTH = 100; // health at start and after death
	
public:

	Player(Cell * pCell, int playerNum); // Constructor making any needed initializations

	// ====== Setters and Getters ======

	void SetCell(Cell * cell);		// A setter for the pCell
	Cell* GetCell() const;			// A getter for the pCell

	void SetLives(int lives);		// A setter for the lives
	int GetLives() const;			// a getter for the lives

	///TODO: You can add setters and getters for data members here (if needed)
	void SetHealth(int health);		// get health
	int GetHealth() const;			// get the health

	int GetPlayerNum() const;		// get the player number
	int GetJustRolled() const; // get last rolled dice number
	bool IsDead() const;			// true if the player has no lives left so we can make him stop play

	// ====== Drawing Functions ======

	void Draw(Output* pOutput) const;			// Draws the Player's Circle on its current cell

	void ClearDrawing(Output* pOutput) const;	// Clears the Player's Circle from its current cell

	// ====== Game Functions ======

	void Move(Grid * pGrid, int diceNumber);	// Moves the Player with the passed diceNumber 
	                                            // and Applies the card's effect (if any) of the destination cell 
	void Kill(Grid* pGrid); //kills a player

	void Reset(); // resets everything to initial (lives, health etc.)
	
	void AppendPlayerInfo(string & playersInfo) const; // Appends player's info to the input string, 
	                                                   // for example: P0(health, lives)

};

