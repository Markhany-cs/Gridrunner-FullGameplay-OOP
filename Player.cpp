
#include "Player.h"

#include "GameObject.h"

Player::Player(Cell * pCell, int playerNum) : stepCount(0), wallet(100), playerNum(playerNum),SkipTurns(0),ExtraTurn(false)
{
	this->pCell = pCell;
	this->turnCount = 0;
	justRolledDiceNum = 0;

	poisonTurns = 0;
	poisonedBy = NULL;
	usedSpecialAttack = false;

}

// ======================================= Setters and Getters ======================================================================

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet)
{
	if (wallet >= 0)
		this->wallet = wallet;
	else this->wallet = 0;
}

int Player::GetWallet() const
{
	return wallet;
}

int Player::GetTurnCount() const
{
	return turnCount;
}

// =========================================== Drawing Functions ======================================================================

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);

	///TODO: use the appropriate output function to draw the player with "playerColor"
	//Done by Mark

}
void  Player::SetSkipTurns(int s)
{
	SkipTurns = s;
}
int  Player::GetSkipTurns()
{
	return SkipTurns;
}

void Player::SetExtraTurn(bool b)
{
	ExtraTurn = b;
}
bool Player::HasExtraTurns()
{
	return ExtraTurn;
}

void Player::ClearDrawing(Output* pOut) const
{
	color cellColor = pCell->HasCard() ? UI.CellColor_HasCard : UI.CellColor_NoCard;
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
	pCell->DrawCellOrCard(pOut);
	pCell->DrawElevator(pOut);
	//Done by Mark.

}

// ============================================================ Game Functions =====================================================

void Player::Move(Grid * pGrid, int diceNumber)
{

	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
	//Done by Mark
	
	// 1- Increment the turnCount 
	turnCount++;
	// 2- Check the turnCount to know if the wallet recharge turn comes (recharge wallet instead of move)
	if (turnCount == 4)
	{
		if (SkipTurns > 0)
		{
			SkipTurns--;
			wallet += 30;
			turnCount = 0;
			pGrid->PrintErrorMessage("Turn canceled! Turns left to lose: " + to_string(SkipTurns) + ". Click to continue ...");
			return;
		
		}
	    else
	    {
		justRolledDiceNum = diceNumber;
		//addedforbonus-lojy
		if(!LaunchSpecialAttack(pGrid))
		wallet += (10 * justRolledDiceNum);
		turnCount = 0;
		return;
	     }
	}
	if (SkipTurns > 0) 
	{
		SkipTurns--;
		turnCount++;
		//addedforbonus-lojy
		poisonEffect(diceNumber);
		pGrid->PrintErrorMessage("Turn canceled! Turns left to lose: " + to_string(SkipTurns) + ". Click to continue ...");
		return;

	}
	if (pGrid->GetCurrentPlayer()->GetWallet() <= 0)
	{
		pGrid->PrintErrorMessage("You cant move this turn because you have no money ... Click to continue ...");
		return;
	}

		justRolledDiceNum = diceNumber;
		CellPosition newPos;
		newPos = CellPosition::GetCellPositionFromNum(pCell->GetCellPosition().GetCellNum() + justRolledDiceNum);
		CellPosition last;
		last = CellPosition::GetCellPositionFromNum(99);
		int cellnum = pCell->GetCellPosition().GetCellNum() + justRolledDiceNum;
		if (cellnum > 99)
		{
			stepCount = stepCount + (99 - pCell->GetCellPosition().GetCellNum());
			pGrid->UpdatePlayerCell(this, last);
		}
		else
		{
			stepCount = stepCount + justRolledDiceNum;
			pGrid->UpdatePlayerCell(this, newPos);
		}

	//3-Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed position, "pos"
	pGrid->UpdatePlayerCell(this, pCell->GetCellPosition());

	// 6- Apply() the game object of the reached cell
	if (pCell->HasElevator())
	{
		pCell->GetGameObject()->Apply(pGrid, this);
	}
	else if (pCell->HasCard())
	{
		pCell->GetGameObject()->Apply(pGrid,this);
	}
	//7- Check if the player reached the end cell of the whole game
	
}

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(wallet) + ", ";
	playersInfo += to_string(turnCount) + ")";
}

void Player::ApplyPoison(Player* attacker)
{
	poisonTurns = 5;
	poisonedBy = attacker;
}

void Player::poisonEffect(int diceValue)
{
	if (poisonTurns <= 0)
		return; 
		wallet -= diceValue;
		poisonedBy->SetWallet(poisonedBy->GetWallet() + diceValue);
		poisonTurns--;
		if (poisonTurns == 0)
			poisonedBy = NULL;


}

bool Player::LaunchSpecialAttack(Grid* pGrid)
{if (usedSpecialAttack)
	return false;

Output* pOut = pGrid->GetOutput();
Input* pIn = pGrid->GetInput();

pOut->PrintMessage("Do you wish to launch a special attack instead of recharging? Enter Y to attack .");
string answer = pIn->GetString(pOut);
if (answer != "Y")
return false;

pOut->PrintMessage("The number of the player you want to poison (0 to 3)");
int victimnum = pIn->GetInteger(pOut);
if (victimnum >= 0 && victimnum < 4 && victimnum != playerNum)
{
	pGrid->PoisonPlayer(victimnum, this);
	usedSpecialAttack = true;
	return true;
}
pGrid->PrintErrorMessage("Invalid player.No attack launche.Click to continue...");
return false;
}

void Player::Reset()
{
	stepCount = 0;
	wallet = 100;
	turnCount = 0;
	SkipTurns = 0;
	ExtraTurn = 0;
	justRolledDiceNum = 0;
	poisonTurns = 0;
	poisonedBy = NULL;
	usedSpecialAttack = false;
	
	
}
	