#pragma once
#include "Action.h"
class movecardaction : public Action
{
	CellPosition movepos;
public:
	movecardaction(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~movecardaction();
};