#pragma once

#include "GameObject.h"


class Ladder : public GameObject
{
	CellPosition endCellPos;
	static int NumLadders;

public:

	Ladder(const CellPosition& startCellPos, const CellPosition& endCellPos);

	virtual void Draw(Output* pOut) const;

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual bool IsOverlapping(GameObject* newObj);
	static int getNumLadders();

	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	ObjTtpe getObject();

	CellPosition getEndCellPos();

	virtual ~Ladder(); // Virtual destructor
};