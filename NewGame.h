#pragma once
#include "Action.h"

class NewGame : public Action
{

public:
	NewGame(ApplicationManager* pApp);

	virtual void Execute(); // Restarts the gamw

	virtual ~NewGame();
};

