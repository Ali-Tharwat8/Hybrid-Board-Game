#include "EditCard.h"
#include "CardTen.h"
#include "CardEleven.h"
#include "CardTwelve.h"
#include "CardThirteen.h"

EditCard::EditCard(ApplicationManager* pApp) : Action(pApp)
{
}

void EditCard::ReadActionParameters()
{
	pGrid->GetOutput()->PrintMessage("click on the source to edit");
	cellPos = pGrid->GetInput()->GetCellClicked();
}

void EditCard::Execute()
{
	Cell* cell;
	ReadActionParameters();
	cell = pGrid->GetCell(cellPos);

	GameObject* pObject = nullptr;

	if (cell)
	{
		pObject = cell->GetGameObject();

		if (pObject)
		{
			if (pObject->getObject() == CARD_TYPE)
			{
				Card* pCard = dynamic_cast<Card*>(pObject);
				if (pCard->GetCardNumber() >= 10 && pCard->GetCardNumber() <= 13)
				{
					CardTen::setIsInitialized();
					CardEleven::setIsInitialized();
					CardTwelve::setIsInitialized();
					CardThirteen::setIsInitialized();
				}
				pObject->ReadCardParameters(pGrid);
			}
			else
				pGrid->PrintErrorMessage("Invalid click on a card, Click to continue");
		}
		else
			pGrid->PrintErrorMessage("Invalid click on a card, Click to continue");
	}
}
EditCard::~EditCard()
{
}
