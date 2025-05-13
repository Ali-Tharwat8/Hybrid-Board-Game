#pragma once
#include "Cell.h"

class Player
{
	Cell * pCell;		   // pointer to the current Cell of the player

	const int playerNum;   // the player number (from 0 to MaxPlayerCount-1)
	                       // player number does NOT change after construction (const.)

	int stepCount;		   // step count which is the same as his cellNum: from 1 to NumVerticalCells*NumHorizontalCells
	int wallet;		       // player's wallet (how many coins he has -- integer)
	int justRolledDiceNum; // the current dice number which is just rolled by the player
	int turnCount;         // a counter that starts with 0, is incremented with each dice roll
	                       // and reset again when reached 3
	                       // it is used to indicate when to move and when to add to your wallet
	bool extraTurn;		   // it is used if the player is on the card 7 
	bool skipTurn;		   // it is used if the player is on the card 8

	int chosenAttacks[2];
	bool usedAttacks[2];

	int fireEffectTurns;
	int poisonEffectTurns;

public:

	Player(Cell * pCell, int playerNum); // Constructor making any needed initializations

	void SetCell(Cell * cell);						// A setter for the pCell
	Cell* GetCell() const;							// A getter for the pCell

	void SetWallet(int wallet, int Cardnum);		// A setter for the wallet
	void SetWallet(int wallet);
	int GetWallet() const;							// A getter for the wallet

	void setTurnCount();
	void setTurnCount(int turnCount);
	int GetTurnCount() const;						// A getter for the turnCount


	int GetjustRolledDiceNum() const;				// A getter for the justRolledDiceNum
	void setJustRolledDiceNum(int diceN);			// A setter for the justRolledDiceNum

	bool HasExtraTurn() const;						// A getter for the extra turn
	void SetExtraTurn(bool value);					// A setter for the extra turn

	bool IsSkippingTurn() const;					// A getter for skipTurn
	void SetSkipTurn(bool skip);					// A setter for skipTurn

	void Draw(Output* pOut) const;					// Draws the Player's Circle on its current cell

	void ClearDrawing(Output* pOut) const;			// Clears the Player's Circle from its current cell

	void Move(Grid * pGrid, int diceNumber);		// Moves the Player with the passed diceNumber 
													// and Applies the Game Object's effect (if any) of the end reached cell 
													// for example, if the end cell contains a ladder, take it
	
	void AppendPlayerInfo(string & playersInfo) const; // Appends player's info to the input string, for example: P0(wallet, turnCount)

	void SetFireEffect(int turns);
	void SetPoisonEffect(int turns);
	void ChooseSpecialAttacks(Grid* pGrid);
	void ApplyFireEffect(Grid* pGrid, int& diceNumber);
	void ApplyPoisonEffect(Grid* pGrid, int& diceNumber);
	void UseAttack(int attackChoice, Grid* pGrid);

};

