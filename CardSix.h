#pragma once
#include"Card.h"

class CardSix : public Card
{
public:	
	CardSix(const CellPosition& pos);

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	CardSix* CardSix::Make_Copy(const CellPosition& newPosition);

	virtual ~CardSix();
};

