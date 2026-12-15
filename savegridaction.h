#pragma once
#include "Action.h"
class savegridaction : public Action
{
	string filename;
public:
	savegridaction(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~savegridaction();
};



