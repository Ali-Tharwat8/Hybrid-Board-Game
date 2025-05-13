#pragma once
#include "Action.h"

class SwitchToGameMode : public Action
{

public:

	SwitchToGameMode(ApplicationManager* pApp);

	void ReadActionParameters(); // Reads parameters required for action to execute // (code depends on action type so virtual)
	void Execute();  // Executes action (code depends on action type so virtual)

	virtual ~SwitchToGameMode();  // Virtual Destructor
};

