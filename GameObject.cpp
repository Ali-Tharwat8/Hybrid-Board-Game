#include "GameObject.h"


GameObject::GameObject(const CellPosition& pos) : position(pos)
{
}


CellPosition GameObject::GetPosition() const
{
	return position;
}

CellPosition GameObject::getEndCellPos()
{
	CellPosition cellpos(-1);
	return cellpos;
}

void GameObject::ReadCardParameters(Grid* pGrid)
{
}

GameObject::~GameObject()
{
}