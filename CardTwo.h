#pragma once
#include "Card.h"

class CardTwo : public Card
{
private:
	int walletAmount; 

public:
	CardTwo(const CellPosition& pos);

	virtual void ReadCardParameters(Grid* pGrid);
	virtual void Apply(Grid* pGrid, Player* pPlayer);

	void Save(ofstream& OutFile, ObjTtpe Tyoe);
	void Load(ifstream& Infile, ObjTtpe Type);

	CardTwo* CardTwo::Make_Copy(const CellPosition& newPosition, Card* pCard);
	CardTwo::CardTwo(const CellPosition& newPosition, CardTwo* newCardTwo);

	virtual ~CardTwo();
};

