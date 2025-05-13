#include "Load.h"

#include "Ladder.h"
#include "Snake.h"

#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardSeven.h"
#include "CardEight.h"
#include "CardNine.h"
#include "CardTen.h"
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"

Load::Load(ApplicationManager* pApp) : Action(pApp)
{
}

void Load::ReadActionParameters()
{
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Enter the name of the file");
	name += pIn->GetSrting(pOut);
	pOut->ClearStatusBar();
}

void Load::Execute()
{

	name = "SaveGrid\\\\";
	ReadActionParameters();
	if (".txt" != name.substr(name.length() - 4, 4))
	{
		name += ".txt";
	}
	std::ifstream infile(name);

	if (!infile.is_open())
	{
		pGrid->PrintErrorMessage("Error in opening the file, the file does not exist, Click to continue");
		return;
	}
	pGrid->DeleteAllObjects();
	GameObject* pObject = nullptr;
	int numLadders;
	infile >> numLadders;
	int startCell, endCell;

	for (int i = 0; i < numLadders; i++)
	{
		pObject = new Ladder({}, {});
		pObject->Load(infile, LADDER_TYPE);
		pGrid->AddObjectToCell(pObject);
		pObject = nullptr;
	}
	int numSnakes;
	infile >> numSnakes;
	for (int i = 0; i < numSnakes; i++)
	{
		pObject = new Snake({}, {});
		pObject->Load(infile, SNAKE_TYPE);
		pGrid->AddObjectToCell(pObject);
		pObject = nullptr;
	}
	int numCards;
	int cardtype = 0;
	infile >> numCards;
	for (int i = 0; i < numCards; i++)
	{
		infile >> cardtype;
		switch (cardtype)
		{
		case 1: pObject = new CardOne({}); break;
		case 2: pObject = new CardTwo({}); break;
		case 3: pObject = new CardThree({}); break;
		case 4: pObject = new CardFour({}); break;
		case 5: pObject = new CardFive({}); break;
		case 6: pObject = new CardSix({}); break;
		case 7: pObject = new CardSeven({}); break;
		case 8: pObject = new CardEight({}); break;
		case 9: pObject = new CardNine({}); break;
		case 10: pObject = new CardTen({}); break;
		case 11: pObject = new CardEleven({}); break;
		case 12: pObject = new CardTwelve ({}); break;
		case 13: pObject = new CardThirteen({}); break;
		default: break;
		}

		pObject->Load(infile, CARD_TYPE);
		pGrid->AddObjectToCell(pObject);
		pObject = nullptr;
	}
	CardTen::setOneTime();
	CardEleven::setOneTime();
	CardTwelve::setOneTime();
	CardThirteen::setOneTime();
}

Load::~Load()
{
}
