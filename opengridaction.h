#pragma once
#include "Action.h"
class opengridaction : public Action
{
	string filename;
public:
	opengridaction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	virtual ~opengridaction();

};
