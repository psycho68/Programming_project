#include "SwitchToDesignModeAction.h"
#include "Grid.h"

SwitchToDesignModeAction::SwitchToDesignModeAction(ApplicationManager* pApp) : Action(pApp)
{
}

void SwitchToDesignModeAction::Execute()
{
	ReadActionParameters();

	Grid* pGrid = pManager->GetGrid();
	Output* pOutput = pGrid->GetOutput();

	pOutput->CreateDesignModeToolBar();
	pGrid->ResetGame();
	pOutput->ClearStatusBar();
}

SwitchToDesignModeAction::~SwitchToDesignModeAction()
{
}
