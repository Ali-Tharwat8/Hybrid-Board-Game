#pragma once

#include "ApplicationManager.h"
#include "Player.h"
#include "GameObject.h"

class Action
{
protected:

	ApplicationManager *pManager;	// Actions needs ApplicationManager to do their job
	Grid* pGrid;

public:

	Action(ApplicationManager *pApp);

	virtual void ReadActionParameters() = 0;
	virtual void Execute() = 0;

	virtual ~Action();
};

