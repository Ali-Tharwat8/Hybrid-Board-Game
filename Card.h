#pragma once

#include "GameObject.h"
#include "Player.h"

class Card : public GameObject
{
private:
	static int NumCards;

protected:
	int cardNumber;

public:
	Card(const CellPosition& pos);

	void SetCardNumber(int cnum);
	int GetCardNumber() const;

	void Draw(Output* pOut) const;

	virtual void ReadCardParameters(Grid* pGrid);
	void Apply(Grid* pGrid, Player* pPlayer);

	void Save(ofstream& OutFile, ObjTtpe Type) {};
	void Load(ifstream& Infile, ObjTtpe Type) {};

	ObjTtpe getObject();

	static int getNumCards();

	virtual ~Card();
};

