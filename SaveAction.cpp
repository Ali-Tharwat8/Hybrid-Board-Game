#include "SaveAction.h"

SaveAction::SaveAction(ApplicationManager* pApp) : Action(pApp)
{
	pGrid = pApp->GetGrid();
}

void SaveAction::ReadActionParameters()
{

	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Enter the name of the file");
	name += pIn->GetSrting(pOut);
}

void SaveAction::Execute()
{
	name = "SaveGrid\\\\";
	ReadActionParameters();
	if (".txt" != name.substr(name.length() - 4, 4))
	{
		name += ".txt";
	}
	std::ofstream Outfile(name);

	if (!Outfile.is_open())
	{
		pGrid->PrintErrorMessage("Error in opening the file, Click to continue");
		return;
	}

	Outfile << Ladder::getNumLadders() << "\n";
	pGrid->SaveAll(Outfile, LADDER_TYPE);

	Outfile << Snake::getNumSnakes() << "\n";
	pGrid->SaveAll(Outfile, SNAKE_TYPE);

	Outfile << Card::getNumCards() << "\n";
	pGrid->SaveAll(Outfile, CARD_TYPE);
	pGrid->PrintErrorMessage("Save is completed, Click to continue");

	Outfile.close();

}

SaveAction::~SaveAction()
{
}
