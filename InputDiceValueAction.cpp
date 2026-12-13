#include "InputDiceValueAction.h"

#include "Grid.h"

InputDiceValueAction::InputDiceValueAction(ApplicationManager* pApp) : RollDiceAction(pApp), diceValue(0)
{
}

void InputDiceValueAction:: ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Input* pInput = pGrid->GetInput();
	Output* pOutput = pGrid->GetOutput();
	pOutput->PrintMessage("Enter the dice value (1 to 6): ");
	diceValue = pInput->GetInteger(pOutput);
	pOutput->ClearStatusBar();
}

void InputDiceValueAction::Execute()
{
	ReadActionParameters();
	if (GameAlreadyEnded())
		return;
	if (diceValue < 1 || diceValue > 6)
	{
		pManager->GetGrid()->PrintErrorMessage("Invalid value! It must be from 1 to 6.");
		return;
	}
	PlayTurn(diceValue);
}

InputDiceValueAction::~InputDiceValueAction()
{
}
