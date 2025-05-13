#include "InputDice.h"

InputDice::InputDice(ApplicationManager* pApp) : Action(pApp), DiceNumber(0)
{
}

void InputDice::ReadActionParameters()
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Enter the dice Number");
	DiceNumber = pIn->GetInteger(pOut);
}

void InputDice::Execute()
{
	ReadActionParameters();
	Player* pPlayer = pGrid->GetCurrentPlayer();
	pPlayer->Move(pGrid, DiceNumber);
	pGrid->GetOutput()->ClearStatusBar();
	pGrid->AdvanceCurrentPlayer();
}

InputDice::~InputDice()
{
}
