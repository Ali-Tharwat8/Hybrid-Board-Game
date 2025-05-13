#include "CardOne.h"

CardOne::CardOne(const CellPosition & pos) : Card(pos)
{
	cardNumber = 1;
	walletAmount = 0;
}

void CardOne::ReadCardParameters(Grid * pGrid)
{
	
	
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) (numbered below) to implement this function ==
	// 1- Get a Pointer to the Input / Output Interfaces from the Grid
	// 2- Read an Integer from the user using the Input class and set the walletAmount parameter with it
	//    Don't forget to first print to a descriptive message to the user like:"New CardOne: Enter its wallet amount ..."
	// [ Note ]:
	// In CardOne, the only parameter of CardOne is the "walletAmount" value to decrease from player
	// Card parameters are the inputs you need to take from the user in the time of adding the Card in the grid
	// to be able to perform his Apply() action
	// 3- Clear the status bar

	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	do
	{
		pOut->PrintMessage("Enter wallet amount with an integer bigger than 0");
		walletAmount = pIn->GetInteger(pOut);
	} while (walletAmount == -1);

	

	pOut->ClearStatusBar();
}

void CardOne::Apply(Grid* pGrid, Player* pPlayer)
{
		
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) (numbered below) to implement this function ==
	// 1- Call Apply() of the base class Card to print the message that you reached this card number
	// 2- Decrement the wallet of pPlayer by the walletAmount data member of CardOne
	
	Card::Apply(pGrid,pPlayer);
	int current_wallet = (pPlayer->GetWallet());
	int next_wallet = current_wallet - walletAmount;
	pPlayer->SetWallet(next_wallet,cardNumber);
}

void CardOne::Save(ofstream& OutFile, ObjTtpe Type)
{
	if(Type == CARD_TYPE)
	{
		int cellNum = CellPosition::GetCellNumFromPosition(position);
		OutFile << "1 " << cellNum << " " << walletAmount << "\n";
	}
}

void CardOne::Load(ifstream& Infile, ObjTtpe Type)
{
	if (Type == CARD_TYPE)
	{
		int cellNum;
		Infile >> cellNum >> walletAmount;
		position = CellPosition(cellNum);
	}
}

CardOne* CardOne::Make_Copy(const CellPosition& newPosition, Card* pCard)
{
	CardOne* pNew = dynamic_cast<CardOne*>(pCard);
	pNew->walletAmount = (dynamic_cast<CardOne*>(pCard))->walletAmount;
	return new CardOne(newPosition, pNew);
}
CardOne::CardOne(const CellPosition& newPosition, CardOne* newCardOne) : Card(newPosition)
{
	this->cardNumber = 1;
	this->walletAmount = newCardOne->walletAmount;
}

CardOne::~CardOne(void)
{
}
