#include "CardFive.h"

CardFive::CardFive(const CellPosition& pos) : Card(pos)
{
	cardNumber = 5;
}

void CardFive::Apply(Grid* pGrid, Player* pPlayer)
{
	Card::Apply(pGrid, pPlayer);

	int lastRollDice = pPlayer->GetjustRolledDiceNum();
	pPlayer->setTurnCount(pPlayer->GetTurnCount()-1);
	pPlayer->Move(pGrid, lastRollDice);
}

void CardFive::Save(ofstream& OutFile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum = CellPosition::GetCellNumFromPosition(position);
		OutFile << "5 " << cellNum << "\n";
	}
}

void CardFive::Load(ifstream& Infile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum;
		Infile >> cellNum;
		position = CellPosition(cellNum);
	}
}

CardFive* CardFive::Make_Copy(const CellPosition& newPosition)
{
	return new CardFive(newPosition);
}

CardFive::~CardFive()
{
}
