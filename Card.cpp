#include "Card.h"

int Card::NumCards = 0;

Card::Card(const CellPosition& pos) : GameObject(pos), cardNumber(-1)
{
	NumCards++;
}

void Card::SetCardNumber(int cnum)
{
	if (cnum >= 1 && cnum <= 13)
	{
		cardNumber = cnum;
	}
}

int Card::GetCardNumber() const
{
	return cardNumber;
}

void Card::Draw(Output* pOut) const
{
	pOut->DrawCell(position, cardNumber);
}

void Card::ReadCardParameters(Grid* pGrid)
{
}

void Card::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached card " + to_string(cardNumber) + ". Click to continue ...");
}

int Card::getNumCards()
{
	return NumCards;
}

ObjTtpe Card::getObject()
{
	return CARD_TYPE;
}

Card::~Card()
{
	NumCards--;
}
