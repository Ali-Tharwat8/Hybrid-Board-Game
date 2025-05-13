#include "SwitchToGameMode.h"

SwitchToGameMode::SwitchToGameMode(ApplicationManager* pApp) : Action(pApp)
{
}

void SwitchToGameMode::ReadActionParameters()
{
}

void SwitchToGameMode::Execute()
{
	pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	pManager->ExecuteAction(NEW_GAME);
	pOut->CreatePlayModeToolBar();
}

SwitchToGameMode::~SwitchToGameMode()
{
}
