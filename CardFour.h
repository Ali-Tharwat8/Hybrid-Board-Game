#pragma once
#include "Card.h"

class CardFour : public Card
{
public:
	CardFour(const CellPosition & pos);

	virtual void Apply(Grid* pGrid, Player* pPlayer); // Applies the effect of CardThree on the passed Player by moving the player tp the next snake
	
	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	CardFour* CardFour::Make_Copy(const CellPosition& newPosition);

	virtual ~CardFour(); // A Virtual Destructor
};

