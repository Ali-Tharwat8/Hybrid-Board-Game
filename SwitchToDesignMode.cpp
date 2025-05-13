#include "SwitchToDesignMode.h"
SwitchToDesignMode::SwitchToDesignMode(ApplicationManager* pApp) : Action(pApp)
{
}

void SwitchToDesignMode::ReadActionParameters()
{
}

void SwitchToDesignMode::Execute()
{
	pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	pManager->ExecuteAction(NEW_GAME);
	pOut->CreateDesignModeToolBar();
}

SwitchToDesignMode::~SwitchToDesignMode()
{
}
