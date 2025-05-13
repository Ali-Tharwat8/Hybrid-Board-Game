#include "CardEleven.h"

// static data are intialized outside the class
int CardEleven::cardPrice = 0;
int CardEleven::fees = 0;
Player* CardEleven::owner = nullptr;
bool CardEleven::isInitialized = false;
bool CardEleven::oneTime = false;

CardEleven::CardEleven(const CellPosition& pos) : Card(pos)
{
	cardNumber = 11;
}

void CardEleven::ReadCardParameters(Grid* pGrid)
{

    if (!isInitialized) //To check if data is already intialized or not
    {
        Input* pIn = pGrid->GetInput();
        Output* pOut = pGrid->GetOutput();

        pOut->PrintMessage("CardEleven: Please enter the card price...");
        cardPrice = pIn->GetInteger(pOut);

        while (cardPrice <= 0)
        {
            pOut->PrintMessage("Invalid price. Enter a positive value...");
            cardPrice = pIn->GetInteger(pOut);
        }

        pOut->PrintMessage("CardEleven: Please enter the fees for landing on this card...");
        fees = pIn->GetInteger(pOut);

        while (fees <= 0)
        {
            pOut->PrintMessage("Invalid fees. Enter a positive value...");
            fees = pIn->GetInteger(pOut);
        }

        isInitialized = true;

        pOut->ClearStatusBar();
    }
}

void CardEleven::Apply(Grid* pGrid, Player* pPlayer)
{

    Card::Apply(pGrid, pPlayer);

    Output* pOut = pGrid->GetOutput();

    if (owner == nullptr) // To check if there an owner or not
    {
        pOut->PrintMessage("This card is unowned. Do you want to buy it? (1 for Yes / 0 for No)");
        int x, y;
        int choice = pGrid->GetInput()->GetInteger(pOut);

        if (choice == 1)
        {
            if (pPlayer->GetWallet() >= cardPrice)
            {
                pPlayer->SetWallet(pPlayer->GetWallet() - cardPrice);
                owner = pPlayer;
                pOut->PrintMessage("You bought CardEleven. Click to continue...");
            }
            else
            {
                pOut->PrintMessage("You don't have enough money to buy this card. Click to continue...");
            }
        }
    }
    else if (owner != pPlayer)
    { // check if cards are bought already or not
        // if yes, player will pay the fees
        // the owner will gain this money in his wallet

        pPlayer->SetWallet(pPlayer->GetWallet() - fees);
        owner->SetWallet(owner->GetWallet() + fees);
        pOut->PrintMessage("You paid fees to the owner of this card. Click to continue...");
    }

    int x, y;
    pGrid->GetInput()->GetPointClicked(x, y);
    pOut->ClearStatusBar();
}

void CardEleven::Save(ofstream& OutFile, ObjTtpe Type)
{
    if (Type == CARD_TYPE)
    {
        int cellNum = CellPosition::GetCellNumFromPosition(position);
        if (!oneTime)
        {
            OutFile << "11 " << cellNum << " " << cardPrice << " " << fees << "\n";
            oneTime = true;
        }
        else
            OutFile << "11 " << cellNum << "\n";
    }
}

void CardEleven::Load(ifstream& Infile, ObjTtpe Type)
{
    if (Type == CARD_TYPE)
    {
        int cellNum;
        if (!oneTime)
        {
            Infile >> cellNum >> cardPrice >> fees;
            position = CellPosition(cellNum);
            oneTime = true;
        }
        else
        {
            Infile >> cellNum;
            position = CellPosition(cellNum);
        }
    }
}

void CardEleven::setIsInitialized()
{
    isInitialized = false;
}

void CardEleven::setOneTime()
{
    oneTime = false;
}

void CardEleven::setOwner()
{
    owner = nullptr;
}

CardEleven* CardEleven::Make_Copy(const CellPosition& newPosition)
{
    return new CardEleven(newPosition);
}

CardEleven::~CardEleven()
{
}
