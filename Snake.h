#pragma once
class Gameobject;
#include "GameObject.h"


class Snake : public GameObject
{
private:
	CellPosition endCellPos;
	static int NumSnakes;

public:

	Snake(const CellPosition& startCellPos, const CellPosition& endCellPos);

	virtual void Draw(Output* pOut) const;

	virtual void Apply(Grid* pGrid, Player* pPlayer);

	virtual bool IsOverlapping(GameObject* newObj);

	static int getNumSnakes();

	void Save(ofstream& OutFile, ObjTtpe Type);
	void Load(ifstream& Infile, ObjTtpe Type);

	ObjTtpe getObject();

	CellPosition getEndCellPos();

	virtual ~Snake();
};

