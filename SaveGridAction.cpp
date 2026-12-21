#include"SaveGridAction.h"
#include "Grid.h"
#include"Output.h"
#include"Input.h"
#include "Action.h"
#include"ApplicationManager.h"



SaveGridAction::SaveGridAction(ApplicationManager* pApp):Action(pApp)
{
}
void SaveGridAction::ReadActionParameters() {
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Click anywhere then Enter file name to save the grid: ");
	int x = -1; int y = -1;
	pIn->GetPointClicked(x, y);
	if (pIn->IsCancel(x, y))
	{
		CancelAction();
		return;
	}
	fileName = pIn->GetString(pOut);
	if (fileName.empty())
	{
		pOut->PrintMessage("Error: no file name entered.Click to continue...");
		return;
	} 
	pOut->ClearStatusBar();
	
}
void SaveGridAction::Execute() {
	ReadActionParameters();
	if(cancelled)
		return;
	Grid* pGrid = pManager->GetGrid();
	ofstream Outfile("Saved_grids\\" + fileName + ".txt");
	if (!Outfile.is_open())
	{
		pGrid->PrintErrorMessage("Error: Cannot open the file .Click to continue...");
		return;
	}
	Outfile << pGrid->CountObjects(Elevator_Type) << endl;
	pGrid->SaveAll(Outfile, Elevator_Type);
	Outfile << pGrid->CountObjects(Card_Type) << endl;
	pGrid->SaveAll(Outfile, Card_Type);
	pGrid->PrintErrorMessage("Grid saved succesfully.Click to continue...");
	Outfile.close();

}

SaveGridAction::~SaveGridAction()
{
}
