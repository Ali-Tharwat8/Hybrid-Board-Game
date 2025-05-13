#pragma once

#include "Card.h"

// [ CardOne ] Summary:
// Its Apply() Function: Decrements the value of the passing player’s wallet by a value
// Its Parameters: The Wallet Value to decrease --> put it as a "data member" and read it in ReadCardParameters()

class CardOne :	public Card	
{
private:
	int walletAmount; 

public:
	CardOne(const CellPosition & pos);

	virtual void ReadCardParameters(Grid * pGrid);

	virtual void Apply(Grid* pGrid, Player* pPlayer);
	
	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	CardOne* CardOne::Make_Copy(const CellPosition& newPosition, Card* pCarx);
	CardOne(const CellPosition& pos, CardOne* newCardOne); // copy

	virtual ~CardOne();
};

