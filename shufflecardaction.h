#pragma once
#include"Action.h"
class shufflecardaction : public Action
{
	CellPosition newPosition;

public:
	shufflecardaction(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~shufflecardaction();
};

