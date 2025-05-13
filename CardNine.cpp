#include "CardNine.h"

CardNine::CardNine(const CellPosition& pos) : Card(pos) 
{
    cardNumber = 9;
}

void CardNine::ReadCardParameters(Grid* pGrid)
{
    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("Please Click on the target cell position...");
    targetCell = pIn->GetCellClicked();

    while (targetCell.GetCellNum() == position.GetCellNum())
    {
        pOut->PrintMessage("Invalid cell. Please Click on any cell except card 9's cell...");
        targetCell = pIn->GetCellClicked();
    }
    while (!targetCell.IsValidCell())
    {
        pOut->PrintMessage("Invalid cell. Please Click on a valid target cell (1 : 99)...");
        targetCell = pIn->GetCellClicked();
    }

    pOut->ClearStatusBar();
}

void CardNine::Apply(Grid* pGrid, Player* pPlayer) 
{

    Card::Apply(pGrid, pPlayer);
    pGrid->UpdatePlayerCell(pPlayer, targetCell);
    pGrid->GetOutput()->PrintMessage("You have be moved to cell number: " + to_string(targetCell.GetCellNum()) + "  . Click anywhere to continue...");
    int x, y;
    pGrid->GetInput()->GetPointClicked(x, y);
    pGrid->GetOutput()->ClearStatusBar();
}

void CardNine::Save(ofstream& OutFile, ObjTtpe Type)
{
    if (Type == CARD_TYPE)
    {
        int cellNum = CellPosition::GetCellNumFromPosition(position);
        int targetCellNumber = CellPosition::GetCellNumFromPosition(targetCell);
        OutFile << "9 " << cellNum << " " << targetCellNumber << "\n";
    }
}

void CardNine::Load(ifstream& Infile, ObjTtpe Type)
{
    if (Type == CARD_TYPE)
    {
        int cellNum;
        int target;
        Infile >> cellNum >> target;
        targetCell = CellPosition(target);
        position = CellPosition(cellNum);
    }
}

CardNine* CardNine::Make_Copy(const CellPosition& newPosition, Card* pCard)
{
    CardNine* pNew = dynamic_cast<CardNine*>(pCard);
    pNew->targetCell = (dynamic_cast<CardNine*>(pCard))->targetCell;
    return new CardNine(newPosition, pNew);
}
CardNine::CardNine(const CellPosition& newPosition, CardNine* newCardNine) : Card(newPosition)
{
    this->cardNumber = 1;
    this->targetCell = newCardNine->targetCell;
}

CardNine::~CardNine()
{
}
