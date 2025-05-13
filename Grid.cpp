#include "Grid.h"
#include"Snake.h"
#include "Ladder.h"
#include "Card.h"
#include "Player.h"

#include"CardOne.h"
#include"CardTwo.h"
#include"CardThree.h"
#include"CardFour.h"
#include"CardFive.h"
#include"CardSix.h"
#include"CardSeven.h"
#include"CardEight.h"
#include"CardNine.h"
#include"CardTen.h"
#include"CardEleven.h"
#include"CardTwelve.h"
#include"CardThirteen.h"

Grid::Grid(Input* pIn, Output* pOut) : pIn(pIn), pOut(pOut) // Initializing pIn, pOut
{
	// Allocate the Cell Objects of the CellList
	for (int i = NumVerticalCells - 1; i >= 0; i--) // to allocate cells from bottom up
	{
		for (int j = 0; j < NumHorizontalCells; j++) // to allocate cells from left to right
		{
			CellList[i][j] = new Cell(i, j);
		}
	}

	//to draw the players at the begin
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		PlayerList[i] = new Player(CellList[NumVerticalCells - 1][0], i); // first cell
		PlayerList[i]->Draw(pOut); // initially draw players in the first cell
	}
	// Initialize currPlayerNumber with 0 (first player)
	currPlayerNumber = 0; // start with the first player

	// Initialize Clipboard with NULL
	Clipboard = NULL;

	// Initialize endGame with false
	endGame = false;
}


// ========= Adding or Removing GameObjects to Cells =========


bool Grid::AddObjectToCell(GameObject* pNewObject)  // think if any validation is needed
{
	// Get the cell position of pNewObject
	CellPosition pos = pNewObject->GetPosition();
	int cellNum = CellPosition::GetCellNumFromPosition(pos);
	if (pos.IsValidCell() && pNewObject && cellNum != 1 && cellNum != 99) // Check if valid position //A check if null or not
	{
		// Get the previous GameObject of the Cell
		GameObject* pPrevObject = CellList[pos.VCell()][pos.HCell()]->GetGameObject();
		if (pPrevObject)  // the cell already contains a game object
			return false; // do NOT add and return false

		// Set the game object of the Cell with the new game object
		CellList[pos.VCell()][pos.HCell()]->SetGameObject(pNewObject);
		return true; // indicating that addition is done
	}
	return false; // if not a valid position
}

/////////////////////////////////////////////////////////////////////////////////////

void Grid::RemoveObjectFromCell(const CellPosition& pos)
{
	if (pos.IsValidCell()) // Check if valid position
	{
		//Todo Note: you can deallocate the object here before setting the pointer to null if it is needed
		delete CellList[pos.VCell()][pos.HCell()]->GetGameObject();
		CellList[pos.VCell()][pos.HCell()]->SetGameObject(NULL);
	}
	else
		this->PrintErrorMessage("Invalid cell, Click to continue");
}

void Grid::UpdatePlayerCell(Player* player, const CellPosition& newPosition)
{
	// Clear the player's circle from the old cell position
	player->ClearDrawing(pOut);

	// Set the player's CELL with the new position
	Cell* newCell = CellList[newPosition.VCell()][newPosition.HCell()];
	player->SetCell(newCell);

	// Draw the player's circle on the new cell position
	player->Draw(pOut);
}

// ========= Setters and Getters Functions =========


Input* Grid::GetInput() const
{
	return pIn;
}

Output* Grid::GetOutput() const
{
	return pOut;
}

void Grid::SetClipboard(Card* pCard) // to be used in copy/cut
{
	// you may update slightly in implementation if you want (but without breaking responsibilities)
	Clipboard = pCard;
}

Card* Grid::GetClipboard() const // to be used in paste
{
	return Clipboard;
}

void Grid::SetEndGame(bool endGame)
{
	this->endGame = endGame;
}

bool Grid::GetEndGame() const
{
	return endGame;
}

void Grid::setCurrPlayerNumber(int current)
{
	currPlayerNumber = current;
}

void Grid::AdvanceCurrentPlayer()
{
	currPlayerNumber = (currPlayerNumber + 1) % MaxPlayerCount; // this generates value from 0 to MaxPlayerCount - 1
}

