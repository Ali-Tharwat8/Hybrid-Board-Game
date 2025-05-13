#pragma once
#include"Action.h"


class CutCardAction : public Action {
    CellPosition selected_Cell;   // store the position of selected cell

public:
    CutCardAction(ApplicationManager* pApp); // Constructor

    virtual void ReadActionParameters();  // Reads the cell to copy from

    virtual void Execute();               // Copies the GameObject

    virtual ~CutCardAction();                // Virtual Destructor
};