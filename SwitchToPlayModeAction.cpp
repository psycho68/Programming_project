#include "SwitchToPlayModeAction.h"

#include "Grid.h"

//per1
SwitchToPlayModeAction::SwitchToPlayModeAction(ApplicationManager* pApp) : Action(pApp)
{
}
void SwitchToPlayModeAction::ReadActionParameters()
{
	// no parameters to read
}

void SwitchToPlayModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOutput = pGrid->GetOutput();
	pOutput->CreatePlayModeToolBar();
	pGrid->ResetGame();               
	pOutput->PrintMessage("Play mode, roll dice or input dice value.");
}

SwitchToPlayModeAction::~SwitchToPlayModeAction()
{
}