// ========= Other Getters =========


Player* Grid::GetCurrentPlayer() const
{
	return PlayerList[currPlayerNumber];
}

Ladder* Grid::GetNextLadder(const CellPosition& position)
{

	int startH = position.HCell(); // represents the start hCell in the current row to search for the ladder in
	for (int i = position.VCell(); i >= 0; i--) // searching from position.vCell and ABOVE
	{
		for (int j = startH; j < NumHorizontalCells; j++) // searching from startH and RIGHT
		{


			///TODO: Check if CellList[i][j] has a ladder, if yes return it
			GameObject* pObject = CellList[i][j]->GetGameObject();

			if (pObject != NULL && pObject->getObject() == LADDER_TYPE)
			{
				Ladder* pLadder = (Ladder*)pObject;	// Safe to cast as we've checked the type
				return pLadder;
			}

		}
		startH = 0; // because in the next above rows, we will search from the first left cell (hCell = 0) to the right
	}
	return NULL; // not found
}

Snake* Grid::GetNextSnake(const CellPosition& position)
{

	int startH = position.HCell(); // represents the start hCell in the current row to search for the ladder in
	for (int i = position.VCell(); i >= 0; i--) // searching from position.vCell and ABOVE
	{
		for (int j = startH; j < NumHorizontalCells; j++) // searching from startH and RIGHT
		{


			///TODO: Check if CellList[i][j] has a snake, if yes return it
			GameObject* pObject = CellList[i][j]->GetGameObject();

			if (pObject != NULL && pObject->getObject() == SNAKE_TYPE)
			{
				Snake* pSnake = (Snake*)pObject;	// Safe to cast as we've checked the type
				return pSnake;
			}

		}
		startH = 0; // because in the next above rows, we will search from the first left cell (hCell = 0) to the right
	}
	return NULL; // not found
}
////////GETCELL//////////
Cell* Grid::GetCell(const CellPosition& pos) const {

	if (!pos.IsValidCell())
	{
		return NULL;
	}
	return CellList[pos.VCell()][pos.HCell()];
}

// ========= User Interface Functions =========


void Grid::UpdateInterface() const
{
	if (UI.InterfaceMode == MODE_DESIGN)
	{
		// 1- Draw cells with or without cards 
		for (int i = NumVerticalCells - 1; i >= 0; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				CellList[i][j]->DrawCellOrCard(pOut);
			}
		}

		// 2- Draw other cell objects (ladders, snakes)
		for (int i = NumVerticalCells - 1; i >= 0; i--) // bottom up
		{
			for (int j = 0; j < NumHorizontalCells; j++) // left to right
			{
				CellList[i][j]->DrawLadderOrSnake(pOut);
			}
		}

		// 3- Draw players
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			PlayerList[i]->Draw(pOut);
		}
	}
	else // In PLAY Mode
	{
		// 1- Print Player's Info
		string playersInfo = "";
		for (int i = 0; i < MaxPlayerCount; i++)
		{
			PlayerList[i]->AppendPlayerInfo(playersInfo); // passed by reference
			if (i < MaxPlayerCount - 1) // except the last player
				playersInfo += ", ";
		}
		playersInfo += " | Curr = " + to_string(currPlayerNumber);

		pOut->PrintPlayersInfo(playersInfo);

		// Note: UpdatePlayerCell() function --> already update drawing players in Play Mode
		//       so we do NOT need draw all players again in UpdateInterface() of the Play mode
		// In addition, cards/snakes/ladders do NOT change positions in Play Mode, so need to draw them here too
	}
}

void Grid::PrintErrorMessage(string msg)
{
	pOut->PrintMessage(msg);
	int x, y;
	pIn->GetPointClicked(x, y);
	pOut->ClearStatusBar();
}


bool Grid::IsOverlapping(GameObject* newObj) const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			GameObject* currentObject = CellList[i][j]->GetGameObject();

			if (currentObject != nullptr && currentObject->IsOverlapping(newObj)) {
				return true;
			}
		}
	}
	return false;
}

