#include "AddCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"

AddCardAction::AddCardAction(ApplicationManager *pApp) : Action(pApp)
{

	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}
//Complete the function with all Card validation
bool AddCardAction::getValidCell(CellPosition& pos)
{
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	bool valid = false;
	while (!valid)
	{
		int x = -1; int y = -1;
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y))
		{
			CancelAction();
			return false;
		}
		CellPosition p(x, y);
		pos = p;
		if (!pos.IsValidCell()) {
			pGrid->PrintErrorMessage("Enter a Valid Cell");
		}
		else if (!pos.isvalidtoputcard()) {
			pGrid->PrintErrorMessage("Can't put a Card in Cells 1 or 99 Choose another Cell");
		}
		else if(pGrid->Getcell(pos)->HasElevator()) {
			pGrid->PrintErrorMessage("This Cell Has an Elevator Choose another Cell");
		}
		else if (pGrid->Getcell(pos)->HasCard()) {
			pGrid->PrintErrorMessage("This Cell Has an Card Choose another Cell");
		}
		else {
			
			valid = true;
			return true;
		}
		




	}


}
void AddCardAction::ReadActionParameters() 
{	
	// Done by Kerolus
	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()
	pOut->PrintMessage("Choose a cell to put the card in..");
	if (!getValidCell(cardPosition))
		return;
	
	// 3- Read a correct "cardNumber" parameter and set its data member
	pOut->PrintMessage("Click any where then Enter a Card Number from 1 to 6: ");
	int x = -1; int y = -1;
	pIn->GetPointClicked(x, y);
	if (pIn->IsCancel(x, y))
	{
		CancelAction();
		return ;
	}
	cardNumber = pIn->GetInteger(pOut);
	while (cardNumber<1 || cardNumber>6) {
		pOut->PrintMessage("Enter a Valid Card Number from 1 to 6: ");
		cardNumber = pIn->GetInteger(pOut);
	}
	// 4- Clear status bar
	pOut->ClearStatusBar();
}

void AddCardAction::Execute() 
{

	
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==
	// 1- The first line of any Action Execution is to read its parameter first
	ReadActionParameters();
	if (cancelled) return;
	// 2- Switch case on cardNumber data member and create the appropriate card object type
	Card * pCard = NULL; // will point to the card object type
	switch (cardNumber)
	{
	case 1:
	{
		pCard = new CardOne(cardPosition);
		break;
	}
	case 2:
	{
		pCard = new CardTwo(cardPosition);
		break;
	}
	case 3:
	{
		pCard = new CardThree(cardPosition);
		break;
	}
	case 4:
	{
		pCard = new CardFour(cardPosition);
		break;
	}
	case 5:
	{
		pCard = new CardFive(cardPosition);
		break;
	}
	case 6:
	{
		pCard = new CardSix(cardPosition);
		break;
	}
		// A- Add the remaining cases

	}

	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard)
	{
		// A- We get a pointer to the Grid from the ApplicationManager
		Grid* pGrid = pManager->GetGrid();
		// B- Make the "pCard" reads its card parameters: ReadCardParameters(), It is virtual and depends on the card type
		pCard->ReadCardParameters(pGrid);
		// C- Add the card object to the GameObject of its Cell:
		pGrid->AddObjectToCell(pCard);
		
	}

	// Here, the card is created and added to the GameObject of its Cell, so we finished executing the AddCardAction

}
