#include "ExitAction.h"

#include "Grid.h"

ExitAction::ExitAction(ApplicationManager* pApp) : Action(pApp)
{
}

void ExitAction::ReadActionParameters()
{
	// no parameters to read
}

void ExitAction::Execute()
{
	pManager->GetGrid()->GetOutput()->PrintMessage("Exiting the Game");
}

ExitAction::~ExitAction()
{
}