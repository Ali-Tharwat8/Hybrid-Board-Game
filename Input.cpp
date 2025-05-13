#include "Input.h"
#include "Output.h"

//======================================================================================//
//								General Functions									    //
//======================================================================================//

Input::Input(window* pW)
{
	pWind = pW; // point to the passed window
}

////////////////////////////////////////////////////////////////////////////////////////// 

void Input::GetPointClicked(int& x, int& y) const
{
	pWind->FlushMouseQueue();
	pWind->WaitMouseClick(x, y); // Note: x and y of WaitMouseClick are sent by reference

}

////////////////////////////////////////////////////////////////////////////////////////// 

string Input::GetSrting(Output* pO) const
{
	pWind->FlushKeyQueue();
	string Label;
	char Key;
	while (true)
	{
		pWind->WaitKeyPress(Key);
		if (Key == 27)	// ESCAPE key is pressed
			return "";	// returns nothing as user has cancelled label
		if (Key == 13)	// ENTER key is pressed
			return Label;
		if ((Key == 8) && (Label.size() >= 1))	// BackSpace is pressed
			Label.resize(Label.size() - 1);
		else
			Label += Key;
		if (pO)
			pO->PrintMessage(Label);
	}
}

////////////////////////////////////////////////////////////////////////////////////////// 

int Input::GetInteger(Output* pO) const
{
	bool validIn = false;
	string inString;
	int inInt;
	if (pO)
	{
		/*pO->PrintMessage("Please enter an positive integer: ");*/
		while (!validIn)
		{
			validIn = true;
			inString = this->GetSrting(pO);
			if (inString.empty())
			{
				return -1;
			}
			for (char c : inString)
			{
				if (!isdigit(c))
				{
					return -1;
				}
			}
		}
		inInt = stoi(inString);
		return inInt;
	}
	return -1;
}

//for (int i = 0; i < instring.size(); i++)
//{
//	c = instring[i];
//	if (!isdigit(c))
//	{
//		return -1;
//	}
//}

/////////////////////////Func 1/////////////////////////
//int Input::GetInteger(Output* pO) const
//{
//	bool validIn = false;
//	string inString;
//	int inInt;
//	if (pO)
//	{
//		pO->PrintMessage("Please enter an integer: ");
//		while (!validIn)
//		{
//			validIn = true;
//			inString = this->GetSrting(pO);
//			if (inString.empty())
//			{
//				pO->PrintMessage("Invalid input, Please enter an positive integer: ");
//				validIn = false;
//				continue;
//			}
//			for (char c : inString)
//			{
//				if (!isdigit(c))
//				{
//					validIn = false;
//					pO->PrintMessage("Invalid input, Please enter an positive integer: ");
//					break;
//				}
//			}
//
//		}
//		inInt = stoi(inString);
//		return inInt;
//	}
//	return -1;
//}

/////////////////////////Func 2/////////////////////////
//int Input::GetInteger(Output* pO) const
//{
//	bool validIn;
//	string inString;
//	int inInt;
//	if (pO)
//	{
//		pO->PrintMessage("Please enter an integer: ");
//		while (true)
//		{
//			validIn = true;
//			inString = this->GetSrting(pO);
//			if (inString.empty())
//			{
//				pO->PrintMessage("Invalid input, Please enter an positive integer: ");
//				continue;
//			}
//			for (char c : inString)
//			{
//				if (!isdigit(c))
//				{
//					validIn = false;
//					pO->PrintMessage("Invalid input, Please enter an positive integer: ");
//					break;
//				}
//			}
//			if (validIn)
//				break;
//		}
//		inInt = stoi(inString);
//		return inInt;
//	}
//	return -1;
//}


//======================================================================================//
//								Game  Functions									        //
//======================================================================================//

