#pragma once
#include "RollDiceAction.h"

class InputDiceValueAction : public RollDiceAction
{
	int diceValue; // user enters this

public:
	InputDiceValueAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();//takes value from user 
	virtual void Execute();            // does the validation and excutes the moving
	virtual ~InputDiceValueAction();
};
