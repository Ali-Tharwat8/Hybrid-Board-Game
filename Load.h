#pragma once
#include "Action.h"
class Load : public Action
{
protected:
	string name;

public:

	Load(ApplicationManager* pApp);

	void ReadActionParameters(); // Reads parameters required for action to execute // (code depends on action type so virtual)
	void Execute();  // Executes action (code depends on action type so virtual)

	~Load();  // Virtual Destructor
};

