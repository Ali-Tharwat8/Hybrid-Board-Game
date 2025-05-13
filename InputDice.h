#pragma once
#include "Action.h"
class InputDice : public Action
{
private:
	int DiceNumber;
public:

	InputDice(ApplicationManager* pApp);

	virtual void ReadActionParameters();

	virtual void Execute();

	virtual ~InputDice();
};

