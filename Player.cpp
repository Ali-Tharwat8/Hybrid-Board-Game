#include "Player.h"
#include "Grid.h"
#include "GameObject.h"

Player::Player(Cell * pCell, int playerNum) : stepCount(0), wallet(100), playerNum(playerNum), justRolledDiceNum(0)
{
	this->pCell = pCell;
	this->turnCount = 0;
	this->extraTurn = false;
	this->skipTurn = false;
	// Make all the needed initialization or validations
	fireEffectTurns = 0;
	poisonEffectTurns = 0;
}

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet, int Cardnum)
{
	// ex: in CardOne, if the next_wallet is less than 0 
	// this functions set wallet = 0 as this value is the lower bound
	// else, the wallet will equal the next_wallet

	if (Cardnum == 1)
	{
		if (wallet > 0)
		{
			this->wallet = wallet;
		}
		else
		{
			this->wallet = 0;
		}
	}
}

void Player::SetWallet(int wallet)
{
	if (wallet > 0)
	{
		this->wallet = wallet;
	}
}

int Player::GetWallet() const
{
	return wallet;
}

void Player::setTurnCount()
{
	turnCount = 0;
}

void Player::setTurnCount(int turnCount)
{
	this->turnCount = turnCount;
}

int Player::GetTurnCount() const
{
	return turnCount;
}

int Player::GetjustRolledDiceNum() const
{
	return justRolledDiceNum;
}

void Player::setJustRolledDiceNum(int diceN)
{
	justRolledDiceNum = diceN;
}

bool Player::HasExtraTurn() const
{
	return extraTurn;
}

void Player::SetExtraTurn(bool value)
{
	extraTurn = value;
}

bool Player::IsSkippingTurn() const
{
	return skipTurn;;
}

void Player::SetSkipTurn(bool skip)
{
	skipTurn = skip;
}

// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];

	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
	///TODO: use the appropriate output function to draw the player with "playerColor"

}

void Player::ClearDrawing(Output* pOut) const
{
	color cellColor = pCell->HasCard() ? UI.CellColor_HasCard : UI.CellColor_NoCard;	
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
	///TODO: use the appropriate output function to draw the player with "cellColor" (to clear it)

}

// ====== Game Functions ======

void Player::Move(Grid * pGrid, int diceNumber)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	// == Here are some guideline steps (numbered below) to implement this function ==
	// 1- Increment the turnCount because calling Move() means that the player has rolled the dice once
	// 2- Check the turnCount to know if the wallet recharge turn comes (recharge wallet instead of move)
	//    If yes, recharge wallet and reset the turnCount and return from the function (do NOT move)
	// 3- Set the justRolledDiceNum with the passed diceNumber
	// 4- Get the player current cell position, say "pos", and add to it the diceNumber (update the position)
	//    Using the appropriate function of CellPosition class to update "pos"
	// 5- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed position, "pos" (the updated one)
	//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
	// 6- Apply() the game object of the reached cell (if any)
	// 7- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)

	turnCount++;
	if (turnCount % 3 != 0)
	{
		ApplyFireEffect(pGrid, diceNumber);
		ApplyPoisonEffect(pGrid, diceNumber);
	}

	int x, y;
	if (turnCount % 3 == 0)
	{
		Output* pOut = pGrid->GetOutput();
		Input* pIn = pGrid->GetInput();

		pOut->PrintMessage("Recharge turn! Do you want to use a special attack? (y/n)");
		string choice = pIn->GetSrting(pOut);
		if (choice == "y" || choice == "Y")
		{

			pOut->PrintMessage("Choose an attack to use: (1 or 2 for your selected attacks respectively)");
			if (!usedAttacks[0])
			{
				pOut->PrintMessage("Remain (1) Attack: (Enter 1 or 2 for your selected attacks respectively)");
			}
			if (!usedAttacks[1])
			{
				pOut->PrintMessage("Remain (2) Attacks (Enter 1 or 2 for your selected attacks respectively)");
			}
			int attackChoice = pIn->GetInteger(pOut);

			int selectedAttack = -1;
			if (attackChoice == 1 && !usedAttacks[0])
			{
				selectedAttack = chosenAttacks[0];
				usedAttacks[0] = true;
			}
			else if (attackChoice == 2 && !usedAttacks[1])
			{
				selectedAttack = chosenAttacks[1];
				usedAttacks[1] = true;
			}
			else
			{
				pOut->PrintMessage("Invalid choice. Recharging wallet. Click to continue...");

				SetWallet(GetWallet() + diceNumber * 10);

				pIn->GetPointClicked(x, y);
				pOut->ClearStatusBar();

				turnCount = 0;
				return;
			}

			UseAttack(selectedAttack, pGrid);
			turnCount = 0;
			return;
		}

		pOut->PrintMessage("Recharging wallet. Click to continue...");
		SetWallet(GetWallet() + diceNumber * 10);

		turnCount = 0;
		pIn->GetPointClicked(x, y);
		pOut->ClearStatusBar();

		return;
	}

	setJustRolledDiceNum(diceNumber);
	CellPosition newPosition = pCell->GetCellPosition();
	newPosition.AddCellNum(diceNumber);

	if (newPosition.GetCellNum() == -1)
	{
		newPosition.SetHCell(10);
		newPosition.SetVCell(0);
	}
	pGrid->UpdatePlayerCell(this, newPosition);
	GameObject* pGameObj = pCell->GetGameObject();
	if (pGameObj)
		pGameObj->Apply(pGrid, this);
	if (!newPosition.IsValidCell() || CellPosition::GetCellNumFromPosition(newPosition) == 99)
	{
		pGrid->SetEndGame(true);
	}
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(wallet) + ", ";
	playersInfo += to_string(turnCount) + ")";
}



