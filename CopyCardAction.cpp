#include "CopyCardAction.h"
#include "Grid.h"
#include "Card.h"


CopyCardAction::CopyCardAction(ApplicationManager* pApp) : Action(pApp) { } //constructor

CopyCardAction::~CopyCardAction() {} // destructor

void CopyCardAction::ReadActionParameters() {
    // Get pointers to Grid, Input, and Output
    Grid* pGrid = pManager->GetGrid();
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    // Prompt the user to select the source cell
    pOut->PrintMessage("Click on the source cell...");
    selected_Cell = pIn->GetCellClicked();

    // getting the cell
    Cell* pCell = pGrid->GetCell(selected_Cell);
    if (!pCell) {
        pGrid->PrintErrorMessage("Invalid Cell . Click Anywhere to continue...");
        return;
    }

    // Check if the cell contains a card
    Card* pCard = dynamic_cast<Card*>(pCell->GetGameObject());

    if (!pCard) {
        pGrid->PrintErrorMessage("The Cell Does Not Contain A Card. Click anywhere to continue...");
        return;
    }

    // Store the card in the clipboard
    pGrid->SetClipboard(pCard);

}

void CopyCardAction::Execute() {
    // Read parameters and validate input
    ReadActionParameters();

    // Ensure the clipboard has been updated
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();

    if (pGrid->GetClipboard() == NULL)
        return;
    else pGrid->PrintErrorMessage("Card Copied Successfully . Click Anywhere to continue...");
}