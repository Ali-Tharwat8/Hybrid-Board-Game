#pragma once
#include "Action.h"
class NewGame : public Action
{
public:
	NewGame(ApplicationManager* pApp);

	void ReadActionParameters();// Reads parameters required for action to execute // (code depends on action type so virtual)
	void Execute();  // Executes action (code depends on action type so virtual)

	virtual ~NewGame();  // Virtual Destructor
};

