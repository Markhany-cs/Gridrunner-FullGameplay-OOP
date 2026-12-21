#include "InputDiceValueAction.h"
#include "Grid.h"
#include "Player.h"
#include "Input.h"
#include "Output.h"


InputDiceValueAction::InputDiceValueAction(ApplicationManager* pApp):Action(pApp)
{
	diceValue = 0;
}

void InputDiceValueAction::ReadActionParameters()
{

}
void InputDiceValueAction::Execute()
{
	//chechk if the game is endded
	if (pManager->GetGrid()->GetEndGame())
	{
		pManager->GetGrid()->PrintErrorMessage("Game is over! You can't input a dice value. Start a new game. Click to continue ...");
	}
	else
	{

		if (pManager->GetGrid()->GetCurrentPlayer()->GetTurnCount() == 3) //if the turn count is 4 i cant input dice value
		{

			pManager->GetGrid()->PrintErrorMessage("You cant input a value bec its the 4th turn so you will get random value , click to continue...");
			pManager->ExecuteAction(ROLL_DICE); //generate random value from 1 to 6 to move with

			if (pManager->GetGrid()->GetCurrentPlayer()->HasExtraTurns()) //so the game will give another turn to him bec no advancecurrenplayer is called
			{
				pManager->GetGrid()->GetCurrentPlayer()->SetExtraTurn(false);
			}

			else {
				// 4- Advance the current player number of pGrid
				pManager->GetGrid()->AdvanceCurrentPlayer();
			}


		}
		// -- If not ended....
		else
		{
			// 1- let the user select number
			pManager->GetOutput()->PrintMessage("Please select a number from 1 to 6");

			int diceNumber;
			diceNumber = pManager->GetInput()->GetInteger(pManager->GetOutput());
			while (diceNumber < 1 || diceNumber>6) //if user input is not from 1 to 6
			{
				pManager->GetOutput()->PrintMessage("Please select a number from 1 to 6 only");
				diceNumber = pManager->GetInput()->GetInteger(pManager->GetOutput());
			}

			// 2- Get the "current" player from pGrid
			Player* mine;
			mine = pManager->GetGrid()->GetCurrentPlayer();

			if (mine->GetWallet() > 5 * diceNumber)   // if the player have money that make him move this move
			{
				// 3- Move the currentPlayer using function Move of class player
				int current = mine->GetWallet();
				int minus = 5 * diceNumber;
				mine->SetWallet(current - minus);
				mine->Move(pManager->GetGrid(), diceNumber);

				// 4- Advance the current player number of pGrid
				if (pManager->GetGrid()->GetCurrentPlayer()->HasExtraTurns()) //the game will give another turn to him bec no advancecurrenplayer is called
				{
					pManager->GetGrid()->GetCurrentPlayer()->SetExtraTurn(false);
				}
				else {  // get the next player to play his turn

					pManager->GetGrid()->AdvanceCurrentPlayer();
				}
			}
			else  //if the player dont have money to move this move
			{
				pManager->GetGrid()->PrintErrorMessage("You dont have enough money to preform the action , click to continue...");
				pManager->ExecuteAction(ROLL_DICE); //generate random value from 1 to 6 to move with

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

		pManager->GetGrid()->CheckEndGame();

	}
}

InputDiceValueAction:: ~InputDiceValueAction()
{
	pManager->GetOutput()->PrintMessage("Next player turn...");
}