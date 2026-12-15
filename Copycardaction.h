#pragma once
#include "Action.h"
class Copycardaction : public Action
{
public:
	Copycardaction(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~Copycardaction();
};
