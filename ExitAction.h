#pragma once

#include "Action.h"

//per1
class ExitAction : public Action
{
public:
	ExitAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute(); // closes the application
	virtual ~ExitAction();
};
