#include "PasteCardAction.h"
#include "Grid.h"
#include "Input.h"
#include "Output.h"
#include "Card.h"
#include "GameObject.h"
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

PasteCardAction::PasteCardAction(ApplicationManager* pApp) : Action(pApp) { } // Constructor


void PasteCardAction::ReadActionParameters() {
    Grid* pGrid = pManager->GetGrid();
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("Click on the destination cell...");
    selected_Cell = pIn->GetCellClicked();

    // Get the destination cell
    Cell* pCell = pGrid->GetCell(selected_Cell);
    if (!pCell) {
        pGrid->PrintErrorMessage("Invalid cell. Click anywhere to continue...");
        return;
    }

    // If the cell already has a card
    if (pCell->HasCard()) {
        pGrid->PrintErrorMessage("Destination cell already contains a card. Click anywhere to continue...");
        return;
    }

    // Check if there is a card in the clipboard
    if (pGrid->GetClipboard() == nullptr) {
        pGrid->PrintErrorMessage("No card found in the clipboard. Click anywhere to continue...");
        return;
    }

    pOut->ClearStatusBar();
}

void PasteCardAction::Execute() {
    Grid* pGrid = pManager->GetGrid();
    ReadActionParameters();
    if (pGrid->GetClipboard()) { // Only execute if there is a card to paste
        int Number = pGrid->GetClipboard()->GetCardNumber();
        Card* pCard = NULL; // Will point to the card object type
        switch (Number) {
        case 1: {
            pCard = (dynamic_cast<CardOne*>(pCard))->Make_Copy(selected_Cell, pGrid->GetClipboard());
        }
              break;
        case 2: {
            pCard = (dynamic_cast<CardTwo*>(pCard))->Make_Copy(selected_Cell, pGrid->GetClipboard());
        }
              break;
        case 3: {
            pCard = (dynamic_cast<CardThree*>(pCard))->Make_Copy(selected_Cell);
        }
              break;
        case 4: {
            pCard = (dynamic_cast<CardFour*>(pCard))->Make_Copy(selected_Cell);
        }
              break;
        case 5: {
            pCard = (dynamic_cast<CardFive*>(pCard))->Make_Copy(selected_Cell);
        }
              break;
        case 6: {
            pCard = (dynamic_cast<CardSix*>(pCard))->Make_Copy(selected_Cell);
        }
              break;
        case 7: {
            pCard = (dynamic_cast<CardSeven*>(pCard))->Make_Copy(selected_Cell);
        }
              break;
        case 8: {
            pCard = (dynamic_cast<CardEight*>(pCard))->Make_Copy(selected_Cell);
        }
              break;
        case 9: {
            pCard = (dynamic_cast<CardNine*>(pCard))->Make_Copy(selected_Cell, pGrid->GetClipboard());
        }
              break;
        case 10: {
            pCard = (dynamic_cast<CardTen*>(pCard))->Make_Copy(selected_Cell);
        }
               break;
        case 11: {
            pCard = (dynamic_cast<CardEleven*>(pCard))->Make_Copy(selected_Cell);
        }
               break;
        case 12: {
            pCard = (dynamic_cast<CardTwelve*>(pCard))->Make_Copy(selected_Cell);
        }
               break;
        case 13: {
            pCard = (dynamic_cast<CardThirteen*>(pCard))->Make_Copy(selected_Cell);
        }
               break;
        default:
            break;
        }

        // Add the card to the grid
        pGrid->AddObjectToCell(pCard);

        // Clear the clipboard after pasting
        pGrid->SetClipboard(NULL);
    }
}

PasteCardAction::~PasteCardAction() {  } // Destructor