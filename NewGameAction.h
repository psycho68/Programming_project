
#pragma once

#include "Action.h"

class NewGameAction : public Action
{
public:
	NewGameAction(ApplicationManager* pApp);

	virtual void Execute(); // Restarts the game

	virtual ~NewGameAction();
};

