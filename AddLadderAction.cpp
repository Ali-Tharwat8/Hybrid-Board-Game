#include "AddLadderAction.h"
#include "Ladder.h"

AddLadderAction::AddLadderAction(ApplicationManager* pApp) : Action(pApp)
{
	valid = true;
}

AddLadderAction::~AddLadderAction()
{
}

void AddLadderAction::ReadActionParameters()
{
	// Get a Pointer to the Input / Output Interfaces
	// Read the startPos parameter
	///TODO: Make the needed validations on the read parameters
	// validation on the start cell

	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	
	pOut->PrintMessage("New Ladder: Click on its Start Cell ...");
	startPos = pIn->GetCellClicked();


	

	if (!startPos.IsValidCell())
	{
		pOut->PrintMessage("Invalid  Start Cell . Action cancelled ");
		return; // Exit early

	}

	// Read the endPos parameter
	pOut->PrintMessage("New Ladder: Click on its End Cell ...");
	endPos = pIn->GetCellClicked();

	if (!endPos.IsValidCell())
	{

		pOut->PrintMessage("Invalid  End Cell .  Action cancelled");
		//pOut->PrintMessage("Invalid  End Cell .  Action cancelled ");
		pOut->PrintMessage("Invalid  End Cell .  Action cancelled ");

		return;

	}

	if (startPos.VCell() <= endPos.VCell()) //before the end cell
	{
		if (startPos.VCell() == 0)  // not in the last row
		{
			pOut->PrintMessage("Start Cell Cannot Be In The Last row");
			return;
		}
		else
			pOut->PrintMessage("End Cell Cannot Be Smaller Than Start Cell");
		return;

	}
	if (startPos.HCell() != endPos.HCell())  // on the same vetrtical line
	{
		pOut->PrintMessage("End Cell And Start Cell Are Not In The Same Column");
		return;

	}

	// Clear messages
	pOut->ClearStatusBar();

}


// Execute the action
void AddLadderAction::Execute()
{
	// The first line of any Action Execution is to read its parameter first 
	// and hence initializes its data members
	ReadActionParameters();


	if (!startPos.IsValidCell() || !endPos.IsValidCell() ||
		startPos.VCell() <= endPos.VCell() || startPos.HCell() != endPos.HCell() ||
		startPos.VCell() == 0)
	{
		return; /* Do not proceed if validation failed */
	}

	// Create a Ladder object with the parameters read from the user
	Ladder* pLadder = new Ladder(startPos, endPos);

	Grid* pGrid = pManager->GetGrid(); // We get a pointer to the Grid from the ApplicationManager
	Output* pOut = pGrid->GetOutput();

	if (pGrid->IsOverlapping(pLadder)) {
		pOut->PrintMessage("Invalid ladder: Overlapping with an existing ladder.");
		delete pLadder;
		return;
	}

	// Add the card object to the GameObject of its Cell:
	bool added = pGrid->AddObjectToCell(pLadder);
	// Attempt to add the snake to the grid

	// if the GameObject cannot be added
	if (!added)
	{
		// Print an appropriate message
		pGrid->PrintErrorMessage("Error: Cell already has an object ! Click to continue ...");

		delete pLadder;
	}
	// the ladder is created and added to the GameObject of its Cell, so we finished executing the AddLadderAction
}
