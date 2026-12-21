#include "LoadGridAction.h"
#include "Grid.h"
#include"Output.h"
#include"Input.h"
#include "Action.h"
#include"ApplicationManager.h"
#include"CellPosition.h"
#include"Elevator.h"
#include"CardOne.h"
#include"CardTwo.h"
#include"CardThree.h"
#include"CardFour.h"
#include"CardFive.h"


LoadGridAction::LoadGridAction(ApplicationManager* pApp):Action(pApp)
{
}
void LoadGridAction::ReadActionParameters() {
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Click anywhere then Enter file name to load the grid: ");
	int x = -1; int y = -1;
	pIn->GetPointClicked(x, y);
	if (pIn->IsCancel(x, y))
	{
		CancelAction();
		return;
	}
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
	ifstream InFile("Saved_grids\\" + fileName + ".txt");
	if (!InFile.is_open())
	{
		pGrid->PrintErrorMessage("Error:cannot open the file.Click to continue...");
		return;
	}
	pGrid->ClearGrid();
	pGrid->ResetAllPlayers();

	 
	int numElevators;
	InFile >> numElevators;
	for (int i = 0; i < numElevators; i++)
	{
		int cellnum;
		InFile >> cellnum;
		Elevator* pElev = new Elevator(CellPosition(cellnum));
		pElev->Load(InFile);
		pGrid->AddObjectToCell(pElev);
	}pGrid->ConnectAllElevators();

		int numCards;
		InFile >> numCards;
		for (int i = 0; i < numCards; i++)
		{
			int cellnum, cardType;
			InFile >> cardType >> cellnum;


			Card* pCard = NULL;
			switch (cardType) {
			case 1:pCard = new CardOne(CellPosition(cellnum)); break;
			case 2:pCard = new CardTwo(CellPosition(cellnum)); break;
			case 3:pCard = new CardThree(CellPosition(cellnum)); break;
			case 4:pCard = new CardFour(CellPosition(cellnum)); break;
			case 5:pCard = new CardFive(CellPosition(cellnum)); break;
			}
				if (pCard != NULL)
				{
					pCard->Load(InFile);
					pGrid->AddObjectToCell(pCard);


				}
			}
		pGrid->PrintErrorMessage("Grid loaded succesfully.Click to continue...");
			InFile.close();

		}


LoadGridAction::~LoadGridAction()
{
}
