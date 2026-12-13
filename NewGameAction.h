
#pragma once

#include "Action.h"

class NewGameAction : public Action
{
public:
	NewGameAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute(); // Restarts the game
	virtual ~NewGameAction();
};

