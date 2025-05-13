#pragma once
#include "Action.h"

class AddCardAction : public Action
{
	int cardNumber;
	CellPosition cardPosition;
	bool valid;
	
public:
	AddCardAction(ApplicationManager *pApp);
		
	virtual void ReadActionParameters();
	
	virtual void Execute(); // Creates a new Card Object of the specific Card Number
	                        // and Reads the Parameters of This Card Number (if any)
	                        // then Sets this Card Object to GameObject Pointer of its Cell
	
	virtual ~AddCardAction(); // A Virtual Destructor
};

