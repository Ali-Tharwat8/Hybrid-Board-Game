#include "Action.h"

Action::Action(ApplicationManager *pApp) : pManager(pApp), pGrid(pApp->GetGrid())
{
}

Action::~Action()
{
}
