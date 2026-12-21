#include "EditCardAction.h"

#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "GameObject.h"

EditCardAction::EditCardAction(ApplicationManager* pApp):Action(pApp){}
EditCardAction::~EditCardAction(){}
void EditCardAction::Execute()
{
	ReadActionParameters();
}
bool EditCardAction::getValidCell(CellPosition& pos)
{
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();



	while (true)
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
		else if (!pGrid->Getcell(pos)->HasCard()) {
			pGrid->PrintErrorMessage("This Cell Has No Card in it. The action has been cancelled");
			return false;
		}
		else if (pGrid->Getcell(pos)->HasCard()&& (pGrid->Getcell(pos)->HasCard3() || pGrid->Getcell(pos)->HasCard4())) {
			pGrid->PrintErrorMessage("This Card Has No Parameters. The action has been cancelled");
				//CancelAction();
				return false;
		}
		else {
			return true;
		}
	}


}
void EditCardAction::ReadActionParameters()
{
	// Done by Kerolus
	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()
	pOut->PrintMessage("Choose a card to edit..");
	if (!getValidCell(cardPosition))
		return;
	Card* pCard = pGrid->Getcell(cardPosition)->HasCard();
	CardOne* one = dynamic_cast<CardOne*>(pCard);
	CardTwo* two = dynamic_cast<CardTwo*>(pCard);
	CardFive* five = dynamic_cast<CardFive*>(pCard);
	CardSix* six = dynamic_cast<CardSix*>(pCard);
	if (one) {
		one->ReadCardParametersEdit(pGrid);
	}
	if (two) {
		two->ReadCardParametersEdit(pGrid);
	}
	if (five) {
		five->ReadCardParametersEdit(pGrid);
	}
	if (six) {
		six->ReadCardParametersEdit(pGrid);
	}

}
