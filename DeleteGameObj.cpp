#include "DeleteGameObj.h"
#include"Action.h"
#include"Output.h"
#include"Input.h"
#include"Grid.h"

#include <iostream>
using namespace std;

DeleteGameObj::DeleteGameObj(ApplicationManager* pApp):Action(pApp)
{
}
void DeleteGameObj::ReadActionParameters() {
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Click on the cell that contains the object to delete");
	cellpos = pIn->GetCellClicked(); //converts the user click into a cell position
	pOut->ClearStatusBar();

}
void DeleteGameObj::Execute() {
	ReadActionParameters();
	Grid* pGrid = pManager->GetGrid();
	if (!cellpos.IsValidCell())
	{
		pGrid->PrintErrorMessage("Error:Action canceled or invalid cell. Click to continue...");
		return;
	}
	pGrid->DeleteObjFromCell(cellpos);

}

DeleteGameObj::~DeleteGameObj()
{
}
