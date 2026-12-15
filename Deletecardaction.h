#pragma once
#include "Action.h"
	class Deletecardaction : public Action
	{
		Card* pdeletecard;
	public:
		Deletecardaction(ApplicationManager* pApp);

		virtual void ReadActionParameters();

		virtual void Execute();

		virtual ~Deletecardaction();
	};


};

