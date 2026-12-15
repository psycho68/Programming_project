#pragma once
#include "Action.h"

class Selectcardaction : public Action
{
	CellPosition cardposition;
	bool quit;
public:
	Selectcardaction(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~Selectcardaction();
};



