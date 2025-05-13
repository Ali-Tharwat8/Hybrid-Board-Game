#include "CardSeven.h"

CardSeven::CardSeven(const CellPosition& pos) : Card(pos)
{
	cardNumber = 7;
}

void CardSeven::Apply(Grid* pGrid, Player* pPlayer)
{
	Card::Apply(pGrid, pPlayer);
	pPlayer->SetExtraTurn(true);
}

void CardSeven::Save(ofstream& OutFile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum = CellPosition::GetCellNumFromPosition(position);
		OutFile << "7 " << cellNum << "\n";
	}
}

void CardSeven::Load(ifstream& Infile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum;
		Infile >> cellNum;
		position = CellPosition(cellNum);
	}
}

CardSeven* CardSeven::Make_Copy(const CellPosition& newPosition)
{
	return new CardSeven(newPosition);
}

CardSeven::~CardSeven()
{
}
