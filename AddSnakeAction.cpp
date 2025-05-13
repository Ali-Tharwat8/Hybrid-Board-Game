#include "AddSnakeAction.h"
#include "Snake.h"

AddSnakeAction::AddSnakeAction(ApplicationManager* pApp) : Action(pApp)
{
	valid = true;
}

AddSnakeAction::~AddSnakeAction()
{
}

void AddSnakeAction::ReadActionParameters()
{
	// Get a Pointer to the Input / Output Interfaces
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	// Read the startPos parameter
	pOut->PrintMessage("New Snake: Click on its Start Cell ...");
	startPos = pIn->GetCellClicked();


	///TODO: Make the needed validations on the read parameters
	// validation on the start cell

	if (!startPos.IsValidCell())
	{
		pOut->PrintMessage("Invalid  Start Cell . Action Cancelled ");
		return; // Exit early

	}

	// Read the endPos parameter
	pOut->PrintMessage("New Snake: Click on its End Cell ...");
	endPos = pIn->GetCellClicked();

	if (!endPos.IsValidCell())
	{
		pOut->PrintMessage("Invalid  End Cell . Action Cancelled ");
		return;

	}

	if (startPos.VCell() >= endPos.VCell()) // after the end cell
	{
		if (startPos.VCell() == 8)  // not in the first row
		{
			pOut->PrintMessage("Start Cell Cannot Be In The First Row");
			return;
		}
		else
			pOut->PrintMessage("End Cell Cannot Be Larger Than Start cell");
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
void AddSnakeAction::Execute()
{
	// The first line of any Action Execution is to read its parameter first 
	// and hence initializes its data members
	ReadActionParameters();


	if (!startPos.IsValidCell() || !endPos.IsValidCell() ||
		startPos.VCell() >= endPos.VCell() || startPos.HCell() != endPos.HCell() ||
		startPos.VCell() == 8)
	{
		return; /* Do not proceed if validation failed */
	}

	// Create a Snake object with the parameters read from the user
	Snake* pSnake = new Snake(startPos, endPos);

	Grid* pGrid = pManager->GetGrid(); // We get a pointer to the Grid from the ApplicationManager
	Output* pOut = pGrid->GetOutput();

	if (pGrid->IsOverlapping(pSnake)) 
	{
		// Print an appropriate error message
		pOut->PrintMessage("Invalid snake: Overlapping with an existing snake or cell is already occupied.");
		delete pSnake;
		return;
	}


	// Add the card object to the GameObject of its Cell:
	bool added = pGrid->AddObjectToCell(pSnake);
	// Attempt to add the snake to the grid

	// if the GameObject cannot be added
	if (!added)
	{
		// Print an appropriate message

		pOut->PrintMessage("Error: Cell already has an object ! Click to continue ...");

		pGrid->PrintErrorMessage("Error: Cell already has an object ! Click to continue ...");

		delete pSnake;
	}
	// the Snake is created and added to the GameObject of its Cell, so we finished executing the AddSnakeAction	
}

