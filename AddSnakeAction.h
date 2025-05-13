#pragma once
#include "Action.h"

class AddSnakeAction : public Action
{
private:
	CellPosition startPos;
	CellPosition endPos;
	bool valid;

public:

	AddSnakeAction(ApplicationManager* pApp); // A Constructor

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~AddSnakeAction(); // Virtual Destructor

};
