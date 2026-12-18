#include "LoadGridAction.h"
#include "Grid.h"
#include"Output.h"
#include"Input.h"
#include "Action.h"
#include"ApplicationManager.h"
#include"CellPosition.h"


LoadGridAction::LoadGridAction(ApplicationManager* pApp):Action(pApp)
{
}
void LoadGridAction::ReadActionParameters() {
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Enter file name to load the grid: ");
	fileName = pIn->GetString(pOut);
	pOut->ClearStatusBar();
}
void LoadGridAction::Execute() {
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	
	if (fileName.empty())
	{
		pGrid->PrintErrorMessage("Error: no file name entered.Click to continue...");
		return;
	}
	ifstream InFile(fileName + ".txt");
	if (!InFile.is_open())
	{
		pGrid->PrintErrorMessage("Error:cannot open the file.Click to continue...");
		return;
	}
	pGrid->ClearGrid();
	 
	int numElevators;
	InFile >> numElevators;







}














LoadGridAction::~LoadGridAction()
{
}
