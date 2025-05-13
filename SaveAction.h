#pragma once
#include "Action.h"
#include "Card.h"
#include "Snake.h"
#include "Ladder.h"
class SaveAction : public Action
{
private:
	Grid* pGrid;
	string name;
public:

	SaveAction(ApplicationManager* pApp);  // Constructor

	// ============ Virtual Functions ============

	void ReadActionParameters(); // Reads parameters required for action to execute 
	// (code depends on action type so virtual)

	void Execute();  // Executes action (code depends on action type so virtual)

	virtual ~SaveAction();  // Virtual Destructor
};

