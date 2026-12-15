#include "ApplicationManager.h"
#include "Grid.h"
#include "AddCardAction.h"
#include "RollDiceAction.h"
#include "InputDiceValueAction.h"
#include "NewGameAction.h"
#include "SwitchToPlayModeAction.h"
#include "SwitchToDesignModeAction.h"
#include "ExitAction.h"
#include "Selectcardaction.h"
#include "Copycardaction.h"
#include "Pastecardaction.h"
#include "Deletecardaction.h"
#include "movecardaction.h"
#include "shufflecardaction.h"
#include "savegridaction.h"
#include "opengridaction.h"

///TODO: Add #include for all action types

ApplicationManager::ApplicationManager()
{
	// Create Input, output and Grid
	pOutput = new Output();
	pInput = pOutput->CreateInput();
	pGrid = new Grid(pInput, pOutput);
}

////////////////////////////////////////////////////////////////////////////////////

ApplicationManager::~ApplicationManager()
{
	delete pGrid;
}

//==================================================================================//
//								Interface Management Functions						//
//==================================================================================//

Grid * ApplicationManager::GetGrid() const
{
	return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
	pGrid->UpdateInterface();
}

//==================================================================================//
//								Actions Related Functions							//
//==================================================================================//

ActionType ApplicationManager::GetUserAction() const
{
	// Ask the input to get the action from the user.
	return pInput->GetUserAction();
}

////////////////////////////////////////////////////////////////////////////////////

// Creates an action and executes it
void ApplicationManager::ExecuteAction(ActionType ActType) 
{
	Action* pAct = NULL;

	// According to Action Type, create the corresponding action object
	switch (ActType)
	{

	case ADD_CARD:
		// create an object of AddCardAction here
		pAct = new AddCardAction(this);
		break;

	case EXIT:
		pAct = new ExitAction(this);
		break;

	case TO_PLAY_MODE:
		pAct = new SwitchToPlayModeAction(this);
		break;

	case ROLL_DICE:
		pAct = new RollDiceAction(this);
		break;

	case TO_DESIGN_MODE:
		pAct = new SwitchToDesignModeAction(this);
		break;
	case SELECT_CARD:
		pAct = new Selectcardaction(this);
		break;

	case COPY_CARD:
		pAct = new Copycardaction(this);
		break;

	case PASTE_CARD:
		pAct = new Pastecardaction(this);
		break;

	case DELETE_CARD:
		pAct = new Deletecardaction(this);
		break;

	case MOVE_CARD:
		pAct = new movecardaction(this);
		break;

	case SHUFFLE_CARD:
		pAct = new shufflecardaction(this);
		break;

	case SAVE_GRID:
		pAct = new savegridaction(this);
		break;
	case OPEN_GRID:
		pAct = new opengridaction(this);
		break;

	case INPUT_DICE_VALUE:
		pAct = new InputDiceValueAction(this);
		break;

	case NEW_GAME:
		pAct = new NewGameAction(this);
		break;
		///TODO: Add a case for EACH Action type in the Design mode or Play mode



	case STATUS:	// a click on the status bar ==> no action
		return;
	}

	// Execute the created action
	if(pAct != NULL)
	{
		pAct->Execute(); // Execute
		delete pAct;	 // Action is not needed any more after executing ==> delete it
		pAct = NULL;
	}
}
