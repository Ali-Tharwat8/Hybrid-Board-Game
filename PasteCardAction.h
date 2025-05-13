
#pragma once
#include"Action.h"


class PasteCardAction : public Action {
    CellPosition selected_Cell;   // store the position of selected cell
    Card* pCard;
    bool valid;

public:
    PasteCardAction(ApplicationManager* pApp); // Constructor

    virtual void ReadActionParameters();  // Reads the cell to copy from

    virtual void Execute();               // Copies the GameObject

    virtual ~PasteCardAction();                // Virtual Destructor
};
