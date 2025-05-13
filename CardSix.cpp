#include "CardSix.h"

CardSix::CardSix(const CellPosition& pos) : Card(pos)
{
	cardNumber = 6;
}

void CardSix::Apply(Grid* pGrid, Player* pPlayer)
{
	Card::Apply(pGrid, pPlayer);

	int lastRollDice = pPlayer->GetjustRolledDiceNum();
	pPlayer->setTurnCount(pPlayer->GetTurnCount() - 1);
	pPlayer->Move(pGrid, -1 * lastRollDice);
}

void CardSix::Save(ofstream& OutFile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum = CellPosition::GetCellNumFromPosition(position);
		OutFile << "6 " << cellNum << "\n";
	}
}

void CardSix::Load(ifstream& Infile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum;
		Infile >> cellNum;
		position = CellPosition(cellNum);
	}
}

CardSix* CardSix::Make_Copy(const CellPosition& newPosition)
{
	return new CardSix(newPosition);
}

CardSix::~CardSix()
{
}
