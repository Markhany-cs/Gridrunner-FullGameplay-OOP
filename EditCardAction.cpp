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