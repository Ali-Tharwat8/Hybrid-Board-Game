#include "Grid.h"
#include "Card.h"
#include "Ladder.h"
#include"Snake.h"


#include "Player.h"

Cell::Cell(const CellPosition& pos) : position(pos)
{
	// initializes the data members (position & pGameObject)
	pGameObject = NULL;
}

Cell::Cell(int v, int h) : position(v, h)
{
	// initializes the data members (position & pGameObject)
	pGameObject = NULL;
}


// ======= Setters and Getters Functions ======= 


CellPosition Cell::GetCellPosition() const
{
	return position;
}

bool Cell::SetGameObject(GameObject* pGObj)
{
	if (pGameObject != NULL) // already contains one
	{
		pGameObject = nullptr;
		return false; // do NOT add it and return false
	}

	pGameObject = pGObj;
	return true;
}

GameObject* Cell::GetGameObject() const
{
	return pGameObject;
}

bool Cell::HasLadder() const
{
	if (pGameObject)
	{
		if (pGameObject->getObject() == LADDER_TYPE)
			return true;
		else
			return false;
	}
	return false;
}

bool Cell::HasSnake() const
{

	///TODO: Implement the following function like HasLadder() function
	if (pGameObject)
	{
		if (pGameObject->getObject() == SNAKE_TYPE)
			return true;
		else
			return false;
	}
	return false;

}

bool Cell::HasCard() const
{

	///TODO: Implement the following function like HasLadder() function
	if(pGameObject)
	{
		if (pGameObject->getObject() == CARD_TYPE)
			return true;
		else
			return false;
	}
	return false;
	// THIS LINE SHOULD CHANGED WITH YOUR IMPLEMENTATION

}


// ======= Drawing Functions ======= 

void Cell::DrawCellOrCard(Output* pOut) const
{
	// Checks if there is a Card on the cell
	if (HasCard()) // means if not NULL
		pGameObject->Draw(pOut); // draw the card then
	else
		pOut->DrawCell(position, -1); // draw empty cell (no card -1)
}

// separate from the above function because ladders/snakes should be drawn AFTER All Cells are drawn
void Cell::DrawLadderOrSnake(Output* pOut) const
{
	if (HasLadder() || HasSnake())
		pGameObject->Draw(pOut); // draw it either ladder or snake

}