#include "NewGame.h"
#include "CardTen.h"
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"


NewGame::NewGame(ApplicationManager* pApp) : Action(pApp)
{
}
void NewGame::ReadActionParameters()
{
}

void NewGame::Execute()
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	CellPosition cellPos(1);
	Cell* cell = new Cell(cellPos);
	for (int i = 0; i < 4; i++)
	{
		pGrid->setCurrPlayerNumber(i);
		pGrid->UpdatePlayerCell(pGrid->GetCurrentPlayer(), cellPos);
		pGrid->GetCurrentPlayer()->SetWallet(100);
		pGrid->GetCurrentPlayer()->setTurnCount();
	}
	pGrid->setCurrPlayerNumber(0);
	pGrid->SetEndGame(false);
	CardTen::setOwner();
	CardEleven::setOwner();
	CardTwelve::setOwner();
	CardThirteen::setOwner();

}

NewGame::~NewGame()
{
}
