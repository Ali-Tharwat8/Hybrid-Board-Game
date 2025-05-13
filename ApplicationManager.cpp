#include "ApplicationManager.h"

#include "AddCardAction.h"
#include "AddSnakeAction.h"
#include "AddLadderAction.h"
#include "EditCard.h"

#include"CopyCardAction.h"
#include"PasteCardAction.h"
#include"CutCardAction.h"

#include "RollDiceAction.h"
#include "InputDice.h"

#include "NewGame.h"
#include "SwitchToGameMode.h"
#include "SwitchToDesignMode.h"

#include "SaveAction.h"
#include "Load.h"

#include "Delete.h"

///TODO: Add #include for all action types

ApplicationManager::ApplicationManager()
{
	// Create Input, output and Grid
	pOut = new Output();
	pIn = pOut->CreateInput();
	pGrid = new Grid(pIn, pOut);

	Grid* pGrid = GetGrid();
	Output* pOut = pGrid->GetOutput();

	for (int i = 0; i < MaxPlayerCount; i++) {
		Player* player = pGrid->GetPlayerByNumber(i);
		if (player) {
			pOut->PrintMessage("Player " + std::to_string(i + 1) + ", choose your special attacks. Click anywhere to continue...");
			int x, y;
			pGrid->GetInput()->GetPointClicked(x, y);
			player->ChooseSpecialAttacks(pGrid);
		}
	}

	pOut->PrintMessage("All players have chosen their special attacks. Click anywhere to continue...");
	int x, y;
	pGrid->GetInput()->GetPointClicked(x, y);
	pOut->ClearStatusBar();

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
	return pIn->GetUserAction();
}

////////////////////////////////////////////////////////////////////////////////////

// Creates an action and executes it
void ApplicationManager::ExecuteAction(ActionType ActType) 
{
	Action* pAct = NULL;

	// According to Action Type, create the corresponding action object
	switch (ActType)
	{
	case ADD_LADDER:
		pAct = new AddLadderAction(this);
		break;

	case ADD_SNAKE:
		pAct = new AddSnakeAction(this);
		break;

	
	case ADD_CARD:
		// create an object of AddCardAction here
		pAct = new AddCardAction(this);
		break;

	case COPY_CARD:
		pAct = new CopyCardAction(this);
		break;


	case PASTE_CARD:
		// create an object of AddCardAction here
		pAct = new PasteCardAction(this);
		break;
	case CUT_CARD:
		pAct = new CutCardAction(this);
		break;
	case SAVE_GRID:
		// create an object of AddCardAction here
		pAct = new SaveAction(this);
		break;
	case EDIT_CARD:
		pAct = new EditCard(this);
		break;
	case OPEN_GRID:
		pAct = new Load(this);
		break;
	case DELETE_OBJECT:
		pAct = new Delete(this);
		break;

	case EXIT:
		break;

	case TO_PLAY_MODE:
		pAct = new SwitchToGameMode(this); // temporary till you made its action class (CHANGE THIS LATTER)
		break;

	case ROLL_DICE:
		// create an object of RollDiceAction here
		pAct = new RollDiceAction(this);
		break;
	case INPUT_DICE:
		pAct = new InputDice(this);
		break;

	case TO_DESIGN_MODE:
		pAct = new SwitchToDesignMode(this); // temporary till you made its action class (CHANGE THIS LATTER)
		break;
	case NEW_GAME:
		pAct = new NewGame(this);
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
