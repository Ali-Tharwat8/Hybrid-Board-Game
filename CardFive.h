#pragma once
#include"Card.h"

class CardFive : public Card
{
public:
	CardFive(const CellPosition& pos);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	CardFive* CardFive::Make_Copy(const CellPosition& newPosition);

	virtual ~CardFive();
};

