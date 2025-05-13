#include "RollDiceAction.h"

#include <time.h> // used to in srand to generate random numbers with different seed
#include <string>
#include <iostream>

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{
	// no parameters to read from user
}

void RollDiceAction::Execute()
{
		
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==
	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	// -- If not ended, do the following --:
	// 2- Generate a random number from 1 to 6 --> This step is done for you
	// 3- Get the "current" player from pGrid
	// 4- Move the currentPlayer using function Move of class player
	// 5- Advance the current player number of pGrid
	// NOTE: the above guidelines are the main ones but not a complete set (You may need to add more steps).
	
	if (pGrid->GetEndGame())
	{
		return;
	}	

	Player* pPlayer = pGrid->GetCurrentPlayer();

	if (pPlayer->IsSkippingTurn()) 
	{
		pGrid->GetOutput()->PrintMessage("Your turn is skipped. Click anywhere to continue...");

		int x, y;
		pGrid->GetInput()->GetPointClicked(x, y);

		pPlayer->SetSkipTurn(false); // Reset the skip flag

		pGrid->GetOutput()->ClearStatusBar();

		pGrid->AdvanceCurrentPlayer(); // Advance to the next player

		return;
	}


	if (pPlayer->HasExtraTurn()) 
	{
		pGrid->GetOutput()->PrintMessage("You have an extra turn. Click to play ...");
		int x, y;
		pGrid->GetInput()->GetPointClicked(x, y);

		pPlayer->SetExtraTurn(false); // Consume the extra turn

		pGrid->GetOutput()->ClearStatusBar();
	}

	srand((int)time(NULL)); // time is for different seed each run
	int diceNumber = 1 + rand() % 6; // from 1 to 6 --> should change seed
	pGrid->PrintErrorMessage("You have get " + std::to_string(diceNumber) + "\t Click to continue");
	pPlayer->Move(pGrid, diceNumber);

	if (!pPlayer->HasExtraTurn()) 
	{
		pGrid->AdvanceCurrentPlayer();
	}
}

RollDiceAction::~RollDiceAction()
{
}
