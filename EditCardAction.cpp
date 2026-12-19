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
void EditCardAction::getValidCell(CellPosition& pos)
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
			return;
		}
		CellPosition p(x, y);
		Cell* pCell = new Cell(p);
		if (p.IsValidCell() == false) {
			pOut->PrintMessage("Enter a Valid Cell");
		}
		else if (pGrid->Getcell(p)->HasCard()&& (pGrid->Getcell(p)->HasCard3() || pGrid->Getcell(p)->HasCard4())) {
				pOut->PrintMessage("This Card Has No Parameters");
				CancelAction();
				return;
		}
		else {
			pos = p;
			valid = true;
		}
	}


}
void EditCardAction::CancelAction() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("You have cancelled the action");
}
void EditCardAction::ReadActionParameters()
{
	// Done by Kerolus
	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()
	getValidCell(cardPosition);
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
