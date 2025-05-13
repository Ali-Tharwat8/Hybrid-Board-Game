#pragma once

#include "Grid.h"
#include <fstream>
#include <string>

class GameObject
{
protected:
	CellPosition position; 

public:
	GameObject(const CellPosition& pos);

	CellPosition GetPosition() const;

	// ============ Virtual Functions ============

	virtual void Draw(Output* pOut) const = 0;

	virtual void Apply(Grid* pGrid, Player* pPlayer) = 0;

	virtual void Save(ofstream& OutFile, ObjTtpe Type) = 0;	// Saves the GameObject parameters to the file
	virtual void Load(ifstream& Infile, ObjTtpe Type) = 0;	// Loads and Reads the GameObject parameters from the file

	virtual bool IsOverlapping(GameObject* newObj) { return false; }

	virtual ObjTtpe getObject() = 0;

	virtual CellPosition getEndCellPos();

	virtual void ReadCardParameters(Grid* pGrid);

	virtual ~GameObject(); // Virtual destructor
};

