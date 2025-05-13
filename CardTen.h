#pragma once
#include "Card.h"

class CardTen : public Card
{
    static int cardPrice;     // Price to buy all CardTen cells
    static int fees;          // Fees to pay when landing on a CardTen cell
    static Player* owner;     // Pointer to the player who owns the CardTen cells
    static bool oneTime;

    static bool isInitialized; // To track if cardPrice and fees are already initialized
public:

    CardTen(const CellPosition& pos);

    virtual void ReadCardParameters(Grid* pGrid);

    virtual void Apply(Grid* pGrid, Player* pPlayer);
    void Save(ofstream& OutFile, ObjTtpe Type);
    void Load(ifstream& Infile, ObjTtpe Type);

    static void setIsInitialized();
    static void setOneTime();
    static void setOwner();

    CardTen* CardTen::Make_Copy(const CellPosition& newPosition);

    virtual ~CardTen();
};

