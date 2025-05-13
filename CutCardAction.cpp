#include "CutCardAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"
#include "PasteCardAction.h"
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


CutCardAction::CutCardAction(ApplicationManager* pApp) : Action(pApp) { }

CutCardAction::~CutCardAction() { }

void CutCardAction::ReadActionParameters() {
    // Get pointers to Grid, Input, and Output
    Grid* pGrid = pManager->GetGrid();
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    // Prompt the user to select the source cell
    pOut->PrintMessage("Click on the source cell...");
    selected_Cell = pIn->GetCellClicked();

    // Getting the cell
    Cell* pCell = pGrid->GetCell(selected_Cell);
    if (!pCell) {
        pGrid->PrintErrorMessage("Invalid Cell. Click Anywhere to continue...");
        return;
    }

    // Check if the cell contains a card and copy it if it exists
    Card* pCard = dynamic_cast<Card*>(pCell->GetGameObject());
    if (!pCard) {
        pGrid->PrintErrorMessage("The Cell Does Not Contain A Card. Click Anywhere to continue...");
        return;
    }

    Card* Copy_Version = NULL;

    int cardnum = pCard->GetCardNumber();
    switch (cardnum) {
    case 1:
        //  Copy_Version = new CardOne(selected_Cell, dynamic_cast<CardOne*>(pCard)); // to copy wallet
        Copy_Version = (dynamic_cast<CardOne*>(pCard))->Make_Copy(selected_Cell, pCard);
        break;

    case 2:
        // Copy_Version = new CardTwo(selected_Cell, dynamic_cast<CardTwo*>(pCard)); // to copy wallet
        Copy_Version = (dynamic_cast<CardTwo*>(pCard))->Make_Copy(selected_Cell, pCard);
        break;

    case 3:
        //  Copy_Version = new CardThree(selected_Cell);
        Copy_Version = (dynamic_cast<CardThree*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 4:
        //  Copy_Version = new CardFour(selected_Cell);
        Copy_Version = (dynamic_cast<CardFour*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 5:
        //  Copy_Version = new CardFive(selected_Cell);
        Copy_Version = (dynamic_cast<CardFive*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 6:
        // Copy_Version = new CardSix(selected_Cell);
        Copy_Version = (dynamic_cast<CardSix*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 7:
        //  Copy_Version = new CardSeven(selected_Cell);
        Copy_Version = (dynamic_cast<CardSeven*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 8:
        //  Copy_Version = new CardEight(selected_Cell);
        Copy_Version = (dynamic_cast<CardEight*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 9:
        //  Copy_Version = new CardNine(selected_Cell, dynamic_cast<CardNine*>(pCard)); // to copy targeted cell
        Copy_Version = (dynamic_cast<CardNine*>(pCard))->Make_Copy(selected_Cell, pCard);
        break;

    case 10:
        //  Copy_Version = new CardTen(selected_Cell);
        Copy_Version = (dynamic_cast<CardTen*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 11:
        //   Copy_Version = new CardEleven(selected_Cell);
        Copy_Version = (dynamic_cast<CardEleven*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 12:
        //  Copy_Version = new CardTwelve(selected_Cell);
        Copy_Version = (dynamic_cast<CardTwelve*>(pCard))->Make_Copy(selected_Cell);
        break;

    case 13:
        //  Copy_Version = new CardThirteen(selected_Cell);
        Copy_Version = (dynamic_cast<CardThirteen*>(pCard))->Make_Copy(selected_Cell);
        break;

    default:
        Copy_Version = NULL;
        break;
    }


    // Store the card in the clipboard
    pGrid->SetClipboard(Copy_Version);
    pGrid->RemoveObjectFromCell(selected_Cell);
    pGrid->PrintErrorMessage("Card cutted successfully! Click Anywhere to continue...");
}



void CutCardAction::Execute() {
    // Read parameters and validate input
    ReadActionParameters();

    // Ensure the clipboard has been updated
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();

    if (pGrid->GetClipboard() == NULL) {
        pGrid->PrintErrorMessage("Cut action failed: No card was cutted . Click anywhere to continue...");
        return;
    }

    // Remove the card from the grid
    if (pGrid->GetClipboard())
        pGrid->RemoveObjectFromCell(selected_Cell);


}