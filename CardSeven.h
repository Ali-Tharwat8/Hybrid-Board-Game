#pragma once
#include"Card.h"

class CardSeven : public Card
{
public:
	CardSeven(const CellPosition& pos);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	CardSeven* CardSeven::Make_Copy(const CellPosition& newPosition);
	virtual ~CardSeven();
};

