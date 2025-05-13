#pragma once
#include "Card.h"

class CardEight : public Card
{
public:

CardEight(const CellPosition& pos);

void Apply(Grid* pGrid, Player* pPlayer);

void Save(ofstream& OutFile, ObjTtpe Type);
void Load(ifstream& Infile, ObjTtpe Type);

Card* CardEight::Make_Copy(const CellPosition& newPosition);

virtual ~CardEight();
};

