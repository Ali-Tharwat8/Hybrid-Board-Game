#include "Ladder.h"
#include "Player.h"

int Ladder::NumLadders = 0;

Ladder::Ladder(const CellPosition& startCellPos, const CellPosition& endCellPos) : GameObject(startCellPos)
{
    this->endCellPos = endCellPos;
    NumLadders++;
    ///TODO: Do the needed validation
}

void Ladder::Draw(Output* pOut) const
{
    pOut->DrawLadder(position, endCellPos);
}

void Ladder::Apply(Grid* pGrid, Player* pPlayer)
{


    ///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
    // == Here are some guideline steps (numbered below) to implement this function ==
    // 1- Print a message "You have reached a ladder. Click to continue ..." and wait mouse click
     // 2- Apply the ladder's effect by moving the player to the endCellPos
    //    Review the "pGrid" functions and decide which function can be used for that

    pGrid->GetOutput()->PrintMessage("You have reached a ladder. Click to continue ...");
    int x, y;
    pGrid->GetInput()->GetPointClicked(x, y);
    CellPosition final_Player_Pos = this->getEndCellPos();
    pGrid->UpdatePlayerCell(pPlayer, final_Player_Pos);
    pGrid->GetOutput()->PrintMessage("You climbed the ladder. Click to continue ...");
    pGrid->GetInput()->GetPointClicked(x, y);
    pGrid->GetOutput()->ClearStatusBar();
    Cell* cell = pPlayer->GetCell();
    GameObject* pGameObj = cell->GetGameObject();
    if (pGameObj)
        pGameObj->Apply(pGrid, pPlayer);
}

bool Ladder::IsOverlapping(GameObject* newObj)
{
    if (newObj->getObject() != LADDER_TYPE && newObj->getObject() != SNAKE_TYPE)
    {
        return false;
    }

    CellPosition new_Start = newObj->GetPosition();
    CellPosition new_End = newObj->getEndCellPos();

        if (newObj->getObject() == LADDER_TYPE)
        {
            if (new_Start.HCell() == position.HCell() &&
               (new_Start.VCell() <= position.VCell() && (new_Start.VCell() >= endCellPos.VCell()) ||
               (new_End.VCell() <= position.VCell()) && (new_End.VCell() >= endCellPos.VCell()) ||
               (new_Start.VCell() > position.VCell() && new_End.VCell() < endCellPos.VCell())))
            {
                return true;
            }
        return false;
        }

        if (newObj->getObject() == SNAKE_TYPE)
        {
            if (new_Start.VCell() == endCellPos.VCell() && new_Start.HCell() == endCellPos.HCell())
                return true;
            return false;
        }
   
}

int Ladder::getNumLadders()
{
    return NumLadders;
}

void Ladder::Save(ofstream& OutFile, ObjTtpe Type)
{
    if (Type == LADDER_TYPE)
    {
        int startCellNum = CellPosition::GetCellNumFromPosition(position);
        int endCellNum = CellPosition::GetCellNumFromPosition(endCellPos);
        OutFile << startCellNum << " " << endCellNum << "\n";
    }
}

void Ladder::Load(ifstream& Infile, ObjTtpe Type)
{
    
    if(Type == LADDER_TYPE)
    {
        int startCell;
        int endCell;
        Infile >> startCell >> endCell;
        position = CellPosition(startCell);
        endCellPos = CellPosition(endCell);
    }
}

ObjTtpe Ladder::getObject()
{
    return LADDER_TYPE;
}

CellPosition Ladder::getEndCellPos()
{
    return endCellPos;
}


Ladder::~Ladder()
{
    NumLadders--;
}
