#include "CardTwo.h"

CardTwo::CardTwo(const CellPosition& pos) : Card(pos)
{
	cardNumber = 2;
}

void CardTwo::ReadCardParameters(Grid* pGrid)
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	do
	{
		pOut->PrintMessage("Enter wallet amount with an integer bigger than 0");
		walletAmount = pIn->GetInteger(pOut);
	} while (walletAmount < 1);

	pOut->ClearStatusBar();
}

void CardTwo::Apply(Grid* pGrid, Player* pPlayer)
{
	Card::Apply(pGrid, pPlayer);

	int current_wallet = (pPlayer->GetWallet());
	int next_wallet = current_wallet + walletAmount;
	pPlayer->SetWallet(next_wallet);
}

void CardTwo::Save(ofstream& OutFile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum = CellPosition::GetCellNumFromPosition(position);
		OutFile << "2 " << cellNum << " " << walletAmount << "\n";
	}
}

void CardTwo::Load(ifstream& Infile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum;
		Infile >> cellNum >> walletAmount;
		position = CellPosition(cellNum);
	}
}

CardTwo* CardTwo::Make_Copy(const CellPosition& newPosition, Card* pCard)
{
	CardTwo* pNew = dynamic_cast<CardTwo*>(pCard);
	pNew->walletAmount = (dynamic_cast<CardTwo*>(pCard))->walletAmount;
	return new CardTwo(newPosition, pNew);
}
CardTwo::CardTwo(const CellPosition& newPosition, CardTwo* newCardTwo) : Card(newPosition)
{
	this->cardNumber = 2;
	this->walletAmount = newCardTwo->walletAmount;
}

CardTwo::~CardTwo()
{
}
