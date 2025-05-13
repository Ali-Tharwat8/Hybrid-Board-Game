#include "Snake.h"
#include "Player.h"


int Snake::NumSnakes = 0;

Snake::Snake(const CellPosition& startCellPos, const CellPosition& endCellPos) : GameObject(startCellPos)
{
    this->endCellPos = endCellPos;
    NumSnakes++;
    ///TODO: Do the needed validation
}

void Snake::Draw(Output* pOut) const
{
    pOut->DrawSnake(position, endCellPos);
}

void Snake::Apply(Grid* pGrid, Player* pPlayer)
{
    ///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
    // == Here are some guideline steps (numbered below) to implement this function ==
    // 1- Print a message "You have reached a Snake. Click to continue ..." and wait mouse click
    // 2- Apply the Snake's effect by moving the player to the endCellPos
    //    Review the "pGrid" functions and decide which function can be used for that

    pGrid->GetOutput()->PrintMessage("You have reached a Snake. Click to continue ...");
    int x, y;
    pGrid->GetInput()->GetPointClicked(x, y);
    CellPosition final_Player_Pos = this->getEndCellPos();
    pGrid->UpdatePlayerCell(pPlayer, final_Player_Pos);
    pGrid->GetOutput()->PrintMessage(" You slid down the snake . Click to continue ...");
    pGrid->GetInput()->GetPointClicked(x, y);
    pGrid->GetOutput()->ClearStatusBar();
    Cell* cell = pPlayer->GetCell();
    GameObject* pGameObj = cell->GetGameObject();
    if (pGameObj)
        pGameObj->Apply(pGrid, pPlayer);
}

bool Snake::IsOverlapping(GameObject* newObj)
{
    if (newObj->getObject() != SNAKE_TYPE && newObj->getObject() != LADDER_TYPE) 
    {
        return false;
    }
    CellPosition new_Start = newObj->GetPosition();
    CellPosition new_End = newObj->getEndCellPos();
    
     if (newObj->getObject() == SNAKE_TYPE)
     {
            if (new_Start.HCell() == position.HCell() &&
                (new_Start.VCell() >= position.VCell() && (new_Start.VCell() <= endCellPos.VCell()) ||
                    (new_End.VCell() >= position.VCell()) && (new_End.VCell() <= endCellPos.VCell()) ||
                    (new_Start.VCell() < position.VCell() && new_End.VCell() > endCellPos.VCell())))
            {
                return true;
            }
        return false;
     }

     if (newObj->getObject() == LADDER_TYPE)
     {
         if (new_End.VCell() == position.VCell() && new_End.HCell() == position.HCell())
             return true;
         return false;
     }
}

int Snake::getNumSnakes()
{
    return NumSnakes;
}

void Snake::Save(ofstream& OutFile, ObjTtpe Type)
{
    if (Type == SNAKE_TYPE)
    {
        int startCellNum = CellPosition::GetCellNumFromPosition(position);
        int endCellNum = CellPosition::GetCellNumFromPosition(endCellPos);
        OutFile << startCellNum << " " << endCellNum << "\n";
    }
}

void Snake::Load(ifstream& Infile, ObjTtpe Type)
{
    if (Type == SNAKE_TYPE)
    {
        int startCell;
        int endCell;
        Infile >> startCell >> endCell;
        position = CellPosition(startCell);
        endCellPos = CellPosition(endCell);
    }
}

ObjTtpe Snake::getObject()
{
    return SNAKE_TYPE;
}

CellPosition Snake::getEndCellPos()
{
    return endCellPos;
}

Snake::~Snake()
{
    NumSnakes--;
}
