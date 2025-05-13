#pragma once
#include "Action.h"
class EditCard : public Action
{
private:
	CellPosition cellPos;

public:

	EditCard(ApplicationManager* pApp);  

	void ReadActionParameters(); // Reads parameters required for action to execute // (code depends on action type so virtual)
	void Execute();  // Executes action (code depends on action type so virtual)

	virtual ~EditCard();  // Virtual Destructor
};