ActionType Input::GetUserAction() const
{
	int x = -1, y = -1;
	GetPointClicked(x, y);

	//  ============ GUI in the Design mode ============
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// [1] If user clicks on the Toolbar
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			// Check which Menu item was clicked
			// ==> This assumes that menu items are lined up horizontally <==

			int ClickedItemOrder = (x / UI.MenuItemWidth);

			// Divide x coord of the point clicked by the menu item width (integer division)
			// If division result is 0 ==> first item is clicked, if 1 ==> 2nd item and so on

			switch (ClickedItemOrder)
			{
			case ITM_ADD_LADDER: return ADD_LADDER;
			case ITM_ADD_SNAKE: return ADD_SNAKE;
			case ITM_ADD_CARD: return ADD_CARD;
			case ITM_DELETE_OBJECT: return DELETE_OBJECT;
			case ITM_COPY_CARD: return COPY_CARD;
			case ITM_CUT_CARD: return CUT_CARD;
			case ITM_PASTE_CARD: return PASTE_CARD;
			case ITM_EDIT_CARD: return EDIT_CARD;
			case ITM_SAVE_GRID: return SAVE_GRID;
			case ITM_OPEN_GRID: return OPEN_GRID;
			case ITM_SWITCH_TO_PLAY_MODE: return TO_PLAY_MODE;
			case ITM_EXIT: return EXIT;

			default: return EMPTY;	// A click on empty place in toolbar
			}
		}

		// [2] User clicks on the grid area
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}

		// [3] User clicks on the status bar
		return STATUS;
	}

	// ============ GUI in the Play mode ============
	if (UI.InterfaceMode == MODE_PLAY)
	{
		///TODO:
		// perform checks similar to Design mode checks above for the Play Mode
		// and return the corresponding ActionType

		// [1] If user clicks on the Toolbar
		if (y >= 0 && y < UI.ToolBarHeight)
		{
			// Check which Menu item was clicked
			// ==> This assumes that menu items are lined up horizontally <==

			int ClickedItemOrder = (x / UI.MenuItemWidth);

			// Divide x coord of the point clicked by the menu item width (integer division)
			// If division result is 0 ==> first item is clicked, if 1 ==> 2nd item and so on

			switch (ClickedItemOrder)
			{
			case ITM_ROLL_DICE: return ROLL_DICE;
			case ITM_INPUT_DICE: return INPUT_DICE;
			case ITM_NEW_GAME: return NEW_GAME;
			case ITM_SWITCH_TO_DESIGN_MODE: return TO_DESIGN_MODE;
			case ITM_EXIT_PLAY_MODE: return EXIT;
			default: return EMPTY;	// A click on empty place in toolbar
			}

		}
		// [2] User clicks on the grid area
		if ((y >= UI.ToolBarHeight) && (y < UI.height - UI.StatusBarHeight))
		{
			return GRID_AREA;
		}

		// [3] User clicks on the status bar
		return STATUS;
		//return TO_DESIGN_MODE;	// just for now ==> This should be updated

	}
}

////////////////////////////////////////////////////////////////////////////////////////// 

CellPosition Input::GetCellClicked() const
{
	int x = -1, y = -1; // default values to check if the click is registered or not
	this->GetPointClicked(x, y);	// Get the coordinates of the user click

	CellPosition cellPos;
	if (x == -1 && y == -1) // Check if the click was not registered
	{
		cellPos.SetVCell(-1);
		cellPos.SetHCell(-1);
		return cellPos;
	}

	if (UI.InterfaceMode == MODE_DESIGN && y >= UI.ToolBarHeight && y <= (UI.height - UI.StatusBarHeight))
	{

		int vCell = (y - UI.ToolBarHeight) / UI.CellHeight;
		int hCell = x / UI.CellWidth;

		if (vCell >= 0 && vCell <= 8 && hCell >= 0 && hCell <= 10)
		{
			cellPos.SetVCell(vCell);
			cellPos.SetHCell(hCell);
		}
		else
		{
			cellPos.SetVCell(-1);
			cellPos.SetHCell(-1);
		}

		///TODO: SetHCell and SetVCell of the object cellPost appropriately
		//       using the coordinates x, y and the appropriate variables of the UI_Info Object (UI)



	}
	else // If you click on toolbar/ status bar / outside the window 
	{
		cellPos.SetVCell(-1);
		cellPos.SetHCell(-1);
	}

	return cellPos;
}