#include "AddCardAction.h"

#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardSeven.h"
#include "CardEight.h"
#include "CardNine.h"
#include "CardTen.h"
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"

AddCardAction::AddCardAction(ApplicationManager* pApp) : Action(pApp), cardPosition(-1), cardNumber(-1)
{
	valid = true;
	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}

void AddCardAction::ReadActionParameters()
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Get a Pointer to the Input / Output Interfaces //
	// 2- Read the "cardNumber" parameter and set its data member
	// 3- Read the "cardPosition" parameter (its cell position) and set its data member
	// 4- Make the needed validations on the read parameters
	// 5- Clear status bar
	
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Enter the number of the card");
	cardNumber = pIn->GetInteger(pOut);

	if (cardNumber >= 1 && cardNumber <= 13)
	{
		pOut->PrintMessage("Click on the cell you want");
		cardPosition = pIn->GetCellClicked();
		if (cardPosition.IsValidCell())
		{
			pOut->ClearStatusBar();
		}
		else
		{
			cardPosition = -1;
			pGrid->PrintErrorMessage("Invalid cell");
			valid = false;
		}
	}
	else
	{
		cardNumber = -1;
		pGrid->PrintErrorMessage("Invalid Number");
		valid = false;
		return;
	}
}
void AddCardAction::Execute() 
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==
	// 1- The first line of any Action Execution is to read its parameter first
	// 2- Switch case on cardNumber data member and create the appropriate card object type
	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
	// Here, the card is created and added to the GameObject of its Cell, so we finished executing the AddCardAction

	Card* pCard = NULL; // will point to the card object type
	ReadActionParameters();

	if(valid)
	{
		switch (cardNumber)
		{
		case 1:
			pCard = new CardOne(cardPosition);
			break;
		case 2:
			pCard = new CardTwo(cardPosition);
			break;
		case 3:
			pCard = new CardThree(cardPosition);
			break;
		case 4:
			pCard = new CardFour(cardPosition);
			break;
		case 5:
			pCard = new CardFive(cardPosition);
			break;
		case 6:
			pCard = new CardSix(cardPosition);
			break;
		case 7:
			pCard = new CardSeven(cardPosition);
			break;
		case 8:
			pCard = new CardEight(cardPosition);
			break;
		case 9:
			pCard = new CardNine(cardPosition);
			break;
		case 10:
			pCard = new CardTen(cardPosition);
			break;
		case 11:
			pCard = new CardEleven(cardPosition);
			break;
		case 12:
			pCard = new CardTwelve(cardPosition);
			break;
		case 13:
			pCard = new CardThirteen(cardPosition);
			break;
		default:
			break;
		}
	}
	if (pCard)
	{
		if (pGrid->AddObjectToCell(pCard))
		{
			pCard->ReadCardParameters(pGrid);
		}
		else
		{
			pGrid->PrintErrorMessage("Invalid");
			delete pCard;
		}
	}

}
