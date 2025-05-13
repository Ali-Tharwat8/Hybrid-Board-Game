#pragma once
#include"Card.h"

class CardNine : public Card
{
	CellPosition targetCell;

public:

CardNine(const CellPosition& pos);

virtual void ReadCardParameters(Grid* pGrid);
virtual void Apply(Grid* pGrid, Player* pPlayer);

void Save(ofstream& OutFile, ObjTtpe Type);
void Load(ifstream& Infile, ObjTtpe Type);

CardNine* CardNine::Make_Copy(const CellPosition& newPosition, Card* pCard);
CardNine(const CellPosition& pos, CardNine* newCardOne); // copy

virtual ~CardNine();
};

