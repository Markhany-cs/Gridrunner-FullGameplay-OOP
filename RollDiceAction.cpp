#include "RollDiceAction.h"

#include "Grid.h"
#include "Player.h"

#include <time.h>

RollDiceAction::RollDiceAction(ApplicationManager *pApp) : Action(pApp)
{
}

void RollDiceAction::ReadActionParameters()
{

}

void RollDiceAction::Execute()
{
	///Done by mark
	// 1- Check if the Game is ended (Use the GetEndGame() function of pGrid), if yes, make the appropriate action
	if (pManager->GetGrid()->GetEndGame())
	{
		pManager->GetGrid()->PrintErrorMessage("Game is over! You can't input a dice value. Start a new game. Click to continue ...");
	}

	// -- If not ended, do the following --:
	else
	{
		// 1- Generate a random number from 1 to 6 --> This step is done for you
		srand((int)time(NULL)); // time is for different seed each run
		int diceNumber = 1 + rand() % 6; // from 1 to 6 --> should change seed
		pManager->GetOutput()->PrintMessage("you got " + std::to_string(diceNumber));
		// 2- Get the "current" player from pGrid
		Player* mine;
		mine=pManager->GetGrid()->GetCurrentPlayer();
		// 3- Move the currentPlayer using function Move of class player
		
		mine->Move(pManager->GetGrid(), diceNumber);
		if (pManager->GetGrid()->GetCurrentPlayer()->HasExtraTurns()) //so the game will give another turn to him bec no advancecurrenplayer is called
		{
			pManager->GetGrid()->GetCurrentPlayer()->SetExtraTurn(false);
		}
		else {
			// 4- Advance the current player number of pGrid
			pManager->GetGrid()->AdvanceCurrentPlayer();
		}
	}
}


RollDiceAction::~RollDiceAction()
{
}
