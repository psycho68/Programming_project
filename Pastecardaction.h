#pragma once
#include "Action.h"
class Pastecardaction : public Action
{
	CellPosition pastepos;
public:
	Pastecardaction(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~Pastecardaction();
};

