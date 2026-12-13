#include "SwitchToDesignModeAction.h"
#include "Grid.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) : Action(pApp)
{
}
void SwitchToDesignModeAction::ReadActionParameters()
{
	// no parameters to read
}

void SwitchToDesignModeAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOutput = pGrid->GetOutput();
	pOutput->CreateDesignModeToolBar();
	pGrid->ResetGame();
	pOutput->ClearStatusBar();
}

SwitchToDesignModeAction::~SwitchToDesignModeAction()
{
}
