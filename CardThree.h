#pragma once
#include "Card.h"

class CardThree : public Card
{
public:
	CardThree(const CellPosition& pos); // A Constructor takes card position

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Applies the effect of CardThree on the passed Player by moving the player tp the next ladder

	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	CardThree* CardThree::Make_Copy(const CellPosition& newPosition);

	virtual ~CardThree(); // A Virtual Destructor
};

