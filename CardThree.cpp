#include "CardThree.h"
#include "Ladder.h"

CardThree::CardThree(const CellPosition& pos) : Card(pos)
{
	cardNumber = 3;
}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
	Card::Apply(pGrid, pPlayer);

	CellPosition Current_Player_cellpos = pPlayer->GetCell()->GetCellPosition();
	
	Ladder* pLadder = pGrid->GetNextLadder(Current_Player_cellpos);
	
	

	if (pLadder)
	{
		
		CellPosition Next_Player_cellpos = pLadder->GetPosition();
		pGrid->UpdatePlayerCell(pPlayer, Next_Player_cellpos);

		pLadder->Apply(pGrid,pPlayer);
		// The Update is in the Apply. I do not need to recall it here again.
	}
	else
	{
		pGrid->GetOutput()->PrintMessage("No ladder ahead! Your turn ends here.");
	}
}

void CardThree::Save(ofstream& OutFile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum = CellPosition::GetCellNumFromPosition(position);
		OutFile << "3 " << cellNum << "\n";
	}
}

void CardThree::Load(ifstream& Infile, ObjTtpe Type)
{
	
	if (Type == CARD_TYPE)
	{
		int cellNum;
		Infile >> cellNum;
		position = CellPosition(cellNum);
	}
}

CardThree* CardThree::Make_Copy(const CellPosition& newPosition)
{
	return new CardThree(newPosition);
}

CardThree::~CardThree()
{
}
