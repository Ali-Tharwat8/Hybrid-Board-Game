#include "CardFour.h"
#include "Snake.h"
CardFour::CardFour(const CellPosition& pos) : Card(pos)
{
	cardNumber = 4;
}

void CardFour::Apply(Grid* pGrid, Player* pPlayer)
{
	Card::Apply(pGrid, pPlayer);

	CellPosition Current_Player_cellpos = pPlayer->GetCell()->GetCellPosition();

	Snake* pSnake = pGrid->GetNextSnake(Current_Player_cellpos);


	if (pSnake)
	{
		CellPosition Next_Player_cellpos = pSnake->GetPosition();

		pGrid->UpdatePlayerCell(pPlayer, Next_Player_cellpos);

		pSnake->Apply(pGrid, pPlayer);
		// The Update is in the Apply. I do not need to recall it here again.

	}
	else
	{
		pGrid->GetOutput()->PrintMessage("No snake ahead! Your turn ends here.");
	}
}

void CardFour::Save(ofstream& OutFile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum = CellPosition::GetCellNumFromPosition(position);
		OutFile << "4 " << cellNum << "\n";
	}
}

void CardFour::Load(ifstream& Infile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum;
		Infile >> cellNum;
		position = CellPosition(cellNum);
	}
}

CardFour* CardFour::Make_Copy(const CellPosition& newPosition)
{
	return new CardFour(newPosition);
}

CardFour::~CardFour()
{
}
