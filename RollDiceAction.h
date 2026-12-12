#pragma once

#include "Action.h"

class RollDiceAction : public Action
{

	// No parameters for this action


public:
	bool GameAlreadyEnded();        // if game has ended print msg;
	
	void PlayTurn(int diceNumber);  // moves player then goes to the next ones turn

	RollDiceAction(ApplicationManager *pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~RollDiceAction();
};