void Player::SetFireEffect(int turns)
{
	fireEffectTurns = turns;
}

void Player::SetPoisonEffect(int turns)
{
	poisonEffectTurns = turns;
}

void Player::ChooseSpecialAttacks(Grid* pGrid)
{
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Choose your first special attack: (1-Ice, 2-Fire, 3-Poison, 4-Lightning)");
	int attack1 = pIn->GetInteger(pOut);
	while (attack1 < 1 || attack1 > 4)
	{
		pOut->PrintMessage("Invalid choice. Choose again: (1-Ice, 2-Fire, 3-Poison, 4-Lightning)");
		attack1 = pIn->GetInteger(pOut);
	}
	chosenAttacks[0] = attack1;

	pOut->PrintMessage("Choose your second special attack: (1-Ice, 2-Fire, 3-Poison, 4-Lightning)");
	int attack2 = pIn->GetInteger(pOut);
	while (attack2 < 1 || attack2 > 4 || attack2 == attack1)
	{
		pOut->PrintMessage("Invalid choice or duplicate attack. Choose again: (1-Ice, 2-Fire, 3-Poison, 4-Lightning)");
		attack2 = pIn->GetInteger(pOut);
	}
	chosenAttacks[1] = attack2;

	usedAttacks[0] = false;
	usedAttacks[1] = false;

	pOut->PrintMessage("Special attacks chosen. Click to continue...");
	int x, y;
	pIn->GetPointClicked(x, y);
	pOut->ClearStatusBar();
}

void Player::ApplyFireEffect(Grid* pGrid, int& diceNumber)
{
	if (fireEffectTurns > 0)
	{
		int newWallet = wallet - 20;
		SetWallet(newWallet);
		fireEffectTurns--;
		pGrid->PrintErrorMessage("You are burned. 20 coins deducted from your wallet");

	}
	pGrid->GetOutput()->ClearStatusBar();
}
void Player::ApplyPoisonEffect(Grid* pGrid, int& diceNumber)
{
	if (poisonEffectTurns > 0)
	{
		diceNumber = (diceNumber - 1);
		poisonEffectTurns--;
		pGrid->PrintErrorMessage("You are poisoned! Dice roll reduced by 1.");
	}
	pGrid->GetOutput()->ClearStatusBar();
}

void Player::UseAttack(int attackChoice, Grid* pGrid) {
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	int targetPlayerNumber;
	int x, y;

	switch (attackChoice)
	{
	case 1:
		pOut->PrintMessage("Ice Attack. Enter the target player number (From 1 to 4)-(Don't choose yourself):");
		targetPlayerNumber = pIn->GetInteger(pOut);
		while (targetPlayerNumber == playerNum + 1)
		{
			pOut->PrintMessage("You can't choose yourself as a target. Click anywhere to continue...");
			pIn->GetPointClicked(x, y);
			pOut->PrintMessage("Enter the target player number (From 1 to 4)-(Don't choose yourself):");
			targetPlayerNumber = pIn->GetInteger(pOut);
		}
		pGrid->ApplyIceAttack(targetPlayerNumber);
		break;

	case 2:
		pOut->PrintMessage("Fire Attack. Enter the target player number (From 1 to 4):");
		targetPlayerNumber = pIn->GetInteger(pOut);
		while (targetPlayerNumber == playerNum + 1)
		{
			pOut->PrintMessage("You can't choose yourself as a target. Click anywhere to continue...");
			pIn->GetPointClicked(x, y);
			pOut->PrintMessage("Enter the target player number (From 1 to 4)-(Don't choose yourself):");
			targetPlayerNumber = pIn->GetInteger(pOut);
		}
		pGrid->ApplyFireAttack(targetPlayerNumber);
		break;

	case 3:
		pOut->PrintMessage("Poison Attack. Enter the target player number (From 1 to 4):");
		targetPlayerNumber = pIn->GetInteger(pOut);
		while (targetPlayerNumber == playerNum + 1)
		{
			pOut->PrintMessage("You can't choose yourself as a target. Click anywhere to continue...");
			pIn->GetPointClicked(x, y);
			pOut->PrintMessage("Enter the target player number (From 1 to 4)-(Don't choose yourself):");
			targetPlayerNumber = pIn->GetInteger(pOut);
		}
		pGrid->ApplyPoisonAttack(targetPlayerNumber);
		break;

	case 4:
		pGrid->ApplyLightningAttack(this);
		break;

	default:
		pOut->PrintMessage("Invalid attack choice. Click anywhere to continue...");
		break;
	}
	pIn->GetPointClicked(x, y);
	pOut->ClearStatusBar();
}