void Grid::SaveAll(ofstream& OutFile, ObjTtpe Type)
{
	GameObject* pObject;
	for (int i = 1; i <= 99; i++)
	{
		pObject = nullptr;
		CellPosition cellpos(i);
		pObject = CellList[cellpos.VCell()][cellpos.HCell()]->GetGameObject();
		if (pObject)
			pObject->Save(OutFile, Type);
	}
	CardTen::setOneTime();
	CardEleven::setOneTime();
	CardTwelve::setOneTime();
	CardThirteen::setOneTime();

}





Player* Grid::GetPlayerByNumber(int playerNumber) const {
	if (playerNumber < 0 || playerNumber >= MaxPlayerCount) {
		return nullptr; // Invalid player number
	}
	return PlayerList[playerNumber];
}

void Grid::ApplyIceAttack(int targetPlayerNumber)
{
	int x, y;
	targetPlayerNumber -= 1;

	if (targetPlayerNumber < 0 || targetPlayerNumber >= MaxPlayerCount)
	{
		PrintErrorMessage("Invalid player number. Click anywhere to continue...");
		this->GetInput()->GetPointClicked(x, y);
		this->GetOutput()->ClearStatusBar();
		return;
	}

	Player* target = GetPlayerByNumber(targetPlayerNumber);
	if (target)
	{
		target->SetSkipTurn(true);
		PrintErrorMessage("Player " + std::to_string(targetPlayerNumber + 1) + " is frozen! Click anywhere to continue...");
		this->GetInput()->GetPointClicked(x, y);
		this->GetOutput()->ClearStatusBar();
	}
}

void Grid::ApplyFireAttack(int targetPlayerNumber)
{
	int x, y;
	targetPlayerNumber -= 1;
	if (targetPlayerNumber < 0 || targetPlayerNumber >= MaxPlayerCount)
	{
		PrintErrorMessage("Invalid player number. Click anywhere to continue...");
		this->GetInput()->GetPointClicked(x, y);
		this->GetOutput()->ClearStatusBar();
		return;
	}

	Player* target = GetPlayerByNumber(targetPlayerNumber);
	if (target)
	{
		target->SetFireEffect(3);
		PrintErrorMessage("Player " + std::to_string(targetPlayerNumber + 1) + " is burned for 3 turns! Click anywhere to continue...");
		this->GetInput()->GetPointClicked(x, y);
		this->GetOutput()->ClearStatusBar();
	}
}


void Grid::ApplyPoisonAttack(int targetPlayerNumber)
{
	int x, y;
	targetPlayerNumber -= 1;
	if (targetPlayerNumber < 0 || targetPlayerNumber >= MaxPlayerCount)
	{
		PrintErrorMessage("Invalid player number. Click anywhere to continue...");
		this->GetInput()->GetPointClicked(x, y);
		this->GetOutput()->ClearStatusBar();
		return;
	}

	Player* target = GetPlayerByNumber(targetPlayerNumber);
	if (target)
	{
		target->SetPoisonEffect(5);
		PrintErrorMessage("Player " + std::to_string(targetPlayerNumber + 1) + " is poisoned for 5 turns! Click anywhere to continue...");
		this->GetInput()->GetPointClicked(x, y);
		this->GetOutput()->ClearStatusBar();
	}
}


void Grid::ApplyLightningAttack(Player* attacker) {
	for (int i = 0; i < MaxPlayerCount; i++) {
		Player* target = PlayerList[i];
		if (target && target != attacker) {
			int currentWallet = target->GetWallet();
			target->SetWallet(currentWallet - 20);
		}
	}

	PrintErrorMessage("Lightning attack. All other players lose 20 coins. Click anywhere to continue...");
	int x, y;
	this->GetInput()->GetPointClicked(x, y);
	this->GetOutput()->ClearStatusBar();
}

void Grid::DeleteAllObjects()
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			CellPosition cellPos(i, j);
			RemoveObjectFromCell(cellPos);
		}
	}
}

Grid::~Grid()
{
	delete pIn;
	delete pOut;

	// Deallocate the Cell Objects of the CellList
	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			delete CellList[i][j];
		}
	}

	// Deallocate the Player Objects of the PlayerList
	for (int i = 0; i < MaxPlayerCount; i++)
	{
		delete PlayerList[i];
	}

}


