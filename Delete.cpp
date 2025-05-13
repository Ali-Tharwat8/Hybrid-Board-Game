#include "Delete.h"

Delete::Delete(ApplicationManager* pApp) : Action(pApp)
{
}

void Delete::ReadActionParameters()
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Click on the object");
	cellPos = pIn->GetCellClicked();
}

void Delete::Execute()
{
	ReadActionParameters();
	pGrid->RemoveObjectFromCell(cellPos);
	pGrid->GetOutput()->ClearStatusBar();
	//pGrid->GetOutput()->ClearGridArea();

}

Delete::~Delete()
{
}
