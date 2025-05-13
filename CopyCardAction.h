#pragma once
#include"Action.h"


class CopyCardAction : public Action {
    CellPosition selected_Cell;   // store the position of selected cell

public:

    CopyCardAction(ApplicationManager* pApp); // Constructor
    virtual void ReadActionParameters();  // Reads the cell to copy from
    virtual void Execute();               // Copies the GameObject
    virtual ~CopyCardAction();                // Virtual Destructor
};